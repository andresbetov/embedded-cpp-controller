#pragma once

#include "ecc/clock.hpp"
#include "ecc/history.hpp"
#include "ecc/sensor.hpp"

namespace ecc {

void reset_fault(Controller& self) noexcept;
Status tick(Controller& self, ScriptedSensor& sensor, Clock clock) noexcept;

}  // namespace ecc
