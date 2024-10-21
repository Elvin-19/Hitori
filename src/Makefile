CC = gcc

CFLAGS = -std=c11 -Wall -Wextra -g
CPPFLAGS = -I../include
LDFLAGS = 


FILES = $(wildcard *.c) 

all: $(FILES)
	@echo "Compiling sources files ..."
	@$(CC)  $(CFLAGS) $(CPPFLAGS) $(LDFLAGS) -c $^
	@echo "Sources files has been compiled"

clean:
	@echo "Cleaning the src folrder ..."
	@rm -f *.o
	@echo "src folder has been cleaned"

help:
	@echo "This Makefile generate the binary files of all the source files"
	@echo "List of targets of the makefile : $(FILES)"
	@echo "Usage : make [COMMAND]"
	@echo "Command list :"
	@echo "    all : Compile every targets (default)"
	@echo "    clean : Cleaning the folder of the binary files"
	@echo "    help : Display the help"

.PHONY: all