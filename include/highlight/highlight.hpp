#pragma once

#include "ast/ast.hpp"
#include "lexer/token.hpp"

#include <string>
#include <vector>

namespace bminor {

// Highlight categories used for ANSI / HTML.
enum class HighlightKind {
  Keyword,   // blue bold
  Type,      // cyan (integer, boolean, ...)
  Function,  // yellow / gold
  Variable,  // default / white
  Literal,   // orange (int, bool)
  String,    // green (string + char)
  Operator,  // light gray
  Comment,   // dim gray
  Error,     // red underline
  Default,   // plain text (whitespace gaps are not tokens)
};

struct HighlightSpan {
  HighlightKind kind = HighlightKind::Default;
  std::size_t offset = 0;
  std::size_t length = 0;
  std::string text;  // exact source substring
};

// Build spans from tokens, then refine IDENT roles using the AST.
std::vector<HighlightSpan> classify_tokens(const std::vector<Token>& tokens,
                                           const AstNode* ast);

// Render full source: copy gaps from `source`, wrap each span.
std::string render_ansi(const std::string& source, const std::vector<HighlightSpan>& spans);
std::string render_html(const std::string& source, const std::vector<HighlightSpan>& spans);

// Helpers for tests: strip formatting back to plain text.
std::string strip_ansi(const std::string& ansi_text);
std::string strip_html_to_text(const std::string& html);

}  // namespace bminor
