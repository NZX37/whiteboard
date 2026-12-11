import { convertLength, readMultilayerSvg, textLine } from "vpype-js";
import { loadFont } from "vpype-js/fonts";
import type { Stroke, StrokeLayer } from "./trace-geometry.ts";

export type plotterpoint = { x: number; y: number; pen: boolean };

type SvgTextStyle = { fontSize: number; anchor: "start" | "middle" | "end"; letterSpacing: number };
type SvgTextChunk = { anchor: SvgTextStyle["anchor"]; width: number };
type SvgTextRun = {
  text: string;
  x: number;
  y: number;
  style: SvgTextStyle;
  chunkIndex: number;
  parent: Element;
};
type SvgTextCursor = { x: number; y: number; chunkIndex: number; anchor: SvgTextStyle["anchor"] };

const SVG_LENGTH_RE = /^([+-]?(?:\d+\.?\d*|\.\d+)(?:e[+-]?\d+)?)\s*([a-z%]*)$/i;
const SVG_POSITION_SEPARATOR_RE = /[\s,]+/;
const SVG_TEXT_WHITESPACE_RE = /[\t\n\r ]+/g;
const SVG_TEXT_ANCHOR_RE = /^(start|middle|end)$/;
const SVG_TEXT_DEFAULT_STYLE: SvgTextStyle = { fontSize: 16, anchor: "start", letterSpacing: 0 };
// futural glyphs use y=9 as the baseline in font coordinates.
const HERSHEY_FUTURAL_BASELINE = 10;

function parseSvgTextLength(value: string, fontSize: number, allowPercentage = false): number {
  const match = SVG_LENGTH_RE.exec(value.trim());
  if (!match) throw new Error(`Unsupported SVG text length: ${value}`);
  const amount = Number(match[1]);
  if (!Number.isFinite(amount)) throw new Error(`Invalid SVG text length: ${value}`);
  const unit = match[2].toLowerCase();
  switch (unit) {
    case "":
    case "px":
      return amount;
    case "em":
      return amount * fontSize;
    case "ex":
      return amount * fontSize * 0.5;
    case "%":
      if (allowPercentage) return amount * fontSize / 100;
      throw new Error(`Percentage SVG text positions are not supported: ${value}`);
    case "in":
    case "cm":
    case "mm":
    case "pt":
    case "pc":
      return convertLength(value);
    default:
      throw new Error(`Unsupported SVG text length unit: ${unit}`);
  }
}

function svgTextStyle(element: Element, inherited: SvgTextStyle): SvgTextStyle {
  const declarations = new Map<string, string>();
  const styleAttribute = element.getAttribute("style");
  if (styleAttribute) {
    for (const declaration of styleAttribute.split(";")) {
      const separatorIndex = declaration.indexOf(":");
      if (separatorIndex >= 0) {
        declarations.set(
          declaration.slice(0, separatorIndex).trim(),
          declaration.slice(separatorIndex + 1).trim()
        );
      }
    }
  }
  const property = (name: string): string | null =>
    declarations.get(name) ?? element.getAttribute(name);
  const fontSizeValue = property("font-size");
  let fontSize = inherited.fontSize;
  if (fontSizeValue && fontSizeValue !== "inherit") {
    if (fontSizeValue === "larger") fontSize *= 1.2;
    else if (fontSizeValue === "smaller") fontSize *= 0.8;
    else fontSize = parseSvgTextLength(fontSizeValue, inherited.fontSize, true);
  }
  if (!Number.isFinite(fontSize) || fontSize < 0) {
    throw new Error(`Invalid SVG text font size: ${fontSizeValue}`);
  }
  const anchorValue = property("text-anchor")?.trim();
  let anchor = inherited.anchor;
  if (anchorValue && anchorValue !== "inherit") {
    if (!SVG_TEXT_ANCHOR_RE.test(anchorValue)) {
      throw new Error(`Unsupported SVG text-anchor value: ${anchorValue}`);
    }
    anchor = anchorValue as SvgTextStyle["anchor"];
  }
  const letterSpacingValue = property("letter-spacing");
  const letterSpacing = !letterSpacingValue || letterSpacingValue === "normal" || letterSpacingValue === "inherit"
    ? inherited.letterSpacing
    : parseSvgTextLength(letterSpacingValue, fontSize, true);
  if (!Number.isFinite(letterSpacing)) {
    throw new Error(`Invalid SVG letter spacing: ${letterSpacingValue}`);
  }
  return { fontSize, anchor, letterSpacing };
}

function applySvgTextPosition(element: Element, cursor: SvgTextCursor, style: SvgTextStyle): boolean {
  let startsTextChunk = false;
  for (const name of ["x", "y", "dx", "dy"]) {
    const value = element.getAttribute(name);
    if (!value) continue;
    const values = value.trim().split(SVG_POSITION_SEPARATOR_RE).filter(Boolean);
    if (values.length > 1) {
      throw new Error(`Per-character SVG text positions are not supported (${name}).`);
    }
    const firstValue = values[0];
    if (!firstValue) continue;
    const amount = parseSvgTextLength(firstValue, style.fontSize);
    if (name === "x") {
      cursor.x = amount;
      startsTextChunk = true;
    } else if (name === "y") {
      cursor.y = amount;
      startsTextChunk = true;
    } else if (name === "dx") cursor.x += amount;
    else cursor.y += amount;
  }
  return startsTextChunk;
}

function svgTextRunWidth(text: string, style: SvgTextStyle, font: Awaited<ReturnType<typeof loadFont>>): number {
  if (style.fontSize === 0) return 0;
  const scale = style.fontSize / font.maxHeight;
  const spacing = style.letterSpacing / scale;
  let width = 0;
  for (const character of text) {
    const glyph = font.glyphs[character.charCodeAt(0) - 32];
    if (glyph) width += glyph.rt - glyph.lt + spacing;
  }
  return width * scale;
}

function copySvgAttributes(source: Element, target: Element): void {
  for (const attribute of Array.from(source.attributes)) {
    if (attribute.namespaceURI) target.setAttributeNS(attribute.namespaceURI, attribute.name, attribute.value);
    else target.setAttribute(attribute.name, attribute.value);
  }
}

function hersheyTextSvg(
  parsedSvg: Document,
  font: Awaited<ReturnType<typeof loadFont>>
): string {
  const textElements = Array.from(parsedSvg.getElementsByTagNameNS("*", "text"));
  const namespace = parsedSvg.documentElement.namespaceURI ?? "http://www.w3.org/2000/svg";

  for (const textElement of textElements) {
    if (!textElement.parentNode) continue;
    const ancestry: Element[] = [];
    for (let ancestor = textElement.parentElement; ancestor; ancestor = ancestor.parentElement) {
      ancestry.unshift(ancestor);
    }
    let inheritedStyle = SVG_TEXT_DEFAULT_STYLE;
    for (const ancestor of ancestry) inheritedStyle = svgTextStyle(ancestor, inheritedStyle);

    const runs: SvgTextRun[] = [];
    const chunks: SvgTextChunk[] = [];
    const cursor: SvgTextCursor = { x: 0, y: 0, chunkIndex: -1, anchor: "start" };
    const output = parsedSvg.createElementNS(namespace, "g");
    copySvgAttributes(textElement, output);

    const beginChunk = (anchor: SvgTextStyle["anchor"]): void => {
      chunks.push({ anchor, width: 0 });
      cursor.chunkIndex = chunks.length - 1;
      cursor.anchor = anchor;
    };

    const visit = (element: Element, parent: Element, parentStyle: SvgTextStyle, isTextRoot = false): void => {
      if (element.hasAttribute("textLength") || element.hasAttribute("lengthAdjust") || element.hasAttribute("rotate")) {
        throw new Error("SVG textLength, lengthAdjust, and rotate attributes are not supported.");
      }
      const style = svgTextStyle(element, parentStyle);
      const group = isTextRoot ? parent : parsedSvg.createElementNS(namespace, "g");
      if (!isTextRoot) {
        copySvgAttributes(element, group);
        parent.appendChild(group);
      }
      const startsTextChunk = applySvgTextPosition(element, cursor, style);
      if (startsTextChunk || cursor.chunkIndex < 0 || cursor.anchor !== style.anchor) beginChunk(style.anchor);

      for (const child of Array.from(element.childNodes)) {
        if (child.nodeType === Node.TEXT_NODE) {
          let text = (child.nodeValue ?? "").replace(SVG_TEXT_WHITESPACE_RE, " ");
          if (!runs.length) text = text.replace(/^ /, "");
          if (!text) continue;
          for (const character of text) {
            if (character.charCodeAt(0) > 127) {
              const codePoint = character.codePointAt(0)?.toString(16).toUpperCase().padStart(4, "0");
              throw new Error(`SVG text contains a character unsupported by Hershey Simplex (U+${codePoint}).`);
            }
          }
          if (cursor.chunkIndex < 0 || cursor.anchor !== style.anchor) beginChunk(style.anchor);
          const width = svgTextRunWidth(text, style, font);
          runs.push({ text, x: cursor.x, y: cursor.y, style, chunkIndex: cursor.chunkIndex, parent: group });
          chunks[cursor.chunkIndex].width += width;
          cursor.x += width;
        } else if (child instanceof Element) {
          if (child.localName !== "tspan") {
            throw new Error(`SVG <${child.localName}> inside text is not supported.`);
          }
          visit(child, group, style);
        }
      }
    };

    visit(textElement, output, inheritedStyle, true);
    for (const run of runs) {
      const chunk = chunks[run.chunkIndex];
      if (run.style.fontSize === 0) continue;
      const anchorOffset = chunk.anchor === "middle"
        ? chunk.width / 2
        : chunk.anchor === "end" ? chunk.width : 0;
      const lineCollection = textLine(run.text, font, {
        size: run.style.fontSize,
        spacing: run.style.letterSpacing / (run.style.fontSize / font.maxHeight)
      });
      const baselineOffset = HERSHEY_FUTURAL_BASELINE * run.style.fontSize / font.maxHeight;
      for (const line of lineCollection.lines) {
        const points: string[] = [];
        for (let index = 0; index < line.length; index += 2) {
          points.push(`${run.x - anchorOffset + line[index]},${run.y - baselineOffset + line[index + 1]}`);
        }
        const polyline = parsedSvg.createElementNS(namespace, "polyline");
        polyline.setAttribute("points", points.join(" "));
        run.parent.appendChild(polyline);
      }
    }
    textElement.parentNode.replaceChild(output, textElement);
  }
  return new XMLSerializer().serializeToString(parsedSvg);
}

async function svgToStrokeLayers(svg: string): Promise<StrokeLayer[]> {
  const parsedSvg = new DOMParser().parseFromString(svg, "image/svg+xml");
  if (parsedSvg.getElementsByTagName("parsererror").length > 0) {
    throw new Error("The SVG could not be parsed.");
  }
  const svgWithStrokes = parsedSvg.getElementsByTagNameNS("*", "text").length > 0
    ? hersheyTextSvg(parsedSvg, await loadFont("futural"))
    : svg;
  const doc = readMultilayerSvg(svgWithStrokes, convertLength("1mm"));
  const strokeLayers: StrokeLayer[] = [];
  for (const [, layer] of doc.layers) {
    const strokes: Stroke[] = [];
    for (const line of layer.lines) {
      if (line.length < 4) continue;
      const stroke: Stroke = [];
      for (let i = 0; i < line.length; i += 2) {
        stroke.push({ x: line[i], y: line[i + 1], pen: i > 0 });
      }
      strokes.push(stroke);
    }
    if (strokes.length) strokeLayers.push(strokes);
  }
  return strokeLayers;
}

export async function traceFile(file: File): Promise<StrokeLayer[]> {
  return svgToStrokeLayers(await file.text());
}

export function encodePoints(points: plotterpoint[]): Uint8Array {
  const bytes: number[] = [];
  let accumulator = 0;
  let bits = 0;
  let previousX = 0;
  let previousY = 0;

  for (const point of points) {
    const deltaX = point.x - previousX;
    const deltaY = point.y - previousY;
    if (deltaX < -4096 || deltaX > 4095 || deltaY < -4096 || deltaY > 4095) {
      throw new Error("A point move exceeds the signed 13-bit range (-4096 to 4095 mm). Adjust the scale or path.");
    }

    const fields = [
      [deltaX, 13],
      [deltaY, 13],
      [point.pen ? 1 : 0, 1]
    ];

    for (const [value, width] of fields) {
      const encodedValue = value < 0 ? (1 << width) + value : value;
      for (let bit = width - 1; bit >= 0; bit--) {
        accumulator = (accumulator << 1) | ((encodedValue >> bit) & 1);
        bits++;
        if (bits === 8) {
          bytes.push(accumulator);
          accumulator = 0;
          bits = 0;
        }
      }
      previousX = point.x;
      previousY = point.y;
    }
  }

  if (bits) bytes.push(accumulator << (8 - bits));
  return new Uint8Array(bytes);
}
