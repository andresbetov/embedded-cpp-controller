# Mid-scale conversion

## What you build

You build a compile-time conversion from an ADC count to millicelsius.

## What you should see

The app prints `adc=1000 temp_mC=0` and exits 0. `EndpointTemperatures` passes. `MidCountIsLinear` fails.

## Why

Endpoint checks can stay green while a middle count is wrong. A conversion can match both ends of the scale and still miss a count between them. This mistake is trusting the endpoints of an integer scale.

## Alternatives

Check a middle count in the same test as the endpoints. Keep the conversion constexpr so the compiler can evaluate those counts.

## Common errors

You accept a conversion because 0 and full scale look right. The count between those ends is the one that shows the mistake.

## The file you edit

`stages/07_constexpr/convert.hpp`

## The command you run

```
cmake --build build/gcc --target stage07_test
./build/gcc/stage07_test --gtest_filter=*MidCountIsLinear
```

## Where you write the justification

`stages/07_constexpr/JUSTIFICATION.md`
