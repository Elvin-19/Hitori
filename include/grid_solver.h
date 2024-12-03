#ifndef GRIDSOLVERH
#define GRIDSOLVERH

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "heuristics.h"

/**
 * @file grid_solver.h
 * @brief This file contains the solving functions
 */

/**
 * @def MAX_SOLUTION_TO_FOUND
 * @brief The maximum number of solution to find
 */
#define MAX_SOLUTION_TO_FOUND 100

/**
 * @enum solving_mode_t
 * @brief The different modes of solving for the program.
 * MODE_FIRST : The program will stop after the first solution is found.
 * MODE_ALL : The program will search for all possible solutions.
 */
typedef enum { MODE_FIRST, MODE_ALL } solving_mode_t;

/**
 * @fn grid_t *grid_solver(grid_t *grid, const mode_t mode)
 * @brief Solve a grid. If mode is MODE_FIRST, the program will only search for
 * one solution, if mode is MODE_ALL, the program will search for all possible
 * solutions.
 * The method to find the solutions is :
 *   - Apply the heuristics to the grid
 *   - Find the grey cell that will have the most impact on the grid in case of
 * change of color
 *   - Try to set the cell to white and solve the grid
 *   - Try to set the cell to black and solve the grid
 * This method is applied until the tree of possibilities is exhausted, exept if
 * the mode is MODE_FIRST, in this case, the program will stop after the first
 * solution is found.
 *
 * @param grid The grid to solve
 * @param mode The mode of solving
 * @return The solved grid
 * @note If the grid isn't solvable, the function will return an inconsistent
 * grid
 */
grid_t *grid_solver(grid_t *grid, const solving_mode_t mode);

#include "hitori.h"
#endif