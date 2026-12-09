import { convertLength, readMultilayerSvg, textLine } from "vpype-js";
import { loadFont } from "vpype-js/fonts";
import { mergeAndSortStrokeLayers, normalizeStrokeLayers } from "./trace-geometry.js";

type Point = { x: number; y: number; pen: boolean };
type Stroke = Point[];
type StrokeLayer = Stroke[];
type AutoPointRef = { strokeIndex: number; pointIndex: number };
type ScaleCalibration = { pixelsPerMm: number };
const SCALE_HANDLE_HIT_RADIUS = 22;
type SerialWriter = { write(data: Uint8Array): Promise<void>; releaseLock(): void };
type SerialPort = {
  open(options: { baudRate: number }): Promise<void>;
  writable: { getWriter(): SerialWriter } | null;
};
type SerialApi = { requestPort(): Promise<SerialPort> };

function byId<T extends HTMLElement>(id: string): T {
  const element = document.getElementById(id);
  if (!element) throw new Error(`Missing page element: ${id}`);
  return element as T;
};

const canvas = byId<HTMLCanvasElement>("canvas");
const context = canvas.getContext("2d");
if (!context) throw new Error("Canvas rendering is unavailable in this browser.");

const ui = {
  appStatus: byId("appStatus"),
  previewTitle: byId("previewTitle"),
  previewCaption: byId("previewCaption"),
  imageInfo: byId("imageInfo"),
  empty: byId("empty"),
  fileInput: byId<HTMLInputElement>("fileInput"),
  chooseFile: byId("chooseFile"),
  traceButton: byId<HTMLButtonElement>("traceButton"),
  scaleButton: byId<HTMLButtonElement>("scaleButton"),
  snapScaleCheckbox: byId<HTMLInputElement>("snapScaleCheckbox"),
  editAutoButton: byId<HTMLButtonElement>("editAutoButton"),
  autoEditHint: byId("autoEditHint"),
  scaleLength: byId<HTMLInputElement>("scaleLength"),
  scaleStatus: byId("scaleStatus"),
  pointCount: byId("pointCount"),
  streamSize: byId("streamSize"),
  connectButton: byId<HTMLButtonElement>("connectButton"),
  sendButton: byId<HTMLButtonElement>("sendButton"),
  downloadButton: byId<HTMLButtonElement>("downloadButton"),
  message: byId("message"),
  progressBar: byId<HTMLElement>("progressBar"),
  rotateButton: byId<HTMLButtonElement>("rotateButton"),
  flipXButton: byId<HTMLButtonElement>("flipXButton"),
  flipYButton: byId<HTMLButtonElement>("flipYButton"),
  zoomInButton: byId<HTMLButtonElement>("zoomInButton"),
  zoomOutButton: byId<HTMLButtonElement>("zoomOutButton"),
  zoomReadout: byId<HTMLButtonElement>("zoomReadout")
};

const state: {
  file: File | null;
  image: HTMLImageElement | null;
  imageUrl: string | null;
  autoStrokes: Stroke[];
  autoEditStrokes: Stroke[] | null;
  autoEditMode: boolean;
  draggedAutoPoint: AutoPointRef | null;
  hoveredAutoPoint: AutoPointRef | null;
  autoTracePixelsPerMm: number | null;
  autoTracing: boolean;
  autoTraceGeneration: number;
  rotation: number;
  flipX: boolean;
  flipY: boolean;
  zoom: number;
  panX: number;
  panY: number;
  panning: boolean;
  panOrigin: { x: number; y: number; panX: number; panY: number } | null;
  scaleLine: { a: { x: number; y: number }; b: { x: number; y: number } } | null;
  scaleMode: boolean;
  snapScaleLine: boolean;
  draggedHandle: "a" | "b" | null;
  encoded: Uint8Array | null;
  port: SerialPort | null;
} = {
  file: null,
  image: null,
  imageUrl: null,
  autoStrokes: [],
  autoEditStrokes: null,
  autoEditMode: false,
  draggedAutoPoint: null,
  hoveredAutoPoint: null,
  autoTracePixelsPerMm: null,
  autoTracing: false,
  autoTraceGeneration: 0,
  rotation: 0,
  flipX: false,
  flipY: false,
  zoom: 1,
  panX: 0,
  panY: 0,
  panning: false,
  panOrigin: null,
  scaleLine: null,
  scaleMode: false,
  snapScaleLine: false,
  draggedHandle: null,
  encoded: null,
  port: null
};

function setMessage(text: string, kind = ""): void {
  ui.message.textContent = text;
  ui.message.className = `message ${kind}`.trim();
}

function setStatus(text: string): void {
  ui.appStatus.textContent = text;
}

function invalidateBitstream(): void {
  state.encoded = null;
  ui.sendButton.disabled = !state.file;
  ui.downloadButton.disabled = !state.file;
}

function setWorkflowStep(active: number): void {
  document.querySelectorAll<HTMLElement>(".workflow li").forEach((item) => {
    const number = Number(item.dataset.step);
    item.classList.toggle("active", number === active);
    item.classList.toggle("done", number < active);
  });
}

function imageSize(): { width: number; height: number } {
  if (!state.image) return { width: 0, height: 0 };
  return {
    width: state.image.naturalWidth || state.image.width,
    height: state.image.naturalHeight || state.image.height
  };
}

function transformedSize(width: number, height: number): { width: number; height: number } {
  return state.rotation % 180 === 0
    ? { width, height }
    : { width: height, height: width };
}

function view(): { width: number; height: number; scale: number; image: { width: number; height: number }; transformed: { width: number; height: number } } {
  const rect = byId("stage").getBoundingClientRect();
  const image = imageSize();
  const transformed = transformedSize(image.width, image.height);
  const availableWidth = rect.width - 64;
  const availableHeight = rect.height - 64;
  const widthScale = availableWidth / transformed.width;
  const heightScale = availableHeight / transformed.height;
  const fitScale = Math.min(widthScale, heightScale);
  const zoomedScale = fitScale * state.zoom;
  const scale = Math.max(zoomedScale, 0.001);
  return {
    width: rect.width,
    height: rect.height,
    scale,
    image,
    transformed
  };
}

function rotatePoint(x: number, y: number, width: number, height: number): { x: number; y: number } {
  let point: { x: number; y: number };
  if (state.rotation === 90) point = { x: height - y, y: x };
  else if (state.rotation === 180) point = { x: width - x, y: height - y };
  else if (state.rotation === 270) point = { x: y, y: width - x };
  else point = { x, y };
  const transformed = transformedSize(width, height);
  if (state.flipX) point.x = transformed.width - point.x;
  if (state.flipY) point.y = transformed.height - point.y;
  return point;
}

function toScreen(x: number, y: number, v: ReturnType<typeof view>): { x: number; y: number } {
  const point = rotatePoint(x, y, v.image.width, v.image.height);
  return {
    x: v.width / 2 + state.panX + (point.x - v.transformed.width / 2) * v.scale,
    y: v.height / 2 + state.panY + (point.y - v.transformed.height / 2) * v.scale
  };
}

function fromScreen(x: number, y: number, v: ReturnType<typeof view>): { x: number; y: number } {
  let tx = (x - v.width / 2 - state.panX) / v.scale + v.transformed.width / 2;
  let ty = (y - v.height / 2 - state.panY) / v.scale + v.transformed.height / 2;
  if (state.flipX) tx = v.transformed.width - tx;
  if (state.flipY) ty = v.transformed.height - ty;
  if (state.rotation === 90) return { x: ty, y: v.image.height - tx };
  if (state.rotation === 180) return { x: v.image.width - tx, y: v.image.height - ty };
  if (state.rotation === 270) return { x: v.image.width - ty, y: tx };
  return { x: tx, y: ty };
}

function visibleStrokes(): Stroke[] {
  return state.autoEditStrokes ?? state.autoStrokes;
}

function nearestAutoPoint(
  screenX: number,
  screenY: number,
  v: ReturnType<typeof view>,
  radius: number
): AutoPointRef | null {
  const strokes = state.autoEditStrokes;
  if (!strokes) return null;
  let nearest: AutoPointRef | null = null;
  let nearestDistance = radius;
  strokes.forEach((stroke, strokeIndex) => {
    stroke.forEach((point, pointIndex) => {
      const screen = toScreen(point.x, point.y, v);
      const distance = Math.hypot(screen.x - screenX, screen.y - screenY);
      if (distance <= nearestDistance) {
        nearestDistance = distance;
        nearest = { strokeIndex, pointIndex };
      }
    });
  });
  return nearest;
}

function moveAutoPoint(ref: AutoPointRef, point: { x: number; y: number }): void {
  const stroke = state.autoEditStrokes?.[ref.strokeIndex];
  if (!stroke?.length) return;
  const lastIndex = stroke.length - 1;
  const isClosed = lastIndex > 0 &&
    Math.hypot(stroke[0].x - stroke[lastIndex].x, stroke[0].y - stroke[lastIndex].y) < 0.001;
  const movePoint = (index: number) => {
    const original = stroke[index];
    stroke[index] = { ...point, pen: original.pen };
  };
  movePoint(ref.pointIndex);
  if (isClosed && (ref.pointIndex === 0 || ref.pointIndex === lastIndex)) {
    movePoint(ref.pointIndex === 0 ? lastIndex : 0);
  }
}

function draw(): void {
  if (!state.image) return;
  const v = view();
  const ratio = window.devicePixelRatio || 1;
  canvas.width = Math.round(v.width * ratio);
  canvas.height = Math.round(v.height * ratio);
  context!.setTransform(ratio, 0, 0, ratio, 0, 0);
  context!.clearRect(0, 0, v.width, v.height);

  const imageLeft = v.width / 2 + state.panX - v.transformed.width * v.scale / 2;
  const imageTop = v.height / 2 + state.panY - v.transformed.height * v.scale / 2;
  const imageWidth = v.transformed.width * v.scale;
  const imageHeight = v.transformed.height * v.scale;
  context!.fillStyle = "#fff";
  context!.fillRect(imageLeft, imageTop, imageWidth, imageHeight);

  const checkerSize = 2;
  const visibleLeft = Math.max(0, imageLeft);
  const visibleTop = Math.max(0, imageTop);
  const visibleRight = Math.min(v.width, imageLeft + imageWidth);
  const visibleBottom = Math.min(v.height, imageTop + imageHeight);
  const firstColumn = Math.floor((visibleLeft - imageLeft) / checkerSize);
  const firstRow = Math.floor((visibleTop - imageTop) / checkerSize);
  const lastColumn = Math.ceil((visibleRight - imageLeft) / checkerSize);
  const lastRow = Math.ceil((visibleBottom - imageTop) / checkerSize);
  context!.fillStyle = "#000";
  for (let row = firstRow; row < lastRow; row++) {
    for (let column = firstColumn; column < lastColumn; column++) {
      if ((row + column) % 2 !== 0) continue;
      const x = imageLeft + column * checkerSize;
      const y = imageTop + row * checkerSize;
      context!.fillRect(x, y, checkerSize, checkerSize);
    }
  }

  context!.save();
  context!.translate(imageLeft, imageTop);
  context!.scale(v.scale, v.scale);
  context!.translate(state.flipX ? v.transformed.width : 0, state.flipY ? v.transformed.height : 0);
  context!.scale(state.flipX ? -1 : 1, state.flipY ? -1 : 1);
  if (state.rotation === 90) {
    context!.translate(v.image.height, 0);
    context!.rotate(Math.PI / 2);
  } else if (state.rotation === 180) {
    context!.translate(v.image.width, v.image.height);
    context!.rotate(Math.PI);
  } else if (state.rotation === 270) {
    context!.translate(0, v.image.width);
    context!.rotate(-Math.PI / 2);
  }
  context!.drawImage(state.image, 0, 0, v.image.width, v.image.height);
  context!.restore();

  context!.save();
  context!.lineWidth = 4;
  context!.strokeStyle = "#000";
  context!.lineCap = "round";
  context!.lineJoin = "round";
  for (const stroke of visibleStrokes()) {
    if (!stroke.length) continue;
    context!.beginPath();
    stroke.forEach((point, index) => {
      const screen = toScreen(point.x, point.y, v);
      if (index === 0 || !point.pen) context!.moveTo(screen.x, screen.y);
      else context!.lineTo(screen.x, screen.y);
    });
    context!.stroke();
  }
  context!.lineWidth = 1.5;
  context!.strokeStyle = "#fff";
  for (const stroke of visibleStrokes()) {
    if (!stroke.length) continue;
    context!.beginPath();
    stroke.forEach((point, index) => {
      const screen = toScreen(point.x, point.y, v);
      if (index === 0 || !point.pen) context!.moveTo(screen.x, screen.y);
      else context!.lineTo(screen.x, screen.y);
    });
    context!.stroke();
  }
  if (state.autoEditMode && state.hoveredAutoPoint) {
    const point = state.autoEditStrokes?.[state.hoveredAutoPoint.strokeIndex]?.[state.hoveredAutoPoint.pointIndex];
    if (point) {
      const screen = toScreen(point.x, point.y, v);
      context!.beginPath();
      context!.arc(screen.x, screen.y, 6, 0, Math.PI * 2);
      context!.fillStyle = "#fff";
      context!.fill();
      context!.lineWidth = 2;
      context!.strokeStyle = "#000";
      context!.stroke();
    }
  }
  context!.restore();

  if (state.scaleLine) {
    const a = toScreen(state.scaleLine.a.x, state.scaleLine.a.y, v);
    const b = toScreen(state.scaleLine.b.x, state.scaleLine.b.y, v);
    context!.save();
    context!.setLineDash([6, 5]);
    context!.strokeStyle = "#000";
    context!.lineWidth = 4;
    context!.beginPath();
    context!.moveTo(a.x, a.y);
    context!.lineTo(b.x, b.y);
    context!.stroke();
    context!.setLineDash([]);
    context!.setLineDash([6, 5]);
    context!.strokeStyle = "#fff";
    context!.lineWidth = 1.5;
    context!.beginPath();
    context!.moveTo(a.x, a.y);
    context!.lineTo(b.x, b.y);
    context!.stroke();
    context!.setLineDash([]);
    for (const point of [a, b]) {
      context!.beginPath();
      context!.arc(point.x, point.y, 7, 0, Math.PI * 2);
      context!.fillStyle = "#000";
      context!.fill();
      context!.strokeStyle = "#fff";
      context!.lineWidth = 2;
      context!.stroke();
    }
    context!.restore();
  }
}

function stopAutoEditing(): void {
  state.autoEditMode = false;
  state.draggedAutoPoint = null;
  state.hoveredAutoPoint = null;
  canvas.style.cursor = "";
}

function resetAutoTraceEdits(): void {
  state.autoEditStrokes = null;
  stopAutoEditing();
}

function resetImageState(): void {
  state.autoTraceGeneration += 1;
  Object.assign(state, {
    autoStrokes: [],
    autoTracePixelsPerMm: null,
    autoTracing: false,
    scaleLine: null,
    scaleMode: false,
    snapScaleLine: false,
    rotation: 0,
    flipX: false,
    flipY: false,
    zoom: 1,
    panX: 0,
    panY: 0,
    panning: false,
    panOrigin: null,
    draggedHandle: null
  });
  resetAutoTraceEdits();
  invalidateBitstream();
}

function updateAutoEditControls(): void {
  const available = state.autoStrokes.length > 0;
  ui.editAutoButton.classList.toggle("hidden", !available);
  ui.editAutoButton.disabled = !available;
  ui.editAutoButton.textContent = state.autoEditMode ? "Done editing" : "Edit auto-trace path";
  ui.autoEditHint.classList.toggle("hidden", !available || !state.autoEditMode);
}

function updatePointSummary(): void {
  const strokes = visibleStrokes();
  const count = strokes.reduce((total, stroke) => total + stroke.length, 0);
  ui.pointCount.textContent = count ? count.toLocaleString() : "—";
  ui.streamSize.textContent = count ? `${Math.ceil(count * 27 / 8)} bytes` : "—";
}

function isCurrentTrace(generation: number): boolean {
  return generation === state.autoTraceGeneration;
}

function loadFile(file: File): void {
  const extension = file.name.split(".").pop()?.toLowerCase();
  if (extension !== "svg") {
    setMessage("Choose an SVG file.", "error");
    return;
  }
  if (state.imageUrl) URL.revokeObjectURL(state.imageUrl);
  const url = URL.createObjectURL(file);
  const image = new Image();
  image.onload = () => {
    state.file = file;
    state.image = image;
    state.imageUrl = url;
    resetImageState();
    ui.empty.classList.add("hidden");
    canvas.classList.remove("hidden");
    ui.rotateButton.disabled = false;
    ui.flipXButton.disabled = false;
    ui.flipYButton.disabled = false;
    ui.zoomInButton.disabled = false;
    ui.zoomOutButton.disabled = false;
    ui.zoomReadout.disabled = false;
    ui.traceButton.disabled = false;
    ui.scaleButton.disabled = false;
    ui.snapScaleCheckbox.disabled = true;
    ui.snapScaleCheckbox.checked = false;
    ui.scaleLength.disabled = false;
    ui.scaleStatus.textContent = "Not set";
    updateAutoEditControls();
    ui.connectButton.disabled = !("serial" in navigator);
    ui.imageInfo.textContent = `${file.name} | ${image.naturalWidth} × ${image.naturalHeight} px`;
    ui.previewTitle.textContent = "Artwork";
    ui.previewCaption.textContent = "Drag to pan | wheel to zoom";
    ui.zoomReadout.textContent = "100%";
    setMessage("");
    setStatus("Loaded");
    setWorkflowStep(2);
    updatePointSummary();
    draw();
  };
  image.onerror = () => {
    URL.revokeObjectURL(url);
    setMessage("This image could not be opened.", "error");
  };
  image.src = url;
}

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

async function traceFile(file: File): Promise<StrokeLayer[]> {
  return svgToStrokeLayers(await file.text());
}

async function autoTrace(): Promise<void> {
  if (state.autoTracing) return;
  if (!state.file) return;
  if (!state.scaleLine) {
    window.alert("Set the scale before tracing.");
    return;
  }
  let calibration: ScaleCalibration;
  try {
    calibration = getScaleCalibration();
  } catch (error) {
    setMessage(error instanceof Error ? error.message : "Set the scale before tracing.", "error");
    return;
  }
  const file = state.file;
  state.autoTraceGeneration++;
  const traceGeneration = state.autoTraceGeneration;
  state.autoTracing = true;
  state.scaleMode = false;
  ui.scaleStatus.textContent = "Set";
  ui.traceButton.disabled = true;
  ui.progressBar.style.width = "35%";
  setStatus("Tracing");
  setWorkflowStep(3);
  setMessage("Tracing artwork…");
  state.autoTracePixelsPerMm = null;
  invalidateBitstream();
  try {
    const strokeLayers = await traceFile(file);
    if (!isCurrentTrace(traceGeneration)) return;
    const size = imageSize();
    const normalizedLayers = normalizeStrokeLayers(strokeLayers, size.width, size.height);
    state.autoStrokes = mergeAndSortStrokeLayers(normalizedLayers, calibration.pixelsPerMm);
    resetAutoTraceEdits();
    if (!state.autoStrokes.length) throw new Error("No paths were found in this image.");
    state.autoTracePixelsPerMm = calibration.pixelsPerMm;
    updateAutoEditControls();
    ui.previewTitle.textContent = "Auto trace";
    ui.previewCaption.textContent = `${state.autoStrokes.reduce((n, stroke) => n + stroke.length, 0).toLocaleString()} points`;
    ui.progressBar.style.width = "100%";
    setMessage("Trace complete. Send or download when ready.", "success");
    setStatus("Traced");
    setWorkflowStep(4);
    updatePointSummary();
    draw();
  } catch (error) {
    if (!isCurrentTrace(traceGeneration)) return;
    setMessage(error instanceof Error ? error.message : "Could not trace this image.", "error");
    setStatus("Trace failed");
    ui.progressBar.style.width = "0";
  } finally {
    if (isCurrentTrace(traceGeneration)) {
      state.autoTracing = false;
      ui.traceButton.disabled = !state.file;
    }
  }
}

function transformedStrokes(): Stroke[] {
  const source = visibleStrokes();
  const size = imageSize();
  return source.map((stroke) => stroke.map((point) => ({
    ...rotatePoint(point.x, point.y, size.width, size.height),
    pen: point.pen
  })));
}

function getScaleCalibration(): ScaleCalibration {
  if (!state.scaleLine) throw new Error("Set a scale line on the image first.");
  const knownLengthCm = Number(ui.scaleLength.value);
  if (!Number.isFinite(knownLengthCm) || knownLengthCm <= 0) {
    throw new Error("Enter a known length greater than zero.");
  }
  const lineLength = Math.hypot(
    state.scaleLine.b.x - state.scaleLine.a.x,
    state.scaleLine.b.y - state.scaleLine.a.y
  );
  if (!Number.isFinite(lineLength) || lineLength < 1) {
    throw new Error("Move the scale endpoints farther apart.");
  }
  const pixelsPerMm = lineLength / (knownLengthCm * 10);
  if (!Number.isFinite(pixelsPerMm) || pixelsPerMm <= 0) {
    throw new Error("The scale calibration is invalid.");
  }
  return { pixelsPerMm };
}

function preparePoints(): Point[] {
  const calibration = getScaleCalibration();
  const strokes = transformedStrokes();
  if (!strokes.length) throw new Error("Run auto-trace first.");
  if (state.autoTracePixelsPerMm !== calibration.pixelsPerMm) {
    throw new Error("The scale changed after auto-tracing. Run auto-trace again to apply the 1 mm tolerances.");
  }
  let minX = Infinity;
  let minY = Infinity;
  for (const point of strokes.flat()) {
    minX = Math.min(minX, point.x);
    minY = Math.min(minY, point.y);
  }
  const codesPerPixel = 1 / calibration.pixelsPerMm;
  return strokes.flatMap((stroke) => stroke.map((point) => ({
    x: Math.round((point.x - minX) * codesPerPixel),
    y: Math.round((point.y - minY) * codesPerPixel),
    pen: point.pen
  })));
}

function encode(): Uint8Array {
  const points = preparePoints();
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
  state.encoded = new Uint8Array(bytes);
  ui.pointCount.textContent = points.length.toLocaleString();
  ui.streamSize.textContent = `${bytes.length} bytes`;
  ui.scaleStatus.textContent = `${knownLengthLabel()} cm`;
  ui.connectButton.disabled = !("serial" in navigator);
  ui.sendButton.disabled = false;
  ui.downloadButton.disabled = false;
  ui.progressBar.style.width = "100%";
  setMessage(`${points.length.toLocaleString()} points ready.`, "success");
  setStatus("Ready to send");
  setWorkflowStep(5);
  return state.encoded;
}

function knownLengthLabel(): string {
  return Number(ui.scaleLength.value).toFixed(2);
}

function setScaleLine(): void {
  const size = imageSize();
  state.scaleLine = {
    a: { x: size.width * 0.22, y: size.height * 0.5 },
    b: { x: size.width * 0.78, y: size.height * 0.5 }
  };
  state.scaleMode = true;
  state.hoveredAutoPoint = null;
  canvas.style.cursor = "";
  invalidateBitstream();
  ui.traceButton.disabled = !state.file;
  ui.snapScaleCheckbox.disabled = false;
  ui.snapScaleCheckbox.checked = state.snapScaleLine;
  ui.scaleStatus.textContent = "Adjust line";
  setWorkflowStep(2);
  setMessage("Adjust the endpoints, then enter the known length.");
  setStatus("Set scale");
  draw();
}

function snapEndpointTo15Degrees(
  anchor: { x: number; y: number },
  endpoint: { x: number; y: number }
): { x: number; y: number } {
  const deltaX = endpoint.x - anchor.x;
  const deltaY = endpoint.y - anchor.y;
  const length = Math.hypot(deltaX, deltaY);
  if (length === 0) return endpoint;

  const step = Math.PI / 12;
  const angle = Math.atan2(deltaY, deltaX);
  const snappedAngle = Math.round(angle / step) * step;
  return {
    x: anchor.x + Math.cos(snappedAngle) * length,
    y: anchor.y + Math.sin(snappedAngle) * length
  };
}

async function connectSerial(): Promise<void> {
  const serial = (navigator as Navigator & { serial?: SerialApi }).serial;
  if (!serial) {
    setMessage("Web Serial is unavailable in this browser. Download the .bin instead.", "error");
    return;
  }
  try {
    state.port = await serial.requestPort();
    await state.port.open({ baudRate: 115200 });
    setMessage("ESP32 connected at 115200 baud.", "success");
  } catch (error) {
    if (error instanceof Error && error.name !== "NotFoundError") setMessage(error.message, "error");
  }
}

async function sendBitstream(): Promise<void> {
  if (!state.encoded) {
    try {
      encode();
    } catch (error) {
      setMessage(error instanceof Error ? error.message : "Could not encode points.", "error");
      return;
    }
  }
  const writable = state.port?.writable;
  if (!writable || !state.encoded) {
    setMessage("Connect an ESP32 before sending.", "error");
    return;
  }
  const writer = writable.getWriter();
  try {
    await writer.write(state.encoded);
    setMessage("Bitstream sent.", "success");
    setStatus("Sent");
  } catch (error) {
    setMessage(error instanceof Error ? error.message : "Serial upload failed.", "error");
    setStatus("Send failed");
  } finally {
    writer.releaseLock();
  }
}

ui.chooseFile.addEventListener("click", () => ui.fileInput.click());
ui.fileInput.addEventListener("change", () => {
  const file = ui.fileInput.files?.[0];
  if (file) loadFile(file);
  ui.fileInput.value = "";
});
ui.traceButton.addEventListener("click", () => void autoTrace());
ui.editAutoButton.addEventListener("click", () => {
  if (!state.autoStrokes.length) return;
  if (!state.autoEditMode) {
    state.autoEditStrokes ??= state.autoStrokes.map((stroke) => stroke.map((point) => ({ ...point })));
    state.autoEditMode = true;
    canvas.style.cursor = "crosshair";
    setMessage("Drag a point to adjust the auto-traced path. Click elsewhere to pan.");
  } else {
    stopAutoEditing();
    setMessage("Auto-trace edits saved.");
  }
  updateAutoEditControls();
  draw();
});
ui.scaleButton.addEventListener("click", setScaleLine);
ui.snapScaleCheckbox.addEventListener("change", () => {
  if (!state.scaleLine) {
    ui.snapScaleCheckbox.checked = false;
    return;
  }
  state.snapScaleLine = ui.snapScaleCheckbox.checked;
  if (state.snapScaleLine) {
    state.scaleLine.b = snapEndpointTo15Degrees(state.scaleLine.a, state.scaleLine.b);
  }
  invalidateBitstream();
  setMessage(state.snapScaleLine ? "15° snapping on." : "15° snapping off.");
  draw();
});
ui.scaleLength.addEventListener("input", () => {
  invalidateBitstream();
  ui.scaleStatus.textContent = state.scaleLine ? (state.scaleMode ? "Adjust line" : "Set") : "Not set";
});
ui.connectButton.addEventListener("click", () => void connectSerial());
ui.sendButton.addEventListener("click", () => void sendBitstream());
ui.downloadButton.addEventListener("click", () => {
  let encoded: Uint8Array;
  try {
    encoded = state.encoded ?? encode();
  } catch (error) {
    setMessage(error instanceof Error ? error.message : "Could not encode points.", "error");
    return;
  }
  const blobBuffer = new ArrayBuffer(encoded.byteLength);
  new Uint8Array(blobBuffer).set(encoded);
  const url = URL.createObjectURL(new Blob([blobBuffer], { type: "application/octet-stream" }));
  const anchor = document.createElement("a");
  anchor.href = url;
  anchor.download = `${state.file?.name.replace(/\.[^.]+$/, "") ?? "drawing"}.bin`;
  anchor.click();
  URL.revokeObjectURL(url);
});
ui.rotateButton.addEventListener("click", () => {
  state.rotation = (state.rotation + 90) % 360;
  invalidateBitstream();
  draw();
});
ui.flipXButton.addEventListener("click", () => {
  state.flipX = !state.flipX;
  invalidateBitstream();
  draw();
});
ui.flipYButton.addEventListener("click", () => {
  state.flipY = !state.flipY;
  invalidateBitstream();
  draw();
});
function zoomAt(factor: number, x: number, y: number): void {
  if (!state.image) return;
  const before = view();
  const source = fromScreen(x, y, before);
  const oriented = rotatePoint(source.x, source.y, before.image.width, before.image.height);
  state.zoom = Math.max(0.25, Math.min(8, state.zoom * factor));
  const after = view();
  state.panX = x - after.width / 2 - (oriented.x - after.transformed.width / 2) * after.scale;
  state.panY = y - after.height / 2 - (oriented.y - after.transformed.height / 2) * after.scale;
  ui.zoomReadout.textContent = `${Math.round(state.zoom * 100)}%`;
  draw();
}

ui.zoomInButton.addEventListener("click", () => {
  const v = view();
  zoomAt(1.25, v.width / 2, v.height / 2);
});
ui.zoomOutButton.addEventListener("click", () => {
  const v = view();
  zoomAt(0.8, v.width / 2, v.height / 2);
});
ui.zoomReadout.addEventListener("click", () => {
  state.zoom = 1;
  state.panX = 0;
  state.panY = 0;
  ui.zoomReadout.textContent = "100%";
  draw();
});

canvas.addEventListener("pointerdown", (event) => {
  if (!state.image) return;
  const rect = canvas.getBoundingClientRect();
  const point = { x: event.clientX - rect.left, y: event.clientY - rect.top };
  const v = view();
  const isAdjustingScale = state.scaleMode && state.scaleLine !== null;
  if (state.scaleLine) {
    const a = toScreen(state.scaleLine.a.x, state.scaleLine.a.y, v);
    const b = toScreen(state.scaleLine.b.x, state.scaleLine.b.y, v);
    const da = Math.hypot(a.x - point.x, a.y - point.y);
    const db = Math.hypot(b.x - point.x, b.y - point.y);
    if (Math.min(da, db) <= SCALE_HANDLE_HIT_RADIUS) {
      state.draggedHandle = da < db ? "a" : "b";
      canvas.setPointerCapture(event.pointerId);
      event.preventDefault();
      return;
    }
  }
  if (isAdjustingScale && state.scaleLine) {
    state.scaleMode = false;
    ui.scaleStatus.textContent = "Set";
    setMessage("Scale set. Run auto-trace when ready.");
    setStatus("Scale set");
  }
  if (state.autoEditMode && !state.panning && !isAdjustingScale) {
    const nearest = nearestAutoPoint(point.x, point.y, v, 14);
    if (nearest) {
      state.hoveredAutoPoint = nearest;
      state.draggedAutoPoint = nearest;
      canvas.style.cursor = "grabbing";
      canvas.setPointerCapture(event.pointerId);
      event.preventDefault();
      draw();
      return;
    }
  }
  state.panning = true;
  state.panOrigin = { x: event.clientX, y: event.clientY, panX: state.panX, panY: state.panY };
  canvas.setPointerCapture(event.pointerId);
});

canvas.addEventListener("pointermove", (event) => {
  const rect = canvas.getBoundingClientRect();
  const point = { x: event.clientX - rect.left, y: event.clientY - rect.top };
  const v = view();
  if (state.draggedHandle && state.scaleLine) {
    const anchor = state.scaleLine[state.draggedHandle === "a" ? "b" : "a"];
    const endpoint = fromScreen(point.x, point.y, v);
    state.scaleLine[state.draggedHandle] = state.snapScaleLine
      ? snapEndpointTo15Degrees(anchor, endpoint)
      : endpoint;
    invalidateBitstream();
    draw();
    return;
  }
  if (state.draggedAutoPoint && state.autoEditStrokes) {
    moveAutoPoint(state.draggedAutoPoint, fromScreen(point.x, point.y, v));
    state.hoveredAutoPoint = state.draggedAutoPoint;
    canvas.style.cursor = "grabbing";
    invalidateBitstream();
    draw();
    return;
  }
  if (state.autoEditMode && !state.panning && !state.scaleMode) {
    const nearest = nearestAutoPoint(point.x, point.y, v, 14);
    if (
      nearest?.strokeIndex !== state.hoveredAutoPoint?.strokeIndex ||
      nearest?.pointIndex !== state.hoveredAutoPoint?.pointIndex
    ) {
      state.hoveredAutoPoint = nearest;
      canvas.style.cursor = nearest ? "grab" : "crosshair";
      draw();
    }
  }
  if (state.panning && state.panOrigin) {
    state.panX = state.panOrigin.panX + event.clientX - state.panOrigin.x;
    state.panY = state.panOrigin.panY + event.clientY - state.panOrigin.y;
    draw();
  }
});
canvas.addEventListener("pointerup", () => {
  state.draggedHandle = null;
  state.draggedAutoPoint = null;
  state.panning = false;
  state.panOrigin = null;
  if (state.autoEditMode) {
    canvas.style.cursor = state.hoveredAutoPoint ? "grab" : "crosshair";
  }
  updatePointSummary();
});
canvas.addEventListener("pointercancel", () => {
  state.draggedHandle = null;
  state.draggedAutoPoint = null;
  state.panning = false;
  state.panOrigin = null;
  if (state.autoEditMode) {
    canvas.style.cursor = state.hoveredAutoPoint ? "grab" : "crosshair";
  }
});
canvas.addEventListener("pointerleave", () => {
  const shouldRedraw = state.hoveredAutoPoint !== null;
  if (state.hoveredAutoPoint && !state.draggedAutoPoint) {
    state.hoveredAutoPoint = null;
    canvas.style.cursor = state.autoEditMode ? "crosshair" : "";
  }
  if (shouldRedraw) draw();
});
canvas.addEventListener("wheel", (event) => {
  event.preventDefault();
  const rect = canvas.getBoundingClientRect();
  zoomAt(event.deltaY < 0 ? 1.12 : 0.89, event.clientX - rect.left, event.clientY - rect.top);
}, { passive: false });

const stage = byId("stage");
stage.addEventListener("dragover", (event) => {
  event.preventDefault();
  stage.classList.add("dragging");
});
stage.addEventListener("dragleave", () => stage.classList.remove("dragging"));
stage.addEventListener("drop", (event) => {
  event.preventDefault();
  stage.classList.remove("dragging");
  const file = event.dataTransfer?.files[0];
  if (file) loadFile(file);
});
window.addEventListener("resize", draw);
