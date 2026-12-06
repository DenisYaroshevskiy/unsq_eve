/*
 * Copyright 2026 Denis Yaroshevskiy
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "bench/bench.h"

#include <algorithm>
#include <cstdint>
#include <random>

namespace bench {

template <>
struct type_name<std::int64_t> {
  const char* operator()() const { return "int64"; }
};

template <typename T>
struct copy_by_mask_params {
  std::vector<T> in;
  std::vector<std::uint8_t> mask;
  std::vector<T> out;
};

struct copy_by_mask_driver {
  template <typename Slide, typename Alg, typename T>
  void operator()(Slide, benchmark::State&, Alg, copy_by_mask_params<T>&) const;
};

template <typename Slide, typename Alg, typename T>
BENCH_NOINLINE void copy_by_mask_driver::operator()(
    Slide slide, benchmark::State& state, Alg alg,
    copy_by_mask_params<T>& params) const {
  bench::noop_slide(slide);

  for (auto _ : state) {
    alg(params.in, params.mask, params.out);
    benchmark::DoNotOptimize(params.out);
  }
}

template <typename TestType, typename... Algorithms>
struct copy_by_mask_bench {
  const char* name() const { return "copy by bool mask"; }
  copy_by_mask_driver driver() const { return {}; }

  // In bytes of the input.
  std::vector<std::size_t> sizes() const {
    return {320, 8'000, 10'000, 80'000, 800'000};
  }

  std::vector<std::size_t> percentage_points() const {
    return {0, 5, 20, 50, 80, 95, 100};
  }

  bench::type_list<Algorithms...> algorithms() const { return {}; }

  bench::type_list<TestType> types() const { return {}; }

  template <typename T>
  copy_by_mask_params<T> input(bench::type_t<T>, std::size_t size,
                               std::size_t percentage) const {
    size /= sizeof(T);
    std::size_t trues = size * percentage / 100;

    std::vector<std::uint8_t> mask(size, 0);
    std::fill(mask.begin(), mask.begin() + trues, 1);
    std::shuffle(mask.begin(), mask.end(), std::mt19937{});

    std::vector<T> in(size);
    for (std::size_t i = 0; i != size; ++i) in[i] = static_cast<T>(i + 1);

    return copy_by_mask_params<T>{in, mask, std::vector<T>(size)};
  }
};

}  // namespace bench
