// Behaviour-equivalent tier: the boxing head's per-frame pose - the body-part blend step, then
// the head matrix from the torso end, the holder's rotation and position, and the hit shape's
// position. Clean C for one function of RPBox_802D558C; not a match, not linked.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBoxBody.h>
#include <Pack/RPSports/RPBoxScene/RPBoxGlove.h>

#include <nw4r/math.h>
#include <revolution/MTX/mtx.h>
#include <revolution/MTX/vec.h>

// Extern Data
extern "C" f32 lbl_804BDC30;
extern "C" f32 lbl_804C4DF0[2];
extern "C" f32 lbl_804C4DF8[2];
extern "C" f32 lbl_804C4E14;

// Extern Functions
extern "C" void fn_802D8CE4(RPBoxBodyPart* pThis);
extern "C" void fn_802D8C94(RPBoxBodyPart* pThis, const Mtx pMtx, f32 a, f32 b);
extern "C" void fn_802FCA7C(nw4r::math::MTX34* pMtx, const nw4r::math::MTX34* pParent,
                            f32 maxTilt, f32 maxTwist);

extern "C" void fn_802D7920(RPBoxHead* pThis) {
    fn_802D8CE4(pThis);

    Mtx mtx;
    PSMTXCopy(pThis->mUnk23C, mtx);

    nw4r::math::VEC3 pos(0.0f, pThis->mUnk150, 0.0f);
    PSMTXMultVec(pThis->mpBoxer->mpTorso->mUnk270, pos, pos);
    mtx[0][3] = pos.x;
    mtx[1][3] = pos.y;
    mtx[2][3] = pos.z;

    f32 rate = lbl_804BDC30;
    f32 rest = lbl_804C4E14 - rate;
    f32 a = lbl_804C4DF8[0] * rest + lbl_804C4DF0[0] * rate;
    f32 b = lbl_804C4DF8[0] * rest + lbl_804C4DF0[1] * rate;
    fn_802D8C94(pThis, mtx, a, b);

    fn_802FCA7C(&pThis->mMtx, &pThis->mpBoxer->mpTorso->mUnk270, 0.8f, 0.4f);
    C_QUATMtx(&pThis->mpHolder->mRot, pThis->mMtx);

    nw4r::math::VEC3 vec;
    nw4r::math::VEC3TransformNormal(&vec, &pThis->mMtx, &pThis->mpHolder->mUnkB4);
    pThis->mpHolder->mPos.x = pThis->mMtx._03 - vec.x;
    pThis->mpHolder->mPos.y = pThis->mMtx._13 - vec.y;
    pThis->mpHolder->mPos.z = pThis->mMtx._23 - vec.z;
    pThis->mpHit->mPos = pThis->mpHolder->mPos;
}
