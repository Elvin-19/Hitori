#include "CUnit/Basic.h"
#include "grid.h"
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

#include "grid.h"
#include "grid_io.h"
#include "heuristics.h"

CU_ErrorCode heuristics_run_test(CU_pSuite pSuite);