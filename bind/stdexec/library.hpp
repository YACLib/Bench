#pragma once

#include <cstddef>

namespace bench {

struct Stdexec {
  static void CollatzLazy(std::size_t x);
};

}  // namespace bench
