# b-minor (Phase 1)

Lexer, parser (AST), error recovery, and AST-based syntax highlighting for the
Minor-B language. Course project — Compiler Design, Amirkabir University.

## Build

Needs a C++17 compiler and CMake:

```bash
cmake -S . -B build
cmake --build build
```

Binary: `build/bminor` (or `build/bminor.exe` on Windows).

If CMake + MinGW fails on a path with non-ASCII characters, build with g++:

```bash
g++ -std=c++17 -I include src/common/*.cpp src/lexer/*.cpp src/ast/*.cpp \
    src/parser/*.cpp src/highlight/*.cpp src/cli/main.cpp -o bminor
```

## Run

```bash
bminor lex tests/valid/factorial.bminor
bminor parse tests/valid/factorial.bminor
bminor highlight tests/valid/factorial.bminor --format=ansi
bminor highlight tests/valid/factorial.bminor --format=html -o out.html
```

Exit code: `0` if no errors, `1` if the file had lexical/syntax errors (still no crash).

## Tests

```bash
cmake --build build
ctest --test-dir build --output-on-failure
```

Or run the test binaries directly:

```bash
./build/lexer_tests
./build/parser_tests
./build/highlight_tests
```

Sample programs live under `tests/valid/` and `tests/invalid/`.

## Docs

- `docs/lexical-spec.md` — tokens, Maximal Munch, DFA notes
- `docs/grammar.md` — EBNF, FIRST/FOLLOW, precedence
- `docs/design.md` — architecture and defense Q&A

## Assumptions

See `[ASSUMPTION]` markers in the docs. Main ones: `\t` escape for grading,
`true`/`false` as `BOOL` tokens, no `while` statement, empty `array []` only in
parameters.
