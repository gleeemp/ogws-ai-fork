// Behaviour-equivalent tier: the player-select cursor sound.
#include <types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsObj.h>
#include <Pack/RPSystem/RPSysPlayerMgr.h>

#include <nw4r/lyt.h>
#include <nw4r/math.h>

extern "C" RPSndAudioMgr* spInstance__13RPSndAudioMgr;
extern "C" RPSysPlayerMgr* spInstance__14RPSysPlayerMgr;
extern "C" const char lbl_803863F0[];
extern "C" f32 lbl_804C1E88;
extern "C" nw4r::lyt::Pane* fn_801DEFF0(void* pThis, s32 idx);

// Read directly: this unit is built with -inline off, so EGG::Screen's inline
// getters would become calls the retail code does not make. The stored size is
// halved before use, as the other cursor-position code in this pack does.
extern "C" s32 sTVMode__Q23EGG6Screen;
extern "C" u16 sTVModeWidths__Q23EGG6Screen;
extern "C" u16 sTVModeHeights__Q23EGG6Screen;

/**
 * @brief Plays the cursor sound effect at the player's cursor position
 *
 * @param pObj Object
 * @param idx Entry index
 * @param pPos Cursor position, or NULL to read it from the layout
 */
extern "C" void fn_801DF984(RPSportsObj* pObj, int idx, const void* pPos) {
    nw4r::math::VEC2 pos;
    if (pPos != NULL) {
        const nw4r::math::VEC2* pVec = (const nw4r::math::VEC2*)pPos;
        f32 width = (f32)(u32)(
            ((&sTVModeWidths__Q23EGG6Screen)[sTVMode__Q23EGG6Screen] >> 1) &
            0xFFFF);
        f32 height = (f32)(u32)(
            ((&sTVModeHeights__Q23EGG6Screen)[sTVMode__Q23EGG6Screen] >> 1) &
            0xFFFF);
        pos.x = pVec->x / width;
        pos.y = pVec->y / height;
    } else {
        nw4r::lyt::Pane* pPane = fn_801DEFF0(pObj->mpPlayerSelect, idx);
        f32 width = (f32)(u32)(
            ((&sTVModeWidths__Q23EGG6Screen)[sTVMode__Q23EGG6Screen] >> 1) &
            0xFFFF);
        f32 height = (f32)(u32)(
            ((&sTVModeHeights__Q23EGG6Screen)[sTVMode__Q23EGG6Screen] >> 1) &
            0xFFFF);
        pos.x = pPane->mGlbMtx._03 / width;
        pos.y = pPane->mGlbMtx._13 / height;
    }

    if (idx < 3) {
        spInstance__13RPSndAudioMgr->startPointCursorSe(
            lbl_803863F0 + 0x52, pos, lbl_804C1E88, 0);
    } else if (idx < 5) {
        spInstance__13RPSndAudioMgr->startSystemSeWithRemote(
            lbl_803863F0 + 0x6D,
            spInstance__14RPSysPlayerMgr->getSpeakerFlag(pObj->mPlayer));
        spInstance__13RPSndAudioMgr->startSystemSeWithRemote(
            lbl_803863F0 + 0x88,
            spInstance__14RPSysPlayerMgr->getSpeakerFlag(pObj->mPlayer));
    } else {
        spInstance__13RPSndAudioMgr->startPointCursorSe(
            lbl_803863F0 + 0xA3, pos, lbl_804C1E88, 0);
    }
}
