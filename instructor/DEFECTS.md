# Planted defects

This file is the only repair key. Stage notes do not state these repairs.

## 01 tick

File `stages/01_tick/elapsed.cpp`.

Observed duration is 1200000000 ns. The inputs are a start of 0 seconds plus 900000000 nanoseconds, and an end of 1 second plus 100000000 nanoseconds.

Repair. When the nanosecond difference is negative, add 1000000000 and decrement the seconds. The required duration is 200000000 ns.

## 02 history

File `stages/02_history/history.cpp`.

`push` is correct. `average` starts at `next` and walks `count` slots. After samples 1000, 2000, and 3000, the observed average is 0.

Repair. Sum the live samples from the oldest index `(next + 8 - count) % 8`. The required average is 2000.

## 03 ownership

File `stages/03_ownership/apply.hpp`.

`apply` takes `Controller` by value. The caller's duty stays 0 and the caller's count stays 0.

Repair. Take `Controller` by reference so the push and the duty write change the caller's object. A sample of 0 millicelsius requires duty 100 and count 1.

## 04 lifetime

File `stages/04_lifetime/format.cpp`.

`format_temperature` formats into a function-local array and returns a view of that array. It ignores `buf`. `view_from.cpp` is not the defect.

Repair. Write into `buf` with `snprintf` and return `view_from` of `buf`. The test passes a 32-byte buffer and expects the first character `3` for 37000 millicelsius.

## 05 raii

File `stages/05_raii/tick.cpp`.

The success path stores `elapsed_since` after the work. The fault path sets the fault, writes duty 0, and returns before that store. The observed fault duration is 0 ns. The success duration is 1000 ns.

Repair. Build a stack timer before any return. Its constructor reads the clock once. Its destructor reads the clock once and stores the difference in `last_tick`. Copy and move stay deleted. A fault tick must record 1000 ns on the fake clock.

## 06 status

File `stages/06_status/tick.cpp`.

The timer is correct. `tick` always converts `entry.count`, pushes, commands duty from the average, and returns the read status. It never assigns `Fault::Sensor` and never forces duty 0. After a `SensorFault` entry and a later `Ok` entry, both with count 0, the observed duty is 100 and the fault is `Fault::None`.

Repair. While `fault` is `Fault::Sensor`, write duty 0 and return `Status::SensorFault` without pushing. When `read` or `parse_count` returns a status other than `Ok`, set `fault` to `Fault::Sensor`, write duty 0, and return that status without pushing. The required duty is 0, the fault is `Fault::Sensor`, and the second status is `Status::SensorFault`.

## 07 constexpr

File `stages/07_constexpr/convert.hpp`.

After the range check, the formula divides by `kAdcFullScale` before it multiplies by `kTempMaxMc`, in `std::int64_t`. Count 1000 returns 0. Counts 0 and 4095 return 0 and 100000.

Repair. Multiply by `kTempMaxMc` before dividing by `kAdcFullScale`. Count 1000 must return 24420. Do not static_assert the broken middle result.
