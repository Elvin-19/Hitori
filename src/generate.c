#include "generate.h"

/**
 * @file generate.c
 * @brief Implementation of functions to generate a grid
 */

void grid_generate(grid_t *g) {
  grid_allocate(g, config.generation_grid_size);
  srand(time(NULL));
  int rand_value;

  for (int i = 0; i < g->size; i++) {
    for (int j = 0; j < g->size; j++) {
      rand_value = (rand() % g->size) + 1;
      g->grid[i][j] = int_to_encoded_char(rand_value);
      set_color(i, j, g, GREY_COLOR);
    }
  }

  while (!is_valid(g)) {
    for (int i = 0; i < g->size; i++) {
      for (int j = 0; j < g->size; j++) {
        if (get_color(i, j, g) == GREY_COLOR) {
          (rand() % 2) ? set_color(i, j, g, BLACK_COLOR)
                       : set_color(i, j, g, WHITE_COLOR);

          if (!is_consistent(g)) {
            set_color(i, j, g, GREY_COLOR);
          }
        }
      }
    }
#ifdef DEBUG
    grid_print(g, stdout);
    getchar();
#endif
    for (int i = 0; i < g->size; i++) {
      for (int j = 0; j < g->size; j++) {
        if (get_color(i, j, g) == GREY_COLOR) {
          rand_value = (rand() % g->size) + 1;
          g->grid[i][j] = int_to_encoded_char(rand_value);
          set_color(i, j, g, GREY_COLOR);
        }
      }
    }
  }
}