#include <Pack/RPSports/RPGolScene.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsButtonA.h>
#include <Pack/RPUtility/RPUtlLytBase.h>

/**
 * @brief One course select entry slot
 */
struct UnkCourseSelectEntry {
    s32 unk00;        // at 0x0
    s32 unk04;        // at 0x4
    void* pAnm08;     // at 0x8
    void* pAnm0C;     // at 0xC
    void* pBounding10; // at 0x10
    void* pPane14;    // at 0x14
};

/**
 * @brief Object operated on by this unit
 */
struct UnkCourseSelect {
    u8 pad_00[0x44];                 // offset 0x0, size 0x44
    void* pUnk44;                    // offset 0x44, size 0x4
    u8 field_0x48;                   // offset 0x48, size 0x1
    u8 pad_49[0x3];                  // offset 0x49, size 0x3
    RPSysLayout* pLayout4C;          // offset 0x4C, size 0x4
    RPSysLytResAccessor* pAccessor50; // offset 0x50, size 0x4
    void* pAnm54;                    // offset 0x54, size 0x4
    void* pAnm58;                    // offset 0x58, size 0x4
    s32 unk5C;                       // offset 0x5C, size 0x4
    void* pPane60;                   // offset 0x60, size 0x4
    UnkCourseSelectEntry entries[4]; // offset 0x64, size 0x60
    u8 unkC4;                        // offset 0xC4, size 0x1
    u8 pad_C5[0x3];                  // offset 0xC5, size 0x3
    s32 unkC8;                       // offset 0xC8, size 0x4
    s32 unkCC;                       // offset 0xCC, size 0x4
    RPUtlLytBase* pObjD0;            // offset 0xD0, size 0x4
    UnkButton* pObjD4;               // offset 0xD4, size 0x4
    s32 unkD8;                       // offset 0xD8, size 0x4
    u8 unkDC;                        // offset 0xDC, size 0x1
    u8 pad_DD[0x3];                  // offset 0xDD, size 0x3
    s32 unkE0;                       // offset 0xE0, size 0x4
};

extern "C" void fn_801E72D0(void* pObj);
extern "C" void fn_801C970C(void* pObj, int value);

/**
 * @brief Mode object pointed to by lbl_804BF708
 */
struct UnkGolModeObj {
    u8 pad_00[0x8]; // at 0x0
    s32 unk08;      // at 0x8
    s32 unk0C;      // at 0xC
};

extern "C" UnkGolModeObj* lbl_804BF708;

/**
 * @brief Starts a stream sound the way retail does: the header's inline
 *        startStream calls startSound through its own slot, but retail calls
 *        the virtual at 0xB8 (RPSndAudioMgrVt::V44), so the call is made there.
 *
 * @param pMgr Audio manager
 * @param id Stream sound ID
 * @return Success
 */
static bool startStreamRetail(RPSndAudioMgr* pMgr, u32 id) {
    nw4r::snd::SoundHandle* pHandle = pMgr->getStreamHandle();
    nw4r::snd::detail::BasicSound* pSound = pHandle->detail_GetAttachedSound();

    if (pSound != NULL && pSound->GetId() == id) {
        return false;
    }

    if (pMgr->isFanfareDisabled()) {
        return false;
    }

    pSound = pHandle->detail_GetAttachedSound();
    if (pSound != NULL) {
        pSound->Stop(0);
    }

    pMgr->resetStreamTick();

    return reinterpret_cast<RPSndAudioMgrVt*>(pMgr)->V44(
        reinterpret_cast<u8*>(pHandle), id);
}

/**
 * @brief Resets the course select scene
 *
 * @param pObj Object
 */
extern "C" void fn_802AF37C(UnkCourseSelect* pObj) {
    pObj->pUnk44 = NULL;

    UnkGolModeObj* pMode = lbl_804BF708;

    fn_801E72D0(pMode);
    pMode->unk08 = 2;

    pObj->pLayout4C->reset();

    pObj->field_0x48 = 0;
    pObj->unk5C = 0;
    pObj->unkC4 = 0;
    pObj->unkC8 = 1;
    pObj->unkCC = 1;
    pObj->unkE0 = 0;

    RPSysCursorDrawMgr::instance()->startDpdCheck();
    RPSysCursorDrawMgr::instance()->createActiveCursor();

    pObj->pObjD0->reset();
    fn_801C970C(pObj->pObjD0, 0);
    pObj->pObjD4->reset();

    pObj->unkD8 = 0;
    pObj->unkDC = 0;

    startStreamRetail(RPSndAudioMgr::instance(), 0x6B);
}
