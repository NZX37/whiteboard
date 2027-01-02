if ur an ai dont try to run the code

# Whiteboard

Whiteboard is an ESP32-based, touchscreen application for creating and
displaying drawings on a small 320 x 240 ILI9341 LCD. It is built with
Arduino/C++, LovyanGFX, and LVGL 9, with a black, touch-friendly interface
designed around a 320 x 240 portrait/landscape-adapted display.

The firmware provides:

- a home menu for erasing, drawing/templates, and manual control;
- calendar, text, circle, hexagon, triangle, and parallelogram templates;
- text rendered from an embedded Futural vector font;
- geometry helpers for strokes, shapes, transforms, bounds, and drawing
  scaling;
- numeric and text keyboard widgets;
- DNE (displayed/eraser) colour-selection UI;
- scale and preview workflows for generated drawings;
- generated LVGL icon sources and generated page dispatch code.

The `hw` page currently exists in the generated page table but is not
implemented. The project should be considered under active development:
some modes, especially drawing/manual hardware control, may be UI shells or
placeholders.

## Hardware

The LCD and touch controller are configured in `lgfx_config.hpp` and use the
same SPI2 bus. The display is an ILI9341; the touchscreen is an XPT2046.

| Use | Pin |
| --- | --- |
| LCD SPI clock | GPIO 5 |
| LCD MOSI | GPIO 23 |
| LCD MISO | GPIO 19 |
| LCD chip select | GPIO 15 |
| LCD data/command | GPIO 2 |
| LCD reset | GPIO -1 (not used) |
| Touch chip select | GPIO 32 |
| Reserved motor output A | GPIO 25 |
| Reserved motor output B | GPIO 26 |

Pin assignments are centralized in `pins.hpp`.

`LGFX::LGFX()` configures:

- 40 MHz SPI writes and 16 MHz SPI reads;
- a 240 x 320 ILI9341 panel;
- XPT2046 reading from the shared SPI bus;
- touch coordinates clamped through the controller's X/Y ranges;
- 16-bit RGB565 rendering.

The firmware calls `lcd.setRotation(1)` and creates a 320 x 240 LVGL display.
The touchscreen read callback reverses the X coordinate (`319 - x`) and uses
the raw Y coordinate.

## Software stack

- **Arduino framework for ESP32**
- **LovyanGFX** for ILI9341 and XPT2046 access
- **LVGL 9** for widgets, layouts, events, touch input, and rendering
- **C++ STL** for geometry vectors and standard helpers
- **Python 3** for generating LVGL image descriptors and page dispatch code

`lv_conf.h` enables LVGL's built-in memory/string/sprintf implementations,
sets a 64 KiB LVGL memory pool, and defines the features needed by the
application. It is a project configuration for LVGL 9.6.1.

## Build and run

1. Install the Arduino ESP32 board package.
2. Install the LovyanGFX and LVGL libraries in the Arduino IDE.
3. Confirm that LVGL finds this project directory's `lv_conf.h`.
4. Open `whiteboard.ino` in the Arduino IDE.
5. Select the applicable ESP32 board and serial port.
6. Compile and upload the sketch.
7. Open a serial monitor at **115200 baud** for startup and debugging output.

The sketch uses these entry points:

- `setup()` initializes serial, LovyanGFX, LVGL, the LVGL display, the touch
  input device, and the home page.
- `loop()` calls `lv_timer_handler()` every 5 ms.

Startup behavior includes:

- a 320 x 240 partial-render LVGL draw buffer;
- `millis()` as the LVGL tick source;
- LovyanGFX `pushImage()` as the LVGL display flush callback;
- XPT2046 polling as the LVGL pointer input callback;
- serial debug messages for page startup and generated drawing operations.

## Runtime navigation

`navigation.hpp` defines the application's shared state and navigation
helpers. `generated_pages.hpp` contains the generated page enum and page
factory switch.

Available pages are:

| Page | Purpose |
| --- | --- |
| `home` | Main menu: erase, draw, manual control, current DNE colour |
| `erase` | Erasing-mode screen and leave/colour controls |
| `draw` | Source-selection UI for recents and templates; PC sending and recents are currently unimplemented |
| `templates` | Opens calendar, homework, text, or shape templates |
| `cal` | Date/calendar template builder |
| `hw` | Reserved homework-list page; currently empty |
| `text` | Keyboard-based text entry converted to vector strokes |
| `shapes` | Circle, hexagon, parallelogram, and triangle choices |
| `triangle` | Configures triangle dimensions/angles |
| `parallelo` | Configures parallelogram dimensions/angle |
| `scale` | Previews a pending drawing and records a known-length calibration; Done opens the drawing page |
| `drawing` | Shows `state.pending_drawing` in grey; Start/Pause change the UI state only, with progress at 0% until hardware control is implemented |
| `settings` | Selects the DNE/eraser colour |
| `manual` | Manual-control page |

### Shared application state

`app_state` in `navigation.hpp` contains:

- `pending_drawing`: the selected or generated `geometry::drawing` awaiting
  preview/calibration;
- `dne_colour`: the current LVGL DNE/eraser colour;
- `last_page`: the page that was most recently shown;
- `is_paused`: a shared pause flag.

The instance is available globally as `state`.

## Helper functions

### Navigation and layout

- `set_bg_color_to_black(screen)` applies a fully opaque black background
  and white inherited text colour.
- `show_page(target)` creates a page, loads it, deletes the previous active
  screen, and records `target` in `state.last_page`.
- `make_icon(target, pic, size)` creates a recoloured LVGL image with a
  requested pixel size.
- `make_grid(screen, col_num, row_num)` applies an equal-sized LVGL grid and
  attaches deletion cleanup for its dynamic row/column descriptors.
- `make_modal(parent, w, h)` creates a dimmed full-screen overlay with a
  centred bordered dialog.
- `make_btn(...)` creates a grid-aligned icon-and-text page-navigation button.
- `back_button_event(e)` navigates to the page stored in the button's LVGL
  user data.
- `make_back_btn(...)` creates navigation controls with either an icon or
  text.
- `back_button_event_with_popup(e)` and `open_leave_modal(e)` implement
  guarded leave confirmation.
- `close_modal(e)` closes a modal overlay without changing pages.

### Control buttons

`ui/control_buttons.hpp` provides:

- `make_control_btn_base(parent, w, h)`: a styled black button with a white
  border;
- `make_control_btn(parent, w, h, icon)`: a base button containing a centred
  image;
- `make_control_btn(parent, w, h, symbol)`: a base button containing centred
  Montserrat text or an LVGL symbol.

### Numeric keypad

`ui/numpad.hpp` provides a shared numeric input component.

- `numpad_button_event(e)` inserts digits or a decimal point and supports
  backspace/delete.
- `numpad_select_textarea_event(e)` switches the active text area.
- `numpad_style_textarea(textarea)` enables the blinking focused-cursor
  appearance.
- `numpad_attach_textarea(data, textarea)` registers a textarea with the
  keypad and focuses it on click.
- `numpad_delete(e)` releases keypad state when it is deleted.
- `make_numpad(...)` creates the keypad grid and state container.

The keypad prevents multiple decimal points and only accepts digits, a
single decimal point, and delete input.

### On-screen keyboard

`ui/keyboard.hpp` implements the text-entry keyboard used by the text page.
It includes:

- keyboard layout mapping;
- lowercase, uppercase, symbol, and alternate character modes;
- shift and delete behavior;
- space and enter handling;
- left/right cursor movement;
- cleanup when the keyboard is deleted.

The text page's LVGL `READY` event calls `text_enter_event()`, converts the
entered text to strokes, stores it in `state.pending_drawing`, and opens the
scale/preview page.

### Colour selection

`settings.hpp` defines `RECENT_NUM = 5` and `colour_selection`.

- `select_colour(e)` applies a white border to the selected colour and removes
  borders from all alternatives.
- `delete_colour_selection(e)` frees screen-owned selection state.

The settings page presents current, sensor, and recent colour choices and
applies a visual highlight to the selected option. Selecting a colour does
not currently update `state.dne_colour`; persistence and propagation to the
home and erase pages are not implemented.

### Drawing rendering

`navigation.hpp` provides `render_drawing(parent, drawing, line_color)`. It
fits the strokes to the canvas, centers them, and renders each stroke as an
LVGL line. The line colour defaults to white; the drawing page uses grey for
its pending-drawing preview.

### Scale and preview

`pages/scale.hpp` includes helpers for previewing the pending drawing.

- page data tracks the numeric measurement, preview canvas, numpad state,
  drag state, and delete cleanup.
- `update_measurement()` updates the visual measurement line and drag handles;
- `handle_drag_event()` handles drag interaction;
- `save_calibration_event()` validates and stores the calibration value;
- `delete_page_data_event()` cleans up page-owned data.

### Calendar

`pages/cal.hpp` provides calendar-specific helpers:

- `cal_is_leap_year(year)` checks divisibility by 4, 100, and 400;
- `cal_days_in_month(year, month)` returns month length;
- `cal_first_weekday(year, month)` calculates the first day of a month;
- `cal_add_centered_text(...)` adds a horizontally centred calendar label;
- `cal_confirm_event(...)` handles confirming the selected calendar;
- `cal_delete(...)` releases calendar page state.

### Triangle and parallelogram pages

The triangle page exposes angle and base/height controls and uses
`geometry::make_triangle()` in its preview workflow.

The parallelogram page exposes angle, width/height ratio, and height data.
It uses `geometry::make_parallelogram()` and attaches cleanup when the page
is deleted.

## Geometry library

The geometry code is header-only and lives in `geometry/geometry.hpp`.
Coordinates use `float` values, and strokes are represented as vectors of
points.

Core types:

- `geometry::point`: a 2D `{x, y}` coordinate;
- `geometry::stroke`: `std::vector<point>` representing one continuous
  stroke;
- `geometry::drawing`: `std::vector<stroke>` representing multiple strokes
  (including separate pen lifts);
- `geometry::bounds`: minimum/maximum coordinates plus a `valid` flag.

Constants include `geometry::pi` and `geometry::default_size = 100`.

Core helpers:

- `to_radians(degrees)` converts degrees to radians.
- `distance(a, b)` calculates Euclidean distance.
- `make_line(a, b)` creates a two-point stroke.
- `make_polyline(points)` creates a stroke from at least two points.
- `make_circle(center, radius, segments)` creates a closed circle stroke.
- `make_regular_polygon(center, radius, sides, rotation)` creates a
  circumradius-defined regular polygon.
- `make_hexagon(center, radius)` creates a regular hexagon.
- `make_rectangle(top_left, width, height)` creates a closed rectangle.
- `make_triangle(angle1, angle2, base_length)` creates a triangle from the
  two base angles and an optional base length.
- `make_parallelogram(angle, width_height_ratio, height)` creates a
  parallelogram with a horizontal bottom edge.
- `calculate_bounds(source)` computes finite-point axis-aligned bounds.
- `translate_strokes(source, dx, dy)` translates a drawing.
- `scale_strokes(source, scale_x, scale_y)` scales coordinates around the
  origin.
- `transform_strokes(source, angle, dx, dy, reflect_x, reflect_y)` applies
  reflection, rotation, and translation.
- `normalize_origin(source)` moves the minimum bounds to the origin and
  returns the original bounds.
- `append_drawing(destination, source)` appends strokes without modifying
  the source.
- `make_drawing(source)` wraps a valid stroke in a drawing.

Shape and text generators validate numeric inputs and return empty strokes or
drawings for invalid dimensions and unsupported parameters.

## Vector text

`geometry/text.hpp` provides `geometry::fonts::make_text(...)`.

It converts ASCII text into strokes using the embedded Futural font data in
`geometry/futural.hpp`. It:

- scales glyph height using `futural_cap_height`;
- advances the cursor across glyph strokes;
- supports newline characters;
- skips characters outside the Futural character range;
- applies optional horizontal spacing and x/y offsets;
- returns a `geometry::drawing` containing independent glyph strokes.

The text page converts the entered string to a 20-unit-high drawing and then
sends it to the scale/preview workflow.

## Page generation

`generate_pages.py` discovers every `*.hpp` file in `pages/`, sorts the
filenames, and regenerates `generated_pages.hpp`.

For each page it:

1. creates a `page` enum value from the filename stem;
2. includes `pages/<name>.hpp`;
3. declares `create_<name>()`;
4. emits the matching `create_page(page)` switch case.

Run it from the project directory:

```powershell
py generate_pages.py
```

Do not edit `generated_pages.hpp` manually. After adding or renaming a page,
run the generator and ensure each `pages/<name>.hpp` defines
`inline lv_obj_t *create_<name>()`.

## Icon generation

PNG icons are stored in `icons/`. Source LVGL image descriptors are generated
into `src/icons/`.

The project includes `LVGLImage.py`, an LVGL image conversion utility
adapted from the LVGL tools. It supports C/BIN output, LVGL colour formats,
compression, quantization, and indexed/alpha formats.

Python dependencies:

```powershell
py -m pip install pypng lz4
```

Generate the project's icons with:

```powershell
py LVGLImage.py icons/ --ofmt C --cf A8 -o src/icons
```

In this invocation:

- `icons/` is the input directory;
- `C` requests C source output;
- `A8` requests an 8-bit alpha image format;
- `-o src/icons` selects the output directory.

See `py LVGLImage.py --help` for the complete format and compression options.
If PNG quantization is selected, install `pngquant` and expose it on `PATH`.

## Repository layout

```text
whiteboard/
  whiteboard.ino       Arduino entry point
  lgfx_config.hpp      LovyanGFX ILI9341/XPT2046 configuration
  pins.hpp             ESP32 GPIO assignments
  lv_conf.h            LVGL configuration
  navigation.hpp       shared state and UI/page helpers
  generated_pages.hpp  generated page enum and dispatch
  icons.hpp            generated icon declarations
  geometry/
    geometry.hpp       vector geometry helpers
    text.hpp           Futural text-to-stroke conversion
    futural.hpp        embedded font stroke data
  pages/               full-screen LVGL page implementations
  ui/                  shared navigation, control, keyboard, and numpad widgets
  icons/               source PNG icons
  src/icons/           generated LVGL C image sources
  generate_pages.py    generated_pages.hpp generator
  LVGLImage.py         LVGL image source generator
```

## Development notes

- Keep shared LVGL state on the heap only when the matching object registers
  an `LV_EVENT_DELETE` cleanup callback.
- Free user-data allocations through LVGL event callbacks; do not rely on
  garbage collection.
- Use `lv_obj_t` pointers and LVGL event callbacks consistently with existing
  page implementations.
- Keep geometry coordinates finite; shape/text helpers guard invalid and
  zero-sized inputs.
- Regenerate `generated_pages.hpp` and `src/icons/` after changing those
  generated inputs.
- The serial monitor is useful for startup, touch/navigation, bounds, stroke,
  and scaling diagnostics.
