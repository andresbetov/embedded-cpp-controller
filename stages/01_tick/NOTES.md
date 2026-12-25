# Tick duration

## What you build

You build a function that turns two `timespec` values into a duration in nanoseconds.

## What you should see

The app prints `elapsed_ns=1200000000` and exits 0. The test `BorrowOnNegativeNsec` fails.

## Why

A later sample can fall in the next second while its nanosecond field is still small. Subtracting the fields then needs a borrow from the seconds. This mistake is integer normalization.

## Alternatives

You can turn each `timespec` into one `std::int64_t` nanosecond count and subtract those counts. You can also borrow one second while you normalize a negative nanosecond field.

## Common errors

You treat seconds and nanoseconds as unrelated numbers. A negative nanosecond field still belongs with the previous second.

## The file you edit

`stages/01_tick/elapsed.cpp`

## The command you run

```
cmake --build build/gcc --target stage01_test
./build/gcc/stage01_test --gtest_filter=*BorrowOnNegativeNsec
```

## Where you write the justification

`stages/01_tick/JUSTIFICATION.md`
