from pathlib import Path

def generate():
  pages_dir = Path("pages")
  output = Path("generated_pages.hpp")

  page_names = sorted(
    file.stem
    for file in pages_dir.glob("*.hpp")
  )

  includes = "\n".join(
    f'#include "pages/{name}.hpp"'
    for name in page_names
  )

  enum_values = ",\n".join(
    f"  {name}"
    for name in page_names
  )

  declarations = "\n".join(
    f"inline lv_obj_t *create_{name}();"
    for name in page_names
  )

  cases = "\n".join(
    f"""    case page::{name}:
      screen = create_{name}();
      break;"""
    for name in page_names
  )

  content = f"""\
// IMPORTANT
// this file is auto generated from
// py generate_pages.py
// do not modify it manually.

#pragma once

enum class page : uint8_t {{
{enum_values}
}};

{includes}

{declarations}

inline lv_obj_t *create_page(page target) {{
  lv_obj_t *screen = nullptr;

  switch (target) {{
{cases}
  }}

  return screen;
}}
"""

  output.write_text(content)
  print(f"Generated {output} with {len(page_names)} pages.")


if __name__ == "__main__":
  generate()
