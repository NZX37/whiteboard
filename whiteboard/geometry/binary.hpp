#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <vector>

#include "geometry.hpp"

namespace geometry {

/**
 * @brief Encodes a drawing as a headerless stream of 27-bit point records.
 *
 * Each record contains signed 13-bit two's-complement ΔX and ΔY values,
 * followed by a pen-state bit. Coordinates are converted using
 * millimeters_per_unit, rounded to whole millimeters, and translated so
 * their minimum X and Y are zero. The first point of each stroke has its
 * pen-state bit cleared; subsequent points in that stroke have it set.
 * Records are packed most-significant bit first, with zero padding in the
 * final byte. Empty strokes are skipped.
 *
 * @param source Drawing to encode.
 * @param millimeters_per_unit Number of millimeters represented by one
 *        drawing-coordinate unit; must be finite and greater than zero.
 * @return Encoded bytes, or std::nullopt for invalid coordinates, an invalid
 *         scale, or a per-point delta outside [-4096, 4095].
 *
 * @code
 * geometry::drawing line = {
 *   geometry::make_line({0, 0}, {10, 0})
 * };
 * auto bytes = geometry::encode_drawing_binary(line, 1.0f);
 * if (!bytes) {
 *   // The drawing could not be represented by this format.
 * }
 * @endcode
 */
inline std::optional<std::vector<uint8_t>> encode_drawing_binary(
  const drawing &source,
  float millimeters_per_unit
) {
  if (!std::isfinite(millimeters_per_unit) ||
      millimeters_per_unit <= 0.0f) {
    return std::nullopt;
  }

  constexpr int64_t max_coordinate =
    std::numeric_limits<int64_t>::max() / 4;
  constexpr double max_coordinate_as_double =
    static_cast<double>(max_coordinate);

  const auto rounded_millimeters =
    [millimeters_per_unit](float coordinate, int64_t &result) {
      if (!std::isfinite(coordinate)) return false;

      const double scaled = std::round(
        static_cast<double>(coordinate) *
        static_cast<double>(millimeters_per_unit)
      );

      if (!std::isfinite(scaled) ||
          scaled < -max_coordinate_as_double ||
          scaled > max_coordinate_as_double) {
        return false;
      }

      result = static_cast<int64_t>(scaled);
      return true;
    };

  bool has_points = false;
  int64_t min_x = 0;
  int64_t min_y = 0;

  for (const stroke &current_stroke : source) {
    for (const point &current_point : current_stroke) {
      int64_t x;
      int64_t y;

      if (!rounded_millimeters(current_point.x, x) ||
          !rounded_millimeters(current_point.y, y)) {
        return std::nullopt;
      }

      if (!has_points) {
        min_x = x;
        min_y = y;
        has_points = true;
      } else {
        min_x = std::min(min_x, x);
        min_y = std::min(min_y, y);
      }
    }
  }

  std::vector<uint8_t> encoded;

  if (!has_points) return encoded;

  uint8_t current_byte = 0;
  unsigned bits_in_byte = 0;

  const auto write_bits =
    [&encoded, &current_byte, &bits_in_byte](
      uint32_t value,
      unsigned bit_count
    ) {
      for (unsigned remaining = bit_count; remaining > 0; remaining--) {
        const uint8_t bit = static_cast<uint8_t>(
          (value >> (remaining - 1)) & 1u
        );

        current_byte = static_cast<uint8_t>(
          (current_byte << 1) | bit
        );
        bits_in_byte++;

        if (bits_in_byte == 8) {
          encoded.push_back(current_byte);
          current_byte = 0;
          bits_in_byte = 0;
        }
      }
    };

  int64_t previous_x = 0;
  int64_t previous_y = 0;

  for (const stroke &current_stroke : source) {
    bool first_point = true;

    for (const point &current_point : current_stroke) {
      int64_t scaled_x;
      int64_t scaled_y;

      if (!rounded_millimeters(current_point.x, scaled_x) ||
          !rounded_millimeters(current_point.y, scaled_y)) {
        return std::nullopt;
      }

      const int64_t x = scaled_x - min_x;
      const int64_t y = scaled_y - min_y;
      const int64_t delta_x = x - previous_x;
      const int64_t delta_y = y - previous_y;

      if (delta_x < -4096 || delta_x > 4095 ||
          delta_y < -4096 || delta_y > 4095) {
        return std::nullopt;
      }

      write_bits(
        static_cast<uint16_t>(delta_x) & 0x1FFFu,
        13
      );
      write_bits(
        static_cast<uint16_t>(delta_y) & 0x1FFFu,
        13
      );
      write_bits(first_point ? 0u : 1u, 1);

      previous_x = x;
      previous_y = y;
      first_point = false;
    }
  }

  if (bits_in_byte != 0) {
    current_byte = static_cast<uint8_t>(
      current_byte << (8 - bits_in_byte)
    );
    encoded.push_back(current_byte);
  }

  return encoded;
}

/**
 * @brief Decodes a headerless stream of 27-bit point records.
 *
 * The returned coordinates are normalized, whole-millimeter values stored
 * as floats. The original drawing scale and translation cannot be recovered
 * because neither is stored in the stream. Each pen-up record starts a new
 * stroke; a pen-down record continues the current stroke. The point count
 * is inferred from the byte length; lengths leaving more than seven padding
 * bits are rejected.
 *
 * @param bytes Encoded stream.
 * @return Decoded drawing, or std::nullopt for an invalid size, nonzero
 *         padding, malformed pen state, non-normalized coordinates, or
 *         coordinate accumulation overflow.
 *
 * @code
 * auto bytes = geometry::encode_drawing_binary(drawing, 1.0f);
 * if (bytes) {
 *   auto decoded = geometry::decode_drawing_binary(*bytes);
 * }
 * @endcode
 */
inline std::optional<drawing> decode_drawing_binary(
  const std::vector<uint8_t> &bytes
) {
  constexpr std::size_t bits_per_point = 27;
  constexpr std::size_t bits_per_byte = 8;
  const std::size_t max_size = std::numeric_limits<std::size_t>::max();

  if (bytes.size() > max_size / bits_per_byte) {
    return std::nullopt;
  }

  const std::size_t stream_bits = bytes.size() * bits_per_byte;
  const std::size_t point_count = stream_bits / bits_per_point;
  const unsigned padding_bits = static_cast<unsigned>(
    stream_bits - point_count * bits_per_point
  );

  if (padding_bits > 7) return std::nullopt;

  if (padding_bits != 0) {
    const uint8_t padding_mask = static_cast<uint8_t>(
      (1u << padding_bits) - 1u
    );

    if ((bytes.back() & padding_mask) != 0) return std::nullopt;
  }

  drawing decoded;
  std::size_t bit_offset = 0;

  const auto read_bits =
    [&bytes, &bit_offset](unsigned bit_count) {
      uint32_t value = 0;

      for (unsigned remaining = bit_count; remaining > 0; remaining--) {
        const std::size_t byte_index = bit_offset / 8;
        const unsigned bit_in_byte =
          7u - static_cast<unsigned>(bit_offset % 8);

        value = (value << 1) |
          ((bytes[byte_index] >> bit_in_byte) & 1u);
        bit_offset++;
      }

      return value;
    };

  const auto signed_delta = [](uint32_t value) {
    constexpr uint32_t sign_bit = 1u << 12;
    constexpr int32_t modulus = 1 << 13;

    return (value & sign_bit) != 0
      ? static_cast<int32_t>(value) - modulus
      : static_cast<int32_t>(value);
  };

  int64_t x = 0;
  int64_t y = 0;
  int64_t min_x = 0;
  int64_t min_y = 0;
  bool has_point = false;

  for (std::size_t i = 0; i < point_count; i++) {
    const int64_t delta_x = signed_delta(read_bits(13));
    const int64_t delta_y = signed_delta(read_bits(13));
    const bool pen_down = read_bits(1) != 0;

    if ((delta_x > 0 &&
         x > std::numeric_limits<int64_t>::max() - delta_x) ||
        (delta_x < 0 &&
         x < std::numeric_limits<int64_t>::min() - delta_x) ||
        (delta_y > 0 &&
         y > std::numeric_limits<int64_t>::max() - delta_y) ||
        (delta_y < 0 &&
         y < std::numeric_limits<int64_t>::min() - delta_y)) {
      return std::nullopt;
    }

    x += delta_x;
    y += delta_y;

    if (!has_point) {
      if (pen_down) return std::nullopt;

      decoded.emplace_back();
      min_x = x;
      min_y = y;
      has_point = true;
    } else {
      if (!pen_down) {
        decoded.emplace_back();
      }

      min_x = std::min(min_x, x);
      min_y = std::min(min_y, y);
    }

    decoded.back().push_back({
      static_cast<float>(x),
      static_cast<float>(y)
    });
  }

  if (has_point && (min_x != 0 || min_y != 0)) {
    return std::nullopt;
  }

  return decoded;
}

} // namespace geometry
