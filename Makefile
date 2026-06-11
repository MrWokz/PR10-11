CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2

OBJ = safe_math.o stack.o lexer.o parser.o evaluator.o
STUB_OBJ = stub_math.o stub_stack.o lexer.o parser.o evaluator.o

all: calc

calc: main.o $(OBJ)
	$(CC) $(CFLAGS) -o calc main.o $(OBJ)

build/stack.o: stack.c
	@mkdir -p build
	$(CC) $(CFLAGS) -c stack.c -o build/stack.o

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

test_stack: test_level0.o safe_math.o stack.o
	$(CC) $(CFLAGS) -o test_level0 test_level0.o safe_math.o stack.o
	./test_level0

test_lexer: test_level1.o $(OBJ)
	$(CC) $(CFLAGS) -o test_level1 test_level1.o $(OBJ)
	./test_level1

test: test_level0.o test_level1.o test_integration.o $(OBJ)
	$(CC) $(CFLAGS) -o test_l0 test_level0.o safe_math.o stack.o
	$(CC) $(CFLAGS) -o test_l1 test_level1.o $(OBJ)
	$(CC) $(CFLAGS) -o test_int test_integration.o $(OBJ)
	./test_l0
	./test_l1
	./test_int

test_topdown: test_integration.o $(STUB_OBJ)
	$(CC) $(CFLAGS) -o test_td test_integration.o $(STUB_OBJ)
	./test_td

clean:
	rm -rf *.o calc test_level0 test_level1 test_l0 test_l1 test_int test_td build
