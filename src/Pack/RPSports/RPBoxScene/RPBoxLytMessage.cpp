#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

extern "C" {
// Extern Functions
void fn_802F57A0(void* pArg, int id, f32 value, int arg5, int arg6);
void fn_802F57CC(void* pArg, int id);
void fn_80307610(void* pArg, f32 value);
void fn_803095AC(void* pArg);
void fn_80307C6C(void* pArg, u32 arg1, u32 arg2);
void fn_80307F54(void* pArg, int arg);
void fn_80308024(void* pArg, int arg);
void fn_803085EC(void* pArg, int arg1, int arg2);
void fn_80308778(void* pArg, int arg1, int arg2);
void fn_80308810(void* pArg);
void fn_80308938(void* pArg1, void* pArg2);
void fn_80308A14(void* pArg);
void fn_80309884(void* pArg);
void fn_803099C8(void* pArg, u32 arg);
void fn_80309B84(void* pArg, int arg);

// Extern Data
u8* lbl_804BF958;
extern const f32 lbl_804C5848;
extern const f32 lbl_804C584C;
extern const f32 lbl_804C5850;
extern const f32 lbl_804C5854;
extern const f32 lbl_804C5858;
extern const f32 lbl_804C5868;
extern const f32 lbl_804C5870;
extern const f32 lbl_804BDC30;
u32 lbl_803C9D28[];
const char lbl_80391910[];
u32 lbl_803C9D48[];
u32 lbl_803C9D38[];
u16 lbl_80391900[];
}

/**
 * @brief Layout object, as seen by this unit
 */
class IRPBoxLyt {
public:
    virtual void v00(); // at 0x8
    virtual void v01(); // at 0xC
    virtual void v02(); // at 0x10
    virtual void v03(u32 arg); // at 0x14
    virtual void v04(); // at 0x18
    virtual void v05(); // at 0x1C
    virtual void v06(); // at 0x20
    virtual void v07(); // at 0x24
};

/**
 * @brief Main message object, as seen by this unit
 */
struct Unk80305E5C {
    u8 pad00[0x4];    // at 0x0
    s32 m04;          // at 0x4
    s32 m08;          // at 0x8
    s32 m0C;          // at 0xC
    s32 m10;          // at 0x10
    f32 m14;          // at 0x14
    f32 m18;          // at 0x18
    s32 m1C;          // at 0x1C
    void* mp20;       // at 0x20
    f32 m24;          // at 0x24
    u8 m28;           // at 0x28
    u8 m29;           // at 0x29
    u8 m2A;           // at 0x2A
    u8 m2B;           // at 0x2B
    u8 m2C;           // at 0x2C
    u8 m2D;           // at 0x2D
    u8 m2E;           // at 0x2E
    u8 m2F;           // at 0x2F
    u8 m30;           // at 0x30
    u8 m31;           // at 0x31
    u8 m32;           // at 0x32
    u8 m33;           // at 0x33
    u8 m34;           // at 0x34
    u8 m35;           // at 0x35
    u8 m36;           // at 0x36
    u8 m37;           // at 0x37
    u8 m38;           // at 0x38
    u8 m39;           // at 0x39
    u8 m3A;           // at 0x3A
    u8 m3B;           // at 0x3B
    u8 m3C;           // at 0x3C
    u8 pad3D[0x3];    // at 0x3D
    s32 m40;          // at 0x40
    u32 m44;          // at 0x44
    u8 pad48[0x2];    // at 0x48
    u16 m4A;          // at 0x4A
    u8 pad4C[0xC];    // at 0x4C
    IRPBoxLyt* mp58;  // at 0x58
    u8 pad5C[0x4];    // at 0x5C
    IRPBoxLyt* mp60;  // at 0x60
    IRPBoxLyt* mp64;  // at 0x64
    IRPBoxLyt* mp68;  // at 0x68
    f32 m6C;          // at 0x6C
};

/**
 * @brief Message object, as seen by this unit
 */
struct Unk80306A8C {
    u16 m00;    // at 0x0
    f32 m04;    // at 0x4
    u16 m08;    // at 0x8
    u8 pad0A[0x6]; // at 0xA
    u16 m10;    // at 0x10
    u32 m14;    // at 0x14
};

/**
 * @brief Sub object, as seen by this unit
 */
struct Unk80306B30 {
    u16 m00;    // at 0x0
    f32 m04;    // at 0x4
    u16 m08;    // at 0x8
    f32 m0C;    // at 0xC
    u16 m10;    // at 0x10
    s32 m14;    // at 0x14
};

/**
 * @brief Sub object, as seen by this unit
 */
struct Unk80306B64 {
    u16 m00;     // at 0x0
    f32 m04;     // at 0x4
    u16 m08;     // at 0x8
    f32 m0C;     // at 0xC
};

/**
 * @brief Message data, as seen by this unit
 */
struct Unk80306D54Msg {
    s32 m00;       // at 0x0
    u8 m04;        // at 0x4
    u8 pad05[0x3]; // at 0x5
    s32 m08;       // at 0x8
    s32 m0C;       // at 0xC
    s32 m10;       // at 0x10
    s32 m14;       // at 0x14
    s32 m18;       // at 0x18
    s32 m1C;       // at 0x1C
    s32 m20;       // at 0x20
    f32 m24;       // at 0x24
    s32 m28;       // at 0x28
    s32 m2C;       // at 0x2C
    s32 m30;       // at 0x30
    s32 m34;       // at 0x34
    s32 m38;       // at 0x38
    s32 m3C;       // at 0x3C
    s32 m40;       // at 0x40
    s32 m44;       // at 0x44
};

/**
 * @brief Sub object, as seen by this unit
 */
struct Unk80306A48 {
    s32 m00;       // at 0x0
    u8 m04;        // at 0x4
    u8 pad05[0x3]; // at 0x5
    s32 m08;       // at 0x8
    f32 m0C;       // at 0xC
    f32 m10;       // at 0x10
    u8 pad14[0xC]; // at 0x14
    s32 m20;       // at 0x20
    f32 m24;       // at 0x24
    s32 m28;       // at 0x28
    u8 pad2C[0x4]; // at 0x2C
    s32 m30;       // at 0x30
    s32 m34;       // at 0x34
    u8 pad38[0x8]; // at 0x38
    s32 m40;       // at 0x40
    s32 m44;       // at 0x44
};

extern "C" void fn_80305E5C(Unk80305E5C* pObj, f32 value) {
    if (lbl_804C5848 == value) {
        fn_802F57CC(*(void**)(lbl_804BF958 + 0xA8), 5);
    } else if (pObj->m33 & pObj->m35) {
        fn_802F57A0(*(void**)(lbl_804BF958 + 0xA8), 0x1E, lbl_804C584C, 0, 0);
        pObj->m08 = 0;
    }
}

extern "C" void fn_80305ED8(Unk80305E5C* pObj, f32 value) {
    if (lbl_804C5848 == value) {
        fn_802F57CC(*(void**)(lbl_804BF958 + 0xA8), 3);
        return;
    }

    bool isOne = lbl_804C584C == *(f32*)(*(void**)(lbl_804BF958 + 0xA8));
    if (isOne) {
        pObj->m08 = 0;
    }
}

extern "C" void fn_80305F20(Unk80305E5C* pObj, f32 value) {
    if (lbl_804C5848 == value) {
        fn_802F57CC(*(void**)(lbl_804BF958 + 0xA8), 3);
        return;
    }

    bool isOne = lbl_804C584C == *(f32*)(*(void**)(lbl_804BF958 + 0xA8));
    if (isOne) {
        pObj->m08 = 0;
    }
}

extern "C" void fn_80305F68(Unk80305E5C* pObj, f32 value) {
    if (lbl_804C5848 == value) {
        fn_802F57CC(*(void**)(lbl_804BF958 + 0xA8), 1);
        return;
    }

    bool isOne = lbl_804C584C == *(f32*)(*(void**)(lbl_804BF958 + 0xA8));
    if (isOne) {
        pObj->m08 = 0;
    }
}

extern "C" void fn_80305FB0(Unk80305E5C* pObj, f32 value) {
    if (lbl_804C5848 == value) {
        fn_802F57CC(*(void**)(lbl_804BF958 + 0xA8), 4);
    } else {
        bool isOne = lbl_804C584C == *(f32*)(*(void**)(lbl_804BF958 + 0xA8));
        if (isOne) {
            pObj->m08 = 0;
        }
    }

    if (pObj->m29 & pObj->m31) {
        fn_802F57A0(*(void**)(lbl_804BF958 + 0xA8), 4, lbl_804C584C, 0, 0);
        pObj->m08 = 0;
    }
}

extern "C" void fn_80306054(Unk80305E5C* pObj, f32 value) {
    if (lbl_804C5848 == value) {
        fn_802F57CC(*(void**)(lbl_804BF958 + 0xA8), 2);
        return;
    }

    bool isOne = lbl_804C584C == *(f32*)(*(void**)(lbl_804BF958 + 0xA8));
    if (isOne) {
        pObj->m08 = 0;
    }
}

extern "C" void fn_8030609C(Unk80305E5C* pObj, f32 value) {
    if (lbl_804C5848 == value) {
        fn_802F57CC(*(void**)(lbl_804BF958 + 0xA8), 1);
        return;
    }

    bool isOne = lbl_804C584C == *(f32*)(*(void**)(lbl_804BF958 + 0xA8));
    if (isOne) {
        pObj->m08 = 0;
    }
}

static inline bool IsOne(f32 value) {
    return value == lbl_804C584C;
}

extern "C" void fn_803060E4(Unk80305E5C* pObj) {
    if ((pObj->m29 & pObj->m31) || pObj->m29 == 0 ||
        IsOne(*(f32*)(*(void**)(lbl_804BF958 + 0xA8)))) {
        fn_802F57A0(*(void**)(lbl_804BF958 + 0xA8), 0x1E, lbl_804C584C, 0, 0);
        pObj->m08 = 0;
    }
}

extern "C" void fn_80306168(Unk80305E5C* pObj, f32 value) {
    if (lbl_804C5848 == value) {
        fn_802F57CC(*(void**)(lbl_804BF958 + 0xA8), 0);
    } else if (value >= lbl_804C5850) {
        pObj->m08 = 2;
    }

    pObj->m44 |= 0x10;
    pObj->m24 = value / lbl_804C5850;
}

extern "C" void fn_803061F4(Unk80305E5C* pObj, f32 value) {
    if ((pObj->m4A & 0x10) && pObj->m2F && (pObj->m44 & 1)) {
        pObj->m08 = 9;
        return;
    }

    if (pObj->m2A) {
        pObj->m08 = 5;
        return;
    }

    if (pObj->m2C) {
        pObj->m08 = 6;
        return;
    }

    if (pObj->m2B) {
        pObj->m08 = 3;
        return;
    }

    if (pObj->m2D) {
        pObj->m08 = 4;
        return;
    }

    if (pObj->m37) {
        pObj->m08 = 7;
        return;
    }

    if (pObj->m30) {
        return;
    }

    if (!(value >= lbl_804C5854)) {
        return;
    }

    pObj->m44 |= 8;
}

extern "C" void fn_803069C8(Unk80305E5C* pObj) {
    pObj->mp20 = lbl_803C9D28;
    pObj->m08 = -1;
    pObj->m10 = -1;
    pObj->m0C = -1;
    pObj->m04 = -1;
    pObj->m18 = lbl_804C5848;
    pObj->m14 = lbl_804C5848;
    pObj->m1C = 0;
    pObj->m4A = 8;
}

extern "C" void fn_80306A48(Unk80306A48* pObj) {
    pObj->m00 = 0;
    pObj->m04 = 0;
    pObj->m08 = -1;
    pObj->m0C = lbl_804C5858;
    pObj->m10 = lbl_804C5858;
    pObj->m20 = 0;
    pObj->m24 = lbl_804C5858;
    pObj->m28 = 0;
    pObj->m30 = 0;
    pObj->m34 = 0;
    pObj->m40 = 0;
    pObj->m44 = 2;
}

extern "C" void fn_80306A8C(Unk80306A8C* pObj, u32 arg) {
    pObj->m14 = arg;
    pObj->m10 = pObj->m10 + 1;
    pObj->m00 = pObj->m00 + 1;

    if (pObj->m00 > 6) {
        pObj->m00 = 6;
    }

    u16 values[6];
    u16* p = lbl_80391900;
    for (u16 i = 0; i < 6; i++) {
        values[i] = *p++;
    }

    u16 value = values[pObj->m00 - 1];
    pObj->m08 = value;
    pObj->m04 = value;
}

extern "C" void fn_80306B30(Unk80306B30* pObj, s32 arg) {
    if (arg != pObj->m14) {
        return;
    }

    pObj->m00 = 0;
    pObj->m04 = lbl_804C5868;
    pObj->m08 = 0;
    pObj->m0C = lbl_804C5868;
    pObj->m10 = 0;
    pObj->m14 = 2;
}

// TODO(fork): 95.54% scheduling: the three loads before fsubs are ordered delta, time, zero;
// retail loads the zero constant first.
extern "C" void fn_80306B64(Unk80306B64* pObj) {
    f32 delta = lbl_804BDC30;
    pObj->m04 -= delta;

    if (pObj->m04 < lbl_804C5868) {
        pObj->m04 = lbl_804C5868;
    }

    if (pObj->m04 > lbl_804C5868) {
        pObj->m0C = pObj->m04 / pObj->m08;
    } else {
        pObj->m0C = lbl_804C5868;
        pObj->m00 = 0;
    }
}

extern "C" void fn_80306BD4(Unk80306B30* pObj) {
    pObj->m00 = 0;
    pObj->m04 = lbl_804C5868;
    pObj->m08 = 0;
    pObj->m0C = lbl_804C5868;
    pObj->m10 = 0;
    pObj->m14 = 2;
}

extern "C" void fn_80306BFC(Unk80306B30* pObj) {
    pObj->m00 = 0;
    pObj->m04 = lbl_804C5868;
    pObj->m08 = 0;
    pObj->m0C = lbl_804C5868;
    pObj->m10 = 0;
    pObj->m14 = 2;
}

extern "C" void fn_80306C24(Unk80305E5C* pObj) {
    *(u32**)((u8*)pObj + 0x18) = lbl_803C9D38;
}

extern "C" void* fn_80306A08(void* pBlock, int flags) {
    if (pBlock != NULL && flags > 0) {
        ::operator delete(pBlock);
    }
    return pBlock;
}

extern "C" void* fn_80306C34(void* pBlock, int flags) {
    if (pBlock != NULL && flags > 0) {
        ::operator delete(pBlock);
    }
    return pBlock;
}

extern "C" void* fn_80306F8C(Unk80305E5C* pObj) {
    return *(void**)((u8*)pObj->mp60 + 0xF4);
}

extern "C" u8 fn_80306F98(Unk80305E5C* pObj) {
    return ((u8*)pObj->mp68)[0x24];
}

extern "C" void fn_80306FA4(Unk80305E5C* pObj, f32 value) {
    fn_80307610(pObj->mp64, value);
}

extern "C" void fn_80306FAC(Unk80305E5C* pObj) {
    fn_803095AC(pObj->mp58);
}

extern "C" void fn_803070D8(Unk80305E5C* pObj) {
    pObj->mp58->v07();
    pObj->mp60->v07();
    pObj->mp64->v07();
    pObj->mp68->v07();
}

extern "C" void fn_80307150(Unk80305E5C* pObj) {
    pObj->mp58->v06();
    pObj->mp60->v06();
    pObj->mp64->v06();
    pObj->mp68->v06();
}

extern "C" void fn_803071C8(Unk80305E5C* pObj) {
    pObj->mp60->v05();
    pObj->mp68->v05();
    pObj->mp58->v05();
    pObj->mp64->v05();
}

extern "C" void fn_80307240(Unk80305E5C* pObj) {
    pObj->m6C = lbl_804C5870;
    pObj->mp58->v04();
    pObj->mp60->v04();
    pObj->mp64->v04();
    pObj->mp68->v04();
}

extern "C" void fn_803062C8(Unk80305E5C*) {}

extern "C" void fn_8030673C(Unk80305E5C*) {}

extern "C" void fn_803068A0(Unk80305E5C*) {}

extern "C" void fn_80306C74(Unk80305E5C*, void*) {}

extern "C" void fn_80306D54(Unk80305E5C* pObj, Unk80306D54Msg* pMsg) {
    switch (pMsg->m04) {
    case 0:
        fn_80308024(pObj->mp64, 1);
        break;
    case 1:
        fn_80307F54(pObj->mp64, 1);
        break;
    case 2:
        fn_80308024(pObj->mp64, 2);
        break;
    case 3:
        fn_80307F54(pObj->mp64, 2);
        break;
    case 4:
        fn_80308024(pObj->mp64, 3);
        break;
    case 5:
        fn_80307F54(pObj->mp64, 3);
        break;
    case 6: {
        f32 value = pMsg->m24;
        fn_80307610(pObj->mp64, value);
        break;
    }
    case 7:
        fn_80307C6C(pObj->mp64, pMsg->m28, pMsg->m2C == 1);
        break;
    }
}

extern "C" void fn_80306DEC(Unk80305E5C* pObj, Unk80306D54Msg* pMsg) {
    switch (pMsg->m04) {
    case 0:
        fn_80308A14(pObj->mp60);
        break;
    case 1: {
        Unk80306D54Msg copy = *pMsg;
        fn_80308938(pObj->mp60, &copy);
        break;
    }
    case 2:
        fn_80308810(pObj->mp60);
        break;
    case 3:
        fn_80308778(pObj->mp60, 3, 3);
        break;
    case 4:
        fn_80308778(pObj->mp60, 4, 4);
        break;
    case 5:
        fn_80308778(pObj->mp60, 5, 5);
        break;
    case 6:
        fn_80308778(pObj->mp60, 6, 6);
        break;
    case 7:
        fn_80308778(pObj->mp60, 7, 7);
        break;
    case 8:
        fn_80308778(pObj->mp60, 8, 8);
        break;
    case 9:
        fn_803085EC(pObj->mp60, 1, 2);
        break;
    case 10:
        fn_803085EC(pObj->mp60, 2, 1);
        break;
    }
}

extern "C" void fn_80306FB4(Unk80305E5C*, void*) {}

extern "C" void fn_803072C0(Unk80305E5C* pObj) {
    EGG::Archive* pArchive = RPSysResourceManager::LoadGameLocalArchive(-1, NULL);
    void* pFile =
        RPSysResourceManager::GetFileFromArchive(pArchive, lbl_80391910 + 0x55, NULL);

    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    *(RPSysLytResAccessor**)((u8*)pObj + 0x8) = pAccessor;
    pAccessor->mountArchive(pFile, NULL);

    void* pMsg = RPSysResourceManager::GetMessageResource(lbl_80391910 + 0x60);
    *(RPSysMessage**)((u8*)pObj + 0xC) = new RPSysMessage(pMsg, NULL);

    pObj->mp58->v03(lbl_803C9D48[1]);
    pObj->mp60->v03(lbl_803C9D48[2]);
    pObj->mp64->v03(lbl_803C9D48[3]);
    pObj->mp68->v03(lbl_803C9D48[4]);

    pObj->m6C = lbl_804C5870;
}
