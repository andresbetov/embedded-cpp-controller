#pragma once

#include "ecc/types.hpp"

namespace ecc {

constexpr Temperature convert_count(AdcCount count) noexcept {
  const auto milli = static_cast<std::int64_t>(count.value) *
                         static_cast<std::int64_t>(kTempMaxMc) /
                     static_cast<std::int64_t>(kAdcFullScale);
  return Temperature{static_cast<std::int32_t>(milli)};
}

constexpr Status parse_count(AdcCount count, Temperature& out) noexcept {
  if (count.value > kAdcFullScale) {
    return Status::Saturated;
  }
  out = convert_count(count);
  return Status::Ok;
}

static_assert(convert_count(AdcCount{0}).millicelsius == kTempMinMc);
static_assert(convert_count(AdcCount{4095}).millicelsius == kTempMaxMc);

}  // namespace ecc
