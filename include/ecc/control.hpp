#pragma once

#include "ecc/types.hpp"

namespace ecc {

constexpr Duty command_duty(Temperature measured, Temperature setpoint) noexcept {
  if (setpoint.millicelsius <= 0 || measured.millicelsius >= setpoint.millicelsius) {
    return Duty{0};
  }
  const auto span = static_cast<std::int64_t>(setpoint.millicelsius) -
                    static_cast<std::int64_t>(measured.millicelsius);
  const auto percent = span * 100 / static_cast<std::int64_t>(setpoint.millicelsius);
  if (percent > static_cast<std::int64_t>(kDutyMax)) {
    return Duty{kDutyMax};
  }
  return Duty{static_cast<std::uint8_t>(percent)};
}

}  // namespace ecc
