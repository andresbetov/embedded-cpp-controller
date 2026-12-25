#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <new>

namespace {

[[noreturn]] void heap_allocation() noexcept {
  std::fputs("heap allocation\n", stderr);
  std::abort();
}

}  // namespace

void* operator new(std::size_t) {
  heap_allocation();
}

void* operator new[](std::size_t) {
  heap_allocation();
}

void* operator new(std::size_t, std::align_val_t) {
  heap_allocation();
}

void* operator new[](std::size_t, std::align_val_t) {
  heap_allocation();
}

void* operator new(std::size_t, const std::nothrow_t&) noexcept {
  heap_allocation();
}

void* operator new[](std::size_t, const std::nothrow_t&) noexcept {
  heap_allocation();
}

void* operator new(std::size_t, std::align_val_t, const std::nothrow_t&) noexcept {
  heap_allocation();
}

void* operator new[](std::size_t, std::align_val_t, const std::nothrow_t&) noexcept {
  heap_allocation();
}

void operator delete(void*) noexcept {}

void operator delete[](void*) noexcept {}

void operator delete(void*, std::align_val_t) noexcept {}

void operator delete[](void*, std::align_val_t) noexcept {}

void operator delete(void*, std::size_t) noexcept {}

void operator delete[](void*, std::size_t) noexcept {}

void operator delete(void*, std::size_t, std::align_val_t) noexcept {}

void operator delete[](void*, std::size_t, std::align_val_t) noexcept {}

void operator delete(void*, const std::nothrow_t&) noexcept {}

void operator delete[](void*, const std::nothrow_t&) noexcept {}

void operator delete(void*, std::align_val_t, const std::nothrow_t&) noexcept {}

void operator delete[](void*, std::align_val_t, const std::nothrow_t&) noexcept {}
