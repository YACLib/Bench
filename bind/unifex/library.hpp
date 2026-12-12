#pragma once

#include <cstddef>

namespace bench {

struct Unifex {
  static void CollatzLazy(std::size_t x);
  static int AwaitEvent(std::size_t n);
};

}  // namespace bench
