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

extern "C" void PSMTXIdentity(Mtx m);

/**
 * @brief Initializes the matrices of this object
 */
extern "C" void fn_802FCA2C(void* p) {
    RPBoxBallMtxView* pObj = (RPBoxBallMtxView*)p;
    PSMTXIdentity(pObj->mMtx68);
    PSMTXIdentity(pObj->mMtx4);
    PSMTXIdentity(pObj->mMtx34);
    f32 value = 0.0f;
    pObj->mUnk0 = 0;
    pObj->mUnk64 = value;
}

//! Blends the two source matrices by the view's ratio
static inline void BlendMtx(RPBoxBallMtxView* pView) {
    f32 t = pView->mUnk64;
    if (t <= 0.0f) {
        PSMTXCopy(pView->mMtx34, pView->mMtx68);
    } else if (t >= 1.0f) {
        PSMTXCopy(pView->mMtx4, pView->mMtx68);
    } else {
        f32 oneMinusT = 1.0f - t;
        nw4r::math::VEC3 pos;
        Quaternion q;
        Quaternion q0;
        Quaternion q1;
        pos.z = oneMinusT * pView->mMtx34[2][3] + t * pView->mMtx4[2][3];
        pos.y = oneMinusT * pView->mMtx34[1][3] + t * pView->mMtx4[1][3];
        pos.x = oneMinusT * pView->mMtx34[0][3] + t * pView->mMtx4[0][3];
        C_QUATMtx(&q0, pView->mMtx34);
        C_QUATMtx(&q1, pView->mMtx4);
        C_QUATSlerp(&q0, &q1, &q, t);
        PSMTXQuat(pView->mMtx68, &q);
        pView->mMtx68[0][3] = pos.x;
        pView->mMtx68[1][3] = pos.y;
        pView->mMtx68[2][3] = pos.z;
    }
}

//! Takes the Y axis of the second matrix and orthonormalizes the result
static inline void NormalizeMtx(RPBoxBallMtxView* pView,
                                nw4r::math::VEC3& yAxis) {
    yAxis.x = pView->mMtx34[0][1];
    yAxis.y = pView->mMtx34[1][1];
    yAxis.z = pView->mMtx34[2][1];
    pView->mMtx68[0][1] = yAxis.x;
    pView->mMtx68[1][1] = yAxis.y;
    pView->mMtx68[2][1] = yAxis.z;
    RPUtlDohMath::MTX34Normalize((nw4r::math::MTX34*)pView->mMtx68,
                                 (nw4r::math::MTX34*)pView->mMtx68,
                                 RPUtlDohMath::AxisOrder_YZ);
}

/**
 * @brief Updates the blended matrix
 */
extern "C" void fn_802FC7F8(RPBoxBallMtxView* pView) {
    nw4r::math::VEC3 yAxis;
    switch (pView->mUnk0) {
    case 0:
        BlendMtx(pView);
        break;
    case 1:
        BlendMtx(pView);
        NormalizeMtx(pView, yAxis);
        break;
    }
}
