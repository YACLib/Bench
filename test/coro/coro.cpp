#include <bench/async_mutex.hpp>
#include <bench/await.hpp>
#include <bench/collatz.hpp>
#include <bench/fibonacci.hpp>
#include <bench/latch.hpp>
#include <bench/reschedule.hpp>
#include <bind/all.hpp>
#include <util/bench.hpp>

#include <benchmark/benchmark.h>

namespace {

using namespace bench;

BENCH_YACLIB_CORO(Reschedule)->UseRealTime();
BENCH_CPPCORO(Reschedule)->UseRealTime();
BENCH_FOLLY(Reschedule)->UseRealTime();

BENCH_YACLIB_CORO(Latch)->UseRealTime()->Args({600});
BENCH_CPPCORO(Latch)->UseRealTime()->Args({600});

BENCH_YACLIB_CORO(AsyncMutex)->UseRealTime();
BENCH_CPPCORO(AsyncMutex)->UseRealTime();

BENCH_YACLIB_CORO(AwaitRaw)->Arg(100);
BENCH_CPPCORO(AwaitRaw)->Arg(100);

BENCH_YACLIB_CORO(AwaitEvent)->Arg(100);
BENCH_CPPCORO(AwaitEvent)->Arg(100);
BENCH_UNIFEX(AwaitEvent)->Arg(100);
BENCH_LIBCORO(AwaitEvent)->Arg(100);

BENCH_YACLIB_CORO(AwaitFuture)->Arg(100);

BENCH_YACLIB_CORO(CollatzEager)->UseRealTime()->ArgsProduct({{1, 2, 3, 7, 9, 25, 27, 313, 871, 2463, 6171}, {0}});
BENCH_YACLIB_CORO(CollatzLazy)->UseRealTime()->ArgsProduct({{1, 2, 3, 7, 9, 25, 27, 313, 871, 2463, 6171}, {0}});
BENCH_CPPCORO(CollatzLazy)->UseRealTime()->ArgsProduct({{1, 2, 3, 7, 9, 25, 27, 313, 871, 2463, 6171}, {0}});
BENCH_UNIFEX(CollatzLazy)->UseRealTime()->ArgsProduct({{1, 2, 3, 7, 9, 25, 27, 313, 871, 2463, 6171}, {0}});
BENCH_ASYNC_SIMPLE(CollatzLazy)->UseRealTime()->ArgsProduct({{1, 2, 3, 7, 9, 25, 27, 313, 871, 2463, 6171}, {0}});
BENCH_STDEXEC(CollatzLazy)->UseRealTime()->ArgsProduct({{1, 2, 3, 7, 9, 25, 27, 313, 871, 2463, 6171}, {0}});
BENCH_LIBCORO(CollatzLazy)->UseRealTime()->ArgsProduct({{1, 2, 3, 7, 9, 25, 27, 313, 871, 2463, 6171}, {0}});
BENCH_FOLLY(CollatzLazy)->UseRealTime()->ArgsProduct({{1, 2, 3, 7, 9, 25, 27, 313, 871, 2463, 6171}, {0}});

BENCH_YACLIB_CORO(Fibonacci)->UseRealTime()->ArgsProduct({{1, 2, 4, 8, 16}, {0}});
BENCH_CPPCORO(Fibonacci)->UseRealTime()->ArgsProduct({{1, 2, 4, 8, 16}, {0}});
BENCH_FOLLY(Fibonacci)->UseRealTime()->ArgsProduct({{1, 2, 4, 8, 16}, {0}});

}  // namespace

int main(int argc, char** argv) {
  benchmark::Initialize(&argc, argv);
  if (benchmark::ReportUnrecognizedArguments(argc, argv)) {
    return 1;
  }
  benchmark::RunSpecifiedBenchmarks();
  benchmark::Shutdown();
  return 0;
}
