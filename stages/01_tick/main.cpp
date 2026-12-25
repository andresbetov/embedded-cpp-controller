#include "elapsed.hpp"

#include <cstdio>

int main() {
  std::timespec start{};
  start.tv_sec = 0;
  start.tv_nsec = 900000000L;
  std::timespec end{};
  end.tv_sec = 1;
  end.tv_nsec = 100000000L;
  const ecc::TickDuration duration = ecc::elapsed_since_timespec(start, end);
  std::printf("elapsed_ns=%lld\n", static_cast<long long>(duration.nanoseconds));
  return 0;
}
