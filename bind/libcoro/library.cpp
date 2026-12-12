#include <bind/libcoro/library.hpp>

#include <coro/event.hpp>
#include <coro/sync_wait.hpp>
#include <coro/task.hpp>
#include <coro/when_all.hpp>

#include <memory>

namespace bench {
namespace {

coro::task<void> ComputeCollatz(std::size_t x) {
  if (x <= 1) {
    co_return;
  }
  if (x % 2 == 0) {
    co_await ComputeCollatz(x / 2);
    co_return;
  }
  co_await ComputeCollatz(3 * x + 1);
}

coro::task<void> Consumer(coro::event* events, std::size_t n, int* sum) {
  for (std::size_t i = 0; i != n; ++i) {
    co_await events[i];
    ++*sum;
  }
}

coro::task<void> Producer(coro::event* events, std::size_t n) {
  for (std::size_t i = 0; i != n; ++i) {
    events[i].set();
  }
  co_return;
}

}  // namespace

void Libcoro::CollatzLazy(std::size_t x) {
  coro::sync_wait(ComputeCollatz(x));
}

int Libcoro::AwaitEvent(std::size_t n) {
  auto events = std::make_unique<coro::event[]>(n);
  int sum = 0;
  coro::sync_wait(coro::when_all(Consumer(events.get(), n, &sum), Producer(events.get(), n)));
  return sum;
}

}  // namespace bench
