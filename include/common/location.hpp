#pragma once

#include <cstddef>
#include <ostream>
#include <string>

namespace bminor {

/// 1-based line/column source span. `offset`/`length` are 0-based byte indices
/// into the original source buffer (UTF-8 / ASCII for Minor-B).
struct Location {
  std::string file;
  int line = 1;
  int column = 1;
  std::size_t offset = 0;
  std::size_t length = 0;

  static Location unknown() { return {}; }

  /// Inclusive start; length may be 0 for caret-only diagnostics.
  bool empty() const { return length == 0 && offset == 0 && line == 1 && column == 1 && file.empty(); }
};

inline std::ostream& operator<<(std::ostream& os, const Location& loc) {
  os << loc.file << ':' << loc.line << ':' << loc.column;
  return os;
}

}  // namespace bminor
