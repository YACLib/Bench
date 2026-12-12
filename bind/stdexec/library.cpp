#include <bind/stdexec/library.hpp>

#include <exec/task.hpp>
#include <stdexec/execution.hpp>

namespace bench {
namespace {

exec::task<void> ComputeCollatz(std::size_t x) {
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

void Stdexec::CollatzLazy(std::size_t x) {
  stdexec::sync_wait(ComputeCollatz(x));
}

}  // namespace bench
