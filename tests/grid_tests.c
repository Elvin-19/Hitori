#include "grid_test.h"

static void test_allocate_grid() {
  grid_t grid;
  grid_allocate(&grid, MAX_GRID_SIZE);
  CU_ASSERT_PTR_NOT_NULL(&grid);
  CU_ASSERT_EQUAL(grid.size, MAX_GRID_SIZE);
  grid_free(&grid);
}

static void test_set_get_value() {
  grid_t grid;
  int i, j;
  for (int k = 0; k < NB_MAX_TEST; k++) {
    grid_allocate(&grid, MAX_GRID_SIZE);
    i = rand() % MAX_GRID_SIZE;
    j = rand() % MAX_GRID_SIZE;
    set_value(i, j, &grid, 'a');
    CU_ASSERT_EQUAL(get_value(i, j, &grid), 'a');
    grid_free(&grid);
  }
}

static void test_set_get_color() {
  grid_t grid;
  int i, j;
  for (int k = 0; k < NB_MAX_TEST; k++) {
    grid_allocate(&grid, MAX_GRID_SIZE);
    i = rand() % MAX_GRID_SIZE;
    j = rand() % MAX_GRID_SIZE;
    set_color(i, j, &grid, BLACK_COLOR);
    CU_ASSERT_EQUAL(get_color(i, j, &grid), BLACK_COLOR);
    grid_free(&grid);
  }
}

static void test_is_consistent() {
  grid_t grid;
  grid_allocate(&grid, 5);
  for (int i = 0; i < grid.size; i++) {
    for (int j = 0; j < grid.size; j++) {
      set_value(i, j, &grid, ((i + j) % 5) + 1 + '0');
      set_color(i, j, &grid, BLACK_COLOR);
    }
  }
  CU_ASSERT_FALSE(is_consistent(&grid));
  grid_free(&grid);
}

static void test_is_valid() {
  grid_t grid;
  grid_allocate(&grid, 5);
  for (int i = 0; i < grid.size; i++) {
    for (int j = 0; j < grid.size; j++) {
      set_value(i, j, &grid, ((i + j) % 5) + 1 + '0');
      set_color(i, j, &grid, WHITE_COLOR);
    }
  }
  CU_ASSERT_TRUE(is_consistent(&grid));
  grid_free(&grid);
}

CU_ErrorCode grid_run_test(CU_pSuite pSuiteGrid) {
  pSuiteGrid = CU_add_suite("GridTestSuite", 0, 0);

  if (NULL == pSuiteGrid) {
    CU_cleanup_registry();
    return CU_get_error();
  }

  if ((NULL == CU_add_test(pSuiteGrid, "Grid allocation             ",
                           test_allocate_grid)) ||
      (NULL == CU_add_test(pSuiteGrid, "Get / Set value in the grid ",
                           test_set_get_value)) ||
      (NULL == CU_add_test(pSuiteGrid, "Get / Set color in the grid ",
                           test_set_get_color)) ||
      (NULL == CU_add_test(pSuiteGrid, "Consistency of the grid     ",
                           test_is_consistent)) ||
      (NULL == CU_add_test(pSuiteGrid, "Validity of the grid        ",
                           test_is_valid))) {
    CU_cleanup_registry();
    return CU_get_error();
  }
  return CUE_SUCCESS;
}
