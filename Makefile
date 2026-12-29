# Make's built-in rules would put object files in this directory and compile
# bf.c without -O2, so only use the rules below.
MAKEFLAGS += --no-builtin-rules

objects = build/main.o build/brainfuck.o build/read_file.o
.PHONY: clean benchmark test

brainfuck: $(objects)
	$(CC) -no-pie -o "$@" $^

# Naive C interpreter, the baseline for the benchmark
bf: build/bf.o
	$(CC) -o "$@" $^

benchmark: brainfuck bf
	python3 bench.py

test: brainfuck
	python3 tests/performance.py --binary ./brainfuck

build:
	mkdir build

build/%.o: %.s | build
	$(CC) -no-pie -c -o "$@" "$<"

build/%.o: %.c | build
	$(CC) -O2 -c -o "$@" "$<"

clean:
	rm -rf brainfuck bf build
