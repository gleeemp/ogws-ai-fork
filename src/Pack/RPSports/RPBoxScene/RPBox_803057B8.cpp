#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBoxPunch.h>

#include <Pack/RPUtility/RPUtlFrameStep.h>

#include <Pack/RPSports/RPBoxScene/RPBox_80305BCC.h>

const f32 lbl_80391858[6] = {0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f};
const f32 lbl_80391870[6] = {0.0f, 0.2f, 0.4f, 0.6f, 0.8f, 0.8f};

Unk803C9CE8::Unk803C9CE8() {}

/**
 * @brief Initializes the gauge
 */
extern "C" void fn_80305AA8(Unk803C9CE8* pObj) {
    pObj->mCount = 0;
    pObj->unk6 = 0;
    pObj->mValue = 1.0f;
    pObj->mDamage = 0.0f;
    pObj->unk1C = 1.0f;
    pObj->unk28 = 0.0f;
    pObj->unk2C = 1.0f;

    pObj->Recover(lbl_80391858, lbl_80391870);
    pObj->mValue += 0.1f;
    if (pObj->mValue > 1.0f) {
        pObj->mValue = 1.0f;
    }

    pObj->Clear();
}

/**
 * @brief Gives back part of the gauge
 */
extern "C" void fn_80305A64(Unk803C9CE8* pObj) {
    pObj->mValue += 0.1f;
    if (pObj->mValue > 1.0f) {
        pObj->mValue = 1.0f;
    }

    pObj->Clear();
}

/**
 * @brief Restarts the gauge
 */
extern "C" void fn_80305A50(Unk803C9CE8* pObj) {
    pObj->Restart();
}

/**
 * @brief Advances the gauge by one frame
 */
// TODO(fork): 89.5% the switch has one more branch in retail, registers and load order in the case 0 lerp
extern "C" void fn_80305900(Unk803C9CE8* pObj, f32 time) {
    switch (pObj->mState) {
    case 0: {
        pObj->unk18 = Lerp(pObj->unk18, 1.0f, 0.008f);
        f32 decay = Lerp(0.0f, 0.012f, pObj->unk18);
        pObj->unk14 -= decay * GetFrameStep();
        if (pObj->unk14 <= 0.0f) {
            pObj->unk14 = 0.0f;
        }
        break;
    }
    case 1:
        if (time < 9.0f && pObj->unk24 - 1.0f < time) {
            pObj->Recover(lbl_80391858, lbl_80391870);
        }
        break;
    case 2:
        break;
    }

    pObj->unk1C = 1.0f - pObj->mCount / 5.0f;
    if (pObj->unk1C < 0.0f) {
        pObj->unk1C = 0.0f;
    }
}

/**
 * @brief Takes damage out of the gauge
 */
extern "C" BOOL fn_803057C0(Unk803C9CE8* pObj, f32 damage, f32 rate) {
    if (pObj->mState != 0) {
        return FALSE;
    }

    if (pObj->mValue - damage <= 0.0f) {
        if (damage >= 0.06f) {
            damage = pObj->mValue;
        } else {
            damage = 0.001f;
        }
    }

    pObj->mPrevValue = pObj->mValue;
    pObj->mDamage = damage;
    pObj->mValue -= damage;
    if (pObj->mValue < 0.0f) {
        pObj->mValue = 0.0f;
    }

    pObj->unk28 += damage;
    f32 amount = 3.0f * rate;
    pObj->unk10 += damage;
    if (amount > 0.0f) {
        pObj->unk18 = 0.0f;
    }
    if (amount > 0.3f) {
        amount = 0.3f;
    }
    pObj->unk14 += amount;
    if (pObj->unk14 > 1.0f) {
        pObj->unk14 = 1.0f;
    }

    if (pObj->mValue <= 0.0f) {
        pObj->mValue = 0.0f;
        pObj->mCount++;
        pObj->unk24 = 2.0f * (4.0f * pObj->unk14 + pObj->mCount);
        pObj->mState = 1;
        return TRUE;
    }

    return FALSE;
}

/**
 * @brief Returns the constant 3
 */
extern "C" s32 fn_803057B8() {
    return 3;
}
