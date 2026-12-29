// Naive Brainfuck interpreter, used as a baseline for benchmarking.
// Only optimisation: bracket targets are precomputed, so loops do not
// rescan the source. No instruction folding or other passes.
//
// Build: make bf
// Usage: ./bf program.b

#include <stdio.h>
#include <stdlib.h>

#define TAPE_SIZE 30000

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s <program.b>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "rb");
    if (!f) {
        perror(argv[1]);
        return 1;
    }

    // Read the file, keeping only the 8 Brainfuck instructions.
    size_t cap = 4096, len = 0;
    char *code = malloc(cap);
    if (!code) {
        perror("malloc");
        return 1;
    }
    int c;
    while ((c = fgetc(f)) != EOF) {
        switch (c) {
        case '+': case '-': case '<': case '>':
        case '.': case ',': case '[': case ']':
            if (len == cap) {
                cap *= 2;
                code = realloc(code, cap);
                if (!code) {
                    perror("realloc");
                    return 1;
                }
            }
            code[len++] = (char)c;
        }
    }
    fclose(f);

    // Precompute matching brackets.
    size_t *jump = malloc((len ? len : 1) * sizeof *jump);
    size_t *stack = malloc((len ? len : 1) * sizeof *stack);
    if (!jump || !stack) {
        perror("malloc");
        return 1;
    }
    size_t sp = 0;
    for (size_t i = 0; i < len; i++) {
        if (code[i] == '[') {
            stack[sp++] = i;
        } else if (code[i] == ']') {
            if (sp == 0) {
                fprintf(stderr, "error: unmatched ']' at instruction %zu\n", i);
                return 1;
            }
            size_t open = stack[--sp];
            jump[open] = i;
            jump[i] = open;
        }
    }
    if (sp != 0) {
        fprintf(stderr, "error: unmatched '[' at instruction %zu\n", stack[sp - 1]);
        return 1;
    }
    free(stack);

    unsigned char *tape = calloc(TAPE_SIZE, 1);
    if (!tape) {
        perror("calloc");
        return 1;
    }
    unsigned char *ptr = tape;

    for (size_t pc = 0; pc < len; pc++) {
        switch (code[pc]) {
        case '>': ptr++; break;
        case '<': ptr--; break;
        case '+': (*ptr)++; break;
        case '-': (*ptr)--; break;
        case '.': putchar(*ptr); break;
        case ',': {
            int in = getchar();
            if (in != EOF) *ptr = (unsigned char)in; // EOF leaves cell unchanged
            break;
        }
        case '[': if (*ptr == 0) pc = jump[pc]; break;
        case ']': if (*ptr != 0) pc = jump[pc]; break;
        }
    }

    free(tape);
    free(jump);
    free(code);
    return 0;
}