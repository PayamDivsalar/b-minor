#pragma once

#include "common/location.hpp"

#include <string>

namespace bminor {

enum class TokenType {
  // Literals / names
  Identifier,
  Integer,
  String,
  Char,
  BoolLiteral,  // true / false (highlight as literal; still reserved)

  // Keywords (excluding true/false)
  KwArray,
  KwBoolean,
  KwChar,
  KwElse,
  KwFor,
  KwFunction,
  KwIf,
  KwInteger,
  KwPrint,
  KwReturn,
  KwString,
  KwVoid,
  KwWhile,  // reserved by the language; no while-statement in phase-1 grammar

  // Operators
  Plus,         // +
  Minus,        // -
  Star,         // *
  Slash,        // /
  Percent,      // %
  Caret,        // ^
  PlusPlus,     // ++
  MinusMinus,   // --
  Bang,         // !
  AmpAmp,       // &&
  PipePipe,     // ||
  Less,         // <
  LessEqual,    // <=
  Greater,      // >
  GreaterEqual, // >=
  EqualEqual,   // ==
  BangEqual,    // !=
  Assign,       // =

  // Delimiters
  LBrace,   // {
  RBrace,   // }
  LParen,   // (
  RParen,   // )
  LBracket, // [
  RBracket, // ]
  Semicolon,
  Comma,
  Colon,

  // Trivia kept for highlighting; parser skips these
  Comment,

  // Error / end
  Invalid,
  EndOfFile,
};

struct Token {
  TokenType type = TokenType::EndOfFile;
  std::string lexeme;
  Location location;

  bool is(TokenType t) const { return type == t; }
  bool is_keyword() const;
};

const char* to_string(TokenType type);

/// Map a scanned identifier lexeme to Keyword / BoolLiteral, or Identifier.
TokenType classify_identifier(const std::string& lexeme);

}  // namespace bminor
