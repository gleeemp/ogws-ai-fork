#include <Pack/types_pack.h>

// Extern Functions
extern "C" void unbindAllAnmObj__11RPSysLayoutFv(void* pObj);
extern "C" void bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(void* pObj, void* pAnm, int arg2);
extern "C" void drawKokeshiIcon__11RPSysLayoutFP11RPGrpScreenPQ34nw4r3lyt4PaneP16RPSysKokeshiIcon(
    void* pObj, void* pScreen, void* pIcon);
extern "C" void draw__11RPSysLayoutFv(void* pObj);
extern "C" void calc__11RPSysLayoutFv(void* pObj);
extern "C" void fn_801AF40C();
extern "C" void
setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(void* pObj, void* pMsg, u32 arg1, u32 arg2, int arg3, ...);
extern "C" void startDynAnmIn__11RPSysLayoutFs(void* pObj, s16 arg1);
extern "C" int isFinishedDynAnmIn__11RPSysLayoutFv(void* pObj);
extern "C" void startDynAnmOut__11RPSysLayoutFs(void* pObj, s16 arg1);
extern "C" int isFinishedDynAnmOut__11RPSysLayoutFv(void* pObj);
extern "C" f32 getFrameMax__14RPSysLytAnmObjFv(void* pObj);
extern "C" void play__14RPSysLytAnmObjFs(void* pObj, s16 frame);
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
extern "C" u8 lbl_803C4D00[];
extern "C" u8* spCurrentScreen__13RPGrpRenderer;
extern "C" u8* lbl_804BF768;
extern "C" u8* spInstance__13RPSndAudioMgr;
extern "C" u8* spInstance__20RPUtlGameResourceMgr;
extern "C" f64 lbl_804C2E90;
extern "C" f32 lbl_804C2E98;
extern "C" u8* lbl_804C2E88;
extern "C" u8* lbl_804C2E8C;
extern "C" u8 lbl_8038BE68[];
extern "C" u8 lbl_8038BE28[];
extern "C" u8* lbl_8038BDF0[];
extern "C" u8* lbl_8038BE18[];

struct Unk802437ECObj {
    u8 pad_00[0x4C];
    u32 field_4C;
    u32 field_50;
    u32 field_54;
    u32 field_58;
};

/**
 * @brief Binds the scene's animation objects and updates its layout
 *
 * @param pObj Object
 */
extern "C" void fn_802437EC(u8* pObj) {
    u8* pLyt = *(u8**)(pObj + 0xC);

    *(f32*)(pLyt + 0x14) = (f32)*(s16*)(pLyt + 0x8);
    *(u8*)(pLyt + 0x5) = 0;
    *(u16*)(pLyt + 0x6) = 1;
    *(u32*)(pObj + 0x48) = (*(u32*)(pObj + 0x48) & ~0x30) | 8;
    unbindAllAnmObj__11RPSysLayoutFv(*(u8**)(pObj + 0x8));

    Unk802437ECObj* p = (Unk802437ECObj*)pObj;
    if (p->field_4C == 3 && p->field_50 == 3) {
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            *(u8**)(pObj + 0xC), *(u8**)(pObj + 0x28), 1);
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            *(u8**)(pObj + 0xC), *(u8**)(pObj + 0x2C), 1);
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            *(u8**)(pObj + 0xC), *(u8**)(pObj + 0x30), 1);
    } else if (p->field_4C == 5 || p->field_50 == 5) {
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            *(u8**)(pObj + 0xC), *(u8**)(pObj + 0x28), 1);
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            *(u8**)(pObj + 0xC), *(u8**)(pObj + 0x2C), 1);
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            *(u8**)(pObj + 0xC), *(u8**)(pObj + 0x30), 1);
    } else if (p->field_54 == 3 && p->field_58 == 3) {
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            *(u8**)(pObj + 0xC), *(u8**)(pObj + 0x34), 1);
    } else if (p->field_54 != p->field_4C) {
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            *(u8**)(pObj + 0xC), *(u8**)(pObj + 0x28), 1);
    } else {
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            *(u8**)(pObj + 0xC), *(u8**)(pObj + 0x2C), 1);
    }
}

/**
 * @brief Stores a value in one of four slots
 *
 * @param pObj Object
 * @param index Slot index
 * @param value Value
 */
extern "C" void fn_80243960(u8* pObj, int index, u32 value) {
    *(u32*)(pObj + 0x4C + index * 4) = value;
}

/**
 * @brief Clears the lowest flag bit
 *
 * @param pObj Object
 */
extern "C" void fn_80243970(u8* pObj) {
    *(u32*)(pObj + 0x48) &= ~1;
}

/**
 * @brief Sets the lowest flag bit
 *
 * @param pObj Object
 */
extern "C" void fn_80243980(u8* pObj) {
    *(u32*)(pObj + 0x48) |= 1;
}

/**
 * @brief Draws the scene's layout and icons
 *
 * @param pObj Object
 */
extern "C" void fn_80243990(u8* pObj) {
    int flag = 0;
    u32 flags = *(u32*)(pObj + 0x48);

    if (!(flags & 2)) {
        if (flags & 4) {
            flag = 1;
        }
    }

    if (flag) {
        return;
    }

    draw__11RPSysLayoutFv(*(u8**)(pObj + 0x8));

    u8* p = pObj + 0xC;
    for (int i = 3; i >= 0; i--) {
        drawKokeshiIcon__11RPSysLayoutFP11RPGrpScreenPQ34nw4r3lyt4PaneP16RPSysKokeshiIcon(
            spCurrentScreen__13RPGrpRenderer, *(u8**)(p + 0x18), *(u8**)(p + 0x5C));
        p -= 4;
    }

    fn_801AF40C();
}

/**
 * @brief Sets the scene's messages
 *
 * @param pObj Object
 */
extern "C" void fn_80243A14(u8* pObj) {
    u32 ids[16];

    for (int i = 0; i < 16; i++) {
        ids[i] = ((u32*)lbl_8038BE28)[i];
    }

    u8* pMgr = lbl_804BF768;
    u32 id = *(u32*)(pMgr + 0x34);

    if (*(u32*)(pObj + 0x4C) == 3 && *(u32*)(pObj + 0x50) == 3) {
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
            *(u8**)(pObj + 0x44), (void*)id, ids[0], ids[1], 0);
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            *(u8**)(pObj + 0x10), *(u8**)(pObj + 0x34), 1);
    } else if (*(u32*)(pObj + 0x4C) == 5 || *(u32*)(pObj + 0x50) == 5) {
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
            *(u8**)(pObj + 0x44), (void*)id, ids[8], ids[9], 0);
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            *(u8**)(pObj + 0x10), *(u8**)(pObj + 0x34), 1);
    } else {
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
            *(u8**)(pObj + 0x38), (void*)id, ids[*(u32*)(pObj + 0x4C) * 2],
            ids[*(u32*)(pObj + 0x4C) * 2 + 1], 0);
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
            *(u8**)(pObj + 0x3C), (void*)id, ids[*(u32*)(pObj + 0x50) * 2],
            ids[*(u32*)(pObj + 0x50) * 2 + 1], 0);
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
            *(u8**)(pObj + 0x40), (void*)id, ids[12], ids[13], 0);

        if (*(u32*)(pObj + 0x4C) != *(u32*)(pObj + 0x54) && *(u32*)(pObj + 0x4C) != 0) {
            bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
                *(u8**)(pObj + 0x10), *(u8**)(pObj + 0x28), 1);
        }
        if (*(u32*)(pObj + 0x50) != *(u32*)(pObj + 0x58) && *(u32*)(pObj + 0x50) != 0) {
            bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
                *(u8**)(pObj + 0x10), *(u8**)(pObj + 0x2C), 1);
        }
    }

    *(u8*)(*(u8**)(pObj + 0x28) + 0xB7) = *(u8*)(*(u8**)(pObj + 0x28) + 0xB7) & ~0x80;
    *(u8*)(*(u8**)(pObj + 0x2C) + 0xB7) = *(u8*)(*(u8**)(pObj + 0x2C) + 0xB7) & ~0x80;
    *(u8*)(*(u8**)(pObj + 0x30) + 0xB7) = *(u8*)(*(u8**)(pObj + 0x30) + 0xB7) & ~0x80;
    *(u8*)(*(u8**)(pObj + 0x34) + 0xB7) = *(u8*)(*(u8**)(pObj + 0x34) + 0xB7) & ~0x80;
    *(u32*)(pObj + 0x54) = *(u32*)(pObj + 0x4C);
    *(u32*)(pObj + 0x58) = *(u32*)(pObj + 0x50);

    u8* pLyt = *(u8**)(pObj + 0x10);
    *(f32*)(pLyt + 0x14) = (f32)*(s16*)(pLyt + 0x8);
    *(u8*)(pLyt + 0x5) = 0;
    *(u16*)(pLyt + 0x6) = 1;
    *(u32*)(pObj + 0x48) |= 0x10;
}

/**
 * @brief Updates the scene's animation state
 *
 * @param pObj Object
 */
extern "C" void fn_80243CE4(u8* pObj) {
    u32 flags = *(u32*)(pObj + 0x48);

    if (flags & 1) {
        if (!(flags & 2)) {
            *(u32*)(pObj + 0x48) = (flags | 2) & ~0xC;
            startDynAnmIn__11RPSysLayoutFs(*(u8**)(pObj + 0x8), 0);
        } else if (isFinishedDynAnmIn__11RPSysLayoutFv(*(u8**)(pObj + 0x8))) {
            *(u32*)(pObj + 0x48) |= 4;
        } else {
            *(u32*)(pObj + 0x48) &= ~0xC;
        }
    } else {
        u32 flag2 = flags & 2;
        if (!flag2 && (flags & 4)) {
            return;
        }

        if (flag2) {
            *(u32*)(pObj + 0x48) &= ~1;
            startDynAnmOut__11RPSysLayoutFs(*(u8**)(pObj + 0x8), 0);
        } else if (isFinishedDynAnmOut__11RPSysLayoutFv(*(u8**)(pObj + 0x8))) {
            *(u32*)(pObj + 0x48) |= 4;
        } else {
            *(u32*)(pObj + 0x48) &= ~0xC;
        }
    }

    if (*(u32*)(pObj + 0x48) & 8) {
        if (*(u8*)(*(u8**)(pObj + 0xC) + 0x5) & 1) {
            fn_80243A14(pObj);
            *(u32*)(pObj + 0x48) &= ~0x10;

            u8* pMgr = spInstance__13RPSndAudioMgr;
            int skip = 0;
            if (*(u8*)(pMgr + 0x970) != 0) {
                u8* pLabel = GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(*(u8**)(pMgr + 0x100), 0x27);
                if (pLabel[7] == 'B' && pLabel[8] == 'G' && pLabel[9] == 'M') {
                    skip = 1;
                }
            }
            if (!skip) {
                void** vt = *(void***)pMgr;
                ((void (*)(void*, u8*, int))vt[0xB8 / 4])(pMgr, pMgr + 0x928, 0x27);
            }
        }
    }

    calc__11RPSysLayoutFv(*(u8**)(pObj + 0x8));
}

/**
 * @brief Resets the scene's animation state
 *
 * @param pObj Object
 */
extern "C" void fn_80243EA0(u8* pObj) {
    *(u32*)(pObj + 0x48) = 4;
    startDynAnmOut__11RPSysLayoutFs(*(u8**)(pObj + 0x8), 0);
    *(u32*)(pObj + 0x4C) = 0;
    *(u32*)(pObj + 0x50) = 0;
    *(u32*)(pObj + 0x54) = -1;
    *(u32*)(pObj + 0x58) = -1;
    unbindAllAnmObj__11RPSysLayoutFv(*(u8**)(pObj + 0x8));
    fn_80243A14(pObj);
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        *(u8**)(pObj + 0x10), *(u8**)(pObj + 0x30), 1);
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        *(u8**)(pObj + 0x10), *(u8**)(pObj + 0x28), 1);
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        *(u8**)(pObj + 0x10), *(u8**)(pObj + 0x2C), 1);

    u8* pAnm = *(u8**)(pObj + 0x10);
    play__14RPSysLytAnmObjFs(pAnm, (s16)(s32)(getFrameMax__14RPSysLytAnmObjFv(pAnm) - lbl_804C2E98));
}

/**
 * @brief Creates the scene's layout and animation objects
 *
 * @param pObj Object
 */
extern "C" void fn_80243F60(u8* pObj) {
    u8* pAccessor = (u8*)create__19RPSysLytResAccessorFPQ23EGG4Heap(NULL);
    u8* pFile = (u8*)GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
        *(u8**)(spInstance__20RPUtlGameResourceMgr + 0x8), (const char*)(lbl_8038BE68 + 0xC7), NULL);

    mountArchive__19RPSysLytResAccessorFPvPCc(pAccessor, pFile, NULL);
    *(u8**)(pObj + 0x8) =
        (u8*)create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(NULL, pAccessor, (const char*)(lbl_8038BE68 + 0xD9));

    u8* pName = (u8*)lbl_804C2E8C;
    u8* pDst = pObj + 0x4;
    for (int i = 1; i >= 0; i--) {
        createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
            *(u8**)(pObj + 0x8), NULL, pAccessor, (const char*)pName);
        pName -= 4;
        pDst -= 4;
    }

    void* paneNames[9];
    for (int i = 0; i < 9; i++) {
        paneNames[i] = lbl_8038BDF0[i];
    }
    void** pPaneName = &paneNames[8];
    u8* pPane = pObj + 0x20;
    for (int i = 8; i >= 0; i--) {
        *(u8**)(pPane + 0x14) = (u8*)findPane__11RPSysLayoutFPCc(*(u8**)(pObj + 0x8), (const char*)*pPaneName);
        pPaneName--;
        pPane -= 4;
    }

    void* boxNames[4];
    for (int i = 0; i < 4; i++) {
        boxNames[i] = lbl_8038BE18[i];
    }
    void** pBoxName = &boxNames[3];
    u8* pBox = pObj + 0xC;
    for (int i = 3; i >= 0; i--) {
        *(u8**)(pBox + 0x38) = (u8*)findTextBox__11RPSysLayoutFPCc(*(u8**)(pObj + 0x8), (const char*)*pBoxName);
        pBoxName--;
        pBox -= 4;
    }
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 */
extern "C" u8* fn_802440E0(u8* pObj) {
    fn_802400A4(pObj);
    *(u32*)(pObj + 0x0) = (u32)lbl_803C4D00;
    *(u32*)(pObj + 0x48) = 0;

    u8* p = pObj + 0xC;
    int i = 3;
    do {
        *(u32*)(p + 0x5C) = 0;
        p -= 4;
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
 * @brief Clears some flag bits
 *
 * @param pObj Object
 */
extern "C" void fn_80244198(u8* pObj) {
    *(u32*)(pObj + 0x58) &= ~0x10;
}

/**
 * @brief Clears the lowest flag bit
 *
 * @param pObj Object
 */
extern "C" void fn_802441A8(u8* pObj) {
    *(u32*)(pObj + 0x58) &= ~1;
}

/**
 * @brief Sets the lowest flag bit
 *
 * @param pObj Object
 */
extern "C" void fn_802441B8(u8* pObj) {
    *(u32*)(pObj + 0x58) |= 1;
}

/**
 * @brief Draws the scene's layout
 *
 * @param pObj Object
 */
extern "C" void fn_802441C8(u8* pObj) {
    draw__11RPSysLayoutFv(*(u8**)(pObj + 0xC));
}

/**
 * @brief Draws the scene's layout
 *
 * @param pObj Object
 */
extern "C" void fn_802441D0(u8* pObj) {
    draw__11RPSysLayoutFv(*(u8**)(pObj + 0xC));
}

/**
 * @brief Draws the scene's layout and icons
 *
 * @param pObj Object
 */
extern "C" void fn_802441D8(u8* pObj) {
    int flag2 = 0;
    int flag = 0;
    u32 flags = *(u32*)(pObj + 0x58);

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

    draw__11RPSysLayoutFv(*(u8**)(pObj + 0x8));

    u8* p = pObj + 0xC;
    for (int i = 3; i >= 0; i--) {
        fn_80240008(*(u8**)(p + 0x5C));
        fn_80240008(*(u8**)(p + 0x6C));
        p -= 4;
    }
}
