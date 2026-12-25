#include "elapsed.hpp"

namespace ecc {

TickDuration elapsed_since_timespec(std::timespec start, std::timespec end) noexcept {
  auto seconds = end.tv_sec - start.tv_sec;
  auto nanos = end.tv_nsec - start.tv_nsec;
  if (nanos < 0) {
    nanos += 1000000000L;
  }
  const auto total =
      static_cast<std::int64_t>(seconds) * 1000000000LL + static_cast<std::int64_t>(nanos);
  return TickDuration{total};
}

}  // namespace ecc
