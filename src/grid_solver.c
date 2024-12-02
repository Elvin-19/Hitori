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

grid_t *grid_solver(grid_t *grid, const solving_mode_t mode) {

  // static int nb_solution = 0;

  if (nb_solution > 600) {
    return grid;
  }

  apply_heuristics(grid);

  if (is_valid(grid)) {
    nb_solution++;
    fprintf(stdout, "Solution %d\n", nb_solution);
    grid_print(grid, stdout);
    return grid;
  }
  if (!is_consistent(grid)) {
    return NULL;
  }
  grid_t *solution_grid = malloc(sizeof(grid_t));
  grid_allocate(solution_grid, grid->size);
  grid_copy(grid, solution_grid);

  int i = 0, j = 0;
  grid_select_best_choice(solution_grid, &i, &j);

  if ((i == -1) && (j == -1)) {
    grid_free(solution_grid);
    return NULL;
  }

  set_color(i, j, grid, WHITE_COLOR);
  if ((grid_solver(grid, mode) != NULL) && (mode == MODE_FIRST)) {
    grid_free(solution_grid);
    return grid;
  }

  set_color(i, j, solution_grid, BLACK_COLOR);
  if ((grid_solver(solution_grid, mode) != NULL) && (mode == MODE_FIRST)) {
    grid_free(solution_grid);
    return grid;
  }

  grid_free(solution_grid);

  return NULL;
}