# lazy_cpp

Two small experiments with lazy evaluation in C++20 ranges.

Write-up: <https://blueridge-data.github.io/projects/lazy-cpp/>

| Program | Question |
|---|---|
| `compare` | Is a lazy view pipeline as fast as a hand-written loop? |
| `fibonacci` | What does it take to write your own infinite, cached view? |

## compare

Sums `sqrt(i)` for 50 million values of `i`, once with a classic `for` loop
and once with `iota_view` + `transform_view`. It prints both sums and times,
then shows a small `iota | filter | transform | take` pipeline.

With optimization on, the two versions run at the same speed. With
optimization off, the ranges version is about 10 times slower, because none
of the view layers get inlined. That is why the build defaults to Release.

## fibonacci

`FibonacciView` is a custom infinite view built on
`std::ranges::view_interface`:

- `end()` returns `std::default_sentinel_t`, and the iterator never compares
  equal to it, so the sequence never ends until something like
  `std::views::take` limits it.
- Computed values are cached in a `std::vector` shared through a
  `std::shared_ptr`, so copies of the view (and later loops) reuse earlier
  results.

The output is limited to 92 numbers. `long long` can hold values up to
F(92), and the iterator computes one value ahead in `operator++`, so taking
more than 92 overflows (undefined behavior for signed integers).

## Build

Requires a C++20 compiler and CMake 3.20 or later. Each `.cpp` file builds
into its own executable in `build/`.

```sh
make                # configure and build both (Release)
make run-compare    # build, then run compare
make run-fibonacci  # build, then run fibonacci
make clean          # remove build/
```

Or use CMake directly:

```sh
cmake -S . -B build
cmake --build build
./build/compare
./build/fibonacci
```

For a debug build, configure with `-DCMAKE_BUILD_TYPE=Debug`. Expect
`compare`'s ranges timing to be much slower in that build.
