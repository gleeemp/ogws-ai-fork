#include <Pack/types_pack.h>

/**
 * @brief Object operated on by the functions in this unit
 */
struct Unk80311DB8 {
    char pad0[0xC];
    void* mpArr[10]; // at 0xC
    char pad34[0x44 - 0x34];
    f32 m44; // at 0x44
};

/**
 * @brief Sub object held by the array of Unk80311DB8
 */
struct Unk80311DB8Sub {
    char pad0[0x54];
    f32 m54; // at 0x54
};

extern f32 lbl_804C5A90;
extern f32 lbl_804C5A98;
extern f32 lbl_804C5A9C;
extern f32 lbl_804C5AA0;
extern f32 lbl_804C5AA4;

/**
 * @brief Clamps a point to the box around a center
 */
extern "C" s32 fn_8031241C(void*, f32* pOut, f32* pIn, f32* pCenter) {
    f32 cx = pCenter[0];
    f32 cy = pCenter[1];
    f32 nx = -cx;
    f32 ny = -cy;
    f32 a = lbl_804C5A90 + nx;
    f32 s = lbl_804C5A98;
    f32 t = lbl_804C5A9C;
    f32 ym = cy - t;
    f32 xmin = s * pIn[0] + a;
    f32 b = lbl_804C5AA0 + ny;
    f32 w = lbl_804C5AA4;
    f32 x0 = pOut[0];
    f32 ymax = ym - s * pIn[1];
    f32 xmax = w * xmin;
    f32 ymin = s * pIn[1] + b;
    s32 res;

    if (x0 > xmax) {
        pOut[0] = xmax;
        res = 1;
    } else if (x0 < xmin) {
        pOut[0] = xmin;
        res = 1;
    } else {
        res = 0;
    }
    f32 y0 = pOut[1];
    if (y0 > ymax) {
        pOut[1] = ymax;
        return 1;
    }
    if (y0 < ymin) {
        pOut[1] = ymin;
        return 1;
    }
    return res;
}

/**
 * @brief Scales the object and its sub objects
 */
extern "C" void fn_80311DB8(Unk80311DB8* pObj, f32 scale) {
    pObj->m44 = scale;
    for (int i = 0; i < 10; i++) {
        ((Unk80311DB8Sub*)pObj->mpArr[i])->m54 = scale;
    }
}

/**
 * @brief Does nothing
 */
extern "C" void fn_803129C0() {}

