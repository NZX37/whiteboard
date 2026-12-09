export type StrokePoint = { x: number; y: number; pen: boolean };
export type Stroke = StrokePoint[];
export type StrokeLayer = Stroke[];

export function normalizeStrokeLayers(
  layers: StrokeLayer[],
  width: number,
  height: number
): StrokeLayer[];

export function mergeAndSortStrokeLayers(
  layers: StrokeLayer[],
  tolerancePixels: number
): Stroke[];
