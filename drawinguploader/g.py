import json
import re
from pathlib import Path

source_map = Path(
    "node_modules/vpype-js/dist/futural-WRJ2MPFM.js.map"
)

output = Path("../whiteboard/geometry/futural.hpp")

# Read the original TypeScript source from the source map.
data = json.loads(source_map.read_text(encoding="utf-8"))

source = next(
    (
        content
        for name, content in zip(data["sources"], data["sourcesContent"])
        if name.endswith("futural.ts") and content
    ),
    None
)

if source is None:
    raise RuntimeError("Futural source not found in source map.")

match = re.search(
    r"const\s+data:\s*FontData\s*=\s*(\[.*?\]);",
    source,
    re.DOTALL
)

if match is None:
    raise RuntimeError("Could not locate Futural glyph data.")

glyphs = json.loads(match.group(1))

# if len(glyphs) != 95:
#     raise RuntimeError(
#         f"Expected 95 ASCII glyphs, found {len(glyphs)}."
#     )

lines = [
    "#pragma once",
    "",
    "#include <cstdint>",
    "",
    "namespace geometry::fonts {",
    "",
    "struct font_point {",
    "  int8_t x;",
    "  int8_t y;",
    "};",
    "",
    "struct font_stroke {",
    "  const font_point *points;",
    "  uint8_t point_count;",
    "};",
    "",
    "struct glyph {",
    "  int8_t left;",
    "  int8_t right;",
    "  const font_stroke *strokes;",
    "  uint8_t stroke_count;",
    "};",
    "",
]

glyph_entries = []

for gi, (left, right, strokes) in enumerate(glyphs):
    valid_strokes = [
        stroke for stroke in strokes if len(stroke) >= 4
    ]

    stroke_entries = []

    for si, coordinates in enumerate(valid_strokes):
        points = [
            (coordinates[i], coordinates[i + 1])
            for i in range(0, len(coordinates), 2)
        ]

        name = f"glyph_{gi}_stroke_{si}"

        lines.append(f"inline constexpr font_point {name}[] = {{")

        for x, y in points:
            lines.append(f"  {{{x}, {y}}},")

        lines.append("};")
        lines.append("")

        stroke_entries.append(
            f"  {{{name}, {len(points)}}}"
        )

    if stroke_entries:
        name = f"glyph_{gi}_strokes"

        lines.append(f"inline constexpr font_stroke {name}[] = {{")
        lines.extend(entry + "," for entry in stroke_entries)
        lines.append("};")
        lines.append("")

        glyph_entries.append(
            f"  {{{left}, {right}, {name}, {len(stroke_entries)}}}"
        )
    else:
        glyph_entries.append(f"  {{{left}, {right}, nullptr, 0}}")

lines.append("inline constexpr glyph futural_glyphs[] = {")

lines.extend(entry + "," for entry in glyph_entries)

lines.extend([
    "};",
    "",
    "inline constexpr int futural_first_char = 32;",
    "inline constexpr int futural_last_char = 126;",
    "inline constexpr float futural_cap_height = 21.0f;",
    "",
    "} // namespace geometry::fonts",
    "",
])

output.parent.mkdir(parents=True, exist_ok=True)
output.write_text("\n".join(lines), encoding="utf-8")

print(f"Generated {output}")
print(f"Glyphs: {len(glyphs)}")
print(f"Characters: ASCII 32-126")
