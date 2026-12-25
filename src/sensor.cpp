#include "ecc/sensor.hpp"

namespace ecc {

Status load(ScriptedSensor& sensor, std::span<const ScriptEntry> entries) noexcept {
  if (entries.size() > kScriptCapacity) {
    return Status::Rejected;
  }
  sensor = ScriptedSensor{};
  for (std::size_t index = 0; index < entries.size(); ++index) {
    sensor.entries[index] = entries[index];
  }
  sensor.count = static_cast<std::uint8_t>(entries.size());
  sensor.index = 0;
  return Status::Ok;
}

Status read(ScriptedSensor& sensor, ScriptEntry& out) noexcept {
  if (sensor.index >= sensor.count) {
    return Status::SensorFault;
  }
  out = sensor.entries[sensor.index];
  ++sensor.index;
  return out.status;
}

}  // namespace ecc
