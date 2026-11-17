#include "common/diagnostics.hpp"

namespace bminor {

const char* to_string(Severity severity) {
  switch (severity) {
    case Severity::Note:
      return "note";
    case Severity::Warning:
      return "warning";
    case Severity::Error:
      return "error";
  }
  return "error";
}

void Diagnostics::error(Location location, std::string message) {
  add(Diagnostic{Severity::Error, std::move(location), std::move(message)});
}

void Diagnostics::warning(Location location, std::string message) {
  add(Diagnostic{Severity::Warning, std::move(location), std::move(message)});
}

void Diagnostics::note(Location location, std::string message) {
  add(Diagnostic{Severity::Note, std::move(location), std::move(message)});
}

void Diagnostics::add(Diagnostic diagnostic) {
  items_.push_back(std::move(diagnostic));
}

bool Diagnostics::has_errors() const {
  for (const auto& d : items_) {
    if (d.severity == Severity::Error) {
      return true;
    }
  }
  return false;
}

std::size_t Diagnostics::error_count() const {
  std::size_t n = 0;
  for (const auto& d : items_) {
    if (d.severity == Severity::Error) {
      ++n;
    }
  }
  return n;
}

void Diagnostics::clear() { items_.clear(); }

void Diagnostics::print(std::ostream& out) const {
  for (const auto& d : items_) {
    out << d.location << ": " << to_string(d.severity) << ": " << d.message << '\n';
  }
}

}  // namespace bminor
