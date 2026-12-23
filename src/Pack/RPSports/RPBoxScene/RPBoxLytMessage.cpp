#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSports/RPBoxScene.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802CB9F4.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802F5A68.h>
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
int fn_802D98BC(void* pArg, int id);

// Extern Data
RPBoxScene* lbl_804BF958;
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
 * @brief The HUD's box state flags, at Unk80305E5C 0x28
 *
 * One byte per box slot flag plus the word at 0x18 (reached as m40). The
 * constructor resets it with a value-initialized temporary.
 */
struct RPBoxFlags {
    u8 m00; // at 0x0
    u8 m01; // at 0x1
    u8 m02; // at 0x2
    u8 m03; // at 0x3
    u8 m04; // at 0x4
    u8 m05; // at 0x5
    u8 m06; // at 0x6
    u8 m07; // at 0x7
    u8 m08; // at 0x8
    u8 m09; // at 0x9
    u8 m0A; // at 0xA
    u8 m0B; // at 0xB
    u8 m0C; // at 0xC
    u8 m0D; // at 0xD
    u8 m0E; // at 0xE
    u8 m0F; // at 0xF
    u8 m10; // at 0x10
    u8 m11; // at 0x11
    u8 m12; // at 0x12
    u8 m13; // at 0x13
    u8 m14; // at 0x14
    u32 m18; // at 0x18
};

/**
 * @brief Main message object, as seen by this unit
 */
struct Unk80305E5C {
    s32 m00;          // at 0x0
    s32 m04;          // at 0x4
    s32 m08;          // at 0x8
    s32 m0C;          // at 0xC
    s32 m10;          // at 0x10
    f32 m14;          // at 0x14
    f32 m18;          // at 0x18
    s32 m1C;          // at 0x1C
    void* mp20;       // at 0x20
    f32 m24;          // at 0x24
    union {
        RPBoxFlags mFlags; // at 0x28
        struct {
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
        };
    };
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

typedef void (Unk80305E5C::*BoxStateFunc)(f32);

extern "C" BoxStateFunc lbl_80391888[10];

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
 * @brief Boxing HUD object of the functions from fn_80306C74 on, as seen by
 * this unit
 * @details Creates the layout accessor and the message resource, keeps a copy
 * of the last message and owns the four layouts it draws.
 */
struct Unk80306C74 {
    char unk00[0x8];           // at 0x0
    RPSysLytResAccessor* mp08; // at 0x8
    RPSysMessage* mp0C;        // at 0xC
    Unk80306A48 mMsg;          // at 0x10 (copy of the last message)
    IRPBoxLyt* mp58;           // at 0x58 (boxGauge_00.brlyt)
    char unk5C[0x60 - 0x5C];   // at 0x5C
    IRPBoxLyt* mp60;           // at 0x60 (boxJudge_00.brlyt)
    IRPBoxLyt* mp64;           // at 0x64 (boxFTest_00.brlyt)
    IRPBoxLyt* mp68;           // at 0x68 (boxEx_00.brlyt)
    f32 m6C;                   // at 0x6C
};

/**
 * @brief Sub object reached through an entry, as seen by this unit
 */
struct Unk803062C8Sub {
    u8 pad000[0x3E4]; // at 0x0
    u8 m3E4;          // at 0x3E4
};

/**
 * @brief Entry tested by fn_803062C8, as seen by this unit
 */
struct Unk803062C8Entry {
    u8 pad000[0xC];                 // at 0x0
    u16 m00C;                       // at 0xC
    u8 pad00E[0xE8 - 0xE];          // at 0xE
    Unk803062C8Sub* mp0E8[0x3D4 - 0xE8]; // at 0xE8
    s32 m3D4;                       // at 0x3D4
};

/**
 * @brief Entry list owner, as seen by this unit
 */
struct Unk803062C8Base {
    u8 pad000[0x414];                  // at 0x0
    Unk803062C8Entry* entries[2];      // at 0x414
};

extern "C" void fn_8030AADC(void* pLyt, int id, int flag, int arg4, int arg5);
extern "C" void fn_8030AA6C(void* pLyt, int id);

extern "C" void fn_80306DEC(Unk80306C74* pObj, const Unk80306A48* pMsg);
extern "C" void fn_80306D54(Unk80306C74* pObj, Unk80306A48* pMsg);
extern "C" void fn_80306C74(Unk80306C74* pObj, Unk80306A48* pMsg);
extern "C" void fn_803062C8(Unk80305E5C* pObj);
static inline bool IsOne(f32 value);

extern "C" void fn_803072C0(Unk80306C74* pObj) {
    EGG::Archive* pArchive = RPSysResourceManager::LoadGameLocalArchive(-1, NULL);
    void* pFile =
        RPSysResourceManager::GetFileFromArchive(pArchive, lbl_80391910 + 0x55, NULL);

    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    pObj->mp08 = pAccessor;
    pAccessor->mountArchive(pFile, NULL);

    void* pMsg = RPSysResourceManager::GetMessageResource(lbl_80391910 + 0x60);
    pObj->mp0C = new RPSysMessage(pMsg, NULL);

    pObj->mp58->v03(lbl_803C9D48[1]);
    pObj->mp60->v03(lbl_803C9D48[2]);
    pObj->mp64->v03(lbl_803C9D48[3]);
    pObj->mp68->v03(lbl_803C9D48[4]);

    pObj->m6C = lbl_804C5870;
}

extern "C" void fn_80307240(Unk80306C74* pObj) {
    pObj->m6C = lbl_804C5870;
    pObj->mp58->v04();
    pObj->mp60->v04();
    pObj->mp64->v04();
    pObj->mp68->v04();
}

static inline void SetBoxFlag(u8* pFlag, u8 i, int on) {
    if (on != 0) {
        *pFlag |= 1 << i;
    } else {
        *pFlag &= ~(1 << i);
    }
}

extern "C" void fn_803071C8(Unk80306C74* pObj) {
    pObj->mp60->v05();
    pObj->mp68->v05();
    pObj->mp58->v05();
    pObj->mp64->v05();
}

extern "C" void fn_80307150(Unk80306C74* pObj) {
    pObj->mp58->v06();
    pObj->mp60->v06();
    pObj->mp64->v06();
    pObj->mp68->v06();
}

extern "C" void fn_803070D8(Unk80306C74* pObj) {
    pObj->mp58->v07();
    pObj->mp60->v07();
    pObj->mp64->v07();
    pObj->mp68->v07();
}

extern "C" void fn_80306FB4(Unk80306C74* pObj, Unk80306A48* pMsg) {
    Unk80306A48* pDst = &pObj->mMsg;

    *pDst = *pMsg;

    switch (pMsg->m00) {
    case 1:
        switch (pMsg->m04) {
        case 0:
            fn_80309B84(pObj->mp58, 1);
            break;
        case 1:
            fn_803099C8(pObj->mp58, pMsg->m20);
            break;
        case 2:
            fn_80309884(pObj->mp58);
            break;
        case 3:
            fn_80309B84(pObj->mp58, 0);
            break;
        }
        break;
    case 2:
        fn_80306DEC(pObj, pMsg);
        break;
    case 3:
        fn_80306D54(pObj, pMsg);
        break;
    case 4:
        fn_80306C74(pObj, pMsg);
        break;
    }
}

extern "C" void fn_80306FAC(Unk80306C74* pObj) {
    fn_803095AC(pObj->mp58);
}

extern "C" void fn_80306FA4(Unk80306C74* pObj, f32 value) {
    fn_80307610(pObj->mp64, value);
}

extern "C" u8 fn_80306F98(Unk80306C74* pObj) {
    return ((u8*)pObj->mp68)[0x24];
}

// TODO(fork): R4 kept, 0xF4 is a member of the boxJudge_00.brlyt layout object
// (mp60), whose class is only modelled by unit-local structs elsewhere
// (Unk803085EC in RPBoxLytPoint); naming it here would invent a class.
extern "C" void* fn_80306F8C(Unk80306C74* pObj) {
    return *(void**)((u8*)pObj->mp60 + 0xF4);
}

extern "C" void fn_80306DEC(Unk80306C74* pObj, const Unk80306A48* pMsg) {
    switch (pMsg->m04) {
    case 0:
        fn_80308A14(pObj->mp60);
        break;
    case 1: {
        Unk80306A48 copy;
        copy.m00 = pMsg->m00;
        copy.m04 = pMsg->m04;
        copy.m08 = pMsg->m08;
        copy.m0Cw = pMsg->m0Cw;
        copy.m10w = pMsg->m10w;
        copy.m14 = pMsg->m14;
        copy.m18 = pMsg->m18;
        copy.m1C = pMsg->m1C;
        copy.m20 = pMsg->m20;
        copy.m24 = pMsg->m24;
        copy.m28 = pMsg->m28;
        copy.m2C = pMsg->m2C;
        copy.m30 = pMsg->m30;
        copy.m34 = pMsg->m34;
        copy.m38 = pMsg->m38;
        copy.m3C = pMsg->m3C;
        copy.m40 = pMsg->m40;
        copy.m44 = pMsg->m44;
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

extern "C" void fn_80306D54(Unk80306C74* pObj, Unk80306A48* pMsg) {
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

extern "C" void fn_80306C74(Unk80306C74* pObj, Unk80306A48* pMsg) {
    bool flag = false;
    int id;
    switch (pMsg->m04) {
    case 0:
    case 1:
        id = 0;
        break;
    case 2:
    case 3:
        id = 1;
        break;
    case 4:
    case 5:
        id = 2;
        break;
    case 6:
    case 7:
        id = 3;
        break;
    case 8:
    case 9:
        id = 4;
        break;
    case 10:
    case 11:
        id = 5;
        break;
    case 12:
    case 13:
        id = 6;
        break;
    case 14:
    case 15:
        id = 7;
        break;
    case 16:
    case 17:
        id = 8;
        break;
    case 18:
    case 19:
        id = 9;
        break;
    case 20:
    case 21:
        id = 10;
        break;
    case 22:
    case 23:
        id = 11;
        break;
    }

    switch (pMsg->m04) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        flag = true;
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
        flag = false;
        break;
    }

    if (flag) {
        fn_8030AADC(pObj->mp68, id, flag, pMsg->m08, pMsg->m44);
    } else {
        fn_8030AA6C(pObj->mp68, id);
    }
}

extern "C" void* fn_80306C34(void* pBlock, int flags) {
    if (pBlock != NULL && flags > 0) {
        ::operator delete(pBlock);
    }
    return pBlock;
}

// TODO(fork): R4 kept, the object holds a polymorphic subobject at 0x18 (its
// vtable lbl_803C9D38 holds the deleting destructor fn_80306C34) whose class is
// not recovered; storing through a typed member would need that class.
extern "C" void fn_80306C24(void* pObj) {
    *(u32**)((u8*)pObj + 0x18) = lbl_803C9D38;
}

extern "C" void fn_80306BFC(Unk80306B30* pObj) {
    pObj->m00 = 0;
    pObj->m04 = lbl_804C5868;
    pObj->m08 = 0;
    pObj->m0C = lbl_804C5868;
    pObj->m10 = 0;
    pObj->m14 = 2;
}

extern "C" void fn_80306BD4(Unk80306B30* pObj) {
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

    if (pObj->m04 < 0.0f) {
        pObj->m04 = 0.0f;
    }

    if (pObj->m04 > 0.0f) {
        pObj->m0C = pObj->m04 / pObj->m08;
    } else {
        pObj->m0C = 0.0f;
        pObj->m00 = 0;
    }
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

extern "C" void* fn_80306A08(void* pBlock, int flags) {
    if (pBlock != NULL && flags > 0) {
        ::operator delete(pBlock);
    }
    return pBlock;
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

extern "C" void fn_803068A0(Unk80305E5C* pObj) {
    pObj->m08 = -1;
    pObj->m10 = -1;
    pObj->m0C = -1;
    pObj->m04 = -1;
    pObj->m18 = 0.0f;
    pObj->m14 = 0.0f;
    pObj->m1C = 0;
    pObj->m08 = 0;
    pObj->m04 = 0;
    pObj->m44 = 0;
    pObj->mFlags = RPBoxFlags();
}

// TODO(fork): 99.75% registers: the compare loads m0C before m04 (retail m04
// first) and the second m04 load for the m0C copy lands in r3 (retail r5).
extern "C" void fn_8030673C(Unk80305E5C* pObj) {
    pObj->m44 &= ~0x18;
    fn_803062C8(pObj);
    pObj->m24 = lbl_804C584C;
    pObj->m18 = pObj->m14;

    s32 state = pObj->m08;
    if (state != -1) {
        if (state != pObj->m04) {
            pObj->m0C = pObj->m04;
            pObj->m04 = state;
        }
        pObj->m08 = -1;
    }

    if (pObj->m04 != pObj->m0C) {
        pObj->m10 = pObj->m0C;
        pObj->m18 = lbl_804C5848;
        pObj->m14 = lbl_804C5848;
        pObj->m1C = 0;
    } else {
        pObj->m14 = pObj->m14 + lbl_804C584C;
    }

    pObj->m0C = pObj->m04;
    const s32& rIdx = pObj->m04;
    (pObj->*lbl_80391888[rIdx])(pObj->m14);

    const u32& rFlags = pObj->m44;
    if (rFlags & 0x20) {
        pObj->m44 |= 0x40;
    } else {
        pObj->m44 &= ~0x40;
    }

    const u32& rFlags2 = pObj->m44;
    if (rFlags2 & 1) {
        pObj->m44 |= 2;
    } else {
        pObj->m44 &= ~2;
    }

    pObj->m44 &= ~0x2A5;
    if (pObj->m04 == 9 || pObj->m04 == 5) {
        pObj->m44 |= 0x100;
    } else {
        pObj->m44 &= ~0x100;
    }
}

// TODO(fork): 96.89% registers: one extra clrlwi in the loop head (the `i == 0` other-entry
// index truncates the u8 counter) shifts the block by one instruction.
extern "C" void fn_803062C8(Unk80305E5C* pObj) {
    pObj->m00 = 0;
    for (u8 i = 0; i < 2; i++) {
        Unk803062C8Base* pBase = (Unk803062C8Base*)lbl_804BF958->mp9C;
        Unk803062C8Entry* pEntry = pBase->entries[i];
        Unk803062C8Entry* pOther = pBase->entries[i == 0];

        if ((pEntry->m00C & 1) == 0) {
            continue;
        }

        SetBoxFlag(&pObj->m28, i, fn_802D98BC(pEntry, 0));
        int flag10;
        if (fn_802D98BC(pEntry, 0x10) != 0) {
            flag10 = 1;
            pObj->m31 |= 1 << i;
        } else {
            flag10 = 0;
            pObj->m31 &= ~(1 << i);
        }
        if (flag10 != 0) {
            pObj->m40 = 0;
        }
        SetBoxFlag(&pObj->m2B, i, fn_802D98BC(pEntry, 0x14));
        SetBoxFlag(&pObj->m2C, i, fn_802D98BC(pEntry, 0x15));
        SetBoxFlag(&pObj->m30, i, fn_802D98BC(pEntry, 0x18));
        int flagD;
        if (fn_802D98BC(pEntry, 0xD) != 0) {
            flagD = 1;
            pObj->m32 |= 1 << i;
        } else {
            flagD = 0;
            pObj->m32 &= ~(1 << i);
        }
        if (flagD != 0) {
            pObj->m3B = pOther->mp0E8[pOther->m3D4]->m3E4;
        }
        SetBoxFlag(&pObj->m33, i, fn_802D98BC(pEntry, 0x8));
        SetBoxFlag(&pObj->m34, i, fn_802D98BC(pEntry, 0x7));
        if (fn_802D98BC(pEntry, 0x7) != 0) {
            pObj->m3C = pObj->m3C + 1;
        }
        SetBoxFlag(&pObj->m35, i, fn_802D98BC(pEntry, 0x9));
        SetBoxFlag(&pObj->m29, i, fn_802D98BC(pEntry, 0x2));
        SetBoxFlag(&pObj->m2A, i, fn_802D98BC(pEntry, 0x4));
        SetBoxFlag(&pObj->m37, i, fn_802D98BC(pEntry, 0x1A));
        SetBoxFlag(&pObj->m39, i, fn_802D98BC(pEntry, 0x1E));
        SetBoxFlag(&pObj->m2E, i, fn_802D98BC(pEntry, 0x16));
        SetBoxFlag(&pObj->m2F, i, fn_802D98BC(pEntry, 0x17));
        SetBoxFlag(&pObj->m2D, i, fn_802D98BC(pEntry, 0x19));
        SetBoxFlag(&pObj->m3A, i, fn_802D98BC(pEntry, 0x1B));
    }

    if (pObj->m37 != 0) {
        pObj->m38 = pObj->m37;
    }

    if (pObj->m04 == 0) {
        if ((pObj->m44 & 1) != 0) {
            if (pObj->m31 != 0) {
                pObj->m40 = pObj->m40 + 1;
            } else {
                pObj->m40 = 0;
            }
        } else {
            pObj->m40 = 0;
        }
    } else {
        pObj->m40 = 0;
    }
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

extern "C" void fn_80306168(Unk80305E5C* pObj, f32 value) {
    if (lbl_804C5848 == value) {
        fn_802F57CC(lbl_804BF958->mpA8, 0);
    } else if (value >= lbl_804C5850) {
        pObj->m08 = 2;
    }

    pObj->m44 |= 0x10;
    pObj->m24 = value / lbl_804C5850;
}

extern "C" void fn_803060E4(Unk80305E5C* pObj) {
    if ((pObj->m29 & pObj->m31) || pObj->m29 == 0 ||
        IsOne(lbl_804BF958->mpA8->mUnk00)) {
        fn_802F57A0(lbl_804BF958->mpA8, 0x1E, lbl_804C584C, 0, 0);
        pObj->m08 = 0;
    }
}

extern "C" void fn_8030609C(Unk80305E5C* pObj, f32 value) {
    if (lbl_804C5848 == value) {
        fn_802F57CC(lbl_804BF958->mpA8, 1);
        return;
    }

    bool isOne = lbl_804C584C == lbl_804BF958->mpA8->mUnk00;
    if (isOne) {
        pObj->m08 = 0;
    }
}

static inline bool IsOne(f32 value) {
    return value == lbl_804C584C;
}

extern "C" void fn_80306054(Unk80305E5C* pObj, f32 value) {
    if (lbl_804C5848 == value) {
        fn_802F57CC(lbl_804BF958->mpA8, 2);
        return;
    }

    bool isOne = lbl_804C584C == lbl_804BF958->mpA8->mUnk00;
    if (isOne) {
        pObj->m08 = 0;
    }
}

extern "C" void fn_80305FB0(Unk80305E5C* pObj, f32 value) {
    if (lbl_804C5848 == value) {
        fn_802F57CC(lbl_804BF958->mpA8, 4);
    } else {
        bool isOne = lbl_804C584C == lbl_804BF958->mpA8->mUnk00;
        if (isOne) {
            pObj->m08 = 0;
        }
    }

    if (pObj->m29 & pObj->m31) {
        fn_802F57A0(lbl_804BF958->mpA8, 4, lbl_804C584C, 0, 0);
        pObj->m08 = 0;
    }
}

extern "C" void fn_80305F68(Unk80305E5C* pObj, f32 value) {
    if (lbl_804C5848 == value) {
        fn_802F57CC(lbl_804BF958->mpA8, 1);
        return;
    }

    bool isOne = lbl_804C584C == lbl_804BF958->mpA8->mUnk00;
    if (isOne) {
        pObj->m08 = 0;
    }
}

extern "C" void fn_80305F20(Unk80305E5C* pObj, f32 value) {
    if (lbl_804C5848 == value) {
        fn_802F57CC(lbl_804BF958->mpA8, 3);
        return;
    }

    bool isOne = lbl_804C584C == lbl_804BF958->mpA8->mUnk00;
    if (isOne) {
        pObj->m08 = 0;
    }
}

extern "C" void fn_80305ED8(Unk80305E5C* pObj, f32 value) {
    if (lbl_804C5848 == value) {
        fn_802F57CC(lbl_804BF958->mpA8, 3);
        return;
    }

    bool isOne = lbl_804C584C == lbl_804BF958->mpA8->mUnk00;
    if (isOne) {
        pObj->m08 = 0;
    }
}

extern "C" void fn_80305E5C(Unk80305E5C* pObj, f32 value) {
    if (lbl_804C5848 == value) {
        fn_802F57CC(lbl_804BF958->mpA8, 5);
    } else if (pObj->m33 & pObj->m35) {
        fn_802F57A0(lbl_804BF958->mpA8, 0x1E, lbl_804C584C, 0, 0);
        pObj->m08 = 0;
    }
}
