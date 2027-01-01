#pragma once

#include <lvgl.h>
#include <cstdint>

struct grid_data {
  int32_t *cols;
  int32_t *rows;
};

/**
 * Frees the grid descriptor arrays when their screen is deleted.
 *
 * This is registered automatically by make_grid().
 * @code
 * make_grid(screen, 2, 2);
 * // The arrays are freed when screen is deleted.
 * @endcode
 *
 * @param e LVGL deletion event.
 */
inline void delete_grid(lv_event_t *e) {
  auto *data = static_cast<grid_data *>(lv_event_get_user_data(e));

  delete[] data->cols;
  delete[] data->rows;
  delete data;
}

/**
 * Creates a grid with dynamically sized rows and columns.
 *
 * @code
 * make_grid(screen, 3, 2); // 3 columns and 2 rows
 * @endcode
 *
 * @param screen  LVGL object to apply the grid layout to.
 * @param col_num Number of columns.
 * @param row_num Number of rows.
 */
inline void make_grid(lv_obj_t *screen, int col_num, int row_num) {
  auto *data = new grid_data;

  data->cols = new int32_t[col_num + 1];
  data->rows = new int32_t[row_num + 1];

  for (int i = 0; i < col_num; i++) {
    data->cols[i] = LV_GRID_FR(1);
  }
  data->cols[col_num] = LV_GRID_TEMPLATE_LAST;

  for (int i = 0; i < row_num; i++) {
    data->rows[i] = LV_GRID_FR(1);
  }
  data->rows[row_num] = LV_GRID_TEMPLATE_LAST;

  lv_obj_set_layout(screen, LV_LAYOUT_GRID);
  lv_obj_set_grid_dsc_array(screen, data->cols, data->rows);

  lv_obj_add_event_cb(
    screen,
    delete_grid,
    LV_EVENT_DELETE,
    data
  );
}
