# Gradient Descent on a Polynomial

## Objective
Minimise a one-variable polynomial of any degree with gradient descent, using one generic implementation for all degrees.

## Algorithm / Approach
- `f(x) = c0 + c1*x + ... + cd*x^d` and `f'(x)` are evaluated with Horner's method from the coefficient list.
- Update rule: `x = x - learning_rate * f'(x)`.
- Stops when `|f'(x)| <= TOLERANCE` (converged) or after MAX_ITERATIONS. If `x` becomes non-finite the run stops with `Converged: false`.

## Input Format
```
DEGREE d
COEFFICIENTS c0 c1 ... cd
INITIAL_X x0
LEARNING_RATE alpha
TOLERANCE epsilon
MAX_ITERATIONS n
```
`COEFFICIENTS` has exactly d+1 values, constant term first. The degree, learning rate, tolerance and iteration limit are validated.

## Output Format
```
Algorithm: Gradient Descent
Degree: 6
Final x: 0.000000
Final f(x): 0.000000
Iterations: 349
Converged: true
Execution time: <value> ms
```

## File Structure
| File | Purpose |
|---|---|
| `gradient_descent.hpp / gradient_descent.cpp` | `poly_value`, `poly_derivative`, `gradient_descent` |
| `driver.cpp` | reads the parameters, times the algorithm, prints |
| `tests/` | the five required polynomials |

## Compilation and Execution
```bash
make gradient_descent
./build/gradient_descent algorithms/optimization/gradient_descent/tests/gd_03.txt --runs 1000
./build/gradient_descent --all algorithms/optimization/gradient_descent/tests --runs 1000
```

## Timing
Only the algorithm call is timed (`std::chrono::steady_clock`, reported in ms). File reading, parsing,
validation, CSR conversion, printing and the result checks are outside the timer. The algorithm's own
working arrays are allocated inside the call, so they are part of the measured time.
`--runs N` repeats the call N times and reports the average.

## Test Cases and Results

All tests were run on one machine: 13th Gen Intel(R) Core(TM) i5-13420H, 9.9 GB, Linux 7.0.0-34-generic; compiler g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0; flags `-std=c++17 -O2 -Wall -Wextra`. The time is the average of 5 runs of the algorithm call only, in milliseconds. Every test completed.

| Test File | Input Type | Input Size | Expected Output | Actual Output | Algorithm Time (ms) | Status |
|---|---|---|---|---|---|---|
| gd_01.txt | Polynomial | degree 2, x^2 - 6x + 9 | x* = 3, f(x*) = 0 | x = 3.000000, f(x) = 0.000000, 70 iterations, converged | 0.000378 | Pass |
| gd_02.txt | Polynomial | degree 4, x^4 + 2x^2 | x* = 0, f(x*) = 0 | x = 0.000000, f(x) = 0.000000, 180 iterations, converged | 0.001482 | Pass |
| gd_03.txt | Polynomial | degree 6 | x* = 0, f(x*) = 0 | x = 0.000000, f(x) = 0.000000, 349 iterations, converged | 0.003908 | Pass |
| gd_04.txt | Polynomial | degree 8 | x* = 0, f(x*) = 0 | x = 0.000000, f(x) = 0.000000, 948 iterations, converged | 0.020936 | Pass |
| gd_05.txt | Polynomial | degree 10 | x* = 0, f(x*) = 0 | x = 0.000000, f(x) = 0.000000, 2364 iterations, converged | 0.040963 | Pass |

Inputs of 50,000 vertices and larger, and the largest matrices and point sets, are created with `tools/generate_tests.sh`; the measured times of all tests are also listed in `results/gradient_descent.md`.

## Complexity
Time O(iterations * degree). Space O(degree).

## References
- Stanford CS231n, Optimization: https://cs231n.github.io/optimization-1/
