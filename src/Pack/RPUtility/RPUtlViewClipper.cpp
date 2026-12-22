#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlViewClipper.h>
#include <nw4r/math.h>

// Declarations of data defined in this unit
extern "C" nw4r::math::VEC3 lbl_804A4770;

/**
 * @brief Initializes the basis vectors of the specified clipper
 */
extern "C" void fn_801BE9BC(UnkViewClipper* pObj) {
    nw4r::math::VEC3* p = &pObj->mPt3;
    nw4r::math::VEC3* pRows = &pObj->mPt0;

    pObj->m00 = 0.0f;
    pObj->m04 = 0.0f;

    do {
        *p = lbl_804A4770;
    } while (--p >= pRows);

    pObj->mNormal = lbl_804A4770;
    pObj->m44 = 0.0f;
    pObj->mState = 0;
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
        tan(0.5f * angle * 0.7111111f * 0.024543693f);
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
 * @brief Transforms the specified point and stores the extent radius
 *
 * @param pObj Clipper object
 * @param pMtx Transformation matrix
 * @param pVec Point to transform
 * @param radius Extent radius
 */
extern "C" void fn_801BE7C0(UnkViewClipper* pObj, const nw4r::math::MTX34* pMtx,
                            const nw4r::math::VEC3* pVec, f32 radius) {
    nw4r::math::VEC3Transform(&pObj->mNormal, pMtx, pVec);
    pObj->m44 = radius;
    pObj->mState = 0;
}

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
