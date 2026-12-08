import { Buffer } from "buffer";
import potrace from "potrace";
import { convertLength, linesort, readMultilayerSvg } from "vpype-js";

type Point = { x: number; y: number; pen: boolean };
type Stroke = Point[];
type AutoPointRef = { strokeIndex: number; pointIndex: number };
type ScaleCalibration = { pixelsPerMm: number };
const RASTER_STEPS_MIN = 2;
const RASTER_STEPS_MAX = 5;
type SerialWriter = { write(data: Uint8Array): Promise<void>; releaseLock(): void };
type SerialPort = {
  open(options: { baudRate: number }): Promise<void>;
  writable: { getWriter(): SerialWriter } | null;
};
type SerialApi = { requestPort(): Promise<SerialPort> };

const byId = <T extends HTMLElement>(id: string): T => {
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
  autoMode: byId("autoMode"),
  manualMode: byId("manualMode"),
  traceButton: byId<HTMLButtonElement>("traceButton"),
  manualButton: byId<HTMLButtonElement>("manualButton"),
  scaleButton: byId<HTMLButtonElement>("scaleButton"),
  snapScaleCheckbox: byId<HTMLInputElement>("snapScaleCheckbox"),
  manualTools: byId("manualTools"),
  editAutoButton: byId<HTMLButtonElement>("editAutoButton"),
  autoEditHint: byId("autoEditHint"),
  straightLineCheckbox: byId<HTMLInputElement>("straightLineCheckbox"),
  manualHint: byId("manualHint"),
  undoManualButton: byId<HTMLButtonElement>("undoManualButton"),
  finishManualPathButton: byId<HTMLButtonElement>("finishManualPathButton"),
  rasterControls: byId("rasterControls"),
  rasterSensitivity: byId<HTMLInputElement>("rasterSensitivity"),
  rasterSensitivityValue: byId<HTMLOutputElement>("rasterSensitivityValue"),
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
  mode: "auto" | "manual";
  autoStrokes: Stroke[];
  autoEditStrokes: Stroke[] | null;
  autoEditMode: boolean;
  draggedAutoPoint: AutoPointRef | null;
  hoveredAutoPoint: AutoPointRef | null;
  autoTracePixelsPerMm: number | null;
  autoTraceRasterSensitivity: number | null;
  manualStrokes: Stroke[];
  tracing: boolean;
  manualLineMode: boolean;
  manualStrokeActive: boolean;
  manualCursor: { x: number; y: number } | null;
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
  mode: "auto",
  autoStrokes: [],
  autoEditStrokes: null,
  autoEditMode: false,
  draggedAutoPoint: null,
  hoveredAutoPoint: null,
  autoTracePixelsPerMm: null,
  autoTraceRasterSensitivity: null,
  manualStrokes: [],
  tracing: false,
  manualLineMode: true,
  manualStrokeActive: false,
  manualCursor: null,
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

function normalizedAutoStrokes(): Stroke[] {
  const points = state.autoStrokes.flat();
  if (!points.length) return [];
  let minX = Infinity;
  let maxX = -Infinity;
  let minY = Infinity;
  let maxY = -Infinity;
  for (const point of points) {
    minX = Math.min(minX, point.x);
    maxX = Math.max(maxX, point.x);
    minY = Math.min(minY, point.y);
    maxY = Math.max(maxY, point.y);
  }
  const size = imageSize();
  return state.autoStrokes.map((stroke) => stroke.map((point) => ({
    x: maxX === minX ? 0 : (point.x - minX) / (maxX - minX) * size.width,
    y: maxY === minY ? 0 : (point.y - minY) / (maxY - minY) * size.height,
    pen: point.pen
  })));
}

function visibleStrokes(): Stroke[] {
  return state.mode === "auto"
    ? state.autoEditStrokes ?? normalizedAutoStrokes()
    : state.manualStrokes;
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

  if (
    state.mode === "manual" &&
    state.tracing &&
    state.manualLineMode &&
    state.manualStrokeActive &&
    state.manualCursor
  ) {
    const activeStroke = state.manualStrokes[state.manualStrokes.length - 1];
    const lastPoint = activeStroke?.[activeStroke.length - 1];
    if (lastPoint) {
      const start = toScreen(lastPoint.x, lastPoint.y, v);
      const end = toScreen(state.manualCursor.x, state.manualCursor.y, v);
      context!.save();
      context!.lineCap = "round";
      context!.lineWidth = 5;
      context!.strokeStyle = "#000";
      context!.setLineDash([]);
      context!.beginPath();
      context!.moveTo(start.x, start.y);
      context!.lineTo(end.x, end.y);
      context!.stroke();
      context!.lineWidth = 1.5;
      context!.strokeStyle = "#fff";
      context!.setLineDash([6, 4]);
      context!.beginPath();
      context!.moveTo(start.x, start.y);
      context!.lineTo(end.x, end.y);
      context!.stroke();
      context!.restore();
    }
  }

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

function setMode(mode: "auto" | "manual"): void {
  state.mode = mode;
  if (mode !== "auto") {
    state.autoEditMode = false;
    state.draggedAutoPoint = null;
    state.hoveredAutoPoint = null;
    canvas.style.cursor = "";
  }
  if (mode !== "manual") {
    state.tracing = false;
    state.manualStrokeActive = false;
    state.manualCursor = null;
    ui.manualButton.textContent = "Start manual tracing";
  }
  invalidateBitstream();
  ui.autoMode.classList.toggle("selected", mode === "auto");
  ui.manualMode.classList.toggle("selected", mode === "manual");
  ui.traceButton.classList.toggle("hidden", mode !== "auto");
  ui.manualButton.classList.toggle("hidden", mode !== "manual");
  ui.traceButton.disabled = !state.file || mode !== "auto";
  ui.manualButton.disabled = !state.file || mode !== "manual";
  ui.previewCaption.textContent = state.file
    ? (mode === "auto" ? "Drag to pan · wheel to zoom" : "Drag to pan · start tracing to draw")
    : "";
  updateRasterControls();
  updateAutoEditControls();
  updateManualTools();
  updatePointSummary();
  draw();
}

function isRasterFile(file: File): boolean {
  return !file.name.toLowerCase().endsWith(".svg");
}

function updateRasterControls(): void {
  const visible = state.mode === "auto" && state.file !== null && isRasterFile(state.file);
  ui.rasterControls.classList.toggle("hidden", !visible);
  ui.rasterSensitivity.disabled = !visible;
}

function stepsFromSensitivity(sensitivity: number): number {
  return Math.round(
    RASTER_STEPS_MIN +
    (RASTER_STEPS_MAX - RASTER_STEPS_MIN) * sensitivity / 100
  );
}

function updateManualTools(): void {
  const manualActive = state.mode === "manual" && state.tracing;
  ui.manualTools.classList.toggle("hidden", !manualActive);
  ui.straightLineCheckbox.checked = state.manualLineMode;
  ui.straightLineCheckbox.disabled = !manualActive;
  ui.undoManualButton.disabled = state.manualStrokes.length === 0;
  ui.undoManualButton.textContent = state.manualLineMode
    ? (state.manualStrokeActive ? "Undo point" : "Undo path")
    : "Undo stroke";
  ui.finishManualPathButton.disabled = !state.manualStrokeActive;
  ui.manualHint.textContent = state.manualLineMode
    ? "Click vertices to draw straight segments. Finish path lifts the pen."
    : "Drag to draw freehand strokes.";
  if (manualActive) {
    ui.previewCaption.textContent = state.manualLineMode
      ? "Click vertices · wheel to zoom"
      : "Drag to draw · wheel to zoom";
  }
}

function updateAutoEditControls(): void {
  const available = state.mode === "auto" && state.autoStrokes.length > 0;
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

function loadFile(file: File): void {
  const extension = file.name.split(".").pop()?.toLowerCase();
  if (!extension || !["svg", "png", "jpg", "jpeg"].includes(extension)) {
    setMessage("Choose an SVG, PNG, JPG, or JPEG file.", "error");
    return;
  }
  if (state.imageUrl) URL.revokeObjectURL(state.imageUrl);
  const url = URL.createObjectURL(file);
  const image = new Image();
  image.onload = () => {
    state.file = file;
    state.image = image;
    state.imageUrl = url;
    state.autoStrokes = [];
    state.autoEditStrokes = null;
    state.autoEditMode = false;
    state.draggedAutoPoint = null;
    state.hoveredAutoPoint = null;
    canvas.style.cursor = "";
    state.autoTracePixelsPerMm = null;
    state.autoTraceRasterSensitivity = null;
    state.manualStrokes = [];
    state.manualStrokeActive = false;
    state.manualCursor = null;
    state.scaleLine = null;
    state.scaleMode = false;
    state.snapScaleLine = false;
    invalidateBitstream();
    state.rotation = 0;
    state.flipX = false;
    state.flipY = false;
    state.zoom = 1;
    state.panX = 0;
    state.panY = 0;
    state.tracing = false;
    ui.empty.classList.add("hidden");
    canvas.classList.remove("hidden");
    ui.rotateButton.disabled = false;
    ui.flipXButton.disabled = false;
    ui.flipYButton.disabled = false;
    ui.zoomInButton.disabled = false;
    ui.zoomOutButton.disabled = false;
    ui.zoomReadout.disabled = false;
    ui.traceButton.disabled = state.mode !== "auto";
    ui.manualButton.disabled = state.mode !== "manual";
    ui.scaleButton.disabled = false;
    ui.snapScaleCheckbox.disabled = true;
    ui.snapScaleCheckbox.checked = false;
    ui.scaleLength.disabled = false;
    ui.scaleStatus.textContent = "Not set";
    ui.manualButton.textContent = "Start manual tracing";
    ui.rasterSensitivityValue.value = `${ui.rasterSensitivity.value}%`;
    updateRasterControls();
    updateAutoEditControls();
    updateManualTools();
    ui.connectButton.disabled = !("serial" in navigator);
    ui.imageInfo.textContent = `${file.name} · ${image.naturalWidth} × ${image.naturalHeight} px`;
    ui.previewTitle.textContent = "Artwork";
    ui.previewCaption.textContent = state.mode === "auto" ? "Drag to pan · wheel to zoom" : "Drag to pan · start tracing to draw";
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

function convertPotraceFillToStroke(svg: string): string {
  return svg.replace(/<path\b([^>]*?)(\/?)>/gi, (_match, attributes: string, selfClosing: string) => {
    const clean = attributes
      .replace(/\sfill=(["']).*?\1/gi, "")
      .replace(/\sstroke=(["']).*?\1/gi, "");
    return `<path${clean} fill="none" stroke="black"${selfClosing}>`;
  });
}

function rasterAsPng(file: File): Promise<Buffer> {
  return new Promise((resolve, reject) => {
    const image = new Image();
    const url = URL.createObjectURL(file);
    image.onload = () => {
      URL.revokeObjectURL(url);
      const canvas = document.createElement("canvas");
      canvas.width = image.naturalWidth;
      canvas.height = image.naturalHeight;
      const context = canvas.getContext("2d");
      if (!context) {
        reject(new Error("Could not prepare the raster image."));
        return;
      }
      context.fillStyle = "#fff";
      context.fillRect(0, 0, canvas.width, canvas.height);
      context.drawImage(image, 0, 0);
      context.fillStyle = "#fff";
      context.fillRect(0, 0, canvas.width, 1);
      context.fillRect(0, canvas.height - 1, canvas.width, 1);
      context.fillRect(0, 0, 1, canvas.height);
      context.fillRect(canvas.width - 1, 0, 1, canvas.height);
      canvas.toBlob(async (blob) => {
        if (!blob) {
          reject(new Error("Could not convert the image to PNG."));
          return;
        }
        resolve(Buffer.from(await blob.arrayBuffer()));
      }, "image/png");
    };
    image.onerror = () => {
      URL.revokeObjectURL(url);
      reject(new Error("This raster image could not be decoded."));
    };
    image.src = url;
  });
}

function svgToStrokes(svg: string): Stroke[] {
  const doc = readMultilayerSvg(svg, convertLength("1mm"));
  const strokes: Stroke[] = [];
  for (const [, layer] of doc.layers) {
    linesort(layer, { twoOpt: true });
    for (const line of layer.lines) {
      if (line.length < 4) continue;
      const stroke: Stroke = [];
      for (let i = 0; i < line.length; i += 2) {
        stroke.push({ x: line[i], y: line[i + 1], pen: i > 0 });
      }
      strokes.push(stroke);
    }
  }
  return strokes;
}

async function traceFile(
  file: File,
  calibration: ScaleCalibration,
  rasterSteps: number
): Promise<Stroke[]> {
  let svg: string;
  if (file.name.toLowerCase().endsWith(".svg")) {
    svg = await file.text();
  } else {
    const png = await rasterAsPng(file);
    svg = await new Promise<string>((resolve, reject) => {
      potrace.posterize(
        png,
        {
          threshold: -1,
          steps: rasterSteps,
          rangeDistribution: "auto",
          turdSize: calibration.pixelsPerMm * calibration.pixelsPerMm,
          optCurve: true,
          optTolerance: calibration.pixelsPerMm,
          blackOnWhite: true
        },
        (error, result) => {
          if (error) reject(error);
          else resolve(result);
        }
      );
    });
    svg = convertPotraceFillToStroke(svg);
  }
  return svgToStrokes(svg);
}

async function autoTrace(): Promise<void> {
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
  state.scaleMode = false;
  state.tracing = false;
  ui.scaleStatus.textContent = "Set";
  ui.traceButton.disabled = true;
  ui.progressBar.style.width = "35%";
  setStatus("Tracing");
  setWorkflowStep(4);
  setMessage("Tracing artwork…");
  state.autoTracePixelsPerMm = null;
  state.autoTraceRasterSensitivity = null;
  invalidateBitstream();
  try {
    const rasterSensitivity = Number(ui.rasterSensitivity.value);
    const rasterSteps = stepsFromSensitivity(rasterSensitivity);
    state.autoStrokes = await traceFile(state.file, calibration, rasterSteps);
    state.autoEditStrokes = null;
    state.autoEditMode = false;
    state.draggedAutoPoint = null;
    state.hoveredAutoPoint = null;
    canvas.style.cursor = "";
    if (!state.autoStrokes.length) throw new Error("No paths were found in this image.");
    state.autoTracePixelsPerMm = calibration.pixelsPerMm;
    state.autoTraceRasterSensitivity = isRasterFile(state.file) ? rasterSensitivity : null;
    setMode("auto");
    ui.previewTitle.textContent = "Auto trace";
    ui.previewCaption.textContent = `${state.autoStrokes.reduce((n, stroke) => n + stroke.length, 0).toLocaleString()} points`;
    ui.progressBar.style.width = "100%";
    setMessage("Trace complete. Send or download when ready.", "success");
    setStatus("Traced");
    setWorkflowStep(4);
    updatePointSummary();
    draw();
  } catch (error) {
    setMessage(error instanceof Error ? error.message : "Could not trace this image.", "error");
    setStatus("Trace failed");
    ui.progressBar.style.width = "0";
  } finally {
    ui.traceButton.disabled = state.mode !== "auto";
  }
}

function optimizeStrokes(strokes: Stroke[]): Stroke[] {
  const pending = strokes.filter((stroke) => stroke.length).map((stroke) => stroke.slice());
  const ordered: Stroke[] = [];
  let current = { x: 0, y: 0 };
  while (pending.length) {
    let bestIndex = 0;
    let reverse = false;
    let bestDistance = Infinity;
    pending.forEach((stroke, index) => {
      const first = stroke[0];
      const last = stroke[stroke.length - 1];
      const toFirst = Math.hypot(first.x - current.x, first.y - current.y);
      const toLast = Math.hypot(last.x - current.x, last.y - current.y);
      if (toFirst < bestDistance) {
        bestDistance = toFirst;
        bestIndex = index;
        reverse = false;
      }
      if (toLast < bestDistance) {
        bestDistance = toLast;
        bestIndex = index;
        reverse = true;
      }
    });
    const stroke = pending.splice(bestIndex, 1)[0];
    if (reverse) stroke.reverse();
    ordered.push(stroke);
    current = stroke[stroke.length - 1];
  }
  return ordered;
}

function transformedStrokes(): Stroke[] {
  const source = state.mode === "auto" ? visibleStrokes() : optimizeStrokes(state.manualStrokes);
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
  if (!strokes.length) throw new Error(state.mode === "auto" ? "Run auto-trace first." : "Add a manual trace first.");
  if (state.mode === "auto" && state.autoTracePixelsPerMm !== calibration.pixelsPerMm) {
    throw new Error("The scale changed after auto-tracing. Run auto-trace again to apply the 1 mm tolerances.");
  }
  if (
    state.mode === "auto" &&
    state.file &&
    isRasterFile(state.file) &&
    state.autoTraceRasterSensitivity !== Number(ui.rasterSensitivity.value)
  ) {
    throw new Error("Raster sensitivity changed after auto-tracing. Run auto-trace again.");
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
  state.tracing = false;
  state.manualStrokeActive = false;
  state.manualCursor = null;
  invalidateBitstream();
  ui.traceButton.disabled = state.mode !== "auto";
  ui.manualButton.disabled = state.mode !== "manual";
  ui.snapScaleCheckbox.disabled = false;
  ui.snapScaleCheckbox.checked = state.snapScaleLine;
  ui.manualButton.textContent = "Start manual tracing";
  updateManualTools();
  ui.scaleStatus.textContent = "Adjust line";
  setWorkflowStep(3);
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
ui.autoMode.addEventListener("click", () => setMode("auto"));
ui.manualMode.addEventListener("click", () => setMode("manual"));
ui.traceButton.addEventListener("click", () => void autoTrace());
ui.editAutoButton.addEventListener("click", () => {
  if (!state.autoStrokes.length) return;
  if (!state.autoEditMode) {
    state.autoEditStrokes ??= normalizedAutoStrokes().map((stroke) => stroke.map((point) => ({ ...point })));
    state.autoEditMode = true;
    canvas.style.cursor = "crosshair";
    setMessage("Drag a point to adjust the auto-traced path. Click elsewhere to pan.");
  } else {
    state.autoEditMode = false;
    state.draggedAutoPoint = null;
    state.hoveredAutoPoint = null;
    canvas.style.cursor = "";
    setMessage("Auto-trace edits saved.");
  }
  updateAutoEditControls();
  draw();
});
ui.manualButton.addEventListener("click", () => {
  if (!state.tracing) {
    if (!state.scaleLine) {
      window.alert("Set the scale before tracing.");
      return;
    }
    try {
      getScaleCalibration();
    } catch (error) {
      setMessage(error instanceof Error ? error.message : "Set the scale before tracing.", "error");
      return;
    }
    state.scaleMode = false;
    state.manualStrokeActive = false;
    state.manualCursor = null;
    ui.scaleStatus.textContent = "Set";
    setWorkflowStep(4);
  } else {
    state.manualStrokeActive = false;
    state.manualCursor = null;
  }
  state.tracing = !state.tracing;
  ui.manualButton.textContent = state.tracing ? "Finish manual tracing" : "Start manual tracing";
  ui.previewCaption.textContent = state.tracing ? "Drag to draw · wheel to zoom" : "Drag to pan · start tracing to draw";
  setStatus(state.tracing ? "Tracing" : "Trace paused");
  setMessage(state.tracing
    ? (state.manualLineMode ? "Click vertices to draw straight segments." : "Drag to draw freehand strokes.")
    : "Manual tracing paused.");
  updateManualTools();
  setWorkflowStep(4);
  draw();
});
ui.scaleButton.addEventListener("click", setScaleLine);
ui.straightLineCheckbox.addEventListener("change", () => {
  state.manualLineMode = ui.straightLineCheckbox.checked;
  state.manualStrokeActive = false;
  state.manualCursor = null;
  updateManualTools();
  setMessage(state.manualLineMode
    ? "Click vertices to draw straight segments."
    : "Drag to draw freehand strokes.");
  draw();
});
ui.undoManualButton.addEventListener("click", () => {
  const lastStroke = state.manualStrokes[state.manualStrokes.length - 1];
  if (!lastStroke) return;
  if (state.manualLineMode && state.manualStrokeActive) {
    if (lastStroke.length > 1) lastStroke.pop();
    else {
      state.manualStrokes.pop();
      state.manualStrokeActive = false;
    }
  } else {
    state.manualStrokes.pop();
    state.manualStrokeActive = false;
  }
  state.manualCursor = null;
  invalidateBitstream();
  updateManualTools();
  updatePointSummary();
  draw();
});
ui.finishManualPathButton.addEventListener("click", () => {
  if (!state.manualStrokeActive) return;
  state.manualStrokeActive = false;
  state.manualCursor = null;
  invalidateBitstream();
  updateManualTools();
  setMessage("Path finished. Click to start another.");
  draw();
});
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
ui.rasterSensitivity.addEventListener("input", () => {
  ui.rasterSensitivityValue.value = `${ui.rasterSensitivity.value}%`;
  invalidateBitstream();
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
  const url = URL.createObjectURL(new Blob([encoded], { type: "application/octet-stream" }));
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
  if (state.scaleMode && state.scaleLine) {
    const a = toScreen(state.scaleLine.a.x, state.scaleLine.a.y, v);
    const b = toScreen(state.scaleLine.b.x, state.scaleLine.b.y, v);
    const da = Math.hypot(a.x - point.x, a.y - point.y);
    const db = Math.hypot(b.x - point.x, b.y - point.y);
    if (Math.min(da, db) < 22) {
      state.draggedHandle = da < db ? "a" : "b";
      canvas.setPointerCapture(event.pointerId);
      event.preventDefault();
      return;
    }
    state.scaleMode = false;
    ui.scaleStatus.textContent = "Set";
    setMessage("Scale set. Choose a trace mode to continue.");
    setStatus("Scale set");
  }
  if (state.mode === "auto" && state.autoEditMode && !state.panning) {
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
  if (state.mode === "manual" && state.tracing) {
    const source = fromScreen(point.x, point.y, v);
    if (state.manualLineMode) {
      const activeStroke = state.manualStrokes[state.manualStrokes.length - 1];
      if (!state.manualStrokeActive || !activeStroke) {
        state.manualStrokes.push([{ ...source, pen: false }]);
        state.manualStrokeActive = true;
      } else {
        const lastPoint = activeStroke[activeStroke.length - 1];
        if (Math.hypot(source.x - lastPoint.x, source.y - lastPoint.y) > 1) {
          activeStroke.push({ ...source, pen: true });
        }
      }
      state.manualCursor = source;
    } else {
      state.manualStrokes.push([{ ...source, pen: false }]);
      canvas.setPointerCapture(event.pointerId);
    }
    invalidateBitstream();
    updateManualTools();
    updatePointSummary();
    draw();
    return;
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
  if (state.mode === "auto" && state.autoEditMode && !state.panning) {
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
  if (state.mode === "manual" && state.tracing && state.manualLineMode) {
    if (state.manualStrokeActive) {
      state.manualCursor = fromScreen(point.x, point.y, v);
      draw();
    }
    return;
  }
  if (state.mode === "manual" && state.tracing && event.buttons && state.manualStrokes.length) {
    const source = fromScreen(point.x, point.y, v);
    const stroke = state.manualStrokes[state.manualStrokes.length - 1];
    const last = stroke[stroke.length - 1];
    if (Math.hypot(source.x - last.x, source.y - last.y) > 2) {
      stroke.push({ ...source, pen: true });
      draw();
    }
    return;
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
  if (state.mode === "auto" && state.autoEditMode) {
    canvas.style.cursor = state.hoveredAutoPoint ? "grab" : "crosshair";
  }
  updatePointSummary();
});
canvas.addEventListener("pointercancel", () => {
  state.draggedHandle = null;
  state.draggedAutoPoint = null;
  state.panning = false;
  state.panOrigin = null;
  if (state.mode === "auto" && state.autoEditMode) {
    canvas.style.cursor = state.hoveredAutoPoint ? "grab" : "crosshair";
  }
});
canvas.addEventListener("pointerleave", () => {
  const shouldRedraw = Boolean(state.manualCursor || state.hoveredAutoPoint);
  if (state.manualCursor) state.manualCursor = null;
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
