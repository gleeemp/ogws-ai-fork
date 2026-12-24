#include <Pack/RPSports/RPGolScene/RPGol_802B4F2C.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>
#include <Pack/RPSports/RPGolScene/RPGolDrawManager.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayer.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

//! @brief Model name
extern const char* lbl_804BE888;
//! @brief Model name
extern const char* lbl_804BE890;
//! @brief Model name used when the check passes
extern const char* lbl_804BE898;
//! @brief Model name used when the check fails
extern const char* lbl_804BE894;
//! @brief Material name
extern const char* lbl_804BE88C;
//! @brief Byte written to the sub-object
extern u8 lbl_804C3F7A;

// Declarations of functions defined in other units
extern "C" u32 fn_8029D438(void);
extern "C" void fn_80290778(RPGolMapObjBase* pObj, void* pArg1, void* pArg2,
                            u16 model, const char* pName, int mode, u32 arg7,
                            u32 arg8, u32 arg9, u32 arg10);
extern "C" void fn_80290588(RPGolMapObjBase* pObj, u16 model, u32 anm,
                            const char* pName, u32 flag);
extern "C" nw4r::math::VEC3* fn_80292294(void* pArg);
extern "C" nw4r::math::VEC3* fn_802922EC(void* pArg);
extern "C" nw4r::math::VEC3* fn_8029CA4C();
extern "C" void fn_8029CAD8(f32* pValue);
extern "C" void fn_8029CAAC(f32* pValue);
extern "C" s32 fn_8029CB14();
extern "C" nw4r::math::VEC3* fn_80290F78();
extern "C" void fn_80295E44(const Vec* pVecA, f32 t, const Vec* pVecB,
                            Vec* pOut);
extern "C" void fn_802945F4(RPGolDrawManager* pObj, f32 value);
extern "C" f32 fn_80294620(RPGolDrawManager* pObj, f32 a, f32 b, f32 scale,
                           f32 min);

// Declarations of data defined in other units
extern "C" RPGolConfig* lbl_804BF8C4;
extern "C" void* lbl_804BF868;
extern "C" RPGolDrawManager* lbl_804BF870;
extern "C" RPGolPlayerManager* lbl_804BF8D0;

/**
 * @brief Stores one three-float row at the given destination
 * fabricated: the inlined helper is inferred from the call's argument order
 * (the same helper RPGol_802C7384.cpp writes as SetVec3)
 */
static inline void SetVec3(nw4r::math::VEC3& rDst, f32 x, f32 y, f32 z) {
    rDst.x = x;
    rDst.y = y;
    rDst.z = z;
}

/**
 * @brief Tests whether the counter has not exceeded its maximum
 *
 * @param pObj Object
 */
extern "C" s32 fn_802B5194(RPGolCameraB4F2C* pObj) {
    return pObj->mUnk4C <= 0x28;
}

/**
 * @brief Resets the counter and the timer
 *
 * @param pObj Object
 */
extern "C" void fn_802B51B0(RPGolCameraB4F2C* pObj) {
    f32 value = 1.0f;
    pObj->mUnk4C = 0;
    pObj->mUnk50 = value;
}

/**
 * @brief Sets the counter to its maximum
 *
 * @param pObj Object
 */
extern "C" void fn_802B51C4(RPGolCameraB4F2C* pObj) {
    pObj->mUnk4C = 0x28;
}

// TODO(fork): 99.28% registers: 7 of 180 instructions are left, all in the head.
// Retail keeps the config pointer of the mode test in r6 and the state in r5, so
// the play bool takes r5 and forces its reload of field_94 for the second
// compare; MWCC puts the pointer in r5 and both bools in r0 here. An earlier batch refuted
// BOOL, a menu-side BOOL, a hoisted isPlay, a GetMode() inline getter, and the
// `== 6 || == 10 || == 11` spelling, which MWCC compiles to a linear compare
// chain instead of retail's range fold (37 differ; the masked form stays).
/**
 * @brief Updates the camera interpolation from the current player and ball
 *
 * @param pObj Camera
 * @param arg Non-zero resets the camera instead
 */
extern "C" void fn_802B51D0(RPGolCameraB4F2C* pObj, u32 arg) {
    bool flag = true;
    bool isMenu = lbl_804BF8C4->field_94 == 4 || lbl_804BF8C4->field_94 == 7;
    if (!isMenu) {
        bool isPlay =
            lbl_804BF8C4->field_94 == 3 || lbl_804BF8C4->field_94 == 6;
        if (!isPlay) {
            flag = false;
        }
    }

    if (arg != 0) {
        pObj->mUnk48 = 0;
        pObj->mUnk50 = 0.0f;
        return;
    }

    RPGolSimulateManagerObj* pSim =
        ((RPGolSimulateManager*)lbl_804BF890)->pCurrent;
    nw4r::math::VEC3* pBall = pSim->mpUnk4C;
    nw4r::math::VEC3* pA = fn_80292294(lbl_804BF868);
    nw4r::math::VEC3* pCam = fn_8029CA4C();
    nw4r::math::VEC3 v8 = *fn_80290F78();
    RPGolPlayer* pPlayer = lbl_804BF8D0->mpCurrentPlayer;

    f32 d1 = PSVECSquareDistance((const Vec*)pA, (const Vec*)&v8);
    f32 n1 = nw4r::math::FSqrt(d1);
    f32 d2 = PSVECSquareDistance((const Vec*)pA, (const Vec*)pBall);
    f32 n2 = nw4r::math::FSqrt(d2);

    pObj->mUnk48 = n2 < 0.5f * n1;

    SetVec3(pObj->mpRow[0], 1.0f, 0.0f, 0.0f);
    SetVec3(pObj->mpRow[1], 0.0f, 0.0f, -1.0f);
    SetVec3(pObj->mpRow[2], 0.0f, 1.0f, 0.0f);

    f32 dz = pCam->z - v8.z;
    dz = dz > 0.0f ? dz : -dz;
    f32 dx = pCam->x - v8.x;
    dx = dx > 0.0f ? dx : -dx;
    pObj->mUnk54 = fn_80294620(lbl_804BF870, dx, dz, 1.5f, 1.3f);

    f32 dz2 = pA->z - pBall->z;
    dz2 = dz2 > 0.0f ? dz2 : -dz2;
    f32 dx2 = pA->x - pBall->x;
    dx2 = dx2 > 0.0f ? dx2 : -dx2;
    pObj->mUnk58 = fn_80294620(lbl_804BF870, dx2, dz2, 1.5f, 1.3f);

    if (!flag) {
        bool b = false;
        u32 mode = pPlayer->mUnk6C + 0xFFFA;
        if ((u16)mode <= 5 && ((1 << mode) & 0x31) != 0) {
            b = true;
        }
        if (b) {
            if (pPlayer->unk36 != 0) {
                pObj->mUnk50 = 1.0f;
            } else {
                pPlayer->unk36 = 1;
                pObj->mUnk50 = 0.0f;
            }
            goto done;
        }
    }
    pObj->mUnk50 = 0.0f;
done:
    pObj->mUnk4C = 0x29;
}

// TODO(fork): 98.51% registers: same mode-test colouring as fn_802B51D0 (retail
// keeps the config pointer in r5, so it reloads field_94 for the last compare),
// and the clamped timer is stored twice where retail stores it once.
/**
 * @brief Updates the camera every frame
 */
void RPGolCameraB4F2C::unk1C() {
    bool flag = true;
    bool isMenu = lbl_804BF8C4->field_94 == 4 || lbl_804BF8C4->field_94 == 7;
    if (!isMenu) {
        bool isPlay =
            lbl_804BF8C4->field_94 == 3 || lbl_804BF8C4->field_94 == 6;
        if (!isPlay) {
            flag = false;
        }
    }

    if (mUnk4C > 0x28) {
        return;
    }

    RPGolSimulateManagerObj* pSim =
        ((RPGolSimulateManager*)lbl_804BF890)->pCurrent;
    nw4r::math::VEC3* pBall = pSim->mpUnk4C;

    nw4r::math::VEC3 v24 = *fn_80292294(lbl_804BF868);
    nw4r::math::VEC3* pCam = fn_8029CA4C();
    nw4r::math::VEC3 v18 = *fn_802922EC(lbl_804BF868);

    if (!flag) {
        fn_8029CAD8(&v18.x);
    }

    if (pSim->field_5D == 0) {
        return;
    }

    if (mUnk48 != 0) {
        if (mUnk4C == 0) {
            mUnk50 += 0.025f;
            mUnk50 = mUnk50 > 1.0f ? 1.0f : mUnk50;

            if (mUnk50 < 1.0f) {
                mUnk4C = 1;
            }

            bool isNotZero = lbl_804BF8D0->mpCurrentPlayer->mUnk74 != 0.0f;
            if (!isNotZero && !fn_8029CB14()) {
                mpSoundActor->holdSound(
                    0x4c, 1 << lbl_804BF8D0->mpCurrentPlayer->mUnk84);
            }
        }

        mUnk4C--;
    }

    nw4r::math::VEC3 v0C;
    fn_80295E44((const Vec*)&v18, mUnk50, (const Vec*)pBall, (Vec*)&v0C);
    fn_80295E44((const Vec*)pCam, mUnk50, (const Vec*)&v24, (Vec*)&v24);

    nw4r::math::VEC3Lerp(mpPos, &v0C, &v24, 0.5f);
    mpPos->y = 5000.0f;

    f32 y = mUnk54;
    if (!flag) {
        fn_8029CAAC(&y);
    }

    f32 t = mUnk50;
    f32 prev = mUnk58;
    f32 d = y - prev;
    fn_802945F4(lbl_804BF870, y + (2.0f * t - 3.0f) * (t * (t * d)));
}

// TODO(fork): 93.10% scheduling: retail finishes the handle block's construction
// before storing the derived vtables; MWCC stores the primary one first.
/**
 * @brief Constructor
 */
RPGolCameraB4F2C::RPGolCameraB4F2C() {
    mState = 6;

    SetVec3(mpRow[0], 1.0f, 0.0f, 0.0f);
    SetVec3(mpRow[1], 0.0f, 0.0f, -1.0f);
    SetVec3(mpRow[2], 0.0f, 1.0f, 0.0f);
    SetVec3(*mpPos, 0.0f, 5000.0f, 0.0f);

    mpSoundActor = new RPGolPlayerSoundActor();
}

/**
 * @brief Destructor
 */
RPGolCameraB4F2C::~RPGolCameraB4F2C() {}

/**
 * @brief Creates and registers a model
 *
 * @param pObj Map object
 * @param pArg1 First argument
 * @param pArg2 Second argument
 */
extern "C" void fn_802B5638(RPGolMapObjBase* pObj, void* pArg1, void* pArg2) {
    RPGrpHandle model = RPGolResourceManager::createModel(
        lbl_804BE888, RPGolResourceManager::EArchive_GameCommon);

    fn_80290778(pObj, pArg1, pArg2, model, lbl_804BE88C, 0, 0, 1, 0, 0);
}

/**
 * @brief Creates, registers and configures a model
 *
 * @param pObj Map object
 * @param pArg1 First argument
 * @param pArg2 Second argument
 */
extern "C" void fn_802B56B8(RPGolMapObjBase* pObj, void* pArg1, void* pArg2) {
    const char* pName = fn_8029D438() ? lbl_804BE898 : lbl_804BE894;
    RPGrpHandle model = RPGolResourceManager::createModel(
        lbl_804BE890, RPGolResourceManager::EArchive_GameCommon);

    fn_80290778(pObj, pArg1, pArg2, model, pName, 0, 0, 1, 0, 0);
    fn_80290588(pObj, model, 0, pName, 1);
    pObj->mpModel->unk4 = lbl_804C3F7A;
}
