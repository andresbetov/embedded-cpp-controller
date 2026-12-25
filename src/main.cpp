#include "ecc/controller.hpp"

#include <cstdio>

namespace {

const char* status_word(ecc::Status status) noexcept {
  switch (status) {
    case ecc::Status::Ok:
      return "ok";
    case ecc::Status::Saturated:
      return "saturated";
    case ecc::Status::SensorFault:
      return "sensor_fault";
    case ecc::Status::Rejected:
      return "rejected";
  }
  return "rejected";
}

const char* fault_word(ecc::Fault fault) noexcept {
  switch (fault) {
    case ecc::Fault::None:
      return "none";
    case ecc::Fault::Sensor:
      return "sensor";
  }
  return "none";
}

}  // namespace

int main() {
  constexpr ecc::ScriptEntry script[] = {
      {ecc::Status::Ok, ecc::AdcCount{0}},
      {ecc::Status::Ok, ecc::AdcCount{757}},
      {ecc::Status::Ok, ecc::AdcCount{2048}},
      {ecc::Status::SensorFault, ecc::AdcCount{0}},
      {ecc::Status::Ok, ecc::AdcCount{0}},
  };

  ecc::Controller controller{};
  ecc::ScriptedSensor sensor{};
  if (ecc::load(sensor, script) != ecc::Status::Ok) {
    return 1;
  }

  const ecc::Clock clock = ecc::monotonic_clock();
  for (unsigned index = 0; index < 5; ++index) {
    const ecc::Status status = ecc::tick(controller, sensor, clock);
    const int temp_mc = ecc::average(controller.history).millicelsius;
    std::printf(
        "tick=%u status=%s adc=%u temp_mC=%d duty=%u fault=%s elapsed_ns=%lld\n",
        index + 1U,
        status_word(status),
        static_cast<unsigned>(script[index].count.value),
        temp_mc,
        static_cast<unsigned>(controller.commanded.percent),
        fault_word(controller.fault),
        static_cast<long long>(controller.last_tick.nanoseconds));
  }
  return 0;
}
