#include "elapsed.hpp"

#include <gtest/gtest.h>

#include <cstdint>

TEST(ElapsedSince, BorrowOnNegativeNsec) {
  std::timespec start{};
  start.tv_sec = 0;
  start.tv_nsec = 900000000L;
  std::timespec end{};
  end.tv_sec = 1;
  end.tv_nsec = 100000000L;
  EXPECT_EQ(ecc::elapsed_since_timespec(start, end).nanoseconds, static_cast<std::int64_t>(200000000));
}
