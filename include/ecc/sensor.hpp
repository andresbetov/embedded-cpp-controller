#pragma once

#include "ecc/types.hpp"

#include <span>

namespace ecc {

Status load(ScriptedSensor& sensor, std::span<const ScriptEntry> entries) noexcept;
Status read(ScriptedSensor& sensor, ScriptEntry& out) noexcept;

}  // namespace ecc
