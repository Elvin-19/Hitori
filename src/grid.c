
#include "../include/grid.h"

void grid_allocate(grid_t *grid, int size) {
    grid->size = size;
    grid->grid = (char **)malloc(size * sizeof(char *));
    for (int i = 0; i < size; i++) {
        if ( (grid->grid[i] = (char *)calloc(size, sizeof(char))) == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
    }
}

void grid_free(const grid_t *grid) {
    for (int i = 0; i < grid->size; i++) {
        free(grid->grid[i]);
    }
    free(grid->grid);
}

void grid_print(const grid_t *grid, FILE *fd) {
    for (int i = 0; i < grid->size; i++) {
        for (int j = 0; j < grid->size; j++) {
            fprintf(fd, "%c ", grid->grid[i][j]);
        }
        printf("\n");
    }
}

