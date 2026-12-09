import { LineCollection, linemerge, linesort } from "vpype-js";

export type StrokePoint = { x: number; y: number; pen: boolean };
export type Stroke = StrokePoint[];
export type StrokeLayer = Stroke[];

export function normalizeStrokeLayers(
  layers: StrokeLayer[],
  width: number,
  height: number
): StrokeLayer[] {
  let minX = Infinity;
  let maxX = -Infinity;
  let minY = Infinity;
  let maxY = -Infinity;
  let hasPoints = false;
  for (const layer of layers) {
    for (const stroke of layer) {
      for (const point of stroke) {
        minX = Math.min(minX, point.x);
        maxX = Math.max(maxX, point.x);
        minY = Math.min(minY, point.y);
        maxY = Math.max(maxY, point.y);
        hasPoints = true;
      }
    }
  }
  if (!hasPoints) return layers;
  return layers.map((layer) => layer.map((stroke) => stroke.map((point) => ({
    x: maxX === minX ? 0 : (point.x - minX) / (maxX - minX) * width,
    y: maxY === minY ? 0 : (point.y - minY) / (maxY - minY) * height,
    pen: point.pen
  }))));
}

export function mergeAndSortStrokeLayers(
  layers: StrokeLayer[],
  tolerancePixels: number
): Stroke[] {
  if (!Number.isFinite(tolerancePixels) || tolerancePixels < 0) {
    throw new RangeError("Merge tolerance must be a non-negative pixel distance.");
  }

  const strokes: Stroke[] = [];
  for (const layer of layers) {
    const lines = layer.map((stroke) => {
      const coordinates: number[] = [];
      for (const point of stroke) coordinates.push(point.x, point.y);
      return coordinates;
    });
    const collection = new LineCollection(lines);
    linemerge(collection, { tolerance: tolerancePixels });
    linesort(collection, { twoOpt: true });

    for (const line of collection.lines) {
      if (line.length < 4) continue;
      const stroke: Stroke = [];
      for (let index = 0; index < line.length; index += 2) {
        stroke.push({ x: line[index], y: line[index + 1], pen: index > 0 });
      }
      strokes.push(stroke);
    }
  }
  return strokes;
}
