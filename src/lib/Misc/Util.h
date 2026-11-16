#pragma once

#include <string_view>
#include <stddef.h>

#define ASSERT(cond, msg)                                               \
  do {                                                                  \
    if (!(cond)) {                                                      \
      std::cerr << "Assertion \"" #cond << "\" failed in " << __FILE__  \
                << ":" << __LINE__ << ". " << msg << std::endl;         \
      std::terminate();                                                 \
    }                                                                   \
  } while (false)

namespace Util {
  size_t NextChar(std::string_view const sv, size_t const start);

  void Madeleine();

} /* namespace util */
