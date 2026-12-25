#include "ecc/controller.hpp"

#include "ecc/control.hpp"
#include "ecc/convert.hpp"

namespace ecc {

Status tick(Controller& self, ScriptedSensor& sensor, Clock clock) noexcept {
  const TimePoint start = clock.now(clock.ctx);

  if (self.fault == Fault::Sensor) {
    self.commanded = Duty{0};
    return Status::SensorFault;
  }

  ScriptEntry entry{};
  const Status read_status = read(sensor, entry);
  if (read_status != Status::Ok) {
    self.fault = Fault::Sensor;
    self.commanded = Duty{0};
    return read_status;
  }

  Temperature temperature{};
  const Status parse_status = parse_count(entry.count, temperature);
  if (parse_status != Status::Ok) {
    self.fault = Fault::Sensor;
    self.commanded = Duty{0};
    return parse_status;
  }

  push(self.history, temperature);
  self.commanded = command_duty(average(self.history), Temperature{kSetpointMc});
  const TimePoint end = clock.now(clock.ctx);
  self.last_tick = elapsed_since(start, end);
  return Status::Ok;
}

}  // namespace ecc
