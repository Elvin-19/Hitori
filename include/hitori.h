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

#include "grid.h"
#include "grid_io.h"
#include "heuristics.h"

typedef struct configuration {
  int mode;
  int generation_grid_size;
  bool verbose;
  bool all;
  bool unique;
  bool output;

} configuration_t;

#define GENERATION_MODE 20
#define SOLVER_MODE     30

#endif
