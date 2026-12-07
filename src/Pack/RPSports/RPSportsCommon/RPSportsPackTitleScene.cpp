#include <types.h>

#include <Pack/RPKernel/RPSysTextWriter.h>
#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility.h>

// Declarations of data defined in other units
extern "C" u32 lbl_804BF718;
extern "C" u8 lbl_804BF615;
extern "C" s32 lbl_804BDC0C;

// Declarations of functions defined in other units
extern "C" void fn_801CCA04(void* pObj);
extern "C" void __dt__Q23EGG5SceneFv(void* pObj, int flag);

/**
 * @brief Deleting destructor
 *
 * @param pObj Object
 * @param freeFlag Delete flags
 * @return Object
 */
extern "C" void* fn_801EBFC4(void* pObj, int freeFlag) {
    if (pObj) {
        if (pObj) {
            if (pObj) {
                __dt__Q23EGG5SceneFv(pObj, 0);
            }
        }
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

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
extern "C" void fn_801EBDF4(u8* pObj) {
    fn_801CCB48(pObj);

    void* pRes = RPSysResourceManager::GetMessageResource(lbl_80387608 + 0x16);
    RPSysMessage* pMsg = new RPSysMessage(pRes, NULL);
    *(RPSysMessage**)(pObj + 0x84) = pMsg;
    *(const wchar_t**)(pObj + 0x48) = pMsg->GetMsg(0x14, 0);

    RPUtlGameResourceMgr::instance()->init(NULL);

    pRes = RPSysResourceManager::GetMessageResource(lbl_80387608 + 0x29);
    pMsg = new RPSysMessage(pRes, NULL);
    *(RPSysMessage**)(pObj + 0x88) = pMsg;

    fn_80209F00(*(void**)(pObj + 0x8C));
    fn_8020B218(*(void**)(pObj + 0x94));
}

/**
 * @brief Draws this scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801EB9CC(u8* pObj) {
    fn_801CCA08(pObj);
    fn_8020A1A8(*(void**)(pObj + 0x90));

    if (lbl_804BF615 == 1 && lbl_804BDC0C == 5) {
        RPSysTextWriter* pWriter = RPSysTextWriter::instance();
        pWriter->Begin();
        pWriter->SetDrawFlag(RPSysTextWriter::DRAWFLAG_ALIGN_TEXT_CENTER |
                             RPSysTextWriter::DRAWFLAG_ALIGN_H_CENTER |
                             RPSysTextWriter::DRAWFLAG_ALIGN_V_CENTER);
        nw4r::ut::Color color = -1;
        pWriter->SetTextColor(color);
        pWriter->End();

        if (fn_801D263C((void**)*(void**)(pObj + 0x9C))) {
            nw4r::ut::Color stampColor = 0xFF;
            ((RPSysScene*)pObj)->drawTimeStamp(stampColor);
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
extern "C" void fn_801EB86C(u8* pObj);
extern "C" s32 fn_801EB7A0(void* pObj);
extern "C" void fn_801A40BC(void* pObj, int a1, int a2, int a3, int a4);
extern "C" u8* spActiveController__19RPSysCoreController;

/**
 * @brief Runs the time stamp screen of the title screen
 *
 * @param pObj Scene
 */
extern "C" void fn_801EB86C(u8* pObj) {
    // TODO(fork): 87.12% registers: retail keeps pObj=r31, p=r30, found=r29 and
    // i=r28, uses subic. for both countdowns where we get addic., and lays the
    // found-block out of line.
    if (--*(s32*)(pObj + 0x98) < 0) {
        *(s32*)(pObj + 0x98) = 0;

        bool found = false;
        u8* p = pObj + 0x78;
        for (int i = 3; i >= 0; i--) {
            if (fn_801EB7A0(p) == 3) {
                found = true;
            }
            p -= 0xC;
        }

        if (found) {
            *(s32*)(pObj + 0x44) = 0x14;
            fn_801A40BC(*(void**)(pObj + 0x50), 1, 0x96, 0, 0);

            u8* q = pObj + 0x24;
            int j = 3;
            do {
                *(u32*)(q + 0x58) = 0;
                *(u32*)(q + 0x5C) = 0;
                q -= 0xC;
            } while (--j >= 0);
            return;
        }
    }

    u32 buttons = *(u32*)(spActiveController__19RPSysCoreController + 0x14);
    u8* pPad = *(u8**)(*(u8**)(pObj + 0x94) + 0x8);
    *(u32*)(pPad + 0x48) = (buttons >> 11) & 1;
    *(u32*)(pPad + 0x4C) = (buttons >> 10) & 1;
    if (*(s32*)(pPad + 0x3C) == 3) {
        *(s32*)(pObj + 0x44) = 0x16;
        *(s32*)(pObj + 0x98) = 0xA;
    }
}

class Unk801EBA74Snd {
public:
    virtual void v0();    // at 0x8
    virtual void v1();    // at 0xC
    virtual void v2();    // at 0x10
    virtual void v3();    // at 0x14
    virtual void v4(int); // at 0x18
};

extern "C" void fn_801EBA74(u8* pObj) {
    fn_801CCA0C(pObj);

    switch (*(s32*)(pObj + 0x44)) {
    case 0x11:
        if (((RPSysScene*)pObj)->isSceneDisplay()) {
            *(s32*)(pObj + 0x44) = 0x12;
            fn_80209ABC(*(void**)(pObj + 0x8C));
            fn_8020B09C(*(void**)(pObj + 0x94));
        }
        break;
    case 0x12:
        if (fn_80209A58(*(void**)(pObj + 0x8C))) {
            *(s32*)(pObj + 0x44) = 0x13;
            fn_8020B044(*(void**)(pObj + 0x94));
        }
        break;
    case 0x13:
        if (*(s32*)(*(u8**)(*(u8**)(pObj + 0x94) + 0x8) + 0x3C) == 2) {
            *(s32*)(pObj + 0x44) = 0x15;
            *(s32*)(pObj + 0x98) = 0;
        }
        break;
    case 0x14:
        if (*(s32*)((u8*)*(void**)(pObj + 0x50) + 0x90) == 6) {
            *(s32*)(pObj + 0x44) = 0x15;
            *(s32*)(pObj + 0x98) = 0x4650;
        }
        break;
    case 0x15:
        fn_801EB86C(pObj);
        break;
    case 0x16:
        if (--*(s32*)(pObj + 0x98) < 0) {
            Unk801EBA74Snd* pSnd =
                (Unk801EBA74Snd*)*(void**)((u8*)spInstance__13RPSndAudioMgr + 0x924);
            if (pSnd != NULL) {
                if (pSnd != NULL) {
                    pSnd->v4(0x1E);
                }
            }
            nw4r::ut::Color color = 0xFF;
            ((RPSysScene*)pObj)->setFadeColor(color);
            fn_801CC9F4(pObj);
        }
        break;
    }

    fn_80209BE8(*(void**)(pObj + 0x8C));
    fn_8020A1D8(*(void**)(pObj + 0x90));
    fn_8020B160(*(void**)(pObj + 0x94));
    fn_801D2634(*(void**)(pObj + 0x9C));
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
 * @brief Destructor thunk of the object at 0x24
 *
 * @param pObj Object to destroy
 */
extern "C" void fn_801EC024(void* pObj) {
    fn_801EB9CC((u8*)pObj - 0x24);
}

/**
 * @brief Deleting destructor thunk of the object at 0x24
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 */
extern "C" void fn_801EC02C(void* pObj, int freeFlag) {
    ((void (*)(void*, int))fn_801EBFC4)((u8*)pObj - 0x24, freeFlag);
}
