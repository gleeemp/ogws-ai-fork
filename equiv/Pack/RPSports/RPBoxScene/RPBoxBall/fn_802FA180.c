// Behaviour-equivalent tier: puts a ball in play for a request, of the unit RPBoxBall,
// written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>
#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPUtility/RPUtlRandom.h>

extern const RPBoxBallParam lbl_80390FE8[];
extern "C" void fn_801BA634(RPBoxBallBody* pBody, f32 radius);

/**
 * @brief Puts a ball in play for a request
 */
extern "C" void fn_802FA180(RPBoxBallEntry* pEntry,
                            const RPBoxBallRequest* pRequest) {
    pEntry->mUnk44 = pRequest->mUnk0;
    pEntry->mUnk48 = pRequest->mUnk4;
    pEntry->mUnk4C = pRequest->mUnk8;
    pEntry->mUnk4D = pRequest->mUnk9;
    pEntry->mSide = pRequest->mSide;
    pEntry->mUnk4F = pRequest->mUnkB;

    pEntry->mpBody->unk0C();

    const RPBoxBallParam& rParam = lbl_80390FE8[pEntry->mType];
    RPBoxBallBody* pBody = pEntry->mpBody;
    pBody->mMass = rParam.mMass;
    pBody->mInvMass = 1.0f / rParam.mMass;
    fn_801BA634(pBody, rParam.mRadius);

    f32 radius = 1.1f * rParam.mRadius;
    RPBoxBallHit* pHit = pEntry->mpHit;
    pHit->mUnk4 = 1;
    pHit->mUnk44 = radius;
    if (!(pHit->mFlags & 1)) {
        pHit->mUnk14.z = radius;
        pHit->mUnk14.y = radius;
        pHit->mUnk14.x = radius;
    }

    pEntry->mHitFlags = 0;
    pEntry->mUnk5C = 0.0f;
    pEntry->mState.Reset(ERPBoxBallEntryState_1);
    pEntry->mResult = 0;
    pEntry->mUnk52 = 0;
    pEntry->mUnk53 = 0;
    pEntry->mUnk54 = 0;

    s32 frameNum = 0;
    if (pEntry->mType == 3) {
        frameNum = 4;
    } else if (pEntry->mType == 5) {
        frameNum = 9;
    }

    pEntry->mAnmFrame = frameNum * RPUtlRandom::getF32();

    if (pEntry->mType == 3 || pEntry->mType == 5) {
        pEntry->mpModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_TexPat, 0,
                                              pEntry->mAnmFrame);
    }
}
