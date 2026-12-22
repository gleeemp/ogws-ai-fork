#include <types.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <Pack/RPSports/RPSportsCommon/RPSysLytPlayerSelect.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

// Data defined in this unit
extern "C" u32 lbl_803857E8[4];
extern "C" const char lbl_803857F8[];
extern "C" f32 lbl_804C1E50;
extern "C" u16 sTVModeWidths__Q23EGG6Screen;
extern "C" u16 sTVModeHeights__Q23EGG6Screen;
extern "C" s32 sTVMode__Q23EGG6Screen;

// Functions defined in other units
extern "C" s32 fn_801C9764(void* pObj);
extern "C" void fn_801C9778(void* pObj, s32 value);
extern "C" s32 fn_801DB768(void* pObj, s32 idx);
extern "C" void fn_801DB97C(void* pObj, s32 idx, s32 value);

/**
 * @brief Pane the player-select cursor drives, as fn_801DC4F0 sees it
 *
 * fabricated: name and body; the fields are the ones the function reads.
 */
struct Unk801DC4F0Pane {
    u8 pad00[0x90];        // at 0x0
    f32 mUnk90;            // at 0x90
    u8 pad94[0xA0 - 0x94]; // at 0x94
    f32 mUnkA0;            // at 0xA0
};

/**
 * @brief Handles the player-select input and its sounds
 */
extern "C" void fn_801DC4F0(RPSysLytPlayerSelect* pThis, s32 arg) {
    u32 masks[4] = {lbl_803857E8[0], lbl_803857E8[1], lbl_803857E8[2],
                    lbl_803857E8[3]};
    u8* pCtrl = (u8*)RPSysCoreController::getActiveController();

    const u32* pMask = masks;
    for (s32 i = 0; i < 4; i++, pMask++) {
        if ((*(u32*)(pCtrl + 0x90C) & *pMask) == 0) {
            continue;
        }
        if (arg != 0) {
            return;
        }
        if (fn_801C9764(pThis->mpUnk20) != 0) {
            return;
        }
        fn_801C9778(pThis->mpUnk20, 1);

        Unk801DC4F0Pane* pPane =
            (Unk801DC4F0Pane*)(u32)fn_801DB768(pThis->mpUnk24, pThis->mUnk10);

        // The pane's own coordinate, scaled into the cursor's 0..1 space
        nw4r::math::VEC2 vec;
        vec.y = pPane->mUnkA0 /
                (f32)(u32)(((&sTVModeHeights__Q23EGG6Screen)[sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);
        vec.x = pPane->mUnk90 /
                (f32)(u32)(((&sTVModeWidths__Q23EGG6Screen)[sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);
        RPSndAudioMgr::instance()->startPointCursorSe(lbl_803857F8 + 0x1B, vec,
                                                      lbl_804C1E50, 0);
        return;
    }

    if ((*(u32*)(pCtrl + 0x18) & 0x800) == 0) {
        return;
    }
    if (arg == 0) {
        if (fn_801C9764(pThis->mpUnk20) == 0) {
            return;
        }
    }
    fn_801C9778(pThis->mpUnk20, 0);
    fn_801DB97C(pThis->mpUnk24, 5, 2);
    RPSysCoreController::disableConnection();

    {
        s32 speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        const char* pName = lbl_803857F8 + 0x36;
        u32 id = pMgr->changeNameToIdRP(pName);
        if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
            pMgr->setRemote(speaker);
        }
    }
    {
        s32 speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        const char* pName = lbl_803857F8 + 0x51;
        u32 id = pMgr->changeNameToIdRP(pName);
        if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
            pMgr->setRemote(speaker);
        }
    }

    pThis->mState = 5;
}
