#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBoxPunch.h>

// Extern Data
extern f32 lbl_804BDC30;
extern Unk804BF958Punch* lbl_804BF958;
const f32 lbl_80391858[6] = {0.0f, 0.1f, 0.2f, 0.3f, 0.4f, 0.5f};
const f32 lbl_80391870[6] = {0.0f, 0.2f, 0.4f, 0.6f, 0.8f, 0.8f};

/**
 * @brief Linear interpolation
 */
static inline f32 Lerp(f32 from, f32 to, f32 t) {
    return from * (1.0f - t) + to * t;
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

/**
 * @brief Resets the punch
 */
extern "C" void fn_803055D8(Unk803C9CD8* pObj) {
    pObj->Reset();
    pObj->mIsEnabled = 0;
}

Unk803C9CD8::Unk803C9CD8() {
    Clear();
    mpElem = NULL;

    mpElem = new Unk803C9CB8(this);
    mpElem->unk0C();
}

/**
 * @brief Returns the constant 3
 */
extern "C" s32 fn_803057B8() {
    return 3;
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
 * @brief Advances the gauge by one frame
 */
// TODO(fork): 89.5% the switch has one more branch in retail, registers and load order in the case 0 lerp
extern "C" void fn_80305900(Unk803C9CE8* pObj, f32 time) {
    switch (pObj->mState) {
    case 0: {
        pObj->unk18 = Lerp(pObj->unk18, 1.0f, 0.008f);
        f32 decay = Lerp(0.0f, 0.012f, pObj->unk18);
        pObj->unk14 -= decay * lbl_804BDC30;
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
    }

    pObj->unk1C = 1.0f - pObj->mCount / 5.0f;
    if (pObj->unk1C < 0.0f) {
        pObj->unk1C = 0.0f;
    }
}

/**
 * @brief Restarts the gauge
 */
extern "C" void fn_80305A50(Unk803C9CE8* pObj) {
    pObj->Restart();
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

Unk803C9CE8::Unk803C9CE8() {}

/**
 * @brief Tests whether the gauge is empty
 */
extern "C" bool fn_80305BCC(Unk803C9D1C* pObj) {
    return pObj->IsEmpty();
}

/**
 * @brief Applies one frame of acceleration to the gauge
 */
// TODO(fork): 99.8% operand order of the scale multiply
extern "C" void fn_80305BE8(Unk803C9D1C* pObj, f32 power, u32 idx) {
    f32 accel;
    f32 scale;
    if (power > 0.0f) {
        scale = 0.1f * power;
        if (scale > 1.0f) {
            scale = 1.0f;
        }
    } else {
        scale = 1.0f;
    }

    accel = 0.0f;
    switch (idx) {
    case 0:
        accel = -0.0f;
        break;
    case 1:
        accel = -0.0f;
        break;
    case 2:
        accel = -0.3f;
        break;
    case 3:
        accel = -0.0f;
        break;
    case 4:
        accel = -0.0f;
        break;
    case 5:
        if (pObj->IsEmpty()) {
            pObj->mFlags |= 1;
            pObj->mDelta = -pObj->mValue;
        } else {
            accel = -0.4f;
        }
        break;
    case 6:
        accel = -0.0f;
        break;
    case 7:
        accel = 0.01f;
        break;
    case 8:
        accel = 0.005f;
        break;
    }
    pObj->mDelta += accel * scale;
}

/**
 * @brief Moves the gauge by its current delta
 */
static inline void Move(Unk803C9D1C* pObj, bool isActive) {
    if (isActive) {
        pObj->mValue += pObj->mDelta * lbl_804BDC30;
        if (pObj->mValue < 0.0f) {
            pObj->mValue = 0.0f;
        } else if (pObj->mValue > 1.0f) {
            pObj->mValue = 1.0f;
        }
    }
}

/**
 * @brief Advances the gauge by one frame
 */
// TODO(fork): 89.7% retail converts isMoving & flag to bool (neg/or/srwi) and loads the step before mDelta
extern "C" void fn_80305CC4(Unk803C9D1C* pObj, BOOL isMoving, BOOL isReset) {
    Move(pObj, isMoving & (lbl_804BF958->unkB4->unk4A & 1));

    if (isReset) {
        pObj->mState = 0;
        pObj->mValue = 1.0f;
    }

    f32 target = 1.0f;
    switch (pObj->mState) {
    case 0:
        if (pObj->mValue <= 0.0f && (pObj->mFlags & 1)) {
            pObj->mState = 1;
        }
        target = pObj->mValue;
        break;
    case 1:
        if (pObj->mValue >= 1.0f) {
            pObj->mState = 0;
        }
        target = 0.0f;
        break;
    }

    f32 t = 0.1f * lbl_804BDC30;
    pObj->mDelta = 0.0f;
    pObj->mFlags = 0;
    pObj->mSpeed = Lerp(pObj->mSpeed, target, t);
    pObj->mSpeedSq = pObj->mSpeed * pObj->mSpeed;
}

/**
 * @brief Resets the gauge
 */
extern "C" void fn_80305DE4(Unk803C9D1C* pObj) {
    pObj->mState = 0;
    pObj->mSpeedSq = pObj->mSpeed = pObj->mValue = 1.0f;
    pObj->mDelta = 0.0f;
    pObj->mFlags = 0;
}

Unk803C9D1C::Unk803C9D1C() {}
