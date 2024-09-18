
#include "../include/hitori.h"

#include <stdio.h>
#include <stdlib.h>


int main(){
    int grid[GRID_SIZE][GRID_SIZE];
    for (int i = 0 ; i < GRID_SIZE ; i++) {
        for (int j = 0 ; j < GRID_SIZE ; j ++) {
            grid[i][j] = 0;
            printf("%i ", grid[i][j]);
        }
        printf("\n");
    }
    

    return 0;
} 

