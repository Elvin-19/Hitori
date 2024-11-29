#ifndef GRIDH
#define GRIDH

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/**
 * @file grid.h
 * @brief This file contains the definition of the grid type and the functions
 * to manipulate it.
 */

/**
 * @typedef cell_t
 * @brief The type of a cell in the grid
 * A cell is a byte, and each bit is used for a specific purpose. From left to
 * right :
 * - 1 bit : Used for research operations (1 if the cell has been visited during
 * the research)
 * - 3 bits : Color ( each bit represent a color )
 * - 4 bits : Character value
 */
typedef __uint8_t cell_t;

/**
 * @typedef color_t
 * @brief The type of a color in the grid
 */
typedef __uint8_t color_t;
/**
 * @struct grid_t
 * @brief The grid type.
 * A grid is a 2-dimensional array of cells.
 * A grid know its size.
 */
typedef struct {
  int size;        // Number of elements in a row
  cell_t **grid;   // Pointer to the grid
} grid_t;

/**
 * @def MAX_GRID_SIZE
 * @brief The maximum size of a grid
 * This value is set to 15 because we can only store 15 differents characters in
 * 4 bits.
 */
#define MAX_GRID_SIZE 15

/**
 * @def COLOR_MASK
 * @brief The mask to get the color of a cell
 * This mask cover the 3 bits used to stocks the three colors
 */
#define COLOR_MASK 0x70

/**
 * @def GREY_COLOR
 * @brief The grey color's value
 */
#define GREY_COLOR 0x40

/**
 * @def BLACK_COLOR
 * @brief The black color's value
 */
#define BLACK_COLOR 0x20

/**
 * @def WHITE_COLOR
 * @brief The white color's value
 */
#define WHITE_COLOR 0x10

/**
 * @def RESEARCH_MASK
 * @brief The mask to get the research bit of a cell
 */
#define RESEARCH_MASK 0x80

/**
 * @def CHARACTER_MASK
 * @brief The mask to get the character of a cell
 */
#define CHARACTER_MASK 0x0F

/**
 * @fn bool is_index_oob(int i, int j, grid_t *grid)
 * @brief Check if a pair of index in a given grid is out of bounds
 * @param i The row index
 * @param j The column index
 * @param grid The grid
 * @return true if the index is out of bounds, false otherwise
 */
bool is_index_oob(int i, int j, grid_t *grid);

/**
 * @fn void set_value(int i, int j, grid_t *grid, char c)
 * @brief Set the value of a cell in the grid. This function will only set the
 * character's value without the color.
 * @param i The row index
 * @param j The column index
 * @param grid The grid
 * @param c The character to set
 * @return void
 */
void set_value(int i, int j, grid_t *g, char c);

/**
 * @fn char get_value(int i, int j, grid_t *grid)
 * @brief Get the value of a cell in the grid. This function will only get the
 * character's value without the color.
 * @param i The row index
 * @param j The column index
 * @param g The grid
 * @return A char containing the value of the cell, or EXIT_FAILURE if i or j is
 * incorrect.
 */
char get_value(int i, int j, grid_t *g);

/**
 * @fn void set_color(int i, int j, grid_t *grid, color_t c)
 * @brief Set the color of a cell in the grid.
 * @param i The row index
 * @param j The column index
 * @param grid The grid
 * @return void
 */
void set_color(int i, int j, grid_t *g, color_t c);

/**
 * @fn color_t get_color(int i, int j, grid_t *grid)
 * @brief Get the color of a cell in the grid. The color of a cell is the byte
 * with only the corresponding bit set to 1.
 * @param i The row index
 * @param j The column index
 * @param g The grid
 * @param c The color to set
 * @return A color_t containing the value of the color.
 */
color_t get_color(int i, int j, grid_t *g);

cell_t int_to_encoded_char(int i);

/**
 * @fn void grid_allocate(grid_t *grid, int size)
 * @brief Allocate memory for a grid
 * @param grid The grid to allocate
 * @param size The size of the grid
 * @return void
 */
void grid_allocate(grid_t *grid, int size);

/**
 * @fn void grid_free(grid_t *grid)
 * @brief Free the memory allocated for a grid
 * @param grid The grid to free
 * @return void
 */
void grid_free(grid_t *grid);

/**
 * @fn void grid_print(grid_t *grid, FILE *fd)
 * @brief Print a grid to a file descriptor
 * @param grid The grid to print
 * @param fd The file descriptor of the output stream
 * @return void
 */
void grid_print(grid_t *grid, FILE *fd);

/**
 * @fn void grid_reset_research_bit(grid_t *g)
 * @brief Put the research bit of all the cells in a grid to 0
 * @param g The grid
 * @return void
 */
void grid_reset_research_bit(grid_t *g);

/**
 * @fn bool is_index_oob(int i, int j,
 * @brief Check if a grid is consistent (all the rules are respected)
 * @param grid The grid to check
 * @return true if the grid is consistent, false otherwise
 */
bool is_consistent(grid_t *grid);

/**
 * @fn bool is_valid(grid_t *grid)
 * @brief Function that check if a grid is valid. A valid grid is consistent
 * grid whithout any grey cell
 * @param grid The grid to check
 * @return true is the grid is valid, false otherwise
 */
bool is_valid(grid_t *grid);

/**
 * @fn void grid_select_best_choice(grid_t* g, int *i, int *j)
 * @brief This function will support the heuristics during the resolution of a
 * grid. It will select the best cell to make an arbitrary choice.
 * The objective is to find the cell that should have the most impact if its
 * color should change.
 * The actual algorithm select the cell that has the most cells with the same
 * value in its row and column.
 * @param g The grid
 * @param i The row index of the best cell
 * @param j The column index of the best cell
 * @return void
 * @note The cell selected isn't modified in the function.
 * @note The the choice is return by the i and j pointers.
 * @note The function cannot select a cell that has the research bit set.
 */
void grid_select_best_choice(grid_t *g, int *i, int *j);

/**
 * @fn grid_copy(grid_t *gs, grid_t *gd)
 * @brief Make a deep copy of a grid
 * @param gs The source grid
 * @param gd The destination grid
 * @return void
 * @note The function will use the research bit to not select the same cell
 * several times
 * @note The source grid and the destination grid must have the same size.
 */
void grid_copy(grid_t *gs, grid_t *gd);

#endif