#pragma once

#include <cstdint>

namespace geometry::fonts {

struct font_point {
  int8_t x;
  int8_t y;
};

struct font_stroke {
  const font_point *points;
  uint8_t point_count;
};

struct glyph {
  int8_t left;
  int8_t right;
  const font_stroke *strokes;
  uint8_t stroke_count;
};

inline constexpr font_point glyph_1_stroke_0[] = {
  {0, -12},
  {0, 2},
};

inline constexpr font_point glyph_1_stroke_1[] = {
  {0, 7},
  {-1, 8},
  {0, 9},
  {1, 8},
  {0, 7},
};

inline constexpr font_stroke glyph_1_strokes[] = {
  {glyph_1_stroke_0, 2},
  {glyph_1_stroke_1, 5},
};

inline constexpr font_point glyph_2_stroke_0[] = {
  {-4, -12},
  {-4, -5},
};

inline constexpr font_point glyph_2_stroke_1[] = {
  {4, -12},
  {4, -5},
};

inline constexpr font_stroke glyph_2_strokes[] = {
  {glyph_2_stroke_0, 2},
  {glyph_2_stroke_1, 2},
};

inline constexpr font_point glyph_3_stroke_0[] = {
  {1, -16},
  {-6, 16},
};

inline constexpr font_point glyph_3_stroke_1[] = {
  {7, -16},
  {0, 16},
};

inline constexpr font_point glyph_3_stroke_2[] = {
  {-6, -3},
  {8, -3},
};

inline constexpr font_point glyph_3_stroke_3[] = {
  {-7, 3},
  {7, 3},
};

inline constexpr font_stroke glyph_3_strokes[] = {
  {glyph_3_stroke_0, 2},
  {glyph_3_stroke_1, 2},
  {glyph_3_stroke_2, 2},
  {glyph_3_stroke_3, 2},
};

inline constexpr font_point glyph_4_stroke_0[] = {
  {-2, -16},
  {-2, 13},
};

inline constexpr font_point glyph_4_stroke_1[] = {
  {2, -16},
  {2, 13},
};

inline constexpr font_point glyph_4_stroke_2[] = {
  {7, -9},
  {5, -11},
  {2, -12},
  {-2, -12},
  {-5, -11},
  {-7, -9},
  {-7, -7},
  {-6, -5},
  {-5, -4},
  {-3, -3},
  {3, -1},
  {5, 0},
  {6, 1},
  {7, 3},
  {7, 6},
  {5, 8},
  {2, 9},
  {-2, 9},
  {-5, 8},
  {-7, 6},
};

inline constexpr font_stroke glyph_4_strokes[] = {
  {glyph_4_stroke_0, 2},
  {glyph_4_stroke_1, 2},
  {glyph_4_stroke_2, 20},
};

inline constexpr font_point glyph_5_stroke_0[] = {
  {9, -12},
  {-9, 9},
};

inline constexpr font_point glyph_5_stroke_1[] = {
  {-4, -12},
  {-2, -10},
  {-2, -8},
  {-3, -6},
  {-5, -5},
  {-7, -5},
  {-9, -7},
  {-9, -9},
  {-8, -11},
  {-6, -12},
  {-4, -12},
  {-2, -11},
  {1, -10},
  {4, -10},
  {7, -11},
  {9, -12},
};

inline constexpr font_point glyph_5_stroke_2[] = {
  {5, 2},
  {3, 3},
  {2, 5},
  {2, 7},
  {4, 9},
  {6, 9},
  {8, 8},
  {9, 6},
  {9, 4},
  {7, 2},
  {5, 2},
};

inline constexpr font_stroke glyph_5_strokes[] = {
  {glyph_5_stroke_0, 2},
  {glyph_5_stroke_1, 16},
  {glyph_5_stroke_2, 11},
};

inline constexpr font_point glyph_6_stroke_0[] = {
  {10, -3},
  {10, -4},
  {9, -5},
  {8, -5},
  {7, -4},
  {6, -2},
  {4, 3},
  {2, 6},
  {0, 8},
  {-2, 9},
  {-6, 9},
  {-8, 8},
  {-9, 7},
  {-10, 5},
  {-10, 3},
  {-9, 1},
  {-8, 0},
  {-1, -4},
  {0, -5},
  {1, -7},
  {1, -9},
  {0, -11},
  {-2, -12},
  {-4, -11},
  {-5, -9},
  {-5, -7},
  {-4, -4},
  {-2, -1},
  {3, 6},
  {5, 8},
  {7, 9},
  {9, 9},
  {10, 8},
  {10, 7},
};

inline constexpr font_stroke glyph_6_strokes[] = {
  {glyph_6_stroke_0, 34},
};

inline constexpr font_point glyph_7_stroke_0[] = {
  {0, -10},
  {-1, -11},
  {0, -12},
  {1, -11},
  {1, -9},
  {0, -7},
  {-1, -6},
};

inline constexpr font_stroke glyph_7_strokes[] = {
  {glyph_7_stroke_0, 7},
};

inline constexpr font_point glyph_8_stroke_0[] = {
  {4, -16},
  {2, -14},
  {0, -11},
  {-2, -7},
  {-3, -2},
  {-3, 2},
  {-2, 7},
  {0, 11},
  {2, 14},
  {4, 16},
};

inline constexpr font_stroke glyph_8_strokes[] = {
  {glyph_8_stroke_0, 10},
};

inline constexpr font_point glyph_9_stroke_0[] = {
  {-4, -16},
  {-2, -14},
  {0, -11},
  {2, -7},
  {3, -2},
  {3, 2},
  {2, 7},
  {0, 11},
  {-2, 14},
  {-4, 16},
};

inline constexpr font_stroke glyph_9_strokes[] = {
  {glyph_9_stroke_0, 10},
};

inline constexpr font_point glyph_10_stroke_0[] = {
  {0, -6},
  {0, 6},
};

inline constexpr font_point glyph_10_stroke_1[] = {
  {-5, -3},
  {5, 3},
};

inline constexpr font_point glyph_10_stroke_2[] = {
  {5, -3},
  {-5, 3},
};

inline constexpr font_stroke glyph_10_strokes[] = {
  {glyph_10_stroke_0, 2},
  {glyph_10_stroke_1, 2},
  {glyph_10_stroke_2, 2},
};

inline constexpr font_point glyph_11_stroke_0[] = {
  {0, -9},
  {0, 9},
};

inline constexpr font_point glyph_11_stroke_1[] = {
  {-9, 0},
  {9, 0},
};

inline constexpr font_stroke glyph_11_strokes[] = {
  {glyph_11_stroke_0, 2},
  {glyph_11_stroke_1, 2},
};

inline constexpr font_point glyph_12_stroke_0[] = {
  {1, 5},
  {0, 6},
  {-1, 5},
  {0, 4},
  {1, 5},
  {1, 7},
  {-1, 9},
};

inline constexpr font_stroke glyph_12_strokes[] = {
  {glyph_12_stroke_0, 7},
};

inline constexpr font_point glyph_13_stroke_0[] = {
  {-9, 0},
  {9, 0},
};

inline constexpr font_stroke glyph_13_strokes[] = {
  {glyph_13_stroke_0, 2},
};

inline constexpr font_point glyph_14_stroke_0[] = {
  {0, 4},
  {-1, 5},
  {0, 6},
  {1, 5},
  {0, 4},
};

inline constexpr font_stroke glyph_14_strokes[] = {
  {glyph_14_stroke_0, 5},
};

inline constexpr font_point glyph_15_stroke_0[] = {
  {9, -16},
  {-9, 16},
};

inline constexpr font_stroke glyph_15_strokes[] = {
  {glyph_15_stroke_0, 2},
};

inline constexpr font_point glyph_16_stroke_0[] = {
  {-1, -12},
  {-4, -11},
  {-6, -8},
  {-7, -3},
  {-7, 0},
  {-6, 5},
  {-4, 8},
  {-1, 9},
  {1, 9},
  {4, 8},
  {6, 5},
  {7, 0},
  {7, -3},
  {6, -8},
  {4, -11},
  {1, -12},
  {-1, -12},
};

inline constexpr font_stroke glyph_16_strokes[] = {
  {glyph_16_stroke_0, 17},
};

inline constexpr font_point glyph_17_stroke_0[] = {
  {-4, -8},
  {-2, -9},
  {1, -12},
  {1, 9},
};

inline constexpr font_stroke glyph_17_strokes[] = {
  {glyph_17_stroke_0, 4},
};

inline constexpr font_point glyph_18_stroke_0[] = {
  {-6, -7},
  {-6, -8},
  {-5, -10},
  {-4, -11},
  {-2, -12},
  {2, -12},
  {4, -11},
  {5, -10},
  {6, -8},
  {6, -6},
  {5, -4},
  {3, -1},
  {-7, 9},
  {7, 9},
};

inline constexpr font_stroke glyph_18_strokes[] = {
  {glyph_18_stroke_0, 14},
};

inline constexpr font_point glyph_19_stroke_0[] = {
  {-5, -12},
  {6, -12},
  {0, -4},
  {3, -4},
  {5, -3},
  {6, -2},
  {7, 1},
  {7, 3},
  {6, 6},
  {4, 8},
  {1, 9},
  {-2, 9},
  {-5, 8},
  {-6, 7},
  {-7, 5},
};

inline constexpr font_stroke glyph_19_strokes[] = {
  {glyph_19_stroke_0, 15},
};

inline constexpr font_point glyph_20_stroke_0[] = {
  {3, -12},
  {-7, 2},
  {8, 2},
};

inline constexpr font_point glyph_20_stroke_1[] = {
  {3, -12},
  {3, 9},
};

inline constexpr font_stroke glyph_20_strokes[] = {
  {glyph_20_stroke_0, 3},
  {glyph_20_stroke_1, 2},
};

inline constexpr font_point glyph_21_stroke_0[] = {
  {5, -12},
  {-5, -12},
  {-6, -3},
  {-5, -4},
  {-2, -5},
  {1, -5},
  {4, -4},
  {6, -2},
  {7, 1},
  {7, 3},
  {6, 6},
  {4, 8},
  {1, 9},
  {-2, 9},
  {-5, 8},
  {-6, 7},
  {-7, 5},
};

inline constexpr font_stroke glyph_21_strokes[] = {
  {glyph_21_stroke_0, 17},
};

inline constexpr font_point glyph_22_stroke_0[] = {
  {6, -9},
  {5, -11},
  {2, -12},
  {0, -12},
  {-3, -11},
  {-5, -8},
  {-6, -3},
  {-6, 2},
  {-5, 6},
  {-3, 8},
  {0, 9},
  {1, 9},
  {4, 8},
  {6, 6},
  {7, 3},
  {7, 2},
  {6, -1},
  {4, -3},
  {1, -4},
  {0, -4},
  {-3, -3},
  {-5, -1},
  {-6, 2},
};

inline constexpr font_stroke glyph_22_strokes[] = {
  {glyph_22_stroke_0, 23},
};

inline constexpr font_point glyph_23_stroke_0[] = {
  {7, -12},
  {-3, 9},
};

inline constexpr font_point glyph_23_stroke_1[] = {
  {-7, -12},
  {7, -12},
};

inline constexpr font_stroke glyph_23_strokes[] = {
  {glyph_23_stroke_0, 2},
  {glyph_23_stroke_1, 2},
};

inline constexpr font_point glyph_24_stroke_0[] = {
  {-2, -12},
  {-5, -11},
  {-6, -9},
  {-6, -7},
  {-5, -5},
  {-3, -4},
  {1, -3},
  {4, -2},
  {6, 0},
  {7, 2},
  {7, 5},
  {6, 7},
  {5, 8},
  {2, 9},
  {-2, 9},
  {-5, 8},
  {-6, 7},
  {-7, 5},
  {-7, 2},
  {-6, 0},
  {-4, -2},
  {-1, -3},
  {3, -4},
  {5, -5},
  {6, -7},
  {6, -9},
  {5, -11},
  {2, -12},
  {-2, -12},
};

inline constexpr font_stroke glyph_24_strokes[] = {
  {glyph_24_stroke_0, 29},
};

inline constexpr font_point glyph_25_stroke_0[] = {
  {6, -5},
  {5, -2},
  {3, 0},
  {0, 1},
  {-1, 1},
  {-4, 0},
  {-6, -2},
  {-7, -5},
  {-7, -6},
  {-6, -9},
  {-4, -11},
  {-1, -12},
  {0, -12},
  {3, -11},
  {5, -9},
  {6, -5},
  {6, 0},
  {5, 5},
  {3, 8},
  {0, 9},
  {-2, 9},
  {-5, 8},
  {-6, 6},
};

inline constexpr font_stroke glyph_25_strokes[] = {
  {glyph_25_stroke_0, 23},
};

inline constexpr font_point glyph_26_stroke_0[] = {
  {0, -3},
  {-1, -2},
  {0, -1},
  {1, -2},
  {0, -3},
};

inline constexpr font_point glyph_26_stroke_1[] = {
  {0, 4},
  {-1, 5},
  {0, 6},
  {1, 5},
  {0, 4},
};

inline constexpr font_stroke glyph_26_strokes[] = {
  {glyph_26_stroke_0, 5},
  {glyph_26_stroke_1, 5},
};

inline constexpr font_point glyph_27_stroke_0[] = {
  {0, -3},
  {-1, -2},
  {0, -1},
  {1, -2},
  {0, -3},
};

inline constexpr font_point glyph_27_stroke_1[] = {
  {1, 5},
  {0, 6},
  {-1, 5},
  {0, 4},
  {1, 5},
  {1, 7},
  {-1, 9},
};

inline constexpr font_stroke glyph_27_strokes[] = {
  {glyph_27_stroke_0, 5},
  {glyph_27_stroke_1, 7},
};

inline constexpr font_point glyph_28_stroke_0[] = {
  {8, -9},
  {-8, 0},
  {8, 9},
};

inline constexpr font_stroke glyph_28_strokes[] = {
  {glyph_28_stroke_0, 3},
};

inline constexpr font_point glyph_29_stroke_0[] = {
  {-9, -3},
  {9, -3},
};

inline constexpr font_point glyph_29_stroke_1[] = {
  {-9, 3},
  {9, 3},
};

inline constexpr font_stroke glyph_29_strokes[] = {
  {glyph_29_stroke_0, 2},
  {glyph_29_stroke_1, 2},
};

inline constexpr font_point glyph_30_stroke_0[] = {
  {-8, -9},
  {8, 0},
  {-8, 9},
};

inline constexpr font_stroke glyph_30_strokes[] = {
  {glyph_30_stroke_0, 3},
};

inline constexpr font_point glyph_31_stroke_0[] = {
  {-6, -7},
  {-6, -8},
  {-5, -10},
  {-4, -11},
  {-2, -12},
  {2, -12},
  {4, -11},
  {5, -10},
  {6, -8},
  {6, -6},
  {5, -4},
  {4, -3},
  {0, -1},
  {0, 2},
};

inline constexpr font_point glyph_31_stroke_1[] = {
  {0, 7},
  {-1, 8},
  {0, 9},
  {1, 8},
  {0, 7},
};

inline constexpr font_stroke glyph_31_strokes[] = {
  {glyph_31_stroke_0, 14},
  {glyph_31_stroke_1, 5},
};

inline constexpr font_point glyph_32_stroke_0[] = {
  {5, -4},
  {4, -6},
  {2, -7},
  {-1, -7},
  {-3, -6},
  {-4, -5},
  {-5, -2},
  {-5, 1},
  {-4, 3},
  {-2, 4},
  {1, 4},
  {3, 3},
  {4, 1},
};

inline constexpr font_point glyph_32_stroke_1[] = {
  {-1, -7},
  {-3, -5},
  {-4, -2},
  {-4, 1},
  {-3, 3},
  {-2, 4},
};

inline constexpr font_point glyph_32_stroke_2[] = {
  {5, -7},
  {4, 1},
  {4, 3},
  {6, 4},
  {8, 4},
  {10, 2},
  {11, -1},
  {11, -3},
  {10, -6},
  {9, -8},
  {7, -10},
  {5, -11},
  {2, -12},
  {-1, -12},
  {-4, -11},
  {-6, -10},
  {-8, -8},
  {-9, -6},
  {-10, -3},
  {-10, 0},
  {-9, 3},
  {-8, 5},
  {-6, 7},
  {-4, 8},
  {-1, 9},
  {2, 9},
  {5, 8},
  {7, 7},
  {8, 6},
};

inline constexpr font_point glyph_32_stroke_3[] = {
  {6, -7},
  {5, 1},
  {5, 3},
  {6, 4},
};

inline constexpr font_stroke glyph_32_strokes[] = {
  {glyph_32_stroke_0, 13},
  {glyph_32_stroke_1, 6},
  {glyph_32_stroke_2, 29},
  {glyph_32_stroke_3, 4},
};

inline constexpr font_point glyph_33_stroke_0[] = {
  {0, -12},
  {-8, 9},
};

inline constexpr font_point glyph_33_stroke_1[] = {
  {0, -12},
  {8, 9},
};

inline constexpr font_point glyph_33_stroke_2[] = {
  {-5, 2},
  {5, 2},
};

inline constexpr font_stroke glyph_33_strokes[] = {
  {glyph_33_stroke_0, 2},
  {glyph_33_stroke_1, 2},
  {glyph_33_stroke_2, 2},
};

inline constexpr font_point glyph_34_stroke_0[] = {
  {-7, -12},
  {-7, 9},
};

inline constexpr font_point glyph_34_stroke_1[] = {
  {-7, -12},
  {2, -12},
  {5, -11},
  {6, -10},
  {7, -8},
  {7, -6},
  {6, -4},
  {5, -3},
  {2, -2},
};

inline constexpr font_point glyph_34_stroke_2[] = {
  {-7, -2},
  {2, -2},
  {5, -1},
  {6, 0},
  {7, 2},
  {7, 5},
  {6, 7},
  {5, 8},
  {2, 9},
  {-7, 9},
};

inline constexpr font_stroke glyph_34_strokes[] = {
  {glyph_34_stroke_0, 2},
  {glyph_34_stroke_1, 9},
  {glyph_34_stroke_2, 10},
};

inline constexpr font_point glyph_35_stroke_0[] = {
  {8, -7},
  {7, -9},
  {5, -11},
  {3, -12},
  {-1, -12},
  {-3, -11},
  {-5, -9},
  {-6, -7},
  {-7, -4},
  {-7, 1},
  {-6, 4},
  {-5, 6},
  {-3, 8},
  {-1, 9},
  {3, 9},
  {5, 8},
  {7, 6},
  {8, 4},
};

inline constexpr font_stroke glyph_35_strokes[] = {
  {glyph_35_stroke_0, 18},
};

inline constexpr font_point glyph_36_stroke_0[] = {
  {-7, -12},
  {-7, 9},
};

inline constexpr font_point glyph_36_stroke_1[] = {
  {-7, -12},
  {0, -12},
  {3, -11},
  {5, -9},
  {6, -7},
  {7, -4},
  {7, 1},
  {6, 4},
  {5, 6},
  {3, 8},
  {0, 9},
  {-7, 9},
};

inline constexpr font_stroke glyph_36_strokes[] = {
  {glyph_36_stroke_0, 2},
  {glyph_36_stroke_1, 12},
};

inline constexpr font_point glyph_37_stroke_0[] = {
  {-6, -12},
  {-6, 9},
};

inline constexpr font_point glyph_37_stroke_1[] = {
  {-6, -12},
  {7, -12},
};

inline constexpr font_point glyph_37_stroke_2[] = {
  {-6, -2},
  {2, -2},
};

inline constexpr font_point glyph_37_stroke_3[] = {
  {-6, 9},
  {7, 9},
};

inline constexpr font_stroke glyph_37_strokes[] = {
  {glyph_37_stroke_0, 2},
  {glyph_37_stroke_1, 2},
  {glyph_37_stroke_2, 2},
  {glyph_37_stroke_3, 2},
};

inline constexpr font_point glyph_38_stroke_0[] = {
  {-6, -12},
  {-6, 9},
};

inline constexpr font_point glyph_38_stroke_1[] = {
  {-6, -12},
  {7, -12},
};

inline constexpr font_point glyph_38_stroke_2[] = {
  {-6, -2},
  {2, -2},
};

inline constexpr font_stroke glyph_38_strokes[] = {
  {glyph_38_stroke_0, 2},
  {glyph_38_stroke_1, 2},
  {glyph_38_stroke_2, 2},
};

inline constexpr font_point glyph_39_stroke_0[] = {
  {8, -7},
  {7, -9},
  {5, -11},
  {3, -12},
  {-1, -12},
  {-3, -11},
  {-5, -9},
  {-6, -7},
  {-7, -4},
  {-7, 1},
  {-6, 4},
  {-5, 6},
  {-3, 8},
  {-1, 9},
  {3, 9},
  {5, 8},
  {7, 6},
  {8, 4},
  {8, 1},
};

inline constexpr font_point glyph_39_stroke_1[] = {
  {3, 1},
  {8, 1},
};

inline constexpr font_stroke glyph_39_strokes[] = {
  {glyph_39_stroke_0, 19},
  {glyph_39_stroke_1, 2},
};

inline constexpr font_point glyph_40_stroke_0[] = {
  {-7, -12},
  {-7, 9},
};

inline constexpr font_point glyph_40_stroke_1[] = {
  {7, -12},
  {7, 9},
};

inline constexpr font_point glyph_40_stroke_2[] = {
  {-7, -2},
  {7, -2},
};

inline constexpr font_stroke glyph_40_strokes[] = {
  {glyph_40_stroke_0, 2},
  {glyph_40_stroke_1, 2},
  {glyph_40_stroke_2, 2},
};

inline constexpr font_point glyph_41_stroke_0[] = {
  {0, -12},
  {0, 9},
};

inline constexpr font_stroke glyph_41_strokes[] = {
  {glyph_41_stroke_0, 2},
};

inline constexpr font_point glyph_42_stroke_0[] = {
  {4, -12},
  {4, 4},
  {3, 7},
  {2, 8},
  {0, 9},
  {-2, 9},
  {-4, 8},
  {-5, 7},
  {-6, 4},
  {-6, 2},
};

inline constexpr font_stroke glyph_42_strokes[] = {
  {glyph_42_stroke_0, 10},
};

inline constexpr font_point glyph_43_stroke_0[] = {
  {-7, -12},
  {-7, 9},
};

inline constexpr font_point glyph_43_stroke_1[] = {
  {7, -12},
  {-7, 2},
};

inline constexpr font_point glyph_43_stroke_2[] = {
  {-2, -3},
  {7, 9},
};

inline constexpr font_stroke glyph_43_strokes[] = {
  {glyph_43_stroke_0, 2},
  {glyph_43_stroke_1, 2},
  {glyph_43_stroke_2, 2},
};

inline constexpr font_point glyph_44_stroke_0[] = {
  {-6, -12},
  {-6, 9},
};

inline constexpr font_point glyph_44_stroke_1[] = {
  {-6, 9},
  {6, 9},
};

inline constexpr font_stroke glyph_44_strokes[] = {
  {glyph_44_stroke_0, 2},
  {glyph_44_stroke_1, 2},
};

inline constexpr font_point glyph_45_stroke_0[] = {
  {-8, -12},
  {-8, 9},
};

inline constexpr font_point glyph_45_stroke_1[] = {
  {-8, -12},
  {0, 9},
};

inline constexpr font_point glyph_45_stroke_2[] = {
  {8, -12},
  {0, 9},
};

inline constexpr font_point glyph_45_stroke_3[] = {
  {8, -12},
  {8, 9},
};

inline constexpr font_stroke glyph_45_strokes[] = {
  {glyph_45_stroke_0, 2},
  {glyph_45_stroke_1, 2},
  {glyph_45_stroke_2, 2},
  {glyph_45_stroke_3, 2},
};

inline constexpr font_point glyph_46_stroke_0[] = {
  {-7, -12},
  {-7, 9},
};

inline constexpr font_point glyph_46_stroke_1[] = {
  {-7, -12},
  {7, 9},
};

inline constexpr font_point glyph_46_stroke_2[] = {
  {7, -12},
  {7, 9},
};

inline constexpr font_stroke glyph_46_strokes[] = {
  {glyph_46_stroke_0, 2},
  {glyph_46_stroke_1, 2},
  {glyph_46_stroke_2, 2},
};

inline constexpr font_point glyph_47_stroke_0[] = {
  {-2, -12},
  {-4, -11},
  {-6, -9},
  {-7, -7},
  {-8, -4},
  {-8, 1},
  {-7, 4},
  {-6, 6},
  {-4, 8},
  {-2, 9},
  {2, 9},
  {4, 8},
  {6, 6},
  {7, 4},
  {8, 1},
  {8, -4},
  {7, -7},
  {6, -9},
  {4, -11},
  {2, -12},
  {-2, -12},
};

inline constexpr font_stroke glyph_47_strokes[] = {
  {glyph_47_stroke_0, 21},
};

inline constexpr font_point glyph_48_stroke_0[] = {
  {-7, -12},
  {-7, 9},
};

inline constexpr font_point glyph_48_stroke_1[] = {
  {-7, -12},
  {2, -12},
  {5, -11},
  {6, -10},
  {7, -8},
  {7, -5},
  {6, -3},
  {5, -2},
  {2, -1},
  {-7, -1},
};

inline constexpr font_stroke glyph_48_strokes[] = {
  {glyph_48_stroke_0, 2},
  {glyph_48_stroke_1, 10},
};

inline constexpr font_point glyph_49_stroke_0[] = {
  {-2, -12},
  {-4, -11},
  {-6, -9},
  {-7, -7},
  {-8, -4},
  {-8, 1},
  {-7, 4},
  {-6, 6},
  {-4, 8},
  {-2, 9},
  {2, 9},
  {4, 8},
  {6, 6},
  {7, 4},
  {8, 1},
  {8, -4},
  {7, -7},
  {6, -9},
  {4, -11},
  {2, -12},
  {-2, -12},
};

inline constexpr font_point glyph_49_stroke_1[] = {
  {1, 5},
  {7, 11},
};

inline constexpr font_stroke glyph_49_strokes[] = {
  {glyph_49_stroke_0, 21},
  {glyph_49_stroke_1, 2},
};

inline constexpr font_point glyph_50_stroke_0[] = {
  {-7, -12},
  {-7, 9},
};

inline constexpr font_point glyph_50_stroke_1[] = {
  {-7, -12},
  {2, -12},
  {5, -11},
  {6, -10},
  {7, -8},
  {7, -6},
  {6, -4},
  {5, -3},
  {2, -2},
  {-7, -2},
};

inline constexpr font_point glyph_50_stroke_2[] = {
  {0, -2},
  {7, 9},
};

inline constexpr font_stroke glyph_50_strokes[] = {
  {glyph_50_stroke_0, 2},
  {glyph_50_stroke_1, 10},
  {glyph_50_stroke_2, 2},
};

inline constexpr font_point glyph_51_stroke_0[] = {
  {7, -9},
  {5, -11},
  {2, -12},
  {-2, -12},
  {-5, -11},
  {-7, -9},
  {-7, -7},
  {-6, -5},
  {-5, -4},
  {-3, -3},
  {3, -1},
  {5, 0},
  {6, 1},
  {7, 3},
  {7, 6},
  {5, 8},
  {2, 9},
  {-2, 9},
  {-5, 8},
  {-7, 6},
};

inline constexpr font_stroke glyph_51_strokes[] = {
  {glyph_51_stroke_0, 20},
};

inline constexpr font_point glyph_52_stroke_0[] = {
  {0, -12},
  {0, 9},
};

inline constexpr font_point glyph_52_stroke_1[] = {
  {-7, -12},
  {7, -12},
};

inline constexpr font_stroke glyph_52_strokes[] = {
  {glyph_52_stroke_0, 2},
  {glyph_52_stroke_1, 2},
};

inline constexpr font_point glyph_53_stroke_0[] = {
  {-7, -12},
  {-7, 3},
  {-6, 6},
  {-4, 8},
  {-1, 9},
  {1, 9},
  {4, 8},
  {6, 6},
  {7, 3},
  {7, -12},
};

inline constexpr font_stroke glyph_53_strokes[] = {
  {glyph_53_stroke_0, 10},
};

inline constexpr font_point glyph_54_stroke_0[] = {
  {-8, -12},
  {0, 9},
};

inline constexpr font_point glyph_54_stroke_1[] = {
  {8, -12},
  {0, 9},
};

inline constexpr font_stroke glyph_54_strokes[] = {
  {glyph_54_stroke_0, 2},
  {glyph_54_stroke_1, 2},
};

inline constexpr font_point glyph_55_stroke_0[] = {
  {-10, -12},
  {-5, 9},
};

inline constexpr font_point glyph_55_stroke_1[] = {
  {0, -12},
  {-5, 9},
};

inline constexpr font_point glyph_55_stroke_2[] = {
  {0, -12},
  {5, 9},
};

inline constexpr font_point glyph_55_stroke_3[] = {
  {10, -12},
  {5, 9},
};

inline constexpr font_stroke glyph_55_strokes[] = {
  {glyph_55_stroke_0, 2},
  {glyph_55_stroke_1, 2},
  {glyph_55_stroke_2, 2},
  {glyph_55_stroke_3, 2},
};

inline constexpr font_point glyph_56_stroke_0[] = {
  {-7, -12},
  {7, 9},
};

inline constexpr font_point glyph_56_stroke_1[] = {
  {7, -12},
  {-7, 9},
};

inline constexpr font_stroke glyph_56_strokes[] = {
  {glyph_56_stroke_0, 2},
  {glyph_56_stroke_1, 2},
};

inline constexpr font_point glyph_57_stroke_0[] = {
  {-8, -12},
  {0, -2},
  {0, 9},
};

inline constexpr font_point glyph_57_stroke_1[] = {
  {8, -12},
  {0, -2},
};

inline constexpr font_stroke glyph_57_strokes[] = {
  {glyph_57_stroke_0, 3},
  {glyph_57_stroke_1, 2},
};

inline constexpr font_point glyph_58_stroke_0[] = {
  {7, -12},
  {-7, 9},
};

inline constexpr font_point glyph_58_stroke_1[] = {
  {-7, -12},
  {7, -12},
};

inline constexpr font_point glyph_58_stroke_2[] = {
  {-7, 9},
  {7, 9},
};

inline constexpr font_stroke glyph_58_strokes[] = {
  {glyph_58_stroke_0, 2},
  {glyph_58_stroke_1, 2},
  {glyph_58_stroke_2, 2},
};

inline constexpr font_point glyph_59_stroke_0[] = {
  {-3, -16},
  {-3, 16},
};

inline constexpr font_point glyph_59_stroke_1[] = {
  {-2, -16},
  {-2, 16},
};

inline constexpr font_point glyph_59_stroke_2[] = {
  {-3, -16},
  {4, -16},
};

inline constexpr font_point glyph_59_stroke_3[] = {
  {-3, 16},
  {4, 16},
};

inline constexpr font_stroke glyph_59_strokes[] = {
  {glyph_59_stroke_0, 2},
  {glyph_59_stroke_1, 2},
  {glyph_59_stroke_2, 2},
  {glyph_59_stroke_3, 2},
};

inline constexpr font_point glyph_60_stroke_0[] = {
  {-7, -12},
  {7, 12},
};

inline constexpr font_stroke glyph_60_strokes[] = {
  {glyph_60_stroke_0, 2},
};

inline constexpr font_point glyph_61_stroke_0[] = {
  {2, -16},
  {2, 16},
};

inline constexpr font_point glyph_61_stroke_1[] = {
  {3, -16},
  {3, 16},
};

inline constexpr font_point glyph_61_stroke_2[] = {
  {-4, -16},
  {3, -16},
};

inline constexpr font_point glyph_61_stroke_3[] = {
  {-4, 16},
  {3, 16},
};

inline constexpr font_stroke glyph_61_strokes[] = {
  {glyph_61_stroke_0, 2},
  {glyph_61_stroke_1, 2},
  {glyph_61_stroke_2, 2},
  {glyph_61_stroke_3, 2},
};

inline constexpr font_point glyph_62_stroke_0[] = {
  {0, -14},
  {-8, 0},
};

inline constexpr font_point glyph_62_stroke_1[] = {
  {0, -14},
  {8, 0},
};

inline constexpr font_stroke glyph_62_strokes[] = {
  {glyph_62_stroke_0, 2},
  {glyph_62_stroke_1, 2},
};

inline constexpr font_point glyph_63_stroke_0[] = {
  {-9, 16},
  {9, 16},
};

inline constexpr font_stroke glyph_63_strokes[] = {
  {glyph_63_stroke_0, 2},
};

inline constexpr font_point glyph_64_stroke_0[] = {
  {1, -7},
  {-1, -5},
  {-1, -3},
  {0, -2},
  {1, -3},
  {0, -4},
  {-1, -3},
};

inline constexpr font_stroke glyph_64_strokes[] = {
  {glyph_64_stroke_0, 7},
};

inline constexpr font_point glyph_65_stroke_0[] = {
  {6, -5},
  {6, 9},
};

inline constexpr font_point glyph_65_stroke_1[] = {
  {6, -2},
  {4, -4},
  {2, -5},
  {-1, -5},
  {-3, -4},
  {-5, -2},
  {-6, 1},
  {-6, 3},
  {-5, 6},
  {-3, 8},
  {-1, 9},
  {2, 9},
  {4, 8},
  {6, 6},
};

inline constexpr font_stroke glyph_65_strokes[] = {
  {glyph_65_stroke_0, 2},
  {glyph_65_stroke_1, 14},
};

inline constexpr font_point glyph_66_stroke_0[] = {
  {-6, -12},
  {-6, 9},
};

inline constexpr font_point glyph_66_stroke_1[] = {
  {-6, -2},
  {-4, -4},
  {-2, -5},
  {1, -5},
  {3, -4},
  {5, -2},
  {6, 1},
  {6, 3},
  {5, 6},
  {3, 8},
  {1, 9},
  {-2, 9},
  {-4, 8},
  {-6, 6},
};

inline constexpr font_stroke glyph_66_strokes[] = {
  {glyph_66_stroke_0, 2},
  {glyph_66_stroke_1, 14},
};

inline constexpr font_point glyph_67_stroke_0[] = {
  {6, -2},
  {4, -4},
  {2, -5},
  {-1, -5},
  {-3, -4},
  {-5, -2},
  {-6, 1},
  {-6, 3},
  {-5, 6},
  {-3, 8},
  {-1, 9},
  {2, 9},
  {4, 8},
  {6, 6},
};

inline constexpr font_stroke glyph_67_strokes[] = {
  {glyph_67_stroke_0, 14},
};

inline constexpr font_point glyph_68_stroke_0[] = {
  {6, -12},
  {6, 9},
};

inline constexpr font_point glyph_68_stroke_1[] = {
  {6, -2},
  {4, -4},
  {2, -5},
  {-1, -5},
  {-3, -4},
  {-5, -2},
  {-6, 1},
  {-6, 3},
  {-5, 6},
  {-3, 8},
  {-1, 9},
  {2, 9},
  {4, 8},
  {6, 6},
};

inline constexpr font_stroke glyph_68_strokes[] = {
  {glyph_68_stroke_0, 2},
  {glyph_68_stroke_1, 14},
};

inline constexpr font_point glyph_69_stroke_0[] = {
  {-6, 1},
  {6, 1},
  {6, -1},
  {5, -3},
  {4, -4},
  {2, -5},
  {-1, -5},
  {-3, -4},
  {-5, -2},
  {-6, 1},
  {-6, 3},
  {-5, 6},
  {-3, 8},
  {-1, 9},
  {2, 9},
  {4, 8},
  {6, 6},
};

inline constexpr font_stroke glyph_69_strokes[] = {
  {glyph_69_stroke_0, 17},
};

inline constexpr font_point glyph_70_stroke_0[] = {
  {5, -12},
  {3, -12},
  {1, -11},
  {0, -8},
  {0, 9},
};

inline constexpr font_point glyph_70_stroke_1[] = {
  {-3, -5},
  {4, -5},
};

inline constexpr font_stroke glyph_70_strokes[] = {
  {glyph_70_stroke_0, 5},
  {glyph_70_stroke_1, 2},
};

inline constexpr font_point glyph_71_stroke_0[] = {
  {6, -5},
  {6, 11},
  {5, 14},
  {4, 15},
  {2, 16},
  {-1, 16},
  {-3, 15},
};

inline constexpr font_point glyph_71_stroke_1[] = {
  {6, -2},
  {4, -4},
  {2, -5},
  {-1, -5},
  {-3, -4},
  {-5, -2},
  {-6, 1},
  {-6, 3},
  {-5, 6},
  {-3, 8},
  {-1, 9},
  {2, 9},
  {4, 8},
  {6, 6},
};

inline constexpr font_stroke glyph_71_strokes[] = {
  {glyph_71_stroke_0, 7},
  {glyph_71_stroke_1, 14},
};

inline constexpr font_point glyph_72_stroke_0[] = {
  {-5, -12},
  {-5, 9},
};

inline constexpr font_point glyph_72_stroke_1[] = {
  {-5, -1},
  {-2, -4},
  {0, -5},
  {3, -5},
  {5, -4},
  {6, -1},
  {6, 9},
};

inline constexpr font_stroke glyph_72_strokes[] = {
  {glyph_72_stroke_0, 2},
  {glyph_72_stroke_1, 7},
};

inline constexpr font_point glyph_73_stroke_0[] = {
  {-1, -12},
  {0, -11},
  {1, -12},
  {0, -13},
  {-1, -12},
};

inline constexpr font_point glyph_73_stroke_1[] = {
  {0, -5},
  {0, 9},
};

inline constexpr font_stroke glyph_73_strokes[] = {
  {glyph_73_stroke_0, 5},
  {glyph_73_stroke_1, 2},
};

inline constexpr font_point glyph_74_stroke_0[] = {
  {0, -12},
  {1, -11},
  {2, -12},
  {1, -13},
  {0, -12},
};

inline constexpr font_point glyph_74_stroke_1[] = {
  {1, -5},
  {1, 12},
  {0, 15},
  {-2, 16},
  {-4, 16},
};

inline constexpr font_stroke glyph_74_strokes[] = {
  {glyph_74_stroke_0, 5},
  {glyph_74_stroke_1, 5},
};

inline constexpr font_point glyph_75_stroke_0[] = {
  {-5, -12},
  {-5, 9},
};

inline constexpr font_point glyph_75_stroke_1[] = {
  {5, -5},
  {-5, 5},
};

inline constexpr font_point glyph_75_stroke_2[] = {
  {-1, 1},
  {6, 9},
};

inline constexpr font_stroke glyph_75_strokes[] = {
  {glyph_75_stroke_0, 2},
  {glyph_75_stroke_1, 2},
  {glyph_75_stroke_2, 2},
};

inline constexpr font_point glyph_76_stroke_0[] = {
  {0, -12},
  {0, 9},
};

inline constexpr font_stroke glyph_76_strokes[] = {
  {glyph_76_stroke_0, 2},
};

inline constexpr font_point glyph_77_stroke_0[] = {
  {-11, -5},
  {-11, 9},
};

inline constexpr font_point glyph_77_stroke_1[] = {
  {-11, -1},
  {-8, -4},
  {-6, -5},
  {-3, -5},
  {-1, -4},
  {0, -1},
  {0, 9},
};

inline constexpr font_point glyph_77_stroke_2[] = {
  {0, -1},
  {3, -4},
  {5, -5},
  {8, -5},
  {10, -4},
  {11, -1},
  {11, 9},
};

inline constexpr font_stroke glyph_77_strokes[] = {
  {glyph_77_stroke_0, 2},
  {glyph_77_stroke_1, 7},
  {glyph_77_stroke_2, 7},
};

inline constexpr font_point glyph_78_stroke_0[] = {
  {-5, -5},
  {-5, 9},
};

inline constexpr font_point glyph_78_stroke_1[] = {
  {-5, -1},
  {-2, -4},
  {0, -5},
  {3, -5},
  {5, -4},
  {6, -1},
  {6, 9},
};

inline constexpr font_stroke glyph_78_strokes[] = {
  {glyph_78_stroke_0, 2},
  {glyph_78_stroke_1, 7},
};

inline constexpr font_point glyph_79_stroke_0[] = {
  {-1, -5},
  {-3, -4},
  {-5, -2},
  {-6, 1},
  {-6, 3},
  {-5, 6},
  {-3, 8},
  {-1, 9},
  {2, 9},
  {4, 8},
  {6, 6},
  {7, 3},
  {7, 1},
  {6, -2},
  {4, -4},
  {2, -5},
  {-1, -5},
};

inline constexpr font_stroke glyph_79_strokes[] = {
  {glyph_79_stroke_0, 17},
};

inline constexpr font_point glyph_80_stroke_0[] = {
  {-6, -5},
  {-6, 16},
};

inline constexpr font_point glyph_80_stroke_1[] = {
  {-6, -2},
  {-4, -4},
  {-2, -5},
  {1, -5},
  {3, -4},
  {5, -2},
  {6, 1},
  {6, 3},
  {5, 6},
  {3, 8},
  {1, 9},
  {-2, 9},
  {-4, 8},
  {-6, 6},
};

inline constexpr font_stroke glyph_80_strokes[] = {
  {glyph_80_stroke_0, 2},
  {glyph_80_stroke_1, 14},
};

inline constexpr font_point glyph_81_stroke_0[] = {
  {6, -5},
  {6, 16},
};

inline constexpr font_point glyph_81_stroke_1[] = {
  {6, -2},
  {4, -4},
  {2, -5},
  {-1, -5},
  {-3, -4},
  {-5, -2},
  {-6, 1},
  {-6, 3},
  {-5, 6},
  {-3, 8},
  {-1, 9},
  {2, 9},
  {4, 8},
  {6, 6},
};

inline constexpr font_stroke glyph_81_strokes[] = {
  {glyph_81_stroke_0, 2},
  {glyph_81_stroke_1, 14},
};

inline constexpr font_point glyph_82_stroke_0[] = {
  {-3, -5},
  {-3, 9},
};

inline constexpr font_point glyph_82_stroke_1[] = {
  {-3, 1},
  {-2, -2},
  {0, -4},
  {2, -5},
  {5, -5},
};

inline constexpr font_stroke glyph_82_strokes[] = {
  {glyph_82_stroke_0, 2},
  {glyph_82_stroke_1, 5},
};

inline constexpr font_point glyph_83_stroke_0[] = {
  {6, -2},
  {5, -4},
  {2, -5},
  {-1, -5},
  {-4, -4},
  {-5, -2},
  {-4, 0},
  {-2, 1},
  {3, 2},
  {5, 3},
  {6, 5},
  {6, 6},
  {5, 8},
  {2, 9},
  {-1, 9},
  {-4, 8},
  {-5, 6},
};

inline constexpr font_stroke glyph_83_strokes[] = {
  {glyph_83_stroke_0, 17},
};

inline constexpr font_point glyph_84_stroke_0[] = {
  {0, -12},
  {0, 5},
  {1, 8},
  {3, 9},
  {5, 9},
};

inline constexpr font_point glyph_84_stroke_1[] = {
  {-3, -5},
  {4, -5},
};

inline constexpr font_stroke glyph_84_strokes[] = {
  {glyph_84_stroke_0, 5},
  {glyph_84_stroke_1, 2},
};

inline constexpr font_point glyph_85_stroke_0[] = {
  {-5, -5},
  {-5, 5},
  {-4, 8},
  {-2, 9},
  {1, 9},
  {3, 8},
  {6, 5},
};

inline constexpr font_point glyph_85_stroke_1[] = {
  {6, -5},
  {6, 9},
};

inline constexpr font_stroke glyph_85_strokes[] = {
  {glyph_85_stroke_0, 7},
  {glyph_85_stroke_1, 2},
};

inline constexpr font_point glyph_86_stroke_0[] = {
  {-6, -5},
  {0, 9},
};

inline constexpr font_point glyph_86_stroke_1[] = {
  {6, -5},
  {0, 9},
};

inline constexpr font_stroke glyph_86_strokes[] = {
  {glyph_86_stroke_0, 2},
  {glyph_86_stroke_1, 2},
};

inline constexpr font_point glyph_87_stroke_0[] = {
  {-8, -5},
  {-4, 9},
};

inline constexpr font_point glyph_87_stroke_1[] = {
  {0, -5},
  {-4, 9},
};

inline constexpr font_point glyph_87_stroke_2[] = {
  {0, -5},
  {4, 9},
};

inline constexpr font_point glyph_87_stroke_3[] = {
  {8, -5},
  {4, 9},
};

inline constexpr font_stroke glyph_87_strokes[] = {
  {glyph_87_stroke_0, 2},
  {glyph_87_stroke_1, 2},
  {glyph_87_stroke_2, 2},
  {glyph_87_stroke_3, 2},
};

inline constexpr font_point glyph_88_stroke_0[] = {
  {-5, -5},
  {6, 9},
};

inline constexpr font_point glyph_88_stroke_1[] = {
  {6, -5},
  {-5, 9},
};

inline constexpr font_stroke glyph_88_strokes[] = {
  {glyph_88_stroke_0, 2},
  {glyph_88_stroke_1, 2},
};

inline constexpr font_point glyph_89_stroke_0[] = {
  {-6, -5},
  {0, 9},
};

inline constexpr font_point glyph_89_stroke_1[] = {
  {6, -5},
  {0, 9},
  {-2, 13},
  {-4, 15},
  {-6, 16},
  {-7, 16},
};

inline constexpr font_stroke glyph_89_strokes[] = {
  {glyph_89_stroke_0, 2},
  {glyph_89_stroke_1, 6},
};

inline constexpr font_point glyph_90_stroke_0[] = {
  {6, -5},
  {-5, 9},
};

inline constexpr font_point glyph_90_stroke_1[] = {
  {-5, -5},
  {6, -5},
};

inline constexpr font_point glyph_90_stroke_2[] = {
  {-5, 9},
  {6, 9},
};

inline constexpr font_stroke glyph_90_strokes[] = {
  {glyph_90_stroke_0, 2},
  {glyph_90_stroke_1, 2},
  {glyph_90_stroke_2, 2},
};

inline constexpr font_point glyph_91_stroke_0[] = {
  {2, -16},
  {0, -15},
  {-1, -14},
  {-2, -12},
  {-2, -10},
  {-1, -8},
  {0, -7},
  {1, -5},
  {1, -3},
  {-1, -1},
};

inline constexpr font_point glyph_91_stroke_1[] = {
  {0, -15},
  {-1, -13},
  {-1, -11},
  {0, -9},
  {1, -8},
  {2, -6},
  {2, -4},
  {1, -2},
  {-3, 0},
  {1, 2},
  {2, 4},
  {2, 6},
  {1, 8},
  {0, 9},
  {-1, 11},
  {-1, 13},
  {0, 15},
};

inline constexpr font_point glyph_91_stroke_2[] = {
  {-1, 1},
  {1, 3},
  {1, 5},
  {0, 7},
  {-1, 8},
  {-2, 10},
  {-2, 12},
  {-1, 14},
  {0, 15},
  {2, 16},
};

inline constexpr font_stroke glyph_91_strokes[] = {
  {glyph_91_stroke_0, 10},
  {glyph_91_stroke_1, 17},
  {glyph_91_stroke_2, 10},
};

inline constexpr font_point glyph_92_stroke_0[] = {
  {0, -16},
  {0, 16},
};

inline constexpr font_stroke glyph_92_strokes[] = {
  {glyph_92_stroke_0, 2},
};

inline constexpr font_point glyph_93_stroke_0[] = {
  {-2, -16},
  {0, -15},
  {1, -14},
  {2, -12},
  {2, -10},
  {1, -8},
  {0, -7},
  {-1, -5},
  {-1, -3},
  {1, -1},
};

inline constexpr font_point glyph_93_stroke_1[] = {
  {0, -15},
  {1, -13},
  {1, -11},
  {0, -9},
  {-1, -8},
  {-2, -6},
  {-2, -4},
  {-1, -2},
  {3, 0},
  {-1, 2},
  {-2, 4},
  {-2, 6},
  {-1, 8},
  {0, 9},
  {1, 11},
  {1, 13},
  {0, 15},
};

inline constexpr font_point glyph_93_stroke_2[] = {
  {1, 1},
  {-1, 3},
  {-1, 5},
  {0, 7},
  {1, 8},
  {2, 10},
  {2, 12},
  {1, 14},
  {0, 15},
  {-2, 16},
};

inline constexpr font_stroke glyph_93_strokes[] = {
  {glyph_93_stroke_0, 10},
  {glyph_93_stroke_1, 17},
  {glyph_93_stroke_2, 10},
};

inline constexpr font_point glyph_94_stroke_0[] = {
  {-9, 3},
  {-9, 1},
  {-8, -2},
  {-6, -3},
  {-4, -3},
  {-2, -2},
  {2, 1},
  {4, 2},
  {6, 2},
  {8, 1},
  {9, -1},
};

inline constexpr font_point glyph_94_stroke_1[] = {
  {-9, 1},
  {-8, -1},
  {-6, -2},
  {-4, -2},
  {-2, -1},
  {2, 2},
  {4, 3},
  {6, 3},
  {8, 2},
  {9, -1},
  {9, -3},
};

inline constexpr font_stroke glyph_94_strokes[] = {
  {glyph_94_stroke_0, 11},
  {glyph_94_stroke_1, 11},
};

inline constexpr font_point glyph_95_stroke_0[] = {
  {-8, -12},
  {-8, 9},
  {-7, 9},
  {-7, -12},
  {-6, -12},
  {-6, 9},
  {-5, 9},
  {-5, -12},
  {-4, -12},
  {-4, 9},
  {-3, 9},
  {-3, -12},
  {-2, -12},
  {-2, 9},
  {-1, 9},
  {-1, -12},
  {0, -12},
  {0, 9},
  {1, 9},
  {1, -12},
  {2, -12},
  {2, 9},
  {3, 9},
  {3, -12},
  {4, -12},
  {4, 9},
  {5, 9},
  {5, -12},
  {6, -12},
  {6, 9},
  {7, 9},
  {7, -12},
  {8, -12},
  {8, 9},
};

inline constexpr font_stroke glyph_95_strokes[] = {
  {glyph_95_stroke_0, 34},
};

inline constexpr glyph futural_glyphs[] = {
  {-8, 8, nullptr, 0},
  {-5, 5, glyph_1_strokes, 2},
  {-8, 8, glyph_2_strokes, 2},
  {-10, 11, glyph_3_strokes, 4},
  {-10, 10, glyph_4_strokes, 3},
  {-12, 12, glyph_5_strokes, 3},
  {-13, 13, glyph_6_strokes, 1},
  {-5, 5, glyph_7_strokes, 1},
  {-7, 7, glyph_8_strokes, 1},
  {-7, 7, glyph_9_strokes, 1},
  {-8, 8, glyph_10_strokes, 3},
  {-13, 13, glyph_11_strokes, 2},
  {-4, 4, glyph_12_strokes, 1},
  {-13, 13, glyph_13_strokes, 1},
  {-4, 4, glyph_14_strokes, 1},
  {-11, 11, glyph_15_strokes, 1},
  {-10, 10, glyph_16_strokes, 1},
  {-10, 10, glyph_17_strokes, 1},
  {-10, 10, glyph_18_strokes, 1},
  {-10, 10, glyph_19_strokes, 1},
  {-10, 10, glyph_20_strokes, 2},
  {-10, 10, glyph_21_strokes, 1},
  {-10, 10, glyph_22_strokes, 1},
  {-10, 10, glyph_23_strokes, 2},
  {-10, 10, glyph_24_strokes, 1},
  {-10, 10, glyph_25_strokes, 1},
  {-4, 4, glyph_26_strokes, 2},
  {-4, 4, glyph_27_strokes, 2},
  {-12, 12, glyph_28_strokes, 1},
  {-13, 13, glyph_29_strokes, 2},
  {-12, 12, glyph_30_strokes, 1},
  {-9, 9, glyph_31_strokes, 2},
  {-13, 14, glyph_32_strokes, 4},
  {-9, 9, glyph_33_strokes, 3},
  {-11, 10, glyph_34_strokes, 3},
  {-10, 11, glyph_35_strokes, 1},
  {-11, 10, glyph_36_strokes, 2},
  {-10, 9, glyph_37_strokes, 4},
  {-10, 8, glyph_38_strokes, 3},
  {-10, 11, glyph_39_strokes, 2},
  {-11, 11, glyph_40_strokes, 3},
  {-4, 4, glyph_41_strokes, 1},
  {-8, 8, glyph_42_strokes, 1},
  {-11, 10, glyph_43_strokes, 3},
  {-10, 7, glyph_44_strokes, 2},
  {-12, 12, glyph_45_strokes, 4},
  {-11, 11, glyph_46_strokes, 3},
  {-11, 11, glyph_47_strokes, 1},
  {-11, 10, glyph_48_strokes, 2},
  {-11, 11, glyph_49_strokes, 2},
  {-11, 10, glyph_50_strokes, 3},
  {-10, 10, glyph_51_strokes, 1},
  {-8, 8, glyph_52_strokes, 2},
  {-11, 11, glyph_53_strokes, 1},
  {-9, 9, glyph_54_strokes, 2},
  {-12, 12, glyph_55_strokes, 4},
  {-10, 10, glyph_56_strokes, 2},
  {-9, 9, glyph_57_strokes, 2},
  {-10, 10, glyph_58_strokes, 3},
  {-7, 7, glyph_59_strokes, 4},
  {-7, 7, glyph_60_strokes, 1},
  {-7, 7, glyph_61_strokes, 4},
  {-8, 8, glyph_62_strokes, 2},
  {-9, 9, glyph_63_strokes, 1},
  {-4, 4, glyph_64_strokes, 1},
  {-9, 10, glyph_65_strokes, 2},
  {-10, 9, glyph_66_strokes, 2},
  {-9, 9, glyph_67_strokes, 1},
  {-9, 10, glyph_68_strokes, 2},
  {-9, 9, glyph_69_strokes, 1},
  {-5, 7, glyph_70_strokes, 2},
  {-9, 10, glyph_71_strokes, 2},
  {-9, 10, glyph_72_strokes, 2},
  {-4, 4, glyph_73_strokes, 2},
  {-5, 5, glyph_74_strokes, 2},
  {-9, 8, glyph_75_strokes, 3},
  {-4, 4, glyph_76_strokes, 1},
  {-15, 15, glyph_77_strokes, 3},
  {-9, 10, glyph_78_strokes, 2},
  {-9, 10, glyph_79_strokes, 1},
  {-10, 9, glyph_80_strokes, 2},
  {-9, 10, glyph_81_strokes, 2},
  {-7, 6, glyph_82_strokes, 2},
  {-8, 9, glyph_83_strokes, 1},
  {-5, 7, glyph_84_strokes, 2},
  {-9, 10, glyph_85_strokes, 2},
  {-8, 8, glyph_86_strokes, 2},
  {-11, 11, glyph_87_strokes, 4},
  {-8, 9, glyph_88_strokes, 2},
  {-8, 8, glyph_89_strokes, 2},
  {-8, 9, glyph_90_strokes, 3},
  {-7, 7, glyph_91_strokes, 3},
  {-4, 4, glyph_92_strokes, 1},
  {-7, 7, glyph_93_strokes, 3},
  {-12, 12, glyph_94_strokes, 2},
  {-8, 8, glyph_95_strokes, 1},
};

inline constexpr int futural_first_char = 32;
inline constexpr int futural_last_char = 126;
inline constexpr float futural_cap_height = 21.0f;

} // namespace geometry::fonts
