#pragma once

#include "lexer/token.hpp"

#include <string>

namespace bminor {

/// Exact-match keyword / boolean-literal table used after maximal identifier scan.
/// `return` → KwReturn, `returnx` → Identifier (longest-match first, then table).
TokenType lookup_keyword(const std::string& text);

}  // namespace bminor
