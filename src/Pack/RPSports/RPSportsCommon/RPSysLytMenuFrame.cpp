#include <types.h>

#include <nw4r/lyt/lyt_pane.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

// Forward declarations
struct UnkLytMenuFrame;
struct UnkPane;

// Declarations of functions defined in other units
extern "C" void draw__11RPSysLayoutFv(void* pLayout);
extern "C" void fn_801D8BC8(UnkLytMenuFrame* pObj, u32 value);
extern "C" int fn_801D8C68(UnkPane* pPane, int value);
extern "C" int fn_801D8C9C(UnkPane* pPane, int value);
extern "C" void play__14RPSysLytAnmObjFs(void* pAnmObj, s16 frame);
extern "C" void setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlPCw(void* pTextBox, void* pMsg, u32 a, u32 b, u16* pStr);
extern "C" void* findPane__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" void* castToBounding__11RPSysLayoutFPQ34nw4r3lyt4Pane(void* pPane);
extern "C" int isInsideBounding__11RPSysLayoutFP16RPSysLytBoundingRCQ23EGG8Vector2f(void* pLayout, void* pBounding, const void* pPoint);
extern "C" f32 lbl_804C1DC8;
extern "C" f32 lbl_804C1DD0;
extern "C" void fn_801D0D10(f32* pDst, u8* pSrc);
extern "C" void* spInstance__13RPSndAudioMgr;
extern "C" void startPointCursorSe__13RPSndAudioMgrFPCcRCQ34nw4r4math4VEC2fUl(
    void* pMgr, const char* pName, const void* pVec, f32 pan, u32 arg);
extern "C" u16 sTVModeWidths__Q23EGG6Screen;
extern "C" u16 sTVModeHeights__Q23EGG6Screen;
extern "C" s32 sTVMode__Q23EGG6Screen;
extern "C" void* sInstance__Q23EGG17CoreControllerMgr;
extern "C" void* getNthController__Q23EGG17CoreControllerMgrFi(void* pMgr,
                                                              int index);
extern "C" void
rumble__19RPSysCoreControllerFQ219RPSysCoreController14ERumblePattern(
    void* pCtrl, int pattern);
extern "C" void fn_801D8CD0(UnkLytMenuFrame* pObj);
extern "C" void fn_801D8D30(UnkLytMenuFrame* pObj);
extern "C" void fn_801D8D90(UnkLytMenuFrame* pObj);

struct UnkLytMenuFrame {
    u32 field_00;             // 0x00
    u32 field_04;             // 0x04
    u32 field_08;             // 0x08
    void* field_0C;           // 0x0C
    u8 field_10;              // 0x10
    u8 field_11;              // 0x11
    u8 pad_12[0x14 - 0x12];    // 0x12
    u32 field_14;             // 0x14
    void* field_18;           // 0x18
    void* field_1C;           // 0x1C
    u8 pad_20[4];             // 0x20
    u32 field_24;             // 0x24
    void* field_28;           // 0x28
    void* field_2C;           // 0x2C
    u32 field_30;             // 0x30
    u8 field_34;              // 0x34
    u8 pad_35[0x38 - 0x35];    // 0x35
    void* field_38[2];        // 0x38
    void* field_40;           // 0x40
    u8 field_44;              // 0x44
    u8 pad_45[0x48 - 0x45];    // 0x45
    u32 field_48;             // 0x48
    u32 field_4C;             // 0x4C
    u32 field_50;             // 0x50
    u32 field_54;             // 0x54
    u32 field_58;             // 0x58
    u16 field_5C[0x20];        // 0x5C
    void* field_9C;           // 0x9C
    u32 field_A0;             // 0xA0
    void* field_A4;           // 0xA4
    u8 field_A8;              // 0xA8
    u8 pad_A9[0xAC - 0xA9];    // 0xA9
    u32 field_AC;             // 0xAC
    u32 field_B0;             // 0xB0
    u32 field_B4;             // 0xB4
    u32 field_B8;             // 0xB8
    u32 field_BC;             // 0xBC
    u16 field_C0[0x20];        // 0xC0
    void* field_100;          // 0x100
    void* field_104;          // 0x104
    u8 field_108;             // 0x108
    u8 field_109;             // 0x109
    u8 field_10A;             // 0x10A
    u8 pad_10B[0x10C - 0x10B]; // 0x10B
    u32 field_10C;            // 0x10C
    u32 field_110;            // 0x110
    u8 pad_114[0x118 - 0x114]; // 0x114
    u32 field_118;            // 0x118
    u32 field_11C;            // 0x11C
    u32 field_120;            // 0x120
    u8 field_124;             // 0x124
    u8 pad_125[0x126 - 0x125]; // 0x125
    u16 field_126[0x20];      // 0x126
    u8 pad_166[0x168 - 0x166]; // 0x166
    void* field_168;          // 0x168
    void* field_16C;          // 0x16C
    u32 field_170;            // 0x170
    void* field_174;          // 0x174
    u8 field_178;             // 0x178
    u8 field_179;             // 0x179
    u8 field_17A;             // 0x17A
    u8 pad_17B[0x17C - 0x17B]; // 0x17B
    u32 field_17C;            // 0x17C
    u32 field_180;            // 0x180
    void* field_184;          // 0x184
    u32 field_188;            // 0x188
    u32 field_18C;            // 0x18C
    u16 field_190[0x20];      // 0x190
    void* field_1D0;          // 0x1D0
    void* field_1D4;          // 0x1D4
    u8 field_1D8;             // 0x1D8
    u8 field_1D9;             // 0x1D9
    u8 field_1DA;             // 0x1DA
    u8 pad_1DB[0x1DC - 0x1DB]; // 0x1DB
    u32 field_1DC;            // 0x1DC
    u32 field_1E0;            // 0x1E0
    void* field_1E4;          // 0x1E4
    u32 field_1E8;            // 0x1E8
    u32 field_1EC;            // 0x1EC
    u16 field_1F0[0x20];      // 0x1F0
    void* field_230;          // 0x230
    void* field_234;          // 0x234
    void* field_238;          // 0x238
    void* field_23C;          // 0x23C
    void* field_240;          // 0x240
    void* field_244;          // 0x244
    void* field_248;          // 0x248
    void* field_24C;          // 0x24C
    void* field_250;          // 0x250
    void* field_254;          // 0x254
    void* field_258;          // 0x258
    void* field_25C;          // 0x25C
    void* field_260;          // 0x260
    void* field_264;          // 0x264
    void* field_268;          // 0x268
    void* field_26C;          // 0x26C
    void* field_270;          // 0x270
    void* field_274;          // 0x274
    void* field_278;          // 0x278
    void* field_27C;          // 0x27C
    void* field_280;          // 0x280
    void* field_284;          // 0x284
};

// Callback list with three parallel pointer-to-member-function arrays
struct UnkLytMenuFrameCallback {
    s32 field_00;                     // 0x00
    s32 field_04;                     // 0x04
    s32 field_08;                     // 0x08
    s32 field_0C;                     // 0x0C
    u8 field_10;                      // 0x10
    u8 field_11;                      // 0x11
    u8 pad_12[2];                     // 0x12
    UnkLytMenuFrameCallback* field_14; // 0x14
    void* field_18;                   // 0x18
    void* field_1C;                   // 0x1C
    void* field_20;                   // 0x20
    s32 field_24;                     // 0x24
    u8 field_28;                      // 0x28
};

typedef void (UnkLytMenuFrameCallback::*UnkCallback)(void);

struct UnkPane {
    s32 field_00;            // 0x00
    u8 byte_04;              // 0x04
    u8 byte_05;              // 0x05
    u8 pad_06[0x08 - 0x06];   // 0x06
    s32 field_08;            // 0x08
    u32 field_0C;            // 0x0C
    u8 byte_10;              // 0x10
    u8 pad_11[0x14 - 0x11];   // 0x11
    u32 field_14;            // 0x14
    u32 field_18;            // 0x18
    u32 field_1C;            // 0x1C
    u32 field_20;            // 0x20
    u8 pad_24[0x2C - 0x24];   // 0x24
    f32 field_2C;            // 0x2C
    f32 field_30;            // 0x30
    f32 field_34;            // 0x34
    u8 pad_38[0xB7 - 0x38];   // 0x38
    u8 byte_B7;              // 0xB7
};

struct Vec3 {
    u32 x, y, z;
};

struct UnkMeasure {
    u8 pad_00[4];            // 0x00
    u8 byte_04;              // 0x04
    u8 byte_05;              // 0x05
    u16 field_06;            // 0x06
    s16 field_08;            // 0x08
    s16 field_0A;            // 0x0A
    u8 pad_0C[0x10 - 0x0C];   // 0x0C
    f32 field_10;            // 0x10
    f32 field_14;            // 0x14
    u8 pad_18[0x90 - 0x18];   // 0x18
    f32 field_90;            // 0x90
    u8 pad_94[0xA0 - 0x94];   // 0x94
    f32 field_A0;            // 0xA0
};

extern "C" void fn_801D6014(void) {}

extern "C" void fn_801D615C(void) {}

extern "C" void fn_801D65C0(void) {}

extern "C" void fn_801D670C(void) {}

extern "C" void fn_801D68F0(void) {}

extern "C" void fn_801D6AE0(void) {}

extern "C" void fn_801D6E3C(void) {}

extern "C" void fn_801D70D4(void) {}

extern "C" void fn_801D7898(void) {}

extern "C" void fn_801D789C(void) {}

extern "C" void fn_801D7BBC(void) {}

extern "C" void fn_801D7BC0(void) {}

extern "C" u32 fn_801D6710(UnkLytMenuFrame* pObj) {
    return pObj->field_170;
}

extern "C" void fn_801D7210(UnkLytMenuFrame* pObj, u32 value) {
    pObj->field_A0 = value;
    fn_801D8BC8((UnkLytMenuFrame*)pObj->field_2C, 5);
}

extern "C" void fn_801D6358(UnkLytMenuFrame* pObj) {
    pObj->field_179 = 1;
    pObj->field_178 = 0;
}

extern "C" void fn_801D636C(UnkLytMenuFrame* pObj) {
    pObj->field_178 = 1;
    pObj->field_179 = 0;
}

extern "C" void fn_801D67A8(UnkLytMenuFrame* pObj) {
    pObj->field_109 = 1;
    pObj->field_108 = 0;
}

extern "C" void fn_801D8BA4(UnkLytMenuFrame* pObj, u32 value) {
    pObj->field_04 = value;
    pObj->field_00 = value;
    pObj->field_08 = value;
    pObj->field_10 = 1;
    pObj->field_11 = 0;
    pObj->field_0C = 0;
}

extern "C" void fn_801D68D4(UnkLytMenuFrame* pObj) {
    if (pObj->field_109 != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_104, 3);
    }
}

extern "C" void fn_801D6E20(UnkLytMenuFrame* pObj) {
    if (pObj->field_A8 != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_A4, 1);
    }
}

extern "C" void fn_801D70B8(UnkLytMenuFrame* pObj) {
    if (pObj->field_44 != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_40, 1);
    }
}

extern "C" void fn_801D7DCC(UnkLytMenuFrame* pObj) {
    if (*(u32*)pObj->field_0C != 0) {
        draw__11RPSysLayoutFv(pObj->field_23C);
    }
}

extern "C" int fn_801D7374(UnkLytMenuFrame* pObj) {
    u8* p = (u8*)pObj->field_2C;
    int result = 0;
    if (*(s32*)p == 2 && p[0x10] == 0) {
        result = 1;
    }
    return result;
}

extern "C" bool fn_801D71E0(UnkLytMenuFrame* pObj) {
    return fn_801D8C68((UnkPane*)pObj->field_2C, 5) == 0;
}

extern "C" void fn_801D5FE0(UnkLytMenuFrame* pObj) {
    if (pObj->field_1D9 != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_1D4, 4);
    } else if (pObj->field_1DA != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_1D4, 3);
    }
}

extern "C" void fn_801D658C(UnkLytMenuFrame* pObj) {
    if (pObj->field_179 != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_174, 4);
    } else if (pObj->field_17A != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_174, 3);
    }
}

extern "C" int fn_801D8C68(UnkPane* pPane, int value) {
    int result = 0;
    if (value == pPane->field_00 || (value == pPane->field_08 && pPane->byte_10 != 0)) {
        result = 1;
    }
    return result;
}

extern "C" int fn_801D8C9C(UnkPane* pPane, int value) {
    int result = 0;
    if (value == pPane->field_00) {
        if (value == pPane->field_08 || pPane->byte_10 == 0) {
            result = 1;
        }
    }
    return result;
}

extern "C" void fn_801D7B78(UnkLytMenuFrame* pObj) {
    UnkMeasure* p = (UnkMeasure*)pObj->field_244;
    p->field_14 = (f32)p->field_08;
    p->byte_05 = 0;
    p->field_06 = 1;
}

extern "C" void fn_801D7CE0(UnkLytMenuFrame* pObj) {
    UnkMeasure* p = (UnkMeasure*)pObj->field_240;
    p->field_14 = (f32)p->field_08;
    p->byte_05 = 0;
    p->field_06 = 1;
}

extern "C" void fn_801D8B60(UnkLytMenuFrame* pObj, Vec3* pA, Vec3* pB, int index) {
    Vec3* pDst = &((Vec3*)pObj->field_18)[index];
    pDst->x = pA->x;
    pDst->y = pA->y;
    pDst->z = pA->z;
    pDst = &((Vec3*)pObj->field_1C)[index];
    pDst->x = pB->x;
    pDst->y = pB->y;
    pDst->z = pB->z;
}

extern "C" void fn_801D67BC(UnkLytMenuFrame* pObj, s32 value) {
    if (*(u32*)pObj->field_104 == 0) {
        pObj->field_10C = value;
        pObj->field_108 = 1;
        pObj->field_109 = 0;
    } else if ((s32)pObj->field_10C != value) {
        pObj->field_10A = 1;
        pObj->field_110 = value;
        pObj->field_109 = 1;
        pObj->field_108 = 0;
    }
}

extern "C" int fn_801D70D8(UnkLytMenuFrame* pObj) {
    if (fn_801D8C9C((UnkPane*)pObj->field_2C, 0) != 0 || fn_801D8C68((UnkPane*)pObj->field_2C, 6) != 0) {
        return 1;
    }
    if (fn_801D8C9C((UnkPane*)pObj->field_2C, 2) != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_2C, 6);
        return 1;
    }
    return 0;
}

extern "C" int fn_801D715C(UnkLytMenuFrame* pObj) {
    if (fn_801D8C68((UnkPane*)pObj->field_2C, 6) == 0 && fn_801D8C68((UnkPane*)pObj->field_2C, 0) == 0) {
        return 1;
    }
    if (fn_801D8C9C((UnkPane*)pObj->field_2C, 0) != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_2C, 1);
        return 1;
    }
    return 0;
}

extern "C" int fn_801D79F0(UnkLytMenuFrame* pObj) {
    if (fn_801D8C9C((UnkPane*)pObj->field_0C, 2) != 0 || fn_801D8C68((UnkPane*)pObj->field_0C, 1) != 0) {
        return 1;
    }
    if (fn_801D8C9C((UnkPane*)pObj->field_0C, 0) != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_0C, 1);
        return 1;
    }
    return 0;
}

extern "C" void fn_801D8BDC(UnkLytMenuFrame* pObj) {
    if (pObj->field_10 != 0) {
        if (pObj->field_11 != 0) {
            fn_801D8D90(pObj);
        }
        pObj->field_04 = pObj->field_00;
        pObj->field_00 = pObj->field_08;
        pObj->field_10 = 0;
        pObj->field_0C = 0;
        fn_801D8CD0(pObj);
    }
    fn_801D8D30(pObj);
    if ((s32)pObj->field_0C < 0x7FFFFFFF) {
        pObj->field_0C = (void*)((u32)pObj->field_0C + 1);
    }
}

extern "C" void fn_801D60E0(UnkLytMenuFrame* pObj) {
    if (pObj->field_1D8 != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_1D4, 1);
    }
    if (pObj->field_1DA != 0) {
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlPCw(pObj->field_230, pObj->field_1E4, pObj->field_1E8, pObj->field_1EC, pObj->field_1F0);
        pObj->field_1D8 = 1;
        pObj->field_1DC = pObj->field_1E0;
        pObj->field_1DA = 0;
    }
}

extern "C" void fn_801D668C(UnkLytMenuFrame* pObj) {
    if (pObj->field_178 != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_174, 1);
    }
    if (pObj->field_17A != 0) {
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlPCw(pObj->field_1D0, pObj->field_184, pObj->field_188, pObj->field_18C, pObj->field_190);
        pObj->field_178 = 1;
        pObj->field_179 = 0;
        pObj->field_17C = pObj->field_180;
        pObj->field_17A = 0;
    }
}

extern "C" void fn_801D7458(UnkLytMenuFrame* pObj) {
    UnkMeasure* pAnm = (UnkMeasure*)pObj->field_254;
    if ((pAnm->byte_05 & 1) != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_2C, 2);
        play__14RPSysLytAnmObjFs(pObj->field_250, 0);
        ((UnkMeasure*)pObj->field_250)->byte_04 = 1;
        ((UnkMeasure*)pObj->field_250)->field_10 = -1.0f;
        pObj->field_34 = 0;
    }
}

extern "C" int fn_801D72EC(UnkLytMenuFrame* pObj, const void* pPoint) {
    for (int i = 0; i < 2; i++) {
        if (isInsideBounding__11RPSysLayoutFP16RPSysLytBoundingRCQ23EGG8Vector2f(pObj->field_23C, castToBounding__11RPSysLayoutFPQ34nw4r3lyt4Pane(pObj->field_38[i]), pPoint)) {
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_801D6718(UnkLytMenuFrame* pObj, u32 a, u32 b, u32 c, u16* pStr) {
    if (fn_801D8C68((UnkPane*)pObj->field_104, 3) != 0) {
        swprintf((wchar_t*)pObj->field_126, 0x20, (const wchar_t*)pStr);
        pObj->field_118 = a;
        pObj->field_124 = 1;
        pObj->field_11C = b;
        pObj->field_120 = c;
    } else {
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlPCw(pObj->field_16C, (void*)a, b, c, pStr);
    }
}

extern "C" int fn_801D7220(UnkLytMenuFrame* pObj, u32 a, u32 b) {
    if (fn_801D8C9C((UnkPane*)pObj->field_2C, 2) == 0) {
        if (a != 0) {
            if (fn_801D8C9C((UnkPane*)pObj->field_2C, 4) == 0) {
                return 0;
            }
        } else if (fn_801D8C9C((UnkPane*)pObj->field_2C, 3) == 0) {
            return 0;
        }
    }
    if (a != pObj->field_34) {
        if (a != 0) {
            pObj->field_30 = b;
            fn_801D8BC8((UnkLytMenuFrame*)pObj->field_2C, 3);
        } else {
            fn_801D8BC8((UnkLytMenuFrame*)pObj->field_2C, 4);
        }
    }
    return 1;
}

extern "C" void fn_801D5DD4(UnkLytMenuFrame* pObj) {
    if ((((UnkPane*)pObj->field_278)->byte_05 & 1) != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_1D4, 0);
    }
}

extern "C" void fn_801D6018(UnkLytMenuFrame* pObj) {
    if ((((UnkPane*)pObj->field_274)->byte_05 & 1) != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_1D4, 2);
    }
}

extern "C" void fn_801D6380(UnkLytMenuFrame* pObj) {
    if ((((UnkPane*)pObj->field_26C)->byte_05 & 1) != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_174, 0);
    }
}

extern "C" void fn_801D65C4(UnkLytMenuFrame* pObj) {
    if ((((UnkPane*)pObj->field_268)->byte_05 & 1) != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_174, 2);
    }
}

extern "C" void fn_801D680C(UnkLytMenuFrame* pObj) {
    if ((((UnkPane*)pObj->field_264)->byte_05 & 1) != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_104, 0);
    }
}

extern "C" void fn_801D68F4(UnkLytMenuFrame* pObj) {
    if ((((UnkPane*)pObj->field_260)->byte_05 & 1) != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_104, 2);
    }
}

extern "C" void fn_801D739C(UnkLytMenuFrame* pObj) {
    if ((((UnkPane*)pObj->field_24C)->byte_05 & 1) != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_2C, 0);
    }
}

extern "C" void fn_801D7664(UnkLytMenuFrame* pObj) {
    if ((((UnkPane*)pObj->field_250)->byte_05 & 1) != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_2C, 2);
    }
}

extern "C" void fn_801D7724(UnkLytMenuFrame* pObj) {
    if ((((UnkPane*)pObj->field_250)->byte_05 & 1) != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_2C, 2);
    }
}

extern "C" void fn_801D78A0(UnkLytMenuFrame* pObj) {
    if ((((UnkPane*)pObj->field_248)->byte_05 & 1) != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_2C, 2);
    }
}

extern "C" void fn_801D8BC8(UnkLytMenuFrame* pObj, u32 value) {
    pObj->field_08 = value;
    pObj->field_10 = 1;
    pObj->field_11 = 1;
}

// Extern Data
extern "C" const char* lbl_804BDC88;

// Extern Functions
extern "C" void bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
    void* pAnmObj, void* pPane, bool param);

extern "C" void fn_801D5DF4(UnkLytMenuFrame* pObj) {
    pObj->field_1D9 = 0;
    nw4r::lyt::Pane* pPane = (nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(
        pObj->field_23C, lbl_804BDC88);
    pPane->UnbindAllAnimation(true);
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        pObj->field_278, pPane, true);
    UnkMeasure* pAnm = (UnkMeasure*)pObj->field_278;
    pAnm->field_14 = (f32)pAnm->field_08;
    pAnm->byte_05 = 0;
    pAnm->field_06 = 1;
}

extern "C" void fn_801D5E9C(UnkLytMenuFrame* pObj) {
    UnkMeasure* pAnm = (UnkMeasure*)pObj->field_27C;
    if (pAnm->field_14 == (f32)(pAnm->field_0A / 2)) {
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlPCw(
            pObj->field_230, (void*)pObj->field_1E4, pObj->field_1E8,
            pObj->field_1EC, pObj->field_1F0);
        pObj->field_1DC = pObj->field_1E0;
        pObj->field_1DA = 0;
    }
    if ((((UnkMeasure*)pObj->field_27C)->byte_05 & 1) != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_1D4, 2);
    }
}

extern "C" void fn_801D5F44(UnkLytMenuFrame* pObj) {
    nw4r::lyt::Pane* pPane = (nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(
        pObj->field_23C, lbl_804BDC88);
    pPane->UnbindAllAnimation(true);
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        pObj->field_27C, pPane, true);
    UnkMeasure* pAnm = (UnkMeasure*)pObj->field_27C;
    pAnm->field_14 = (f32)pAnm->field_08;
    pAnm->byte_05 = 0;
    pAnm->field_06 = 1;
}

extern "C" void fn_801D6038(UnkLytMenuFrame* pObj) {
    pObj->field_1D8 = 0;
    nw4r::lyt::Pane* pPane = (nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(
        pObj->field_23C, lbl_804BDC88);
    pPane->UnbindAllAnimation(true);
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        pObj->field_274, pPane, true);
    UnkMeasure* pAnm = (UnkMeasure*)pObj->field_274;
    pAnm->field_14 = (f32)pAnm->field_08;
    pAnm->byte_05 = 0;
    pAnm->field_06 = 1;
}

// Extern Data
extern "C" const char* lbl_804BDC80;
extern "C" const char* lbl_804BDC84;
extern "C" u8 lbl_80384B40[];

// Extern Functions
extern "C" void* findPicture__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" void applyPlayerColor__15RPSysLytPictureFUl(void* pPicture, u32 color);
extern "C" void setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
    void* pTextBox, void* pMsg, u32 a, int b, ...);

extern "C" void fn_801D63A0(UnkLytMenuFrame* pObj) {
    pObj->field_179 = 0;
    nw4r::lyt::Pane* pPane = (nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(
        pObj->field_23C, lbl_804BDC84);
    pPane->UnbindAllAnimation(true);
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        pObj->field_26C, pPane, true);
    UnkMeasure* pAnm = (UnkMeasure*)pObj->field_26C;
    pAnm->field_14 = (f32)pAnm->field_08;
    pAnm->byte_05 = 0;
    pAnm->field_06 = 1;
}

extern "C" void fn_801D6448(UnkLytMenuFrame* pObj) {
    if (((UnkMeasure*)pObj->field_270)->field_14 ==
        (f32)(((UnkMeasure*)pObj->field_270)->field_0A / 2)) {
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlPCw(
            pObj->field_1D0, pObj->field_184, pObj->field_188, pObj->field_18C,
            pObj->field_190);
        pObj->field_17C = pObj->field_180;
        pObj->field_17A = 0;
    }
    if ((((UnkMeasure*)pObj->field_270)->byte_05 & 1) != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_174, 2);
    }
}

extern "C" void fn_801D64F0(UnkLytMenuFrame* pObj) {
    nw4r::lyt::Pane* pPane = (nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(
        pObj->field_23C, lbl_804BDC84);
    pPane->UnbindAllAnimation(true);
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        pObj->field_270, pPane, true);
    UnkMeasure* pAnm = (UnkMeasure*)pObj->field_270;
    pAnm->field_14 = (f32)pAnm->field_08;
    pAnm->byte_05 = 0;
    pAnm->field_06 = 1;
}

extern "C" void fn_801D65E4(UnkLytMenuFrame* pObj) {
    pObj->field_178 = 0;
    nw4r::lyt::Pane* pPane = (nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(
        pObj->field_23C, lbl_804BDC84);
    pPane->UnbindAllAnimation(true);
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        pObj->field_268, pPane, true);
    UnkMeasure* pAnm = (UnkMeasure*)pObj->field_268;
    pAnm->field_14 = (f32)pAnm->field_08;
    pAnm->byte_05 = 0;
    pAnm->field_06 = 1;
}

extern "C" void fn_801D682C(UnkLytMenuFrame* pObj) {
    pObj->field_109 = 0;
    nw4r::lyt::Pane* pPane = (nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(
        pObj->field_23C, lbl_804BDC80);
    pPane->UnbindAllAnimation(true);
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        pObj->field_264, pPane, true);
    UnkMeasure* pAnm = (UnkMeasure*)pObj->field_264;
    pAnm->field_14 = (f32)pAnm->field_08;
    pAnm->byte_05 = 0;
    pAnm->field_06 = 1;
}

extern "C" void fn_801D6914(UnkLytMenuFrame* pObj) {
    pObj->field_108 = 0;
    nw4r::lyt::Pane* pPane = (nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(
        pObj->field_23C, lbl_804BDC80);
    pPane->UnbindAllAnimation(true);
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        pObj->field_260, pPane, true);
    UnkMeasure* pAnm = (UnkMeasure*)pObj->field_260;
    pAnm->field_14 = (f32)pAnm->field_08;
    pAnm->byte_05 = 0;
    pAnm->field_06 = 1;
    applyPlayerColor__15RPSysLytPictureFUl(
        findPicture__11RPSysLayoutFPCc(pObj->field_23C,
                                      (const char*)lbl_80384B40 + 0x2D7),
        pObj->field_10C);
    applyPlayerColor__15RPSysLytPictureFUl(
        findPicture__11RPSysLayoutFPCc(pObj->field_23C,
                                      (const char*)lbl_80384B40 + 0x2E3),
        pObj->field_10C);
    if ((s32)pObj->field_08 == 1) {
        if ((s32)pObj->field_10C < 2) {
            setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
                pObj->field_168, pObj->field_234, pObj->field_10C + 0x1C3, 0, 0);
        }
    } else {
        ((u8*)pObj->field_168)[0xB7] &= 0xFE;
    }
}

#include <stdarg.h>

// Extern Functions
extern "C" void setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUliP16__va_list_struct(
    void* pTextBox, void* pMsg, u32 group, u32 idx, int argc,
    __va_list_struct* pArgs);
extern "C" const wchar_t* GetMsg__12RPSysMessageFUlUl(void* pMsg, u32 group, u32 idx);
extern "C" void
PreProcessEx__17RPSysTagProcessorFPCwPwUlPiiP16__va_list_struct(
    void* pProcessor, const wchar_t* pMsg, wchar_t* pBuf, u32 size, int a,
    int b, __va_list_struct* pArgs);

extern "C" void fn_801D6160(UnkLytMenuFrame* pObj, u32 a, void* pMsg, u32 c,
                           u32 d, u32 e, ...) {
    pObj->field_17C = a;
    pObj->field_180 = a;
    pObj->field_17A = 0;

    va_list args;
    va_start(args, e);

    setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUliP16__va_list_struct(
        pObj->field_1D0, pMsg, c, d, (int)e, &args[0]);

    va_end(args);
}

extern "C" void fn_801D6224(UnkLytMenuFrame* pObj, u32 a, u32 b, void* pMsg,
                           u32 d, u32 e, u32 f, ...) {
    bool changed = false;
    if (pObj->field_17A != 0) {
        if (b != 0 || a != pObj->field_180) {
            changed = true;
        }
    }
    if (pObj->field_17A == 0) {
        if (b != 0 || a != pObj->field_17C) {
            changed = true;
        }
    }
    if (!changed) {
        return;
    }

    va_list args;
    va_start(args, f);

    PreProcessEx__17RPSysTagProcessorFPCwPwUlPiiP16__va_list_struct(
        pObj->field_238, GetMsg__12RPSysMessageFUlUl(pMsg, d, e),
        (wchar_t*)pObj->field_190, 0x20, 0, f, &args[0]);
    pObj->field_180 = a;
    pObj->field_17A = 1;
    pObj->field_184 = pMsg;
    pObj->field_188 = d;
    pObj->field_18C = e;

    va_end(args);
}

// Extern Data
extern "C" const char* lbl_804BDC68;
extern "C" const char* lbl_804BDC6C;
extern "C" f32 lbl_804BDC70;
extern "C" const char* lbl_804BDC74;
extern "C" const char* lbl_804BDC78;
extern "C" const char* lbl_804BDC7C;

extern "C" void fn_801D6D84(UnkLytMenuFrame* pObj) {
    nw4r::lyt::Pane* pPane = (nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(
        pObj->field_23C, lbl_804BDC7C);
    pPane->UnbindAllAnimation(true);
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        pObj->field_25C, pPane, true);
    UnkMeasure* pAnm = (UnkMeasure*)pObj->field_25C;
    pAnm->field_14 = (f32)pAnm->field_08;
    pAnm->byte_05 = 0;
    pAnm->field_06 = 1;
}

extern "C" void fn_801D701C(UnkLytMenuFrame* pObj) {
    nw4r::lyt::Pane* pPane = (nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(
        pObj->field_23C, lbl_804BDC78);
    pPane->UnbindAllAnimation(true);
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        pObj->field_258, pPane, true);
    UnkMeasure* pAnm = (UnkMeasure*)pObj->field_258;
    pAnm->field_14 = (f32)pAnm->field_08;
    pAnm->byte_05 = 0;
    pAnm->field_06 = 1;
}

extern "C" void fn_801D73BC(UnkLytMenuFrame* pObj) {
    nw4r::lyt::Pane* pPane = (nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(
        pObj->field_23C, lbl_804BDC74);
    pPane->UnbindAllAnimation(true);
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        pObj->field_24C, pPane, true);
    UnkMeasure* pAnm = (UnkMeasure*)pObj->field_24C;
    pAnm->field_14 = (f32)pAnm->field_08;
    pAnm->byte_05 = 0;
    pAnm->field_06 = 1;
}

extern "C" void fn_801D78C0(UnkLytMenuFrame* pObj) {
    nw4r::lyt::Pane* pPane = (nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(
        pObj->field_23C, lbl_804BDC74);
    pPane->UnbindAllAnimation(true);
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        pObj->field_248, pPane, true);
    UnkMeasure* pAnm = (UnkMeasure*)pObj->field_248;
    pAnm->field_14 = (f32)pAnm->field_08;
    pAnm->byte_05 = 0;
    pAnm->field_06 = 1;
    pObj->field_34 = 0;
}

extern "C" void fn_801D7684(UnkLytMenuFrame* pObj) {
    nw4r::lyt::Pane* pPane = (nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(
        pObj->field_23C, lbl_804BDC74);
    pPane->UnbindAllAnimation(true);
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        pObj->field_250, pPane, true);
    play__14RPSysLytAnmObjFs(pObj->field_250,
                            (s16)((UnkMeasure*)pObj->field_250)->field_14);
    ((UnkMeasure*)pObj->field_250)->byte_04 = 1;
    ((UnkMeasure*)pObj->field_250)->field_10 = -1.0f;
    pObj->field_34 = 0;
}

extern "C" void fn_801D8CD0(UnkLytMenuFrame* pObj) {
    UnkLytMenuFrameCallback* pThis = (UnkLytMenuFrameCallback*)pObj;
    if (((UnkCallback*)pThis->field_18)[pThis->field_00] != NULL) {
        (pThis->field_14->*((UnkCallback*)pThis->field_18)[pThis->field_00])();
    }
}

extern "C" void fn_801D8D30(UnkLytMenuFrame* pObj) {
    UnkLytMenuFrameCallback* pThis = (UnkLytMenuFrameCallback*)pObj;
    if (((UnkCallback*)pThis->field_1C)[pThis->field_00] != NULL) {
        (pThis->field_14->*((UnkCallback*)pThis->field_1C)[pThis->field_00])();
    }
}

extern "C" void fn_801D8D90(UnkLytMenuFrame* pObj) {
    UnkLytMenuFrameCallback* pThis = (UnkLytMenuFrameCallback*)pObj;
    if (((UnkCallback*)pThis->field_20)[pThis->field_00] != NULL) {
        (pThis->field_14->*((UnkCallback*)pThis->field_20)[pThis->field_00])();
    }
}

extern "C" UnkLytMenuFrame* fn_801D8A80(UnkLytMenuFrame* pObj, void* pTarget,
                                        u32 count) {
    UnkLytMenuFrameCallback* pThis = (UnkLytMenuFrameCallback*)pObj;
    pThis->field_24 = count;
    pThis->field_14 = (UnkLytMenuFrameCallback*)pTarget;
    pThis->field_18 = new UnkCallback[pThis->field_24];
    pThis->field_1C = new UnkCallback[pThis->field_24];
    pThis->field_20 = new UnkCallback[pThis->field_24];

    for (s32 i = 0; i < pThis->field_24; i++) {
        ((UnkCallback*)pThis->field_18)[i] = NULL;
        ((UnkCallback*)pThis->field_1C)[i] = NULL;
        ((UnkCallback*)pThis->field_20)[i] = NULL;
    }

    return pObj;
}

struct UnkVec2 {
    f32 x;
    f32 y;
};

extern "C" f32 lbl_804C1DE0;

extern "C" void fn_801D7960(UnkVec2* pOut, UnkLytMenuFrame* pObj) {
    UnkPane* pPane = (UnkPane*)findPane__11RPSysLayoutFPCc(
        pObj->field_23C, (const char*)lbl_80384B40 + 0x346);
    if ((pPane->byte_B7 & 1) != 0) {
        pPane = (UnkPane*)findPane__11RPSysLayoutFPCc(pObj->field_23C,
                                                      lbl_804BDC68);
        if ((pPane->byte_B7 & 1) != 0) {
            f32 x;
            f32 y;
            y = ((UnkMeasure*)pObj->field_28)->field_A0;
            x = ((UnkMeasure*)pObj->field_28)->field_90;
            pOut->x = x;
            pOut->y = y;
            return;
        }
    }
    f32 zero = lbl_804C1DE0;
    pOut->x = zero;
    pOut->y = zero;
}

extern "C" void fn_801D6CDC(UnkLytMenuFrame* pObj) {
    UnkMeasure* pAnm = (UnkMeasure*)pObj->field_25C;
    if (pAnm->field_14 == (f32)(pAnm->field_0A / 2)) {
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlPCw(
            pObj->field_100, (void*)pObj->field_B4, pObj->field_B8,
            pObj->field_BC, pObj->field_C0);
        pObj->field_AC = pObj->field_B0;
        pObj->field_A8 = 0;
    }
    if ((((UnkMeasure*)pObj->field_25C)->byte_05 & 1) != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_A4, 0);
    }
}

extern "C" void fn_801D6F74(UnkLytMenuFrame* pObj) {
    UnkMeasure* pAnm = (UnkMeasure*)pObj->field_258;
    if (pAnm->field_14 == (f32)(pAnm->field_0A / 2)) {
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlPCw(
            pObj->field_9C, (void*)pObj->field_50, pObj->field_54,
            pObj->field_58, pObj->field_5C);
        pObj->field_48 = pObj->field_4C;
        pObj->field_44 = 0;
    }
    if ((((UnkMeasure*)pObj->field_258)->byte_05 & 1) != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_40, 0);
    }
}

struct UnkVec3f {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkLytMenuFrameVecs {
    u8 pad_00[0x10];         // 0x00
    UnkVec3f field_10[2];    // 0x10
};

struct UnkAnmGroup {
    UnkMeasure* anm[6];      // 0x00
};

struct UnkLytMenuFrameAnm {
    u8 pad_00[0x240];        // 0x00
    UnkAnmGroup groups[3];   // 0x240
};

extern "C" void fn_801D7D24(UnkLytMenuFrame* pObj) {
    UnkLytMenuFrameVecs* p = (UnkLytMenuFrameVecs*)pObj;
    for (int i = 0; i < 2; i++) {
        UnkPane* pPane = (UnkPane*)findPane__11RPSysLayoutFPCc(
            pObj->field_23C, (&lbl_804BDC68)[i]);
        f32 base = lbl_804BDC70;
        f32 off = (i == 0) ? base : -base;
        UnkVec3f pos;
        pos.z = p->field_10[i].z;
        pos.x = p->field_10[i].x;
        pos.y = p->field_10[i].y + off;
        pPane->field_2C = pos.x;
        pPane->field_30 = pos.y;
        pPane->field_34 = pos.z;
    }
}

extern "C" f32 fn_801C32BC(int type, f32 value);
extern "C" f32 lbl_804C1DCC;

extern "C" void fn_801D7A74(UnkLytMenuFrame* pObj) {
    UnkMeasure* pAnm = (UnkMeasure*)pObj->field_244;
    f32 num = pAnm->field_14;
    f32 denom = (f32)pAnm->field_0A;
    f32 ratio = num / denom;
    if ((pAnm->byte_05 & 1) != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_0C, 0);
        ratio = lbl_804C1DCC;
    }
    UnkLytMenuFrameVecs* p = (UnkLytMenuFrameVecs*)pObj;
    for (int i = 0; i < 2; i++) {
        UnkPane* pPane = (UnkPane*)findPane__11RPSysLayoutFPCc(
            pObj->field_23C, (&lbl_804BDC68)[i]);
        f32 f = fn_801C32BC(1, ratio);
        f32 base = lbl_804BDC70 * f;
        f32 off = (i == 0) ? base : -base;
        UnkVec3f pos;
        pos.z = p->field_10[i].z;
        pos.x = p->field_10[i].x;
        pos.y = p->field_10[i].y + off;
        pPane->field_2C = pos.x;
        pPane->field_30 = pos.y;
        pPane->field_34 = pos.z;
    }
}

extern "C" void fn_801D7BC4(UnkLytMenuFrame* pObj) {
    UnkMeasure* pAnm = (UnkMeasure*)pObj->field_240;
    f32 one;
    f32 num = pAnm->field_14;
    f32 denom = (f32)pAnm->field_0A;
    f32 ratio = num / denom;
    if ((pAnm->byte_05 & 1) != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_0C, 2);
        ratio = lbl_804C1DCC;
    }
    one = lbl_804C1DCC;
    UnkLytMenuFrameVecs* p = (UnkLytMenuFrameVecs*)pObj;
    for (int i = 0; i < 2; i++) {
        UnkPane* pPane = (UnkPane*)findPane__11RPSysLayoutFPCc(
            pObj->field_23C, (&lbl_804BDC68)[i]);
        f32 f = fn_801C32BC(1, ratio);
        f32 base = lbl_804BDC70 * (one - f);
        f32 off = (i == 0) ? base : -base;
        UnkVec3f pos;
        pos.z = p->field_10[i].z;
        pos.x = p->field_10[i].x;
        pos.y = p->field_10[i].y + off;
        pPane->field_2C = pos.x;
        pPane->field_30 = pos.y;
        pPane->field_34 = pos.z;
    }
}

extern "C" void fn_801D6AE4(UnkLytMenuFrame* pObj, u32 a, u32 b, u32 c,
                           u32 d, u32 e, ...) {
    pObj->field_AC = a;
    pObj->field_B0 = a;
    pObj->field_A8 = 0;

    va_list args;
    va_start(args, e);

    setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUliP16__va_list_struct(
        pObj->field_100, (void*)b, c, d, (int)e, &args[0]);

    va_end(args);
}

extern "C" void fn_801D6E40(UnkLytMenuFrame* pObj, u32 a, u32 b, void* pMsg,
                           u32 d, u32 e, u32 f, ...) {
    bool changed = false;
    if (pObj->field_44 != 0) {
        if (b != 0 || a != pObj->field_4C) {
            changed = true;
        }
    }
    if (pObj->field_44 == 0) {
        if (b != 0 || a != pObj->field_48) {
            changed = true;
        }
    }
    if (!changed) {
        return;
    }

    va_list args;
    va_start(args, f);

    PreProcessEx__17RPSysTagProcessorFPCwPwUlPiiP16__va_list_struct(
        pObj->field_238, GetMsg__12RPSysMessageFUlUl(pMsg, d, e),
        (wchar_t*)pObj->field_5C, 0x20, 0, f, &args[0]);
    pObj->field_4C = a;
    pObj->field_44 = 1;
    pObj->field_50 = (u32)pMsg;
    pObj->field_54 = d;
    pObj->field_58 = e;

    va_end(args);
}

extern "C" void fn_801D6BA8(UnkLytMenuFrame* pObj, u32 a, u32 b, void* pMsg,
                           u32 d, u32 e, u32 f, ...) {
    bool changed = false;
    if (pObj->field_A8 != 0) {
        if (b != 0 || a != pObj->field_B0) {
            changed = true;
        }
    }
    if (pObj->field_A8 == 0) {
        if (b != 0 || a != pObj->field_AC) {
            changed = true;
        }
    }
    if (!changed) {
        return;
    }

    va_list args;
    va_start(args, f);

    PreProcessEx__17RPSysTagProcessorFPCwPwUlPiiP16__va_list_struct(
        pObj->field_238, GetMsg__12RPSysMessageFUlUl(pMsg, d, e),
        (wchar_t*)pObj->field_C0, 0x20, 0, f, &args[0]);
    pObj->field_B0 = a;
    pObj->field_A8 = 1;
    pObj->field_B4 = (u32)pMsg;
    pObj->field_B8 = d;
    pObj->field_BC = e;

    va_end(args);
}

extern "C" void fn_801D6A34(UnkLytMenuFrame* pObj) {
    if (pObj->field_108 != 0) {
        fn_801D8BC8((UnkLytMenuFrame*)pObj->field_104, 1);
    }
    if (pObj->field_10A != 0) {
        pObj->field_10C = pObj->field_110;
        if (*(u32*)pObj->field_104 == 0) {
            pObj->field_10C = pObj->field_110;
            pObj->field_108 = 1;
            pObj->field_109 = 0;
        }
        pObj->field_10A = 0;
    }
    if (pObj->field_124 != 0) {
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlPCw(
            pObj->field_16C, (void*)pObj->field_118, pObj->field_11C,
            pObj->field_120, pObj->field_126);
        pObj->field_124 = 0;
    }
}

// Extern Functions
extern "C" void unbindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(void* pLayout,
                                                             void* pAnmObj);
extern "C" void bindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(void* pLayout,
                                                           void* pAnmObj);
extern "C" void calc__11RPSysLayoutFv(void* pLayout);

extern "C" void fn_801D7DE8(UnkLytMenuFrame* pObj) {
    fn_801D8BDC((UnkLytMenuFrame*)pObj->field_0C);
    fn_801D8BDC((UnkLytMenuFrame*)pObj->field_2C);
    fn_801D8BDC((UnkLytMenuFrame*)pObj->field_40);
    fn_801D8BDC((UnkLytMenuFrame*)pObj->field_A4);
    fn_801D8BDC((UnkLytMenuFrame*)pObj->field_104);
    fn_801D8BDC((UnkLytMenuFrame*)pObj->field_174);
    fn_801D8BDC((UnkLytMenuFrame*)pObj->field_1D4);

    unbindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(pObj->field_23C,
                                                  pObj->field_280);
    unbindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(pObj->field_23C,
                                                  pObj->field_284);
    if (pObj->field_08 == 0) {
        bindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(pObj->field_23C,
                                                    pObj->field_280);
    } else {
        bindAnmObj__11RPSysLayoutFP14RPSysLytAnmObj(pObj->field_23C,
                                                    pObj->field_284);
    }

    if (*(u32*)pObj->field_0C == 0) {
        UnkPane* pPane = (UnkPane*)findPane__11RPSysLayoutFPCc(
            pObj->field_23C, (const char*)lbl_80384B40 + 0x346);
        pPane->byte_B7 = (pPane->byte_B7 & 0xFE) | 0;
    } else {
        UnkPane* pPane = (UnkPane*)findPane__11RPSysLayoutFPCc(
            pObj->field_23C, (const char*)lbl_80384B40 + 0x346);
        pPane->byte_B7 = (pPane->byte_B7 & 0xFE) | 1;
    }

    if (*(u32*)pObj->field_2C == 0) {
        UnkPane* pPane = (UnkPane*)findPane__11RPSysLayoutFPCc(pObj->field_23C, lbl_804BDC74);
        pPane->byte_B7 = (pPane->byte_B7 & 0xFE) | 0;
    } else {
        UnkPane* pPane = (UnkPane*)findPane__11RPSysLayoutFPCc(pObj->field_23C, lbl_804BDC74);
        pPane->byte_B7 = (pPane->byte_B7 & 0xFE) | 1;
    }

    if (*(u32*)pObj->field_104 == 0) {
        UnkPane* pPane = (UnkPane*)findPane__11RPSysLayoutFPCc(pObj->field_23C, lbl_804BDC80);
        pPane->byte_B7 = (pPane->byte_B7 & 0xFE) | 0;
    } else {
        UnkPane* pPane = (UnkPane*)findPane__11RPSysLayoutFPCc(pObj->field_23C, lbl_804BDC80);
        pPane->byte_B7 = (pPane->byte_B7 & 0xFE) | 1;
    }

    if (*(u32*)pObj->field_174 == 0) {
        UnkPane* pPane = (UnkPane*)findPane__11RPSysLayoutFPCc(pObj->field_23C, lbl_804BDC84);
        pPane->byte_B7 = (pPane->byte_B7 & 0xFE) | 0;
    } else {
        UnkPane* pPane = (UnkPane*)findPane__11RPSysLayoutFPCc(pObj->field_23C, lbl_804BDC84);
        pPane->byte_B7 = (pPane->byte_B7 & 0xFE) | 1;
    }

    if (*(u32*)pObj->field_1D4 == 0) {
        UnkPane* pPane = (UnkPane*)findPane__11RPSysLayoutFPCc(pObj->field_23C, lbl_804BDC88);
        pPane->byte_B7 = (pPane->byte_B7 & 0xFE) | 0;
    } else {
        UnkPane* pPane = (UnkPane*)findPane__11RPSysLayoutFPCc(pObj->field_23C, lbl_804BDC88);
        pPane->byte_B7 = (pPane->byte_B7 & 0xFE) | 1;
    }

    calc__11RPSysLayoutFv(pObj->field_23C);
}

// Extern Data
extern "C" f32 lbl_804C1DE4;
extern "C" wchar_t lbl_804BDC8C[];

// Extern Functions
extern "C" void* findTextBox__11RPSysLayoutFPCc(void* pLayout,
                                                const char* pName);
extern "C" void setText__15RPSysLytTextBoxFPCwie(void* pTextBox,
                                                const wchar_t* pStr, int a, ...);
extern "C" void unbindAllAnmObj__11RPSysLayoutFv(void* pLayout);

extern "C" void fn_801D8008(UnkLytMenuFrame* pObj) {
    fn_801D8BA4((UnkLytMenuFrame*)pObj->field_0C, 0);
    fn_801D8BA4((UnkLytMenuFrame*)pObj->field_2C, 0);
    fn_801D8BA4((UnkLytMenuFrame*)pObj->field_40, 0);
    fn_801D8BA4((UnkLytMenuFrame*)pObj->field_A4, 0);
    fn_801D8BA4((UnkLytMenuFrame*)pObj->field_104, 0);
    fn_801D8BA4((UnkLytMenuFrame*)pObj->field_174, 0);
    fn_801D8BA4((UnkLytMenuFrame*)pObj->field_1D4, 0);

    UnkLytMenuFrameAnm* pAnmSet = (UnkLytMenuFrameAnm*)pObj;
    f32 maxFrame = lbl_804C1DE4;
#define RESET_ANM(idx)                                                     \
    pAnmSet->groups[i].anm[idx]->field_14 =                                 \
        (f32)pAnmSet->groups[i].anm[idx]->field_08;                         \
    pAnmSet->groups[i].anm[idx]->byte_05 = 0;                               \
    pAnmSet->groups[i].anm[idx]->field_06 = 0;                              \
    pAnmSet->groups[i].anm[idx]->field_14 = maxFrame
    for (int i = 0; i < 3; i++) {
        RESET_ANM(0);
        RESET_ANM(1);
        RESET_ANM(2);
        RESET_ANM(3);
        RESET_ANM(4);
        RESET_ANM(5);
    }
#undef RESET_ANM

    for (int i = 0; i < 2; i++) {
        nw4r::lyt::Pane* pPane = (nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(
            pObj->field_23C, (&lbl_804BDC68)[i]);
        pPane->UnbindAllAnimation(true);
    }
    ((nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(pObj->field_23C, lbl_804BDC74))
        ->UnbindAllAnimation(true);
    ((nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(pObj->field_23C, lbl_804BDC78))
        ->UnbindAllAnimation(true);
    ((nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(pObj->field_23C, lbl_804BDC7C))
        ->UnbindAllAnimation(true);
    ((nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(pObj->field_23C, lbl_804BDC80))
        ->UnbindAllAnimation(true);
    ((nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(pObj->field_23C, lbl_804BDC84))
        ->UnbindAllAnimation(true);
    ((nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(pObj->field_23C, lbl_804BDC88))
        ->UnbindAllAnimation(true);
    unbindAllAnmObj__11RPSysLayoutFv(pObj->field_23C);

    if (pObj->field_08 == 0) {
        UnkMeasure* pAnm = (UnkMeasure*)pObj->field_280;
        pAnm->field_14 = (f32)pAnm->field_08;
        pAnm->byte_05 = 0;
        pAnm->field_06 = 1;
    } else {
        UnkMeasure* pAnm = (UnkMeasure*)pObj->field_284;
        pAnm->field_14 = (f32)pAnm->field_08;
        pAnm->byte_05 = 0;
        pAnm->field_06 = 1;
    }

    for (int i = 0; i < 2; i++) {
        UnkPane* pPane = (UnkPane*)findPane__11RPSysLayoutFPCc(
            pObj->field_23C, (&lbl_804BDC68)[i]);
        pPane->byte_B7 = (pPane->byte_B7 & 0xFE) | 1;
    }

    pObj->field_28 = findPane__11RPSysLayoutFPCc(
        pObj->field_23C, (const char*)lbl_80384B40 + 0x34F);
    pObj->field_34 = 0;
    pObj->field_44 = 0;
    pObj->field_48 = -1;

    pObj->field_9C = findTextBox__11RPSysLayoutFPCc(pObj->field_23C,
                                                   lbl_804BDC78);
    setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
        pObj->field_9C, pObj->field_234, 0x1C2, 0, 0);

    pObj->field_A8 = 0;
    pObj->field_AC = -1;

    pObj->field_100 = findTextBox__11RPSysLayoutFPCc(pObj->field_23C,
                                                    (const char*)lbl_80384B40 + 0x35B);
    setText__15RPSysLytTextBoxFPCwie(pObj->field_100, lbl_804BDC8C, 0);

    pObj->field_108 = 0;
    pObj->field_109 = 0;
    pObj->field_10A = 0;
    pObj->field_10C = -1;
    pObj->field_124 = 0;

    pObj->field_168 = findTextBox__11RPSysLayoutFPCc(pObj->field_23C,
                                                    (const char*)lbl_80384B40 + 0x368);
    setText__15RPSysLytTextBoxFPCwie(pObj->field_168, lbl_804BDC8C, 0);

    pObj->field_16C = findTextBox__11RPSysLayoutFPCc(pObj->field_23C,
                                                    (const char*)lbl_80384B40 + 0x374);
    setText__15RPSysLytTextBoxFPCwie(pObj->field_16C, lbl_804BDC8C, 0);

    pObj->field_170 = (u32)findPane__11RPSysLayoutFPCc(
        pObj->field_23C, (const char*)lbl_80384B40 + 0x384);

    pObj->field_178 = 0;
    pObj->field_179 = 0;
    pObj->field_17A = 0;
    pObj->field_17C = -1;

    pObj->field_1D0 = findTextBox__11RPSysLayoutFPCc(pObj->field_23C,
                                                    (const char*)lbl_80384B40 + 0x391);
    setText__15RPSysLytTextBoxFPCwie(pObj->field_1D0, lbl_804BDC8C, 0);

    pObj->field_1D8 = 0;
    pObj->field_1D9 = 0;
    pObj->field_1DA = 0;
    pObj->field_1DC = -1;

    pObj->field_230 = findTextBox__11RPSysLayoutFPCc(pObj->field_23C,
                                                    (const char*)lbl_80384B40 + 0x39F);
    setText__15RPSysLytTextBoxFPCwie(pObj->field_230, lbl_804BDC8C, 0);
}

// Extern Data
extern "C" const char* lbl_80384AF8[18];
extern "C" const char* lbl_804C1DB8;
extern "C" const char* lbl_804C1DBC;

// Extern Functions
extern "C" void fn_801C4034(void* pArg, const char* pName, u32 arg);
extern "C" void* create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pHeap, void* pAccessor, const char* pName);
extern "C" void*
createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pLayout, void* pHeap, void* pAccessor, const char* pName);
extern "C" void* GetMessageResource__20RPSysResourceManagerFPCc(
    const char* pName);
extern "C" void* __nw__FUl(u32 size);
extern "C" void* __ct__12RPSysMessageFPCvPQ23EGG4Heap(void* pMsg,
                                                     const void* pRes,
                                                     void* pHeap);

struct RPSysMessage;

extern "C" void fn_801D84CC(UnkLytMenuFrame* pObj, void* pArg) {
    fn_801C4034(pArg, (const char*)lbl_80384B40 + 0x3AB, pObj->field_04);
    pObj->field_23C = create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, (void*)pObj->field_04, (const char*)lbl_80384B40 + 0x3BA);

    struct Names18 {
        const char* p[18];
    };
    struct AnmArray {
        u8 pad[0x240];
        void* anm[18];
    };
    Names18 names = *(const Names18*)lbl_80384AF8;
    AnmArray* pAnm = (AnmArray*)pObj;
    for (int i = 0; i < 18; i++) {
        pAnm->anm[i] = createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
            pObj->field_23C, NULL, (void*)pObj->field_04, names.p[i]);
    }

    UnkLytMenuFrameVecs* pVecs = (UnkLytMenuFrameVecs*)pObj;
    for (int i = 0; i < 2; i++) {
        UnkPane* pPane = (UnkPane*)findPane__11RPSysLayoutFPCc(
            pObj->field_23C, (&lbl_804BDC68)[i]);
        pVecs->field_10[i].x = pPane->field_2C;
        pVecs->field_10[i].y = pPane->field_30;
        pVecs->field_10[i].z = pPane->field_34;
    }

    for (int i = 0; i < 2; i++) {
        const char* paneNames[2];
        paneNames[0] = lbl_804C1DB8;
        paneNames[1] = lbl_804C1DBC;
        pObj->field_38[i] = findPane__11RPSysLayoutFPCc(pObj->field_23C,
                                                        paneNames[i]);
    }

    void* pRes = GetMessageResource__20RPSysResourceManagerFPCc(
        (const char*)lbl_80384B40 + 0x3CD);
    void* pMsg = __nw__FUl(0x20);
    if (pMsg != NULL) {
        pMsg = __ct__12RPSysMessageFPCvPQ23EGG4Heap(pMsg, pRes, NULL);
    }
    pObj->field_234 = pMsg;
}


extern "C" void fn_801D74C8(UnkLytMenuFrame* pObj) {
    nw4r::lyt::Pane* pPane = (nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(
        pObj->field_23C, lbl_804BDC74);
    pPane->UnbindAllAnimation(true);
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        pObj->field_254, pPane, true);
    UnkMeasure* pAnm = (UnkMeasure*)pObj->field_254;
    pAnm->field_14 = (f32)pAnm->field_08;
    pAnm->byte_05 = 0;
    pAnm->field_06 = 1;
    u32 id = RPSndAudioMgr::instance()->changeNameToIdRP(
        (const char*)(lbl_80384B40 + 0x2EF));
    RPSndAudioMgr::instance()->startSystemSeWithRemote(id, pObj->field_A0);
    id = RPSndAudioMgr::instance()->changeNameToIdRP(
        (const char*)(lbl_80384B40 + 0x30D));
    RPSndAudioMgr::instance()->startSystemSeWithRemote(id, pObj->field_A0);
}


extern "C" void fn_801D7744(UnkLytMenuFrame* pObj) {
    nw4r::lyt::Pane* pPane = (nw4r::lyt::Pane*)findPane__11RPSysLayoutFPCc(
        pObj->field_23C, lbl_804BDC74);
    pPane->UnbindAllAnimation(true);
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        pObj->field_250, pPane, true);
    play__14RPSysLytAnmObjFs(pObj->field_250,
                            (s16)((UnkMeasure*)pObj->field_250)->field_14);
    UnkMeasure* pAnm = (UnkMeasure*)pObj->field_250;
    pAnm->byte_04 = 0;
    pAnm->field_10 = lbl_804C1DCC;
    pObj->field_34 = 1;
    if ((s32)pObj->field_30 >= 0 && (s32)pObj->field_30 < 4) {
        f32 pos[2];
        fn_801D0D10(pos, (u8*)pObj->field_38[0]);
        pos[0] = pos[0] / (f32)(u32)(((&sTVModeWidths__Q23EGG6Screen)[sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);
        pos[1] = pos[1] / (f32)(u32)(((&sTVModeHeights__Q23EGG6Screen)[sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);
        startPointCursorSe__13RPSndAudioMgrFPCcRCQ34nw4r4math4VEC2fUl(
            spInstance__13RPSndAudioMgr, (const char*)(lbl_80384B40 + 0x32B), pos, lbl_804C1DD0, 0);
        rumble__19RPSysCoreControllerFQ219RPSysCoreController14ERumblePattern(
            getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, pObj->field_30), 0);
    }
}


extern "C" void fn_801C4074(void* pObj);
extern "C" UnkLytMenuFrame* fn_801D8A80(UnkLytMenuFrame* pObj,
                                       void* pTarget, u32 count);

extern "C" void fn_801D8654(UnkLytMenuFrame* pObj, u32 arg) {
    fn_801C4074(pObj);
    pObj->field_08 = arg;

#define NEW_CALLBACK_LIST(field, count)                                     \
    {                                                                      \
        void* p = __nw__FUl(0x28);                                          \
        if (p != NULL) {                                                   \
            p = fn_801D8A80((UnkLytMenuFrame*)p, pObj, count);              \
        }                                                                  \
        pObj->field = p;                                                   \
    }
    NEW_CALLBACK_LIST(field_0C, 4);
    NEW_CALLBACK_LIST(field_2C, 7);
    NEW_CALLBACK_LIST(field_40, 2);
    NEW_CALLBACK_LIST(field_A4, 2);
    NEW_CALLBACK_LIST(field_104, 4);
    NEW_CALLBACK_LIST(field_174, 5);
    NEW_CALLBACK_LIST(field_1D4, 5);
#undef NEW_CALLBACK_LIST
}

