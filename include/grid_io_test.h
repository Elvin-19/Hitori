#include <CUnit/Basic.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

#include "grid.h"
#include "grid_io.h"

/**
 * @file grid_io_test.h
 * @brief Unit tests for the grid_io module
 */

/**
 * @def NB_TEST_FILE
 * @brief The number of test files to test
 */
#define NB_TEST_FILE 10

/**
 * @struct file_parser_test_t
 * @brief A structure to link a file and the expected return of the parser.
 */
typedef struct {
  int expected_return;
  char *file_name;
} file_parser_test_t;

/**
 * @fn CU_ErrorCode test_file_parser()
 * @brief Initialize and run the test for the grid_io module.
 */
CU_ErrorCode grid_io_run_test(CU_pSuite pSuite);