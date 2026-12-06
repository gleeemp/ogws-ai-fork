#include <Pack/types_pack.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

/**
 * @brief Computes the angle between two 2D vectors
 *
 * @param pVecA First vector
 * @param pVecB Second vector
 * @return Angle in radians
 */
extern "C" f32 fn_802A3560(const nw4r::math::VEC2* pVecA,
                           const nw4r::math::VEC2* pVecB) {
    f32 dot = pVecA->x * pVecB->x + pVecA->y * pVecB->y;
    f32 cross = pVecA->x * pVecB->y - pVecA->y * pVecB->x;

    return nw4r::math::Atan2Rad(cross, dot);
}

/**
 * @brief Computes the angle between a 2D vector and the horizontal projection
 * of a 3D vector
 *
 * @param pVecA First vector
 * @param pVecB Second vector
 * @return Angle in radians
 */
extern "C" f32 fn_802A35A8(const nw4r::math::VEC2* pVecA, const Vec* pVecB) {
    f32 dot = pVecA->x * pVecB->x + pVecA->y * pVecB->z;

    return nw4r::math::Atan2Rad(pVecB->y, dot);
}

/**
 * @brief Rotates a 2D vector and optionally normalizes it
 *
 * @param pVec Vector to rotate
 * @param normalize Whether to normalize the result
 * @param rad Rotation angle in radians
 */
extern "C" void fn_802A35EC(nw4r::math::VEC2* pVec, s32 normalize, f32 rad) {
    f32 cos, sin;
    nw4r::math::VEC2 vec;

    vec.x = pVec->x;
    vec.y = pVec->y;

    nw4r::math::SinCosRad(&sin, &cos, rad);

    pVec->x = vec.x * cos - vec.y * sin;
    pVec->y = vec.x * sin + vec.y * cos;

    if (normalize != 0) {
        f32 lenSq = pVec->x * pVec->x + pVec->y * pVec->y;
        f32 mag = nw4r::math::FSqrt(lenSq);

        if (!(mag < 1.1754944e-38f)) {
            f32 k = 1.0f / mag;

            pVec->x *= k;
            pVec->y *= k;
        }
    }
}

/**
 * @brief Rotates a 2D vector into another one
 *
 * @param pIn Source vector
 * @param pOut Destination vector
 * @param rad Rotation angle in radians
 */
extern "C" void fn_802A36E0(const nw4r::math::VEC2* pIn,
                            nw4r::math::VEC2* pOut, f32 rad) {
    f32 sin, cos;

    nw4r::math::SinCosRad(&sin, &cos, rad);

    pOut->x = pIn->x * cos - pIn->y * sin;
    pOut->y = pIn->x * sin + pIn->y * cos;
}

/**
 * @brief Builds the direction of the specified angle
 *
 * @param pIn Source vector
 * @param pOut Destination vector
 * @param rad Rotation angle in radians
 */
extern "C" void fn_802A3758(const nw4r::math::VEC2* pIn, Vec* pOut, f32 rad) {
    f32 sin, cos;

    nw4r::math::SinCosRad(&sin, &cos, rad);

    pOut->x = pIn->x * cos;
    pOut->y = sin;
    pOut->z = pIn->y * cos;
}

/**
 * @brief Converts a 3D vector to a normalized 2D one
 *
 * @param pOut Destination vector
 * @param pIn Source vector
 */
extern "C" void fn_802A37C8(nw4r::math::VEC2* pOut, const Vec* pIn) {
    pOut->x = pIn->x;
    pOut->y = pIn->z;

    f32 mag = nw4r::math::VEC2Len(pOut);

    if (!(mag < 1.1754944e-38f)) {
        f32 k = 1.0f / mag;

        pOut->x *= k;
        pOut->y *= k;
    }
}

/**
 * @brief Computes the direction of a 2D vector
 *
 * @param pVec Vector
 * @return Angle in radians
 */
extern "C" f32 fn_802A3864(const nw4r::math::VEC2* pVec) {
    return nw4r::math::Atan2Rad(pVec->x, pVec->y);
}

/**
 * @brief Computes the sine and cosine of the specified angle
 *
 * @param pOut Destination vector (x = sine, y = cosine)
 * @param rad Angle in radians
 */
extern "C" void fn_802A3894(nw4r::math::VEC2* pOut, f32 rad) {
    f32 sin, cos;

    nw4r::math::SinCosRad(&sin, &cos, rad);

    pOut->x = sin;
    pOut->y = cos;
}

/**
 * @brief Normalizes the specified 2D vector
 *
 * @param pVec Vector to normalize
 * @return Length of the vector
 */
extern "C" f32 fn_802A38E0(nw4r::math::VEC2* pVec) {
    f32 lenSq = pVec->x * pVec->x + pVec->y * pVec->y;
    f32 mag = nw4r::math::FSqrt(lenSq);

    if (!(mag < 1.1754944e-38f)) {
        f32 k = 1.0f / mag;

        pVec->x *= k;
        pVec->y *= k;
    }

    return mag;
}

/**
 * @brief Computes the 2D direction between two 3D vectors
 *
 * @param pOut Destination vector
 * @param pVecA First vector
 * @param pVecB Second vector
 */
extern "C" void fn_802A3974(nw4r::math::VEC2* pOut, const Vec* pVecA,
                            const Vec* pVecB) {
    pOut->x = pVecB->x - pVecA->x;
    pOut->y = pVecB->z - pVecA->y;
}

/**
 * @brief Computes the 2D direction between two 3D vectors
 *
 * @param pOut Destination vector
 * @param pVecA First vector
 * @param pVecB Second vector
 */
extern "C" void fn_802A3998(nw4r::math::VEC2* pOut, const Vec* pVecA,
                            const Vec* pVecB) {
    pOut->x = pVecB->x - pVecA->x;
    pOut->y = pVecB->y - pVecA->z;
}

/**
 * @brief Computes the 2D direction between two 3D vectors
 *
 * @param pOut Destination vector
 * @param pVecA First vector
 * @param pVecB Second vector
 */
extern "C" void fn_802A39BC(nw4r::math::VEC2* pOut, const Vec* pVecA,
                            const Vec* pVecB) {
    pOut->x = pVecB->x - pVecA->x;
    pOut->y = pVecB->z - pVecA->z;
}

/**
 * @brief Converts a 3D vector to a 2D one
 *
 * @param pOut Destination vector
 * @param pIn Source vector
 */
extern "C" void fn_802A39E0(nw4r::math::VEC2* pOut, const Vec* pIn) {
    pOut->x = pIn->x;
    pOut->y = pIn->z;
}

//! Storage of the global math objects
extern f32 lbl_804BF8D8[2];
extern f32 lbl_804BF8E0[2];

//! Constants used to build the global math objects
extern const f32 lbl_804C42E8;
extern const f32 lbl_804C42F0;

//! Registration nodes of the global math objects
extern u8 lbl_804A8BA0[];
extern u8 lbl_804A8BAC[];

extern "C" void fn_8028F3E0(void* pObj, int freeFlag);
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pNode);

/**
 * @brief Initializes the global math objects
 */
extern "C" void fn_802A39F4() {
    lbl_804BF8D8[0] = lbl_804C42F0;
    lbl_804BF8D8[1] = lbl_804C42E8;
    __register_global_object(lbl_804BF8D8, (void*)fn_8028F3E0, lbl_804A8BA0);

    lbl_804BF8E0[0] = lbl_804C42E8;
    lbl_804BF8E0[1] = lbl_804C42F0;
    __register_global_object(lbl_804BF8E0, (void*)fn_8028F3E0, lbl_804A8BAC);
}
