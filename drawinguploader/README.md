# Drawing Uploader

Static drawing uploader for tracing SVG artwork, setting a scale, and preparing a 27-bit point stream for an ESP32.

## Run locally

From the project directory:

```powershell
pnpm install
pnpm build
Start-Process .\dist\index.html
```

The build copies the static page and stylesheet into `dist/` and bundles the browser dependencies there. Open `dist/index.html` directly; no web server is started.

## Layout

- `src/` — static page, styles, and browser TypeScript
- `src/node/` — Node-only converter module
- `scripts/` — static build script
- `dist/` — generated static site, ignored by Git

## Use

1. Import an SVG using the file picker or drag-and-drop. For raster artwork, trace it in external software and export it as SVG first.
2. Set a known length by positioning the scale line and entering its length in centimeters.
3. Auto-trace the SVG and edit the traced path if needed.
4. Send the bitstream over Web Serial or download the `.bin` file. The stream is prepared automatically.

SVG `<text>` and nested `<tspan>` content is converted to single-stroke Hershey Simplex (`futural`) geometry before tracing. Font size, SVG-baseline x/y and dx/dy positioning, text anchors, and inherited SVG transforms are preserved. External CSS, `<textPath>`, per-character position lists, percentage positions, `textLength`, per-character rotation, and characters outside the bundled font's range are not supported. Unsupported text produces an error instead of being silently omitted.

Nearby path endpoints are merged with a 1 mm tolerance measured in calibrated drawing space, after coordinates are normalized to the SVG preview.

## Binary format

The `.bin` file is a headerless stream of 27-bit point records. Each record contains, in order:

1. **ΔX** — signed 13-bit two's-complement horizontal movement, in 1 mm units.
2. **ΔY** — signed 13-bit two's-complement vertical movement, in 1 mm units.
3. **PUD** — 1 pen-state bit: `0` lifts the pen while moving to this point; `1` draws to it.

The first point's delta is measured from `(0, 0)`. Each later point is relative to the preceding point, including moves between strokes while the pen is up. Before encoding, the drawing is scaled to millimeters, rounded to whole millimeters, and translated so its minimum X and Y are zero.

The signed delta range is `-4096` to `+4095` mm per axis per point. Encoding fails if any single move exceeds that range. Records are concatenated most-significant bit first. If the last record does not end on a byte boundary, the remaining low-order bits in the final byte are zero padding. For `N` points, the file size is `ceil(27 × N / 8)` bytes. There is no header or embedded point count; the receiver must know the number of points separately.

Web Serial availability depends on browser support and permissions.
