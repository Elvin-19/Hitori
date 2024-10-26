#include "heuristics.h"

bool all_white_around_black(grid_t *g) {
  bool applied = false;

  for (int i = 0; i < g->size; i++) {
    for (int j = 0; j < g->size; j++) {
      if (get_color(i, j, g) & BLACK_COLOR) {
        applied = true;
        if (!is_index_oob(i - 1, j, g)) {
          set_color(i - 1, j, g, WHITE_COLOR);
        }
        if (!is_index_oob(i + 1, j, g)) {
          set_color(i + 1, j, g, WHITE_COLOR);
        }
        if (!is_index_oob(i, j - 1, g)) {
          set_color(i, j - 1, g, WHITE_COLOR);
        }
        if (!is_index_oob(i, j + 1, g)) {
          set_color(i, j + 1, g, WHITE_COLOR);
        }
      }
    }
  }
  return applied;
}

bool no_two_white_with_same_value(grid_t *g) {
  __uint8_t check_value;
  bool applied = false;
  for (int i = 0; i < g->size; i++) {
    for (int j = 0; j < g->size; j++) {
      if (get_color(i, j, g) & WHITE_COLOR) {
        check_value = get_value(i, j, g);
        for (int k = 0; k < g->size; k++) {
          if ((k != j) && (get_value(i, k, g) == check_value) &&
              (get_color(i, k, g) & ~BLACK_COLOR)) {
            applied = true;
            set_color(i, k, g, BLACK_COLOR);
          }
          if ((k != i) && (get_value(k, j, g) == check_value) &&
              (get_color(k, j, g) & ~BLACK_COLOR)) {
            applied = true;
            set_color(k, j, g, BLACK_COLOR);
          }
        }
      }
    }
  }
  return applied;
}

bool sandwiched_number(grid_t *g) {
  bool applied = false;
  for (int i = 0; i < g->size; i++) {
    for (int j = 0; j < g->size; j++) {
      if (get_color(i, j, g) & ~WHITE_COLOR) {
        if ((!is_index_oob(i - 1, j, g)) && (!is_index_oob(i + 1, j, g))) {
          if (get_value(i - 1, j, g) == get_value(i + 1, j, g)) {
            applied = true;
            set_color(i, j, g, WHITE_COLOR);
          }
        }
        if ((!is_index_oob(i, j - 1, g)) && (!is_index_oob(i, j + 1, g))) {
          if (get_value(i, j - 1, g) == get_value(i, j + 1, g)) {
            applied = true;
            set_color(i, j, g, WHITE_COLOR);
          }
        }
      }
    }
  }

  return applied;
}

bool extended_sandwiched_number(grid_t *g);

bool two_consecutive_values(grid_t *g);