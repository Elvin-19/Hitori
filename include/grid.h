#ifndef GRIDH
#define GRIDH

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/**
 * The grid structure
 * Each cell is a byte, the first 2 bits are for now not used, the next two are used for the color,
 * the last 4 bits are for the character
 *
 * Example :
 *  7654 3210 -> "7" = Used for research operations (1 if the cell has been visited during the
 * research)
 *            -> "654" = Color ( each bit represent a color 6=GREY, 5=BLACK, 4=WHITE)
 *            -> "3210" = Character
 */
typedef struct {
  int size;           // Number of elements in a row
  __uint8_t **grid;   // Pointer to the grid
} grid_t;

#define MAX_GRID_SIZE 15

#define COLOR_MASK  0x70
#define GREY_COLOR  0x40
#define BLACK_COLOR 0x20
#define WHITE_COLOR 0x10

#define RESEARCH_MASK 0x80

#define CHARACTER_MASK 0x0F

void grid_allocate(grid_t *grid, int size);
void grid_free(const grid_t *grid);
void grid_print(grid_t *grid, FILE *fd);
void file_parser(grid_t *grid, FILE *grid_file);
void set_color(int i, int j, grid_t *g, __uint8_t c);
__uint8_t get_color(int i, int j, grid_t *g);
void set_value(int i, int j, grid_t *g, char c);
char get_value(int i, int j, grid_t *g);

bool is_consistent(grid_t *grid);
bool is_valid(grid_t *grid);

#endif