# csMath

Fonctions élémentaires sur les `csReal` et les `csComplex` de [csArithmetic](https://github.com/Phil467/csArithmetic), édition Opt-13. Les racines passent par la racine entière de Newton : les bits connus doublent à chaque pas, et chaque pas ne divise qu'une tranche du nombre. Les arguments sont en radians.

Les fonctions de calcul sont dans le namespace `CSMATH`. Les utilitaires sont dans `CSMATH::CSMUTILS`. Les corps sont dans l'en-tête et forcés en inline : inclure `csMath.h` suffit pour les appeler.

La précision est celle des réels, `realPrecision()`, plus le supplément porté par l'argument. Chaque thread a la sienne : `setRealPrecision` ne change que le thread appelant. Une division par zéro, une racine paire d'un négatif ou un logarithme d'un nombre non positif lève `CSARITHMETIC::csError`. Le même nombre, vu comme un complexe, suit la branche principale.

## Fonctions

Chaque fonction existe pour `csReal` et pour `csComplex`, sauf `pi`, `e` et `hypot` de deux complexes, qui renvoient un réel.

`sqrt`, `cbrt`, `root`, `sin`, `cos`, `tan`, `asin`, `acos`, `atan`, `atan2`, `exp`, `ln`, `log`, `log10`, `log2`, `pow`, `sinh`, `cosh`, `tanh`, `hypot`, `floor`, `ceil`, `pi`, `e`.

`log` est le logarithme naturel, comme `ln`.

## Contenu

| Chemin | Rôle |
|---|---|
| [csMath.h](csMath.h) | Déclarations et corps inline |
| [csMath.cpp](csMath.cpp) | Ancre quelques copies hors ligne dans la bibliothèque |
| [tests/csMathSmoke.cpp](tests/csMathSmoke.cpp) | Essai de fumée |
| [lib/linux/libcsMath.a](lib/linux/libcsMath.a) | Archive statique Linux x86_64, g++ |
| [lib/windows/libcsMath.a](lib/windows/libcsMath.a) | Archive statique MinGW UCRT64 |
| [lib/windows/csMath.dll](lib/windows/csMath.dll) | DLL Windows |
| [lib/windows/libcsMath.dll.a](lib/windows/libcsMath.dll.a) | Bibliothèque d'import de la DLL |
| [lib/android/arm64-v8a/libcsMath.a](lib/android/arm64-v8a/libcsMath.a) | Archive statique Android arm64, API 21, pour Cxxdroid |

Les archives sont petites. Le calcul est dans l'en-tête. L'archive garde une copie hors ligne de `sqrt`, `cbrt`, `root`, `sin`, `cos`, `exp`, `ln` et `pow`.

## Compilation

Il faut les en-têtes et la bibliothèque de csArithmetic Opt-13 (`csArithmetic.h`, `csArithmeticOpt13.h`). L'en-tête `csMath.h` se place à côté du source.

Pour l'archive statique, définir `CSARITHMETIC_STATIC` et `CSMATH_STATIC` avant les en-têtes.

```cpp
#define CSARITHMETIC_STATIC
#define CSMATH_STATIC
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

Un entier nu, comme dans `sqrt(2)`, est pris par `sqrt` de la bibliothèque C. Écrire `CSMATH::sqrt(csReal(2L))`. `csReal(0)` est ambigu : écrire `csReal(0L)`.

Linux, x86_64, g++ :

```text
g++ -std=c++17 -O2 -DNDEBUG -DCSARITHMETIC_STATIC -DCSMATH_STATIC -I. -I<csArithmeticOpt-13> essai.cpp lib/linux/libcsMath.a <csArithmeticOpt-13>/build/linux/libcsArithmeticOpt13.a
```

Windows, MinGW UCRT64, en statique :

```text
g++ -std=c++17 -O2 -DNDEBUG -DCSARITHMETIC_STATIC -DCSMATH_STATIC -I. -I<csArithmeticOpt-13> essai.cpp -L. -lcsMath -lcsArithmeticOpt13
```

Windows, avec la DLL : ne pas définir `CSARITHMETIC_STATIC`, lier `libcsMath.dll.a` et `libcsArithmetic.a`, et laisser `csMath.dll` et `csArithmetic.dll` à côté de l'exécutable.

Cxxdroid, les en-têtes et `libcsMath.a` à côté du source, avec l'archive d'arithmétique :

```text
-std=c++17 -DCSARITHMETIC_STATIC -DCSMATH_STATIC -I. -L. -lcsMath -lcsArithmetic
```

## Licence

Licence MIT, dans [LICENSE](LICENSE). Usage, copie, modification et redistribution sont permis, y compris dans un programme commercial. La notice de copyright et le texte de la licence restent joints aux copies. Les versions modifiées n'ont pas à être publiées.
