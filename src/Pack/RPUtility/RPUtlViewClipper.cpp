#include <Pack/types_pack.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

// Declarations of data defined in this unit
extern "C" nw4r::math::VEC3 lbl_804A4770;
extern "C" const f32 lbl_804C1A38;
extern "C" const f32 lbl_804C1A3C;
extern "C" const f32 lbl_804C1A40;
extern "C" const f32 lbl_804C1A44;
extern "C" const f32 lbl_804C1A48;
extern "C" const f32 lbl_804C1A4C;

/**
 * @brief View clipper state machine (fields decoded from the retail code)
 */
struct UnkViewClipper {
    f32 m00;                 // at 0x00
    f32 m04;                 // at 0x04
    nw4r::math::VEC3 mPt0;    // at 0x08
    nw4r::math::VEC3 mPt1;    // at 0x14
    nw4r::math::VEC3 mPt2;    // at 0x20
    nw4r::math::VEC3 mPt3;    // at 0x2C
    nw4r::math::VEC3 mNormal; // at 0x38
    f32 m44;                 // at 0x44
    u32 mState;              // at 0x48
};

/**
 * @brief Advances the clipper state machine and tests the next plane
 *
 * @param pObj Clipper object
 * @param pVec Optional output direction
 * @param pDist Optional output distance
 * @return State result
 */
extern "C" u32 fn_801BE574(UnkViewClipper* pObj, nw4r::math::VEC3* pVec, f32* pDist) {
    f32 dist;
    u32 result;

    switch (pObj->mState) {
    case 0:
        pObj->mState++;
        dist = pObj->m00 + pObj->mNormal.z - pObj->m44;
        if (dist > lbl_804C1A38) {
            if (pVec != NULL) {
                pVec->y = lbl_804C1A38;
                pVec->x = lbl_804C1A38;
                pVec->z = lbl_804C1A3C;
            }
            result = 1;
            break;
        }
        dist = -pObj->m04 - pObj->mNormal.z - pObj->m44;
        if (dist > lbl_804C1A38) {
            if (pVec != NULL) {
                pVec->y = lbl_804C1A38;
                pVec->x = lbl_804C1A38;
                pVec->z = lbl_804C1A40;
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
        if (dist > lbl_804C1A38) {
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
        if (dist > lbl_804C1A38) {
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
        if (dist > lbl_804C1A38) {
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
        if (dist > lbl_804C1A38) {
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

/**
 * @brief Transforms the specified point and stores the extent radius
 */
extern "C" void fn_801BE7C0(void* pObj, Mtx pMtx, const Vec* pVec, f32 radius) {
    PSMTXMultVec(pMtx, pVec, (Vec*)((u8*)pObj + 0x38));
    *(f32*)((u8*)pObj + 0x44) = radius;
    *(u32*)((u8*)pObj + 0x48) = 0;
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
extern "C" void fn_801BE810(UnkViewClipper* pObj, f32 fov, f32 aspect, f32 angle,
                           f32 halfW, f32 halfH, f32 xScale, f32 yScale,
                           f32 depthScale, f32 zScale) {
    pObj->m00 = halfW;
    pObj->m04 = halfH;

    f32 tanFov =
        tan(lbl_804C1A44 * angle * lbl_804C1A4C * lbl_804C1A48);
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
 * @brief Initializes the basis vectors of the specified clipper
 */
extern "C" void fn_801BE9BC(void* pObj) {
    nw4r::math::VEC3* p = (nw4r::math::VEC3*)((u8*)pObj + 0x2C);
    nw4r::math::VEC3* pRows = (nw4r::math::VEC3*)((u8*)pObj + 0x08);

    *(f32*)((u8*)pObj + 0x0) = lbl_804C1A38;
    *(f32*)((u8*)pObj + 0x4) = lbl_804C1A38;

    do {
        *p = lbl_804A4770;
    } while (--p >= pRows);

    *(nw4r::math::VEC3*)((u8*)pObj + 0x38) = lbl_804A4770;
    *(f32*)((u8*)pObj + 0x44) = lbl_804C1A38;
    *(u32*)((u8*)pObj + 0x48) = 0;
}
