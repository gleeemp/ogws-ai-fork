#include <Pack/types_pack.h>

#include <math.h>

#include <string.h>

#include <revolution/MTX.h>

#include <Pack/RPUtility/RPUtlSplineEval.h>

extern "C" UnkBig* fn_801C71F4(UnkBig* p, int arg);

/**
 * @brief Sets up the big state object with n spline points
 *
 * @param p Big state object
 * @param n Number of spline points
 * @return Big state object
 */
extern "C" UnkBig* fn_801C71F4(UnkBig* p, int n) {
    p->m190 = n;
    p->m194 = new UnkSplinePoint[n];
    memset(p->m194, 0, n * 0x30);

    f32 c;
    f32 b;
    f32 a;
    a = 0.5f;
    b = 10.0f;
    c = 3.3339f;
    p->m18C = 0;
    p->m1A0 = -1;
    p->m19C = -1;
    p->m198 = -1;
    p->m1A4 = a;
    p->m1A8 = a;
    p->m1AC = b;
    p->m1B0 = b;
    p->m1B4 = c;
    return p;
}
