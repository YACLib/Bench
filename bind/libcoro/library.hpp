#pragma once

#include <cstddef>

namespace bench {

struct Libcoro {
  static void CollatzLazy(std::size_t x);
  static int AwaitEvent(std::size_t n);
};

}  // namespace bench
