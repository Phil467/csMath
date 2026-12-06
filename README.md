# csMath

[![build](https://github.com/Phil467/csMath/actions/workflows/build.yml/badge.svg)](https://github.com/Phil467/csMath/actions/workflows/build.yml)

Elementary functions on every numeric type of [csArithmetic](https://github.com/Phil467/csArithmetic), edition Opt-15: integer, rational, real, complex and rational complex.

```cpp
sqrt(csReal(2L))
```

Real roots use the integer Newton iteration: known bits double at each step, and each step divides only a slice of the number. Arguments are in radians. The function bodies stay in the header and are forced inline. `csMath.cpp` only anchors an out-of-line copy of `sqrt`, `cbrt`, `root`, `sin`, `cos`, `exp`, `ln` and `pow`.

Calculations are in the namespace `CSMATH`. Utilities are in `CSMATH::CSMUTILS`. Precision is the real precision, `realPrecision()`, plus any extra digits carried by the argument. Each thread has its own: `setRealPrecision` changes only the calling thread. Division by zero, an even root of a negative, or a logarithm of a non-positive real raises `CSARITHMETIC::csError`. The same number, read as a complex, follows the principal branch.

The header does not include `<iostream>` and does not import `namespace std`.

## Example

[`examples/sqrt2.cpp`](examples/sqrt2.cpp)

```cpp
#ifndef CSARITHMETIC_STATIC
#define CSARITHMETIC_STATIC
#endif
#ifndef CSMATH_STATIC
#define CSMATH_STATIC
#endif
#include "csMath.h"

using namespace CSARITHMETIC;
using namespace CSMATH;

int main()
{
    setRealPrecision(30);
    csReal r = sqrt(csReal(2L));
    r.print("sqrt(2) = ");
}
```

A bare integer, as in `sqrt(2)`, is taken by the C library `sqrt`. Write `CSMATH::sqrt(csReal(2L))`. `csReal(0)` is ambiguous: write `csReal(0L)`.

## Functions

Each function accepts an integer, a rational, a real, a complex and a rational complex. `pi` and `e` return a real. `hypot` returns a real. The square root, the cube root and the n-th root of an integer use the integer root and return an integer. A negative order on that integer root is a domain error; cast the integer to a real for the reciprocal root. An integer power uses the integer or the rational product and returns a rational. The other functions convert to a real or a complex and return that type. The values convert to one another, so `sqrt((csReal)n)` is the real square root of an integer.

`sqrt`, `cbrt`, `root`, `sin`, `cos`, `tan`, `asin`, `acos`, `atan`, `atan2`, `exp`, `ln`, `log`, `log10`, `log2`, `pow`, `sinh`, `cosh`, `tanh`, `hypot`, `floor`, `ceil`, `pi`, `e`.

`log` is the natural logarithm, as `ln`.

## Build

CMake, from the repository root. `CSARITHMETIC_DIR` is the Opt-15 directory of csArithmetic (`opt/csArithmeticOpt-15`). When the two repositories are cloned side by side, the default path is that directory.

```text
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/sqrt2
```

The prebuilt archives are static libraries. `CSARITHMETIC_STATIC` and `CSMATH_STATIC` are defined in the example before the header.

Linux, x86_64, g++:

```text
g++ -std=c++17 -O2 -DNDEBUG -mavx2 -mfma -I. -I../csArithmetic/opt/csArithmeticOpt-15 examples/sqrt2.cpp lib/linux/libcsMath.a ../csArithmetic/opt/csArithmeticOpt-15/build/linux/libcsArithmeticOpt15.a
```

Windows, MinGW UCRT64, with `lib/windows/libcsMath.a` and `build/windows/libcsArithmeticOpt15.a`.

Windows, with the csMath DLL: do not define `CSMATH_STATIC`, link `lib/windows/libcsMath.dll.a` and `build/windows/libcsArithmeticOpt15.a`, and keep `csMath.dll` next to the executable. The arithmetic archive is static, so `CSARITHMETIC_STATIC` stays defined.

Android arm64, API 21, with the headers and `lib/android/arm64-v8a/libcsMath.a` next to the source, and the arithmetic archive:

```text
-std=c++17 -DCSARITHMETIC_STATIC -DCSMATH_STATIC -I. -L. -lcsMath -lcsArithmeticOpt15
```

To rebuild the csMath archive from this directory:

```text
g++ -std=c++17 -O2 -DNDEBUG -DCS_STATIC_LIB -DCSARITHMETIC_STATIC -DCSMATH_STATIC -I. -I<csArithmeticOpt-15> -c csMath.cpp -o csMath.o
ar rcs libcsMath.a csMath.o
```

## Layout

| Path | What it is |
|---|---|
| [csMath.h](csMath.h) | Declarations and inline bodies |
| [csMath.cpp](csMath.cpp) | Out-of-line anchors in the archive |
| [examples/sqrt2.cpp](examples/sqrt2.cpp) | The example above |
| [tests/csMathSmoke.cpp](tests/csMathSmoke.cpp) | Smoke test |
| [CMakeLists.txt](CMakeLists.txt) | Both libraries and the two programs |
| [lib/linux/libcsMath.a](lib/linux/libcsMath.a) | Static archive, Linux x86_64, g++ |
| [lib/windows/libcsMath.a](lib/windows/libcsMath.a) | Static archive, MinGW UCRT64 |
| [lib/windows/csMath.dll](lib/windows/csMath.dll) | Windows DLL |
| [lib/windows/libcsMath.dll.a](lib/windows/libcsMath.dll.a) | Import library for the DLL |
| [lib/android/arm64-v8a/libcsMath.a](lib/android/arm64-v8a/libcsMath.a) | Static archive, Android arm64, API 21 |

## License

[MIT](LICENSE). Copyright Philippe Levang Azeufack.

A program that uses the library may stay closed. Keep this copyright notice and the MIT text with the library.

## À propos

Fonctions élémentaires sur tous les types numériques de csArithmetic : entier, rationnel, réel, complexe et complexe rationnel. Les corps restent dans l'en-tête. La racine d'un entier est la racine entière. Les autres fonctions passent par un réel ou un complexe. La précision et les erreurs sont celles de l'arithmétique : une précision par thread, et `CSARITHMETIC::csError` pour une division par zéro ou une valeur hors domaine.
