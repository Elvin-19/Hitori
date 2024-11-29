#ifndef HEURISTICSH
#define HEURISTICSH

#include <fcntl.h>
#include <stdbool.h>
#include <stdio.h>

#include "grid.h"

/**
 * @file heuristics.h
 * @brief This file contains the heuristics that can be applied to a grid
 */

/**
 * @fn bool all_white_around_black(grid_t *g)
 * @brief Put all black cell's neighbors to white
 * @param g The grid
 * @return true if the heuristic has been applied, false otherwise
 */
bool all_white_around_black(grid_t *g);

/**
 * @fn bool no_two_white_with_same_value(grid_t *g)
 * @brief For each white cell, put all cells with the same value to black in the
 * same row and column
 * @param g The grid
 * @return true if the heuristic has been applied, false otherwise
 */
bool no_two_white_with_same_value(grid_t *g);

/**
 * @fn bool sandwiched_number(grid_t *g)
 * @brief If a cell is surrounded by two cells with the same value, put the cell
 * in white
 * @param g The grid
 * @return true if the heuristic has been applied, false otherwise
 */
bool sandwiched_number(grid_t *g);

/**
 * @fn bool two_consecutive_values(grid_t *g)
 * @brief If there is two consecutives cells with the same value, put all the
 * cells with the same value to black in the row or the column concerned
 * @param g The grid
 * @return true if the heuristic has been applied, false otherwise
 */
bool two_consecutive_values(grid_t *g);

/**
 * @fn bool avoid_partition(grid_t *g)
 * @brief Turn in white every cell that would partition the grid in two distinct
 * parts if it was black
 * @param g The grid
 * @return true if the heuristic has been applied, false otherwise
 */
bool avoid_partition(grid_t *g);

/**
 * @fn void apply_heuristics(grid_t *g)
 * @brief Apply all the heuristics in a loop until the heuristics don't change
 * the grid anymore
 * @param g The grid
 * @return void
 */
void apply_heuristics(grid_t *g);

#endif