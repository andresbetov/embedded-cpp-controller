#include "ecc/controller.hpp"

#include "ecc/control.hpp"
#include "ecc/convert.hpp"

namespace ecc {
namespace {

class TickTimer {
 public:
  TickTimer(Controller& self, Clock clock) noexcept
      : self_{self}, clock_{clock}, start_{clock_.now(clock_.ctx)} {}

  TickTimer(const TickTimer&) = delete;
  TickTimer& operator=(const TickTimer&) = delete;
  TickTimer(TickTimer&&) = delete;
  TickTimer& operator=(TickTimer&&) = delete;

  ~TickTimer() noexcept {
    const TimePoint end = clock_.now(clock_.ctx);
    self_.last_tick = elapsed_since(start_, end);
  }

 private:
  Controller& self_;
  Clock clock_;
  TimePoint start_;
};

}  // namespace

void reset_fault(Controller& self) noexcept {
  self.fault = Fault::None;
  self.commanded = Duty{0};
}

Status tick(Controller& self, ScriptedSensor& sensor, Clock clock) noexcept {
  const TickTimer timer(self, clock);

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
  return Status::Ok;
}

}  // namespace ecc
