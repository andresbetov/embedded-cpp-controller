#pragma once

#include "ecc/types.hpp"

#include <ctime>

namespace ecc {

TickDuration elapsed_since_timespec(std::timespec start, std::timespec end) noexcept;

}  // namespace ecc
