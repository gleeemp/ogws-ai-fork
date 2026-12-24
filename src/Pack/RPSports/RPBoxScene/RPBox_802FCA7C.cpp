#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>

#include <Pack/RPSports/RPBoxScene/RPBoxCurve.h>

#include <Pack/RPSports/RPBoxScene/RPBox_802CF94C.h>

#include <nw4r/math/math_types.h>

#include <Pack/RPKernel/RPSysEffectBase.h>

#include <Pack/RPGraphics/RPGrpModel.h>

#include <Pack/RPGraphics/RPGrpModelAnm.h>

#include <Pack/RPGraphics/RPGrpModelResManager.h>

#include <egg/gfx.h>

#include <nw4r/g3d.h>

#include <Pack/RPUtility/RPUtlDohMath.h>

#include <Pack/RPUtility/RPUtlRandom.h>

#include <revolution/MTX.h>

#include <Pack/RPGraphics/RPGrpModelManager.h>

#include <Pack/RPGraphics/RPGrpShadowTexture.h>

#include <Pack/RPGraphics/RPGrpDrawPathManager.h>

#include <Pack/RPGraphics/RPGrpDrawPathShadowTexture.h>

#include <Pack/RPSports/RPBoxScene/RPBoxLytLife.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

#include <Pack/RPSports/RPBoxScene/RPBoxBallUtl.h>

extern "C" void fn_801BA41C(RPBoxBallBody* pBody,
                            const nw4r::math::VEC3& rPos,
                            const nw4r::math::VEC3& rForce, f32 a, f32 b);

//! Reads one local axis (or the translation) of a matrix
static inline void GetColumn(const nw4r::math::MTX34& rMtx, int column,
                             nw4r::math::VEC3* pOut) {
    if (pOut != NULL) {
        pOut->x = rMtx.m[0][column];
        pOut->y = rMtx.m[1][column];
        pOut->z = rMtx.m[2][column];
    }
}

/**
 * @brief Initializes vectors and angles
 */
extern "C" void fn_802FD1A4(RPBoxBallUnk64* pObj) {
    for (int i = 0; i < 2; i++) {
        pObj->mPos[i] = pObj->mPrevPos[i] = RPUtlDohMath::VEC3_ZERO;
        pObj->mScale[i] = 1.0f;
    }
    pObj->mLength = pObj->mRestLength = 0.0f;
}

/**
 * @brief Applies the damped spring force to the two bodies
 */
extern "C" void fn_802FCE9C(RPBoxBallUnk64* pObj, f32 stretchK,
                            f32 stretchDamp, f32 shrinkK, f32 shrinkDamp,
                            f32 linRate, f32 rotRate) {
    nw4r::math::VEC3 delta[2];

    for (int i = 0; i < 2; i++) {
        nw4r::math::MTX34 mtx;
        pObj->mpBody[i]->unk18(&mtx);
        PSMTXMultVec(mtx, pObj->mOffset[i], pObj->mPos[i]);

        nw4r::math::VEC3Sub(&delta[i], &pObj->mPos[i], &pObj->mPrevPos[i]);

        pObj->mPrevPos[i].x = pObj->mPos[i].x;
        pObj->mPrevPos[i].y = pObj->mPos[i].y;
        pObj->mPrevPos[i].z = pObj->mPos[i].z;
    }

    nw4r::math::VEC3 dir(pObj->mPos[0].x - pObj->mPos[1].x,
                         pObj->mPos[0].y - pObj->mPos[1].y,
                         pObj->mPos[0].z - pObj->mPos[1].z);

    pObj->mLength = PSVECMag(dir);

    if (pObj->mLength > 0.0f) {
        f32 stretch = pObj->mLength - pObj->mRestLength;
        f32 k;
        f32 d;
        if (stretch >= 0.0f) {
            k = stretchK;
            d = stretchDamp;
        } else {
            k = shrinkK;
            d = shrinkDamp;
        }

        f32 spring = -k * stretch;
        f32 inv = 1.0f / pObj->mLength;
        dir.x *= inv;
        dir.y *= inv;
        dir.z *= inv;

        for (int i = 0; i < 2; i++) {
            f32 sign = (i == 0) ? 1.0f : -1.0f;
            nw4r::math::VEC3 force = dir * (spring * sign);

            f32 speed = nw4r::math::VEC3Dot(&dir, &delta[i]);
            nw4r::math::VEC3 along;
            along.x = speed * dir.x;
            along.y = speed * dir.y;
            along.z = speed * dir.z;
            force.x += along.x * -d;
            force.y += along.y * -d;
            force.z += along.z * -d;

            f32 scale = pObj->mScale[i];
            if (scale > 0.0f) {
                RPBoxBallBody* pBody = pObj->mpBody[i];
                nw4r::math::VEC3 arm(pObj->mPos[i].x - pBody->mPos.x,
                                     pObj->mPos[i].y - pBody->mPos.y,
                                     pObj->mPos[i].z - pBody->mPos.z);
                f32 rot = rotRate * scale;
                f32 lin = linRate * scale;
                fn_801BA41C(pBody, arm, force, lin, rot);
            }
        }
    }
}

/**
 * @brief Limits the tilt and the twist of a matrix relative to its parent
 */
extern "C" void fn_802FCA7C(nw4r::math::MTX34* pMtx,
                            const nw4r::math::MTX34* pParent, f32 maxTilt,
                            f32 maxTwist) {
    nw4r::math::MTX34 inv;
    PSMTXInverse(*pParent, inv);

    nw4r::math::VEC3 pos;
    pos.x = pMtx->m[0][3];
    pos.y = pMtx->m[1][3];
    pos.z = pMtx->m[2][3];
    nw4r::math::MTX34 local;
    PSMTXConcat(inv, *pMtx, local);

    nw4r::math::VEC3 x;
    nw4r::math::VEC3 y;
    nw4r::math::VEC3 z;
    nw4r::math::VEC3 parentX;
    nw4r::math::VEC3 parentY;
    nw4r::math::VEC3 parentZ;
    GetColumn(local, 0, &x);
    GetColumn(local, 1, &y);
    GetColumn(local, 2, &z);
    GetColumn(*pParent, 0, &parentX);
    GetColumn(*pParent, 1, &parentY);
    GetColumn(*pParent, 2, &parentZ);

    if (maxTilt >= 0.0f) {
        f32 tilt = nw4r::math::FSqrt(y.x * y.x + y.z * y.z);
        if (tilt >= maxTilt) {
            f32 scale = maxTilt / tilt;
            y.x *= scale;
            y.z *= scale;
            y.y = nw4r::math::FSqrt(1.0f - maxTilt * maxTilt);
        }
    }

    nw4r::math::MTX34 base;
    SetMtxAxis(&base, &y, 1);
    SetMtxAxis(&base, &RPUtlDohMath::AXIS_ZP, 2);
    RPUtlDohMath::MTX34Normalize(&base, &base, RPUtlDohMath::AxisOrder_YZ);

    SetMtxAxis(&local, &y, 1);
    SetMtxAxis(&local, &z, 2);
    RPUtlDohMath::MTX34Normalize(&local, &local, RPUtlDohMath::AxisOrder_YZ);

    nw4r::math::VEC3 baseZ;
    baseZ.x = base.m[0][2];
    baseZ.y = base.m[1][2];
    baseZ.z = base.m[2][2];
    z.x = local.m[0][2];
    z.y = local.m[1][2];
    z.z = local.m[2][2];

    f32 dot = nw4r::math::VEC3Dot(&baseZ, &z);
    nw4r::math::VEC3 cross;
    nw4r::math::VEC3Cross(&cross, &baseZ, &z);

    f32 twist = WrapPhase(
        NW4R_MATH_FIDX_TO_RAD(nw4r::math::Atan2FIdx(
            nw4r::math::VEC3Dot(&cross, &y), dot)) /
        NW4R_MATH_PI);

    if (maxTwist >= 0.0f && nw4r::math::FAbs(twist) > maxTwist) {
        f32 sign = twist > 0.0f ? 1.0f : -1.0f;
        nw4r::math::MTX34 rot;
        PSMTXRotAxisRad(rot, y, maxTwist * (NW4R_MATH_PI * sign));
        nw4r::math::VEC3TransformNormal(&z, &rot, &baseZ);
    }

    SetMtxAxis(&local, &y, 1);
    SetMtxAxis(&local, &z, 2);
    RPUtlDohMath::MTX34Normalize(&local, &local, RPUtlDohMath::AxisOrder_ZY);
    PSMTXConcat(*pParent, local, *pMtx);

    pMtx->m[0][3] = pos.x;
    pMtx->m[1][3] = pos.y;
    pMtx->m[2][3] = pos.z;
}
