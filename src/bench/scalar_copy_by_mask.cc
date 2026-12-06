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

namespace {

struct scalar_copy_by_mask {
  const char* name() const { return "scalar loop"; }

  BENCH_ALWAYS_INLINE auto operator()(auto&& in, auto&& mask,
                                      auto&& out) const {
    auto o = out.data();
    for (std::size_t i = 0; i != in.size(); ++i) {
      *o = in[i];
      o += mask[i];
    }
    return o;
  }
};

}  // namespace

int main(int argc, char** argv) {
  using int64_bench =
      bench::copy_by_mask_bench<std::int64_t, scalar_copy_by_mask>;

  bench::bench_main<int64_bench>(argc, argv);
}
