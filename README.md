# Just-In-Time Compiler for Brainfuck in X86_64 Assembly

Implemented for the CSE11C course at the Delft University of Technology.

Just in time compiler for Brainfuck written in x86_64 AT&T Assembly. Implements a decoder which does two passes over the given Brainfuck program, and then writes machine code to a code buffer. Thereafter, this buffer is made executable, and executes. This runs Mandelbrot roughly 14x faster than a naive interpreter written in C.

| Program    | Interpreter | JIT    | Speedup |
|------------|-------------|--------|---------|
| Mandelbrot | 11.67 s     | 0.84 s | 13.9x   |

Mean of five runs each, measured with `make benchmark` on an Intel Core i7-10750H. The interpreter is `bf.c`, compiled with GCC 15.2 at `-O2`.

Done by [Oliver Nederal](https://github.com/oliver-nederal) and [Boris Krisanov](https://github.com/boriskrisanov)

## Performance tests (LLM-Assisted)

Build the JIT and the interpreter and compare them on Mandelbrot with:

```sh
make benchmark
```

This runs both programs five times, checks that their output matches, and prints
the mean end-to-end times and the speedup. Use `python3 bench.py --help` to
choose another program or number of runs.

Run the correctness and performance suite for the JIT with:

```sh
make test
```

The suite runs several deterministic programs, including programs that consume
stdin and the bundled Mandelbrot program, checks their output, and reports
median, minimum, and maximum end-to-end time over five measured runs. Each
measurement includes reading the source, compiling it to machine code, and
executing it. Use `python3 tests/performance.py --help` to change the binary,
number of runs, or warmups. The I/O workloads use fixed-size input because the
JIT's input instruction leaves the cell unchanged at EOF.
