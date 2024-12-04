
#include "grid.h"
#include "hitori.h"

#define ANSI_BG_BLACK "\x1b[48;5;0;38;5;255m"
#define ANSI_BG_WHITE "\x1b[48;5;255;38;5;0m"
#define ANSI_BG_GREY  "\x1b[48;5;8;38;5;7m"
#define ANSI_RESET    "\x1b[0m"

/**
 * @file grid.c
 * @brief Implementation of functions to manipulate a grid
 */

/**
 * @brief This function is decoding a byte from the grid into a character
 * @param c The byte to decode
 * @return The decoded character
 */
static char grid_char_decode(cell_t c) {
  char r;
  c = c & CHARACTER_MASK;   // Only keep the caracter's part of the byte.
  if ((c >= 1) && (c <= 9)) {
    r = '0' + c;
  }
  if ((c >= 10) && (c <= 15)) {
    r = 'a' + c - 10;
  }

  return r;
}

/**
 * @brief This function is encoding a character into a byte for the grid
 * @param c The character to encode
 * @return The encoded byte
 */
static cell_t grid_char_encode(char c) {
  cell_t r = 0x00;
  if ((c >= '1') && (c <= '9')) {
    r = (cell_t) (c - '1' + 1);
  }
  if ((c >= 'a') && (c <= 'f')) {
    r = (cell_t) (c - 'a' + 10);
  }

  return r;
}

bool is_index_oob(int i, int j, grid_t *grid) {
  return ((i < 0) || (i >= grid->size) || (j < 0) || (j >= grid->size));
}

void set_value(int i, int j, grid_t *grid, char c) {
  if (is_index_oob(i, j, grid)) {
    fprintf(stderr, "set_value : Invalid index in the grid i:%d j:%d\n", i, j);
    exit(EXIT_FAILURE);
  }
  grid->grid[i][j] = grid->grid[i][j] | grid_char_encode(c);
}

char get_value(int i, int j, grid_t *grid) {
  if (is_index_oob(i, j, grid)) {
    fprintf(stderr, "get_value : Invalid index in the grid i:%d j:%d\n", i, j);
    exit(EXIT_FAILURE);
  }
  return grid_char_decode(grid->grid[i][j]);
}

void set_color(int i, int j, grid_t *g, color_t c) {
  if (is_index_oob(i, j, g)) {
    fprintf(stderr, "Invalid index in the grid during set_color (i=%d, j=%d)\n",
            i, j);
    exit(EXIT_FAILURE);
  }
  if ((c & GREY_COLOR) || (c & BLACK_COLOR) || (c & WHITE_COLOR)) {
    g->grid[i][j] = (g->grid[i][j] & CHARACTER_MASK) | c;
  }
  else {
    fprintf(stderr, "Invalid color\n");
    exit(EXIT_FAILURE);
  }
}

color_t get_color(int i, int j, grid_t *g) {
  if (is_index_oob(i, j, g)) {
    fprintf(stderr, "Invalid index in the grid during get_color (i=%d, j=%d)\n",
            i, j);
    exit(EXIT_FAILURE);
  }
  return (g->grid[i][j] & COLOR_MASK);
}

cell_t int_to_encoded_char(int i) {
  if ((i > 0) && (i <= 9)) {
    return grid_char_encode('0' + i);
  }
  if ((i >= 10) && (i <= 15)) {
    return grid_char_encode('a' + i - 10);
  }
  return 0;
}

void grid_allocate(grid_t *grid, int size) {
  grid->size = size;
  grid->grid = malloc(size * sizeof(cell_t *));
  for (int i = 0; i < size; i++) {
    if ((grid->grid[i] = (cell_t *) calloc(size, sizeof(cell_t))) == NULL) {
      fprintf(stderr, "Memory allocation failed\n");
      exit(EXIT_FAILURE);
    }
  }
}

void grid_free(grid_t *grid) {
  for (int i = 0; i < grid->size; i++) {
    free(grid->grid[i]);
  }
  free(grid->grid);
}

void grid_print(grid_t *grid, FILE *fd) {
  if (config.output && (config.mode == GENERATION_MODE)) {
    for (int i = 0; i < grid->size; i++) {
      for (int j = 0; j < grid->size; j++) {
        fprintf(fd, "%c ", grid_char_decode(grid->grid[i][j]));
      }
      fprintf(fd, "\n");
    }
  }
  else {
    for (int i = 0; i < grid->size; i++) {
      for (int j = 0; j < grid->size; j++) {
        const char *ansi_code;
        switch (get_color(i, j, grid)) {
        case BLACK_COLOR:
          ansi_code = ANSI_BG_BLACK;
          break;
        case WHITE_COLOR:
          ansi_code = ANSI_BG_WHITE;
          break;
        case GREY_COLOR:
          ansi_code = ANSI_BG_GREY;
          break;
        default:
          ansi_code = ANSI_RESET;
          break;
        }
        fprintf(fd, "%s %c %s", ansi_code, grid_char_decode(grid->grid[i][j]),
                ANSI_RESET);
      }
      fprintf(fd, "\n");
    }
  }
}

void grid_reset_research_bit(grid_t *g) {
  for (int i = 0; i < g->size; i++) {
    for (int j = 0; j < g->size; j++) {
      g->grid[i][j] &= ~RESEARCH_MASK;
    }
  }
}

/**
 * @brief Recursive function to search for all the white cells reachable
 * from a cell
 * @param i The row index
 * @param j The column index
 * @param grid The grid
 * @return void
 */
static void path_search(int i, int j, grid_t *grid) {
  if (is_index_oob(i, j, grid) || (get_color(i, j, grid) & BLACK_COLOR) ||
      (grid->grid[i][j] & RESEARCH_MASK)) {
    return;
  }

  grid->grid[i][j] = grid->grid[i][j] | RESEARCH_MASK;

  path_search(i + 1, j, grid);
  path_search(i - 1, j, grid);
  path_search(i, j + 1, grid);
  path_search(i, j - 1, grid);
}

/**
 * @fn static void search_non_color_cell(int *i, int *j, grid_t *grid,
 * color_t color)
 * @brief Search for the first cell in the grid that is not colored in the
 * given color.
 * @param i The row index
 * @param j The column index
 * @param grid The grid
 * @param color The color that we want to avoid
 * @return void
 */
static void search_non_color_cell(int *i, int *j, grid_t *grid, color_t color) {
  for (*i = 0; *i < grid->size; (*i)++) {
    for (*j = 0; *j < grid->size; (*j)++) {
      if (get_color(*i, *j, grid) & ~color) {
        return;
      }
    }
  }
}

/**
 * @brief Check if for a cell, the first rule of consistency is respected :
 *    - At most one occurrence of a number colored in white in any line or
 *      column
 * @param i The row index
 * @param j The column index
 * @param grid The grid
 * @return true if the rule is respected, false otherwise
 */
static bool is_column_line_consistent(int i, int j, grid_t *grid) {
  char original_value = grid_char_decode(grid->grid[i][j]);
  for (int k = 0; k < grid->size; k++) {
    // Check the line
    if ((j != k) && (grid_char_decode(grid->grid[i][k]) == original_value) &&
        (get_color(i, k, grid) & WHITE_COLOR)) {
      return false;
    }
    // Check the column
    if ((i != k) && (grid_char_decode(grid->grid[k][j]) == original_value) &&
        (get_color(k, j, grid) & WHITE_COLOR)) {
      return false;
    }
  }
  return true;
}

/**
 * @brief Check if for a cell, the second rule of consistency is respected :
 *    - No two black cells are adjacent, neither horizontally nor vertically
 * @param i The row index
 * @param j The column index
 * @param grid The grid
 * @return true if the rule is respected, false otherwise
 * @note This function is made to be use in loop, so we will check only at
 * i+1 and j+1 because i-1 and j-1 has already been tested (if not, they are
 * not black)
 */
static bool is_consecutive_black(int i, int j, grid_t *grid) {
  return !(((i + 1) < grid->size) &&
           (get_color(i + 1, j, grid) & BLACK_COLOR)) &&
         !(((j + 1) < grid->size) && (get_color(i, j + 1, grid) & BLACK_COLOR));
}

/**
 * @brief Function to verify the third rule of consistency :
 *    - No non-black cells are cut from the rest of the grid.
 * @param i The row index
 * @param j The column index
 * @param grid The grid
 * @return void
 */
static bool is_all_white_reachable(grid_t *grid) {
  grid_t grid_save;
  grid_allocate(&grid_save, grid->size);
  grid_copy(grid, &grid_save);
  grid_reset_research_bit(grid);
  int i = 0, j = 0;
  bool return_value = true;

  search_non_color_cell(&i, &j, grid, BLACK_COLOR);

  path_search(i, j, grid);

  for (i = 0; i < grid->size; i++) {
    for (j = 0; j < grid->size; j++) {
      if (get_color(i, j, grid) & ~BLACK_COLOR) {
        if (grid->grid[i][j] & RESEARCH_MASK) {
          grid->grid[i][j] = grid->grid[i][j] & ~RESEARCH_MASK;
        }
        else {
          return_value = false;
        }
      }
    }
  }

  grid_copy(&grid_save, grid);
  grid_free(&grid_save);
  return return_value;
}

bool is_consistent(grid_t *grid) {
  for (int i = 0; i < grid->size; i++) {
    for (int j = 0; j < grid->size; j++) {
      // Check if the lines and the collumns are consistent
      if (get_color(i, j, grid) & WHITE_COLOR) {
        if (!is_column_line_consistent(i, j, grid)) {
          return false;
        }
      }
      // Check if there is two consecutives blacks cells
      if (get_color(i, j, grid) & BLACK_COLOR) {
        if (!is_consecutive_black(i, j, grid)) {
          return false;
        }
      }
    }
  }
  return is_all_white_reachable(grid);
}

bool is_valid(grid_t *grid) {
  for (int i = 0; i < grid->size; i++) {
    for (int j = 0; j < grid->size; j++) {
      if (get_color(i, j, grid) & GREY_COLOR) {
        return false;
      }
    }
  }
  return is_consistent(grid);
}

/**
 * @fn static int count_value_in_row_column(grid_t *g, int i, int j)
 * @brief This function is counting the number of cells with the same value
 * than a given cell in its row/column
 * @param g The grid
 * @param i The row index
 * @param j The column index
 * @return the total count
 */
static int count_value_in_row_column(grid_t *g, int i, int j) {
  int counter = 0;
  char target_value = get_value(i, j, g);
  for (int k = 0; k < g->size; k++) {
    if ((k != i) && (get_value(k, j, g) == target_value)) {
      counter++;
    }
    if ((k != j) && (get_value(i, k, g) == target_value)) {
      counter++;
    }
  }
  return counter;
}

void grid_select_best_choice(grid_t *g, int *i, int *j) {
  int max_count = -1;
  int current_count;
  int k, l;
  // Search for the first grey cell of the grid to start the research
  for (k = 0; k < g->size; k++) {
    for (l = 0; l < g->size; l++) {
      if ((get_color(k, l, g) & GREY_COLOR)) {
        current_count = count_value_in_row_column(g, k, l);
        if (current_count > max_count) {
          *i = k;
          *j = l;
          max_count = current_count;
        }
      }
    }
  }
  if (max_count == -1) {
    *i = -1;
    *j = -1;
  }
}

void grid_copy(grid_t *gs, grid_t *gd) {

  if (gs->size != gd->size) {
    fprintf(stderr, "grid_copy : The two grids must have the same size\n");
    exit(EXIT_FAILURE);
  }
  for (int i = 0; i < gs->size; i++) {
    for (int j = 0; j < gs->size; j++) {
      gd->grid[i][j] = gs->grid[i][j];
    }
  }
}