#include <CUnit/Basic.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

#include "grid_solver.h"

/**
 * @file grid_solver_test.h
 * @brief Unit tests for the grid_solver module
 */

/**
 * @def NB_TEST_FILE
 * @brief The number of test files to test
 */
#define NB_TEST_FILE 10

/**
 * @fn CU_ErrorCode grid_solver_run_test(CU_pSuite pSuite);
 * @brief Initialize and run the test for the grid_io module.
 */
CU_ErrorCode grid_solver_run_test(CU_pSuite pSuite);