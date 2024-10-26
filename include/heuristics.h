#include "grid.h"
#include <fcntl.h>
#include <stdbool.h>

#include <stdio.h>

/**
 * @brief Put all black cell's neighbors to white
 * @param g The grid
 * @return true if the heuristic has been applied, false otherwise
 */
bool all_white_around_black(grid_t *g);

/**
 * @brief For each white cell, put all cells with the same value to black in the same row and column
 * @param g The grid
 * @return true if the heuristic has been applied, false otherwise
 */
bool no_two_white_with_same_value(grid_t *g);

/**
 * @brief If a cell is surrounded by two cells with the same value, put the cell in white
 * @param g The grid
 * @return true if the heuristic has been applied, false otherwise
 */
bool sandwiched_number(grid_t *g);

/**
 * TODO in last
 */
bool extended_sandwiched_number(grid_t *g);

/**
 * @brief If there is to consecutive cells with the same value, put all the cells with the same
 * value to black in the row or the column
 * @param g The grid
 * @return true if the heuristic has been applied, false otherwise
 */
bool two_consecutive_values(grid_t *g);