#pragma once

#include "ecc/types.hpp"

namespace ecc {

constexpr Temperature convert_count(AdcCount count) noexcept {
  if (count.value > kAdcFullScale) {
    return Temperature{kTempMaxMc};
  }
  const auto ratio =
      static_cast<std::int64_t>(count.value) / static_cast<std::int64_t>(kAdcFullScale);
  const auto milli = ratio * static_cast<std::int64_t>(kTempMaxMc);
  return Temperature{static_cast<std::int32_t>(milli)};
}

static_assert(convert_count(AdcCount{0}).millicelsius == 0);
static_assert(convert_count(AdcCount{4095}).millicelsius == kTempMaxMc);

}  // namespace ecc
