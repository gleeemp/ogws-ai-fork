#include <egg/gfxe.h>
#include <nw4r/math.h>

#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolVec2.h>

#include <Pack/RPUtility/RPUtlViewClipper.h>

using nw4r::math::VEC2;
using nw4r::math::VEC3;

// Extern Functions
extern "C" u32 fn_802B614C(UnkViewClipper* pObj, VEC3* pVec, f32* pDist);
extern "C" void fn_802B6398(UnkViewClipper* pObj, f32 fov, f32 aspect, f32 angle,
                            f32 halfW, f32 halfH, f32 xScale, f32 yScale,
                            f32 depthScale, f32 zScale);
extern "C" void fn_80296E30(void* pOut, const void* a, const void* b);
extern "C" f32 fn_8029605C(void* pOut, const void* pIn);
extern "C" void fn_802A39BC(VEC2* pOut, const VEC3* pVecA, const VEC3* pVecB);
extern "C" f32 fn_802A38E0(VEC2* pVec);

// Extern Data
extern "C" f32 lbl_804A89CC[];
extern RPGolVec2 lbl_804BF8D8;

// Extern Data
extern "C" VEC3 lbl_804A8BB8;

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
        if (0.0f == len) {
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
// TODO(fork): this function and fn_802B687C read 0.0f at lbl_804C48F0 while the five
// functions before them read it at lbl_804C48D0: a file holds a constant once, so this
// is two files and the border is 0x802B66C4 (docs/linking.md rule 5). Splitting there
// links and hashes, but gate.py books the two moved functions as regressed (papercut
// p482), so the unit stays NonMatching until that is fixed.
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
            if (0.0f == len) {
                v = lbl_804BF8D8;
            }
            radius -= len;
            if (pOutPoint != NULL) {
                f32 y, x, z;
                z = v.y;
                x = v.x;
                y = 0.0f;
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
 * @brief Initializes the basis vectors of the specified clipper
 *
 * @param pObj Clipper object
 */
extern "C" void fn_802B6658(UnkViewClipper* pObj) {
    VEC3* p = &pObj->mPt3;
    VEC3* pRows = &pObj->mPt0;

    pObj->m00 = 0.0f;
    pObj->m04 = 0.0f;

    do {
        *p = lbl_804A8BB8;
    } while (--p >= pRows);

    pObj->mNormal = lbl_804A8BB8;
    pObj->m44 = 0.0f;
    pObj->mState = 0;
}

/**
 * @brief Tests a sphere against the clipping planes
 *
 * @param pObj Clipper object
 * @param pMtx View matrix
 * @param pVec Center of the sphere
 * @param radius Radius of the sphere
 * @return Distance behind the first plane that rejects it, else zero
 */
extern "C" f32 fn_802B65D0(UnkViewClipper* pObj, const nw4r::math::MTX34* pMtx,
                           const VEC3* pVec, f32 radius) {
    PSMTXMultVec(*pMtx, *pVec, pObj->mNormal);
    pObj->m44 = radius;
    pObj->mState = 0;
    f32 out;
    s32 state;
    while ((state = fn_802B614C(pObj, NULL, &out)) != 0) {
        if (state == 3) {
            return out;
        }
    }
    return 0.0f;
}

/**
 * @brief Rebuilds the clipping planes from a camera's settings
 *
 * @param pObj Clipper object
 * @param pCamera Camera settings
 * @param scale Scale of all four side extents
 */
extern "C" void fn_802B6544(UnkViewClipper* pObj, const EGG::Frustum* pCamera,
                            f32 scale) {
    fn_802B6398(pObj, pCamera->GetWidth(), pCamera->GetHeight(),
                pCamera->GetFovy(), pCamera->GetNearZ(), pCamera->GetFarZ(),
                scale, scale, scale, scale);
}

/**
 * @brief Rebuilds the clipping basis vectors from a field of view
 *
 * @param pObj Clipper object
 * @param fov Horizontal field of view
 * @param aspect Aspect ratio
 * @param angle Vertical field of view
 * @param halfW Half width
 * @param halfH Half height
 * @param xScale Left extent scale
 * @param yScale Right extent scale
 * @param depthScale Top extent scale
 * @param zScale Bottom extent scale
 */
extern "C" void fn_802B6398(UnkViewClipper* pObj, f32 fov, f32 aspect, f32 angle,
                           f32 halfW, f32 halfH, f32 xScale, f32 yScale,
                           f32 depthScale, f32 zScale) {
    pObj->m00 = halfW;
    pObj->m04 = halfH;

    f32 halfAngle = 0.5f * angle;
    f32 tanFov = tan(halfAngle * 0.7111111f * 0.024543693f);
    f32 t = pObj->m00 * tanFov;

    f32 tx = t * fov / aspect;
    nw4r::math::VEC3 d(-tx * xScale, -t * zScale, -pObj->m00);
    nw4r::math::VEC3 c(-tx * xScale, t * depthScale, -pObj->m00);
    nw4r::math::VEC3 b(tx * yScale, t * depthScale, -pObj->m00);
    nw4r::math::VEC3 a(tx * yScale, -t * zScale, -pObj->m00);

    nw4r::math::VEC3Cross(&pObj->mPt0, &c, &d);
    nw4r::math::VEC3Cross(&pObj->mPt1, &b, &c);
    nw4r::math::VEC3Cross(&pObj->mPt2, &a, &b);
    nw4r::math::VEC3Cross(&pObj->mPt3, &d, &a);

    nw4r::math::VEC3Normalize(&pObj->mPt0, &pObj->mPt0);
    nw4r::math::VEC3Normalize(&pObj->mPt1, &pObj->mPt1);
    nw4r::math::VEC3Normalize(&pObj->mPt2, &pObj->mPt2);
    nw4r::math::VEC3Normalize(&pObj->mPt3, &pObj->mPt3);
}

/**
 * @brief Advances the clipper state machine and tests the next plane
 *
 * @param pObj Clipper object
 * @param pVec Optional output direction
 * @param pDist Optional output distance
 * @return State result
 */
extern "C" u32 fn_802B614C(UnkViewClipper* pObj, nw4r::math::VEC3* pVec, f32* pDist) {
    f32 dist;
    u32 result;

    switch (pObj->mState) {
    case 0:
        pObj->mState++;
        dist = pObj->m00 + pObj->mNormal.z - pObj->m44;
        if (dist > 0.0f) {
            if (pVec != NULL) {
                pVec->y = 0.0f;
                pVec->x = 0.0f;
                pVec->z = 1.0f;
            }
            result = 1;
            break;
        }
        dist = -pObj->m04 - pObj->mNormal.z - pObj->m44;
        if (dist > 0.0f) {
            if (pVec != NULL) {
                pVec->y = 0.0f;
                pVec->x = 0.0f;
                pVec->z = -1.0f;
            }
            result = 2;
            break;
        }
        // Fallthrough
    case 1:
        pObj->mState++;
        dist = pObj->mNormal.x * pObj->mPt0.x + pObj->mNormal.y * pObj->mPt0.y +
               pObj->mNormal.z * pObj->mPt0.z - pObj->m44;
        if (pVec != NULL) {
            pVec->x = pObj->mPt0.x;
            pVec->y = pObj->mPt0.y;
            pVec->z = pObj->mPt0.z;
        }
        if (dist > 0.0f) {
            result = 6;
            break;
        }
        dist = pObj->mNormal.x * pObj->mPt2.x + pObj->mNormal.y * pObj->mPt2.y +
               pObj->mNormal.z * pObj->mPt2.z - pObj->m44;
        if (pVec != NULL) {
            pVec->x = pObj->mPt2.x;
            pVec->y = pObj->mPt2.y;
            pVec->z = pObj->mPt2.z;
        }
        if (dist > 0.0f) {
            result = 5;
            break;
        }
        // Fallthrough
    case 2:
        pObj->mState++;
        dist = pObj->mNormal.x * pObj->mPt1.x + pObj->mNormal.y * pObj->mPt1.y +
               pObj->mNormal.z * pObj->mPt1.z - pObj->m44;
        if (pVec != NULL) {
            pVec->x = pObj->mPt1.x;
            pVec->y = pObj->mPt1.y;
            pVec->z = pObj->mPt1.z;
        }
        if (dist > 0.0f) {
            result = 3;
            break;
        }
        dist = pObj->mNormal.x * pObj->mPt3.x + pObj->mNormal.y * pObj->mPt3.y +
               pObj->mNormal.z * pObj->mPt3.z - pObj->m44;
        if (pVec != NULL) {
            pVec->x = pObj->mPt3.x;
            pVec->y = pObj->mPt3.y;
            pVec->z = pObj->mPt3.z;
        }
        if (dist > 0.0f) {
            result = 4;
            break;
        }
        // Fallthrough
    case 3:
        return 0;
    }

    if (pDist != NULL) {
        *pDist = dist;
    }
    return result;
}
