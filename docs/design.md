# Design Notes (Phase 1)

Short notes for the oral defense. Keep this file in sync with the code.

## Module layout

| Module | Role |
|---|---|
| `common` | `Location` + `Diagnostics` (collect many errors, do not abort) |
| `lexer` | Hand-written DFA → tokens |
| `ast` | Tree nodes + `dump_ast` |
| `parser` | Recursive descent → AST |
| `highlight` | AST-guided token colors → ANSI / HTML |
| `cli` | `lex` / `parse` / `highlight` |

No external libraries. C++17 + CMake only.

## Why these choices

- **DFA by hand, not `std::regex`:** matches the course requirement and makes
  Maximal Munch / comment-vs-slash decisions obvious in code.
- **Keyword after longest identifier:** `return` vs `returnx` without special
  casing every keyword in the DFA.
- **Comments kept as tokens:** highlighter needs them; parser just skips them.
- **`unique_ptr` AST + Visitor:** simple ownership, easy dump / highlight walk.
- **`type_annotation` empty string:** placeholder for later semantic phase.
- **Panic-mode recovery:** skip to `;` `}` or statement keywords so one run can
  show several errors.
- **Missing `)` insertion:** report error, pretend `)` was there, keep parsing
  the `{` body.
- **Highlighter is AST-based:** same IDENT lexeme can be Function (callee /
  func name) or Variable (param / local). Token-only coloring cannot do that.

## Error strategy

1. Lexer: bad char / bad literal → `INVALID` + diagnostic, continue.
2. Parser: unexpected token → message `file:line:col: error: expected X, got Y`,
   then synchronize (always consume ≥1 token).
3. Exit code `1` if any error, but no crash.

## Highlighter colors

| Kind | ANSI idea | HTML class |
|---|---|---|
| Keyword | bold blue | `kw` |
| Type | cyan | `type` |
| Function | yellow | `fn` |
| Variable | white | `var` |
| Int/Bool | orange | `lit` |
| String/Char | green | `str` |
| Operator | gray | `op` |
| Comment | dim | `cmt` |
| Error | red underline | `err` |

Whitespace between tokens is copied unchanged from the source buffer (by offset),
so stripping ANSI/HTML tags reproduces the original text.

## Likely defense questions (short answers)

**Q: Why is `-1` two tokens?**  
A: Maximal token for numbers is `[0-9]+`. Minus is always an operator so
`n - 1` stays `IDENT OP_- INT`.

**Q: How do you decide `<=` vs `<` `=`?**  
A: After seeing `<`, peek for `=` (Maximal Munch).

**Q: Is the grammar LL(1)?**  
A: Almost. One LL(2) point: `IDENT ':'` means declaration, otherwise expression.

**Q: How is dangling-else handled?**  
A: `parse_if` reads optional `else` right away → nearest `if` wins.

**Q: How do you avoid infinite loops in recovery?**  
A: `synchronize` always advances at least one token, or stops at EOF.

**Q: How does highlight tell `foo` the function from `n` the variable?**  
A: Walk AST: `FuncDecl` / `CallExpr` mark offsets as Function; params/vars as
Variable. Then map those offsets onto IDENT tokens.

**Q: Why keep `while` as a keyword with no while-statement?**  
A: The PDF lists it as reserved but says the language has no while loop.

**Q: What is still null in the AST?**  
A: `type_annotation` on every node — filled in a later phase.
