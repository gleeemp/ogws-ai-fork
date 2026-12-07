#include <Pack/types_pack.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsButtonA.h>
#include <nw4r/math/math_types.h>

// Extern Functions
extern "C" void draw__11RPSysLayoutFv(void* pLayout);
extern "C" void reset__11RPSysLayoutFv(void* pLayout);
extern "C" void calc__11RPSysLayoutFv(void* pLayout);
extern "C" void unbindAllAnmObj__11RPSysLayoutFv(void* pLayout);
extern "C" void RemoveChild__Q34nw4r3lyt4PaneFPQ34nw4r3lyt4Pane(void* pPane, void* pChild);
extern "C" void fn_801C4074(void* pObj, void* pArg);

// Extern Data
extern u8 lbl_803C1D48[];

/**
 * @brief Animation object, as seen by this unit
 */
struct UnkAnmObj {
    u8 pad_00[0x4];  // at 0x0
    u8 unk04;        // at 0x4
    u8 unk05;        // at 0x5
    u16 unk06;       // at 0x6
    s16 unk08;       // at 0x8
    u8 pad_0A[0x6];  // at 0xA
    f32 unk10;       // at 0x10
    f32 unk14;       // at 0x14
};

/**
 * @brief Layout pane, as seen by this unit
 */
struct UnkPane {
    u8 pad_00[0xB7]; // at 0x0
    u8 unkB7;        // at 0xB7
};

/**
 * @brief Button object with a transform, as seen by this unit
 */
struct UnkButtonTransform {
    u8 pad_00[0x4C];         // at 0x0
    f32 unk4C;               // at 0x4C
    f32 unk50;               // at 0x50
    u8 pad_54[0x30];         // at 0x54
    nw4r::math::MTX34 unk84; // at 0x84
    u8 pad_B4[0x2];          // at 0xB4
    u8 unkB6;                // at 0xB6
};

/**
 * @brief Animation object array of the button object
 */
struct UnkButtonAAnm {
    u8 pad_00[0x18];   // at 0x0
    void* mAnmObj[4]; // at 0x18
};

/**
 * @brief Draws the layout when this object is visible
 */
extern "C" void fn_801CFE90(UnkButtonA* pButton) {
    if (pButton->unk20 != 0) {
        draw__11RPSysLayoutFv(pButton->unk00);
    }
}

/**
 * @brief Resets the object and its layout
 */
extern "C" void fn_801CFFE8(UnkButtonA* pButton) {
    void* pChild = *(void**)(pButton->unk10 + 0xC);

    if (pChild != NULL) {
        RemoveChild__Q34nw4r3lyt4PaneFPQ34nw4r3lyt4Pane(pChild,
                                                        (void*)pButton->unk10);
    }

    reset__11RPSysLayoutFv(pButton->unk00);
    unbindAllAnmObj__11RPSysLayoutFv(pButton->unk00);
    pButton->unk20 = 0;
    pButton->unk1C = 0;
    pButton->unk14 = NULL;
}

/**
 * @brief Converts a button index to a bit
 */
extern "C" s32 fn_801D0120(s32 index) {
    if (index == 0) {
        return 1;
    }
    if (index == 1) {
        return 2;
    }
    if (index == 2) {
        return 4;
    }
    if (index == 3) {
        return 8;
    }
    return 15;
}

/**
 * @brief Converts a 2D position to a 3D one
 */
extern "C" void fn_801D0164(f32* pSrc, f32* pDst, f32 z) {
    f32 y;
    f32 x;

    x = pSrc[0];
    y = pSrc[1];

    pDst[0] = x;
    pDst[1] = y;
    pDst[2] = z;
}

/**
 * @brief Moves the state to 5 when the object is in state 2 or 3
 */
extern "C" void fn_801D0D24(UnkButtonA* pButton) {
    if (pButton->unk0C != 2 && pButton->unk0C != 3) {
        return;
    }

    pButton->unk10 = 5;
}

/**
 * @brief Moves the state to 4 when the object is in state 3
 */
extern "C" void fn_801D0D44(UnkButtonA* pButton) {
    if (pButton->unk0C == 3) {
        pButton->unk10 = 4;
    }
}

/**
 * @brief Moves the state to 3 when the object is in state 2
 */
extern "C" void fn_801D0D5C(UnkButtonA* pButton, u32 arg) {
    if (pButton->unk0C == 2) {
        pButton->unk28 = arg;
        pButton->unk10 = 3;
    }
}

/**
 * @brief Moves the state to 1 when the object is in state 0
 */
extern "C" void fn_801D0D78(UnkButtonA* pButton) {
    if (pButton->unk0C == 0) {
        pButton->unk10 = 1;
    }
}

/**
 * @brief Tests whether the object is in state 2 or 3
 */
extern "C" s32 fn_801D0D90(UnkButtonA* pButton) {
    return (u32)(pButton->unk0C - 2) <= 1;
}

/**
 * @brief Tests whether the object is in state 2
 */
extern "C" s32 fn_801D0E44(UnkButtonA* pButton) {
    return pButton->unk0C == 2;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_801D0E58() {}

/**
 * @brief Draws the layout stored at offset 0x14
 */
extern "C" void fn_801D0E5C(UnkButtonA* pButton) {
    draw__11RPSysLayoutFv(pButton->unk14);
}

/**
 * @brief Frees the object when requested
 */
extern "C" void* fn_801D137C(void* pBlock, s32 freeFlag) {
    if (pBlock != NULL && freeFlag > 0) {
        ::operator delete(pBlock);
    }
    return pBlock;
}

/**
 * @brief Constructs the object
 */
extern "C" void* fn_801D13BC(void* pObj, void* pArg) {
    fn_801C4074(pObj, pArg);
    *(void**)((u8*)pObj + 0x8) = pArg;
    *(void**)pObj = lbl_803C1D48;
    return pObj;
}

// Extern Functions (hit test)
extern "C" void* findPane__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" void* castToBounding__11RPSysLayoutFPQ34nw4r3lyt4Pane(void* pPane);
extern "C" s32 isInsideBounding__11RPSysLayoutFP16RPSysLytBoundingRCQ23EGG8Vector2f(
    void* pLayout, void* pBounding, void* pVec);

// Extern Data (hit test)
extern u32 lbl_804BDC40;

/**
 * @brief Tests whether a point is inside one of the button's bounds
 */
extern "C" s32 fn_801D0DB4(UnkButtonA* pButton, void* pPos) {
    for (u16 i = 0; i < 2; i++) {
        void* pPane = findPane__11RPSysLayoutFPCc(pButton->unk14, (const char*)(&lbl_804BDC40)[i]);
        void* pBounding = castToBounding__11RPSysLayoutFPQ34nw4r3lyt4Pane(pPane);

        if (isInsideBounding__11RPSysLayoutFP16RPSysLytBoundingRCQ23EGG8Vector2f(pButton->unk14, pBounding, pPos) != 0) {
            return 1;
        }
    }
    return 0;
}

// Extern Functions (button layout setup)
extern "C" void* create__19RPSysLytResAccessorFPQ23EGG4Heap(void* pHeap);
extern "C" void* GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
    void* pArchive, const char* pName, u32* pSize);
extern "C" void mountArchive__19RPSysLytResAccessorFPvPCc(void* pAccessor,
                                                         void* pFile,
                                                         const char* pName);
extern "C" void* create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pHeap, void* pAccessor, const char* pName);
extern "C" void* createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pLayout, void* pHeap, void* pAccessor, const char* pName);

// Extern Data (button layout setup)
extern u8 lbl_80383E60[];

/**
 * @brief Creates the button's layout and animation objects
 */
extern "C" void fn_801D0044(UnkButtonA* pButton, void* pArchive, void* pHeap) {
    void* pAccessor = create__19RPSysLytResAccessorFPQ23EGG4Heap(pHeap);
    void* pFile = GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
        pArchive, (const char*)lbl_80383E60, NULL);

    mountArchive__19RPSysLytResAccessorFPvPCc(pAccessor, pFile, NULL);

    pButton->unk00 = create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        pHeap, pAccessor, (const char*)(lbl_80383E60 + 0xC));
    pButton->unk04 = createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        pButton->unk00, pHeap, pAccessor, (const char*)(lbl_80383E60 + 0x1A));
    pButton->unk08 = createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        pButton->unk00, pHeap, pAccessor, (const char*)(lbl_80383E60 + 0x2E));
    pButton->unk0C = (s32)createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        pButton->unk00, pHeap, pAccessor, (const char*)(lbl_80383E60 + 0x43));
    pButton->unk10 = (u32)findPane__11RPSysLayoutFPCc(pButton->unk00,
                                                     (const char*)(lbl_80383E60 + 0x5A));
    pButton->unk18 = findPane__11RPSysLayoutFPCc(pButton->unk00,
                                                (const char*)(lbl_80383E60 + 0x63));
}

// Extern Functions (button reset)
extern "C" void unbindAllAnmObj__11RPSysLayoutFv(void* pLayout);
extern "C" void bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
    void* pAnmObj, void* pPane, bool arg);

// Extern Data (button reset)
extern u8 lbl_80383ED0[];
extern f32 lbl_804C1D00;
extern f32 lbl_804C1D10;
extern f32 lbl_804C1D14;

/**
 * @brief Resets the button's animation state
 */
extern "C" void fn_801D11B0(UnkButtonA* pButton) {
    pButton->unk0C = 0;
    unbindAllAnmObj__11RPSysLayoutFv(pButton->unk14);

    void* pPane = findPane__11RPSysLayoutFPCc(pButton->unk14,
                                              (const char*)(lbl_80383ED0 + 0xD1));
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        pButton->unk1C, pPane, true);

    ((UnkAnmObj*)pButton->unk1C)->unk14 = lbl_804C1D10;
    ((UnkAnmObj*)pButton->unk1C)->unk14 = (f32)((UnkAnmObj*)pButton->unk1C)->unk08;
    ((UnkAnmObj*)pButton->unk1C)->unk05 = 0;
    ((UnkAnmObj*)pButton->unk1C)->unk06 = 1;
    ((UnkAnmObj*)pButton->unk1C)->unk10 = lbl_804C1D14;
    ((UnkAnmObj*)pButton->unk1C)->unk04 = 0;
    ((UnkAnmObj*)pButton->unk1C)->unk06 = 0;
    pButton->unk10 = 0;
    pButton->unk28 = 0;
}

// Extern Functions (button sound setup)

/**
 * @brief Binds the button's animation object to every pane and resolves
 * the button's sounds
 *
 * @param pButton Button object
 */
// TODO(fork): 84.45% scheduling: the six bind+setup blocks reload the
// animation object differently (retail groups the unk05/unk06 stores under
// one load) and interleave the lbl_804C1D14 load earlier.
extern "C" void fn_801D0334(UnkButtonA* pButton) DECOMP_DONT_INLINE {
    pButton->unk0C = 5;
    unbindAllAnmObj__11RPSysLayoutFv(pButton->unk14);

    void* pPane = findPane__11RPSysLayoutFPCc(
        pButton->unk14, (const char*)(lbl_80383ED0 + 0xE0));
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        ((UnkButtonAAnm*)pButton)->mAnmObj[3], pPane, true);
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk14 = lbl_804C1D10;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk14 =
        (f32)((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk08;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk05 = 0;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk06 = 1;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk10 = lbl_804C1D14;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk04 = 0;

    pPane = findPane__11RPSysLayoutFPCc(pButton->unk14,
                                        (const char*)(lbl_80383ED0 + 0xF1));
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        ((UnkButtonAAnm*)pButton)->mAnmObj[3], pPane, true);
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk14 = lbl_804C1D10;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk14 =
        (f32)((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk08;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk05 = 0;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk06 = 1;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk10 = lbl_804C1D14;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk04 = 0;

    pPane = findPane__11RPSysLayoutFPCc(pButton->unk14,
                                        (const char*)(lbl_80383ED0 + 0xC4));
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        ((UnkButtonAAnm*)pButton)->mAnmObj[3], pPane, true);
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk14 = lbl_804C1D10;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk14 =
        (f32)((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk08;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk05 = 0;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk06 = 1;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk10 = lbl_804C1D14;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk04 = 0;

    pPane = findPane__11RPSysLayoutFPCc(pButton->unk14,
                                        (const char*)(lbl_80383ED0 + 0x102));
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        ((UnkButtonAAnm*)pButton)->mAnmObj[3], pPane, true);
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk14 = lbl_804C1D10;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk14 =
        (f32)((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk08;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk05 = 0;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk06 = 1;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk10 = lbl_804C1D14;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk04 = 0;

    pPane = findPane__11RPSysLayoutFPCc(pButton->unk14,
                                        (const char*)(lbl_80383ED0 + 0x112));
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        ((UnkButtonAAnm*)pButton)->mAnmObj[3], pPane, true);
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk14 = lbl_804C1D10;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk14 =
        (f32)((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk08;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk05 = 0;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk06 = 1;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk10 = lbl_804C1D14;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk04 = 0;

    pPane = findPane__11RPSysLayoutFPCc(pButton->unk14,
                                        (const char*)(lbl_80383ED0 + 0x122));
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        ((UnkButtonAAnm*)pButton)->mAnmObj[3], pPane, true);
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk14 = lbl_804C1D10;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk14 =
        (f32)((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk08;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk05 = 0;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk06 = 1;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk10 = lbl_804C1D14;
    ((UnkAnmObj*)((UnkButtonAAnm*)pButton)->mAnmObj[3])->unk04 = 0;

    u8* pSnd = (u8*)RP_GET_INSTANCE(RPSndAudioMgr);
    u32 id1 = ((nw4r::snd::SoundArchive*)*(void**)(pSnd + 0x100))
                  ->ConvertLabelStringToSoundId((const char*)(lbl_80383ED0 + 0x130));

    if ((u32)(id1 + 0x10000) == 0xFFFF) {
        system_halt("@STRING@changeNameToIdRP__13RPSndAudioMgrFPCc", 0xCE,
                    "@STRING@changeNameToIdRP__13RPSndAudioMgrFPCc@0",
                    (const char*)(lbl_80383ED0 + 0x130));
    }

    if ((*(s32(**)(void*, void*, u32))(*(u8**)pSnd + 0xB4))(pSnd,
                                                             pSnd + 0x928,
                                                             id1) != 0) {
        ((RPSndAudioMgr*)pSnd)->setRemote(1);
    }

    u32 id2 = ((nw4r::snd::SoundArchive*)*(void**)(pSnd + 0x100))
                  ->ConvertLabelStringToSoundId((const char*)(lbl_80383ED0 + 0x14E));

    if ((u32)(id2 + 0x10000) == 0xFFFF) {
        system_halt("@STRING@changeNameToIdRP__13RPSndAudioMgrFPCc", 0xCE,
                    "@STRING@changeNameToIdRP__13RPSndAudioMgrFPCc@0",
                    (const char*)(lbl_80383ED0 + 0x14E));
    }

    if ((*(s32(**)(void*, void*, u32))(*(u8**)pSnd + 0xB4))(pSnd,
                                                             pSnd + 0x928,
                                                             id2) != 0) {
        ((RPSndAudioMgr*)pSnd)->setRemote(1);
    }
}

/**
 * @brief Advances the state machine of the button
 *
 * @param pButton Button object
 */
extern "C" void fn_801CFEA8(UnkButtonA* pButton) {
    switch ((s32)pButton->unk1C) {
    case 0:
        pButton->unk20 = 0;
        break;

    case 1:
        if (*(u8*)((u8*)pButton->unk04 + 0x5) & 1) {
            unbindAllAnmObj__11RPSysLayoutFv(pButton->unk00);
            bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
                (void*)pButton->unk0C, pButton->unk18, 1);

            UnkAnmObj* pAnm = (UnkAnmObj*)pButton->unk0C;

            pAnm->unk14 = (f32)pAnm->unk08;
            pAnm->unk05 = 0;
            pAnm->unk06 = 1;

            pButton->unk1C = (void*)2;
        }

        calc__11RPSysLayoutFv(pButton->unk00);
        pButton->unk20 = 1;
        break;

    case 2:
        calc__11RPSysLayoutFv(pButton->unk00);
        pButton->unk20 = 1;
        break;

    case 3:
        calc__11RPSysLayoutFv(pButton->unk00);
        pButton->unk20 = 0;

        if (*(u8*)((u8*)pButton->unk08 + 0x5) & 1) {
            pButton->unk1C = NULL;

            if (pButton->unk14 != NULL) {
                RemoveChild__Q34nw4r3lyt4PaneFPQ34nw4r3lyt4Pane(
                    pButton->unk14, (void*)pButton->unk10);
            }
        }
        break;
    }

    UnkPane* pPane = (UnkPane*)pButton->unk10;

    pPane->unkB7 = pButton->unk21 | (pPane->unkB7 & 0xFE);
}

// Extern Data (screen scaling)
extern "C" u16 sTVModeWidths__Q23EGG6Screen;
extern "C" u16 sTVModeHeights__Q23EGG6Screen;
extern "C" u32 sTVMode__Q23EGG6Screen;

/**
 * @brief Scales a pixel position by the current TV mode dimensions
 */
extern "C" void fn_801D017C(Vec2* pDst, const Vec2* pSrc) {
    pDst->x = pSrc->x / (f32)(u32)(((&sTVModeWidths__Q23EGG6Screen)[sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);
    pDst->y = pSrc->y / (f32)(u32)(((&sTVModeHeights__Q23EGG6Screen)[sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);
}

/**
 * @brief Computes a transformed position from the button's transform block
 *
 * @param pButton Button object
 */
extern "C" Vec2 fn_801D01F0(UnkButtonTransform* pButton) {
    nw4r::math::MTX34 mtx = pButton->unk84;
    u8 rem = pButton->unkB6 % 3;
    u8 div = pButton->unkB6 / 3;
    f32 scaleX = pButton->unk4C;
    f32 scaleY = pButton->unk50;
    f32 x;
    f32 y;

    if (rem == 0) {
        x = mtx._03 - scaleX * lbl_804C1D00 * mtx._00;
    } else if (rem == 1) {
        x = mtx._03;
    } else {
        x = mtx._03 + scaleX * lbl_804C1D00 * mtx._00;
    }

    if (div == 0) {
        y = mtx._13 - scaleY * lbl_804C1D00 * mtx._11;
    } else if (div == 1) {
        y = mtx._13;
    } else {
        y = mtx._13 + scaleY * lbl_804C1D00 * mtx._11;
    }

    Vec2 result;

    result.x = x;
    result.y = y;
    return result;
}

// Extern Functions (message setup)
extern "C" void fn_801C4034(void* pObj, const char* pName, void* pArg);
extern "C" void* GetMessageResource__20RPSysResourceManagerFPCc(const char* pName);
extern "C" void* __ct__12RPSysMessageFPCvPQ23EGG4Heap(void* pThis, void* pRes, void* pHeap);
extern "C" void* findTextBox__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" void setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
    void* pTextBox, void* pMessage, u32 arg0, u32 arg1, int arg2, ...);

// Extern Data (message setup)
extern const char* lbl_804BDC48;
extern const char* lbl_804BDC4C;
extern const char* lbl_804BDC50;
extern const char* lbl_803C1D18[4];
struct Unk804C1D08Entry {
    u16 unk0; // at 0x0
    u16 unk2; // at 0x2
};

extern Unk804C1D08Entry lbl_804C1D08[2];

/**
 * @brief Creates the button's message objects and binds them to the layout
 *
 * @param pButton Button object
 * @param pArg Resource manager argument
 */
extern "C" void fn_801D1278(UnkButtonA* pButton, void* pArg) {
    fn_801C4034(pArg, lbl_804BDC48, pButton->unk04);
    pButton->unk14 = create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        0, pButton->unk04, lbl_804BDC4C);

    for (u8 i = 0; i < 4; i++) {
        ((UnkButtonAAnm*)pButton)->mAnmObj[i] =
            createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
                pButton->unk14, NULL, pButton->unk04, lbl_803C1D18[i]);
    }

    void* pMsg = GetMessageResource__20RPSysResourceManagerFPCc((const char*)(lbl_80383ED0 + 0x187));
    void* pMessage = ::operator new(0x20);

    if (pMessage != NULL) {
        pMessage = __ct__12RPSysMessageFPCvPQ23EGG4Heap(pMessage, pMsg, NULL);
    }

    pButton->unk2C = pMessage;

    void* pTextBox = findTextBox__11RPSysLayoutFPCc(pButton->unk14, lbl_804BDC50);

    setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
        pTextBox, pButton->unk2C, lbl_804C1D08[(s32)pButton->unk08].unk0,
        lbl_804C1D08[(s32)pButton->unk08].unk2, 0);
}

/**
 * @brief Back button controller, as seen by fn_801D06E4/fn_801D09B0/fn_801D0E64
 * @details Its layout is at 0x14 and its four animation objects at 0x18.
 * TODO(fork): placeholder name and layout; only the members these functions
 * read are declared.
 */
class UnkBackButton {
public:
    /**
     * @brief Binds an animation to a pane, rewinds it and plays it backwards
     *
     * @param pName Pane name
     */
    void bindPlay(const char* pName) {
        RPSysLayout::bindAnmObjToPane(mAnm[2], mpLayout->findPane(pName),
                                      true);
        mAnm[2]->setFrame(0.0f);
        RPSysLytAnmObj* pAnm = mAnm[2];
        pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
        mAnm[2]->setRate(-1.0f);
        mAnm[2]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    }

    /**
     * @brief Binds an animation to a pane and rewinds it to its first frame
     *
     * @param pName Pane name
     */
    void bindSetup(const char* pName) {
        RPSysLayout::bindAnmObjToPane(mAnm[2], mpLayout->findPane(pName),
                                      true);
        mAnm[2]->setFrame(0.0f);
        mAnm[2]->mFrameCtrl.restart();
        mAnm[2]->setRate(1.0f);
        mAnm[2]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    }

    /**
     * @brief Rebinds one animation to its pane and restarts it
     *
     * @param index Animation index
     * @param state New state
     */
    void resetAnm(int index, s32 state) {
        mState = state;
        mpLayout->unbindAllAnmObj();
        RPSysLayout::bindAnmObjToPane(
            mAnm[index],
            mpLayout->findPane((const char*)(lbl_80383ED0 + 0xD1)), true);
        mAnm[index]->setFrame(0.0f);
        mAnm[index]->mFrameCtrl.restart();
        mAnm[index]->setRate(1.0f);
        mAnm[index]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    }

    u8 unk00[0xC];          // at 0x0
    s32 mState;             // at 0xC
    s32 mStep;              // at 0x10
    RPSysLayout* mpLayout;  // at 0x14
    RPSysLytAnmObj* mAnm[4]; // at 0x18
    s32 mController;        // at 0x28
};

/**
 * @brief Binds the caption animation to six panes and plays them backwards
 *
 * @param pButton Back button controller
 */
extern "C" void fn_801D06E4(UnkBackButton* pButton) DECOMP_DONT_INLINE {
    pButton->mState = 4;
    pButton->mpLayout->unbindAllAnmObj();

    pButton->bindPlay((const char*)(lbl_80383ED0 + 0xE0));
    pButton->bindPlay((const char*)(lbl_80383ED0 + 0xF1));
    pButton->bindPlay((const char*)(lbl_80383ED0 + 0xC4));
    pButton->bindPlay((const char*)(lbl_80383ED0 + 0x102));
    pButton->bindPlay((const char*)(lbl_80383ED0 + 0x112));
    pButton->bindPlay((const char*)(lbl_80383ED0 + 0x122));
}

// Extern Functions (cursor sound)
extern "C" void fn_801D0D10(f32* pDst, u8* pSrc) DECOMP_DONT_INLINE;

// Extern Data (cursor sound)
extern const char* lbl_804BDC54;

/**
 * @brief Binds the caption animation to six panes and starts the cursor sound
 *
 * @param pButton Back button controller
 */
extern "C" void fn_801D09B0(UnkBackButton* pButton) DECOMP_DONT_INLINE {
    pButton->mState = 3;
    pButton->mpLayout->unbindAllAnmObj();

    pButton->bindSetup((const char*)(lbl_80383ED0 + 0xE0));
    pButton->bindSetup((const char*)(lbl_80383ED0 + 0xF1));
    pButton->bindSetup((const char*)(lbl_80383ED0 + 0xC4));
    pButton->bindSetup((const char*)(lbl_80383ED0 + 0x102));
    pButton->bindSetup((const char*)(lbl_80383ED0 + 0x112));
    pButton->bindSetup((const char*)(lbl_80383ED0 + 0x122));

    u8* pSnd = (u8*)RP_GET_INSTANCE(RPSndAudioMgr);
    nw4r::math::VEC2 pos;

    fn_801D0D10(&pos.x, (u8*)pButton->mpLayout->findPane(lbl_804BDC54));

    pos.x = pos.x / (f32)(u32)(((&sTVModeWidths__Q23EGG6Screen)[sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);
    pos.y = pos.y / (f32)(u32)(((&sTVModeHeights__Q23EGG6Screen)[sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);

    ((RPSndAudioMgr*)pSnd)->startPointCursorSe(
        (const char*)(lbl_80383ED0 + 0x16C), pos, 0.5f, 0);
    RP_GET_CORE_CTRL(pButton->mController)
        ->rumble(RPSysCoreController::ERumblePattern_Cursor);
}

/**
 * @brief Drives the back button state machine
 *
 * @param pButton Back button controller
 */
extern "C" void fn_801D0E64(UnkBackButton* pButton) {
    if (pButton->mStep != pButton->mState) {
        switch (pButton->mStep) {
    case 0:
        pButton->resetAnm(1, 0);
        pButton->mAnm[1]->mFrameCtrl.mIsEnabled = 0;
        break;

    case 1:
        pButton->resetAnm(1, 1);
        break;

    case 2:
        pButton->resetAnm(0, 2);
        pButton->mAnm[0]->mFrameCtrl.mIsEnabled = 0;
        break;

    case 3:
        fn_801D09B0(pButton);
        break;

    case 4:
        fn_801D06E4(pButton);
        break;

    case 5:
        fn_801D0334((UnkButtonA*)pButton);
        break;

    case 6:
        pButton->resetAnm(0, 6);
        break;
        }
    }

    switch (pButton->mState) {
    case 0:
        break;

    case 1:
        if (pButton->mAnm[1]->isFinished()) {
            pButton->mStep = 2;
        }
        break;

    case 4:
        if (pButton->mAnm[2]->isFinished()) {
            pButton->mStep = 2;
        }
        break;

    case 5:
        if (pButton->mAnm[3]->isFinished()) {
            pButton->mStep = 2;
        }
        break;

    case 6:
        if (pButton->mAnm[0]->isFinished()) {
            pButton->mStep = 0;
        }
        break;
    }

    pButton->mpLayout->calc();
}

/**
 * @brief Copies two floats from an object
 *
 * @param pDst Destination
 * @param pSrc Source object
 */
extern "C" void fn_801D0D10(f32* pDst, u8* pSrc) DECOMP_DONT_INLINE {
    f32 x;
    f32 y;

    y = *(f32*)(pSrc + 0xA0);
    x = *(f32*)(pSrc + 0x90);

    pDst[1] = y;
    pDst[0] = x;
}
