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
