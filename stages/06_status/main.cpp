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

const char* fault_word(ecc::Fault fault) noexcept {
  if (fault == ecc::Fault::Sensor) {
    return "sensor";
  }
  return "none";
}

}  // namespace

int main() {
  ecc::Controller controller{};
  ecc::ScriptedSensor sensor{};
  const ecc::ScriptEntry script[] = {
      {ecc::Status::SensorFault, ecc::AdcCount{0}},
      {ecc::Status::Ok, ecc::AdcCount{0}},
  };
  if (ecc::load(sensor, script) != ecc::Status::Ok) {
    return 1;
  }

  FakeClock clock{};
  (void)ecc::tick(controller, sensor, clock_of(clock));
  clock.reads = 0;
  (void)ecc::tick(controller, sensor, clock_of(clock));

  std::printf("duty=%u fault=%s\n", static_cast<unsigned>(controller.commanded.percent),
              fault_word(controller.fault));
  return 0;
}
