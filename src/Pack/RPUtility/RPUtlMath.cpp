// This unit holds the shared copy of the destructor
#define RP_UTL_VEC3_DEFINE_OUT_OF_LINE

#include <Pack/RPUtility.h>
#include <Pack/RPUtility/RPUtlVec3.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

extern "C" int rand(void);

// Static data of RPUtlRandom, referenced by the helpers below
extern "C" u32 sRandom__11RPUtlRandom;
extern "C" const u32 MULT__11RPUtlRandom;
extern "C" const u32 RANDF_MAX__11RPUtlRandom;
extern "C" const u32 RANDF_SHIFT__11RPUtlRandom;

/**
 * @brief Destructor
 */
RPUtlVec3::~RPUtlVec3() {}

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
    f32 z = pMtx->m[2][idx];
    f32 y = pMtx->m[1][idx];
    f32 x = pMtx->m[0][idx];
    pOut->x = x;
    pOut->y = y;
    pOut->z = z;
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
 * @brief Clamps one axis of a vector against a limit
 *
 * @param pVec Vector, updated in place
 * @param axis Axis index
 * @param mode Comparison mode (positive: greater than, else less than)
 * @param limit Limit
 * @return Whether the vector changed
 */
extern "C" int fn_801BEC64(nw4r::math::VEC3* pVec, s32 axis, s32 mode,
                          f32 limit) {
    nw4r::math::VEC3 v;
    v.x = pVec->x;
    v.y = pVec->y;
    v.z = pVec->z;

    f32 value = ((f32*)&v)[axis];
    int changed = 0;

    if (mode > 0) {
        if (value > limit) {
            changed = 1;
        }
    } else {
        if (value < limit) {
            changed = 1;
        }
    }

    if (changed) {
        ((f32*)&v)[axis] = 0.0f;

        nw4r::math::VEC3 w;
        w.x = v.x;
        w.y = v.y;
        w.z = v.z;
        if (w.x != 0.0f || w.y != 0.0f || w.z != 0.0f) {
            PSVECNormalize((Vec*)&w, (Vec*)&w);
        }

        f32 scale = nw4r::math::FSqrt(1.0f - limit * limit);

        v.x = w.x * scale;
        v.y = w.y * scale;
        v.z = w.z * scale;
        ((f32*)&v)[axis] = limit;

        pVec->x = v.x;
        pVec->y = v.y;
        pVec->z = v.z;
    }

    return changed;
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
 * @brief Intersects the line through two points with a plane
 *
 * @param pOut Intersection point
 * @param pA Point on the plane
 * @param pNormal Plane normal
 * @param pB Line start point
 * @param pC Line end point
 * @return Whether the intersection lies on the segment
 */
extern "C" int fn_801BF1F0(nw4r::math::VEC3* pOut,
                          const nw4r::math::VEC3* pA,
                          const nw4r::math::VEC3* pNormal,
                          const nw4r::math::VEC3* pB,
                          const nw4r::math::VEC3* pC) {
    nw4r::math::VEC3 dir;
    fn_801BF1CC(&dir, pC, pB);

    f32 denom = nw4r::math::VEC3Dot(&dir, pNormal);
    if (denom == 0.0f) {
        return 0;
    }

    nw4r::math::VEC3 toPlane;
    fn_801BF1CC(&toPlane, pA, pB);

    f32 t = nw4r::math::VEC3Dot(pNormal, &toPlane) / denom;
    if (t < 0.0f || 1.0f < t) {
        return 0;
    }

    nw4r::math::VEC3 offset;
    fn_801BF32C(&offset, &dir, t);

    nw4r::math::VEC3 point;
    fn_801BF308(&point, pB, &offset);

    pOut->x = point.x;
    pOut->y = point.y;
    pOut->z = point.z;

    return 1;
}

/**
 * @brief Projects a vector onto another vector
 *
 * @param pA Vector to project
 * @param pB Vector to project onto
 * @param pOut Output vector
 */
extern "C" f32 fn_801BF354(const nw4r::math::VEC3* pA,
                          const nw4r::math::VEC3* pB,
                          nw4r::math::VEC3* pOut) {
    f32 t = nw4r::math::VEC3Dot(pA, pB) / nw4r::math::VEC3LenSq(pB);

    nw4r::math::VEC3 tmp;
    fn_801BF32C(&tmp, pB, t);

    pOut->x = tmp.x;
    pOut->y = tmp.y;
    pOut->z = tmp.z;

    return t;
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
    f32 t = nw4r::math::VEC3Dot(pA, pB) / nw4r::math::VEC3LenSq(pB);

    fn_801BF32C(pOut, pB, t);
}

/**
 * @brief Orthonormalizes the interpolated basis of two 3x4 matrices
 */
// TODO(fork): 53% scheduling: retail has the 12 interpolated elements fully
// unrolled, each load/fmadds/store kept together; the 4-column loop here
// unrolls only x2, so the frame and register use match but the body does not.
extern "C" void fn_801BEDCC(nw4r::math::MTX34* pOut,
                           const nw4r::math::MTX34* pA,
                           const nw4r::math::MTX34* pB, f32 t, s32 x, s32 y,
                           s32 z) {

    f32 f[12];
    nw4r::math::VEC3* pX = (nw4r::math::VEC3*)&f[x * 3];
    nw4r::math::VEC3* pY = (nw4r::math::VEC3*)&f[y * 3];
    nw4r::math::VEC3* pZ = (nw4r::math::VEC3*)&f[z * 3];

    for (int c = 0; c < 4; c++) {
        f[c * 3 + 0] = t * (pB->m[0][c] - pA->m[0][c]) + pA->m[0][c];
        f[c * 3 + 1] = t * (pB->m[1][c] - pA->m[1][c]) + pA->m[1][c];
        f[c * 3 + 2] = t * (pB->m[2][c] - pA->m[2][c]) + pA->m[2][c];
    }

    PSVECCrossProduct((Vec*)pX, (Vec*)pY, (Vec*)pZ);
    PSVECCrossProduct((Vec*)pY, (Vec*)pZ, (Vec*)pX);
    PSVECNormalize((Vec*)pX, (Vec*)pX);
    PSVECNormalize((Vec*)pY, (Vec*)pY);
    PSVECNormalize((Vec*)pZ, (Vec*)pZ);

    pOut->m[0][0] = f[0];
    pOut->m[1][0] = f[1];
    pOut->m[2][0] = f[2];
    pOut->m[0][1] = f[3];
    pOut->m[1][1] = f[4];
    pOut->m[2][1] = f[5];
    pOut->m[0][2] = f[6];
    pOut->m[1][2] = f[7];
    pOut->m[2][2] = f[8];
    pOut->m[0][3] = f[9];
    pOut->m[1][3] = f[10];
    pOut->m[2][3] = f[11];
}

/**
 * @brief Interpolates two 3x4 matrices
 *
 * @param pOut Output matrix
 * @param pA Matrix A
 * @param pB Matrix B
 * @param t Interpolation factor
 */
extern "C" void fn_801BEFC4(Mtx pOut, Mtx pA, Mtx pB, f32 t) {
    Quaternion quatOut;
    Quaternion quatA;
    Quaternion quatB;

    C_QUATMtx(&quatA, pA);
    C_QUATMtx(&quatB, pB);
    C_QUATSlerp(&quatA, &quatB, &quatOut, t);
    PSMTXQuat(pOut, &quatOut);

    pOut[0][3] = t * (pB[0][3] - pA[0][3]) + pA[0][3];
    pOut[1][3] = t * (pB[1][3] - pA[1][3]) + pA[1][3];
    pOut[2][3] = t * (pB[2][3] - pA[2][3]) + pA[2][3];
}

/**
 * @brief Tests the distance from a point to the line through two points
 *
 * @param pA Line start
 * @param pB Line end
 * @param pC Point
 * @param pOutDist Distance from the point to the line
 * @param radius Distance limit
 * @return Whether the point lies within the limit
 */
// TODO(fork): 88% registers: the VEC3Dot/VEC3LenSq inline temporaries take
// f5/f3/f1/f4 in this build against retail's f6/f4/f2/f5, then f1 (0.0f) is
// reloaded instead of staying live across the block.
extern "C" int fn_801BF424(const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB,
                           const nw4r::math::VEC3* pC, f32* pOutDist,
                           f32 radius) {
    nw4r::math::VEC3 ac;
    fn_801BF1CC(&ac, pC, pA);

    nw4r::math::VEC3 ab;
    fn_801BF1CC(&ab, pB, pA);

    nw4r::math::VEC3 diff;
    nw4r::math::VEC3 proj;

    f32 t = 0.0f;
    bool shortDir = ab.LenSq() <= NW4R_MATH_FLT_EPSILON;
    if (!shortDir) {
        f32 lenSq = nw4r::math::VEC3LenSq(&ab);
        t = nw4r::math::VEC3Dot(&ac, &ab) / lenSq;
        if (t > 1.0f) {
            t = 1.0f;
        } else if (t < 0.0f) {
            t = 0.0f;
        }
    }

    fn_801BF32C(&proj, &ab, t);
    fn_801BF1CC(&diff, &proj, &ac);

    f32 mag = PSVECMag((Vec*)&diff);
    *pOutDist = mag;
    if (mag > radius) {
        return 0;
    }
    return 1;
}
