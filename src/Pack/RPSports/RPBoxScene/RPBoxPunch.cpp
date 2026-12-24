#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBoxPunch.h>

#include <Pack/RPUtility/RPUtlFrameStep.h>

#include <Pack/RPSports/RPBoxScene/RPBox_80305BCC.h>

// Extern Data
extern Unk804BF958Punch* lbl_804BF958;

Unk803C9CD8::Unk803C9CD8() {
    Clear();
    mpElem = NULL;

    mpElem = new Unk803C9CB8(this);
    mpElem->unk0C();
}

/**
 * @brief Resets the punch
 */
extern "C" void fn_803055D8(Unk803C9CD8* pObj) {
    pObj->Reset();
    pObj->mIsEnabled = 0;
}

/**
 * @brief Updates one punch from the controller's matrices
 */
extern "C" void fn_803053C8(Unk803C9CD8* pObj, const nw4r::math::VEC3* pPos,
                            const Mtx pHandMtx, const Mtx pWorldMtx,
                            BOOL isHit) {
    if (!pObj->mIsEnabled || !(lbl_804BF958->unkB4->unk4A & 8)) {
        pObj->Reset();
        return;
    }

    if (isHit) {
        if (pObj->mState == ERPBoxPunchState_2) {
            pObj->mNextState = ERPBoxPunchState_4;
        }
    } else if (pObj->mState != ERPBoxPunchState_4) {
        pObj->mNextState = ERPBoxPunchState_1;
    }

    pObj->Calc(lbl_804BDC30);

    f32 timer = pObj->mTimer;

    switch (pObj->mState) {
    case ERPBoxPunchState_Idle:
        break;
    case ERPBoxPunchState_1:
        if (timer >= 30.0f) {
            pObj->mNextState = ERPBoxPunchState_2;
        }
        break;
    case ERPBoxPunchState_2:
        PSMTXMultVec(pWorldMtx, (const Vec*)pPos, (Vec*)&pObj->mPos);
        break;
    case ERPBoxPunchState_4:
        pObj->mpElem->Start(2.0f);
        break;
    case ERPBoxPunchState_3:
        pObj->mpElem->Start(4.0f);
        break;
    }

    nw4r::math::VEC3 pos;
    PSMTXMultVec(pHandMtx, (const Vec*)&pObj->mPos, (Vec*)&pos);
    pObj->mpElem->mPos = pos;
}
