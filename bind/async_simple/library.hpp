#pragma once

#include <cstddef>

namespace bench {

struct AsyncSimple {
  static void CollatzLazy(std::size_t x);
};

}  // namespace bench
