#include <bind/unifex/library.hpp>

#include <unifex/async_manual_reset_event.hpp>
#include <unifex/sync_wait.hpp>
#include <unifex/task.hpp>
#include <unifex/when_all.hpp>

#include <memory>

namespace bench {
namespace {

unifex::task<void> ComputeCollatz(std::size_t x) {
  if (x <= 1) {
    co_return;
  }
  if (x % 2 == 0) {
    co_await ComputeCollatz(x / 2);
    co_return;
  }
  co_await ComputeCollatz(3 * x + 1);
}

unifex::task<void> Consumer(unifex::async_manual_reset_event* events, std::size_t n, int* sum) {
  for (std::size_t i = 0; i != n; ++i) {
    co_await events[i].async_wait();
    ++*sum;
  }
}

unifex::task<void> Producer(unifex::async_manual_reset_event* events, std::size_t n) {
  for (std::size_t i = 0; i != n; ++i) {
    events[i].set();
  }
  co_return;
}

}  // namespace

void Unifex::CollatzLazy(std::size_t x) {
  unifex::sync_wait(ComputeCollatz(x));
}

int Unifex::AwaitEvent(std::size_t n) {
  auto events = std::make_unique<unifex::async_manual_reset_event[]>(n);
  int sum = 0;
  unifex::sync_wait(unifex::when_all(Consumer(events.get(), n, &sum), Producer(events.get(), n)));
  return sum;
}

}  // namespace bench
