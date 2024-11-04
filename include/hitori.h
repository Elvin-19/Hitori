#ifndef GLOBALLIBS
#define GLOBALIBS

#include <fcntl.h>
#include <getopt.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#endif

#ifndef HITORIH
#define HITORIH

#include "generate.h"
#include "grid.h"
#include "grid_io.h"
#include "heuristics.h"

/**
 * @file hitori.h
 * @brief The main file of the program.
 * Do the argument parsing.
 */

/**
 * @enum mode_t
 * @brief The different modes of solving for the program.
 * MODE_FIRST : The program will stop after the first solution is found.
 * MODE_ALL : The program will search for all possible solutions.
 */
typedef enum { MODE_FIRST, MODE_ALL } mode_t;

/**
 * @struct configuration_t
 * @brief The structure that contains the configuration of the program.
 */
typedef struct configuration {
  int mode;
  int generation_grid_size;
  bool verbose;
  mode_t all;
  bool unique;
  bool output;

} configuration_t;

extern configuration_t config;

/**
 * @def GENERATION_MODE
 * @brief Define an arbitrary value for generation mode
 */
#define GENERATION_MODE 20

/**
 * @def SOLVER_MODE
 * @brief Define an arbitrary value for solver mode
 */
#define SOLVER_MODE 30

#endif
