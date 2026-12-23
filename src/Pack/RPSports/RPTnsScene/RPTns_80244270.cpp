#include <types.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>

#include <Pack/RPKernel/RPSysLytAnmObj.h>

//! Per-player animation state object of the training scene
struct Unk80244270 {
    char unk00[0x18 - 0x0];      // at 0x0
    s32 mState;                  // at 0x18
    RPSysLytAnmObj* mpAnmObj[3]; // at 0x1c
    char unk28[0x2C - 0x28];     // at 0x28
};

// fabricated: starts the animation selected by the new state, backwards when
// returning to the off state
static inline void startAnm(Unk80244270* pObj) {
    if (pObj->mState == 0) {
        RPSysLytAnmObj* pAnm = pObj->mpAnmObj[pObj->mState];
        pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
        pObj->mpAnmObj[pObj->mState]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_Reset);
        pObj->mpAnmObj[pObj->mState]->setRate(-1.0f);
    } else {
        pObj->mpAnmObj[pObj->mState]->restart();
        pObj->mpAnmObj[pObj->mState]->setPlayMode(
            RPSysFrameCtrl::EPlayMode_OneTime);
        pObj->mpAnmObj[pObj->mState]->setRate(1.0f);
    }
}

/**
 * @brief Advances one player's animation state
 *
 * @param pObj Per-player animation state object
 * @param arg1 Whether the player matched
 * @param arg2 Whether the sound was played
 */
extern "C" s32 fn_80244270(Unk80244270* pObj, s32 arg1, s32 arg2) {
    s32 result = 0;

    switch (pObj->mState) {
    case 0:
        if (arg1 != 0) {
            if (arg2 != 0) {
                pObj->mState = 2;
                startAnm(pObj);
                result = 1;
            } else {
                pObj->mState = 1;
                startAnm(pObj);
            }
        }
        break;
    case 1:
        if (arg1 != 0) {
            if (arg2 != 0) {
                pObj->mState = 2;
                startAnm(pObj);
                result = 1;
            }
        } else {
            pObj->mState = 0;
            startAnm(pObj);
        }
        break;
    case 2:
        result = pObj->mpAnmObj[2]->isFinished() + 1;
        break;
    }

    return result;
}

/**
 * @brief Marks the target entry at the given index
 *
 * @param pObject Per-player display
 * @param index Index of the target entry
 */
extern "C" void fn_802449D4(Unk80244D28* pObject, s32 index) {
    pObject->mTarget[index].mUnk28 = 1;
}

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysController.h>

//! @brief Effect names, indexed by [flag][padIndex]
struct EffectNameTable {
    const char* pNames[2][4];
};

extern "C" void fn_80220C08(void* pObj, s32 index, s32 index2);
extern "C" void fn_80220BDC(void* pObj, s32 index, s32 value);
extern "C" void fn_8023EF1C(void* pObj, s32 value);
extern "C" s32 fn_8021CB1C(void* pObj);
extern "C" Unk80244BF768* lbl_804BF768;
extern EffectNameTable lbl_8038BFE0;
extern "C" const char* lbl_804C2EB8;
extern "C" const char* lbl_804C2EBC;

/**
 * @brief Spawns the effect shown when a cursor entry is matched or missed
 *
 * @param pObj Per-player display
 * @param index Target index
 * @param padIndex Controller index of the cursor entry
 * @param flag Whether the entry matched
 */
extern "C" void fn_802445D8(Unk80244D28* pObj, s32 index, s32 padIndex,
                            s32 flag) {
    f32 offset;
    Unk80244D28Target* pTarget;
    nw4r::math::VEC3 pos;
    const char* ppNames1[2];
    const char* pName;

    pTarget = &pObj->mTarget[index];
    offset = fn_8021CB1C(lbl_804BF768->mppPlayer[index + 1]) == 0
                 ? 10.0f
                 : (-10.0f);

    pos.x = pTarget->mUnk10 + offset;
    pos.y = pTarget->mUnk14;
    pos.z = 0.0f;

    EffectNameTable names = lbl_8038BFE0;

    ppNames1[0] = lbl_804C2EB8;
    ppNames1[1] = lbl_804C2EBC;

    if (padIndex >= 0) {
        pName = names.pNames[flag][padIndex];
    } else {
        pName = ppNames1[flag];
    }

    RPSysEffect effect(pName, 0, 0);
    effect.create();
    effect.setPos(pos);
    effect.update();
}

// TODO(fork): 90.48% registers: the loop locals (pEntry, pTarget, i, entryIdx,
// found) are colored one register off retail's, and the distance pair lands in
// f2/f1 swapped.
/**
 * @brief Matches the cursor entries to the target entries each player follows
 *
 * @param pObj Per-player display
 */
extern "C" void fn_8024471C(Unk80244D28* pObj) {
    if (pObj->mFlags & 0x8) {
        return;
    }

    for (s32 i = 3; i >= 0; i--) {
        Unk80244D28Target* pTarget = &pObj->mTarget[i];
        f32 threshold = (s32)pTarget->mpUnk18 == 1 ? 85.0f
                                                   : 75.0f;
        threshold *= threshold;
        s32 entryIdx = pObj->mNumEntries - 1;
        s32 found = 0;
        Unk80244D28Entry* pEntry = &pObj->mEntry[entryIdx];

        do {
            if (pEntry->mUnk2C == 0 && pEntry->mUnk30 != 0) {
                f32 dist[2];

                dist[0] = pEntry->mUnk10 - pTarget->mUnk14;
                dist[1] = pEntry->mUnk0C - pTarget->mUnk10;

                if (dist[0] * dist[0] + dist[1] * dist[1] <=
                    threshold) {
                    pEntry->mUnk2C = (s32)pTarget;
                    found = 1;

                    Unk80244D94Player** pPlayers = lbl_804BF768->mppPlayer;
                    void* pRecord = pPlayers[i + 1]->mpRecord;
                    EGG::CoreController* pCtrl =
                        EGG::CoreControllerMgr::instance()->getNthController(
                            pEntry->mPadIndex);

                    if (pCtrl->getCoreStatus()->getTrigger() &
                        EGG::cCORE_BUTTON_A) {
                        if (pEntry->mPadIndex == *(s32*)((u8*)pRecord + 8)) {
                            fn_80220C08(pPlayers, i, 0);
                            fn_80220BDC(pPlayers, i, 0);

                            if (RPSndAudioMgr::instance()->startSound(
                                    RPSndAudioMgr::instance()
                                        ->getSystemSeHandle(),
                                    0x15u)) {
                                RPSndAudioMgr::instance()->setRemote(
                                    1 << pEntry->mPadIndex);
                            }

                            if (RPSndAudioMgr::instance()->startSound(
                                    RPSndAudioMgr::instance()
                                        ->getSystemSeHandle(),
                                    0x16u)) {
                                RPSndAudioMgr::instance()->setRemote(0xF);
                            }

                            fn_802445D8(pObj, i, pEntry->mPadIndex, 1);
                        } else {
                            fn_80220C08(pPlayers, i, entryIdx + 1);
                            fn_80220BDC(pPlayers, i, 1);

                            if (RPSndAudioMgr::instance()->startSound(
                                    RPSndAudioMgr::instance()
                                        ->getSystemSeHandle(),
                                    0x13u)) {
                                RPSndAudioMgr::instance()->setRemote(
                                    1 << pEntry->mPadIndex);
                            }

                            if (RPSndAudioMgr::instance()->startSound(
                                    RPSndAudioMgr::instance()
                                        ->getSystemSeHandle(),
                                    0x14u)) {
                                RPSndAudioMgr::instance()->setRemote(0xF);
                            }

                            fn_802445D8(pObj, i, pEntry->mPadIndex, 0);
                        }
                    }
                }
            }

            pEntry--;
        } while (--entryIdx >= 0);

        fn_8023EF1C(
            *(void**)((u8*)lbl_804BF768->mppPlayer + 0x1E8 + i * 4),
            found);
        if (found != 0) {
            pTarget->mpUnk18 = (void*)1;
        } else {
            pTarget->mpUnk18 = (void*)0;
        }
    }
}
