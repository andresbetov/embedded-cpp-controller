#include "ecc/controller.hpp"

#include <gtest/gtest.h>

#include <cstdint>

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

TEST(TickDuration, SuccessTickRecordsDuration) {
  ecc::Controller controller{};
  ecc::ScriptedSensor sensor{};
  const ecc::ScriptEntry entry[] = {{ecc::Status::Ok, ecc::AdcCount{0}}};
  EXPECT_EQ(ecc::load(sensor, entry), ecc::Status::Ok);
  FakeClock fake{};
  EXPECT_EQ(ecc::tick(controller, sensor, clock_of(fake)), ecc::Status::Ok);
  EXPECT_EQ(controller.last_tick.nanoseconds, static_cast<std::int64_t>(1000));
}

TEST(TickDuration, FaultTickStillRecordsDuration) {
  ecc::Controller controller{};
  ecc::ScriptedSensor sensor{};
  const ecc::ScriptEntry entry[] = {{ecc::Status::SensorFault, ecc::AdcCount{0}}};
  EXPECT_EQ(ecc::load(sensor, entry), ecc::Status::Ok);
  FakeClock fake{};
  EXPECT_EQ(ecc::tick(controller, sensor, clock_of(fake)), ecc::Status::SensorFault);
  EXPECT_EQ(static_cast<int>(controller.commanded.percent), 0);
  EXPECT_EQ(controller.fault, ecc::Fault::Sensor);
  EXPECT_EQ(controller.last_tick.nanoseconds, static_cast<std::int64_t>(1000));
}
