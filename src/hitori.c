#include "hitori.h"

configuration_t config;

#ifndef TESTING

static configuration_t parameter_parser(int argc, char **argv) {
  // Option parser structure
  struct option long_options[] = {{"help", no_argument, 0, 'h'},
                                  {"verbose", no_argument, 0, 'v'},
                                  {"output", required_argument, 0, 'o'},
                                  {"all", no_argument, 0, 'a'},
                                  {"unique", no_argument, 0, 'u'},
                                  {"generate", optional_argument, 0, 'g'}};

  configuration_t configuration = {SOLVER_MODE, -1,    false, false,
                                   false,       false, stdout};

  int opt_index = 0;
  int opt;

  // Parameter parser
  while ((opt = getopt_long(argc, argv, "hvo:aug::", long_options,
                            &opt_index)) != -1) {
    switch (opt) {
    // Invalid option
    case '?':
      fprintf(stderr, "Invalid or missing option/parameter : -%c\n", optopt);
      exit(EXIT_FAILURE);
    case 'h':
      printf("Usage: hitori [-a|-o FILE|-v|-h] FILE \n");
      printf("       hitori -gSIZE [-u|-o FILE|-v|-h] \n");
      printf("Solve or generate hitori grids of size: "
             "3 to 15 \n");
      printf("  -a, --all                 search for "
             "all possible solutions \n");
      printf("  -gN, --generate[=N]       generate a "
             "grid of size NxN "
             "(default:4) \n");
      printf("  -o FILE, --output FILE    write output "
             "to FILE \n");
      printf("  -u, --unique              generate a "
             "grid with a unique "
             "solution \n");
      printf("  -v, --verbose             verbose "
             "output \n");
      printf("  -h, --help                display this "
             "help and exit \n");
      exit(EXIT_SUCCESS);
    case 'v':
      configuration.verbose = true;
      break;
    case 'o':
      if (optarg == NULL) {
        perror("No output file specified");
        exit(EXIT_FAILURE);
      }
      configuration.output_file = fopen(optarg, "w");
      if (configuration.output_file == NULL) {
        perror("Cannot open output file");
        exit(EXIT_FAILURE);
      }
      configuration.output = true;
      break;
    case 'a':
      configuration.all = MODE_ALL;
      break;
    case 'u':
      fprintf(
          stdout,
          "The generation of grid with unique solution is not implemented.\n");
      configuration.unique = true;
      break;
    case 'g':
      configuration.mode = GENERATION_MODE;
      configuration.generation_grid_size = 5;
      if (optarg == NULL) {
        break;
      }
      configuration.generation_grid_size = atoi(optarg);
      if ((configuration.generation_grid_size < 3) ||
          (configuration.generation_grid_size > 15)) {
        perror("The size of the grid is not "
               "comprised between 3 and 15");
        exit(EXIT_FAILURE);
      }
      break;
    }
  }

  // Check the possible conflict between solver mode and unique option
  if ((configuration.mode == SOLVER_MODE) && (configuration.unique == true)) {
    perror("The options unique is incompatible with the solver "
           "mode");
    exit(EXIT_FAILURE);
  }

  // Check the possible conflict between generation mode and "all"
  // option
  if ((configuration.mode == GENERATION_MODE) && (configuration.all == true)) {
    perror("The option all is incompatible with the generation "
           "mode");
    exit(EXIT_FAILURE);
  }

  // Check the possible conflict between options verbose and output
  if ((configuration.output == true) && (configuration.verbose == true)) {
    perror("The option verbose is incompatible with the option "
           "output");
    exit(EXIT_FAILURE);
  }

  // Check that the last parameter is a file when in solver mode
  if (configuration.mode == SOLVER_MODE) {
    if (argc < 2) {
      fprintf(stderr, "Error : There is no input file\n");
      exit(EXIT_FAILURE);
    }
    int fdtemp = -1;
    // trying to open the last element of argv to see if its a
    // file or not
    if ((fdtemp = open(argv[argc - 1], O_RDONLY)) == -1) {
      perror("Cannot open the input file");
      exit(EXIT_FAILURE);
    }
    else {
      close(fdtemp);
    }
  }
  return configuration;
}

void binary_print(cell_t c) {
  for (int i = 7; i >= 0; i--) {
    printf("%d", (c >> i) & 0x1);
  }
}

int main(int argc, char *argv[]) {
#ifdef DEBUG
  printf("====== DEBUG MODE ======\n");
#endif

  config = parameter_parser(argc, argv);
  grid_t grid;

  if (config.mode == GENERATION_MODE) {

    grid_generate(&grid);
    grid_print(&grid, config.output_file);
    grid_free(&grid);
    fclose(config.output_file);

    return 0;
  }
  else {
    int return_value = EXIT_SUCCESS;
    FILE *f;
    f = fopen(argv[argc - 1], "r");
    if (f == NULL) {
      fclose(config.output_file);
      perror("Cannot open the input file in main");
      exit(EXIT_FAILURE);
    }

    file_parser(&grid, f);
#ifdef DEBUG
    if (config.all == MODE_ALL) {
      printf("All mode\n");
    }
    else {
      printf("First mode\n");
    }
#endif
    if (grid_solver(&grid, config.all) == NULL) {
      fprintf(stderr, "The grid solver has not found any solution\n");
      return_value = EXIT_FAILURE;
    }

    grid_free(&grid);
    fclose(f);
    fclose(config.output_file);

    return return_value;
  }
}
#endif
