// Behaviour-equivalent tier: float absolute value; clears the sign bit and
// rounds the result to single precision.
#include <math.h>

float fabsf(float x) {
    return __fabs(x);
}
