#include <types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPKernel/RPSysSystemWinMgr.h>
#include <Pack/RPKernel/RPSysTextWriter.h>
#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_8020AF18.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility.h>

#include <revolution/OS.h>

// Declarations of data defined in other units
extern "C" u32 lbl_804BF718;
extern "C" u8 lbl_804BF615;
extern "C" s32 lbl_804BDC0C;

// Declarations of functions defined in other units
extern "C" void fn_801CCA04(void* pObj);

/**
 * @brief Changes to the title screen scene
 */
extern "C" void fn_801EB85C() {
    RPSysSceneCreator::instance()->changeSceneAfterFade(9, false);
}

/**
 * @brief Destroys this scene's resources
 *
 * @param pObj Scene to destroy
 */
extern "C" void fn_801EB990(void* pObj) {
    RPUtlGameResourceMgr::destroy();
    lbl_804BF718 = 0;
    fn_801CCA04(pObj);
}

// Declarations of functions defined in other units
extern "C" void fn_801CCA08(void* pObj);
extern "C" void fn_8020A1A8(void* pObj);
extern "C" bool fn_801D263C(void** pObj);
extern "C" void fn_801CCB48(void* pObj);
extern "C" void fn_80209F00(void* pObj);
extern "C" void fn_8020B218(void* pObj);
extern "C" char lbl_80387608[];

/**
 * @brief Loads this scene's resources
 *
 * @param pObj Scene
 */
extern "C" void fn_801EBDF4(RPSportsPackTitleScene* pObj) {
    fn_801CCB48(pObj);

    void* pRes = RPSysResourceManager::GetMessageResource(lbl_80387608 + 0x16);
    RPSysMessage* pMsg = new RPSysMessage(pRes, NULL);
    pObj->mpMessage84 = pMsg;
    pObj->mpMessageText = pMsg->GetMsg(0x14, 0);

    RPUtlGameResourceMgr::instance()->init(NULL);

    pRes = RPSysResourceManager::GetMessageResource(lbl_80387608 + 0x29);
    pMsg = new RPSysMessage(pRes, NULL);
    pObj->mpMessage88 = pMsg;

    fn_80209F00(pObj->mpUnk8C);
    fn_8020B218(pObj->mpUnk94);
}

/**
 * @brief Draws this scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801EB9CC(RPSportsPackTitleScene* pObj) {
    fn_801CCA08(pObj);
    fn_8020A1A8(pObj->mpUnk90);

    if (lbl_804BF615 == 1 && lbl_804BDC0C == 5) {
        RPSysTextWriter* pWriter = RPSysTextWriter::instance();
        pWriter->Begin();
        pWriter->SetDrawFlag(RPSysTextWriter::DRAWFLAG_ALIGN_TEXT_CENTER |
                             RPSysTextWriter::DRAWFLAG_ALIGN_H_CENTER |
                             RPSysTextWriter::DRAWFLAG_ALIGN_V_CENTER);
        nw4r::ut::Color color = -1;
        pWriter->SetTextColor(color);
        pWriter->End();

        if (fn_801D263C(&pObj->mpUnk9C->mpState)) {
            nw4r::ut::Color stampColor = 0xFF;
            pObj->drawTimeStamp(stampColor);
        }
    }
}

/**
 * @brief Updates the title screen state machine
 *
 * @param pObj Scene
 */
extern "C" void fn_801CCA0C(void* pObj);
extern "C" void fn_801CC9F4(void* pObj);
extern "C" void fn_80209ABC(void* pObj);
extern "C" void fn_8020B09C(void* pObj);
extern "C" bool fn_80209A58(void* pObj);
extern "C" void fn_8020B044(void* pObj);
extern "C" void fn_80209BE8(void* pObj);
extern "C" void fn_8020A1D8(void* pObj);
extern "C" void fn_8020B160(void* pObj);
extern "C" void fn_801D2634(void* pObj);
extern "C" void* spInstance__13RPSndAudioMgr;
extern "C" void fn_801EB86C(RPSportsPackTitleScene* pObj);
extern "C" s32 fn_801EB7A0(void* pObj);
extern "C" u8* spActiveController__19RPSysCoreController;

/**
 * @brief Runs the time stamp screen of the title screen
 *
 * @param pObj Scene
 */
extern "C" void fn_801EB86C(RPSportsPackTitleScene* pObj) {
    if (--pObj->mUnk98 < 0) {
        pObj->mUnk98 = 0;

        bool found = false;
        for (int i = 3; i >= 0; i--) {
            switch (fn_801EB7A0(&pObj->unk54[i])) {
            case 3:
                found = true;
                break;
            }
        }

        if (found) {
            pObj->mState = 0x14;
            pObj->mpWinMgr->setSystemWindow(
                RPSysSystemWinMgr::E_WINDOW_TYPE_ERROR, 0x96, NULL, 0);

            // TODO(fork): retail swaps the registers of the entry pointer and i
            int i = 3;
            do {
                pObj->unk54[i].unk4 = 0;
                pObj->unk54[i].unk8 = 0;
            } while (--i >= 0);
            return;
        }
    }

    u32 buttons = *(u32*)(spActiveController__19RPSysCoreController + 0x14);
    pObj->mpUnk94->mpUnk08->field_0x48 = (void*)((buttons >> 11) & 1);
    pObj->mpUnk94->mpUnk08->field_0x4C = (void*)((buttons >> 10) & 1);
    if (pObj->mpUnk94->mpUnk08->mState == 3) {
        pObj->mState = 0x16;
        pObj->mUnk98 = 0xA;
    }
}

extern "C" void fn_801EBA74(RPSportsPackTitleScene* pObj) {
    fn_801CCA0C(pObj);

    switch (pObj->mState) {
    case 0x11:
        if (pObj->isSceneDisplay()) {
            pObj->mState = 0x12;
            fn_80209ABC(pObj->mpUnk8C);
            fn_8020B09C(pObj->mpUnk94);
        }
        break;
    case 0x12:
        if (fn_80209A58(pObj->mpUnk8C)) {
            pObj->mState = 0x13;
            fn_8020B044(pObj->mpUnk94);
        }
        break;
    case 0x13:
        if (pObj->mpUnk94->mpUnk08->mState == 2) {
            pObj->mState = 0x15;
            pObj->mUnk98 = 0;
        }
        break;
    case 0x14:
        switch (pObj->mpWinMgr->getResult()) {
        case 6:
            pObj->mState = 0x15;
            pObj->mUnk98 = 0x4650;
            break;
        }
        break;
    case 0x15:
        fn_801EB86C(pObj);
        break;
    case 0x16:
        if (--pObj->mUnk98 < 0) {
            RPSndAudioMgr::instance()->stopStream(30);
            nw4r::ut::Color color = 0xFF;
            pObj->setFadeColor(color);
            fn_801CC9F4(pObj);
        }
        break;
    }

    fn_80209BE8(pObj->mpUnk8C);
    fn_8020A1D8(pObj->mpUnk90);
    fn_8020B160(pObj->mpUnk94);
    fn_801D2634(pObj->mpUnk9C);
}

extern "C" void fn_801CCB44(void* pObj);
extern "C" void fn_8020A2F4(void* pObj);
extern "C" void fn_80209D50(void* pObj);
extern "C" void fn_8020B19C(void* pObj);

/**
 * @brief Resets the title screen scene and starts its stream sound
 *
 * @param pObj Scene
 */
// TODO(fork): 99.97% frame-only: the two Color temporaries land at 0xC/0x8,
// retail has them at 0x8/0xC (the same wall as fn_801EBEBC).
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


/**
 * @brief Sets up the title screen scene
 *
 * @param pObj Scene
 */
extern "C" u32 lbl_804BF718;
extern "C" void* fn_8020A2F8(void* pObj);
extern "C" void* fn_8020A110(void* pObj);
extern "C" void* fn_8020B294(void* pObj);
extern "C" void* fn_801D2684(void* pObj);
extern "C" void fn_801CCB4C(void* pObj);
extern "C" void create__20RPUtlGameResourceMgrFv();
extern "C" void* spInstance__18RPSysCursorDrawMgr;
extern "C" void startDpdCheck__18RPSysCursorDrawMgrFv(void* pMgr);
extern "C" void createActiveCursor__18RPSysCursorDrawMgrFv(void* pMgr);

struct Unk801EBEBC {
    u8 pad_00[0x44]; // at 0x0
    u32 field_44;    // at 0x44
};

extern "C" void fn_801EBEBC(Unk801EBEBC* pObj) {
    fn_801CCB4C(pObj);
    lbl_804BF718 = (u32)pObj;

    void* p = ::operator new(0xC);
    if (p != NULL) {
        p = fn_8020A2F8(p);
    }
    *(void**)((u8*)pObj + 0x90) = p;

    create__20RPUtlGameResourceMgrFv();

    p = ::operator new(0x48);
    if (p != NULL) {
        p = fn_8020A110(p);
    }
    *(void**)((u8*)pObj + 0x8C) = p;

    p = ::operator new(0xC);
    if (p != NULL) {
        p = fn_8020B294(p);
    }
    *(void**)((u8*)pObj + 0x94) = p;

    p = ::operator new(0x8);
    if (p != NULL) {
        p = fn_801D2684(p);
    }
    *(void**)((u8*)pObj + 0x9C) = p;

    pObj->field_44 = 0x11;

    startDpdCheck__18RPSysCursorDrawMgrFv(spInstance__18RPSysCursorDrawMgr);
    createActiveCursor__18RPSysCursorDrawMgrFv(spInstance__18RPSysCursorDrawMgr);

    int i;
    u8* pEntry;
    pEntry = (u8*)pObj + 0x24;
    i = 3;
    do {
        *(u32*)(pEntry + 0x58) = 0;
        *(u32*)(pEntry + 0x5C) = 0;
        pEntry -= 0xC;
    } while (--i >= 0);

    // TODO(fork): 99.94% frame-only: our compiler gives the first Color temp
    // 0xC and the second 0x8; retail has them the other way round.
    if (((RPSysScene*)pObj)->getCreatorSceneID() == 0) {
        nw4r::ut::Color color = -1;
        ((RPSysScene*)pObj)->setFadeColor(color);
    } else {
        nw4r::ut::Color color = 0xFF;
        ((RPSysScene*)pObj)->setFadeColor(color);
    }
}


/**
 * @brief Destructor
 */
RPSportsPackTitleScene::~RPSportsPackTitleScene() {}

/**
 * @brief Draw thunk of the object at 0x24 (this scene's second base)
 *
 * @param pObj Object, at the second base
 */
extern "C" void fn_801EC024(void* pObj) {
    fn_801EB9CC((RPSportsPackTitleScene*)((u8*)pObj - 0x24));
}
