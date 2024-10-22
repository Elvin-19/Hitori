CFLAGS = -std=c11 -Wall -Wextra -g
CPPFLAGS = -I../include


FILES = $(wildcard *.c) 

test: CPPFLAGS += -DTESTING
test: all

debug: CPPFLAGS += -DDEBUG
debug: all

all: $(FILES)
	@$(CC)  $(CFLAGS) $(CPPFLAGS) $(LDFLAGS) -c $^
	@echo "=> Sources files has been compiled"

clean:
	@rm -f *.o
	@echo "=> src folder has been cleaned"

help:
	@echo "This Makefile generate the binary files of all the source files"
	@echo "Usage : make [COMMAND]"
	@echo "Command list :"
	@echo "    all : Compile every targets (default)"
	@echo "    clean : Cleaning the folder of the binary files"
	@echo "    help : Display the help"

.PHONY: all test