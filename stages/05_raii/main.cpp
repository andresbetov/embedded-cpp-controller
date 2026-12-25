#include "ecc/controller.hpp"

#include <cstdio>

namespace {

struct FakeClock {
  int reads{0};

  // Later reads stay at 2000 so a third read still spans 1000 ns.
  static ecc::TimePoint now(void* ctx) noexcept {
    auto* clock = static_cast<FakeClock*>(ctx);
    const int read = clock->reads;
    ++clock->reads;
    if (read == 0) {
      return ecc::TimePoint{1000};
    }
    return ecc::TimePoint{2000};
  }
};

ecc::Clock clock_of(FakeClock& fake) noexcept {
  return ecc::Clock{&FakeClock::now, &fake};
}

}  // namespace

int main() {
  ecc::Controller ok_controller{};
  ecc::ScriptedSensor ok_sensor{};
  const ecc::ScriptEntry ok_entry[] = {{ecc::Status::Ok, ecc::AdcCount{0}}};
  if (ecc::load(ok_sensor, ok_entry) != ecc::Status::Ok) {
    return 1;
  }
  FakeClock ok_clock{};
  if (ecc::tick(ok_controller, ok_sensor, clock_of(ok_clock)) != ecc::Status::Ok) {
    return 1;
  }

  ecc::Controller fault_controller{};
  ecc::ScriptedSensor fault_sensor{};
  const ecc::ScriptEntry fault_entry[] = {{ecc::Status::SensorFault, ecc::AdcCount{0}}};
  if (ecc::load(fault_sensor, fault_entry) != ecc::Status::Ok) {
    return 1;
  }
  FakeClock fault_clock{};
  if (ecc::tick(fault_controller, fault_sensor, clock_of(fault_clock)) != ecc::Status::SensorFault) {
    return 1;
  }

  std::printf("ok_ns=%lld fault_ns=%lld\n", static_cast<long long>(ok_controller.last_tick.nanoseconds),
              static_cast<long long>(fault_controller.last_tick.nanoseconds));
  return 0;
}
