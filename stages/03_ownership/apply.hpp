#pragma once

#include "ecc/control.hpp"
#include "ecc/controller.hpp"

namespace ecc {

inline void apply(Controller controller, Temperature sample) noexcept {
  push(controller.history, sample);
  controller.commanded = command_duty(average(controller.history), Temperature{kSetpointMc});
}

}  // namespace ecc
