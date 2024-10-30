#include <CUnit/Basic.h>

#include "grid.h"

/**
 * @file grid_test.h
 * @brief Unit test for the grid module
 */

/**
 * @def NB_MAX_TEST
 * @brief Number of randoms tests to run for each function.
 */
#define NB_MAX_TEST 100

/**
 * @fn CU_ErrorCode grid_test_init()
 * @brief Initialize  and run the test for the grid module.
 */
CU_ErrorCode grid_run_test(CU_pSuite pSuite);