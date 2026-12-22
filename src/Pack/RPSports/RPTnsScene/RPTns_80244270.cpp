#include <types.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>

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

// TODO(fork): 78.07% registers: the loop induction variables and the saved
// registers are permuted; the distance vector's dead stack stores are missing.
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
        s32 found = 0;
        s32 entryIdx = pObj->mNumEntries - 1;
        Unk80244D28Entry* pEntry = &pObj->mEntry[entryIdx];

        do {
            if (pEntry->mUnk2C == 0 && pEntry->mUnk30 != 0) {
                f32 dy = pEntry->mUnk10 - pTarget->mUnk14;
                f32 dx = pEntry->mUnk0C - pTarget->mUnk10;

                if (dx * dx + dy * dy < threshold) {
                    pEntry->mUnk2C = (s32)pTarget;
                    found = 1;

                    Unk80244BF768* pCtx = lbl_804BF768;
                    void* pRecord = pCtx->mppPlayer[i + 1]->mpRecord;
                    EGG::CoreController* pCtrl =
                        EGG::CoreControllerMgr::instance()->getNthController(
                            pEntry->mPadIndex);

                    if (pCtrl->getCoreStatus()->getTrigger() &
                        EGG::cCORE_BUTTON_A) {
                        if (pEntry->mPadIndex == *(s32*)((u8*)pRecord + 8)) {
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
                            fn_80220C08(pCtx->mppPlayer, i, entryIdx + 1);
                            fn_80220BDC(pCtx->mppPlayer, i, 1);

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
        pTarget->mpUnk18 = (void*)(found != 0 ? 1 : 0);
    }
}
