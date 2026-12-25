# Fault latch

## What you build

You build a tick that keeps the heater off after a sensor fault.

## What you should see

The app prints `duty=100 fault=none` and exits 0. The test `FaultForcesHeaterOffAndStaysOff` fails.

## Why

A returned status does nothing until tick stores a fault and writes duty 0. The fault is a latch. Later ticks stay at duty 0 until a reset clears that latch. This mistake is a status that never becomes controller state.

## Alternatives

Every caller can branch on the status. One missed call site leaves the heater on. The controller can store one latch, and tick can be the only writer of that latch and the duty.

## Common errors

You treat a returned status as if the controller had changed. You command a duty from the sample when the read did not succeed.

## The file you edit

`stages/06_status/tick.cpp`

## The command you run

```
cmake --build build/gcc --target stage06_test
./build/gcc/stage06_test --gtest_filter=*FaultForcesHeaterOffAndStaysOff
```

## Where you write the justification

`stages/06_status/JUSTIFICATION.md`
