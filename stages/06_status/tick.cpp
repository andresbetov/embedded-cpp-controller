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

Status tick(Controller& self, ScriptedSensor& sensor, Clock clock) noexcept {
  const TickTimer timer(self, clock);
  ScriptEntry entry{};
  const Status read_status = read(sensor, entry);
  Temperature temperature{};
  (void)parse_count(entry.count, temperature);
  push(self.history, temperature);
  self.commanded = command_duty(average(self.history), Temperature{kSetpointMc});
  return read_status;
}

}  // namespace ecc
