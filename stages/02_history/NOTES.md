# History average

## What you build

You build a ring of eight temperatures. You also build the average of the samples that are still live.

## What you should see

The app prints `average_mC=0` and exits 0. The test `PartialHistoryAverage` fails.

## Why

A ring keeps the last eight samples. The next write slot is not the oldest live sample. An average that starts there reads zeros while the ring is only partly full. This mistake is walking a ring from the wrong end.

## Alternatives

A `std::vector` can grow with every sample. This course does not allow that storage. A left shift can slide older samples down on each push and keep the live ones packed at the front.

## Common errors

You average slots that were never written. You treat every slot in the array as a live sample.

## The file you edit

`stages/02_history/history.cpp`

## The command you run

```
cmake --build build/gcc --target stage02_test
./build/gcc/stage02_test --gtest_filter=*PartialHistoryAverage
```

## Where you write the justification

`stages/02_history/JUSTIFICATION.md`
