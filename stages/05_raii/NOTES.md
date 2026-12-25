# Duration on every return

## What you build

You build one tick that measures its duration and commands the heater.

## What you should see

The app prints `ok_ns=1000 fault_ns=0` and exits 0. `SuccessTickRecordsDuration` passes. `FaultTickStillRecordsDuration` fails.

## Why

A tick can return from more than one place. The duration belongs on every path. This mistake is a measurement that is not tied to the life of the call.

## Alternatives

A local object can store the duration from its destructor, so the store runs when the call ends. One exit at the bottom of the function can store the duration after the work.

## Common errors

You store the duration on a single path. A tick that leaves another way keeps the old duration.

## The file you edit

`stages/05_raii/tick.cpp`

## The command you run

```
cmake --build build/gcc --target stage05_test
./build/gcc/stage05_test --gtest_filter=*FaultTickStillRecordsDuration
```

## Where you write the justification

`stages/05_raii/JUSTIFICATION.md`
