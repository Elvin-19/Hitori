#include "hitori_test.h"

int main() {
  srand(time(NULL));
  if (CUE_SUCCESS != CU_initialize_registry())
    return CU_get_error();

  CU_pSuite pSuiteGrid = NULL;
  grid_run_test(pSuiteGrid);

  CU_pSuite pSuiteGridIO = NULL;
  grid_io_run_test(pSuiteGridIO);

  CU_pSuite pSuiteHeuristics = NULL;
  heuristics_run_test(pSuiteHeuristics);

  CU_basic_set_mode(CU_BRM_VERBOSE);
  CU_basic_run_tests();
  CU_cleanup_registry();
  return CU_get_error();
}