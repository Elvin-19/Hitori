# Directories
SRC_DIR = src
TEST_DIR = tests
REPORT_DIR = report

# Compiler flags
CFLAGS = -std=c11 -Wall -Wextra -g
CPPFLAGS = -Iinclude

LDFLAGS = -L/usr/lib
LDLIBS = -lcunit

# Executable name
TARGET = hitori
TEST_TARGET = tests/hitori_tests

# Source and Object files
SRC_OBJ = src/*.o 
TESTS_OBJ = tests/*.o

####### TARGETS COMPILATION #######
all: clean
	@echo "=> Compiling the final target ..."
	@make -C $(SRC_DIR) all
	@$(CC) $(CFLAGS) $(CPPFLAGS) -o ${TARGET} $(SRC_OBJ)
	@echo "=> Compliation is complete"

test: clean
	@echo "=> Compiling the final test target ..."
	@make -C $(TEST_DIR)
	@make -C $(SRC_DIR) test
	@$(CC) $(CFLAGS) $(CPPFLAGS) $(LDFLAGS) -o ${TEST_TARGET} $(TESTS_OBJ) $(SRC_OBJ) $(LDLIBS)
	@echo "=> Compliation is complete, launching the tests ..."
	@./${TEST_TARGET}
	@make clean > /dev/null

debug: clean
	@echo "=> Compiling the final target in debug mode ..."
	@make -C $(SRC_DIR) debug
	@$(CC) $(CFLAGS) $(CPPFLAGS) -o ${TARGET} $(SRC_OBJ)
	@echo "=> Compliation is complete"
	

clean:
	@echo "=> Start of the cleaning ..."
	@make -C ${SRC_DIR} clean
	@make -C ${TEST_DIR} clean
	@make -C ${REPORT_DIR} clean
	@rm -f ${TARGET}
	@rm -f ${TEST_TARGET}
	@echo "=> Cleaning is complete"

report:
	@echo "=> Generating the report ..."
	@make -C ${REPORT_DIR} all
	@echo "=> Report is generated"

help:
	@echo "Usage : make [COMMAND]"
	@echo "By default the make command will do clean, all and run"
	@echo "Command list :"
	@echo "    all    : Compile the executable"
	@echo "    test   : Compile and execute the tests"
	@echo "    debug  : Compile the executable in debug mode"
	@echo "    clean  : Cleaning the folder of the binary files"
	@echo "    report : Generate the report"
	@echo "    help   : Display the help"


.PHONY: all test debug clean help report