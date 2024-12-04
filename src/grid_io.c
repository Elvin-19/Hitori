
#include "grid_io.h"

/**
 * @file
 * @brief Implementation of functions to read a grid from a file.
 */

/**
 * @brief Check if a given character is a valid character for the grid
 * @param c The character to check
 * @return true if the character is valid, false otherwise
 */
static bool check_char(const char c) {
  return (((c >= '0') && (c <= '9')) || ((c >= 'a') && (c <= 'f')));
}

void file_parser(grid_t *grid, FILE *grid_file) {
  char line[MAX_GRID_SIZE];
  char c;
  int size = 0;

  for (int i = 0; (c = (char) fgetc(grid_file)) != '\n'; i++) {
    if ((c == '#')) {
      while ((c = (char) fgetc(grid_file)) != '\n')
        ;
    }
    if (check_char(c)) {
      line[size] = c;
      size++;
    }
  }

  if ((size < 3) || (size > MAX_GRID_SIZE)) {
    fprintf(stderr,
            "Invalid format in the file, the grid is too small or too big\n");
    exit(EXIT_FAILURE);
  }

  grid_allocate(grid, size);
  for (int i = 0; i < size; i++) {
    grid->grid[0][i] = 0x00;
    set_value(0, i, grid, line[i]);
    set_color(0, i, grid, GREY_COLOR);
  }

  int i = 1, j = 0;
  do {
    c = (char) fgetc(grid_file);
    if ((c == '#') && (j == 0)) {
      do {
        c = (char) fgetc(grid_file);
      } while ((c != '\n') && (c != EOF));
    }
    if (i == size) {
      // Autorizing the last line of the file to be empty
      if ((c = (char) fgetc(grid_file)) == EOF) {
        break;
      }
      fprintf(stderr, "Invalid format in the file, too "
                      "many lines\n");
      grid_free(grid);
      exit(EXIT_FAILURE);
    }

    else if ((c == '\n')) {
      if (j != size) {
        fprintf(stderr, "Invalid format in the line %d\n", i);
        grid_free(grid);
        exit(EXIT_FAILURE);
      }
      else {
        i++;
        j = 0;
      }
    }
    else if (check_char(c)) {
      grid->grid[i][j] = 0x00;
      set_value(i, j, grid, c);
      set_color(i, j, grid, GREY_COLOR);
      j++;
    }
    else if (c == ' ') {
      continue;
    }
    else if (c == EOF) {
      if (j != size) {
        fprintf(stderr, "Invalid format in the line %d\n", i);
        grid_free(grid);
        exit(EXIT_FAILURE);
      }
      break;
    }
    else {
      fprintf(stderr, "Invalid character '%c' in grid file\n", c);
      grid_free(grid);
      exit(EXIT_FAILURE);
    }

  } while (c != EOF);
}
