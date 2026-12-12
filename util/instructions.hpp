#pragma once

#include <cstdint>
#include <utility>

#if defined(__linux__)
#  include <linux/perf_event.h>
#  include <sys/ioctl.h>
#  include <sys/syscall.h>
#  include <unistd.h>
#endif

#include <benchmark/benchmark.h>

namespace bench {

class Instructions final {
 public:
  Instructions() noexcept {
#if defined(__linux__)
    perf_event_attr attr{};
    attr.type = PERF_TYPE_HARDWARE;
    attr.size = sizeof(attr);
    attr.config = PERF_COUNT_HW_INSTRUCTIONS;
    attr.disabled = 1;
    attr.exclude_kernel = 1;
    attr.exclude_hv = 1;
    _fd = static_cast<int>(syscall(SYS_perf_event_open, &attr, 0, -1, -1, 0));
#endif
  }

  Instructions(const Instructions&) = delete;
  Instructions& operator=(const Instructions&) = delete;

  ~Instructions() {
#if defined(__linux__)
    if (_fd >= 0) {
      close(_fd);
    }
#endif
  }

  void Start() noexcept {
#if defined(__linux__)
    if (_fd >= 0) {
      ioctl(_fd, PERF_EVENT_IOC_RESET, 0);
      ioctl(_fd, PERF_EVENT_IOC_ENABLE, 0);
    }
#endif
  }

  void Report(benchmark::State& state) noexcept {
#if defined(__linux__)
    if (_fd < 0) {
      return;
    }
    ioctl(_fd, PERF_EVENT_IOC_DISABLE, 0);
    std::uint64_t count = 0;
    if (read(_fd, &count, sizeof(count)) == sizeof(count)) {
      state.counters["instructions"] =
        benchmark::Counter(static_cast<double>(count), benchmark::Counter::kAvgIterations);
    }
#endif
  }

 private:
  int _fd = -1;
};

template <typename Body>
void CountInstructions(benchmark::State& state, Body&& body) {
  Instructions instructions;
  instructions.Start();
  for (auto _ : state) {
    body();
  }
  instructions.Report(state);
}

}  // namespace bench
