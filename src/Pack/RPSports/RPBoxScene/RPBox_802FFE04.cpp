#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>

#include <Pack/RPSports/RPBoxScene/RPBox_802CF94C.h>

#include <nw4r/math.h>

#include <Pack/RPUtility/RPUtlDohMath.h>

#include <revolution/MTX.h>

// Extern Data
extern "C" void PSMTXIdentity(Mtx m);

const f32 lbl_803914C8[4] = {0.0f, -1.403f, 0.0f, 0.0f};
extern f32 lbl_804BDC30;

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
RPBoxBallUnk3C::~RPBoxBallUnk3C() {}
RPBoxBallUnk3CB::~RPBoxBallUnk3CB() {}
RPBoxBallUnkB4::~RPBoxBallUnkB4() {}

/**
 * @brief Constructor
 */
RPBoxBallUnkB4::RPBoxBallUnkB4() : Unk802F573CObj(0) {}

void RPBoxBallUnkB4::unk0C() {
    Unk802F573CObj::unk0C();
}

/**
 * @brief Resets the object
 */
void RPBoxBallUnkB4::unk10() {
    Unk802F573CObj::unk10();
    f32 b;
    f32 a;
    a = 0.0f;
    b = 1.0f;
    mUnk1C = a;
    mUnk18 = a;
    mUnkC = a;
    mUnk20 = a;
    mUnk14 = b;
    mUnk10 = -1;
    PSMTXIdentity(mMtx54);
    PSMTXIdentity(mMtx24);
    PSMTXIdentity(mMtx84);
}

/**
 * @brief Constructor
 */
RPBoxBallUnk3CB::RPBoxBallUnk3CB() : Unk802F573CObj(1) {}

void RPBoxBallUnk3CB::unk0C() {
    Unk802F573CObj::unk0C();
}

/**
 * @brief Resets the object
 */
void RPBoxBallUnk3CB::unk10() {
    Unk802F573CObj::unk10();
    PSMTXIdentity(mMtx);
}

extern "C" void fn_802FFFD0(Unk802F573CObj* pObj) {
    pObj->Unk802F573CObj::unk14(0.0f);
}

/**
 * @brief Constructor
 */
RPBoxBallUnk3C::RPBoxBallUnk3C() : Unk802F573CObj(0) {}

void RPBoxBallUnk3C::unk0C() {
    Unk802F573CObj::unk0C();
}

/**
 * @brief Resets the object
 */
void RPBoxBallUnk3C::unk10() {
    Unk802F573CObj::unk10();
    PSMTXIdentity(mMtx);
}

/**
 * @brief Steps the angle at 0x4 and rebuilds the object's rotation matrix
 */
extern "C" void fn_802FFE04(Unk802CF94CPosed* pObj, Unk802CF94C* pArg) {
    f32 cur;
    f32 step;
    f32 diff;
    f32 target = 0.0f;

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
        f32 dir = diff > 0.0f ? 1.0f : -1.0f;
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
