#include "history.hpp"

#include <cstdio>

int main() {
  ecc::History history{};
  ecc::push(history, ecc::Temperature{1000});
  ecc::push(history, ecc::Temperature{2000});
  ecc::push(history, ecc::Temperature{3000});
  const int mean = ecc::average(history).millicelsius;
  std::printf("average_mC=%d\n", mean);
  return 0;
}
