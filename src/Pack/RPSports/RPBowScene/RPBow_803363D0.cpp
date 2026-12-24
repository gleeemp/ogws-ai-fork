#include <Pack/RPSports/RPBowScene/RPBowScene.h>
#include <Pack/RPSports/RPBowScene/RPBowSceneObjects.h>
#include <Pack/RPSports/RPBowScene/RPBowSound.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPAudio.h>
#include <Pack/RPKernel.h>
#include <string.h>

// Declarations of functions defined in other units
extern "C" void fn_80206A10(nw4r::math::MTX34* pMtx, s32 arg1, u16 arg2);
extern "C" void fn_80206A30(nw4r::math::MTX34* pMtx, s32 arg);
extern "C" void fn_80206AE8(nw4r::math::MTX34* pMtx);
extern "C" void fn_801E7440(void* pObj);
extern "C" void fn_801E746C(void* pObj, u16 arg);
extern "C" void fn_801EE518(RPBowScene* pScene, s32 arg);
extern "C" void fn_801EE838(RPBowScene* pScene);
extern "C" void fn_801F5524(void* pObj, s32 arg1, s32 arg2);
extern "C" s32 fn_801F54B8(void* pObj);
extern "C" s32 fn_801F54FC(void* pObj);
extern "C" void fn_801F9150(void* pLayout, nw4r::math::MTX34* pMtx, s32 arg);
extern "C" s32 fn_801F93FC(void* pObj);
extern "C" void fn_80315990(s32 arg);
extern "C" void fn_803165D8(Bowling::SceneObjectManager* pMgr);
extern "C" void fn_8031641C(Bowling::SceneObjectManager* pMgr, u32 state);
extern "C" void fn_8031663C(Bowling::SceneObjectManager* pMgr,
                            RPGrpScreen* pScreen, RPGrpCamera* pCamera);
extern "C" void fn_80316B08(Bowling::SceneObjectManager* pMgr, s32 index,
                            u8 value);
extern "C" void fn_80316C04(Bowling::SceneObjectManager* pMgr, s32 value);
extern "C" f32 fn_8031B388(Unk803CA2C0* pCamera);
extern "C" f32 fn_8031B3C0(Unk803CA2C0* pCamera);
extern "C" void fn_8031B3F4(Unk803CA2C0* pCamera);
extern "C" void fn_8031C078(Unk803CA2C0* pCamera);
extern "C" void fn_8031EFE4(nw4r::math::MTX34* pOut,
                            Bowling::NpcLaneDataHolder* pData);
extern "C" void fn_8031F28C(Bowling::NpcLaneDataHolder* pData, f32 scale,
                            s32 arg);
extern "C" void fn_8031FCB4(nw4r::math::VEC3* pOut,
                            Bowling::NpcLaneDataHolder* pData);
extern "C" void fn_8031FDC4(Bowling::NpcLaneDataHolder* pData, s32 arg0,
                            s32 arg1);
extern "C" void fn_80320EF8(Unk803CA260* pAim);
extern "C" void fn_80320EFC(Unk803CA260* pAim);
extern "C" u32 fn_80322114(Unk803CA260* pAim);
extern "C" void fn_8032212C(Unk803CA260* pAim);
extern "C" void fn_80322B68(Unk803CA260* pAim, s32 arg, f32 f1, f32 f2);
extern "C" void fn_803231A4(Unk803CA260* pAim, BowPad* pPad,
                            Unk803CA2D0* pSwing, Bowling::LaneContext* pLane,
                            Bowling::NpcLaneDataHolder* pData, u8 arg, f32 f);
extern "C" void fn_8032AE54(Unk803CA200* pScore);
extern "C" void fn_8032F514(Bowling::Unk8032EA58* pDisplay);
extern "C" void fn_8032F6DC(Bowling::Unk8032EA58* pDisplay, RPBowScene* pScene,
                            Unk803CA200* pScore);
extern "C" void fn_8032F6F8(Bowling::Unk8032EA58* pDisplay);
extern "C" void fn_803305D8(Bowling::Unk8032EA58* pDisplay);
extern "C" void fn_8033A558(Bowling::LaneContext* pLane);
extern "C" void fn_8033FD0C(Unk803CA7C0* pDraw, s32 count);
extern "C" void fn_8033FE5C(Unk803CA7C0* pDraw, s32 index,
                            nw4r::math::MTX34* pMtx);
extern "C" void fn_803381DC(Bowling::LaneContext* pLane);
extern "C" s32 fn_80347778(BowPad* pPad);
extern "C" s32 fn_803477C0(BowPad* pPad);
extern "C" s32 fn_80347808(BowPad* pPad);
extern "C" s32 fn_80347898(BowPad* pPad);
extern "C" s32 fn_803478E0(BowPad* pPad);
extern "C" s32 fn_803479A8(BowPad* pPad);
extern "C" s32 fn_80347A38(BowPad* pPad);
extern "C" f32 fn_80347A80(BowPad* pPad);
extern "C" s32 fn_80347AC4(BowPad* pPad);
extern "C" u32 fn_80347B0C(BowPad* pPad);
extern "C" void fn_80347BA8(BowPad* pPad);
extern "C" void fn_80347C9C(BowPad* pPad, s32 arg);

namespace Bowling {
s32 fn_80324B10(LaneContext* pLane);
void fn_80324994(PinStatus* pPinStatus, LaneContext* pLane);
void fn_80327330(LaneContext* pLane, PinStatus* pPinStatus);
void ResetPinSetterState(LaneContext* pLane, u8 state);
} // namespace Bowling

extern "C" void fn_80335DB0(Unk803CA758* pThis);
extern "C" void fn_803363D0(Unk803CA758* pThis);
extern "C" void fn_80337204(Unk803CA758* pThis);

// Declarations of data defined in other units
extern f32 lbl_804BCE80[];
extern void* lbl_804BF708;
extern void* lbl_804BF740;

//! Whether the pad is swung hard or has any of its inputs on
static inline bool IsPadUsed(BowPad* pPad) { // fabricated
    if (fn_80347A80(pPad) > 250.0f) {
        return true;
    }

    return fn_803479A8(pPad) != 0 || fn_80347898(pPad) != 0 ||
           fn_80347808(pPad) != 0 || fn_803477C0(pPad) != 0 ||
           fn_80347778(pPad) != 0 || fn_803478E0(pPad) != 0 ||
           fn_80347A38(pPad) != 0;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80337EA0() {}

/**
 * @brief Returns one element of a global float array
 */
extern "C" f32 fn_80337E90() {
    return lbl_804BCE80[0x24];
}

/**
 * @brief Handles a state transition of this object
 *
 * @param pObj Unknown object
 * @param state New state
 * @param event Event that triggered the transition
 */
extern "C" void fn_8033758C(Unk803CA758* pObj, u32 state, int event) {
    if (event == 2) {
        fn_8031B3C0(pObj->mpCamera);
        fn_8031641C(pObj->mpSceneObjects, state);
    }

    if (state == 1 && event == 6) {
        fn_803165D8(pObj->mpSceneObjects);
        fn_803381DC(pObj->mpLane);

        if (pObj->mState == 2) {
            fn_80320EF8(pObj->mpAim);
        }
    }

    if (state == 4 && event == 3) {
        fn_8032F514(pObj->mpDisplay);
        fn_80320EFC(pObj->mpAim);
    }
}

/**
 * @brief Stores the given fields and creates an audio actor for the object
 *
 * @param pObj Unknown object
 */
extern "C" void
fn_803380DC(Unk803CA758* pObj, RPBowScene* pScene, BowPad* pPad,
            Bowling::SceneObjectManager* pSceneObjects,
            Bowling::Unk8032EA58* pDisplay,
            Bowling::NpcLaneDataHolder* pNpcLaneData, Unk803CA2C0* pCamera,
            Unk803CA200* pScore, Unk803CA260* pAim,
            Bowling::LaneContext* pLane, Unk803CA2D0* pSwing) {
    pObj->mpSceneObjects = pSceneObjects;
    pObj->mpDisplay = pDisplay;
    pObj->mpNpcLaneData = pNpcLaneData;
    pObj->mpCamera = pCamera;
    pObj->mpScore = pScore;
    pObj->mpAim = pAim;
    pObj->mpLane = pLane;
    pObj->mpSwing = pSwing;
    pObj->mpPad = pPad;
    pObj->mpScene = pScene;

    pObj->mpSoundActor = new RPBowSoundActor;
}

/**
 * @brief Initializes the lane state of this object
 *
 * @param pThis Unknown object
 */
extern "C" void fn_80337EA4(Unk803CA758* pThis, u32, u32 arg1, u8* arg2, u32 arg3,
                            u32 arg4, u32, u32 arg6) {
    if (fn_801F93FC(lbl_804BF740) == 0) {
        fn_80347BA8(pThis->mpPad);
    }

    if ((s32)arg4 >= 10) {
        arg4 = 9;
    }

    if (arg6 != 0) {
        pThis->mState = 0;
        pThis->mTimer = -1;
    } else {
        pThis->mState = 1;
        pThis->mTimer = -1;
    }

    pThis->mTimer = 0;

    s32 idx = fn_801F93FC(lbl_804BF740);
    Unk803CA200* pScore = pThis->mpScore;
    u32 value = pThis->mpPad->mField_0xC[idx];

    pScore->field_0x04 = 4;
    pScore->mBlockIndex = 0;
    memset(pScore->mBlocks, 0, sizeof(pScore->mBlocks));

    pScore->field_0x3CA = arg3;
    pScore->field_0x38C.Reset();
    pScore->field_0x3B4.pinBits[0] = -1;
    pScore->field_0x3B4.pinBits[1] = -1;
    pScore->field_0x3B4.pinBits[2] = -1;
    pScore->field_0x3B4.pinBits[3] = -1;
    pScore->field_0x3B4.pinCount = 10;
    pScore->field_0x3C8 = 0;
    pScore->field_0x3C9 = 0;
    pScore->field_0x3A0.pinBits[0] = -1;
    pScore->field_0x3A0.pinBits[1] = -1;
    pScore->field_0x3A0.pinBits[2] = -1;
    pScore->field_0x3A0.pinBits[3] = -1;
    pScore->field_0x3A0.pinCount = 10;
    pScore->field_0x3CC = arg4;
    pScore->field_0x3D8 = 0;
    pScore->field_0x3DC = value;

    pThis->mpScore->field_0x3D8 = fn_801F93FC(lbl_804BF740);
    pThis->mpLane->field_0x294C = 3;

    Bowling::fn_80327330(pThis->mpLane,
                         &pThis->mpScore->field_0x38C);
    Bowling::ResetPinSetterState(pThis->mpLane,
                                 0);
    fn_803305D8(pThis->mpDisplay);
    fn_8032F6DC(pThis->mpDisplay, pThis->mpScene,
                pThis->mpScore);
    fn_803231A4(pThis->mpAim, pThis->mpPad,
                pThis->mpSwing, pThis->mpLane,
                pThis->mpNpcLaneData, *arg2, 0.0f);
    fn_8031C078(pThis->mpCamera);

    pThis->field_0x3C = arg1;

    for (s32 i = 0; i < 4; i++) {
        fn_80316B08(pThis->mpSceneObjects, i, arg2[i]);
    }

    pThis->field_0x40 = arg2;
    pThis->field_0x44 = 3;
    pThis->field_0x48 = 0;
    pThis->field_0x4C = 0;
    fn_80316C04(pThis->mpSceneObjects, 1);

    pThis->mpSceneObjects->field_0x1F3 = 0;
    pThis->mpSceneObjects->entities.unkPtr_0x04->field_0x44 = 2;
    pThis->field_0x51 = 0;
    pThis->field_0x52 = arg6;
    f32 zero = 0.0f;
    pThis->field_0x58 = zero;
    pThis->field_0x54 = zero;
    pThis->field_0x68 = 0;
    pThis->mpLane->throwContext.flag_0xFB = 0;
    pThis->field_0x50 = 1;
}

/**
 * @brief Updates the lane state of this object each frame
 *
 * @param pThis Unknown object
 */
// TODO(fork): 99.96% registers: in the first block the ball pointer takes r27
// where retail has r28. Moving the ball, flag or matrix declarations and
// changing the flag's type leave it unchanged.
extern "C" void fn_80337204(Unk803CA758* pThis) {
    if (pThis->mTimer == 0) {
        Unk803CA200* pScore = pThis->mpScore;
        Unk803CA2C0* pCamera;
        s32 value = pScore->field_0x3CC;

        value = value >= 0 ? value
                           : pScore->mBlocks[pScore->mBlockIndex].mExtraCount;

        pCamera = pThis->mpCamera;

        pCamera->SetMode(8);

        pCamera->field_0x338 = value;

        pThis->mpDisplay->SetFlag(0x11, 1);

        fn_8031FDC4(pThis->mpNpcLaneData, 1, 0);

        pScore = pThis->mpScore;
        value = pScore->field_0x3CC;

        value = value >= 0 ? value
                           : pScore->mBlocks[pScore->mBlockIndex].mExtraCount;

        pThis->mpLane->field_0x294C = value + 3;
        Bowling::fn_80327330(pThis->mpLane, &pThis->mpScore->field_0x38C);
        Bowling::ResetPinSetterState(pThis->mpLane,
                                     0);
        fn_80347C9C(pThis->mpPad, fn_801F93FC(lbl_804BF740));
        pThis->mpNpcLaneData->field_0x08 = fn_801F93FC(lbl_804BF740);

        Bowling::RPBowActiveBall* pBall =
            pThis->mpSceneObjects->entities.balls[0];
        s32 idx = fn_801F93FC(lbl_804BF740);
        pBall->index = pThis->mpPad->mField_0xC[idx];

        RPSndAudioMgr* pSnd = RPSndAudioMgr::instance();

        const char* pName = "FANFARE_Training_Nagitaoshi";

        pSnd->startWaveSound(pName);
    }

    s32 flag = 0;

    if (fn_80347AC4(pThis->mpPad) != 0 &&
        pThis->mTimer > 10) {
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            "SE_TR_Common_Sports_DemoSkipButton",
            fn_80347B0C(pThis->mpPad));

        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            "SE_TR_Common_Sports_DemoSkipButton_TVSP",
            fn_80347B0C(pThis->mpPad));

        flag = 1;
    }

    if (pThis->mTimer == 0x258) {
        flag = 1;
    }

    if (flag != 0) {
        pThis->mState = 2;
        pThis->mTimer = -1;

        pThis->mpDisplay->SetFlag(0x11, 0);
        pThis->mpDisplay->SetFlag(0x7, 0);
    }

    fn_8031F28C(pThis->mpNpcLaneData, fn_8031B3C0(pThis->mpCamera), 0);

    nw4r::math::MTX34 mtx;
    fn_8031EFE4(&mtx, pThis->mpNpcLaneData);

    Bowling::LaneContext* pLane = pThis->mpLane;
    pLane->throwContext.ballMtx = mtx;
}

/**
 * @brief Advances the bowling play state machine and submits the pin and ball
 * transforms of this frame
 *
 * @param pThis Object of the mode selected in the scene
 * @return Whether the object reached state 8
 */
// TODO(fork): 96.12% layout: only the stack slot map is left. Retail's locals,
// top down, are the pin matrix at 0xd8, the ball copy at 0xa8, the case-1 matrix
// at 0x78, the case-5 one at 0x50, the identity at 0x20 and the vector at 0x14;
// ours packs pinMtx, case 1, case 5, ident, ball and vec in declaration order
// from 0xd8, so the ball copy lands at 0x18. The case-5 local is really an
// Unk80206A70 (its constructor, its value setter and its destructor are called
// on it), which would make that slot 0x28 instead of 0x30, but switching to it
// alone takes the score down: the ball copy has to sit second for the rest to
// fall into place, and MWCC reuses the pin slot when the copy is declared early
// (frame then 0x100 instead of 0x130). The draw loop also keeps the pin-matrix
// address in r31, retail keeps it in r31 across the loop and counts in r30.
extern "C" s32 fn_8033763C(Unk803CA758* pThis) {
    pThis->mpNpcLaneData->subData.field_0x14 = Bowling::gBowlingPhysicsData.field_1C;
    pThis->mpAim->mBlock.mField4E8 = Bowling::gBowlingPhysicsData.field_1C;

    pThis->mpLane->laneStateTarget = fn_80347B0C(pThis->mpPad);
    pThis->mpDisplay->field_0x7C = fn_80347B0C(pThis->mpPad);

    nw4r::math::MTX34 pinMtx;
    s32 flag = 0;
    if (fn_801F54FC(pThis->mpScene->mpUnk6C) != 0 ||
        fn_801F54B8(pThis->mpScene->mpUnk6C) != 0) {
        flag = 1;
    }

    pThis->mpLane->throwContext.flag_0xFB = 0;

    if (flag != 0) {
        switch (pThis->mState) {
        case 0:
            fn_80337204(pThis);
            break;

        case 1: {
            if (pThis->mTimer == 0) {
                pThis->mpCamera->SetMode(2);

                fn_8031FDC4(pThis->mpNpcLaneData, 0, 1);
                pThis->mpLane->throwContext.throwState = 0;

                pThis->mpDisplay->SetFlag(0xC, 1);

                fn_80347C9C(pThis->mpPad, fn_801F93FC(lbl_804BF740));
                pThis->mpNpcLaneData->field_0x08 = fn_801F93FC(lbl_804BF740);

                Bowling::RPBowActiveBall* pBall =
                    pThis->mpSceneObjects->entities.balls[0];
                s32 idx = fn_801F93FC(lbl_804BF740);
                pBall->index = pThis->mpPad->mField_0xC[idx];

                pThis->field_0x50 = 1;
            }

            if (pThis->mpDisplay->field_0x00.mFlags[0x22] != 0) {
                pThis->mpDisplay->SetFlag(0xC, 0);
                pThis->mState = 1;
                pThis->mTimer = -1;
            }

            fn_8031F28C(pThis->mpNpcLaneData, fn_8031B3C0(pThis->mpCamera), 0);

            nw4r::math::MTX34 mtx;
            fn_8031EFE4(&mtx, pThis->mpNpcLaneData);
            pThis->mpLane->throwContext.ballMtx = mtx;
            break;
        }

        case 2:
            fn_803363D0(pThis);
            break;

        case 3: {
            if (pThis->mTimer == 0) {
                pThis->mpDisplay->SetFlag(0x8, 1);
                pThis->field_0x64 = 0;
                RPSndAudioMgr::instance()->startSystemSe(0x87u);
            }

            if (pThis->mTimer > 0x41) {
                if (fn_80347AC4(pThis->mpPad) != 0) {
                    pThis->mpDisplay->SetFlag(0x8, 0);

                    if (pThis->field_0x64 == 0) {
                        RPSndAudioMgr::instance()->startSystemSe(0x88u);
                        pThis->field_0x64++;
                    }
                }

                if (pThis->mpDisplay->field_0x00.mFlags[0x22] != 0) {
                    pThis->mState = 2;
                    pThis->mTimer = -1;
                    pThis->mpDisplay->SetFlag(0x8, 0);
                }
            }

            fn_8031F28C(pThis->mpNpcLaneData, fn_8031B3C0(pThis->mpCamera), 0);
            break;
        }

        case 4:
            fn_80335DB0(pThis);
            break;

        case 5: {
            if (pThis->mTimer == 0) {
                fn_8032AE54(pThis->mpScore);

                if (pThis->field_0x52 != 0) {
                    nw4r::math::MTX34 mtx;
                    fn_80206AE8(&mtx);
                    fn_80206A10(&mtx, 0,
                                (u16)pThis->mpScore->mBlocks[0].mScore);
                    fn_801F9150(lbl_804BF740, &mtx, fn_801F93FC(lbl_804BF740));
                    fn_801EE838(pThis->mpScene);
                    fn_80206A30(&mtx, -1);
                } else if (lbl_804BF708 != NULL) {
                    fn_801E746C(lbl_804BF708,
                                (u16)pThis->mpScore->field_0x3E0);
                    fn_801E7440(lbl_804BF708);
                }
            }
            break;
        }

        case 6: {
            if (pThis->mTimer == 0) {
                pThis->mpDisplay->SetFlag(0xF, 1);
                fn_80347C9C(pThis->mpPad, 0);
            }

            s32 flag2 = 0;
            if (fn_80347AC4(pThis->mpPad) != 0 && pThis->mTimer > 0x78) {
                flag2 = 1;
            }

            if (flag2 != 0) {
                pThis->mpDisplay->SetFlag(0xF, 0);
                pThis->mState = 8;
                pThis->mTimer = -1;
            }
            break;
        }

        case 7: {
            if (pThis->mTimer == 0) {
                pThis->mpDisplay->SetFlag(0x1D, 1);
            } else {
                if (pThis->mpDisplay->field_0x00.mFlags[0x22] != 0) {
                    pThis->mpDisplay->SetFlag(0x1D, 0);
                    pThis->mState = 6;
                    pThis->mTimer = -1;
                }
            }
            break;
        }
        }

        pThis->mTimer++;
    } else {
        fn_8031F28C(pThis->mpNpcLaneData, fn_8031B3C0(pThis->mpCamera), 0);
    }

    if (pThis->mState <= 5) {
        pThis->mpSoundActor->holdSound((unsigned int)0x3B);
    }

    if (pThis->mState == 6 || pThis->mState == 7) {
        fn_80315990(1);
    } else {
        fn_80315990(0);
    }
    fn_8033A558(pThis->mpLane);

    Bowling::LaneContext* pLane = pThis->mpLane;
    Unk803CA7C0* pDraw = pThis->mpSceneObjects->entities.unkPtr_0x10;

    s32 count = 0;
    for (s32 i = 0; i < 100; i++) {
        u8 active = i >= pThis->mpLane->pinCount
                        ? 0
                        : pThis->mpLane
                              ->pPinManager->pPinBodies[i]
                              ->isActive;

        if (active == 0) {
            continue;
        }

        nw4r::math::MTX34 ident;
        if (i >= pThis->mpLane->pinCount) {
            PSMTXIdentity(ident);
            pinMtx = ident;
        } else {
            Bowling::PinPhysicsBody* pPin =
                pThis->mpLane->pPinManager->pPinBodies[i];

            f32 t01, t02, t03, t10, t11, t12, t13, t20, t21, t22, t23;
            t23 = pPin->position.z;
            t22 = pPin->basisZ.z;
            t21 = pPin->basisY.z;
            t20 = pPin->basisX.z;
            t13 = pPin->position.y;
            t12 = pPin->basisZ.y;
            t11 = pPin->basisY.y;
            t10 = pPin->basisX.y;
            t03 = pPin->position.x;
            t02 = pPin->basisZ.x;
            t01 = pPin->basisY.x;

            pinMtx.m[0][0] = pPin->basisX.x;
            pinMtx.m[0][1] = t01;
            pinMtx.m[0][2] = t02;
            pinMtx.m[0][3] = t03;
            pinMtx.m[1][0] = t10;
            pinMtx.m[1][1] = t11;
            pinMtx.m[1][2] = t12;
            pinMtx.m[1][3] = t13;
            pinMtx.m[2][0] = t20;
            pinMtx.m[2][1] = t21;
            pinMtx.m[2][2] = t22;
            pinMtx.m[2][3] = t23;
        }

        pThis->mpLane->VF_0x14();
        fn_8033FE5C(pDraw, count, &pinMtx);
        count++;
    }
    fn_8033FD0C(pDraw, count);

    Bowling::RPBowActiveBall* pBall =
        pThis->mpSceneObjects->entities.balls[0];
    nw4r::math::MTX34 ballMtx = pLane->throwContext.ballMtx;
    pBall->mtx = ballMtx;
    pBall->field_0x74 = Bowling::gBowlingPhysicsData.field_110;

    pBall->alpha = fn_8031B388(pThis->mpCamera);

    nw4r::math::VEC3 vec;
    fn_8031FCB4(&vec, pThis->mpNpcLaneData);
    Unk803CA2C0* pCamera = pThis->mpCamera;
    pCamera->state.field_0x00.x = vec.x;
    pCamera->state.field_0x00.y = vec.y;
    pCamera->state.field_0x00.z = vec.z;
    pCamera->state.field_0x0C.x = pLane->throwContext.ballMtx._03;
    pCamera->state.field_0x0C.y = pLane->throwContext.ballMtx._13;
    pCamera->state.field_0x0C.z = pLane->throwContext.ballMtx._23;
    fn_8031B3F4(pCamera);

    f32 scale = 0.5f * lbl_804BCE80[5];
    pThis->mpSceneObjects->entities.unkPtr_0x04->field_0x4C = scale;

    fn_8031663C(pThis->mpSceneObjects, pThis->mpCamera->pScreen,
                pThis->mpCamera);
    fn_8032F6F8(pThis->mpDisplay);

    return pThis->mState == 8;
}

/**
 * @brief Runs one frame of the bowling lane gameplay
 *
 * @param pThis Object of the mode selected in the scene
 */
// TODO(fork): 95.11% registers: what differs is the order the pin reset struct
// is stored to the stack, the load order and registers of the SetGuide call,
// and the registers of the roll bookkeeping at the end (retail keeps the score
// object in r4 and the rack block in r5).
extern "C" void fn_803363D0(Unk803CA758* pThis) {
    if (pThis->mTimer == 0) {
        pThis->mpCamera->SetMode(3);

        fn_803231A4(pThis->mpAim, pThis->mpPad, pThis->mpSwing,
                    pThis->mpLane, pThis->mpNpcLaneData,
                    pThis->field_0x40[fn_801F93FC(lbl_804BF740)],
                    0.0f);

        pThis->mpAim->SetAim(pThis->field_0x54, pThis->field_0x58);

        fn_8031FDC4(pThis->mpNpcLaneData, 1, 0);

        pThis->mpLane->field_0x294C = pThis->mpScore->GetRollCount() + 3;

        Bowling::fn_80327330(pThis->mpLane, &pThis->mpScore->field_0x38C);
        Bowling::ResetPinSetterState(pThis->mpLane, 0);

        Bowling::LaneContext* pLane = pThis->mpLane;
        pLane->field_1EC4 = 0;
        pLane->field_1EC0 = 0;
        pThis->mpLane->field_0x29D8 = 1;

        fn_80347C9C(pThis->mpPad, fn_801F93FC(lbl_804BF740));
        pThis->field_0x5C = 0;

        if (pThis->field_0x50 != 0) {
            pThis->mpDisplay->SetFlag(0x1C, 1);
            pThis->mpPad->mEnabled = 0;
        } else {
            pThis->mpDisplay->SetFlag(0xD, 1);
            RPSndAudioMgr::instance()->startStreamUnsigned(0x42);
            RPSndAudioMgr::instance()->getWaveSoundHandle()->Stop(0x19);

            pThis->mpLane->field_0x2951 = 0;
            pThis->mpLane->field_0x2950 = 0;
            pThis->mpCamera->state.field_0xB8 = 0;
            pThis->field_0x30 = 0;
            Bowling::PinStatus reset;
            reset.pinCount = 0xA;
            reset.pinBits[0] = reset.pinBits[1] = reset.pinBits[2] =
                reset.pinBits[3] = 0;
            pThis->mpLane->pinFlags = reset;
        }
    } else if (pThis->field_0x50 != 0 &&
               pThis->mpDisplay->field_0x00.mFlags[0x22] != 0) {
        pThis->mpDisplay->SetFlag(0x1C, 0);
        pThis->mpDisplay->SetFlag(0xD, 1);
        pThis->mpPad->mEnabled = 1;
        pThis->field_0x50 = 0;
        RPSndAudioMgr::instance()->getWaveSoundHandle()->Stop(0x19);
    }

    fn_80322B68(pThis->mpAim, 1, 0.5f * lbl_804BCE80[5], 0.6f);

    pThis->field_0x54 = pThis->mpAim->mBlock.mUnk4F0;
    pThis->field_0x58 = pThis->mpAim->mBlock.mField4EC;
    pThis->mpNpcLaneData->subData.field_0x18 = pThis->mpAim->mBlock.mField4EC;
    pThis->mpCamera->state.field_0x20 = pThis->mpAim->mBlock.mField4EC;
    pThis->mpNpcLaneData->subData.field_0x1C = pThis->mpAim->mBlock.mUnk4F0;
    pThis->mpCamera->state.field_0x1C = pThis->mpAim->mBlock.mUnk4F0;
    pThis->mpCamera->state.field_0x2C = pThis->mpAim->mBlock.mUnk50C;
    pThis->mpDisplay->field_0x00.field_2C[0] = pThis->mpAim->mBlock.mUnk50C;

    if (pThis->field_0x50 == 0) {
        pThis->mpDisplay->SetFlag(0xD, pThis->mpAim->mBlock.mUnk50C == 0);
    }

    if (fn_8031B3C0(pThis->mpCamera) > 0.02f || pThis->mTimer < 0xA) {
        fn_8031F28C(pThis->mpNpcLaneData, fn_8031B3C0(pThis->mpCamera), 0);
    }

    fn_8032212C(pThis->mpAim);

    if (pThis->mpAim->mBlock.mUnk4F8 != 0) {
        pThis->mpCamera->SetMode(4);

        pThis->mpDisplay->SetAimFlags(false, false);
        fn_801EE518(pThis->mpScene, 0);
    } else if (pThis->field_0x50 == 0) {
        pThis->mpDisplay->SetAimFlags(true, pThis->mpAim->mBlock.mUnk4F4 == 1);
    }

    if (pThis->mpAim->mBlock.mUnk4F9 != 0) {
        pThis->mpDisplay->SetFlag(0x3, 0);
        pThis->mpDisplay->SetFlag(0x2, 0);

        if (pThis->mpAim->mBlock.mUnk4FA != 0) {
            Unk803CA2C0* pCamera = pThis->mpCamera;
            pCamera->SetMode(5);
            pCamera->field_0x348 = 0;
            pThis->mState = 3;
            pThis->mTimer = -1;
            fn_801EE518(pThis->mpScene, 1);
        } else {
            s32 value = pThis->mpScore->GetRollCount();
            Unk803CA2C0* pCamera = pThis->mpCamera;
            pCamera->state.field_0x18 = 1.0f;
            pCamera->state.field_0x24 = value;
        }

        pThis->mpDisplay->SetFlag(0xD, 0);
    }

    Bowling::RPBowTrajectoryGuide* pTraj =
        pThis->mpSceneObjects->entities.trajectoryGuide;

    if (pThis->mTimer == 0) {
        pTraj->Reset();
    }

    Unk803CA260* pAim = pThis->mpAim;
    pTraj->SetGuide(pAim->mBlock.mUnk4F0, pAim->mBlock.mField4EC,
                    pAim->mBlock.mUnk4F4 == 1, pAim->mBlock.mUnk50C, 0.0f,
                    0.5f * lbl_804BCE80[5]);
    pTraj->mIsVisible =
        (pThis->mpAim->mBlock.mUnk4F8 == 0 && pThis->field_0x50 == 0);

    if (pThis->mpAim->mBlock.mUnk4F9 != 0) {
        pThis->mpDisplay->SetFlag(0x6, 0);
    } else {
        pThis->field_0x5C++;
        u8 anm = fn_80322114(pThis->mpAim);
        pThis->mpDisplay->field_0x00.field_2C[3] = anm;

        if ((s32)fn_80347A80(pThis->mpPad) == 0) {
            if (pThis->mpAim->mBlock.mUnk50C != 0) {
                pThis->field_0x5C = 0;
            }

            if (pThis->field_0x5C > 0x28 && pThis->mpAim->mBlock.mUnk4F8 == 0 &&
                pThis->field_0x50 == 0) {
                pThis->mpDisplay->SetFlag(0x6, 1);
            } else {
                pThis->mpDisplay->SetFlag(0x6, 0);
            }
        } else if (pThis->mpDisplay->field_0x00.mFlags[0x6] == 0) {
            BowPad* pPad = pThis->mpPad;
            if (IsPadUsed(pPad)) {
                pThis->field_0x5C = 0;
            }

            if (pThis->field_0x5C == 0x12C) {
                pThis->mpDisplay->SetFlag(0x6, 1);
            }
        } else if (pThis->field_0x5C > 0x186) {
            BowPad* pPad = pThis->mpPad;
            if (IsPadUsed(pPad)) {
                pThis->mpDisplay->SetFlag(0x6, 0);
                pThis->field_0x5C = 0;
            }
        }
    }

    s32 flag2 = 0;
    if (pThis->mpLane->throwContext.flag_0xF8 != 0) {
        flag2 = 1;
        fn_801EE518(pThis->mpScene, 1);
    }

    if (pThis->field_0x30 == 0 &&
        (pThis->mpLane->throwContext.flag_0xF9 != 0 || pThis->mpLane->throwContext.flag_0xA9 != 0 ||
         pThis->mpLane->throwContext.field_0x104 != 0)) {
        RPSndAudioMgr::instance()->getStreamHandle()->Stop(5);
        pThis->field_0x30 = 1;
    }

    if (Bowling::fn_80324B10(pThis->mpLane) != 0 ||
        pThis->mpLane->field_0x2950 != 0 || flag2 != 0) {
        fn_801EE518(pThis->mpScene, 1);

        if (pThis->field_0x30 == 0) {
            RPSndAudioMgr::instance()->getStreamHandle()->Stop(5);
        }

        pThis->mpDisplay->SetFlag(0xD, 0);

        Bowling::PinStatus pins;
        Bowling::PinStatus status;
        Bowling::fn_80324994(&status, pThis->mpLane);

        Unk803CA200* pScore = pThis->mpScore;
        Unk803CA200Block& rBlock = pScore->mBlocks[pScore->mBlockIndex];

        // TODO(fork): retail keeps a second copy of the status next to the
        // computed one, so the rack record is written from the copy.
        pins = status;

        if (pScore->field_0x3CA != 0) {
            pins.pinBits[3] = 0;
            pins.pinBits[2] = 0;
            pins.pinBits[1] = 0;
            pins.pinBits[0] = 0;
        }

        static_cast<Bowling::PinStatus&>(
            rBlock.mRacks[rBlock.mRackCount]) = pins;
        rBlock.mRackCount++;

        static_cast<Bowling::PinStatus&>(pScore->field_0x3A0) = pins;
        static_cast<Bowling::PinStatus&>(pScore->field_0x38C) = pins;
        pScore->field_0x3D0 = 0;
        pScore->field_0x3D1 = 0;

        if (pins.GetStandingPinCount() == 0) {
            pScore->field_0x3D0 = 1;
        }

        pScore->field_0x3D4 = pins.pinCount - pins.GetStandingPinCount();
        rBlock.mScore += pScore->field_0x3D4;

        if (pScore->field_0x3D0 != 0) {
            rBlock.mScore += pScore->field_0x3D4;
        }

        rBlock.mIsClear[rBlock.mRackCount - 1] = pScore->field_0x3D0;
        pScore->field_0x3C9 = 0;
        pScore->field_0x3C8 = 0;

        if (rBlock.mRackCount == 10) {
            pScore->field_0x38C.Reset();
            pScore->field_0x3B4.pinBits[0] = -1;
            pScore->field_0x3B4.pinBits[1] = -1;
            pScore->field_0x3B4.pinBits[2] = -1;
            pScore->field_0x3B4.pinBits[3] = -1;
            pScore->field_0x3B4.pinCount = 10;
            pScore->field_0x3C9 = 0;
            pScore->field_0x3C8 = 1;
            pScore->mBlockIndex++;
        } else {
            rBlock.mExtraCount++;
            pScore->field_0x3C9 = 1;

            s32 sum = 0;
            s32 count = rBlock.mExtraCount + 4;
            for (s32 i = 1; i <= count; i++) {
                sum += i;
            }

            pScore->field_0x38C.pinBits[0] = pScore->field_0x38C.pinBits[1] =
                pScore->field_0x38C.pinBits[2] =
                    pScore->field_0x38C.pinBits[3] = -1;
            pScore->field_0x38C.pinCount = sum;
        }

        static_cast<Bowling::PinStatus&>(pScore->field_0x3B4) =
            pScore->field_0x38C;

        Bowling::PinStatus status2;
        Bowling::fn_80324994(&status2, pThis->mpLane);
        pThis->mpLane->pinFlags = status2;

        s32 flag3 = 0;
        if (pThis->mpLane->field_0x2950 == 0) {
            flag3 = 1;
        } else if (pThis->mpScore->VF_0x18() == 0) {
            flag3 = flag2 != 0;
        }

        pThis->field_0x61 = flag3;
        pThis->mState = 4;
        pThis->mTimer = -1;
        pThis->field_0x51 = 0;

        if (pThis->mpScore->VF_0x10() != 0) {
            pThis->field_0x61 = 0;
            pThis->field_0x51 = 1;
        }

        if (pThis->field_0x51 != 0) {
            fn_801F5524(pThis->mpScene->mpUnk6C, 1, 1);
        }

        pThis->field_0x58 = 0.0f;
        pThis->field_0x54 = 0.0f;
    }

    if (pThis->mpLane->throwContext.field_0x104 != 0 && pThis->mpCamera->state.field_0xB8 == 0) {
        pThis->mpCamera->state.field_0xB8 = 1;
    }
}

/**
 * @brief Updates the lane's pin state machine and sound flags
 *
 * @param pThis Object the scene state machine drives
 */
extern "C" void fn_80335DB0(Unk803CA758* pThis) {
    if (pThis->mTimer == 0) {
        pThis->mpLane->field_0x29D8 = 0;

        if (pThis->field_0x61 == 0) {
            Bowling::LaneContext* pLane = pThis->mpLane;
            pLane->throwContext.flag_0xAC = 1;
            pLane->throwContext.flag_0x58 = 0;
            pLane->throwContext.field_0x104 = 0;
        }

        pThis->mpDisplay->SetFlag(7, 1);
        pThis->field_0x60 = 0;

        if (pThis->mpScore->VF_0x18() == 0) {
            pThis->mpDisplay->SetFlag(0x20, 1);
            pThis->field_0x60 = 1;
        }

        Bowling::LaneContext* pLane = pThis->mpLane;
        pLane->field_0x2951 = 0;
        pLane->field_0x2950 = 0;
        pThis->field_0x68 = 0;
    }

    Bowling::LaneContext* pLane = pThis->mpLane;
    if ((pLane->throwContext.flag_0xF9 != 0 && pThis->mTimer != 0 &&
         pThis->field_0x60 == 0) ||
        pLane->throwContext.field_0x104 > 0x5A) {
        pThis->mpDisplay->SetFlag(0x20, 1);
        if (pThis->field_0x51 != 0) {
            pThis->mpDisplay->SetFlag(0x1E, 1);
        }
    }

    Bowling::ResetPinSetterState(pThis->mpLane, 0);
    s32 flag = 0;

    if (pThis->field_0x61 != 0) {
        if (pThis->mTimer == 0) {
            pThis->mpDisplay->SetFlag(0x1A, 1);
            pThis->mpCamera->SetMode(6);
        }
        if (pThis->mTimer > 0xB4) {
            pThis->field_0x68 = 0xB4;
        }
    } else if (pThis->mpScore->GetPinStatus().GetStandingPinCount() == 0) {
        if (pThis->mTimer == 0) {
            pThis->mpCamera->SetMode(0xE);
            Bowling::ThrowContext& rThrow = pThis->mpLane->throwContext;
            rThrow.flag_0xAC = 1;
            rThrow.flag_0x58 = 0;
            rThrow.field_0x104 = 0;
            Bowling::LaneContext* pLane = pThis->mpLane;
            pLane->field_0x2951 = 0;
            pLane->field_0x2950 = 0;
            pThis->mpCamera->state.field_0xB8 = 0;
        }
        if (pThis->mTimer == 0x78) {
            Bowling::ThrowContext& rThrow = pThis->mpLane->throwContext;
            rThrow.flag_0xAC = 1;
            rThrow.flag_0x58 = 0;
            rThrow.field_0x104 = 0;
            Bowling::LaneContext* pLane = pThis->mpLane;
            pLane->field_0x2951 = 0;
            pLane->field_0x2950 = 0;
            pThis->mpCamera->SetMode(0xF);
            pThis->mpCamera->state.field_0xB8 = 0;
        }
        if (pThis->mTimer == 0xF0) {
            Bowling::ThrowContext& rThrow = pThis->mpLane->throwContext;
            rThrow.flag_0xAC = 1;
            rThrow.flag_0x58 = 0;
            rThrow.field_0x104 = 0;
            Bowling::LaneContext* pLane = pThis->mpLane;
            pLane->field_0x2951 = 0;
            pLane->field_0x2950 = 0;
            pThis->mpCamera->SetMode(0xD);
            pThis->mpCamera->state.field_0xB8 = 0;
        }
        if (pThis->mTimer > 0x168 && Bowling::fn_80324B10(pThis->mpLane) != 0 &&
            pThis->field_0x68 == 0) {
            pThis->field_0x68 = 1;
        }
    } else {
        if (pThis->mTimer == 0) {
            pThis->mpCamera->SetMode(0xD);
            Bowling::ThrowContext& rThrow = pThis->mpLane->throwContext;
            rThrow.flag_0xAC = 1;
            rThrow.flag_0x58 = 0;
            rThrow.field_0x104 = 0;
            Bowling::LaneContext* pLane = pThis->mpLane;
            pLane->field_0x2951 = 0;
            pLane->field_0x2950 = 0;
        }
        if (pThis->mTimer > 0x78 && Bowling::fn_80324B10(pThis->mpLane) != 0 &&
            pThis->field_0x68 == 0) {
            pThis->field_0x68 = 1;
        }
    }

    if (pThis->field_0x68 != 0) {
        pThis->field_0x68++;
        if (pThis->field_0x68 > 0x78) {
            flag = 1;
        }
        pThis->mpLane->throwContext.flag_0xFB = 1;
    }

    if (pThis->field_0x3C != 0) {
        flag = 0;
    }

    if (pThis->mTimer > 5 && fn_80347AC4(pThis->mpPad) != 0) {
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            "SE_TR_Common_Sports_DemoSkipButton", fn_80347B0C(pThis->mpPad));
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            "SE_TR_Common_Sports_DemoSkipButton_TVSP", fn_80347B0C(pThis->mpPad));
        flag = 1;
    }

    if (flag != 0) {
        if (pThis->mpScore->field_0x3C8 != 0) {
            pThis->mState = 5;
            pThis->mTimer = -1;
        } else if (pThis->mpScore->field_0x3C9 != 0) {
            pThis->mState = 1;
            pThis->mTimer = -1;
        } else {
            pThis->mState = 2;
            pThis->mTimer = -1;
        }
        pThis->field_0x48++;

        pThis->mpDisplay->SetFlag(7, 0);
        pThis->mpDisplay->SetFlag(0x1E, 0);
        pThis->mpDisplay->SetFlag(0x17, 0);
        pThis->mpDisplay->SetFlag(0x20, 0);
        pThis->mpDisplay->SetFlag(0x1A, 0);
    }

    if (pThis->mpLane->throwContext.field_0x104 != 0 && pThis->mpCamera->state.field_0xB8 == 0) {
        pThis->mpCamera->state.field_0xB8 = 1;
    }
}
