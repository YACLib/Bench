cmake_minimum_required(VERSION 3.24)

project(bench LANGUAGES C CXX)

set(BENCH_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR})
set(BENCH_BINARY_DIR ${CMAKE_CURRENT_BINARY_DIR})

if (BENCH_SOURCE_DIR STREQUAL BENCH_BINARY_DIR)
  message(FATAL_ERROR "In-source builds not allowed. Please make a new directory (called a build directory) and run CMake from there.")
endif ()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)

if (NOT DEFINED CMAKE_INTERPROCEDURAL_OPTIMIZATION)
  set(CMAKE_INTERPROCEDURAL_OPTIMIZATION ON)
endif ()
if (CMAKE_INTERPROCEDURAL_OPTIMIZATION AND CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_link_options(-fuse-ld=lld)
endif ()

include(FetchContent)

if (LIBCXX)
  add_compile_options(-stdlib=libc++)
  add_link_options(-stdlib=libc++ -lc++abi)
endif ()

find_package(Threads REQUIRED)

if (NOT TARGET std::coroutines)
  add_library(std::coroutines INTERFACE IMPORTED)
endif ()
set(Coroutines_FOUND TRUE)
set(CXX_COROUTINES_HAVE_COROUTINES TRUE)

find_package(benchmark QUIET)
if (NOT benchmark_FOUND)
  set(BENCHMARK_ENABLE_TESTING OFF)
  set(BENCHMARK_ENABLE_GTEST_TESTS OFF)
  FetchContent_Declare(benchmark
    GIT_REPOSITORY https://github.com/google/benchmark.git
    GIT_TAG main
    )
  FetchContent_MakeAvailable(benchmark)
endif ()

set(BENCH_LIBRARIES Threads::Threads)
set(BENCH_DEFINITIONS)

if (YACLIB)
  FetchContent_Declare(yaclib
    GIT_REPOSITORY https://github.com/YACLib/YACLib.git
    GIT_TAG "${YACLIB}"
    )
  if (NOT YACLIB_CORO STREQUAL "OFF")
    list(APPEND YACLIB_FLAGS "CORO")
    list(APPEND BENCH_DEFINITIONS YACLIB_CORO_ENABLE)
  endif ()
  FetchContent_MakeAvailable(yaclib)
  list(APPEND BENCH_LIBRARIES yaclib)
  list(APPEND BENCH_DEFINITIONS YACLIB_ENABLE)
endif ()
if (CPPCORO)
  FetchContent_Declare(cppcoro
    GIT_REPOSITORY https://github.com/andreasbuhr/cppcoro.git
    GIT_TAG main
    )
  FetchContent_MakeAvailable(cppcoro)
  list(APPEND BENCH_LIBRARIES cppcoro)
  list(APPEND BENCH_DEFINITIONS CPPCORO_ENABLE)
endif ()
if (UNIFEX)
  FetchContent_Declare(unifex
    GIT_REPOSITORY https://github.com/facebookexperimental/libunifex.git
    GIT_TAG main
    )
  FetchContent_MakeAvailable(unifex)
  list(APPEND BENCH_LIBRARIES unifex)
  list(APPEND BENCH_DEFINITIONS UNIFEX_ENABLE)
endif ()
if (ASYNC_SIMPLE)
  set(ASYNC_SIMPLE_ENABLE_TESTS OFF)
  set(ASYNC_SIMPLE_ENABLE_ASAN OFF)
  set(ASYNC_SIMPLE_DISABLE_AIO ON)
  set(ASYNC_SIMPLE_BUILD_DEMO_EXAMPLE OFF)
  FetchContent_Declare(async_simple
    GIT_REPOSITORY https://github.com/alibaba/async_simple.git
    GIT_TAG main
    )
  FetchContent_MakeAvailable(async_simple)
  list(APPEND BENCH_LIBRARIES async_simple_header_only)
  list(APPEND BENCH_DEFINITIONS ASYNC_SIMPLE_ENABLE)
endif ()
if (STDEXEC)
  FetchContent_Declare(stdexec
    GIT_REPOSITORY https://github.com/NVIDIA/stdexec.git
    GIT_TAG main
    SOURCE_SUBDIR include
    )
  FetchContent_MakeAvailable(stdexec)
  add_library(bench_stdexec INTERFACE)
  target_include_directories(bench_stdexec INTERFACE ${stdexec_SOURCE_DIR}/include)
  list(APPEND BENCH_LIBRARIES bench_stdexec)
  list(APPEND BENCH_DEFINITIONS STDEXEC_ENABLE)
endif ()
if (LIBCORO)
  set(LIBCORO_FEATURE_NETWORKING OFF CACHE BOOL "" FORCE)
  set(LIBCORO_FEATURE_TLS OFF CACHE BOOL "" FORCE)
  set(LIBCORO_BUILD_TESTS OFF CACHE BOOL "" FORCE)
  set(LIBCORO_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(libcoro
    GIT_REPOSITORY https://github.com/jbaldwin/libcoro.git
    GIT_TAG main
    )
  FetchContent_MakeAvailable(libcoro)
  list(APPEND BENCH_LIBRARIES libcoro)
  list(APPEND BENCH_DEFINITIONS LIBCORO_ENABLE)
endif ()
if (FOLLY)
  find_package(folly CONFIG REQUIRED)
  list(APPEND BENCH_LIBRARIES Folly::folly)
  list(APPEND BENCH_DEFINITIONS FOLLY_ENABLE)
endif ()
if (ARANGODB)
  add_library(arangodb STATIC ${BENCH_SOURCE_DIR}/vendor/arangodb/futures/Future.cpp)
  target_include_directories(arangodb PUBLIC ${BENCH_SOURCE_DIR}/vendor)
  list(APPEND BENCH_LIBRARIES arangodb)
  list(APPEND BENCH_DEFINITIONS ARANGODB_ENABLE)
endif ()
if (BOOST_THREAD)
  find_package(Boost COMPONENTS thread REQUIRED)
  list(APPEND BENCH_LIBRARIES Boost::thread)
  list(APPEND BENCH_DEFINITIONS BOOST_THREAD_ENABLE)
endif ()
if (QT)
  find_package(Qt6 COMPONENTS Concurrent REQUIRED)
  list(APPEND BENCH_LIBRARIES Qt6::Concurrent)
  list(APPEND BENCH_DEFINITIONS QT_ENABLE)
endif ()
if (EXPERIMENTAL)
  list(APPEND BENCH_LIBRARIES c++experimental)
  list(APPEND BENCH_DEFINITIONS EXPERIMENTAL_ENABLE)
endif ()
if (STD)
  list(APPEND BENCH_DEFINITIONS STD_ENABLE)
endif ()

macro(add_files)
  set(BENCH_HEADERS ${BENCH_HEADERS} PARENT_SCOPE)
  set(BENCH_SOURCES ${BENCH_SOURCES} PARENT_SCOPE)
endmacro()

add_subdirectory(bind)
add_subdirectory(bench)

add_library(${PROJECT_NAME} STATIC)
target_sources(${PROJECT_NAME}
  PRIVATE ${BENCH_SOURCES}
  PRIVATE ${BENCH_HEADERS}
  )
target_include_directories(${PROJECT_NAME} PUBLIC ${BENCH_SOURCE_DIR})
target_compile_definitions(${PROJECT_NAME} PUBLIC ${BENCH_DEFINITIONS})
target_link_libraries(${PROJECT_NAME} PUBLIC benchmark::benchmark ${BENCH_LIBRARIES})

function(add_bench BENCH_NAME)
  add_executable(${BENCH_NAME} ${BENCH_SOURCE_DIR}/test/${BENCH_NAME}/${BENCH_NAME}.cpp)
  target_link_libraries(${BENCH_NAME} PRIVATE ${PROJECT_NAME})
endfunction()

add_bench(future)
add_bench(coro)
