#include "ecc/control.hpp"
#include "ecc/controller.hpp"
#include "ecc/convert.hpp"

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

TEST(Controller, FiveTickTrace) {
  ecc::Controller controller{};
  ecc::ScriptedSensor sensor{};
  const ecc::ScriptEntry script[] = {
      {ecc::Status::Ok, ecc::AdcCount{0}},
      {ecc::Status::Ok, ecc::AdcCount{757}},
      {ecc::Status::Ok, ecc::AdcCount{2048}},
      {ecc::Status::SensorFault, ecc::AdcCount{0}},
      {ecc::Status::Ok, ecc::AdcCount{0}},
  };
  EXPECT_EQ(ecc::load(sensor, script), ecc::Status::Ok);

  const ecc::Status want_status[] = {
      ecc::Status::Ok,
      ecc::Status::Ok,
      ecc::Status::Ok,
      ecc::Status::SensorFault,
      ecc::Status::SensorFault,
  };
  const int want_average[] = {0, 9242, 22832, 22832, 22832};
  const int want_duty[] = {100, 75, 38, 0, 0};
  const ecc::Fault want_fault[] = {
      ecc::Fault::None,
      ecc::Fault::None,
      ecc::Fault::None,
      ecc::Fault::Sensor,
      ecc::Fault::Sensor,
  };

  for (int step = 0; step < 5; ++step) {
    FakeClock fake{};
    const ecc::Status status = ecc::tick(controller, sensor, clock_of(fake));
    EXPECT_EQ(status, want_status[step]);
    EXPECT_EQ(ecc::average(controller.history).millicelsius, want_average[step]);
    EXPECT_EQ(static_cast<int>(controller.commanded.percent), want_duty[step]);
    EXPECT_EQ(controller.fault, want_fault[step]);
    EXPECT_EQ(controller.last_tick.nanoseconds, static_cast<std::int64_t>(1000));
  }
}

TEST(CommandDuty, SingleSampleDuties) {
  const ecc::Temperature setpoint{ecc::kSetpointMc};
  EXPECT_EQ(static_cast<int>(ecc::command_duty(ecc::convert_count(ecc::AdcCount{0}), setpoint).percent),
            100);
  EXPECT_EQ(static_cast<int>(ecc::command_duty(ecc::convert_count(ecc::AdcCount{757}), setpoint).percent),
            50);
  EXPECT_EQ(static_cast<int>(ecc::command_duty(ecc::convert_count(ecc::AdcCount{2048}), setpoint).percent),
            0);
}

TEST(ParseCount, AboveFullScaleLeavesSentinel) {
  ecc::Temperature out{4242};
  EXPECT_EQ(ecc::parse_count(ecc::AdcCount{4096}, out), ecc::Status::Saturated);
  EXPECT_EQ(out.millicelsius, 4242);
}

TEST(ScriptedSensor, SeventeenEntriesAreRejected) {
  ecc::ScriptEntry entries[17] = {};
  for (ecc::ScriptEntry& entry : entries) {
    entry = ecc::ScriptEntry{ecc::Status::Ok, ecc::AdcCount{1}};
  }
  ecc::ScriptedSensor sensor{};
  sensor.count = static_cast<std::uint8_t>(3);
  sensor.index = static_cast<std::uint8_t>(2);
  sensor.entries[0] = ecc::ScriptEntry{ecc::Status::Ok, ecc::AdcCount{9}};

  EXPECT_EQ(ecc::load(sensor, entries), ecc::Status::Rejected);
  EXPECT_EQ(static_cast<int>(sensor.count), 3);
  EXPECT_EQ(static_cast<int>(sensor.index), 2);
  EXPECT_EQ(static_cast<int>(sensor.entries[0].count.value), 9);
}

TEST(History, EmptyAverageIsZero) {
  const ecc::History history{};
  EXPECT_EQ(ecc::average(history).millicelsius, 0);
}

TEST(Controller, ResetFaultTwiceThenZeroSampleCommandsFullDuty) {
  ecc::Controller controller{};
  ecc::ScriptedSensor sensor{};
  const ecc::ScriptEntry fault_entry[] = {{ecc::Status::SensorFault, ecc::AdcCount{0}}};
  EXPECT_EQ(ecc::load(sensor, fault_entry), ecc::Status::Ok);

  FakeClock fault_clock{};
  EXPECT_EQ(ecc::tick(controller, sensor, clock_of(fault_clock)), ecc::Status::SensorFault);
  EXPECT_EQ(controller.fault, ecc::Fault::Sensor);
  EXPECT_EQ(static_cast<int>(controller.commanded.percent), 0);
  EXPECT_EQ(static_cast<int>(controller.history.count), 0);

  ecc::reset_fault(controller);
  EXPECT_EQ(controller.fault, ecc::Fault::None);
  EXPECT_EQ(static_cast<int>(controller.commanded.percent), 0);
  ecc::reset_fault(controller);
  EXPECT_EQ(controller.fault, ecc::Fault::None);
  EXPECT_EQ(static_cast<int>(controller.commanded.percent), 0);
  EXPECT_EQ(static_cast<int>(controller.history.count), 0);

  const ecc::ScriptEntry zero_entry[] = {{ecc::Status::Ok, ecc::AdcCount{0}}};
  EXPECT_EQ(ecc::load(sensor, zero_entry), ecc::Status::Ok);
  FakeClock zero_clock{};
  EXPECT_EQ(ecc::tick(controller, sensor, clock_of(zero_clock)), ecc::Status::Ok);
  EXPECT_EQ(ecc::average(controller.history).millicelsius, 0);
  EXPECT_EQ(static_cast<int>(controller.commanded.percent), 100);
}

TEST(Controller, GoodAndFaultTicksRecordDuration) {
  {
    ecc::Controller controller{};
    ecc::ScriptedSensor sensor{};
    const ecc::ScriptEntry entry[] = {{ecc::Status::Ok, ecc::AdcCount{0}}};
    EXPECT_EQ(ecc::load(sensor, entry), ecc::Status::Ok);
    FakeClock fake{};
    EXPECT_EQ(ecc::tick(controller, sensor, clock_of(fake)), ecc::Status::Ok);
    EXPECT_EQ(controller.last_tick.nanoseconds, static_cast<std::int64_t>(1000));
  }
  {
    ecc::Controller controller{};
    ecc::ScriptedSensor sensor{};
    const ecc::ScriptEntry entry[] = {{ecc::Status::SensorFault, ecc::AdcCount{0}}};
    EXPECT_EQ(ecc::load(sensor, entry), ecc::Status::Ok);
    FakeClock fake{};
    EXPECT_EQ(ecc::tick(controller, sensor, clock_of(fake)), ecc::Status::SensorFault);
    EXPECT_EQ(static_cast<int>(controller.commanded.percent), 0);
    EXPECT_EQ(controller.last_tick.nanoseconds, static_cast<std::int64_t>(1000));
  }
}

TEST(History, NinePushesKeepTwoThroughNine) {
  ecc::History history{};
  for (int value = 1; value <= 9; ++value) {
    ecc::push(history, ecc::Temperature{value});
  }
  EXPECT_EQ(static_cast<int>(history.count), 8);

  int seen[10] = {};
  for (std::uint8_t index = 0; index < history.count; ++index) {
    const int value = history.samples[index].millicelsius;
    EXPECT_GE(value, 0);
    EXPECT_LE(value, 9);
    if (value >= 0 && value <= 9) {
      ++seen[value];
    }
  }
  EXPECT_EQ(seen[1], 0);
  for (int value = 2; value <= 9; ++value) {
    EXPECT_EQ(seen[value], 1);
  }
}

TEST(Clock, MonotonicNowIsNonDecreasing) {
  const ecc::TimePoint first = ecc::monotonic_now(nullptr);
  const ecc::TimePoint second = ecc::monotonic_now(nullptr);
  EXPECT_LE(first.nanoseconds, second.nanoseconds);
}
