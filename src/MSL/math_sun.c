#include <math.h>

double scalbn(double x, int n) {
    int exponent;

    x = frexp(x, &exponent);
    exponent += n;
    return ldexp(x, exponent);
}
