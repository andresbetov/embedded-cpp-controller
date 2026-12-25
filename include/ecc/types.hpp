#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace ecc {

inline constexpr std::uint16_t kAdcFullScale = 4095;
inline constexpr std::int32_t kTempMinMc = 0;
inline constexpr std::int32_t kTempMaxMc = 100000;
inline constexpr std::int32_t kSetpointMc = 37000;
inline constexpr std::size_t kHistoryCapacity = 8;
inline constexpr std::size_t kScriptCapacity = 16;
inline constexpr std::uint8_t kDutyMax = 100;

struct AdcCount {
  std::uint16_t value;
};

struct Temperature {
  std::int32_t millicelsius;
};

struct Duty {
  std::uint8_t percent;
};

struct TimePoint {
  std::int64_t nanoseconds;
};

struct TickDuration {
  std::int64_t nanoseconds;
};

enum class Status : std::uint8_t { Ok, Saturated, SensorFault, Rejected };

enum class Fault : std::uint8_t { None, Sensor };

struct Clock {
  TimePoint (*now)(void* ctx) noexcept;
  void* ctx;
};

struct History {
  std::array<Temperature, kHistoryCapacity> samples{};
  std::uint8_t count{0};
  std::uint8_t next{0};
};

struct ScriptEntry {
  Status status;
  AdcCount count;
};

struct ScriptedSensor {
  std::array<ScriptEntry, kScriptCapacity> entries{};
  std::uint8_t count{0};
  std::uint8_t index{0};
};

struct Controller {
  History history{};
  Duty commanded{};
  Fault fault{Fault::None};
  TickDuration last_tick{};
};

}  // namespace ecc
