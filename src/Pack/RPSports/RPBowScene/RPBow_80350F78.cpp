#include <types.h>

#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>

/**
 * @brief Object initialized by fn_803512F8
 */
struct Unk803512F8 {
    // total size: 0xBC8
    u8 pad_0x00[0xB80];           // offset 0x0, size 0xB80
    RPSysKokeshiIcon* mpIcons[4]; // offset 0xB80, size 0x10
    u8 pad_0xB90[0x30];           // offset 0xB90, size 0x30
    f32 field_0xBC0;             // offset 0xBC0, size 0x4
    f32 field_0xBC4;             // offset 0xBC4, size 0x4
};

/**
 * @brief Creates the icon objects and sets the icon offsets
 *
 * @param pObj Object
 */
extern "C" void fn_803512F8(Unk803512F8* pObj) {
    for (int i = 0; i < 4; i++) {
        RPSysKokeshiGenInfo info;
        GXColor bgColor = {0, 0, 0, 0};

        info.SetGenType(RPSysKokeshiManager::GenType_Player);
        info.SetPlayerNo(i);
        info.SetIconWidth(0x30);
        info.SetIconHeight(0x30);
        info.SetIconBGType(static_cast<RFLIconBGType>(1));
        info.SetIconBGColor(bgColor);
        info.SetIconMipMap(true);
        pObj->mpIcons[i] = new RPSysKokeshiIcon(&info);
    }

    pObj->field_0xBC0 = 50.0f;
    pObj->field_0xBC4 = -50.0f;
}

// Declarations of functions defined in other units
extern "C" void reset__11RPSysLayoutFv(void* pLayout);
extern "C" void draw__11RPSysLayoutFv(void* pLayout);
extern "C" void unbindAllAnmObj__11RPSysLayoutFv(void* pLayout);
extern "C" void* create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pHeap, void* pAccessor, const char* pName);
extern "C" void* findPane__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" void* findTextBox__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" void* findPicture__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" void reverseAnmHDirection__11RPSysLayoutFb(void* pLayout, int reverse);
extern "C" void startDynAnmIn__11RPSysLayoutFs(void* pLayout, s16 frame);
extern "C" void startDynAnmOut__11RPSysLayoutFs(void* pLayout, s16 frame);
extern "C" int isFinishedDynAnmIn__11RPSysLayoutFv(void* pLayout);
extern "C" int isFinishedDynAnmOut__11RPSysLayoutFv(void* pLayout);
extern "C" void calc__11RPSysLayoutFv(void* pLayout);
extern "C" void bindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(void* pLayout, void* pAnmObj);
extern "C" void __dt__18IRPSysHostIOSocketFv(void* pObj, int freeFlag);
extern "C" void __dl__FPv(void* pObj);
extern "C" void fn_801CFE90(void* pObj);
extern "C" int sprintf(char* pBuf, const char* pFormat, ...);

// Declarations of data defined in other units
extern "C" {
char lbl_80393410[];
char lbl_803934F8[];
f32 lbl_803CAB88[];
f32 lbl_803CABF0[];
f32 lbl_804C6958;
int sTVMode__Q23EGG6Screen;
}

/**
 * @brief Object operated on by the first group of functions
 */
struct Unk8035170C {
    // total size: 0x44
    u8 pad_0x00[0x10];  // offset 0x0, size 0x10
    void* mpLayout;    // offset 0x10, size 0x4
    s32 mState;        // offset 0x14, size 0x4
    void* mpPane;      // offset 0x18, size 0x4
    void* mPanes[10];  // offset 0x1c, size 0x28
};

/**
 * @brief Object operated on by the draw function
 */
struct Unk80351D20 {
    // total size: 0x2C
    u8 pad_0x00[0xC];    // offset 0x0, size 0xC
    void* mpLayout;     // offset 0xC, size 0x4
    u8 pad_0x10[0x18];   // offset 0x10, size 0x18
    void* mpField_0x28;  // offset 0x28, size 0x4
};

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_803513C8(void* pObj, int freeFlag) __attribute__((never_inline)) {
    if (pObj != NULL) {
        __dt__18IRPSysHostIOSocketFv((u8*)pObj + 0xC, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Adjusts the object pointer and forwards it to the destructor
 *
 * @param pObj Object
 * @param freeFlag Whether the object should be freed
 */
extern "C" void fn_80351424(void* pObj, int freeFlag) {
    fn_803513C8((u8*)pObj - 0xC, freeFlag);
}

/**
 * @brief Tests whether the object state is idle
 *
 * @param pObj Object
 */
extern "C" int fn_8035142C(Unk8035170C* pObj) {
    return pObj->mState == 0;
}

/**
 * @brief Draws the layout of the specified object
 *
 * @param pObj Object
 */
extern "C" void fn_8035143C(Unk8035170C* pObj) {
    draw__11RPSysLayoutFv(pObj->mpLayout);
}

/**
 * @brief Resets the layout and the object state
 *
 * @param pObj Object
 */
/**
 * @brief Object updated by fn_80351444
 */
struct Unk80351444 {
    u8 pad_0x00[0x4];     // offset 0x0, size 0x4
    u8 field_0x4;        // offset 0x4, size 0x1
    u8 pad_0x05[0xB];     // offset 0x5, size 0xB
    void* mpLayout;      // offset 0x10, size 0x4
    s32 field_0x14;      // offset 0x14, size 0x4
    void* field_0x18;    // offset 0x18, size 0x4
    void* field_0x1C[10]; // offset 0x1C, size 0x28
};

/**
 * @brief Pane whose position fn_80351444 sets
 */
struct Unk80351444Pane {
    u8 pad_0x00[0x2C];  // offset 0x0, size 0x2C
    f32 field_0x2C;    // offset 0x2C, size 0x4
    f32 field_0x30;    // offset 0x30, size 0x4
    f32 field_0x34;    // offset 0x34, size 0x4
};

/**
 * @brief Entry whose flag fn_80351444 updates
 */
struct Unk80351444Entry {
    u8 pad_0x00[0xB7];  // offset 0x0, size 0xB7
    u8 field_0xB7;     // offset 0xB7, size 0x1
};

/**
 * @brief Argument of fn_80351444
 */
struct Unk80351444Arg {
    u8 pad_0x00[0x34];   // offset 0x0, size 0x34
    u8 field_0x34;      // offset 0x34, size 0x1
    u8 pad_0x35[0xBE7];  // offset 0x35, size 0xBE7
    u8 field_0xC1C;     // offset 0xC1C, size 0x1
    u8 pad_0xC1D[3];     // offset 0xC1D, size 0x3
    u32 field_0xC20[5];  // offset 0xC20, size 0x14
    u8 field_0xC34;     // offset 0xC34, size 0x1
    u8 pad_0xC35[0xF];   // offset 0xC35, size 0xF
    u8 field_0xC44;     // offset 0xC44, size 0x1
};

/**
 * @brief Drives the layout animation state and the per-pane flags
 *
 * @param pObj Object
 * @param pArg Settings object
 */
extern "C" void fn_80351444(Unk80351444* pObj, Unk80351444Arg* pArg) {
    int i;
    int r31 = pArg->field_0xC1C;
    s32 animFrame;

    if (pArg->field_0xC44 != 0) {
        r31 = 0;
    }
    int reverse = (r31 != 0 || pArg->field_0x34 != 0) ? 1 : 0;

    animFrame = -pArg->field_0xC34;
    reverseAnmHDirection__11RPSysLayoutFb(pObj->mpLayout, reverse);

    if ((pObj->field_0x14 == 0 || pObj->field_0x14 == 3) && pObj->field_0x4 != 0) {
        startDynAnmIn__11RPSysLayoutFs(pObj->mpLayout, (s16)animFrame);
        pObj->field_0x14 = 1;
    }
    if ((pObj->field_0x14 == 1 || pObj->field_0x14 == 2) && pObj->field_0x4 == 0) {
        startDynAnmOut__11RPSysLayoutFs(pObj->mpLayout, (s16)animFrame);
        pObj->field_0x14 = 3;
    }
    if (pObj->field_0x14 == 1 && isFinishedDynAnmIn__11RPSysLayoutFv(pObj->mpLayout)) {
        pObj->field_0x14 = 2;
    }
    if (pObj->field_0x14 == 3 && isFinishedDynAnmOut__11RPSysLayoutFv(pObj->mpLayout)) {
        pObj->field_0x14 = 0;
    }

    const u32* pMask = pArg->field_0xC20;

    for (i = 0; i < 10; i++) {
        Unk80351444Entry* pEntry = (Unk80351444Entry*)pObj->field_0x1C[i];

        if (pMask[i / 30] & (1 << (i % 30))) {
            pEntry->field_0xB7 |= 1;
        } else {
            pEntry->field_0xB7 &= ~1;
        }
    }

    f32 f0 = lbl_804C6958;
    f32* pTable = lbl_803CAB88 + (sTVMode__Q23EGG6Screen != 0 ? 8 : 0);
    f32 f2 = pTable[r31 * 2];
    f32 f1 = pTable[r31 * 2 + 1];
    Unk80351444Pane* pPane = (Unk80351444Pane*)pObj->field_0x18;

    pPane->field_0x2C = f2;
    pPane->field_0x30 = f1;
    pPane->field_0x34 = f0;

    calc__11RPSysLayoutFv(pObj->mpLayout);
}

extern "C" void fn_803516D4(Unk8035170C* pObj) {
    reset__11RPSysLayoutFv(pObj->mpLayout);
    pObj->mState = 0;
}

/**
 * @brief Creates the layout and finds its panes
 *
 * @param pObj Object
 * @param pAccessor Layout resource accessor
 */
extern "C" void fn_8035170C(Unk8035170C* pObj, void* pAccessor) {
    char buf[0x48];

    pObj->mpLayout = create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, pAccessor, lbl_803934F8);
    pObj->mpPane = findPane__11RPSysLayoutFPCc(pObj->mpLayout, lbl_803934F8 + 0xD);

    for (int i = 0; i < 10; i++) {
        sprintf(buf, lbl_803934F8 + 0x16, i + 1);
        pObj->mPanes[i] =
            findPane__11RPSysLayoutFPCc(pObj->mpLayout, buf);
    }

    pObj->mState = 0;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_803517B4(void* pObj, int freeFlag) __attribute__((never_inline)) {
    if (pObj != NULL) {
        __dt__18IRPSysHostIOSocketFv((u8*)pObj + 0xC, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Adjusts the object pointer and forwards it to the destructor
 *
 * @param pObj Object
 * @param freeFlag Whether the object should be freed
 */
extern "C" void fn_80351810(void* pObj, int freeFlag) {
    fn_803517B4((u8*)pObj - 0xC, freeFlag);
}

/**
 * @brief Tests whether the object state is idle
 *
 * @param pObj Object
 */
extern "C" int fn_80351818(Unk8035170C* pObj) {
    return pObj->mState == 0;
}

/**
 * @brief Draws the layout of the specified object
 *
 * @param pObj Object
 */
extern "C" void fn_80351828(Unk8035170C* pObj) {
    draw__11RPSysLayoutFv(pObj->mpLayout);
}

/**
 * @brief Resets the layout, unbinds its animations and clears the state
 *
 * @param pObj Object
 */
/**
 * @brief One animation object used by fn_80351830
 */
struct Unk80351830Anm {
    u8 pad_0x00[0x5];   // offset 0x0, size 0x5
    u8 field_0x5;      // offset 0x5, size 0x1
    u16 field_0x6;     // offset 0x6, size 0x2
    s16 field_0x8;     // offset 0x8, size 0x2
    u8 pad_0xA[0xA];    // offset 0xA, size 0xA
    f32 field_0x14;    // offset 0x14, size 0x4
};

/**
 * @brief Entry whose flag fn_80351830 updates
 */
struct Unk80351830Entry {
    u8 pad_0x00[0xB7];  // offset 0x0, size 0xB7
    u8 field_0xB7;     // offset 0xB7, size 0x1
};

/**
 * @brief Group of four entries of the object updated by fn_80351830
 */
struct Unk80351830Group {
    void* field_0x0;    // offset 0x0, size 0x4
    void* field_0x4;    // offset 0x4, size 0x4
    u8 pad_0x8[0x4];     // offset 0x8, size 0x4
    void* field_0xC;    // offset 0xC, size 0x4
    void* field_0x10;   // offset 0x10, size 0x4
    u8 pad_0x14[0x4];    // offset 0x14, size 0x4
};

/**
 * @brief Object updated by fn_80351830
 */
struct Unk80351830 {
    u8 pad_0x00[0x4];        // offset 0x0, size 0x4
    u8 field_0x4;           // offset 0x4, size 0x1
    u8 pad_0x05[0xB];        // offset 0x5, size 0xB
    void* mpLayout;         // offset 0x10, size 0x4
    s32 field_0x14;         // offset 0x14, size 0x4
    u8 pad_0x18[0x4];        // offset 0x18, size 0x4
    Unk80351830Group groups[5]; // offset 0x1C, size 0x78
    void* panes[0x5B];       // offset 0x94, size 0x16C
};

/**
 * @brief Argument of fn_80351830
 */
struct Unk80351830Arg {
    u8 pad_0x00[0xC1C];  // offset 0x0, size 0xC1C
    u8 field_0xC1C;     // offset 0xC1C, size 0x1
    u8 pad_0xC1D[3];     // offset 0xC1D, size 0x3
    u32 field_0xC20[5];  // offset 0xC20, size 0x14
    u8 pad_0xC34[4];     // offset 0xC34, size 0x4
    s32 field_0xC38;    // offset 0xC38, size 0x4
};

/**
 * @brief Drives the layout animation state and the per-pane flags
 *
 * @param pObj Object
 * @param pArg Settings object
 */
extern "C" void fn_80351830(Unk80351830* pObj, Unk80351830Arg* pArg) {
    int g;
    int i;
    int r31 = pArg->field_0xC1C;

    if ((pObj->field_0x14 == 0 || pObj->field_0x14 == 3) && pObj->field_0x4 != 0) {
        startDynAnmIn__11RPSysLayoutFs(pObj->mpLayout, 0);
        pObj->field_0x14 = 1;
        unbindAllAnmObj__11RPSysLayoutFv(pObj->mpLayout);
        Unk80351830Anm* pAnm = (Unk80351830Anm*)*(void**)((u8*)pObj + pArg->field_0xC38 * 0xC + 0x24);

        bindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(pObj->mpLayout, pAnm);
        pAnm->field_0x14 = (f32)pAnm->field_0x8;
        pAnm->field_0x5 = 0;
        pAnm->field_0x6 = 1;
    }
    if ((pObj->field_0x14 == 1 || pObj->field_0x14 == 2) && pObj->field_0x4 == 0) {
        startDynAnmOut__11RPSysLayoutFs(pObj->mpLayout, 0);
        pObj->field_0x14 = 3;
    }
    if (pObj->field_0x14 == 1 && isFinishedDynAnmIn__11RPSysLayoutFv(pObj->mpLayout)) {
        pObj->field_0x14 = 2;
    }
    if (pObj->field_0x14 == 3 && isFinishedDynAnmOut__11RPSysLayoutFv(pObj->mpLayout)) {
        pObj->field_0x14 = 0;
    }

    for (g = 0; g < 5; g++) {
        Unk80351830Entry* pEntry;

        if ((pEntry = (Unk80351830Entry*)pObj->groups[g].field_0x0) != NULL) {
            pEntry->field_0xB7 = (pEntry->field_0xB7 & ~1) | (pArg->field_0xC38 > g * 2);
        }
        if ((pEntry = (Unk80351830Entry*)pObj->groups[g].field_0x4) != NULL) {
            pEntry->field_0xB7 = (pEntry->field_0xB7 & ~1) | (pArg->field_0xC38 > g * 2);
        }
        if ((pEntry = (Unk80351830Entry*)pObj->groups[g].field_0xC) != NULL) {
            pEntry->field_0xB7 = (pEntry->field_0xB7 & ~1) | (pArg->field_0xC38 > g * 2 + 1);
        }
        if ((pEntry = (Unk80351830Entry*)pObj->groups[g].field_0x10) != NULL) {
            pEntry->field_0xB7 = (pEntry->field_0xB7 & ~1) | (pArg->field_0xC38 > g * 2 + 1);
        }
    }

    const u32* pMask = pArg->field_0xC20;

    for (i = 0; i < 0x5B; i++) {
        Unk80351830Entry* pEntry = (Unk80351830Entry*)pObj->panes[i];

        if (pMask[i / 30] & (1 << (i % 30))) {
            pEntry->field_0xB7 |= 1;
        } else {
            pEntry->field_0xB7 &= ~1;
        }
    }

    f32* pTable = lbl_803CABF0 + (sTVMode__Q23EGG6Screen != 0 ? 8 : 0);
    f32 f1 = pTable[r31 * 2];
    f32 f0 = pTable[r31 * 2 + 1];

    calc__11RPSysLayoutFv(pObj->mpLayout);
}

extern "C" void fn_80351B30(Unk8035170C* pObj) {
    reset__11RPSysLayoutFv(pObj->mpLayout);
    unbindAllAnmObj__11RPSysLayoutFv(pObj->mpLayout);
    pObj->mState = 0;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_80351CAC(void* pObj, int freeFlag) __attribute__((never_inline)) {
    if (pObj != NULL) {
        __dt__18IRPSysHostIOSocketFv((u8*)pObj + 0xC, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Adjusts the object pointer and forwards it to the destructor
 *
 * @param pObj Object
 * @param freeFlag Whether the object should be freed
 */
extern "C" void fn_80351D08(void* pObj, int freeFlag) {
    fn_80351CAC((u8*)pObj - 0xC, freeFlag);
}

/**
 * @brief Tests whether the object at the start of the layout is idle
 *
 * @param pObj Object
 */
extern "C" int fn_80351D10(Unk8035170C* pObj) {
    return pObj->mpLayout == NULL;
}

/**
 * @brief Draws the layout of the specified object and its field
 *
 * @param pObj Object
 */
extern "C" void fn_80351D20(Unk80351D20* pObj) {
    draw__11RPSysLayoutFv(pObj->mpLayout);
    fn_801CFE90(pObj->mpField_0x28);
}

/**
 * @brief Element of the arrays reset by the scene reset function
 */
struct BowElem {
    // total size: 0x40
    void* mpLayout;    // offset 0x0, size 0x4
    u8 pad_0x04[0x3C];  // offset 0x4, size 0x3C
};

/**
 * @brief Group of ten elements
 */
struct BowGroup {
    // total size: 0x2C0
    BowElem elems[10];  // offset 0x0, size 0x280
    u8 pad_0x280[0x40]; // offset 0x280, size 0x40
};

/**
 * @brief Object operated on by the scene reset function
 */
struct Unk80350F78 {
    // total size: 0xBD0
    u8 pad_0x00[0x10];  // offset 0x0, size 0x10
    void* mpLayout;    // offset 0x10, size 0x4
    BowGroup groups[4]; // offset 0x14, size 0xB00
    u8 pad_0xB14[0x8C]; // offset 0xB14, size 0x8C
    u32 field_0xBA0;    // offset 0xBA0, size 0x4
    u32 field_0xBA4;    // offset 0xBA4, size 0x4
    u32 field_0xBA8;    // offset 0xBA8, size 0x4
    u8 pad_0xBAC[0x20]; // offset 0xBAC, size 0x20
    u32 field_0xBCC;    // offset 0xBCC, size 0x4
};

/**
 * @brief Resets every layout of the object and clears its fields
 *
 * @param pObj Object
 */
extern "C" void fn_80350F78(Unk80350F78* pObj) {
    reset__11RPSysLayoutFv(pObj->mpLayout);

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 10; j++) {
            reset__11RPSysLayoutFv(pObj->groups[i].elems[j].mpLayout);
        }
    }

    pObj->field_0xBA4 = 0;
    pObj->field_0xBA0 = 0;
    pObj->field_0xBA8 = 0;
    pObj->field_0xBCC = 0;
}

/**
 * @brief Pane of the layout used by fn_80350FF4
 */
struct LytPane {
    u8 pad_0x00[0x2C];  // offset 0x0, size 0x2C
    f32 field_0x2C;    // offset 0x2C, size 0x4
    f32 field_0x30;    // offset 0x30, size 0x4
    f32 field_0x34;    // offset 0x34, size 0x4
    u8 pad_0x38[0x7C];  // offset 0x38, size 0x7C
    u8 field_0xB4;     // offset 0xB4, size 0x1
};

/**
 * @brief Icon with virtual methods, stored by the object
 */
class UnkIcon {
public:
    virtual void vfn0();
    virtual void vfn1(int);
};

/**
 * @brief One entry of a layout group
 */
struct Unk80350FF4Entry {
    u8 pad_0x00[0x14];    // offset 0x0, size 0x14
    void* mpLayout;       // offset 0x14, size 0x4
    void* field_0x18;     // offset 0x18, size 0x4
    void* field_0x1C;     // offset 0x1C, size 0x4
    f32 field_0x20;       // offset 0x20, size 0x4
    f32 field_0x24;       // offset 0x24, size 0x4
    void* field_0x28[3];  // offset 0x28, size 0xC
    void* field_0x34;     // offset 0x34, size 0x4
    void* field_0x38[3];  // offset 0x38, size 0xC
    void* field_0x44[3];  // offset 0x44, size 0xC
    u8 field_0x50;        // offset 0x50, size 0x1
};

/**
 * @brief Object operated on by fn_80350FF4
 */
struct Unk80350FF4 {
    u8 pad_0x00[0x10];     // offset 0x0, size 0x10
    void* mpLayout;       // offset 0x10, size 0x4
    u8 pad_0x14[0xB00];    // offset 0x14, size 0xB00
    void* field_0xB14[10]; // offset 0xB14, size 0x28
    void* field_0xB3C;     // offset 0xB3C, size 0x4
    void* field_0xB40[10]; // offset 0xB40, size 0x28
    void* field_0xB68;     // offset 0xB68, size 0x4
    void* field_0xB6C[4];  // offset 0xB6C, size 0x10
    s32 field_0xB7C;      // offset 0xB7C, size 0x4
    UnkIcon* field_0xB80[4]; // offset 0xB80, size 0x10
    void* field_0xB90[4];  // offset 0xB90, size 0x10
    u8 pad_0xBA0[0xC];     // offset 0xBA0, size 0xC
    f32 field_0xBAC;      // offset 0xBAC, size 0x4
    f32 field_0xBB0;      // offset 0xBB0, size 0x4
    f32 field_0xBB4;      // offset 0xBB4, size 0x4
    void* field_0xBB8;     // offset 0xBB8, size 0x4
    void* field_0xBBC;     // offset 0xBBC, size 0x4
    u8 pad_0xBC0[0xC];     // offset 0xBC0, size 0xC
    s32 field_0xBCC;      // offset 0xBCC, size 0x4
};

/**
 * @brief Creates the layouts, panes and text boxes of the object
 *
 * @param pObj Object
 * @param pAccessor Layout resource accessor
 * @param arg3 Value stored in the object state
 */
extern "C" void fn_80350FF4(Unk80350FF4* pObj, void* pAccessor, s32 arg3) {
    char buf[0x40];
    Unk80350FF4Entry* pEntry;
    LytPane* pPane;

    pObj->field_0xB7C = arg3;
    pObj->mpLayout = create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, pAccessor, lbl_80393410);
    for (int i = 0; i < 10; i++) {
        sprintf(buf, lbl_80393410 + 0xF, i + 1);
        pObj->field_0xB14[i] = findPane__11RPSysLayoutFPCc(pObj->mpLayout, buf);
        sprintf(buf, lbl_80393410 + 0x20, i + 1);
        pObj->field_0xB40[i] = findTextBox__11RPSysLayoutFPCc(pObj->mpLayout, buf);
    }
    pObj->field_0xB3C = findPane__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393410 + 0x2F);
    pObj->field_0xB68 = findTextBox__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393410 + 0x3E);
    for (int i = 0; i < 4; i++) {
        sprintf(buf, lbl_80393410 + 0x4B, i);
        pObj->field_0xB6C[i] = findPicture__11RPSysLayoutFPCc(pObj->mpLayout, buf);
    }
    pPane = (LytPane*)findPane__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393410 + 0x5B);
    pObj->field_0xBB8 = pPane;
    pObj->field_0xBAC = pPane->field_0x2C;
    pObj->field_0xBB0 = pPane->field_0x30;
    pObj->field_0xBB4 = pPane->field_0x34;
    pObj->field_0xBBC = findPane__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393410 + 0x6A);
    u8* pGroup = (u8*)pObj;
    for (int j = 0; j < 4; j++) {
        pEntry = (Unk80350FF4Entry*)pGroup;
        for (int k = 0; k < 11; k++) {
            if (k < 9) {
                pEntry->mpLayout =
                    create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
                        NULL, pAccessor, lbl_80393410 + 0x73);
            } else {
                pEntry->mpLayout =
                    create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
                        NULL, pAccessor, lbl_80393410 + 0x82);
            }
            pEntry->field_0x18 = findPane__11RPSysLayoutFPCc(pEntry->mpLayout, lbl_80393410 + 0x91);
            pEntry->field_0x1C = findPane__11RPSysLayoutFPCc(pEntry->mpLayout, lbl_80393410 + 0x6A);
            pEntry->field_0x50 = ((LytPane*)pEntry->field_0x18)->field_0xB4;
            pEntry->field_0x20 = ((LytPane*)pObj->field_0xB14[k])->field_0x2C;
            pEntry->field_0x24 = ((LytPane*)pObj->field_0xB6C[j])->field_0x30;
            for (int m = 0; m < 3; m++) {
                sprintf(buf, lbl_80393410 + 0x9E, m + 1);
                pEntry->field_0x28[m] = findTextBox__11RPSysLayoutFPCc(pEntry->mpLayout, buf);
                sprintf(buf, lbl_80393410 + 0xAB, m + 1);
                pEntry->field_0x38[m] = findPane__11RPSysLayoutFPCc(pEntry->mpLayout, buf);
                sprintf(buf, lbl_80393410 + 0xB9, m + 1);
                pEntry->field_0x44[m] = findPane__11RPSysLayoutFPCc(pEntry->mpLayout, buf);
            }
            pEntry->field_0x34 = findTextBox__11RPSysLayoutFPCc(pEntry->mpLayout, lbl_80393410 + 0xC6);
            pEntry = (Unk80350FF4Entry*)((u8*)pEntry + 0x40);
        }
        pGroup += 0x2C0;
    }
    for (int i = 0; i < 4; i++) {
        sprintf(buf, lbl_80393410 + 0xD1, i);
        pObj->field_0xB90[i] = findPane__11RPSysLayoutFPCc(pObj->mpLayout, buf);
        pObj->field_0xB80[i]->vfn1(0);
    }
    pObj->field_0xBCC = 0;
}

/**
 * @brief One pane/animation entry of the layout object
 */
struct Unk80351B70Entry {
    // total size: 0xC
    void* field_0x0;  // at 0x0
    void* field_0x4;  // at 0x4
    void* field_0x8;  // at 0x8
};

/**
 * @brief Layout object initialized by fn_80351B70
 */
struct Unk80351B70 {
    // total size: 0x200
    u8 pad_0x00[0x10];             // at 0x0
    void* mpLayout;               // at 0x10
    s32 field_0x14;               // at 0x14
    void* mpPane;                 // at 0x18
    Unk80351B70Entry entries[10];  // at 0x1C
    void* panes[0x5B];             // at 0x94
};

extern "C" {
char lbl_80393520[];
}
extern "C" void* createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pLayout, void* pHeap, void* pAccessor, const char* pName);

/**
 * @brief Creates the layout, panes and animations for the object
 */
extern "C" void fn_80351B70(Unk80351B70* pObj, void* pAccessor) {
    char buf[0x100];
    int i;

    pObj->mpLayout = create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, pAccessor, lbl_80393520);
    pObj->mpPane = findPane__11RPSysLayoutFPCc(pObj->mpLayout, lbl_80393520 + 0xD);
    for (i = 0; i < 10; i++) {
        Unk80351B70Entry* pEntry = &pObj->entries[i];

        pEntry->field_0x4 = NULL;
        pEntry->field_0x0 = NULL;
        if (i != 0) {
            sprintf(buf, lbl_80393520 + 0x16, i + 4);
            pEntry->field_0x0 = findPane__11RPSysLayoutFPCc(pObj->mpLayout, buf);
            sprintf(buf, lbl_80393520 + 0x26, i + 4);
            pEntry->field_0x4 = findPane__11RPSysLayoutFPCc(pObj->mpLayout, buf);
        }
        sprintf(buf, lbl_80393520 + 0x34, i);
        pEntry->field_0x8 = createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
            pObj->mpLayout, NULL, pAccessor, buf);
    }
    for (int j = 0; j < 0x5B; j++) {
        sprintf(buf, lbl_80393520 + 0x4C, j);
        pObj->panes[j] = findPane__11RPSysLayoutFPCc(pObj->mpLayout, buf);
    }
    pObj->field_0x14 = 0;
}
