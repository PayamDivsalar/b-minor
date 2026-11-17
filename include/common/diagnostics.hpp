#pragma once

#include "common/location.hpp"

#include <ostream>
#include <string>
#include <vector>

namespace bminor {

enum class Severity {
  Note,
  Warning,
  Error,
};

struct Diagnostic {
  Severity severity = Severity::Error;
  Location location;
  std::string message;
};

/// Collects diagnostics without aborting analysis. Phase 1 reports Errors;
/// Warning/Note are reserved for later phases but kept for a stable API.
class Diagnostics {
 public:
  void error(Location location, std::string message);
  void warning(Location location, std::string message);
  void note(Location location, std::string message);

  void add(Diagnostic diagnostic);

  bool has_errors() const;
  std::size_t error_count() const;
  const std::vector<Diagnostic>& all() const { return items_; }

  void clear();

  /// Prints `file:line:col: error: message` (and warning/note variants).
  void print(std::ostream& out) const;

 private:
  std::vector<Diagnostic> items_;
};

const char* to_string(Severity severity);

}  // namespace bminor
