#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802437EC.h>

#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

#include <cstring>

// Extern Functions
extern "C" void unbindAllAnmObj__11RPSysLayoutFv(void* pObj);
extern "C" void bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(void* pObj, void* pAnm, int arg2);
extern "C" void calc__11RPSysLayoutFv(void* pObj);
extern "C" void fn_801AF40C();
extern "C" void
setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(void* pObj, void* pMsg, u32 arg1, u32 arg2, int arg3, ...);
extern "C" void startDynAnmIn__11RPSysLayoutFs(void* pObj, s16 arg1);
extern "C" int isFinishedDynAnmIn__11RPSysLayoutFv(void* pObj);
extern "C" void startDynAnmOut__11RPSysLayoutFs(void* pObj, s16 arg1);
extern "C" int isFinishedDynAnmOut__11RPSysLayoutFv(void* pObj);
extern "C" void* create__19RPSysLytResAccessorFPQ23EGG4Heap(void* pHeap);
extern "C" void* GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(void* pMgr, const char* pName, u32* pOut);
extern "C" void mountArchive__19RPSysLytResAccessorFPvPCc(void* pAccessor, void* pFile, const char* pName);
extern "C" void*
create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(void* pHeap, void* pAccessor, const char* pName);
extern "C" void createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pObj, void* pHeap, void* pAccessor, const char* pName);
extern "C" void* findPane__11RPSysLayoutFPCc(void* pObj, const char* pName);
extern "C" void* findTextBox__11RPSysLayoutFPCc(void* pObj, const char* pName);
extern "C" void fn_802400A4(void* pObj);
extern "C" void fn_80240008(void* pObj);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int freeFlag);
extern "C" u8* GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(void* pArchive, u32 id);

// Extern Data
extern "C" u32 lbl_803C4D00[];
extern "C" u8* lbl_804BF768;
extern "C" u8* spInstance__13RPSndAudioMgr;
extern "C" u8* spInstance__20RPUtlGameResourceMgr;
extern "C" f32 lbl_804C2E98;
extern "C" u8* lbl_804C2E88;
extern "C" u8* lbl_804C2E8C;
extern "C" u8 lbl_8038BE68[];
extern "C" u32 lbl_8038BE28[];
extern "C" u8* lbl_8038BDF0[];
extern "C" u8* lbl_8038BE18[];

/**
 * @brief Binds the scene's animation objects and updates its layout
 *
 * @param pObj Object
 */
extern "C" void fn_802437EC(Unk803C4D00* pObj) {
    pObj->mpAnm[0]->restart();
    pObj->mFlags = (pObj->mFlags | 8) & ~0x30;
    pObj->mpLayout->unbindAllAnmObj();

    if (pObj->mUnk4C[0] == 3 && pObj->mUnk4C[1] == 3) {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[5], true);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[6], true);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[7], true);
    } else if ((pObj->mUnk4C[0] == 5) | (pObj->mUnk4C[1] == 5)) {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[5], true);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[6], true);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[7], true);
    } else if (pObj->mUnk54[0] == 3 && pObj->mUnk54[1] == 3) {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[8], true);
    } else if (pObj->mUnk54[0] != pObj->mUnk4C[0]) {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[5], true);
    } else {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[6], true);
    }
}

/**
 * @brief Stores one side's slot value
 *
 * @param pObj Object
 * @param index Side index
 * @param value Slot value
 */
extern "C" void fn_80243960(Unk803C4D00* pObj, s32 index, u32 value) {
    pObj->mUnk4C[index] = value;
}

/**
 * @brief Clears the lowest flag bit
 *
 * @param pObj Object
 */
extern "C" void fn_80243970(Unk803C4D00* pObj) {
    pObj->mFlags &= ~1;
}

/**
 * @brief Sets the lowest flag bit
 *
 * @param pObj Object
 */
extern "C" void fn_80243980(Unk803C4D00* pObj) {
    pObj->mFlags |= 1;
}

/**
 * @brief Draws the scene's layout and icons
 *
 * @param pObj Object
 */
extern "C" void fn_80243990(Unk803C4D00* pObj) {
    int flag = 0;
    u32 flags = pObj->mFlags;

    if (!(flags & 2)) {
        if (flags & 4) {
            flag = 1;
        }
    }

    if (flag) {
        return;
    }

    pObj->mpLayout->draw();

    for (int i = 3; i >= 0; i--) {
        RPSysLayout::drawKokeshiIcon(RPGrpRenderer::GetCurrentScreen(),
                                     pObj->mpPane[i + 1], pObj->mpIcon[i]);
    }

    fn_801AF40C();
}

/**
 * @brief Sets the scene's messages
 *
 * @param pObj Object
 */
// TODO(fork): 89.39% registers: the ids copy loads through a copied base
// instead of the lwzu form retail uses; the pane visibility block differs in
// register colouring.
extern "C" void fn_80243A14(Unk803C4D00* pObj) {
    u32 ids[16] = {
        lbl_8038BE28[0],  lbl_8038BE28[1],  lbl_8038BE28[2],  lbl_8038BE28[3],
        lbl_8038BE28[4],  lbl_8038BE28[5],  lbl_8038BE28[6],  lbl_8038BE28[7],
        lbl_8038BE28[8],  lbl_8038BE28[9],  lbl_8038BE28[10], lbl_8038BE28[11],
        lbl_8038BE28[12], lbl_8038BE28[13], lbl_8038BE28[14], lbl_8038BE28[15],
    };

    RPSysMessage* pMsg = *(RPSysMessage**)((u8*)lbl_804BF768 + 0x34);
    bool flag = false;

    if (pObj->mUnk4C[0] == 3 && pObj->mUnk4C[1] == 3) {
        flag = true;
        pObj->mpTextBox[3]->setMessage(pMsg, ids[12], ids[13], 0);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[1], pObj->mpPane[8], true);
    } else if ((pObj->mUnk4C[0] == 5) | (pObj->mUnk4C[1] == 5)) {
        flag = true;
        pObj->mpTextBox[3]->setMessage(pMsg, ids[14], ids[15], 0);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[1], pObj->mpPane[8], true);
    } else {
        u32* pId0 = &ids[pObj->mUnk4C[0] * 2];
        pObj->mpTextBox[0]->setMessage(pMsg, pId0[0], pId0[1], 0);
        u32* pId1 = &ids[pObj->mUnk4C[1] * 2];
        pObj->mpTextBox[1]->setMessage(pMsg, pId1[0], pId1[1], 0);
        pObj->mpTextBox[2]->setMessage(pMsg, ids[10], ids[11], 0);

        if (pObj->mUnk4C[0] != pObj->mUnk54[0] && pObj->mUnk4C[0] != 0) {
            RPSysLayout::bindAnmObjToPane(pObj->mpAnm[1], pObj->mpPane[5], true);
        }
        if (pObj->mUnk4C[1] != pObj->mUnk54[1] && pObj->mUnk4C[1] != 0) {
            RPSysLayout::bindAnmObjToPane(pObj->mpAnm[1], pObj->mpPane[6], true);
        }
    }

    pObj->mpPane[5]->SetVisible(flag ^ 1);
    pObj->mpPane[6]->SetVisible(flag ^ 1);
    pObj->mpPane[7]->SetVisible(flag ^ 1);
    pObj->mpPane[8]->SetVisible(flag);

    pObj->mUnk54[0] = pObj->mUnk4C[0];
    pObj->mUnk54[1] = pObj->mUnk4C[1];
    pObj->mpAnm[1]->restart();
    pObj->mFlags |= 0x10;
}

/**
 * @brief Updates the scene's animation state
 *
 * @param pObj Object
 */
extern "C" void fn_80243CE4(Unk803C4D00* pObj) {
    u32 flags = pObj->mFlags;

    if (flags & 1) {
        if (!(flags & 2)) {
            pObj->mFlags = (flags | 2) & ~0x4;
            pObj->mpLayout->startDynAnmIn(0);
        } else if (pObj->mpLayout->isFinishedDynAnmIn()) {
            pObj->mFlags |= 4;
        } else {
            pObj->mFlags &= ~0x4;
        }
    } else {
        u32 flag2 = flags & 2;
        bool flag = !flag2 && (flags & 4);
        if (flag) {
            return;
        }

        if (flag2) {
            pObj->mFlags &= ~0x6;
            pObj->mpLayout->startDynAnmOut(0);
        } else if (pObj->mpLayout->isFinishedDynAnmOut()) {
            pObj->mFlags |= 4;
        } else {
            pObj->mFlags &= ~0x4;
        }
    }

    if (pObj->mFlags & 0x8) {
        if (pObj->mpAnm[0]->isFinished()) {
            fn_80243A14(pObj);
            pObj->mFlags &= ~0x8;
            RPSndAudioMgr::instance()->startSystemSe(0x27u);
        }
    }

    if ((pObj->mFlags & 0x10) && pObj->mpAnm[1]->isFinished()) {
        pObj->mFlags = (pObj->mFlags | 0x20) & ~0x10;
    }

    pObj->mpLayout->calc();
}

/**
 * @brief Resets the scene's animation state
 *
 * @param pObj Object
 */
extern "C" void fn_80243EA0(Unk803C4D00* pObj) {
    pObj->mFlags = 4;
    pObj->mpLayout->startDynAnmOut(0);
    pObj->mUnk4C[0] = 0;
    pObj->mUnk4C[1] = 0;
    pObj->mUnk54[0] = -1;
    pObj->mUnk54[1] = -1;
    pObj->mpLayout->unbindAllAnmObj();
    fn_80243A14(pObj);
    RPSysLayout::bindAnmObjToPane(pObj->mpAnm[1], pObj->mpPane[7], true);
    RPSysLayout::bindAnmObjToPane(pObj->mpAnm[1], pObj->mpPane[5], true);
    RPSysLayout::bindAnmObjToPane(pObj->mpAnm[1], pObj->mpPane[6], true);

    RPSysLytAnmObj* pAnm = pObj->mpAnm[1];
    pAnm->play((s16)(s32)(pAnm->getFrameMax() - lbl_804C2E98));
}

/**
 * @brief Creates the scene's layout and animation objects
 *
 * @param pObj Object
 */
// TODO(fork): 91.20% registers: the name-table copies and the anm/pane/text
// box loops have the right shape, but the register colours differ.
extern "C" void fn_80243F60(Unk803C4D00* pObj) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        RPUtlGameResourceMgr::instance()->getArchive(1), (const char*)(lbl_8038BE68 + 0xC7), NULL);

    pAccessor->mountArchive(pFile, NULL);
    pObj->mpLayout =
        RPSysLayout::create(NULL, pAccessor, (const char*)(lbl_8038BE68 + 0xD9));

    const char* anmNames[2] = {(const char*)lbl_804C2E88, (const char*)lbl_804C2E8C};
    for (int i = 1; i >= 0; i--) {
        pObj->mpAnm[i] = pObj->mpLayout->createAnmObj(NULL, pAccessor, anmNames[i]);
    }

    const char* paneNames[9] = {
        (const char*)lbl_8038BDF0[0], (const char*)lbl_8038BDF0[1], (const char*)lbl_8038BDF0[2],
        (const char*)lbl_8038BDF0[3], (const char*)lbl_8038BDF0[4], (const char*)lbl_8038BDF0[5],
        (const char*)lbl_8038BDF0[6], (const char*)lbl_8038BDF0[7], (const char*)lbl_8038BDF0[8],
    };
    for (int i = 8; i >= 0; i--) {
        pObj->mpPane[i] = pObj->mpLayout->findPane(paneNames[i]);
    }

    const char* boxNames[4] = {
        (const char*)lbl_8038BE18[0], (const char*)lbl_8038BE18[1],
        (const char*)lbl_8038BE18[2], (const char*)lbl_8038BE18[3],
    };
    for (int i = 3; i >= 0; i--) {
        pObj->mpTextBox[i] = pObj->mpLayout->findTextBox(boxNames[i]);
    }
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 */
// TODO(fork): the constructor of the base class is still an unnamed function of
// another unit (fn_802400A4), so the vtable this unit's own constructor writes
// is stored through the class's first member instead of by the compiler.
extern "C" Unk803C4D00* fn_802440E0(Unk803C4D00* pObj) {
    fn_802400A4(pObj);
    pObj->mpVtbl = (void**)lbl_803C4D00;
    pObj->mFlags = 0;

    s32 i = 3;
    do {
        pObj->mpIcon[i] = NULL;
    } while (--i >= 0);

    return pObj;
}

/**
 * @brief Destroys an object and optionally frees it
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" u8* fn_8024413C(u8* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Clears the "pointer visible" flag of the per-player display
 *
 * @param pObj Display
 */
extern "C" void fn_80244198(Unk80244D28* pObj) {
    pObj->mFlags &= ~0x10;
}

/**
 * @brief Clears the "pointing" flag of the per-player display
 *
 * @param pObj Display
 */
extern "C" void fn_802441A8(Unk80244D28* pObj) {
    pObj->mFlags &= ~1;
}

/**
 * @brief Sets the "pointing" flag of the per-player display
 *
 * @param pObj Display
 */
extern "C" void fn_802441B8(Unk80244D28* pObj) {
    pObj->mFlags |= 1;
}

/**
 * @brief Draws the layout of a marker widget
 *
 * @param pObj Widget
 */
extern "C" void fn_802441C8(Unk80244D4C* pObj) {
    pObj->mpLayout->draw();
}

/**
 * @brief Draws the layout of a player widget
 *
 * @param pObj Widget
 */
extern "C" void fn_802441D0(Unk80244D70* pObj) {
    pObj->mpLayout->draw();
}

/**
 * @brief Draws the per-player display and the widgets it owns
 *
 * @param pObj Display
 */
extern "C" void fn_802441D8(Unk80244D28* pObj) {
    int flag2 = 0;
    int flag = 0;
    u32 flags = pObj->mFlags;

    if (!(flags & 2)) {
        if (flags & 4) {
            flag = 1;
        }
    }

    if (flag) {
        if (!(flags & 0x20)) {
            flag2 = 1;
        }
    }

    if (flag2) {
        return;
    }

    pObj->mpLayout->draw();

    for (int i = 3; i >= 0; i--) {
        fn_80240008(pObj->mpWidget[i]);
        fn_80240008(pObj->mpIndicator[i]);
    }
}
