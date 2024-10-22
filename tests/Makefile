CFLAGS = -std=c11 -Wall -Wextra -g
CPPFLAGS = -I../include -I/usr/include/CUnit
LDFLAGS = 


FILES = $(wildcard *.c)

all: $(FILES)
	@$(CC)  $(CFLAGS) $(CPPFLAGS) $(LDFLAGS) -c $^
	@echo "=> Tests files has been compiled"

clean:
	@rm -f *.o
	@echo "=> test folder has been cleaned"

help:
	@echo "This Makefile generate the binary files of all the tests files"
	@echo "Usage : make [COMMAND]"
	@echo "Command list :"
	@echo "    all : Compile every targets (default)"
	@echo "    clean : Cleaning the folder of the binary files"
	@echo "    help : Display the help"

.PHONY: all