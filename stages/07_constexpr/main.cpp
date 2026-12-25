#include "convert.hpp"

#include <cstdio>

int main() {
  const ecc::Temperature temperature = ecc::convert_count(ecc::AdcCount{1000});
  std::printf("adc=1000 temp_mC=%d\n", static_cast<int>(temperature.millicelsius));
  return 0;
}
