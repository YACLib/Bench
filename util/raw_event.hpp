#pragma once

#include <coroutine>
#include <utility>

namespace bench {

class RawEvent final {
 public:
  bool await_ready() const noexcept {
    return _set;
  }

  void await_suspend(std::coroutine_handle<> handle) noexcept {
    _waiter = handle;
  }

  void await_resume() const noexcept {
  }

  void Set() noexcept {
    _set = true;
    if (auto waiter = std::exchange(_waiter, {})) {
      waiter.resume();
    }
  }

 private:
  std::coroutine_handle<> _waiter;
  bool _set = false;
};

}  // namespace bench
