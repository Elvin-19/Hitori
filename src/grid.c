
#include "grid.h"

#define ANSI_BG_BLACK "\x1b[48;5;0;38;5;255m"
#define ANSI_BG_WHITE "\x1b[48;5;255;38;5;0m"
#define ANSI_BG_GREY  "\x1b[48;5;8;38;5;7m"
#define ANSI_RESET    "\x1b[0m"

/**
 * @brief Check if a pair of index in a given grid is out of bounds
 * @param i The row index
 * @param j The column index
 * @param grid The grid
 * @return true if the index is out of bounds, false otherwise
 */
static bool is_index_oob(int i, int j, grid_t *grid) {
  return ((i < 0) || (i >= grid->size) || (j < 0) || (j >= grid->size));
}

/**
 * @brief This function is decoding a byte from the grid into a character
 * @param c The byte to decode
 * @return The decoded character
 */
static char grid_char_decode(__uint8_t c) {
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
static __uint8_t grid_char_encode(char c) {
  __uint8_t r = 0x00;
  if ((c >= '1') && (c <= '9')) {
    r = (__uint8_t) (c - '1' + 1);
  }
  if ((c >= 'a') && (c <= 'f')) {
    r = (__uint8_t) (c - 'a' + 10);
  }

  return r;
}

/**
 * @brief Set the value of a cell in the grid. This function will only set the character's value
 * without the color.
 * @param i The row index
 * @param j The column index
 * @param grid The grid
 * @param c The character to set
 * @return void
 */
void set_value(int i, int j, grid_t *grid, char c) {
  if (is_index_oob(i, j, grid)) {
    fprintf(stderr, "set_value : Invalid index in the grid i:%d j:%d\n", i, j);
    exit(EXIT_FAILURE);
  }
  grid->grid[i][j] = grid->grid[i][j] | grid_char_encode(c);
}

/**
 * @brief Get the value of a cell in the grid. This function will only return the character's value
 * without the color
 * @param i The row index
 * @param j The column index
 * @param grid The grid
 * @return The character in the cell
 */
char get_value(int i, int j, grid_t *grid) {
  if (is_index_oob(i, j, grid)) {
    fprintf(stderr, "get_value : Invalid index in the grid i:%d j:%d\n", i, j);
    exit(EXIT_FAILURE);
  }
  return grid_char_decode(grid->grid[i][j]);
}

/**
 * @brief Set the color of a cell in the grid. The color of a cell is the byte with only the
 * corresponding bit set to 1.
 * @param i The row index
 * @param j The column index
 * @param g The grid
 * @param c The color to set
 * @return void
 */
void set_color(int i, int j, grid_t *g, __uint8_t c) {
  if (is_index_oob(i, j, g)) {
    fprintf(stderr, "Invalid index in the grid\n");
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

/**
 * @brief Get the color of a cell in the grid. The color of a cell is the byte with only the
 * corresponding bit set to 1.
 * @param i The row index
 * @param j The column index
 * @param g The grid
 * @return The color of the cell
 */
__uint8_t get_color(int i, int j, grid_t *g) {
  if (is_index_oob(i, j, g)) {
    fprintf(stderr, "Invalid index in the grid during get_color (i=%d, j=%d)\n", i, j);
    exit(EXIT_FAILURE);
  }
  return (g->grid[i][j] & COLOR_MASK);
}

/**
 * @brief Allocate memory for a grid
 * @param grid The grid to allocate
 * @param size The size of the grid
 * @return void
 */
void grid_allocate(grid_t *grid, int size) {
  grid->size = size;
  grid->grid = malloc(size * sizeof(__uint8_t *));
  for (int i = 0; i < size; i++) {
    if ((grid->grid[i] = (__uint8_t *) calloc(size, sizeof(__uint8_t))) == NULL) {
      fprintf(stderr, "Memory allocation failed\n");
      exit(EXIT_FAILURE);
    }
  }
}

/**
 * @brief Free the memory allocated for a grid
 * @param grid The grid to free
 * @return void
 */
void grid_free(grid_t *grid) {
  for (int i = 0; i < grid->size; i++) {
    free(grid->grid[i]);
  }
  free(grid->grid);
}

/**
 * @brief Print a grid to a file descriptor
 * @param grid The grid to print
 * @param fd The file descriptor of the output stream
 * @return void
 */
void grid_print(grid_t *grid, FILE *fd) {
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
      fprintf(fd, "%s %c %s", ansi_code, grid_char_decode(grid->grid[i][j]), ANSI_RESET);
    }
    printf("\n");
  }
}

/**
 * @brief Check if for a cell, the first rule of consistency is respected :
 *    - At most one occurrence of a number colored in white in any line or column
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
        (get_color(i, k, grid) & WHITE_COLOR)) {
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
 */
static bool is_consecutive_black(int i, int j, grid_t *grid) {
  return !((i > 0) && (get_color(i - 1, j, grid) & BLACK_COLOR)) &&
         !(((i + 1) < grid->size) && (get_color(i + 1, j, grid) & BLACK_COLOR)) &&
         !((j > 0) && (get_color(i, j - 1, grid) & BLACK_COLOR)) &&
         !(((j + 1) < grid->size) && (get_color(i, j + 1, grid) & BLACK_COLOR));
}

/**
 * @brief Recursive function to search for all the white cells reachable from a cell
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
 * @brief Search for the first non black cell in the grid. This sub-function is used to start the
 * path search on a white cell
 * @param i The row index
 * @param j The column index
 * @param grid The grid
 * @return void
 */
static void search_non_black_cell(int *i, int *j, grid_t *grid) {
  for (*i = 0; *i < grid->size; (*i)++) {
    for (*j = 0; *j < grid->size; (*j)++) {
      if (get_color(*i, *j, grid) & ~BLACK_COLOR) {
        return;
      }
    }
  }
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
  int i = 0, j = 0;
  bool return_value = true;

  search_non_black_cell(&i, &j, grid);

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
  return return_value;
}

/**
 * @brief Check if a grid is consistent (all the rules are respected)
 * @param grid The grid to check
 * @return true if the grid is consistent, false otherwise
 */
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
/**
 * @brief Function that check if a grid is valid. A valid grid is consistent grid whithout any grey
 * cell
 * @param grid The grid to check
 * @return true is the grid is valid, false otherwise
 */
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