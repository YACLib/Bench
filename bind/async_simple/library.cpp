#include <bind/async_simple/library.hpp>

#include <async_simple/coro/Lazy.h>
#include <async_simple/coro/SyncAwait.h>

namespace bench {
namespace {

async_simple::coro::Lazy<void> ComputeCollatz(std::size_t x) {
  if (x <= 1) {
    co_return;
  }
  if (x % 2 == 0) {
    co_await ComputeCollatz(x / 2);
    co_return;
  }
  co_await ComputeCollatz(3 * x + 1);
}

}  // namespace

void AsyncSimple::CollatzLazy(std::size_t x) {
  async_simple::coro::syncAwait(ComputeCollatz(x));
}

}  // namespace bench
