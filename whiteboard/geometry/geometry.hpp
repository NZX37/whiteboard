
#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

namespace geometry {

constexpr float pi = 3.14159265358979323846f;
constexpr float default_size = 100.0f;

/**
 * @brief A two-dimensional point in drawing coordinates.
 *
 * @param x Horizontal coordinate.
 * @param y Vertical coordinate.
 *
 * @code
 * point p{10.0f, 20.0f};
 * @endcode
 */
struct point {
  float x;
  float y;
};

/**
 * @brief A continuous sequence of points forming one pen stroke.
 *
 * @code
 * stroke s = make_line({0, 0}, {100, 0});
 * @endcode
 */
using stroke = std::vector<point>;

/**
 * @brief A collection of independent pen strokes.
 *
 * Separate strokes represent pen lifts.
 *
 * @code
 * drawing d = make_circle({0, 0}, 50);
 * @endcode
 */
using drawing = std::vector<stroke>;

/**
 * @brief The axis-aligned bounding box of a drawing.
 *
 * @param min_x Minimum horizontal coordinate.
 * @param min_y Minimum vertical coordinate.
 * @param max_x Maximum horizontal coordinate.
 * @param max_y Maximum vertical coordinate.
 * @param valid Whether the bounds contain at least one point.
 *
 * @code
 * bounds b = calculate_bounds(d);
 * @endcode
 */
struct bounds {
  float min_x = 0.0f;
  float min_y = 0.0f;
  float max_x = 0.0f;
  float max_y = 0.0f;
  bool valid = false;

  /**
   * @brief Returns the width of the bounding box.
   *
   * @return Bounding-box width, or zero if invalid.
   */
  float width() const {
    return valid ? max_x - min_x : 0.0f;
  }

  /**
   * @brief Returns the height of the bounding box.
   *
   * @return Bounding-box height, or zero if invalid.
   */
  float height() const {
    return valid ? max_y - min_y : 0.0f;
  }
};

/**
 * @brief Converts degrees to radians.
 *
 * @param degrees Angle in degrees.
 * @return Angle in radians.
 *
 * @code
 * float angle = to_radians(90.0f);
 * @endcode
 */
inline float to_radians(float degrees) {
  return degrees * pi / 180.0f;
}

/**
 * @brief Calculates the Euclidean distance between two points.
 *
 * @param a First point.
 * @param b Second point.
 * @return Distance between the points.
 *
 * @code
 * float d = distance({0, 0}, {3, 4});
 * // d == 5
 * @endcode
 */
inline float distance(point a, point b) {
  const float dx = b.x - a.x;
  const float dy = b.y - a.y;

  return std::sqrt(dx * dx + dy * dy);
}

/**
 * @brief Creates a straight line between two points.
 *
 * @param a Starting point.
 * @param b Ending point.
 * @return A stroke containing the two endpoints.
 *
 * @code
 * stroke s = make_line({0, 0}, {100, 50});
 * @endcode
 */
inline stroke make_line(point a, point b) {
  return {a, b};
}

/**
 * @brief Creates a polyline from a sequence of points.
 *
 * @param points Points forming the polyline.
 * @return The resulting stroke, or an empty stroke if fewer than two points exist.
 *
 * @code
 * stroke s = make_polyline({
 *   {0, 0},
 *   {50, 50},
 *   {100, 0}
 * });
 * @endcode
 */
inline stroke make_polyline(const std::vector<point> &points) {
  if (points.size() < 2) return {};

  return points;
}

/**
 * @brief Creates a circle as a closed polygonal stroke.
 *
 * @param center Circle center.
 * @param radius Circle radius.
 * @param segments Number of line segments.
 * @return Closed circle stroke, or an empty stroke for invalid parameters.
 *
 * @code
 * stroke circle = make_circle({0, 0}, 50);
 * @endcode
 */
inline stroke make_circle(
  point center,
  float radius,
  std::size_t segments = 64
) {
  if (!std::isfinite(radius) || radius <= 0.0f) return {};
  if (segments < 3) return {};

  stroke result;
  result.reserve(segments + 1);

  for (std::size_t i = 0; i <= segments; ++i) {
    const float angle =
      2.0f * pi * static_cast<float>(i) /
      static_cast<float>(segments);

    result.push_back({
      center.x + radius * std::cos(angle),
      center.y + radius * std::sin(angle)
    });
  }

  return result;
}

/**
 * @brief Creates a regular polygon.
 *
 * The polygon is defined by its circumradius.
 *
 * @param center Polygon center.
 * @param radius Distance from the center to each vertex.
 * @param sides Number of sides.
 * @param rotation_degrees Rotation of the first vertex.
 * @return Closed polygon stroke, or an empty stroke for invalid parameters.
 *
 * @code
 * stroke polygon = make_regular_polygon(
 *   {0, 0}, 50, 6
 * );
 * @endcode
 */
inline stroke make_regular_polygon(
  point center,
  float radius,
  std::size_t sides,
  float rotation_degrees = -90.0f
) {
  if (!std::isfinite(radius) || radius <= 0.0f) return {};
  if (!std::isfinite(rotation_degrees) || sides < 3) return {};

  stroke result;
  result.reserve(sides + 1);

  const float rotation = to_radians(rotation_degrees);

  for (std::size_t i = 0; i <= sides; ++i) {
    const float angle =
      rotation +
      2.0f * pi * static_cast<float>(i) /
      static_cast<float>(sides);

    result.push_back({
      center.x + radius * std::cos(angle),
      center.y + radius * std::sin(angle)
    });
  }

  return result;
}

/**
 * @brief Creates a regular hexagon.
 *
 * @param center Hexagon center.
 * @param radius Circumradius.
 * @return Closed hexagon stroke.
 *
 * @code
 * stroke hexagon = make_hexagon({0, 0}, 50);
 * @endcode
 */
inline stroke make_hexagon(
  point center,
  float radius = default_size / 2.0f
) {
  return make_regular_polygon(center, radius, 6);
}

/**
 * @brief Creates a rectangle.
 *
 * @param top_left Top-left corner.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @return Closed rectangle stroke.
 *
 * @code
 * stroke rectangle = make_rectangle({0, 0}, 100, 60);
 * @endcode
 */
inline stroke make_rectangle(
  point top_left,
  float width,
  float height
) {
  if (!std::isfinite(width) || !std::isfinite(height)) return {};
  if (width <= 0.0f || height <= 0.0f) return {};

  const float right = top_left.x + width;
  const float bottom = top_left.y + height;

  return {
    top_left,
    {right, top_left.y},
    {right, bottom},
    {top_left.x, bottom},
    top_left
  };
}

/**
 * @brief Creates a triangle from its two base angles.
 *
 * Both angles are measured in degrees from the base.
 * The base lies along the horizontal axis.
 *
 * @param angle1 Left base interior angle.
 * @param angle2 Right base interior angle.
 * @param base_length Length of the base.
 * @return Closed triangle stroke, or an empty stroke for invalid angles.
 *
 * @code
 * stroke triangle = make_triangle(30, 90);
 * @endcode
 */
inline stroke make_triangle(
  float angle1,
  float angle2,
  float base_length = default_size
) {
  if (!std::isfinite(angle1) ||
      !std::isfinite(angle2) ||
      !std::isfinite(base_length)) {
    return {};
  }

  if (angle1 <= 0.0f ||
      angle2 <= 0.0f ||
      angle1 + angle2 >= 180.0f ||
      base_length <= 0.0f) {
    return {};
  }

  const float a = to_radians(angle1);
  const float b = to_radians(angle2);
  const float denominator = std::sin(a + b);

  if (std::abs(denominator) < 0.000001f) return {};

  const float apex_x =
    base_length * std::sin(b) * std::cos(a) /
    denominator;

  const float height =
    base_length * std::sin(a) * std::sin(b) /
    denominator;

  return {
    {0.0f, 0.0f},
    {base_length, 0.0f},
    {apex_x, height},
    {0.0f, 0.0f}
  };
}

/**
 * @brief Creates a parallelogram from an angle and width-to-height ratio.
 *
 * The bottom edge is horizontal. The supplied angle is the interior
 * angle between the bottom edge and the slanted side.
 *
 * @param angle Interior angle in degrees.
 * @param width_height_ratio Width divided by height.
 * @param height Reference height.
 * @return Closed parallelogram stroke, or an empty stroke for invalid input.
 *
 * @code
 * stroke shape = make_parallelogram(45, 2.0f);
 * @endcode
 */
inline stroke make_parallelogram(
  float angle,
  float width_height_ratio,
  float height = default_size
) {
  if (!std::isfinite(angle) ||
      !std::isfinite(width_height_ratio) ||
      !std::isfinite(height)) {
    return {};
  }

  if (angle <= 0.0f ||
      angle >= 180.0f ||
      width_height_ratio <= 0.0f ||
      height <= 0.0f) {
    return {};
  }

  const float radians = to_radians(angle);
  const float sine = std::sin(radians);

  if (std::abs(sine) < 0.000001f) return {};

  const float width = height * width_height_ratio;
  const float offset = height / std::tan(radians);

  if (!std::isfinite(offset) || !std::isfinite(width)) return {};

  return {
    {0.0f, 0.0f},
    {width, 0.0f},
    {width + offset, height},
    {offset, height},
    {0.0f, 0.0f}
  };
}

/**
 * @brief Calculates the axis-aligned bounding box of a drawing.
 *
 * @param source Drawing to inspect.
 * @return Bounding box, with valid set to false if the drawing is empty.
 *
 * @code
 * bounds b = calculate_bounds(my_drawing);
 * @endcode
 */
inline bounds calculate_bounds(const drawing &source) {
  bounds result;

  for (const stroke &s : source) {
    for (const point &p : s) {
      if (!std::isfinite(p.x) || !std::isfinite(p.y)) continue;

      if (!result.valid) {
        result.min_x = p.x;
        result.max_x = p.x;
        result.min_y = p.y;
        result.max_y = p.y;
        result.valid = true;
        continue;
      }

      result.min_x = std::min(result.min_x, p.x);
      result.max_x = std::max(result.max_x, p.x);
      result.min_y = std::min(result.min_y, p.y);
      result.max_y = std::max(result.max_y, p.y);
    }
  }

  return result;
}

/**
 * @brief Translates every point in a drawing.
 *
 * @param source Drawing to modify.
 * @param dx Horizontal translation.
 * @param dy Vertical translation.
 *
 * @code
 * translate_strokes(my_drawing, 10, 20);
 * @endcode
 */
inline void translate_strokes(
  drawing &source,
  float dx,
  float dy
) {
  for (stroke &s : source) {
    for (point &p : s) {
      p.x += dx;
      p.y += dy;
    }
  }
}

/**
 * @brief Scales every point in a drawing around the origin.
 *
 * @param source Drawing to modify.
 * @param scale_x Horizontal scale factor.
 * @param scale_y Vertical scale factor.
 *
 * @code
 * scale_strokes(my_drawing, 2.0f, 2.0f);
 * @endcode
 */
inline void scale_strokes(
  drawing &source,
  float scale_x,
  float scale_y
) {
  for (stroke &s : source) {
    for (point &p : s) {
      p.x *= scale_x;
      p.y *= scale_y;
    }
  }
}

/**
 * @brief Rotates and optionally reflects a drawing around the origin,
 *        then translates it.
 *
 * Reflection is applied before rotation.
 *
 * @param source Drawing to modify.
 * @param angle_degrees Rotation angle.
 * @param dx Horizontal translation after rotation.
 * @param dy Vertical translation after rotation.
 * @param reflect_x Reflect across the vertical axis.
 * @param reflect_y Reflect across the horizontal axis.
 *
 * @code
 * transform_strokes(
 *   my_drawing, 90.0f, 10.0f, 20.0f
 * );
 * @endcode
 */
inline void transform_strokes(
  drawing &source,
  float angle_degrees,
  float dx = 0.0f,
  float dy = 0.0f,
  bool reflect_x = false,
  bool reflect_y = false
) {
  const float angle = to_radians(angle_degrees);
  const float cosine = std::cos(angle);
  const float sine = std::sin(angle);

  for (stroke &s : source) {
    for (point &p : s) {
      float x = reflect_x ? -p.x : p.x;
      float y = reflect_y ? -p.y : p.y;

      p.x = x * cosine - y * sine + dx;
      p.y = x * sine + y * cosine + dy;
    }
  }
}

/**
 * @brief Moves the drawing's minimum coordinates to the origin.
 *
 * @param source Drawing to modify.
 * @return Original bounding box, or invalid bounds for an empty drawing.
 *
 * @code
 * bounds original = normalize_origin(my_drawing);
 * @endcode
 */
inline bounds normalize_origin(drawing &source) {
  const bounds original = calculate_bounds(source);

  if (!original.valid) return original;

  translate_strokes(
    source,
    -original.min_x,
    -original.min_y
  );

  return original;
}

/**
 * @brief Appends all strokes from one drawing to another.
 *
 * This does not merge nearby endpoints or reorder strokes.
 *
 * @param destination Drawing receiving the strokes.
 * @param source Drawing whose strokes are copied.
 *
 * @code
 * append_drawing(combined, another_shape);
 * @endcode
 */
inline void append_drawing(
  drawing &destination,
  const drawing &source
) {
  destination.insert(
    destination.end(),
    source.begin(),
    source.end()
  );
}

/**
 * @brief Creates a drawing containing a single stroke.
 *
 * @param source Stroke to wrap.
 * @return Drawing containing the stroke, or empty if the stroke is invalid.
 *
 * @code
 * drawing d = make_drawing(
 *   make_line({0, 0}, {100, 0})
 * );
 * @endcode
 */
inline drawing make_drawing(const stroke &source) {
  if (source.size() < 2) return {};

  return {source};
}

} // namespace geometry
