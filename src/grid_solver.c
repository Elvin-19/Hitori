#include "grid_solver.h"

/**
 * @file grid_solver.c
 * @brief Implementation of the solving functions
 */

grid_t *grid_solver(grid_t *grid, const solving_mode_t mode) {

  static int nb_solution = 0;

  if (nb_solution > MAX_SOLUTION_TO_FOUND) {
    return grid;
  }

  apply_heuristics(grid);

  if (is_valid(grid)) {
    nb_solution++;
#ifdef DEBUG
    if (mode == MODE_ALL) {
      printf("mode all\n");
    }
    else {
      printf("mode first\n");
    }
#endif
    (mode == MODE_ALL)
        ? fprintf(config.output_file, "Solution %d\n", nb_solution)
        : 0;
    grid_print(grid, config.output_file);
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
    free(solution_grid);
    return NULL;
  }

  set_color(i, j, grid, WHITE_COLOR);
  if ((grid_solver(grid, mode) != NULL) && (mode == MODE_FIRST)) {
    grid_free(solution_grid);
    free(solution_grid);
    return grid;
  }

  set_color(i, j, solution_grid, BLACK_COLOR);
  if ((grid_solver(solution_grid, mode) != NULL) && (mode == MODE_FIRST)) {
    grid_free(grid);
    free(grid);
    return solution_grid;
  }

  grid_free(solution_grid);
  free(solution_grid);

  return grid;
}