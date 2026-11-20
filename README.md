# b-minor (Phase 1)

Lexer, parser (AST), error recovery, and AST-based highlighting for Minor-B.

Compiler Design course project, Amirkabir University.

## Build

```bash
cmake -S . -B build
cmake --build build
```

Binary: `build/bminor` (or `build/bminor.exe` on Windows).

If CMake fails on a non-ASCII path, use g++ directly:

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

Exit code `0` if clean, `1` if there were lexical/syntax errors (no crash).

## Tests

```bash
ctest --test-dir build --output-on-failure
```

Or run `lexer_tests`, `parser_tests`, `highlight_tests` from the build folder.

Samples are under `tests/valid/` and `tests/invalid/`.

## Docs

- `docs/lexical-spec.md` — tokens, Maximal Munch, DFA notes
- `docs/grammar.md` — EBNF, FIRST/FOLLOW, precedence
- `docs/design.md` — design choices and defense Q&A

Check `[ASSUMPTION]` markers in the docs before the demo.
