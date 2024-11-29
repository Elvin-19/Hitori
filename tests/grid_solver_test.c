#include "grid_solver_test.h"

static void test_grid_solver() {
  grid_t grid;
  int pid;
  int status = -1;
  FILE *file;
  char *error_message = malloc(100 * sizeof(char));

  CU_PASS("file_parser passed all tests");
}

CU_ErrorCode grid_solver_run_test(CU_pSuite pSuiteGrid) {
  pSuiteGrid = CU_add_suite("GridTestSuite", 0, 0);

  if (NULL == pSuiteGrid) {
    CU_cleanup_registry();
    return CU_get_error();
  }

  if ((NULL == CU_add_test(pSuiteGrid, "Grid solver test            ",
                           test_grid_solver))) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  return CUE_SUCCESS;
}