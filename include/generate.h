

#ifndef GENERATE_H
#define GENERATE_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "grid.h"
#include "hitori.h"

/**
 * @file generate.h
 * @brief Functions to generate a grid
 */

/**
 * @fn void grid_generate(grid_t *g)
 * @brief Generate a grid with random values. The grid's size is defined by the
 * user.
 * The grids are generated as described below :
 *    - Step 1 : Each cell take a random value.
 *    - Step 2 : For every grey cell :
 *      - Randomly set it to black or white.
 *      - If this change makes the grid inconsistent, set it back to grey.
 *    - Step 3 : For each grey that remaind grey after the previous step :
 *      - Set a random value to the cell and go back to step two
 *    When the grid if valid, we can return it.
 *    Note : When the grid generation is stuck because no value can make the
 *           grid consistent, we restart the generation from the step 1
 * @param g The grid to fill with random values.
 */
void grid_generate(grid_t *g);

#endif