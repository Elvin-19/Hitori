#include "grid_solver.h"

/**
 * @file grid_solver.c
 * @brief Implementation of the solving functions
 */

/**
 * @fn static int counting_grey_cells(grid_t *grid)
 * @brief Count the number of grey cells in a grid.
 * @param grid The grid to count the grey cells
 * @return The number of grey cells
 */
static int counting_grey_cells(grid_t *grid) {
  int count = 0;
  for (int i = 0; i < grid->size; i++) {
    for (int j = 0; j < grid->size; j++) {
      if ((get_color(i, j, grid) & GREY_COLOR) &&
          (!(grid->grid[i][j] & RESEARCH_MASK))) {
        count++;
      }
    }
  }
  return count;
}

grid_t *grid_solver(grid_t *grid, const solving_mode_t mode, int num_appel) {
  printf("Entrée fonction n°%d\n", num_appel);
  grid_t *final_grid;

  grid_t *resolving_grid = malloc(sizeof(grid_t));
  if (resolving_grid == NULL) {

    fprintf(stderr, "Memory allocation failed for resolving_grid\n");
    return NULL;
  }
  int i, j;

  grid_allocate(resolving_grid, grid->size);
  // apply_heuristics(grid);

  if (is_valid(grid)) {
    printf("The grid is already solved\n");
    grid_free(resolving_grid);
    return grid;
  }
  if (!is_consistent(grid)) {
    fprintf(stderr, "The grid is not consistent\n");
    grid_free(resolving_grid);
    return NULL;
  }

  grid_copy(grid, resolving_grid);
  grid_reset_research_bit(resolving_grid);
  // Remainder : Counting the greys cells also reset the research bit of the
  // cells
  while (counting_grey_cells(resolving_grid) > 0) {
    printf("Nb grey cells %d \n", counting_grey_cells(resolving_grid));
    i = 0, j = 0;

    grid_select_best_choice(resolving_grid, &i, &j);
    if ((i == -1) && (j == -1)) {
      fprintf(stderr, "The choice selection has not found any grey cell\n");
      if (resolving_grid != NULL) {
        grid_free(resolving_grid);
      }
      return NULL;
    }
    set_color(i, j, resolving_grid, WHITE_COLOR);
    resolving_grid->grid[i][j] |= RESEARCH_MASK;

    grid_print(resolving_grid, stdout);
    getchar();
    final_grid = grid_solver(resolving_grid, mode, num_appel + 1);
    if (final_grid != NULL) {
      // grid_free(resolving_grid);
      return final_grid;
    }
    set_color(i, j, resolving_grid, GREY_COLOR);

    printf("Retour de l'appel récursif (n° %d)\n", num_appel);
  }
  printf("All the choices have been tested, the grid has no solutions \n");

  if (resolving_grid != NULL) {
    grid_free(resolving_grid);
  }
  if (final_grid != NULL) {
    grid_free(final_grid);
  }

  return NULL;
}