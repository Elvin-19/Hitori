#ifndef GRIDH
#define GRIDH

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>



typedef struct {
    int size; // Number of elements in a row
    char **grid; // Pointer to the grid
} grid_t;

#define MAX_GRID_SIZE 15

void grid_allocate(grid_t *grid, int size) ;
void grid_free(const grid_t *grid) ;
void grid_print(const grid_t *grid, FILE *fd) ;
bool check_char(const char c) ;
void file_parser(grid_t *grid, FILE *grid_file) ;


#endif