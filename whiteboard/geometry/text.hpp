#pragma once

#include <string_view>
#include <vector>
#include <algorithm>

#include "../geometry.hpp"
#include "futural.hpp"

namespace geometry::fonts {

/**
 * @brief Converts text into vector strokes using the Futural font.
 *
 * Coordinates are relative to the supplied baseline position.
 *
 * @param text Text to convert.
 * @param height Desired capital-letter height.
 * @param x Starting horizontal position.
 * @param y Baseline position.
 * @param spacing Additional spacing between characters.
 *
 * @return A drawing containing the generated text.
 *
 * @code
 * geometry::drawing result =
 *   geometry::fonts::make_text("HELLO", 20.0f);
 * @endcode
 */
inline geometry::drawing make_text(
  std::string_view text,
  float height,
  float x = 0.0f,
  float y = 0.0f,
  float spacing = 1.0f
) {
  geometry::drawing result;

  if (height <= 0.0f) {
    return result;
  }

  const float scale = height / futural_cap_height;
  float cursor_x = x;
  float cursor_y = y;

  for (char character : text) {
    if (character == '\n') {
      cursor_x = x;
      cursor_y += height * 1.5f;
      continue;
    }

    const unsigned char code =
      static_cast<unsigned char>(character);

    if (code < futural_first_char ||
        code > futural_last_char) {
      continue;
    }

    const glyph &current =
      futural_glyphs[code - futural_first_char];

    const float origin_x =
      cursor_x - current.left * scale;

    for (uint8_t i = 0; i < current.stroke_count; ++i) {
      const font_stroke &source = current.strokes[i];

      if (source.point_count < 2) {
        continue;
      }

      geometry::stroke output;
      output.reserve(source.point_count);

      for (uint8_t j = 0; j < source.point_count; ++j) {
        const font_point &p = source.points[j];

        output.push_back({
          origin_x + p.x * scale,
          cursor_y + p.y * scale
        });
      }

      result.push_back(std::move(output));
    }

    cursor_x +=
      (current.right - current.left + spacing) * scale;
  }

  return result;
}

}
