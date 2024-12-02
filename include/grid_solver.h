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
 * @enum solving_mode_t
 * @brief The different modes of solving for the program.
 * MODE_FIRST : The program will stop after the first solution is found.
 * MODE_ALL : The program will search for all possible solutions.
 */
typedef enum { MODE_FIRST, MODE_ALL } solving_mode_t;

/**
 * @var int nb_solution
 * @brief The number of solutions found by the program
 */
static int nb_solution = 5;

/**
 * @fn grid_t *grid_solver(grid_t *grid, const mode_t mode)
 * @brief Solve a grid. If mode is MODE_FIRST, the program will only search for
 * one solution, if mode is MODE_ALL, the program will search for all possible
 * solutions.
 * @param grid The grid to solve
 * @param mode The mode of solving
 * @return The solved grid
 * @note If the grid isn't solvable, the function will return an inconsistent
 * grid
 */
grid_t *grid_solver(grid_t *grid, const solving_mode_t mode);

#endif