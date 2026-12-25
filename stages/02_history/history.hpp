#pragma once

#include "ecc/types.hpp"

namespace ecc {

void push(History& history, Temperature sample) noexcept;
Temperature average(const History& history) noexcept;

}  // namespace ecc
