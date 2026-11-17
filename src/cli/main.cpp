#include "common/diagnostics.hpp"

#include <iostream>

int main() {
  // Stub until feat(cli): keeps the CMake target linkable from day one.
  bminor::Diagnostics diags;
  if (diags.has_errors()) {
    diags.print(std::cerr);
    return 1;
  }
  std::cerr << "bminor: commands not wired yet (lex|parse|highlight)\n";
  return 0;
}
