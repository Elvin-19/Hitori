#include "heuristics_tests.h"

void all_white_around_black_test() {
  grid_t g;
  FILE *f = fopen("tests/assets/test.txt", "r");
  if (f == NULL) {
    CU_FAIL("File not oppenable");
  }

  file_parser(&g, f);
  CU_ASSERT(!all_white_around_black(&g));

  set_color(0, 0, &g, BLACK_COLOR);
  set_color(2, 2, &g, BLACK_COLOR);
  set_color(g.size - 1, g.size - 1, &g, BLACK_COLOR);
  CU_ASSERT(all_white_around_black(&g));

  grid_free(&g);
  fclose(f);
}

void sandwiched_number_test() {
  grid_t g;
  FILE *f = fopen("tests/assets/sandwich_test.txt", "r");
  if (f == NULL) {
    CU_FAIL("File not oppenable");
  }
  file_parser(&g, f);

  CU_ASSERT(sandwiched_number(&g));
  CU_ASSERT(!sandwiched_number(&g));

  // printf("\n");
  // grid_print(&g, stdout);
  grid_free(&g);
  fclose(f);
}

void no_two_white_with_same_value_test() {
  grid_t g;
  FILE *f = fopen("tests/assets/no_two_white_test.txt", "r");
  if (f == NULL) {
    CU_FAIL("File not oppenable");
  }
  file_parser(&g, f);
  set_color(0, 0, &g, WHITE_COLOR);

  CU_ASSERT(no_two_white_with_same_value(&g));
  CU_ASSERT(!no_two_white_with_same_value(&g));

  set_color(g.size - 2, g.size - 2, &g, WHITE_COLOR);

  CU_ASSERT(no_two_white_with_same_value(&g));
  CU_ASSERT(!no_two_white_with_same_value(&g));

  // printf("\n");
  // grid_print(&g, stdout);

  grid_free(&g);
  fclose(f);
}

CU_ErrorCode heuristics_run_test(CU_pSuite pSuiteHeuristics) {
  pSuiteHeuristics = CU_add_suite("HeuristicsTestSuite", 0, 0);

  if (NULL == pSuiteHeuristics) {
    CU_cleanup_registry();
    return CU_get_error();
  }

  if ((NULL == CU_add_test(pSuiteHeuristics,
                           "Test heuristic 1 : all_white_around_black       ",
                           all_white_around_black_test)) ||
      (NULL == CU_add_test(pSuiteHeuristics,
                           "Test heuristic 2 : sandwiched_number            ",
                           sandwiched_number_test)) ||
      (NULL == CU_add_test(pSuiteHeuristics,
                           "Test heuristic 3 : no_two_white_with_same_value ",
                           no_two_white_with_same_value_test))) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  return CUE_SUCCESS;
}
