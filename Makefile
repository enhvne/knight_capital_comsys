CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic
PYTHON ?= python3
EXE ?= knight_demo

.PHONY: all test
all: $(EXE)

$(EXE): knight_demo.c
	$(CC) $(CFLAGS) $< -o $@

test: $(EXE)
	$(PYTHON) test_demo.py ./$(EXE)
