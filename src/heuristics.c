#include "heuristics.h"

/**
 * @file heuristics.c
 * @brief Implementation of the heuristics
 */

bool all_white_around_black(grid_t *g) {
  bool applied = false;

  for (int i = 0; i < g->size; i++) {
    for (int j = 0; j < g->size; j++) {
      if (get_color(i, j, g) & BLACK_COLOR) {
        if ((!is_index_oob(i - 1, j, g)) &&
            (get_color(i - 1, j, g) & ~WHITE_COLOR)) {
          applied = true;
          set_color(i - 1, j, g, WHITE_COLOR);
        }
        if ((!is_index_oob(i + 1, j, g)) &&
            (get_color(i + 1, j, g) & ~WHITE_COLOR)) {
          applied = true;
          set_color(i + 1, j, g, WHITE_COLOR);
        }
        if ((!is_index_oob(i, j - 1, g)) &&
            (get_color(i, j - 1, g) & ~WHITE_COLOR)) {
          applied = true;
          set_color(i, j - 1, g, WHITE_COLOR);
        }
        if ((!is_index_oob(i, j + 1, g)) &&
            (get_color(i, j + 1, g) & ~WHITE_COLOR)) {
          applied = true;
          set_color(i, j + 1, g, WHITE_COLOR);
        }
      }
    }
  }
  return applied;
}

bool no_two_white_with_same_value(grid_t *g) {
  char check_value;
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

bool two_consecutive_values(grid_t *g) {
  bool applied = false;
  int k;
  for (int i = 0; i < g->size; i++) {
    for (int j = 0; j < g->size; j++) {
      if ((j < g->size - 1) && (get_value(i, j, g) == get_value(i, j + 1, g))) {
        for (k = 0; k < g->size; k++) {
          if ((k != j) && (k != (j + 1)) &&
              (get_value(i, j, g) == get_value(i, k, g)) &&
              (get_color(i, k, g) != BLACK_COLOR)) {
            applied = true;
            set_color(i, k, g, BLACK_COLOR);
          }
        }
      }

      if ((i < g->size - 1) && (get_value(i, j, g) == get_value(i + 1, j, g))) {
        for (k = 0; k < g->size; k++) {
          if ((k != i) && (k != (i + 1)) &&
              (get_value(i, j, g) == get_value(k, j, g)) &&
              (get_color(k, j, g) != BLACK_COLOR)) {
            applied = true;
            set_color(k, j, g, BLACK_COLOR);
          }
        }
      }
    }
  }
  return applied;
}

bool avoid_partition(grid_t *g) {
  bool applied = false;
  for (int i = 0; i < g->size; i++) {
    for (int j = 0; j < g->size; j++) {
      // For each black cell, we checks the 4 diagonals neighbors
      if (get_color(i, j, g) & BLACK_COLOR) {
        // If the neighbor is grey, we turn it in black.
        // After that, we check the consistency. If the consistency is no longer
        // ok, we can turn the cell in white. Otherwise, ot go back to grey
        if ((!is_index_oob(i - 1, j - 1, g)) &&
            (get_color(i - 1, j - 1, g) & GREY_COLOR)) {
          set_color(i - 1, j - 1, g, BLACK_COLOR);
          if (!is_consistent(g)) {
            set_color(i - 1, j - 1, g, WHITE_COLOR);
            applied = true;
          }
          else {
            set_color(i - 1, j - 1, g, GREY_COLOR);
          }
        }

        if ((!is_index_oob(i + 1, j - 1, g)) &&
            (get_color(i + 1, j - 1, g) & GREY_COLOR)) {
          set_color(i + 1, j - 1, g, BLACK_COLOR);
          if (!is_consistent(g)) {
            set_color(i + 1, j - 1, g, WHITE_COLOR);
            applied = true;
          }
          else {
            set_color(i + 1, j - 1, g, GREY_COLOR);
          }
        }

        if ((!is_index_oob(i - 1, j + 1, g)) &&
            (get_color(i - 1, j + 1, g) & GREY_COLOR)) {
          set_color(i - 1, j + 1, g, BLACK_COLOR);
          if (!is_consistent(g)) {
            set_color(i - 1, j + 1, g, WHITE_COLOR);
            applied = true;
          }
          else {
            set_color(i - 1, j + 1, g, GREY_COLOR);
          }
        }

        if ((!is_index_oob(i + 1, j + 1, g)) &&
            (get_color(i + 1, j + 1, g) & GREY_COLOR)) {
          set_color(i + 1, j + 1, g, BLACK_COLOR);
          if (!is_consistent(g)) {
            set_color(i + 1, j + 1, g, WHITE_COLOR);
            applied = true;
          }
          else {
            set_color(i + 1, j + 1, g, GREY_COLOR);
          }
        }
      }
    }
  }
  return applied;
}

void apply_heuristics(grid_t *g) {
  bool applied = sandwiched_number(g);
  applied = applied || two_consecutive_values(g);
  do {
    applied = all_white_around_black(g);
    applied = no_two_white_with_same_value(g) || applied;
    applied = avoid_partition(g) || applied;
    if (!is_consistent(g)) {
      break;
    }
  } while (applied);
}