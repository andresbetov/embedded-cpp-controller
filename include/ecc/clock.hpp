#pragma once

#include "ecc/types.hpp"

namespace ecc {

TimePoint monotonic_now(void* ctx) noexcept;
TickDuration elapsed_since(TimePoint start, TimePoint end) noexcept;
Clock monotonic_clock() noexcept;

}  // namespace ecc
