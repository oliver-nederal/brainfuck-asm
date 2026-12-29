#!/usr/bin/env python3
"""Compare the JIT with the naive C interpreter and report the mean speedup.

Usage:
    make benchmark                       # build both, then compare on mandelbrot.bf
    python3 bench.py                     # compare without building
    python3 bench.py hello_world.bf -n 10
"""

import argparse
import statistics
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent
JIT = ROOT / "brainfuck"
INTERPRETER = ROOT / "bf"


def run(binary: Path, program: Path) -> tuple[float, bytes]:
    start = time.perf_counter()
    result = subprocess.run([binary, program], stdin=subprocess.DEVNULL, stdout=subprocess.PIPE)
    elapsed = time.perf_counter() - start
    if result.returncode != 0:
        sys.exit(f"{binary.name} exited with code {result.returncode}")
    return elapsed, result.stdout


def main() -> None:
    parser = argparse.ArgumentParser(description="Compare the JIT with the naive C interpreter.")
    parser.add_argument("program", nargs="?", type=Path, default=ROOT / "mandelbrot.bf",
                        help="Brainfuck program to run (default: mandelbrot.bf)")
    parser.add_argument("-n", "--runs", type=int, default=5, help="runs of each (default: 5)")
    args = parser.parse_args()

    for binary in (JIT, INTERPRETER):
        if not binary.exists():
            sys.exit(f"{binary.name} is not built yet, run: make brainfuck bf")
    if not args.program.is_file():
        sys.exit(f"no such file: {args.program}")

    jit_times = []
    interpreter_times = []
    for i in range(1, args.runs + 1):
        jit_time, jit_output = run(JIT, args.program)
        interpreter_time, interpreter_output = run(INTERPRETER, args.program)
        if jit_output != interpreter_output:
            sys.exit("the JIT and the interpreter printed different output")
        jit_times.append(jit_time)
        interpreter_times.append(interpreter_time)
        print(f"run {i}: JIT {jit_time * 1000:.1f} ms, interpreter {interpreter_time * 1000:.1f} ms")

    jit_mean = statistics.mean(jit_times)
    interpreter_mean = statistics.mean(interpreter_times)
    print(f"\nJIT mean:         {jit_mean * 1000:.1f} ms")
    print(f"interpreter mean: {interpreter_mean * 1000:.1f} ms")
    print(f"speedup:          {interpreter_mean / jit_mean:.1f}x")


if __name__ == "__main__":
    main()
