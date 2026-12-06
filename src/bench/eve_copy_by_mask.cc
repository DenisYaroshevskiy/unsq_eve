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

#include "bench/copy_by_mask.h"

#include <eve/module/algo.hpp>

#include <string>

namespace {

constexpr auto take_by_mask = [](auto x) {
  auto [v, m] = x;
  return kumi::tuple{v, m != 0};
};

// Iterates at the width of the elements: 4 int64s per step on avx2.
struct eve_copy_by_mask {
  const char* name() const { return "eve::algo::transform_copy_if"; }

  BENCH_ALWAYS_INLINE auto operator()(auto&& in, auto&& mask,
                                      auto&& out) const {
    return eve::algo::transform_copy_if(eve::views::zip(in, mask), out,
                                        take_by_mask);
  }
};

// Iterates at a fixed width: N int64s per step.
template <int N>
struct eve_copy_by_mask_width {
  const char* name() const {
    static const std::string res =
        "eve::algo::transform_copy_if[force_width<" + std::to_string(N) + ">]";
    return res.c_str();
  }

  BENCH_ALWAYS_INLINE auto operator()(auto&& in, auto&& mask,
                                      auto&& out) const {
    return eve::algo::transform_copy_if[eve::algo::force_width<N>](
        eve::views::zip(in, mask), out, take_by_mask);
  }
};

constexpr int byte_register = eve::wide<std::uint8_t>::size();

}  // namespace

int main(int argc, char** argv) {
  using int64_bench =
      bench::copy_by_mask_bench<std::int64_t, eve_copy_by_mask,
                                eve_copy_by_mask_width<byte_register / 2>,
                                eve_copy_by_mask_width<byte_register>>;

  bench::bench_main<int64_bench>(argc, argv);
}
