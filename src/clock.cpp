#include "ecc/clock.hpp"

#include <cstdlib>
#include <ctime>

namespace ecc {

TimePoint monotonic_now(void* /*ctx*/) noexcept {
  timespec sample{};
  if (clock_gettime(CLOCK_MONOTONIC, &sample) != 0) {
    std::abort();
  }
  const auto seconds = static_cast<std::int64_t>(sample.tv_sec);
  const auto nanos = static_cast<std::int64_t>(sample.tv_nsec);
  return TimePoint{seconds * 1000000000LL + nanos};
}

TickDuration elapsed_since(TimePoint start, TimePoint end) noexcept {
  return TickDuration{end.nanoseconds - start.nanoseconds};
}

Clock monotonic_clock() noexcept {
  return Clock{&monotonic_now, nullptr};
}

}  // namespace ecc
