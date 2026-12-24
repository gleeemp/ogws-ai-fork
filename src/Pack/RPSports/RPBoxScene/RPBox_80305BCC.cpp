#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBoxPunch.h>

#include <Pack/RPUtility/RPUtlFrameStep.h>

#include <Pack/RPSports/RPBoxScene/RPBox_80305BCC.h>

// Extern Data
extern Unk804BF958Punch* lbl_804BF958;

/**
 * @brief Moves the gauge by its current delta
 */
static inline void Move(Unk803C9D1C* pObj, bool isActive) {
    if (isActive) {
        f32 step = lbl_804BDC30;
        pObj->mValue += pObj->mDelta * step;
        if (pObj->mValue < 0.0f) {
            pObj->mValue = 0.0f;
        } else if (pObj->mValue > 1.0f) {
            pObj->mValue = 1.0f;
        }
    }
}

Unk803C9D1C::Unk803C9D1C() {}

/**
 * @brief Resets the gauge
 */
extern "C" void fn_80305DE4(Unk803C9D1C* pObj) {
    pObj->mState = 0;
    pObj->mSpeedSq = pObj->mSpeed = pObj->mValue = 1.0f;
    pObj->mDelta = 0.0f;
    pObj->mFlags = 0;
}

/**
 * @brief Advances the gauge by one frame
 */
// TODO(fork): 99.1% registers: the punch gate matches; target takes f3 where retail keeps it in f4 (speed f4 instead of f3)
extern "C" void fn_80305CC4(Unk803C9D1C* pObj, bool isMoving, BOOL isReset) {
    isMoving &= (lbl_804BF958->unkB4->unk4A & 1) != 0;
    Move(pObj, isMoving);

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

    f32 t = 0.1f * GetFrameStep();
    pObj->mDelta = 0.0f;
    pObj->mFlags = 0;
    f32 speed = pObj->mSpeed;
    pObj->mSpeed = Lerp(speed, target, t);
    pObj->mSpeedSq = pObj->mSpeed * pObj->mSpeed;
}

/**
 * @brief Applies one frame of acceleration to the gauge
 */
extern "C" void fn_80305BE8(Unk803C9D1C* pObj, f32 power, u32 idx) {
    f32 accel;
    f32 scale;
    if (power > 0.0f) {
        scale = power;
        scale *= 0.1f;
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
 * @brief Tests whether the gauge is empty
 */
extern "C" bool fn_80305BCC(Unk803C9D1C* pObj) {
    return pObj->IsEmpty();
}
