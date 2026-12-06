#include <nw4r/math.h>

#include <Pack/types_pack.h>

using nw4r::math::VEC2;
using nw4r::math::VEC3;

// Extern Functions
extern "C" s32 fn_802B614C(u8* pObj, u32 arg, f32* pOut);
extern "C" void fn_802B6398(u8* pObj, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f,
                            f32 g, f32 h);
extern "C" void fn_80296E30(void* pOut, const void* a, const void* b);
extern "C" f32 fn_8029605C(void* pOut, const void* pIn);
extern "C" void fn_802A39BC(VEC2* pOut, const VEC3* pVecA, const VEC3* pVecB);
extern "C" f32 fn_802A38E0(VEC2* pVec);

// Extern Data
extern "C" f32 lbl_804C48F0;
extern "C" f32 lbl_804A89CC[];
extern "C" f32 lbl_804BF8D8[2];

// Extern Data
extern "C" f32 lbl_804C48D0;
extern "C" f32 lbl_804C48E8;
extern "C" f32 lbl_804A8BB8[];

/**
 * @brief Tests whether a point lies within a radius and returns the closest point
 *
 * @param a First point
 * @param b Second point
 * @param pOutPoint Closest point output (optional)
 * @param pOutDist Remaining distance output (optional)
 * @param f1 First radius part
 * @param f2 Second radius part
 * @return Whether the points are within the radius
 */
extern "C" BOOL fn_802B687C(const void* a, const void* b, VEC3* pOutPoint,
                            f32* pOutDist, f32 f1, f32 f2) {
    f32 radius = f1 + f2;
    VEC3 v;
    fn_80296E30(&v, a, b);

    if (nw4r::math::VEC3LenSq(&v) > radius * radius) {
        return FALSE;
    }

    if (pOutPoint != NULL || pOutDist != NULL) {
        f32 len = fn_8029605C(&v, &v);
        if (lbl_804C48F0 == len) {
            v = *(VEC3*)lbl_804A89CC;
        }
        radius -= len;
        if (pOutPoint != NULL) {
            *pOutPoint = v;
        }
        if (pOutDist != NULL) {
            *pOutDist = radius;
        }
    }
    return TRUE;
}

/**
 * @brief Tests whether a point lies within a vertical cylinder
 *
 * @param a First point
 * @param b Second point
 * @param f1 First radius part
 * @param f2 Second radius part
 * @param f3 Half the cylinder height
 * @param pOutPoint Closest point output (optional)
 * @param pOutDist Remaining distance output (optional)
 * @return Whether the points are within the cylinder
 */
extern "C" BOOL fn_802B66C4(const void* a, const void* b, f32 f1, f32 f2, f32 f3,
                            VEC3* pOutPoint, f32* pOutDist) {
    f32 radius = f1 + f2;
    VEC2 v;
    fn_802A39BC(&v, (const VEC3*)b, (const VEC3*)a);

    if (v.x * v.x + v.y * v.y > radius * radius) {
        return FALSE;
    }

    f32 dist = *(f32*)((const u8*)a + 4) - *(f32*)((const u8*)b + 4);

    BOOL inHeight = dist * dist < f3 * f3;
    if (inHeight) {
        if (pOutPoint != NULL || pOutDist != NULL) {
            f32 len = fn_802A38E0(&v);
            if (lbl_804C48F0 == len) {
                v = *(VEC2*)lbl_804BF8D8;
            }
            radius -= len;
            if (pOutPoint != NULL) {
                f32 y, x, z;
                z = v.y;
                x = v.x;
                y = lbl_804C48F0;
                pOutPoint->x = x;
                pOutPoint->y = y;
                pOutPoint->z = z;
            }
            if (pOutDist != NULL) {
                *pOutDist = radius;
            }
        }
        return TRUE;
    }

    VEC3 w = *(const VEC3*)b;
    if (dist > f3) {
        w.y += f3;
    } else {
        w.y -= f3;
    }

    return fn_802B687C(a, &w, pOutPoint, pOutDist, f1, f2);
}

/**
 * @brief Converts the vector's short fields and forwards them to the handler
 *
 * @param pObj Object
 * @param pVec Vector
 * @param f Value forwarded three times
 */
extern "C" void fn_802B6544(u8* pObj, u8* pVec, f32 f) {
    u16 b = (u16)*(f32*)(pVec + 0x0C);
    u16 a = (u16)*(f32*)(pVec + 0x08);
    fn_802B6398(pObj, (f32)b, (f32)a, *(f32*)(pVec + 0x10),
                *(f32*)(pVec + 0x18), *(f32*)(pVec + 0x1C), f, f, f);
}

/**
 * @brief Transforms a point and runs the object's state machine until it settles
 *
 * @param pObj Object
 * @param pMtx Matrix
 * @param pVec Vector
 * @param f Value stored at 0x44
 * @return Result value
 */
extern "C" f32 fn_802B65D0(u8* pObj, const void* pMtx, const void* pVec, f32 f) {
    PSMTXMultVec((const f32(*)[4])pMtx, (const Vec*)pVec,
                 (Vec*)(pObj + 0x38));
    *(f32*)(pObj + 0x44) = f;
    *(u32*)(pObj + 0x48) = 0;
    f32 out;
    s32 state;
    while ((state = fn_802B614C(pObj, 0, &out)) != 0) {
        if (state == 3) {
            return out;
        }
    }
    return lbl_804C48D0;
}

/**
 * @brief Initializes the object's vectors
 *
 * @param pObj Object
 */
extern "C" void fn_802B6658(u8* pObj) {
    *(f32*)(pObj + 0x0) = 0.0f;
    *(f32*)(pObj + 0x4) = 0.0f;
    VEC3* pSrc = (VEC3*)lbl_804A8BB8;
    VEC3* pVec = (VEC3*)(pObj + 0x2C);
    do {
        *pVec = *pSrc;
        pVec--;
    } while ((u8*)pVec >= pObj + 8);
    *(VEC3*)(pObj + 0x38) = *pSrc;
    *(f32*)(pObj + 0x44) = 0.0f;
    *(u32*)(pObj + 0x48) = 0;
}
