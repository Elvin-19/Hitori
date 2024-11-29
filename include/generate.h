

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
 * @param g The grid to fill with random values.
 */
void grid_generate(grid_t *g);

#endif