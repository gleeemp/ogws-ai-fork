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

extern "C" void fn_802F5748(void);
extern "C" void fn_802F56A4(f32 value);

// Extern Data
extern f32 lbl_804C5670;

extern "C" void fn_802F573C(void* p);
extern "C" void PSMTXIdentity(Mtx m);

extern u8 lbl_803C9B08[];
extern u8 lbl_803C9B20[];
extern u8 lbl_803C9B38[];
extern "C" void fn_802F574C(void* p, int arg);

const f32 lbl_803914C8[4] = {0.0f, -1.403f, 0.0f, 0.0f};
extern f32 lbl_804BDC30;
// The const declaration makes MWCC hoist the first lfs into the prologue; the
// plain `extern f32` above leaves it after the r31 save (96.76%).
namespace BoxBallConst {
extern "C" const f32 lbl_804C5670;
}

//! Left-right sign of each hand
extern s8 lbl_804C4E08[];

extern f32 lbl_804BDC30;
extern f32 lbl_804BDC30;

/**
 * @brief Adds two vectors into a local vector
 *
 * @param pObj Object holding the first vector at 0x8
 * @param pHolder Object holding a vector pointer at 0x1C
 */
extern "C" void fn_803001BC(void* pObj, void*, void* pHolder) {
    nw4r::math::VEC3 v;
    RPBoxBallVecBView* pH = (RPBoxBallVecBView*)pHolder;
    RPBoxBallVecAView* pA = (RPBoxBallVecAView*)pObj;
    nw4r::math::VEC3* pB = pH->mpVec;

    nw4r::math::VEC3Add(&v, &pA->mVec, pB);
}
DECOMP_DELETING_DTOR(fn_8030017C)
DECOMP_DELETING_DTOR(fn_8030013C)
DECOMP_DELETING_DTOR(fn_803000FC)

/**
 * @brief Constructor
 */
extern "C" void* fn_803000BC(void* p) {
    RPBoxBallUnkB4* pObj = (RPBoxBallUnkB4*)p;
    fn_802F574C(pObj, 0);
    pObj->mpUnkVtbl = lbl_803C9B38;
    return pObj;
}

extern "C" void fn_803000B8(void) {
    fn_802F5748();
}
/**
 * @brief Initializes this object
 */
extern "C" void fn_80300050(void* p) {
    RPBoxBallUnkB4* pObj = (RPBoxBallUnkB4*)p;
    fn_802F573C(pObj);
    f32 b;
    f32 a;
    a = lbl_804C5670;
    b = 1.0f;
    pObj->mUnk1C = a;
    pObj->mUnk18 = a;
    pObj->mUnkC = a;
    pObj->mUnk20 = a;
    pObj->mUnk14 = b;
    pObj->mUnk10 = -1;
    PSMTXIdentity(pObj->mMtx54);
    PSMTXIdentity(pObj->mMtx24);
    PSMTXIdentity(pObj->mMtx84);
}

/**
 * @brief Constructor
 */
extern "C" void* fn_80300010(void* p) {
    RPBoxBallUnk3C* pObj = (RPBoxBallUnk3C*)p;
    fn_802F574C(pObj, 1);
    pObj->mpUnkVtbl = lbl_803C9B20;
    return pObj;
}

extern "C" void fn_8030000C(void) {
    fn_802F5748();
}

/**
 * @brief Constructor
 */
extern "C" void fn_802FFFD8(void* p) {
    RPBoxBallUnk3C* pObj = (RPBoxBallUnk3C*)p;
    fn_802F573C(pObj);
    PSMTXIdentity(pObj->mMtx);
}

extern "C" void fn_802FFFD0(void) {
    fn_802F56A4(lbl_804C5670);
}

/**
 * @brief Constructor
 */
extern "C" void* fn_802FFF90(void* p) {
    RPBoxBallUnk3C* pObj = (RPBoxBallUnk3C*)p;
    fn_802F574C(pObj, 0);
    pObj->mpUnkVtbl = lbl_803C9B08;
    return pObj;
}

extern "C" void fn_802FFF8C(void) {
    fn_802F5748();
}

/**
 * @brief Constructor
 */
extern "C" void fn_802FFF58(void* p) {
    RPBoxBallUnk3C* pObj = (RPBoxBallUnk3C*)p;
    fn_802F573C(pObj);
    PSMTXIdentity(pObj->mMtx);
}

/**
 * @brief Steps the angle at 0x4 and rebuilds the object's rotation matrix
 */
extern "C" void fn_802FFE04(Unk802CF94CPosed* pObj, Unk802CF94C* pArg) {
    f32 cur;
    f32 step;
    f32 diff;
    f32 target = BoxBallConst::lbl_804C5670;

    if (pArg->mState4D4.mState == 9) {
        target = 1.0f;
    }

    f32 speed = 0.2f;
    f32 dt = lbl_804BDC30;
    cur = pObj->m4;
    diff = target - cur;
    step = dt * speed;

    if (__fabs(diff) <= step) {
        pObj->m4 = target;
    } else {
        f32 dir = diff > lbl_804C5670 ? 1.0f : -1.0f;
        pObj->m4 = cur + step * dir;
    }

    s8 tbl = lbl_804C4E08[pArg->mUnk148];
    PSMTXRotRad(pObj->mMtx, 'y', lbl_803914C8[1] * (f32)tbl);

    f32 angle = pObj->m4;

    nw4r::math::QUAT qMtx;
    nw4r::math::QUAT qIdent;
    nw4r::math::QUAT qOut;

    nw4r::math::VEC3 trans(RPUtlDohMath::MTX34_IDENT.m[0][3],
                           RPUtlDohMath::MTX34_IDENT.m[1][3],
                           RPUtlDohMath::MTX34_IDENT.m[2][3]);

    nw4r::math::MTX34ToQUAT(&qIdent, &RPUtlDohMath::MTX34_IDENT);
    nw4r::math::MTX34ToQUAT(&qMtx, reinterpret_cast<nw4r::math::MTX34*>(&pObj->mMtx));
    nw4r::math::C_QUATSlerp(&qOut, &qIdent, &qMtx, angle);
    nw4r::math::QUATToMTX34(reinterpret_cast<nw4r::math::MTX34*>(&pObj->mMtx), &qOut);

    pObj->mMtx[0][3] = trans.x;
    pObj->mMtx[1][3] = trans.y;
    pObj->mMtx[2][3] = trans.z;
}
