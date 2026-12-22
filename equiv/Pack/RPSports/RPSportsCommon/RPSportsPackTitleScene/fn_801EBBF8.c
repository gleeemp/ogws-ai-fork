// Behaviour-equivalent tier: resets the Pack title scene and starts its sound.
#include <types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSystem.h>

#include <revolution/OS.h>

// Data defined in this unit
extern "C" char lbl_80387608[];

// Functions defined in other units
extern "C" void fn_801CCB44(void* pObj);
extern "C" void fn_8020A2F4(void* pObj);
extern "C" void fn_80209D50(void* pObj);
extern "C" void fn_8020B19C(void* pObj);

/**
 * @brief Resets the title screen scene and starts its stream sound
 *
 * @param pObj Scene
 */
extern "C" void fn_801EBBF8(u8* pObj) {
    fn_801CCB44(pObj);
    *(s32*)(pObj + 0x44) = 0x11;

    RPSysCursorDrawMgr::instance()->startDpdCheck();
    RPSysCursorDrawMgr::instance()->createActiveCursor();

    int i = 3;
    u8* pEntry = pObj + 0x24;
    do {
        *(u32*)(pEntry + 0x58) = 0;
        i--;
        *(u32*)(pEntry + 0x5C) = 0;
        pEntry -= 0xC;
    } while (i >= 0);

    if (((RPSysScene*)pObj)->getCreatorSceneID() == 0) {
        nw4r::ut::Color color = -1;
        ((RPSysScene*)pObj)->setFadeColor(color);
    } else {
        nw4r::ut::Color color = 0xFF;
        ((RPSysScene*)pObj)->setFadeColor(color);
    }

    fn_8020A2F4(*(void**)(pObj + 0x90));
    fn_80209D50(*(void**)(pObj + 0x8C));
    fn_8020B19C(*(void**)(pObj + 0x94));

    RPSndAudioMgr* pAudio = RPSndAudioMgr::instance();
    const char* pName = lbl_80387608;
    u8* pSnd = (u8*)pAudio;
    u32 id = pAudio->changeNameToIdRP(pName);
    u8* pStream = *(u8**)(pSnd + 0x924);

    if (pStream == NULL ||
        (pStream != NULL ? *(u32*)(pStream + 0x78) : 0xFFFFFFFF) != id) {
        if (*(u8*)(pSnd + 0x970) == 0) {
            if (pStream != NULL) {
                ((RPSndAudioMgrVt*)pStream)->V04(0);
            }

            *(u32*)(pSnd + 0x940) = OSGetTick();
            *(u32*)(pSnd + 0x944) = 0;

            ((RPSndAudioMgrVt*)pSnd)->V43(pSnd + 0x924,
                                         pAudio->changeNameToIdRP(pName));
        }
    }

    *(u32*)(pObj + 0x98) = 0;

    u8* q = pObj + 0x24;
    int j = 3;
    do {
        *(u32*)(q + 0x58) = 0;
        *(u32*)(q + 0x5C) = 0;
        *(u32*)(q + 0x54) = j;
        q -= 0xC;
    } while (--j >= 0);

    RPSysQueuedScene::instance()->reset();
}
