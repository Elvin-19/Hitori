#include "grid_io_test.h"

static void test_file_parser() {
  grid_t grid;
  int pid;
  int status = -1;
  FILE *file;
  char *error_message = malloc(100 * sizeof(char));

  file_parser_test_t test[NB_TEST_FILE] = {{EXIT_SUCCESS, "tests/assets/solving_1_solution.txt"},
                                           {EXIT_SUCCESS, "tests/assets/solving_easy.txt"},
                                           {EXIT_SUCCESS, "tests/assets/solving_nosolution.txt"},
                                           {EXIT_SUCCESS, "tests/assets/solving_x_solutions.txt"},
                                           {EXIT_SUCCESS, "tests/assets/syntax_correct.txt"},
                                           {EXIT_FAILURE, "tests/assets/syntax_incorrect1.txt"},
                                           {EXIT_FAILURE, "tests/assets/syntax_incorrect2.txt"},
                                           {EXIT_FAILURE, "tests/assets/syntax_incorrect3.txt"},
                                           {EXIT_SUCCESS, "tests/assets/syntax_incorrect4.txt"},
                                           {EXIT_SUCCESS, "tests/assets/test.txt"}};

  for (int i = 0; i < 7; i++) {
    file = fopen(test[i].file_name, "r");
    if (file == NULL) {
      sprintf(error_message, "Failed to open file %s", test[i].file_name);
      perror(error_message);
      free(error_message);
      return;
    }
    pid = fork();
    if (pid == 0) {
      close(STDOUT_FILENO);
      close(STDERR_FILENO);
      file_parser(&grid, file);
      exit(EXIT_SUCCESS);
    }
    waitpid(pid, &status, 0);
    if ((status >> 8) != test[i].expected_return) {
      sprintf(error_message, "File parsing failed with file %s - Expected %d / Reality %d",
              test[i].file_name, test[i].expected_return, (status >> 8));
      perror(error_message);
      free(error_message);
      return;
    }
    fclose(file);
  }
  free(error_message);

  CU_PASS("file_parser passed all tests");
}

CU_ErrorCode grid_io_run_test(CU_pSuite pSuiteGrid) {
  pSuiteGrid = CU_add_suite("GridTestSuite", 0, 0);

  if (NULL == pSuiteGrid) {
    CU_cleanup_registry();
    return CU_get_error();
  }

  if ((NULL == CU_add_test(pSuiteGrid, "File parser test            ", test_file_parser))) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  return CUE_SUCCESS;
}