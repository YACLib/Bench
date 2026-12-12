#pragma once

#include <util/instructions.hpp>

#include <cstddef>
#include <cstdint>

#include <benchmark/benchmark.h>

namespace bench {

template <typename Library>
void AwaitRaw(benchmark::State& state) {
  const auto n = static_cast<std::size_t>(state.range(0));
  CountInstructions(state, [&] {
    benchmark::DoNotOptimize(Library::AwaitRaw(n));
  });
  state.SetItemsProcessed(state.iterations() * static_cast<std::int64_t>(n));
}

template <typename Library>
void AwaitEvent(benchmark::State& state) {
  const auto n = static_cast<std::size_t>(state.range(0));
  CountInstructions(state, [&] {
    benchmark::DoNotOptimize(Library::AwaitEvent(n));
  });
  state.SetItemsProcessed(state.iterations() * static_cast<std::int64_t>(n));
}

template <typename Library>
void AwaitFuture(benchmark::State& state) {
  const auto n = static_cast<std::size_t>(state.range(0));
  CountInstructions(state, [&] {
    benchmark::DoNotOptimize(Library::AwaitFuture(n));
  });
  state.SetItemsProcessed(state.iterations() * static_cast<std::int64_t>(n));
}

}  // namespace bench
