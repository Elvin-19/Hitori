#include "generate.h"

/**
 * @file generate.c
 * @brief Implementation of functions to generate a grid
 */

void grid_generate(grid_t *g) {
  grid_allocate(g, config.generation_grid_size);
  srand(time(NULL));
  int rand_value;
  bool modified = false;
  do {
    int counter = 0;
    for (int i = 0; i < g->size; i++) {
      for (int j = 0; j < g->size; j++) {
        rand_value = (rand() % g->size) + 1;
        g->grid[i][j] = int_to_encoded_char(rand_value);
        set_color(i, j, g, GREY_COLOR);
      }
    }

    while (!is_valid(g)) {
      modified = false;
      for (int i = 0; i < g->size; i++) {
        for (int j = 0; j < g->size; j++) {
          if (get_color(i, j, g) == GREY_COLOR) {
            (rand() % 2) ? set_color(i, j, g, BLACK_COLOR)
                         : set_color(i, j, g, WHITE_COLOR);

            if (!is_consistent(g)) {
              set_color(i, j, g, GREY_COLOR);
              modified = modified || false;
            }
            else {
              modified = true;
            }
          }
        }
      }
      if (!modified) {
        counter++;
      }
      else {
        counter = 0;
      }
      // The choice of the number 10 is arbitrary
      if (counter >= 10) {
        counter = 0;
        break;
      }
#ifdef DEBUG
      printf("%d \n", counter);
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
    if (is_valid(g)) {
      break;
    }

  } while (1);

  for (int i = 0; i < g->size; i++) {
    for (int j = 0; j < g->size; j++) {
      set_color(i, j, g, GREY_COLOR);
    }
  }
}