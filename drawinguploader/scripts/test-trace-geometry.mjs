import assert from "node:assert/strict";
import test from "node:test";
import { convertLength, readMultilayerSvg, textLine } from "vpype-js";
import { loadFont } from "vpype-js/fonts";
import { mergeAndSortStrokeLayers, normalizeStrokeLayers } from "../src/trace-geometry.ts";

const font = await loadFont("futural");
const svgWidth = 645.86462;
const svgHeight = 135.64548;

function textStrokeLayers(text) {
  const size = 12;
  const baselineOffset = 9 * size / font.maxHeight;
  const polylines = textLine(text, font, { size }).lines.map((line) => {
    const points = [];
    for (let index = 0; index < line.length; index += 2) {
      points.push(`${223.34357 + line[index]},${192.32965 + line[index + 1] - baselineOffset}`);
    }
    return `<polyline points="${points.join(" ")}"/>`;
  }).join("");
  const svg = `<svg xmlns="http://www.w3.org/2000/svg" width="${svgWidth}" height="${svgHeight}"><g transform="translate(-10,-94.804848)">${polylines}</g></svg>`;
  const document = readMultilayerSvg(svg, convertLength("1mm"));
  return [...document.layers.values()].map((layer) => layer.lines.map((line) => {
    const stroke = [];
    for (let index = 0; index < line.length; index += 2) {
      stroke.push({ x: line[index], y: line[index + 1], pen: index > 0 });
    }
    return stroke;
  }));
}

test("calibrated 1 mm tolerance preserves 12 px ti and alphabetic strokes", () => {
  const pixelsPerMm = 100 / (1000 * 10);
  for (const [text, expectedStrokes] of [["ti", 4], ["alphabetic", 17]]) {
    const rawLayers = textStrokeLayers(text);
    assert.equal(rawLayers.flat().length, expectedStrokes);
    assert.ok(mergeAndSortStrokeLayers(rawLayers, convertLength("1mm")).length < expectedStrokes);

    const normalizedLayers = normalizeStrokeLayers(rawLayers, svgWidth, svgHeight);
    const merged = mergeAndSortStrokeLayers(normalizedLayers, pixelsPerMm);
    assert.equal(merged.length, expectedStrokes);
    assert.ok(merged.every((stroke) => stroke[0].pen === false));
  }
});

test("calibrated merging still joins endpoints within 1 mm", () => {
  const closeStrokes = [[
    [{ x: 0, y: 0, pen: false }, { x: 10, y: 0, pen: true }],
    [{ x: 10.5, y: 0, pen: false }, { x: 20, y: 0, pen: true }]
  ]];

  assert.equal(mergeAndSortStrokeLayers(closeStrokes, 1).length, 1);
});
