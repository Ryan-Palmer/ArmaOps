# The C# tests and their C versions

The C# suite (NUnit, `ArmaOps.Test/Domain`) has 213 test cases. On
`feature/Actual_Fire_Mission` 197 pass and 16 fail.

156 check maths or weapon rules and are ported here. The other 57 check things
C does not have, listed at the end.

## Ported

| C# tests | Cases | Failing in C# | In C |
| --- | --- | --- | --- |
| Angle: wrapping, adding, subtracting | 15 | 0 | `angle` lines; every whole mil in `test.c` |
| Ballistics: out of reach, in reach, limits | 80 | 0 | `unreachable`, `reachable` lines |
| Ballistics: specific answers | 5 | 0 | `solve` lines |
| Cartesian: conversion to polar | 8 | 0 | `polar` lines |
| Polar: conversion, distances, corrections | 4 | 1 | `spot`, `correct` lines |
| Fire mission: solutions and out of range | 31 | 7 | `fire`, `sol` lines |
| Fire mission: corrections | 7 | 5 | `fire`, `roundtrip` lines |
| Weapon: validity and elevation limits | 6 | 1 | `weapon_valid`, `allowed` lines |
| Weapon: editing an elevation limit | none | 2 | not ported, see below |

## The 16 failures

| C# tests | What is wrong | In C |
| --- | --- | --- |
| 12 fire mission solutions and corrections | **The expectation.** It is an elevation rounded to a whole mil, compared exactly with the unrounded result. The mil values themselves are right. | Compared in whole mils, or within 0.000001 m |
| `OriginPolarToVDist` | **The expectation.** Exact comparison of decimals: 1.0000000000000002 against 1.0. | Compared with a tolerance |
| `ChargeLessThanZero...` | **The code.** A lower limit of -1 mil wraps to 6399, so the weapon is rejected for its limits before the negative speed is looked at. | Limits are signed |
| `EditMinElevation...`, `EditMaxElevation...` | **The expectation.** It builds `new Angle(1)`, which means 1 radian, not 1 mil. | Nothing to port: a weapon is a plain struct |

## Passing in C#, but not testing what they say

- `PolarCorrectionHasSomeRoundingErrors...` expects a correction followed by
  its reverse **not** to return to the start. It passes only because of the
  rounding problem above. The correct result is that it does return, which is
  what the C version checks.
- `PolarCorrectionIsCorrectlyBalancedErrorTest` would pass whatever the code
  did, for the same reason. The C version compares positions, so it can fail.
- `EmptyChargeCollection...` is rejected for the wrapped -1 mil limit, not for
  having no charges.

## Not ported (57)

| C# tests | Cases |
| --- | --- |
| Equality and hash codes of C# objects | 44 |
| Coordinates too large for the `Cartesian` constructor | 6 |
| Methods that only copy a weapon with one value changed, including the two failures above | 4 |
| Adding, subtracting and differencing plain coordinates | 2 |
| A weapon with an empty name (C weapons have no name) | 1 |
