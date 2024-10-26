#include "CUnit/Basic.h"
#include "grid.h"
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

#include "grid_io.h"

#define NB_TEST_FILE 10

typedef struct {
  int expected_return;
  char *file_name;
} file_parser_test_t;

CU_ErrorCode grid_io_run_test(CU_pSuite pSuite);