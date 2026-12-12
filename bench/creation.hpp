#pragma once

#include <util/instructions.hpp>

#include <benchmark/benchmark.h>

namespace bench {

template <typename Library>
void ConstantTask(benchmark::State& state) {
  CountInstructions(state, [] {
    Library::CreateTask();
  });
}

template <typename Library>
void ConstantFuture(benchmark::State& state) {
  CountInstructions(state, [] {
    Library::CreateFuture();
  });
}

template <typename Library>
void PromiseAndFuture(benchmark::State& state) {
  CountInstructions(state, [] {
    Library::PromiseAndFuture();
  });
}

}  // namespace bench
