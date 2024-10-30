#include <CUnit/Basic.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

#include "grid.h"
#include "grid_io.h"
#include "heuristics.h"

/**
 * @file heuristics_tests.h
 * @brief Unit tests for the heuristics
 */

/**
 * @fn CU_ErrorCode heuristics_run_test(CU_pSuite pSuite)
 * @brief Initialize and run the tests for the heuristics
 */
CU_ErrorCode heuristics_run_test(CU_pSuite pSuite);