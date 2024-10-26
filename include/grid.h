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

/**
 * @brief Check if a pair of index in a given grid is out of bounds
 * @param i The row index
 * @param j The column index
 * @param grid The grid
 * @return true if the index is out of bounds, false otherwise
 */
bool is_index_oob(int i, int j, grid_t *grid);

/**
 * @brief Set the value of a cell in the grid. This function will only set the character's value
 * without the color.
 * @param i The row index
 * @param j The column index
 * @param grid The grid
 * @param c The character to set
 * @return void
 */
void set_value(int i, int j, grid_t *g, char c);

/**
 * @brief Get the value of a cell in the grid. This function will only return the character's value
 * without the color
 * @param i The row index
 * @param j The column index
 * @param grid The grid
 * @return The character in the cell
 */
void set_color(int i, int j, grid_t *g, __uint8_t c);

/**
 * @brief Set the color of a cell in the grid. The color of a cell is the byte with only the
 * corresponding bit set to 1.
 * @param i The row index
 * @param j The column index
 * @param g The grid
 * @param c The color to set
 * @return void or EXIT_FAILURE if i or j or c is incorrect.
 */
__uint8_t get_color(int i, int j, grid_t *g);

/**
 * @brief Get the color of a cell in the grid. The color of a cell is the byte with only the
 * corresponding bit set to 1.
 * @param i The row index
 * @param j The column index
 * @param g The grid
 * @return The color of the cell, or EXIT_FAILURE if i or j is incorrect.
 */
char get_value(int i, int j, grid_t *g);

/**
 * @brief Allocate memory for a grid
 * @param grid The grid to allocate
 * @param size The size of the grid
 * @return void
 */
void grid_allocate(grid_t *grid, int size);

/**
 * @brief Free the memory allocated for a grid
 * @param grid The grid to free
 * @return void
 */
void grid_free(grid_t *grid);

/**
 * @brief Print a grid to a file descriptor
 * @param grid The grid to print
 * @param fd The file descriptor of the output stream
 * @return void
 */
void grid_print(grid_t *grid, FILE *fd);

/**
 * @brief Check if a grid is consistent (all the rules are respected)
 * @param grid The grid to check
 * @return true if the grid is consistent, false otherwise
 */
bool is_consistent(grid_t *grid);

/**
 * @brief Function that check if a grid is valid. A valid grid is consistent grid whithout any grey
 * cell
 * @param grid The grid to check
 * @return true is the grid is valid, false otherwise
 */
bool is_valid(grid_t *grid);

#endif