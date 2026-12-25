#include "ecc/history.hpp"

namespace ecc {
namespace {

constexpr int capacity() noexcept {
  return static_cast<int>(kHistoryCapacity);
}

}  // namespace

void push(History& history, Temperature sample) noexcept {
  history.samples[history.next] = sample;
  history.next = static_cast<std::uint8_t>((static_cast<int>(history.next) + 1) % capacity());
  if (static_cast<int>(history.count) < capacity()) {
    ++history.count;
  }
}

Temperature average(const History& history) noexcept {
  if (history.count == 0) {
    return Temperature{0};
  }
  std::int64_t sum = 0;
  int index = (static_cast<int>(history.next) + capacity() - static_cast<int>(history.count)) % capacity();
  for (std::uint8_t step = 0; step < history.count; ++step) {
    sum += history.samples[static_cast<std::size_t>(index)].millicelsius;
    index = (index + 1) % capacity();
  }
  const auto mean = sum / static_cast<std::int64_t>(history.count);
  return Temperature{static_cast<std::int32_t>(mean)};
}

}  // namespace ecc
