# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Iinclude -Wall -Wextra

# Directories
SRC_DIR = src
INC_DIR = include
DOC_DIR = doc
TEST_DIR = tests
OBJ_DIR = src

# Source and Object files
SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(wildcard $(OBJ_DIR)/*.o)

# Executable name
TARGET = hitori

# Phony targets
.PHONY: all run clean

full: clean all run

# Default target
all: $(TARGET)

# Build target
$(TARGET): 
# Creating the binary files 
	@make -C $(SRC_DIR)
	@echo "Compiling the final target ..."
	@$(CC) -o $@ $(OBJ_DIR)/*.o
	@echo "Compliation is complete"

# Compile source files into object files
$(OBJ): $(SRC)
	
	


# Run the executable
run: $(TARGET)
	@echo "Running the project ...\n \n"
	@./$(TARGET)


# Clean up build files
clean:
	@echo "Cleaning ..."
	@make -C ${SRC_DIR} clean
	@rm -f ${TARGET}
	@echo "Cleaning is complete"

help:
	@echo "This Makefile generate the binary files of all the source files"
	@echo "List of targets of the makefile (.c) : $(SRC)"
	@echo "List of targets of the makefile (.o) : $(OBJ)"

	@echo "Usage : make [COMMAND]"
	@echo "By default the make command will do clean, all and run"
	@echo "Command list :"
	@echo "    all : Compile every targets"
	@echo "    clean : Cleaning the folder of the binary files"
	@echo "    run : run the project"
	@echo "    help : Display the help"