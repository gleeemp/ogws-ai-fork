#include <Pack/RPUtility.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

extern "C" void __dl__FPv(void* pMem);
extern "C" int rand(void);

// Static data of RPUtlRandom, referenced by the helpers below
extern "C" u32 sRandom__11RPUtlRandom;
extern "C" const u32 MULT__11RPUtlRandom;
extern "C" const u32 RANDF_MAX__11RPUtlRandom;
extern "C" const u32 RANDF_SHIFT__11RPUtlRandom;

/**
 * @brief Deletes an object if the delete flag is set
 *
 * @param pMem Object memory
 * @param flags Delete flags
 * @return Object memory
 */
extern "C" void* fn_801BEA7C(void* pMem, int flags) {
    if (pMem != NULL && flags > 0) {
        __dl__FPv(pMem);
    }

    return pMem;
}

/**
 * @brief Inverts a 3x4 matrix
 *
 * @param pOut Output matrix
 * @param pIn Input matrix
 * @return Whether the matrix could be inverted
 */
extern "C" u32 fn_801BEABC(Mtx pOut, const Mtx pIn) {
    return PSMTXInverse(pIn, pOut) != 0;
}

/**
 * @brief Builds a rotation matrix around an axis
 *
 * @param pMtx Output matrix
 * @param pAxis Rotation axis
 * @param rad Rotation angle (radians)
 */
extern "C" void fn_801BEAF4(nw4r::math::MTX34* pMtx,
                           const nw4r::math::VEC3* pAxis, f32 rad) {
    nw4r::math::MTX34RotAxisRad(pMtx, pAxis, rad);
}

/**
 * @brief Builds a rotation matrix around the XYZ axes
 *
 * @param pMtx Output matrix
 * @param rx Rotation around X (radians)
 * @param ry Rotation around Y (radians)
 * @param rz Rotation around Z (radians)
 */
extern "C" void fn_801BEB00(nw4r::math::MTX34* pMtx, f32 rx, f32 ry, f32 rz) {
    nw4r::math::MTX34RotXYZRad(pMtx, rx, ry, rz);
}

/**
 * @brief Converts a quaternion to a 3x4 matrix
 *
 * @param pMtx Output matrix
 * @param pQuat Input quaternion
 */
extern "C" void fn_801BEB14(Mtx pMtx, const Quaternion* pQuat) {
    PSMTXQuat(pMtx, pQuat);
}

/**
 * @brief Resets a 3x4 matrix to the identity
 *
 * @param pMtx Matrix
 */
extern "C" void fn_801BEB18(Mtx pMtx) {
    PSMTXIdentity(pMtx);
}

/**
 * @brief Generates a random floating point value in [0, max)
 *
 * @param max Upper bound
 */
extern "C" f32 fn_801BEB1C(f32 max) {
    sRandom__11RPUtlRandom =
        sRandom__11RPUtlRandom * MULT__11RPUtlRandom + 1;

    u16 rnd = static_cast<u16>(RANDF_MAX__11RPUtlRandom &
                              (sRandom__11RPUtlRandom >>
                               RANDF_SHIFT__11RPUtlRandom));
    s32 r = rand();
    s32 val = r * rnd % 32768;

    return max * (static_cast<f32>(val) / 32767.0f);
}

/**
 * @brief Generates a random unsigned integer in [0, max)
 *
 * @param max Upper bound
 */
extern "C" u32 fn_801BEBC0(u32 max) {
    sRandom__11RPUtlRandom =
        sRandom__11RPUtlRandom * MULT__11RPUtlRandom + 1;

    u16 rnd = static_cast<u16>(RANDF_MAX__11RPUtlRandom &
                              (sRandom__11RPUtlRandom >>
                               RANDF_SHIFT__11RPUtlRandom));
    s32 r = rand();

    return r * rnd % static_cast<s32>(max);
}

/**
 * @brief Gets one column of a 3x4 matrix as a vector
 *
 * @param pOut Output vector
 * @param pMtx Input matrix
 * @param idx Column index
 */
extern "C" void fn_801BEC2C(nw4r::math::VEC3* pOut,
                           const nw4r::math::MTX34* pMtx, s32 idx) {
    pOut->x = pMtx->m[0][idx];
    pOut->y = pMtx->m[1][idx];
    pOut->z = pMtx->m[2][idx];
}

/**
 * @brief Transforms a vector by a 3x4 matrix
 *
 * @param pOut Output vector
 * @param pMtx Matrix
 * @param pVec Input vector
 */
extern "C" void fn_801BEC50(nw4r::math::VEC3* pOut, const Mtx pMtx,
                           const nw4r::math::VEC3* pVec) {
    PSMTXMultVec(pMtx, *pVec, *pOut);
}

/**
 * @brief Builds a quaternion from two vectors
 *
 * @param pOut Output quaternion
 * @param pA Vector A
 * @param pB Vector B
 */
extern "C" void fn_801BF088(nw4r::math::QUAT* pOut,
                           const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB) {
    nw4r::math::VEC3 a;
    a.x = pA->x;
    a.y = pA->y;
    a.z = pA->z;

    nw4r::math::VEC3 b;
    b.x = pB->x;
    b.y = pB->y;
    b.z = pB->z;

    nw4r::math::VEC3Normalize(&a, &a);
    nw4r::math::VEC3Normalize(&b, &b);

    nw4r::math::VEC3 cross;
    nw4r::math::VEC3Cross(&cross, &a, &b);

    f32 dot = nw4r::math::VEC3Dot(&a, &b);
    if (dot <= -1.0f) {
        cross.z = 0.0f;
        cross.y = 0.0f;
        cross.x = 0.0f;
        dot = 1.0f;
    }

    f32 len = nw4r::math::FSqrt(2.0f * (1.0f + dot));

    pOut->w = 0.5f * len;
    f32 scale = 1.0f / len;
    pOut->x = cross.x * scale;
    pOut->y = cross.y * scale;
    pOut->z = cross.z * scale;
}

/**
 * @brief Subtracts two vectors
 *
 * @param pOut Output vector
 * @param pA Vector A
 * @param pB Vector B
 */
extern "C" void fn_801BF1CC(nw4r::math::VEC3* pOut,
                           const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB) {
    nw4r::math::VEC3Sub(pOut, pA, pB);
}

/**
 * @brief Adds two vectors
 *
 * @param pOut Output vector
 * @param pA Vector A
 * @param pB Vector B
 */
extern "C" void fn_801BF308(nw4r::math::VEC3* pOut,
                           const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB) {
    nw4r::math::VEC3Add(pOut, pA, pB);
}

/**
 * @brief Scales a vector
 *
 * @param pOut Output vector
 * @param pIn Input vector
 * @param scale Scale factor
 */
extern "C" void fn_801BF32C(nw4r::math::VEC3* pOut,
                           const nw4r::math::VEC3* pIn, f32 scale) {
    f32 z = pIn->z * scale;
    f32 y = pIn->y * scale;
    f32 x = pIn->x * scale;

    pOut->z = z;
    pOut->x = x;
    pOut->y = y;
}

/**
 * @brief Projects a vector onto another vector
 *
 * @param pA Vector to project
 * @param pB Vector to project onto
 * @param pOut Output vector
 */
extern "C" void fn_801BF354(const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB,
                           nw4r::math::VEC3* pOut) {
    f32 t = (pA->x * pB->x + pA->y * pB->y + pA->z * pB->z) /
            (pB->x * pB->x + pB->y * pB->y + pB->z * pB->z);

    nw4r::math::VEC3 tmp;
    fn_801BF32C(&tmp, pB, t);

    pOut->x = tmp.x;
    pOut->y = tmp.y;
    pOut->z = tmp.z;
}

/**
 * @brief Projects a vector onto another vector (scaled vector result)
 *
 * @param pOut Output vector
 * @param pA Vector to project
 * @param pB Vector to project onto
 */
extern "C" void fn_801BF3E8(nw4r::math::VEC3* pOut,
                           const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB) {
    f32 t = (pA->x * pB->x + pA->y * pB->y + pA->z * pB->z) /
            (pB->x * pB->x + pB->y * pB->y + pB->z * pB->z);

    fn_801BF32C(pOut, pB, t);
}

/**
 * @brief Interpolates two 3x4 matrices
 *
 * @param pOut Output matrix
 * @param pA Matrix A
 * @param pB Matrix B
 * @param t Interpolation factor
 */
extern "C" void fn_801BEFC4(nw4r::math::MTX34* pOut,
                           const nw4r::math::MTX34* pA,
                           const nw4r::math::MTX34* pB, f32 t) {
    Quaternion quatA;
    Quaternion quatB;
    Quaternion quatOut;

    C_QUATMtx(&quatA, *reinterpret_cast<const Mtx*>(pA));
    C_QUATMtx(&quatB, *reinterpret_cast<const Mtx*>(pB));
    C_QUATSlerp(&quatA, &quatB, &quatOut, t);
    PSMTXQuat(*reinterpret_cast<Mtx*>(pOut), &quatOut);

    pOut->m[0][3] = t * (pB->m[0][3] - pA->m[0][3]) + pA->m[0][3];
    pOut->m[1][3] = t * (pB->m[1][3] - pA->m[1][3]) + pA->m[1][3];
    pOut->m[2][3] = t * (pB->m[2][3] - pA->m[2][3]) + pA->m[2][3];
}
