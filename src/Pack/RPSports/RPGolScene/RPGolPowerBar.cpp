#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>
#include <Pack/RPSports/RPGolScene/RPGolDrawManager.h>
#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolPowerBar.h>
#include <Pack/RPSports/RPGolScene/RPGolRemap.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>

#include <egg/gfxe/eggScreen.h>

//! The eight panels of the bar
static RPGolMapObjBase sPanels[8];
//! The two cursors and the frame of the bar
static RPGolMapObjBase sCursor0;
static RPGolMapObjBase sCursor1;
static RPGolMapObjBase sFrame;

extern "C" f32 fn_8029683C(f32 value, f32 lo, f32 hi);
extern "C" {

extern const char lbl_8038EE00[];

extern RPGolPlayerManager* lbl_804BF8D0;
extern RPGolClub* lbl_804BF900;
RPSysEffect* lbl_804BF930;
RPSysEffect* lbl_804BF934;
extern u8 lbl_804BF938;

extern const f32 lbl_804C4694;
extern const f32 lbl_804C4698;
extern const f32 lbl_804C46C4;
extern const f32 lbl_804C4724;
extern const f32 lbl_804C480C;
extern const f32 lbl_804C47C4;
extern void fn_802B4474(RPGolPowerBar* pPowerBar, EGG::CoreStatus* pStatus);
extern s32 fn_802B3BA0(RPGolPowerBar* pPowerBar, EGG::CoreStatus* pStatus,
                       f32* pOut);
extern void fn_802B3FF4(RPGolPowerBar* pPowerBar, nw4r::math::VEC3* pAccel);
extern void fn_802B36EC(RPGolPowerBar* pPowerBar, f32* pOut);
extern s32 fn_802B2F90(RPGolPowerBar* pPowerBar, f32* pOut);
extern void fn_802B2AB4(RPGolPowerBar* pPowerBar);
extern void fn_802B34FC(RPGolPowerBar* pPowerBar, u16 kind);
extern f32 fn_8029605C(const nw4r::math::VEC3* pIn, nw4r::math::VEC3* pOut);
extern f32 fn_802A3BF4(f32 base, f32 value);
extern f32 fn_802A3CF4(f32 base, f32 value);
extern f32 fn_802A7C50();
extern s32 fn_8028EDDC();
extern f32 fn_8028ED60();
extern void fn_802902CC(RPGolMapObjBase* pObj);
extern void fn_802904BC(RPGolMapObjBase* pObj);
extern RPGolDrawManager* lbl_804BF870;
extern void fn_802B1AA4(RPGolPowerBar* pPowerBar, nw4r::math::MTX34* pPanels,
                        nw4r::math::MTX34* pFrame, nw4r::math::MTX34* pCursor1,
                        nw4r::math::MTX34* pCursor0);
extern void fn_802A7BFC(RPGolClub* pClub);
extern s32 fn_8029D0E0();
extern f32 fn_802B7448();
extern nw4r::math::VEC3* fn_80292294(RPGolFieldManager* pField);
extern RPGolFieldManager* lbl_804BF868;
extern RPGolConfig* lbl_804BF8C4;
extern f32 lbl_804BE880;
extern const f32 lbl_804C44AC;

extern f32 fn_802A7CD8(void* pObj, u16 arg, f32 value);
extern f32 fn_802A8110(void* pObj, u16 arg, f32 value);
extern RPSysCoreController* fn_802A0CA8(RPGolPlayer* pPlayer);
extern void fn_802B4A14(RPGolPowerBar* pPowerBar);
extern void fn_802B499C(RPGolPowerBar* pPowerBar);
extern void fn_802B4BAC(RPGolPowerBar* pPowerBar);

} // extern "C"

//! Raises a stored peak to a new value; tells whether it did
static inline bool UpdateMax(f32& rPeak, f32 value) {
    if (value > rPeak) {
        rPeak = value;
        return true;
    }
    return false;
}

//! Whether a vector is shorter than a length
static inline bool IsShorter(const nw4r::math::VEC2& rVec, f32 length) {
    return rVec.x * rVec.x + rVec.y * rVec.y < length * length;
}

//! Whether the game runs in mode 3
static inline bool IsMode3() {
    return fn_8029D0E0() == 3;
}

static inline void Blend(nw4r::math::VEC3& r, const nw4r::math::VEC3& v,
                         f32 t) {
    r *= 1.0f - t;
    r += nw4r::math::VEC3(v * t);
}

//! Moves a value from one range to another along a power curve
static inline f32 Curve(f32 value, f32 inLow, f32 inHigh, f32 outLow,
                        f32 outHigh, f32 power) {
    return (outHigh - outLow) *
               fn_802A3CF4(power, (value - inLow) / (inHigh - inLow)) +
           outLow;
}

//! Moves a value along a power curve and clamps the result in place
static inline f32 ClampedCurve(f32 outLow, f32 outHigh, f32 inLow, f32 inHigh,
                               f32 value, f32 power) {
    return Clamp(outLow, outHigh,
                 Curve(value, inLow, inHigh, outLow, outHigh, power));
}

//! Moves a value from one range to another and limits the result to a frame
//! count
static inline s32 FrameLimit(f32 outLow, f32 outHigh, f32 inLow, f32 inHigh,
                             f32 value) {
    f32 zero = 0.0f;
    inHigh -= inLow;
    if (zero == inHigh) {
        value = outLow;
    } else {
        value = outLow + (outHigh - outLow) * (value - inLow) / inHigh;
    }
    return Clamp(outLow, outHigh, value);
}

//! Moves a value along a power curve and limits the result
static inline f32 LimitedCurve(f32 outLow, f32 outHigh, f32 inLow, f32 inHigh,
                               f32 value, f32 power) {
    return fn_8029683C(Curve(value, inLow, inHigh, outLow, outHigh, power),
                       outLow, outHigh);
}

//! Gets a scaled copy of a vector
static inline nw4r::math::VEC2 Scaled(nw4r::math::VEC2 vec, f32 scale) {
    return nw4r::math::VEC2(scale * vec.x, scale * vec.y);
}

//! Gets the length of a vector
static inline f32 Length(const nw4r::math::VEC2& vec) {
    return nw4r::math::VEC2Len(&vec);
}

//! Derives the gauge position from the angle of the club
static inline void UpdateGauge(RPGolPowerBar* pPowerBar) {
    f32 limit = 0.8f * -pPowerBar->field_0x4C;

    if (lbl_804BF900->mIndex == 3 && pPowerBar->field_0xC0 < limit) {
        pPowerBar->field_0xC4 =
            Clamp(0.0f, 0.099999994f,
                  Curve(pPowerBar->field_0xC0, -pPowerBar->field_0x54, limit,
                        0.0f, 0.099999994f, 0.2f));
    } else {
        pPowerBar->field_0xC4 = Clamp(
            0.0f, 1.0f,
            0.5f * (1.0f + pPowerBar->field_0xC0 / pPowerBar->field_0x4C));
    }
}

//! Finds the point at a fraction of a range
static inline f32 Mix(f32 value, f32 low, f32 high) {
    return value * (high - low) + low;
}

//! Gets the speed of a position pulled towards a target
static inline void Pull(f32& rSpeed, f32 position, f32 target, f32 rate,
                        f32 damping) {
    rSpeed += rate * (target - position);
    rSpeed *= damping;
}

//! Gets the angle of a direction
static inline f32 Angle(f32 side, f32 front) {
    return NW4R_MATH_FIDX_TO_RAD(nw4r::math::Atan2FIdx(side, front));
}

//! Moves a value towards a target by a fraction of the distance
static inline void Approach(f32& rValue, f32 target, f32 rate) {
    rValue += rate * (target - rValue);
}

//! Pulls a speed towards the target of its position
static inline void Accelerate(f32& rSpeed, f32 position, f32 target, f32 rate) {
    rSpeed += rate * (target - position);
}

//! Gets a value moved towards a target by a fraction of the distance
static inline f32 Near(f32 value, f32 target, f32 rate) {
    return value + rate * (target - value);
}

//! Whether the current player is in state 6, 10 or 11
static inline bool HasSpecialState() {
    u16 state = lbl_804BF8D0->mpCurrentPlayer->mUnk6C;
    return state == 6 || state == 10 || state == 11;
}

//! Sets one column of a map object matrix
static inline void SetColumn(f32* p, f32 x, f32 y, f32 z) {
    p[0] = x;
    p[1] = y;
    p[2] = z;
}

//! Raises a value by a step, up to a limit
static inline f32 StepUp(f32 value, f32 step, f32 limit) {
    f32 next = value + step;
    return next > limit ? limit : next;
}

//! Lowers a value by a step, down to a limit
static inline f32 StepDown(f32 value, f32 step, f32 limit) {
    f32 next = value - step;
    return next < limit ? limit : next;
}

//! Gets the matrix that draws a quad between two corners
static inline void CalcQuad(EGG::Screen* pScreen, nw4r::math::MTX34* pMtx,
                            f32 x1, f32 y1, f32 x2, f32 y2) {
    pScreen->CalcMatrixForDrawQuad(pMtx, x1, y1, nw4r::math::FAbs(x2 - x1),
                                   nw4r::math::FAbs(y2 - y1));
}

//! Sets the matrix of a map object and draws it
static inline void DrawPart(RPGolMapObjBase* pObj,
                            const nw4r::math::MTX34& rMtx) {
    SetColumn(&pObj->mMtx[0], rMtx._00, rMtx._10, rMtx._20);
    SetColumn(&pObj->mMtx[3], rMtx._01, rMtx._11, rMtx._21);
    SetColumn(&pObj->mMtx[6], rMtx._02, rMtx._12, rMtx._22);
    SetColumn(&pObj->mMtx[9], rMtx._03, rMtx._13, rMtx._23);
    fn_802904BC(pObj);
    fn_802902CC(pObj);
}

//! Sets a flag when a position is inside the hole
static inline void CheckHole(const nw4r::math::VEC3* pPos, bool& rDone) {
    const nw4r::math::VEC3* pPin = fn_80292294(lbl_804BF868);
    if (pPos->y < pPin->y) {
        f32 radius = fn_802B7448();
        nw4r::math::VEC2 diff(pPos->x - pPin->x, pPos->z - pPin->z);
        if (IsShorter(diff, radius)) {
            rDone = true;
        }
    }
}

//! Fades the shake of the bar out
static inline void FadeShake(RPGolPowerBar* pPowerBar) {
    pPowerBar->field_0x04 = Near(pPowerBar->field_0x04, 0.0f, 0.05f);
    pPowerBar->field_0x1B8 +=
        Mix(pPowerBar->field_0x1AC = Near(pPowerBar->field_0x1AC, 0.0f, 0.1f),
            0.03f, 0.1f);

    f32 wave = nw4r::math::SinRad(pPowerBar->field_0x1B8);

    if (pPowerBar->field_0x04 >= 0.1f) {
        pPowerBar->field_0x1B0 =
            5.0f * (pPowerBar->field_0x1AC * fn_802A3CF4(0.55f, wave));
    } else {
        pPowerBar->field_0x1B0 = 0.0f;
        pPowerBar->field_0x1B8 = 0.0f;
    }
}

extern "C" f32 fn_802A7C74(RPGolClub* pClub, u16 kind);
extern "C" void fn_802A9744(RPGolClub* pClub, u16 kind, f32 value);

/**
 * @brief Advances the power bar gauge
 */
extern "C" void fn_802908E8(void* pObj, u16 model, const char* pName, int a,
                            int b, int c, int d, int e, int f);
extern "C" void fn_80290588(void* pObj, u16 model, int a, const char* pName,
                            int b);
extern "C" void fn_8028FD84(void* pObj, void* pArg, u16* pColor);
extern "C" u16 lbl_804C4650;
extern "C" u16 lbl_804C4652;
extern "C" u16 lbl_804C4654;
extern "C" u16 lbl_804C4656;

//! Sets the frame of the texture animation on every panel of the bar
static inline void SetPanelFrame(f32 frame) {
    for (u32 i = 0; i < 8; i++) {
        sPanels[(u16)i].mpModel->GetModelAnm()->SetFrame(
            RPGrpModelAnm::Anm_TexPat, 0, frame);
    }
}

extern "C" f32 fn_802B2A40(RPGolPowerBar* pPowerBar, s32 flag);
extern "C" void fn_802B2740(RPGolPowerBar* pPowerBar,
                            const nw4r::math::VEC3* pVec);

/**
 * @brief Constructor
 */
RPGolPowerBar::RPGolPowerBar() : mRatios(0x20) {}

/**
 * @brief Sets the extended accelerometer parameters of every controller
 */
extern "C" void fn_802B4CB0() {
    for (int i = 0; i < 4; i++) {
        RPSysCoreController* pController =
            fn_802A0CA8(&lbl_804BF8D0->mPlayers[i]);

        pController->setExAccParam(1, lbl_804C46C4, lbl_804C480C);
        pController->setExAccParam(2, lbl_804C46C4, lbl_804C4724);
        pController->setExAccParam(3, lbl_804C46C4, lbl_804C4698);
    }
}

/**
 * @brief Sets the power bar's gauge geometry for the current TV mode
 */
extern "C" void fn_802B4BAC(RPGolPowerBar* pPowerBar) {
    if (lbl_804BF900->mIndex == 3) {
        pPowerBar->field_0x48 = -0.17453292f;
        pPowerBar->field_0x4C = 0.7853982f;
        pPowerBar->field_0x58 = 0.1f;
        pPowerBar->field_0x60 = 0.1f;
        pPowerBar->field_0x5C = 0.8f;
        pPowerBar->field_0x54 = 1.5707964f;
        pPowerBar->field_0x68 = 0.5f;
        pPowerBar->field_0x6C = 0.0f;
        pPowerBar->field_0x70 = 0.001f;
        pPowerBar->field_0x74 = 0.0016f;
        pPowerBar->field_0x78 = 0.0007f;
        pPowerBar->field_0x7C = 0.5f;
        pPowerBar->field_0x80 = -0.013f;
        pPowerBar->field_0x84 = 0.388889f;
        pPowerBar->field_0x88 = 0.46f;
    } else {
        pPowerBar->field_0x48 = -0.34906584f;
        pPowerBar->field_0x4C = 4.712389f;
        pPowerBar->field_0x58 = 0.08f;
        pPowerBar->field_0x60 = 0.3f;
        pPowerBar->field_0x5C = 0.4f;
        pPowerBar->field_0x54 = 4.712389f;
        pPowerBar->field_0x68 = 0.7f;
        pPowerBar->field_0x6C = 0.5235988f;
        pPowerBar->field_0x70 = 0.005f;
        pPowerBar->field_0x74 = 0.0008f;
        pPowerBar->field_0x78 = 0.01f;
        pPowerBar->field_0x7C = 0.3f;
        pPowerBar->field_0x80 = -0.003f;
        pPowerBar->field_0x84 = 0.5f;
        pPowerBar->field_0x88 = 0.5f;
    }

    pPowerBar->field_0x50 = 0.5f * pPowerBar->field_0x4C;
}

/**
 * @brief Resets the power bar and its panels
 */
extern "C" void fn_802B4AAC(RPGolPowerBar* pPowerBar, u8 arg) {
    pPowerBar->field_0xA8 = arg;
    fn_802B4BAC(pPowerBar);
    fn_802B4A14(pPowerBar);

    pPowerBar->field_0x1A4 = 0;
    pPowerBar->mSwing.mSpeed = lbl_804C4694;
    pPowerBar->mSwing.mBackward = lbl_804C4694;
    pPowerBar->mSwing.mForward = lbl_804C4694;
    pPowerBar->mSwing.mSide = lbl_804C4694;
    pPowerBar->mSwing.mDepth = lbl_804C4694;
    pPowerBar->field_0xC0 = lbl_804C4694;
    pPowerBar->field_0xC4 = lbl_804C4694;
    pPowerBar->mUnkC8.x = lbl_804C4694;
    pPowerBar->mUnkC8.y = lbl_804C4694;
    pPowerBar->mUnkC8.z = lbl_804C4694;
    pPowerBar->field_0xD4 = lbl_804C4694;
    pPowerBar->field_0xD8 = lbl_804C4694;
    pPowerBar->field_0xDC = lbl_804C4694;
    pPowerBar->mUnkE0.x = lbl_804C4694;
    pPowerBar->mUnkE0.y = lbl_804C4694;
    pPowerBar->mUnkE0.z = lbl_804C4694;
    pPowerBar->field_0x194 = lbl_804C4694;
    pPowerBar->field_0x198 = lbl_804C4694;

    fn_802B499C(pPowerBar);

    for (u16 i = 0; i < 8; i++) {
        sPanels[i].mpModel->GetModelAnm()->SetFrame(RPGrpModelAnm::Anm_TexPat,
                                                    0, lbl_804C4694);
    }

    pPowerBar->field_0x40 = 0;
    pPowerBar->field_0xC0 = lbl_804C4694;
    pPowerBar->field_0x04 = lbl_804C4694;
}

/**
 * @brief Clears the power bar's transient state
 */
extern "C" void fn_802B4A14(RPGolPowerBar* pPowerBar) {
    pPowerBar->mRatios.Fill(nw4r::math::VEC2(lbl_804C4694, lbl_804C4694));
    pPowerBar->field_0x08 = lbl_804C4694;
    pPowerBar->field_0x0C = lbl_804C4694;
    pPowerBar->field_0x18 = lbl_804C4694;
    pPowerBar->field_0x1C = lbl_804C4694;
    pPowerBar->field_0x20 = lbl_804C4694;
    pPowerBar->field_0x24 = lbl_804C4694;
    pPowerBar->field_0x28 = lbl_804C4694;
    pPowerBar->field_0x2C = lbl_804C4694;
    pPowerBar->field_0x30 = lbl_804C4694;
    pPowerBar->field_0x34 = lbl_804C4694;
    pPowerBar->field_0x3C = lbl_804C4694;
    pPowerBar->field_0x38 = lbl_804C4694;
    pPowerBar->field_0x8C = 0;
    pPowerBar->field_0x90 = 0;
    pPowerBar->field_0x94 = 0;
    pPowerBar->field_0x98 = lbl_804C4694;
}

/**
 * @brief Resets the power bar's gauge values
 */
extern "C" void fn_802B499C(RPGolPowerBar* pPowerBar) {
    pPowerBar->field_0x190 = 0;
    pPowerBar->field_0x1A0 = lbl_804C4694;
    pPowerBar->field_0x19C = lbl_804C4694;
    pPowerBar->field_0x1A8 = lbl_804C4694;
    pPowerBar->field_0x1BC = 0;
    pPowerBar->field_0x1AC = lbl_804C4694;
    pPowerBar->field_0x1B0 = lbl_804C4694;
    pPowerBar->field_0x1B4 = lbl_804C4694;
    pPowerBar->field_0x1B8 = lbl_804C4694;
    pPowerBar->field_0xEC = lbl_804C4694;
    pPowerBar->field_0xF0 = lbl_804C4694;
    pPowerBar->field_0xF4 = lbl_804C4694;
    pPowerBar->field_0x104 = lbl_804C4694;
    pPowerBar->field_0x188 = 0;
    pPowerBar->field_0x18C = 0;
    pPowerBar->field_0xFC = lbl_804C4694;
    pPowerBar->field_0x100 = lbl_804C4694;
    pPowerBar->field_0x14 = lbl_804C4698;
    pPowerBar->field_0xF8 = lbl_804C4694;
    pPowerBar->field_0x10 = lbl_804C4694;

    if (lbl_804BF900->mIndex != 3) {
        return;
    }

    pPowerBar->field_0x194 = lbl_804C4694;
    pPowerBar->field_0x198 = lbl_804C4694;
}

/**
 * @brief Resets the power bar to its initial values
 */
extern "C" void fn_802B4988(RPGolPowerBar* pPowerBar) {
    pPowerBar->field_0x40 = 1;
    pPowerBar->field_0x1B8 = lbl_804C4694;
}

/**
 * @brief Updates the power bar gauge from every controller sample
 *
 * @param pPowerBar Power bar
 * @param pCtrl Controller
 * @param pOut Output passed to the gauge update
 * @return Whether the gauge update hit on any sample
 */
extern "C" s32 fn_802B4794(RPGolPowerBar* pPowerBar, RPSysCoreController* pCtrl,
                           f32* pOut) {
    s32 sample = pCtrl->getReadLength();
    s32 result = 0;
    s32 hit;

    while (--sample >= 0) {
        EGG::CoreStatus* pStatus1 = pCtrl->getExCoreStatus(1, sample);
        EGG::CoreStatus* pStatus2 = pCtrl->getExCoreStatus(2, sample);
        EGG::CoreStatus* pStatus3 = pCtrl->getExCoreStatus(3, sample);

        fn_802B4474(pPowerBar, pStatus1);

        if (pStatus2->acc_value > pPowerBar->field_0x18) {
            pPowerBar->field_0x18 = pStatus2->acc_value;
        }
        if (pStatus2->acc_value > pPowerBar->field_0x1C) {
            pPowerBar->field_0x1C = pStatus2->acc_value;
        }

        pPowerBar->field_0x20 *= lbl_804C47C4;
        pPowerBar->field_0x24 *= lbl_804C47C4;
        pPowerBar->field_0x20 += pStatus2->acc_speed;
        pPowerBar->field_0x24 += pStatus2->acc_speed;
        if (pPowerBar->field_0x20 > pPowerBar->field_0x28) {
            pPowerBar->field_0x28 = pPowerBar->field_0x20;
        }
        f32 current = pPowerBar->field_0x24;
        if (current > pPowerBar->field_0x2C) {
            pPowerBar->field_0x2C = current;
        }

        f32 scale = pPowerBar->field_0x18 *
                    lbl_804BF900->mItems[lbl_804BF900->mIndex]->V12();

        f32 prop = pPowerBar->field_0x28 * scale;
        f32 value = pPowerBar->field_0x1C *
                    lbl_804BF900->mItems[lbl_804BF900->mIndex]->V12();
        f32 top = pPowerBar->field_0x2C * value;
        pPowerBar->field_0x98 = prop - pPowerBar->field_0x08;
        if (prop > pPowerBar->field_0x08) {
            pPowerBar->field_0x08 = prop;
        }
        if (top > pPowerBar->field_0x0C) {
            pPowerBar->field_0x0C = top;
        }

        hit = 0;
        if (fn_802B3BA0(pPowerBar, pStatus3, pOut) != 0 || result != 0) {
            hit = 1;
        }
        result = hit;
    }

    return result;
}

/**
 * @brief Updates the power bar from one controller sample
 *
 * @param pPowerBar Power bar
 * @param pStatus Controller status sample
 */
extern "C" void fn_802B4474(RPGolPowerBar* pPowerBar,
                            EGG::CoreStatus* pStatus) {
    EGG::Vector3f accel = pStatus->getAccel();

    if (pPowerBar->field_0xA8 != 0) {
        accel.x = -accel.x;
    }

    pPowerBar->mRatios.Push(nw4r::math::VEC2(accel.x, accel.y));

    nw4r::math::VEC2& rNew = pPowerBar->mRatios.GetPrevious(1);
    nw4r::math::VEC2& rOld = pPowerBar->mRatios.GetPrevious(11);

    nw4r::math::VEC2 v = Scaled(rNew + rOld, 0.5f);
    f32 length = Length(v);

    if (0.0f != length) {
        length = 1.0f / length;
        pPowerBar->field_0x38 = -v.y * length;
        pPowerBar->field_0x3C = v.x * length;
    }

    v.x = rNew.x - rOld.x;
    v.y = rNew.y - rOld.y;
    f32 cross = pPowerBar->field_0x38 * v.x + pPowerBar->field_0x3C * v.y;

    if (cross > pPowerBar->field_0x30) {
        pPowerBar->field_0x30 = cross;
    }
    if (cross < pPowerBar->field_0x34) {
        pPowerBar->field_0x34 = cross;
    }

    f32 absMax = EGG::Math<f32>::abs(pPowerBar->field_0x30);
    f32 absMin = EGG::Math<f32>::abs(pPowerBar->field_0x34);

    pPowerBar->field_0x8C = 0;

    if (absMax >= 0.15f) {
        if (absMax > absMin) {
            pPowerBar->field_0x8C = 2;
        }
        if (absMax < absMin) {
            pPowerBar->field_0x8C = 1;
        }
    }

    if (pPowerBar->field_0x98 < 0.0003f) {
        f32 value = pPowerBar->field_0x08;
        s32 limit = FrameLimit(4.0f, 30.0f, 0.1f, 0.15f, value);

        if (++pPowerBar->field_0x94 > limit) {
            pPowerBar->field_0x8C = 3;
        }
    } else {
        pPowerBar->field_0x94 = 0;
    }

    if (pPowerBar->field_0x8C > pPowerBar->field_0x90) {
        pPowerBar->field_0x90 = pPowerBar->field_0x8C;
    }
}

extern "C" u32 fn_802B439C(RPGolPowerBar* pPowerBar) {
    EGG::CoreStatus* pStatus =
        fn_802A0CA8(lbl_804BF8D0->mpCurrentPlayer)->getExCoreStatus(2, 0);
    nw4r::math::VEC3 accel = pStatus->getAccel();

    if (accel.z < 0.3f) {
        return 0;
    }
    if (accel.z > 1.2f) {
        return 0;
    }
    if (EGG::Math<f32>::abs(accel.x) > 0.5f) {
        return 0;
    }
    return pPowerBar->field_0xDC > 0.2f ? FALSE : TRUE;
}

/**
 * @brief Updates the direction and the angle of the club from one sample
 *
 * @param pPowerBar Power bar
 * @param pAccel Acceleration sample
 */
extern "C" void fn_802B3FF4(RPGolPowerBar* pPowerBar,
                            nw4r::math::VEC3* pAccel) {
    nw4r::math::VEC3 dir;
    f32 length = fn_8029605C(pAccel, &dir);

    pPowerBar->field_0xD8 = EGG::Math<f32>::abs(1.0f - length);

    if (!UpdateMax(pPowerBar->field_0xDC, pPowerBar->field_0xD8)) {
        pPowerBar->field_0xDC +=
            0.03f * (pPowerBar->field_0xD8 - pPowerBar->field_0xDC);
    }

    f32 blend = pPowerBar->field_0x60 /
                (1.0f + Curve(pPowerBar->field_0xD8, 0.0f, 2.0f, 0.0f, 10.0f,
                              pPowerBar->field_0x5C));

    Blend(pPowerBar->mUnkC8, dir, blend);
    fn_8029605C(&pPowerBar->mUnkC8, &pPowerBar->mUnkC8);

    f32 half = pPowerBar->field_0x50;
    f32 last = EGG::Math<f32>::abs(pPowerBar->field_0xD4);
    f32 angle = EGG::Math<f32>::abs(pPowerBar->field_0xC0);
    f32 mix;
    if (pPowerBar->field_0xD8 < 1.0f) {
        mix = Clamp(last, angle, Mix(pPowerBar->field_0xD8, last, angle));
    } else {
        mix = angle;
    }

    if (lbl_804BF900->mIndex == 3) {
        pPowerBar->mUnkE0.x = 1.0f;
        pPowerBar->mUnkE0.y = 0.0f;
        pPowerBar->mUnkE0.z = 0.0f;
    } else {
        f32 x = Remap(1.0f, 0.0f, 0.0f, half, mix);
        f32 y = Remap(0.0f, -1.0f, 0.0f, half, mix);
        pPowerBar->mUnkE0.x = x;
        pPowerBar->mUnkE0.y = y;
        pPowerBar->mUnkE0.z = 0.0f;
        fn_8029605C(&pPowerBar->mUnkE0, &pPowerBar->mUnkE0);
    }

    f32 roll;
    if (lbl_804BF900->mIndex == 3) {
        roll = Angle(-pPowerBar->mUnkC8.x, pPowerBar->mUnkC8.z);
    } else {
        roll = Angle(pPowerBar->mUnkC8.y, pPowerBar->mUnkC8.z);
    }

    if (roll > 0.0f && pPowerBar->field_0xD4 < -1.5707964f) {
        roll -= 6.2831855f;
    } else if (lbl_804BF900->mIndex != 3 && roll > 0.7853982f) {
        roll -= 6.2831855f;
    }

    f32 turn = pPowerBar->field_0x6C + roll;
    turn = turn > 0.0f ? 0.0f : -turn;
    f32 a = Remap(0.0f, pPowerBar->field_0x4C, 0.0f,
                  pPowerBar->field_0x4C - pPowerBar->field_0x6C, turn);
    f32 b = Remap(0.0f, pPowerBar->field_0x4C, pPowerBar->field_0x6C,
                  pPowerBar->field_0x4C, pPowerBar->field_0x50);

    f32 ratio =
        fn_802A3BF4(b / pPowerBar->field_0x4C, a / pPowerBar->field_0x4C);
    pPowerBar->field_0xD4 = Clamp(-pPowerBar->field_0x54, pPowerBar->field_0x48,
                                  -pPowerBar->field_0x4C * ratio);
}

/**
 * @brief Advances the bar by one controller sample
 *
 * @param pPowerBar Power bar
 * @param pStatus Controller status sample
 * @param pOut Gauge position to write
 * @return Whether the swing started
 */
extern "C" s32 fn_802B3BA0(RPGolPowerBar* pPowerBar, EGG::CoreStatus* pStatus,
                           f32* pOut) {
    s32 started = 0;

    nw4r::math::VEC3 accel = pStatus->getAccel();
    if (pPowerBar->field_0xA8 != 0) {
        accel.x = -accel.x;
    }

    fn_802B2740(pPowerBar, &accel);

    f32 delta = accel.x - pPowerBar->field_0xFC;
    if (delta > 0.0f && accel.x > 0.0f) {
        f32 angle = pPowerBar->field_0xC0;
        angle = EGG::Math<f32>::abs(angle);
        f32 depth = EGG::Math<f32>::abs(accel.z - 1.0f);
        f32 drag = 1.0f + Curve(depth, 0.0f, 2.0f, 0.0f, 6.0f, 0.8f);
        drag = drag + 4.0f * angle;
        pPowerBar->field_0x194 += (delta * pPowerBar->field_0x80) / drag;
    }
    pPowerBar->field_0xFC = accel.x;

    fn_802B3FF4(pPowerBar, &accel);

    switch (pPowerBar->field_0x1A4) {
    case 0:
        fn_802B36EC(pPowerBar, pOut);
        break;
    case 1:
    case 2:
    case 3:
        started = fn_802B2F90(pPowerBar, pOut);
        break;
    case 4: {
        f32 pull = 0.008f * pPowerBar->field_0xC0;
        pull = pull > 0.005f ? 0.005f : pull;
        pPowerBar->field_0x198 -= pull;
        pPowerBar->field_0x198 *= 0.9f;
        pPowerBar->field_0xC0 += pPowerBar->field_0x198;

        UpdateGauge(pPowerBar);
        *pOut = Remap(pPowerBar->field_0xF4, 0.5f, pPowerBar->field_0xF0, 0.5f,
                      pPowerBar->field_0xC4);
        fn_802B4A14(pPowerBar);

        f32 stop = lbl_804BF900->mIndex == 3 ? 0.0017453292f : 0.034906585f;
        if (pPowerBar->field_0xC0 < stop) {
            pPowerBar->field_0x1A4 = 0;
            fn_802B499C(pPowerBar);
        }

        FadeShake(pPowerBar);
        break;
    }
    }

    if (lbl_804BF900->mIndex == 3) {
        if (*pOut < pPowerBar->field_0x84) {
            *pOut = ClampedCurve(0.0f, pPowerBar->field_0x84, 0.0f,
                                 pPowerBar->field_0x84, *pOut,
                                 pPowerBar->field_0x68);
        } else {
            *pOut = ClampedCurve(pPowerBar->field_0x84, 1.0f,
                                 pPowerBar->field_0x84, 0.6f, *pOut, 0.2f);
        }
    }

    return started;
}

/**
 * @brief Advances the bar while the club is held at the ball
 *
 * @param pPowerBar Power bar
 * @param pOut Gauge position to write
 */
extern "C" void fn_802B36EC(RPGolPowerBar* pPowerBar, f32* pOut) {
    u16 kind = lbl_804BF8D0->mpCurrentPlayer->mUnk6C;

    if (pPowerBar->field_0x190 != 0) {
        if (pPowerBar->mSwing.mSpeed > -pPowerBar->field_0x70) {
            pPowerBar->field_0x190 = 0;
            pPowerBar->field_0x1A0 = 0.0f;
        } else {
            f32 decay;
            if (pPowerBar->field_0x08 < 0.1f) {
                decay = 0.0f;
            } else {
                decay = Clamp(0.95f, 0.99f,
                              Curve(pPowerBar->field_0x08, 0.1f, 0.15f, 0.95f,
                                    0.99f, 0.95f));
            }
            pPowerBar->field_0x18 *= decay;
            pPowerBar->field_0x08 *= decay;
            pPowerBar->field_0x20 *= decay;
            pPowerBar->field_0x28 *= decay;
        }
    } else if (pPowerBar->mSwing.mSpeed < -pPowerBar->field_0x70) {
        pPowerBar->field_0x190 = 1;
        pPowerBar->field_0x19C = 1.0f;
        pPowerBar->field_0x194 = 0.0f;
    }

    if (pPowerBar->field_0x190 != 0) {
        f32 delta = pPowerBar->mSwing.mBackward - pPowerBar->field_0x1A0;
        if (delta < 0.0f) {
            pPowerBar->field_0x1A0 = pPowerBar->mSwing.mBackward;
            f32 speed = EGG::Math<f32>::abs(pPowerBar->field_0x194);
            pPowerBar->field_0x194 +=
                pPowerBar->field_0x74 *
                (delta * Curve(speed, 0.0f, 0.002f, 1.0f, 0.05f, 0.75f));
        }
    }

    pPowerBar->field_0x198 += pPowerBar->field_0x194;
    pPowerBar->field_0x198 = Clamp(-0.06f, 0.12f, pPowerBar->field_0x198);
    pPowerBar->field_0x194 *= 0.99f;
    pPowerBar->field_0x19C *=
        Clamp(0.99f, 0.999f, Mix(pPowerBar->field_0xD8, 0.99f, 0.999f));

    Accelerate(pPowerBar->field_0x198, pPowerBar->field_0xC0,
               pPowerBar->field_0xD4,
               0.006f * fn_802A3CF4(0.3f, 1.0f - pPowerBar->field_0x19C));
    pPowerBar->field_0x198 *= Mix(pPowerBar->field_0x19C, 0.9f, 0.99f);

    if (pPowerBar->field_0xC0 + pPowerBar->field_0x198 <
            pPowerBar->field_0x48 ||
        pPowerBar->field_0x198 < 0.0f) {
        pPowerBar->field_0xC0 += pPowerBar->field_0x198;
    }

    fn_802B34FC(pPowerBar, kind);
    if (pPowerBar->field_0x8C == 3) {
        fn_802B4A14(pPowerBar);
    }

    UpdateGauge(pPowerBar);

    if (lbl_804BF900->mIndex == 3) {
        *pOut = pPowerBar->field_0xC4;
    } else {
        if (pPowerBar->field_0xC4 < pPowerBar->field_0x84) {
            *pOut = Curve(pPowerBar->field_0xC4, 0.0f, pPowerBar->field_0x84,
                          0.0f, pPowerBar->field_0x84, pPowerBar->field_0x68);
        } else {
            *pOut = Curve(pPowerBar->field_0xC4, pPowerBar->field_0x84, 1.0f,
                          pPowerBar->field_0x84, 1.0f,
                          1.0f - pPowerBar->field_0x68);
        }
    }

    if (pPowerBar->field_0x1A4 == 1) {
        pPowerBar->field_0xF0 = pPowerBar->field_0xC4;
        pPowerBar->field_0xF4 = *pOut;
    }

    FadeShake(pPowerBar);
}

extern "C" void fn_802B34FC(RPGolPowerBar* pPowerBar, u16 kind) {
    if (!UpdateMax(pPowerBar->field_0xEC,
                   EGG::Math<f32>::abs(pPowerBar->field_0xC0))) {
        pPowerBar->field_0xEC *= 0.99f;
    }
    f32 limit =
        ClampedCurve(pPowerBar->field_0x58, pPowerBar->field_0x7C,
                     EGG::Math<f32>::abs(pPowerBar->field_0x48),
                     pPowerBar->field_0x4C, pPowerBar->field_0xEC, 0.4f);
    if (!UpdateMax(pPowerBar->field_0x14, limit)) {
        Approach(pPowerBar->field_0x14, limit, pPowerBar->field_0xF8);
    }
    f32 rate = ClampedCurve(0.0001f, pPowerBar->field_0x78, 0.5f, 0.0f,
                            pPowerBar->field_0xDC, 0.1f);

    if (lbl_804BF900->mIndex == 3) {
        if (fn_802A7C74(lbl_804BF900, (int)kind) > pPowerBar->field_0x14) {
            rate = 0.00001f;
        }
    }

    pPowerBar->field_0xF8 = Mix(rate, pPowerBar->field_0xF8, 1.0f);

    if (pPowerBar->field_0x08 > pPowerBar->field_0x14) {
        pPowerBar->field_0x1A4 = 1;
        pPowerBar->field_0x104 = pPowerBar->field_0x08;
        pPowerBar->field_0x04 = 0.0f;

        fn_802A9744(lbl_804BF900, kind, pPowerBar->field_0x0C);
    }
}

/**
 * @brief Advances the bar while the club is swung
 *
 * @param pPowerBar Power bar
 * @param pOut Gauge position to write
 * @return Whether the ball is hit
 */
extern "C" s32 fn_802B2F90(RPGolPowerBar* pPowerBar, f32* pOut) {
    u16 kind = lbl_804BF8D0->mpCurrentPlayer->mUnk6C;
    s32 hit = 0;

    f32 range = pPowerBar->field_0x4C - 0.6981317f;
    f32 target = range * Clamp(0.0f, 1.0f, fn_802B2A40(pPowerBar, 0));

    Pull(pPowerBar->field_0x198, pPowerBar->field_0xC0, target, 0.005f, 0.92f);
    pPowerBar->field_0xC0 += pPowerBar->field_0x198;

    switch (pPowerBar->field_0x1A4) {
    case 1:
        break;
    case 2: {
        bool done = false;

        if (pPowerBar->field_0x18C % 5 == 0) {
            pPowerBar->field_0x108[pPowerBar->field_0x188++] =
                pPowerBar->field_0x0C;
        }
        pPowerBar->field_0x18C++;

        f32 power = fn_802B2A40(pPowerBar, 0);
        s32 limit = FrameLimit(75.0f, 100.0f, lbl_804C44AC, 1.0f, power);
        if (pPowerBar->field_0x18C > limit) {
            done = true;
        }
        if (pPowerBar->field_0x8C == 3) {
            done = true;
        }

        RPGolSimulateManagerObj* pBall = lbl_804BF890->pCurrent;
        if (pBall->field_5C != 0) {
            CheckHole(pBall->mpUnk4C, done);
        }

        if (done) {
            pPowerBar->field_0x18C = 0;
            pPowerBar->field_0x1A4 = 3;
            pPowerBar->field_0x10 = pPowerBar->field_0x0C;
        }
        break;
    }
    case 3:
        if (++pPowerBar->field_0x18C == 1 &&
            (u32)(lbl_804BF8C4->field_94 - 9) <= 3 && !IsMode3() &&
            lbl_804BF8D0->mpCurrentPlayer->mUnk6C == 15 &&
            lbl_804BF900->mIndex == 0 &&
            lbl_804BF890->pCurrent->field_5C != 0) {
            f32 power = fn_802B2A40(pPowerBar, 0);
            if (0.9f < power && power < 1.0f) {
                RPSndAudioMgr::instance()->startSystemSe(0x7EU);
            }
        }

        if (pPowerBar->field_0x18C > 0x46 && pPowerBar->field_0x40 == 0) {
            pPowerBar->field_0x1A4 = 4;
            pPowerBar->field_0x198 = 0.0f;
        }
        break;
    }

    UpdateGauge(pPowerBar);
    *pOut = Remap(pPowerBar->field_0xF4, 1.0f, pPowerBar->field_0xF0, 1.0f,
                  pPowerBar->field_0xC4);

    if (pPowerBar->field_0x1A4 == 1 && *pOut > pPowerBar->field_0x88) {
        pPowerBar->field_0x1A4 = 2;
        hit = 1;
        pPowerBar->field_0x18C = 0;
    }
    if (pPowerBar->field_0x1A4 == 4) {
        pPowerBar->field_0xF0 = pPowerBar->field_0xC4;
        pPowerBar->field_0xF4 = *pOut;
    }

    f32 full = fn_802A7C50();
    f32 power = fn_802B2A40(pPowerBar, 0);
    if (power > full) {
        pPowerBar->field_0x1A8 =
            lbl_804BF900->mItems[lbl_804BF900->mIndex]->V3(full, power, kind);
        pPowerBar->field_0x1A8 = pPowerBar->field_0x1A8 > lbl_804BE880
                                     ? lbl_804BE880
                                     : pPowerBar->field_0x1A8;
        if (pPowerBar->field_0x1BC == 0) {
            s32 way = 2;
            if (pPowerBar->field_0x18C & 1) {
                way = 1;
            }
            pPowerBar->field_0x1BC = way;
        }
    } else {
        pPowerBar->field_0x1BC = 0;
        pPowerBar->field_0x1A8 = 0.0f;
    }

    fn_802B2AB4(pPowerBar);
    return hit;
}

/**
 * @brief Updates the fill and the shake of the bar during a swing
 *
 * @param pPowerBar Power bar
 */
extern "C" void fn_802B2AB4(RPGolPowerBar* pPowerBar) {
    f32 power = fn_802B2A40(pPowerBar, 0);
    if (power > 1.0f) {
        power = Remap(1.03f, 1.25f, 1.0f, 1.25f, power);
    }

    f32 last = pPowerBar->field_0x04;
    f32 edge = lbl_804BF900->mIndex == 3 ? 0.1f : 0.08f;
    pPowerBar->field_0x04 =
        Near(pPowerBar->field_0x04, power, power <= edge ? 0.01f : 0.05f);

    f32 full = fn_802A7C50();
    f32 excess = pPowerBar->field_0x04 >= full ? pPowerBar->field_0x1A8 : 0.0f;
    if (excess > 0.0f) {
        if (excess > 1.0f) {
            excess = LimitedRemap(1.0f, 1.5f, 1.0f, lbl_804BE880, excess);
        } else {
            excess = LimitedRemap(0.15f, 1.0f, 0.0f, 1.0f, excess);
        }
    }

    f32 shake = pPowerBar->field_0x1AC;
    pPowerBar->field_0x1AC = 0.1f * (excess - shake) + shake;

    if ((0.0f == shake && pPowerBar->field_0x1AC > 0.0f) ||
        (last < full && pPowerBar->field_0x04 >= full)) {
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            0x27U, 1 << lbl_804BF8D0->mpCurrentPlayer->mUnk84);
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            0x28U, 1 << lbl_804BF8D0->mpCurrentPlayer->mUnk84);
        fn_802A7BFC(lbl_804BF900);
        SetPanelFrame(1.0f);
    }

    if (lbl_804BF900->mIndex != 3) {
        pPowerBar->field_0x04 =
            pPowerBar->field_0x04 > 1.0f ? 1.0f : pPowerBar->field_0x04;
    }

    if (pPowerBar->field_0x04 >= 0.75f * full) {
        f32 step = Mix(pPowerBar->field_0x1AC, 0.03f, 0.1f);
        step = step > 0.1f ? 0.1f : step;

        if (pPowerBar->field_0x40 != 0) {
            if (pPowerBar->field_0x1BC == 0) {
                pPowerBar->field_0x1B4 = 0.0f;
            } else if (EGG::Math<f32>::abs(pPowerBar->field_0x1B8) <
                       10.995575f) {
                step *= ClampedCurve(
                    0.05f, 1.0f, 10.995575f, 0.0f,
                    EGG::Math<f32>::abs(pPowerBar->field_0x1B8), 0.85f);
                if (pPowerBar->field_0x1BC == 1) {
                    pPowerBar->field_0x1B8 += step;
                } else {
                    pPowerBar->field_0x1B8 -= step;
                }
            }
        } else {
            pPowerBar->field_0x1B8 += step;
        }

        pPowerBar->field_0x1B4 = nw4r::math::SinRad(pPowerBar->field_0x1B8);
        pPowerBar->field_0x1B0 =
            5.0f * (pPowerBar->field_0x1AC *
                    fn_802A3CF4(0.55f, pPowerBar->field_0x1B4));
    }

    if (pPowerBar->field_0x04 < 0.5f * full && pPowerBar->field_0x04 > last) {
        SetPanelFrame(0.0f);
    }
}

/**
 * @brief Returns the power bar's current gauge value
 *
 * @param flag Whether the gauge is being dragged
 */
extern "C" f32 fn_802B2A40(RPGolPowerBar* pPowerBar, s32 flag) {
    f32 value;

    switch (pPowerBar->field_0x1A4) {
    case 1:
        value = 0.0f;
        break;
    case 2:
        value = pPowerBar->field_0x0C;
        break;
    case 3:
        value = pPowerBar->field_0x10;
        break;
    default:
        value = pPowerBar->field_0x10;
        break;
    }

    u16 arg = lbl_804BF8D0->mpCurrentPlayer->mUnk6C;

    if (flag != 0 || pPowerBar->field_0x40 != 0) {
        return fn_802A7CD8(lbl_804BF900, arg, value);
    } else {
        return fn_802A8110(lbl_804BF900, arg, value);
    }
}

/**
 * @brief Updates the power bar gauge from the current swing
 *
 * @param pPowerBar Power bar
 * @param pVec Swing vector
 */
extern "C" void fn_802B2740(RPGolPowerBar* pPowerBar,
                            const nw4r::math::VEC3* pVec) {
    RPGolSwing* pSwing = &pPowerBar->mSwing;
    f32* pSide = &pSwing->mSide;
    f32* pForward = &pSwing->mForward;
    f32* pBackward = &pSwing->mBackward;
    f32* pSpeed = &pSwing->mSpeed;

    nw4r::math::VEC3 side;
    nw4r::math::VEC3 vec(pVec->x, pVec->y, 0.0f);
    f32 dot = nw4r::math::VEC3Dot(&vec, &pPowerBar->mUnkE0);
    nw4r::math::VEC3Scale(&side, &pPowerBar->mUnkE0, dot);
    nw4r::math::VEC3Sub(&side, &vec, &side);
    f32 cross = -dot;
    f32 length = nw4r::math::VEC3Len(&side);
    cross += 0.70710677f;

    f32 sideMove = length - *pSide;
    f32 depthMove = pVec->z - pSwing->mDepth;
    pSwing->mDepth = pVec->z;
    *pSide = length;

    BOOL positive = cross > 0.0f;

    nw4r::math::VEC2 move(depthMove, 2.2f * sideMove);
    cross *=
        LimitedCurve(0.0f, 0.2f, 0.0f, 0.2f, nw4r::math::VEC2Len(&move), 0.5f);
    *pForward *= 0.97f;
    *pBackward *= 0.95f;

    if (positive) {
        *pForward += cross / (1.0f + LimitedCurve(0.0f, 10.0f, 0.0f, 1.0f,
                                                  -*pBackward, 0.4f));
    } else {
        f32 drag =
            1.0f + LimitedCurve(0.0f, 20.0f, 0.0f, 1.0f, *pForward, 0.6f);
        drag *= LimitedCurve(0.03f, 1.0f, 0.0f, pPowerBar->field_0x50,
                             EGG::Math<f32>::abs(pPowerBar->field_0xC0), 0.1f);
        *pBackward += cross / drag;
        *pBackward = *pBackward < -12.0f ? -12.0f : *pBackward;
    }

    f32 sum = *pForward + *pBackward;
    f32 size =
        LimitedCurve(0.0f, 1.0f, 0.0f, 1.0f, EGG::Math<f32>::abs(sum), 0.3f);
    f32 sign = sum > 0.0f ? 1.0f : -1.0f;
    size = sign * size;
    *pSpeed *= 0.9f;
    *pSpeed += 0.1f * size;
}

/**
 * @brief Resets the power bar for a new shot
 */
extern "C" void fn_802B2644(RPGolPowerBar* pPowerBar) {
    fn_802B4BAC(pPowerBar);
    fn_802B4A14(pPowerBar);

    pPowerBar->field_0x1A4 = 0;
    pPowerBar->mSwing.mSpeed = lbl_804C4694;
    pPowerBar->mSwing.mBackward = lbl_804C4694;
    pPowerBar->mSwing.mForward = lbl_804C4694;
    pPowerBar->mSwing.mSide = lbl_804C4694;
    pPowerBar->mSwing.mDepth = lbl_804C4694;
    pPowerBar->field_0xC0 = lbl_804C4694;
    pPowerBar->field_0xC4 = lbl_804C4694;
    pPowerBar->mUnkC8.x = lbl_804C4694;
    pPowerBar->mUnkC8.y = lbl_804C4694;
    pPowerBar->mUnkC8.z = lbl_804C4694;
    pPowerBar->field_0xD4 = lbl_804C4694;
    pPowerBar->field_0xD8 = lbl_804C4694;
    pPowerBar->field_0xDC = lbl_804C4694;
    pPowerBar->mUnkE0.x = lbl_804C4694;
    pPowerBar->mUnkE0.y = lbl_804C4694;
    pPowerBar->mUnkE0.z = lbl_804C4694;
    pPowerBar->field_0x194 = lbl_804C4694;
    pPowerBar->field_0x198 = lbl_804C4694;

    fn_802B499C(pPowerBar);

    for (u16 i = 0; i < 8; i++) {
        sPanels[i].mpModel->GetModelAnm()->SetFrame(RPGrpModelAnm::Anm_TexPat,
                                                    0, lbl_804C4694);
    }

    pPowerBar->field_0x40 = 0;
    pPowerBar->field_0xC0 = lbl_804C4694;
    pPowerBar->field_0x04 = lbl_804C4694;
}

/**
 * @brief Creates both power bar effects
 */
extern "C" void fn_802B25D0() {
    lbl_804BF930 = new RPSysEffect(lbl_8038EE00 + 0x8A, 2, 0);
    lbl_804BF934 = new RPSysEffect(lbl_8038EE00 + 0x9B, 2, 0);
}

extern "C" void fn_802B240C() {
    RPGrpHandle model = RPGolResourceManager::createModel(
        lbl_8038EE00, RPGolResourceManager::EArchive_GameCommon);
    const char* pName = lbl_8038EE00 + 0x16;
    for (int i = 0; i < 8; i++) {
        fn_802908E8(&sPanels[i], model, pName, 1, 2, 1, 0, 0, 1);
        fn_80290588(&sPanels[i], model, 2, pName, 1);
        sPanels[i].mpModel->unk4 = 3;
    }

    model = RPGolResourceManager::createModel(
        lbl_8038EE00 + 0x2A, RPGolResourceManager::EArchive_GameCommon);

    fn_802908E8(&sCursor0, model, lbl_8038EE00 + 0x43, 1, 2, 1, 0x108, 0, 1);
    fn_802908E8(&sCursor1, model, lbl_8038EE00 + 0x43, 1, 2, 1, 0x108, 0, 1);

    sCursor0.mpModel->unk4 = 0;
    sCursor1.mpModel->unk4 = 1;

    u16 color[4] = {lbl_804C4650, lbl_804C4652, lbl_804C4654, lbl_804C4656};
    fn_8028FD84(&sCursor0, NULL, color);

    model = RPGolResourceManager::createModel(
        lbl_8038EE00 + 0x59, RPGolResourceManager::EArchive_GameCommon);

    fn_802908E8(&sFrame, model, lbl_8038EE00 + 0x71, 1, 2, 1, 0, 0, 1);
    fn_80290588(&sFrame, model, 2, lbl_8038EE00 + 0x71, 1);
    sFrame.mpModel->unk4 = 2;
}

/**
 * @brief Releases both power bar panels
 */
extern "C" void fn_802B23C8() {
    lbl_804BF930->create();
    lbl_804BF934->create();
}

/**
 * @brief Flags the power bar resources for release
 */
extern "C" void fn_802B23BC() {
    lbl_804BF938 = 1;
}

/**
 * @brief Kills and flushes both power bar effects
 */
extern "C" void fn_802B2350() {
    lbl_804BF930->forceKill();
    lbl_804BF934->forceKill();
    lbl_804BF930->update();
    lbl_804BF934->update();
}

/**
 * @brief Places the parts of the power bar and draws them
 */
extern "C" void fn_802B1F78(RPGolPowerBar* pPowerBar) {
    nw4r::math::MTX34 panels[8];
    nw4r::math::MTX34 frame;
    nw4r::math::MTX34 cursor1;
    nw4r::math::MTX34 cursor0;

    fn_802B1AA4(pPowerBar, panels, &frame, &cursor1, &cursor0);

    for (int i = 0; i < 8; i++) {
        DrawPart(&sPanels[i], panels[i]);
    }

    if (lbl_804BF938) {
        lbl_804BF938 = 0;
        lbl_804BF930->forceKill();
        lbl_804BF930->create();
    }
    lbl_804BF930->setMtx(frame);
    lbl_804BF934->setMtx(frame);
    lbl_804BF930->update();
    lbl_804BF934->update();

    DrawPart(&sCursor0, cursor0);
    DrawPart(&sCursor1, cursor1);

    f32 power = fn_802A7C50();
    f32 offset = 0.5f;
    if (pPowerBar->field_0xA8) {
        offset = HasSpecialState() ? 0.2f : 0.1f;
    }
    frame._03 += offset;
    frame._13 += 0.8f;

    int pattern;
    if (power > 0.875f) {
        pattern = 0;
    } else if (power > 0.625f) {
        pattern = 1;
    } else if (power > 0.375f) {
        pattern = 2;
    } else if (power > 0.125f) {
        pattern = 3;
    } else {
        pattern = 4;
    }
    sFrame.mpModel->GetModelAnm()->SetFrame(RPGrpModelAnm::Anm_TexPat, 0,
                                            pattern);
    DrawPart(&sFrame, frame);
}

/**
 * @brief Gets the matrices of the parts of the power bar
 */
extern "C" void fn_802B1AA4(RPGolPowerBar* pPowerBar,
                            nw4r::math::MTX34* pPanels,
                            nw4r::math::MTX34* pFrame,
                            nw4r::math::MTX34* pCursor1,
                            nw4r::math::MTX34* pCursor0) {
    s32 moving = fn_8028EDDC();
    bool wide = EGG::Screen::GetTVMode() == EGG::Screen::TV_MODE_WIDE;
    f32 x = wide ? (pPowerBar->field_0xA8 ? 60.3f : 51.3f) : 51.5f;
    f32 width = wide ? (pPowerBar->field_0xA8 ? 831.85f : 832.0f) : 608.0f;
    if (pPowerBar->field_0xA8) {
        x = width - x;
    }

    if (moving) {
        f32 t = fn_8028ED60();
        f32 from =
            HasSpecialState()
                ? (wide ? (pPowerBar->field_0xA8 ? 251.4f : 251.6f) : 140.0f)
                : (wide ? 196.0f : 51.5f);
        if (pPowerBar->field_0xA8) {
            from = width - from;
        }
        pPowerBar->field_0x44 = Mix(t, from, x);
    } else if (pPowerBar->field_0xA8) {
        pPowerBar->field_0x44 = StepUp(pPowerBar->field_0x44, 6.0f, x);
    } else {
        pPowerBar->field_0x44 = StepDown(pPowerBar->field_0x44, 6.0f, x);
    }

    f32 left = pPowerBar->field_0x44 - 8.3f;
    f32 right = pPowerBar->field_0x44 + 8.3f;
    f32 top = 174.0f;
    f32 bottom = 299.0f;
    f32 bend = 0.5f;

    f32 curve = EGG::Math<f32>::abs(pPowerBar->field_0x1B0);
    f32 growth = curve > 1.0f
                     ? nw4r::math::FExp(0.22222222f * nw4r::math::FLog(curve))
                     : 0.0f;
    f32 step = pPowerBar->field_0x04 / 8.0f;

    EGG::Screen* pScreen = lbl_804BF870->mpUnk10;
    f32 power = fn_802A7C50();
    f32 height = 16.0f;
    f32 full = bottom - height;
    f32 x1 = pPowerBar->field_0x44;
    f32 x2 = right + 8.3f;
    f32 low = bottom - height * power;
    f32 shift = 7.0f * (height * power);
    f32 y1 = low - shift;
    f32 y2 = full - shift;

    CalcQuad(pScreen, pFrame, x1, bottom, x2, full);
    pFrame->_11 = -pFrame->_11;
    CalcQuad(pScreen, pCursor1, x1, bottom, x2, low);
    pCursor1->_11 = -pCursor1->_11;
    CalcQuad(pScreen, pCursor0, x1, y1, x2, y2);
    pCursor0->_11 = -pCursor0->_11;

    left += 0.3f * 8.3f;
    right -= 0.3f * 8.3f;
    CalcQuad(pScreen, &pPanels[0], left, Mix(step, bottom, top), right, bottom);

    for (int i = 1; i < 8; i++) {
        bend *= growth;
        if (pPowerBar->field_0x1B0 > 0.0f) {
            bend = EGG::Math<f32>::abs(bend);
        } else {
            bend = -EGG::Math<f32>::abs(bend);
        }
        left += bend;
        right += bend;
        CalcQuad(pScreen, &pPanels[i], left, Mix(step * (i + 1), bottom, top),
                 right, Mix(step * i, bottom, top));
        if (pPanels[i]._11 > 0.0f) {
            pPanels[i]._01 =
                2.0f *
                (pPowerBar->field_0x04 * (-bend * pPowerBar->field_0x04)) /
                (step * pPanels[i]._11);
        }
    }
}

/**
 * @brief Advances the power bar state
 */
extern "C" void fn_802B1A34(RPGolPowerBar* pPowerBar) {
    switch (pPowerBar->field_0x1A4) {
    case 0:
        fn_802B4A14(pPowerBar);
        fn_802B499C(pPowerBar);
        break;
    case 1:
    case 2:
    case 3: {
        f32 value = pPowerBar->field_0x0C;
        pPowerBar->field_0x1A4 = 3;
        pPowerBar->field_0x18C = 0x46;
        pPowerBar->field_0x10 = value;
        break;
    }
    case 4:
        break;
    }
}

/**
 * @brief Tests whether the power bar is in its swing state
 */
extern "C" u32 fn_802B1A0C(RPGolPowerBar* pPowerBar) {
    u32 result = 0;

    if (pPowerBar->field_0x1A4 == 3 && pPowerBar->field_0x18C > 0x46) {
        result = 1;
    }

    return result;
}
