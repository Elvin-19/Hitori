#ifndef GRIDIOH
#define GRIDIOH

#include "grid.h"

/**
 * @brief Parse a file to fill a grid. This function will allocate the grid and check that the file
 * respect a given format
 * @param grid The grid to fill
 * @param grid_file The file to parse
 * @return void
 */
void file_parser(grid_t *grid, FILE *grid_file);

#endif