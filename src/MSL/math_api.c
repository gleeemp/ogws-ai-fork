#include <internal/fdlibm.h>
#include <math.h>

int __signbitd(double x) {
    u32 hi = ((u32*)&x)[0];

    return hi & 0x80000000;
}

int __fpclassifyd(double x) {
    switch (__HI(x) & 0x7FF00000) {
    case 0x7FF00000:
        if ((__HI(x) & 0xFFFFF) != 0 || __LO(x) != 0) {
            return FP_NAN;
        }

        return FP_INFINITE;

    case 0:
        if ((__HI(x) & 0xFFFFF) != 0 || __LO(x) != 0) {
            return FP_SUBNORMAL;
        }

        return FP_ZERO;
    }

    return FP_NORMAL;
}
