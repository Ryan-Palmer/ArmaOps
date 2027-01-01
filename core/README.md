# ArmaOps core

The artillery maths in C99. It needs only a C compiler and the standard maths
library.

| File | What it is |
| --- | --- |
| `armaops.h`, `armaops.c` | The library |
| `MATHS.md` | The formulas |
| `cases.txt` | Expected inputs and answers, independent of any language |
| `test.c` | Runs `cases.txt` and checks each trajectory reaches its target |

Run the tests from this folder with `make test`, or without make:

    cc -std=c99 test.c armaops.c -lm -o run_tests
    ./run_tests
