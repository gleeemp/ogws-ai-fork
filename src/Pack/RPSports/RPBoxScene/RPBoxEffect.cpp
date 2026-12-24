#include <Pack/types_pack.h>
#include <Pack/RPSports/RPBoxScene/RPBoxEffect.h>
#include <Pack/RPUtility/RPUtlState.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPSports/RPBoxScene/RPBoxMainGame.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802CF94C.h>
#include <egg/gfxe/eggDrawGX.h>
#include <egg/gfxe/eggScreen.h>

// Extern Functions
extern "C" void fn_80307560();

// Extern Data
extern "C" f32 lbl_804BDC30;

//! @brief Singleton object the functions below dispatch to
class Unk804BF990 {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();

    u8 pad_04[0x68]; // at 0x4
    f32 m6C;         // at 0x6C
};

//! @brief The singleton at 0x804BF990
extern Unk804BF990* lbl_804BF990;

extern "C" void fn_802CF3E0() {
    lbl_804BF990->v34();
    fn_80307560();
}

extern "C" void fn_802CF414() {
    lbl_804BF990->m6C = lbl_804BDC30;
    lbl_804BF990->v30();
}

extern "C" void fn_802CF434() {}

extern "C" void fn_802CF80C() {
    lbl_804BF990->v24();
}

extern "C" void fn_802CF820(RPBoxMainGameObjAC* pObj) {
    lbl_804BF990->v20();
    pObj->mE0 = 0;
}

extern "C" void fn_803075A4();

Unk803C8AF4::Unk803C8AF4() : mType(5) {
    fn_803075A4();
}

extern "C" void* fn_802CF8FC(RPBoxMainGameObjAC* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }

    return pObj;
}

//! @brief Object whose float at 0xC4 is set by fn_802CF93C
extern "C" void fn_802CF93C(Unk802CF94C* pObj, f32 value) {
    pObj->mWork60.mView.mUnk64 = value;
    pObj->mWork60.mView.mUnk0 = 0;
}

//! @brief Object tested by the predicate functions below
struct Unk802CE2D0 {
    u32 m0;   // at 0x0
    u8 m4;    // at 0x4
    u8 pad_5[0x13]; // at 0x5
    u8 m18;   // at 0x18
};

extern "C" int fn_802CE2D0(Unk802CE2D0* pObj) {
    return (pObj->m0 <= 7 && ((1 << pObj->m0) & 0x83) && pObj->m4 == 6 &&
            (pObj->m18 == 6 || pObj->m18 == 8));
}

//! @brief Object tested by fn_802CE34C (same layout, signed id)
struct Unk802CE34C {
    s32 m0;        // at 0x0
    u8 m4;         // at 0x4
    u8 pad_5[0x13]; // at 0x5
    u8 m18;        // at 0x18
};

extern "C" int fn_802CE34C(Unk802CE34C* pObj) {
    return ((pObj->m0 == 0 || pObj->m0 == 1) && pObj->m4 == 3 && pObj->m18 == 0);
}

//! @brief Object balanced by fn_802CC374
struct Unk802CC374 {
    u8 pad_00[0x38]; // at 0x0
    s32 m38;         // at 0x38
    s32 m3C[3];      // at 0x3C
    u8 pad_48[0x24]; // at 0x48
    f32 m6C[3];      // at 0x6C
    u8 pad_78[0x24]; // at 0x78
    f32 m9C[3];      // at 0x9C
    u8 pad_A8[0x2C]; // at 0xA8
    u8 mD4;          // at 0xD4
};

//! @brief Object reset by fn_802CC428
struct Unk802CC428 {
    u8 pad00[0x2C];  // at 0x00
    f32 unk2C;       // at 0x2C
    f32 unk30;       // at 0x30
    u8 pad34[0x2];   // at 0x34
    u16 unk36;       // at 0x36
    u32 unk38;       // at 0x38
    u32 unk3C[2][6]; // at 0x3C
    f32 unk6C[12];   // at 0x6C
    f32 unk9C[12];   // at 0x9C
    u8 unkCC;        // at 0xCC
    s8 unkCD;        // at 0xCD
    u8 padCE[0x2];   // at 0xCE
    f32 unkD0;       // at 0xD0
    s8 unkD4;        // at 0xD4
    u8 padD5[0x5];   // at 0xD5
    u16 unkDA;       // at 0xDA
    u16 unkDC;       // at 0xDC
};

// TODO(fork): 68.65% scheduling: the instruction multiset matches retail, the order of the address computations and the register numbers do not
extern "C" void fn_802CC428(Unk802CC428* pObj) {
    pObj->unk2C = 0.0f;
    pObj->unk30 = 0.0f;
    pObj->unk36 = 0;
    pObj->unkCC = 0;
    pObj->unkCD = -1;
    pObj->unkD0 = -1.0f;
    pObj->unk38 = 0;
    pObj->unkD4 = -1;

    int idx = 0;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 6; j++) {
            pObj->unk6C[idx] = 0.0f;
            pObj->unk9C[idx++] = 0.0f;
            pObj->unk3C[i][j] = 0;
        }
    }

    pObj->unkDC = 0;
    pObj->unkDA = 0;
}

extern "C" void fn_802CC374(Unk802CC374* pObj) {
    f32 limit = 0.1f;
    pObj->mD4 = 2;

    int count[2] = {0, 0};
    for (int i = 0; i < 3; i++) {
        f32 diff = pObj->m6C[i] - pObj->m9C[i];
        if (diff < -limit) {
            pObj->m3C[i] = 1;
            count[0]++;
        } else if (diff > limit) {
            pObj->m3C[i] = 2;
            count[1]++;
        } else {
            pObj->m3C[i] = 3;
        }

        if (count[0] == 2 || count[1] == 2) {
            pObj->mD4 = i;
        }
    }

    if (count[0] == count[1]) {
        pObj->m38 = 3;
    } else if (count[0] > count[1]) {
        pObj->m38 = 1;
    } else {
        pObj->m38 = 2;
    }
}

//! @brief Entry returned by fn_802C9BCC
struct Unk802C9BCC {
    f32 unk0;     // at 0x0
    u16 unk4;     // at 0x4
    u16 unk6;     // at 0x6
    u8 pad08[0x4]; // at 0x8

    // the vtable pointer sits after the members, at 0xC; the names are
    // fabricated, only the slot order is known
    virtual ~Unk802C9BCC();  // at 0x8
    virtual void Reset();    // at 0xC
    virtual void Finish();   // at 0x10
};

//! @brief Object at +0xD8 of the +0x414/+0x418 managers
struct Unk804BF958_D8 {
    u8 pad00[0x10]; // at 0x0
    f32 unk10;      // at 0x10
    u8 pad14[0x14]; // at 0x14
    f32 unk28;      // at 0x28
};

struct Unk804BF958_B8;

struct Unk804BF958_414 {
    u8 pad00[0x1E];           // at 0x0
    u16 unk1E;                // at 0x1E
    u8 pad20[0x94];           // at 0x20
    void* unkB4;              // at 0xB4
    Unk804BF958_B8* unkB8;    // at 0xB8
    u8 padBC[0x1C];           // at 0xBC
    Unk804BF958_D8* unkD8;    // at 0xD8
};

struct Unk804BF958_B8 {
    u8 pad00[0x28]; // at 0x0
    u8 unk28;       // at 0x28
};

struct Unk804BF958_418 {
    u8 pad00[0xB4];           // at 0x0
    void* unkB4;              // at 0xB4
    Unk804BF958_B8* unkB8;    // at 0xB8
    u8 padBC[0x1C];           // at 0xBC
    Unk804BF958_D8* unkD8;    // at 0xD8
};

struct Unk804BF958_438 {
    struct Result {
        s32 unk0;     // at 0x0
        u8 pad4[0xC]; // at 0x4
    };

    u8 pad00[0x18]; // at 0x0
    Result unk18[5]; // at 0x18
    u32 unk68;      // at 0x68
    u8 pad6C[0x14]; // at 0x6C
    f32 unk80;      // at 0x80
};

//! @brief Manager reached through lbl_804BF958
struct Unk804BF958_9C {
    u8 pad00[0x414];          // at 0x0
    Unk804BF958_414* unk414;  // at 0x414
    Unk804BF958_418* unk418;  // at 0x418
    u8 pad41C[0x18];          // at 0x41C
    void* unk434;             // at 0x434
    Unk804BF958_438* unk438;  // at 0x438
};

struct Unk804BF958_A4 {
    u8 pad00[0x70]; // at 0x0
    u32 unk70;      // at 0x70
};

struct Unk804BF958_B4 {
    u8 pad00[0x4]; // at 0x0
    s32 unk4;      // at 0x4
    u8 pad8[0xC];  // at 0x8
    f32 unk14;     // at 0x14
    u8 pad18[0xC]; // at 0x18
    f32 unk24;     // at 0x24
    u8 unk28;      // at 0x28
    u8 unk29;      // at 0x29
    u8 pad2A[0x9]; // at 0x2A
    u8 unk33;      // at 0x33
    u8 pad34[0x1]; // at 0x34
    u8 unk35;      // at 0x35
    u8 pad36[0x2]; // at 0x36
    u8 unk38;      // at 0x38
    u8 unk39;      // at 0x39
    u8 pad3A[0xA]; // at 0x3A
    u32 unk44;     // at 0x44
};

struct Unk804BF958_B0 {
    u16 unk0;       // at 0x0
    u8 pad2[0x6];   // at 0x2
    f32 unk8;       // at 0x8
    f32 unkC;       // at 0xC
    u16 unk10;      // at 0x10
    u8 pad12[0xE];  // at 0x12
    s32 unk20;      // at 0x20
};

//! @brief Global object at 0x804BF958
struct Unk804BF958 {
    u8 pad00[0x44];        // at 0x0
    s32 unk44;             // at 0x44
    s32 unk48;             // at 0x48
    u8 pad4C[0x1C];        // at 0x4C
    void* unk68;           // at 0x68
    void* unk6C;           // at 0x6C
    void* unk70;           // at 0x70
    void* unk74;           // at 0x74
    void* unk78;           // at 0x78
    u8 pad7C[0xC];         // at 0x7C
    void* unk88;           // at 0x88
    u8 pad8C[0x10];        // at 0x8C
    Unk804BF958_9C* unk9C; // at 0x9C
    void* unkA0;           // at 0xA0
    Unk804BF958_A4* unkA4; // at 0xA4
    void* unkA8;           // at 0xA8
    u8 padAC[0x4];         // at 0xAC
    Unk804BF958_B0* unkB0; // at 0xB0
    Unk804BF958_B4* unkB4; // at 0xB4
};

extern Unk804BF958* lbl_804BF958;

//! @brief Object updated by fn_802CC8A8
struct Unk802CC8A8 {
    u32 unk0;      // at 0x0
    u8 pad4[1];    // at 0x4
    u8 unk5;       // at 0x5
    u8 pad6[2];    // at 0x6
    f32 unk8;      // at 0x8
    u8 padC[0x20]; // at 0xC
    f32 unk2C;     // at 0x2C
    u8 pad30[0x6]; // at 0x30
    u16 unk36;     // at 0x36
};

extern "C" Unk802C9BCC* fn_802C9BCC(Unk804BF958_9C* pMgr, u32 id);
extern "C" void fn_802E7B90(void* p);
extern "C" void fn_802E7B8C(void* p);
extern "C" void fn_802E7B88(void* p);
extern "C" void fn_802CB9F4(Unk802CC8A8* pObj, u32 a, u32 b);

extern "C" void fn_802CC8A8(Unk802CC8A8* pObj) {
    if ((int)pObj->unk8 == 0) {
        lbl_804BF958->unkA4->unk70 = 0;
    }

    void* p434 = lbl_804BF958->unk9C->unk434;
    f32 step = lbl_804BDC30;
    pObj->unk2C -= step;
    if (pObj->unk2C <= 0.0f) {
        pObj->unk2C = 0.0f;
    }

    u32 a = 0;
    u32 b = -1;
    lbl_804BF958->unkB4->unk44 |= 0x200;
    Unk802C9BCC* pEntry = fn_802C9BCC(lbl_804BF958->unk9C, pObj->unk0 & 0xFF);
    pObj->unk36 = (u16)(int)pEntry->unk0;

    switch (pObj->unk0) {
    case 2:
        fn_802E7B90(p434);
        a = pEntry->unk4;
        b = pEntry->unk6;
        break;
    case 3:
        fn_802E7B8C(p434);
        a = pEntry->unk4;
        b = pEntry->unk6;
        break;
    case 4:
        fn_802E7B88(p434);
        a = pEntry->unk4;
        break;
    }

    if (pObj->unk2C == 0.0f) {
        Unk802C9BCC* pAgain = fn_802C9BCC(lbl_804BF958->unk9C, pObj->unk0 & 0xFF);
        pAgain->Finish();
        pObj->unk5 = 2;
    }

    fn_802CB9F4(pObj, a, b);
}

//! @brief Object updated by fn_802CC160
struct Unk802CC160 {
    u32 unk0;      // at 0x0
    u8 pad4[0x34]; // at 0x4
    u32 unk38;     // at 0x38
    u8 pad3C[0x90]; // at 0x3C
    u8 unkCC;      // at 0xCC
};

extern "C" void* lbl_804BF740;

extern "C" f32 fn_80304A3C(Unk804BF958_438* pObj, u32 arg);
extern "C" u32 fn_803057B8();
extern "C" void* fn_801F9390(void* pObj, u32 arg);
extern "C" void fn_801F813C(void* pObj, u32 arg);
extern "C" int fn_80304914(Unk804BF958_438* pObj, u8 arg);
extern "C" void fn_801F7F34(void* pObj);
extern "C" void fn_801EF944(void* pObj, f32 value, u32 arg);

static inline f32 Positive(f32 x) {
    if (x < 0.0f) {
        x = 0.0f;
    }
    return x;
}
static inline f32 Saturate(f32 x) {
    if (x < 0.0f) {
        x = 0.0f;
    } else if (x > 1.0f) {
        x = 1.0f;
    }
    return x;
}
// TODO(fork): 98.0% register: float registers of the two knock-down rates are
// numbered differently, and the two unread conversions have no known source.
extern "C" void fn_802CC160(Unk802CC160* pObj) {
    if (pObj->unk0 != 0) {
        return;
    }

    f32 f31 = fn_80304A3C(lbl_804BF958->unk9C->unk438, 0);
    f32 v = (u16)fn_803057B8();

    f32 f2 = lbl_804BF958->unk9C->unk414->unkD8->unk28 - 1.0f;
    f32 f3 = lbl_804BF958->unk9C->unk418->unkD8->unk28 - 1.0f;
    if (f2 < 0.0f) {
        f2 = 0.0f;
    }
    if (f3 < 0.0f) {
        f3 = 0.0f;
    }

    f32 count = pObj->unkCC;
    f2 = 1.0f - 0.5f * f2;
    f32 f1 = 1.0f - 0.5f * f3;
    if (f2 < 0.0f) {
        f2 = 0.0f;
    } else if (f2 > 1.0f) {
        f2 = 1.0f;
    }
    if (f1 < 0.0f) {
        f1 = 0.0f;
    } else if (f1 > 1.0f) {
        f1 = 1.0f;
    }

    f1 *= -1.0f;

    f32 f4;
    switch (pObj->unk38) {
    case 1:
        f4 = 75.0f * f2;
        break;
    case 2:
        f4 = 75.0f * f1;
        break;
    case 3:
        f4 = 50.0f * (f2 + f1) * 0.5f;
        break;
    }

    f32 t = 50.0f * lbl_804BF958->unk9C->unk438->unk80;
    f1 = f4 + t;
    if (f1 < 0.0f) {
        f1 = 0.0f;
    }
    f31 = 0.96f * f31 + f1;

    void* p = fn_801F9390(lbl_804BF740, 0);
    fn_801F813C(p, 1);

    if (fn_80304914(lbl_804BF958->unk9C->unk438,
                    lbl_804BF958->unk9C->unk418->unkB8->unk28) != 0 &&
        (int)pObj->unk38 == 1) {
        fn_801F7F34(p);
    }

    fn_801EF944(lbl_804BF958->unk68, f31, 0);
}

//! @brief Fraction of the way `value` is from `low` to `high`, clamped to [0, 1]
static inline f32 Ratio(f32 value, f32 low, f32 high) {
    if (value <= low) {
        return 0.0f;
    } else if (value >= high) {
        return 1.0f;
    }
    return (value - low) / (high - low);
}

//! @brief Object updated by fn_802CC4F8
struct Unk802CC4F8 {
    s32 unk0;      // at 0x0
    u8 pad4[0x14]; // at 0x4
    u8 unk18;      // at 0x18
    u8 unk19;      // at 0x19
    u8 pad1A[0x2]; // at 0x1A
    f32 unk1C;     // at 0x1C
};

extern "C" void* lbl_804BF708;

//! @brief Message filled by fn_80306A48 and sent to fn_80306FB4
struct Unk80306A48_Msg {
    u32 unk0;  // at 0x0
    u8 unk4;   // at 0x4
    u32 unk8;  // at 0x8
    u32 unkC;  // at 0xC
    u32 unk10; // at 0x10
    u32 unk14[3]; // at 0x14
    u32 unk20; // at 0x20
    f32 unk24; // at 0x24
    u32 unk28; // at 0x28
    u32 unk2C; // at 0x2C
    u32 unk30; // at 0x30
    u32 unk34; // at 0x34
    u32 unk38; // at 0x38
    u32 unk3C; // at 0x3C
    u32 unk40; // at 0x40
    u32 unk44; // at 0x44
};

extern "C" void fn_801F8750(void* pObj);
extern "C" int fn_801F8748(void* pObj);
extern "C" void fn_802EC910(Unk804BF958_A4* pObj, u32 arg);
extern "C" void fn_80306A48(void* pDst);
extern "C" void fn_80306FB4(void* pObj, void* pSrc);
extern "C" void fn_802E7B90(void* p);
extern "C" void fn_802E7B8C(void* p);
extern "C" void fn_802E7B88(void* p);
const u32 lbl_8038FB88[3] = {1, 3, 5};

//! @brief Text parameter block built by fn_80206AE8
struct Unk80206AE8 {
    u8 pad00[0x28]; // at 0x0
};

extern "C" void fn_80206AE8(void* pMtx);
extern "C" void fn_80206A10(void* pMtx, u32 idx, s32 value);
extern "C" void fn_80206A30(void* pMtx, s32 value);
extern "C" void fn_801F9150(void* pObj, void* pMtx, u8 value);
extern "C" void fn_801EE838(void* pObj);
extern "C" void fn_801E746C(void* pObj, u16 value);
extern "C" void fn_801E7440(void* pObj);

//! @brief Sends a copy of the message to the singleton
static inline void Send(Unk80306A48_Msg& msg) {
    Unk80306A48_Msg tmp;
    tmp.unk0 = msg.unk0;
    tmp.unk4 = msg.unk4;
    tmp.unk8 = msg.unk8;
    tmp.unkC = msg.unkC;
    tmp.unk10 = msg.unk10;
    tmp.unk14[0] = msg.unk14[0];
    tmp.unk14[1] = msg.unk14[1];
    tmp.unk14[2] = msg.unk14[2];
    tmp.unk20 = msg.unk20;
    tmp.unk24 = msg.unk24;
    tmp.unk28 = msg.unk28;
    tmp.unk2C = msg.unk2C;
    tmp.unk30 = msg.unk30;
    tmp.unk34 = msg.unk34;
    tmp.unk38 = msg.unk38;
    tmp.unk3C = msg.unk3C;
    tmp.unk40 = msg.unk40;
    tmp.unk44 = msg.unk44;
    fn_80306FB4(lbl_804BF990, &tmp);
}

//! @brief Effect object run by fn_802CF438
struct Unk802CF438 {
    s32 type;            // at 0x0
    RPUtlState<u8> main; // at 0x4
    RPUtlState<u8> sub;  // at 0x18
    f32 unk2C;           // at 0x2C
    f32 unk30;           // at 0x30
    u8 pad34[0x4];       // at 0x34
    s32 unk38;           // at 0x38
    s32 unk3C[3];        // at 0x3C
    u8 pad48[0x24];      // at 0x48
    struct {
        f32 first[12];
        f32 second[12];
    } health;            // at 0x6C
    u8 unkCC;            // at 0xCC
    s8 unkCD;            // at 0xCD
    u8 padCE[0x2];       // at 0xCE
    f32 unkD0;           // at 0xD0
    s8 unkD4;            // at 0xD4
    u8 unkD5;            // at 0xD5
    s16 unkD6;           // at 0xD6

    f32 GetDuration() const {
        switch (type) {
        case 0:
        case 1:
            return 3600.0f;
        case 2:
            return 3600.0f;
        case 3:
            return 4200.0f;
        case 4:
            return 3600.0f;
        default:
            return 0.0f;
        }
    }
};

//! @brief Scene reached through lbl_804BF958, for its virtual at 0x64
class Unk804BF958Scene {
public:
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual void Slot60();
    virtual void v64();
};

extern "C" void fn_802E7B94(void* p);
extern "C" int fn_801F9410(void* p);
extern "C" const s32 lbl_8038FB58[];

extern "C" void fn_802CC4F8(Unk802CC4F8* pObj) {
    s32 n = (s32)pObj->unk1C;

    switch (pObj->unk18) {
    case 0:
        if (n == 0) {
            fn_801F8750(lbl_804BF958->unk70);
            lbl_804BF958->unkA4->unk70 = 2;
            fn_802EC910(lbl_804BF958->unkA4, 5);
        } else if (fn_801F8748(lbl_804BF958->unk70) == 0) {
            pObj->unk19 = 1;
        }
        break;
    case 1:
        if (n == 0x28) {
            Unk80306A48_Msg msg;
            fn_80306A48(&msg);
            s32 idx = pObj->unk0 - 2;
            u8 sound = lbl_8038FB88[idx];
            msg.unk0 = 3;
            msg.unk4 = sound;

            Unk80306A48_Msg tmp;
            tmp.unk0 = msg.unk0;
            tmp.unk4 = msg.unk4;
            tmp.unk8 = msg.unk8;
            tmp.unkC = msg.unkC;
            tmp.unk10 = msg.unk10;
            tmp.unk14[0] = msg.unk14[0];
            tmp.unk14[1] = msg.unk14[1];
            tmp.unk14[2] = msg.unk14[2];
            tmp.unk20 = msg.unk20;
            tmp.unk24 = msg.unk24;
            tmp.unk28 = msg.unk28;
            tmp.unk2C = msg.unk2C;
            tmp.unk30 = msg.unk30;
            tmp.unk34 = msg.unk34;
            tmp.unk38 = msg.unk38;
            tmp.unk3C = msg.unk3C;
            tmp.unk40 = msg.unk40;
            tmp.unk44 = msg.unk44;
            fn_80306FB4(lbl_804BF990, &tmp);
        } else if (n == 0xA) {
            pObj->unk19 = 2;
        }
        break;
    case 2:
        if (n == 0) {
            Unk802C9BCC* pEntry = fn_802C9BCC(lbl_804BF958->unk9C, pObj->unk0 & 0xFF);
            f32 value = 0.0f;
            switch (pObj->unk0) {
            case 2:
                value = Ratio(pEntry->unk0, 0.0f, 60.0f);
                break;
            case 3:
                value = Ratio(pEntry->unk0, 30.0f, 80.0f);
                break;
            case 4:
                if (pEntry->unk0 < 15.0f) {
                    value = 0.3f * Ratio(pEntry->unk0, 0.0f, 15.0f);
                } else {
                    value = 0.7f * Ratio(pEntry->unk0, 15.0f, 35.0f) + 0.3f;
                }
                break;
            }
            value *= 1000.0f;

            switch (lbl_804BF958->unk44) {
            case 0: {
                Unk80206AE8 text;
                fn_80206AE8(&text);
                fn_80206A10(&text, 1, pEntry->unk4);
                fn_80206A10(&text, 2, -pEntry->unk6);
                fn_80206A10(&text, 0, (s32)pEntry->unk0);
                fn_801F9150(lbl_804BF740, &text,
                            lbl_804BF958->unk9C->unk414->unkB8->unk28);
                fn_801EE838(lbl_804BF958);
                fn_80206A30(&text, -1);
                break;
            }
            case 1: {
                void* pDisp = lbl_804BF708;
                fn_801E746C(pDisp, (u16)value);
                fn_801E7440(pDisp);
                break;
            }
            }
        }
        break;
    }
}

//! @brief Entry reset by fn_802CCA20
struct Unk802CCA20_Entry {
    f32 unk0; // at 0x0
    u16 unk4; // at 0x4
    u16 unk6; // at 0x6
    u16 unk8; // at 0x8
};

//! @brief Object updated by fn_802CCA20
struct Unk802CCA20 {
    s32 unk0;      // at 0x0
    u8 pad4[1];    // at 0x4
    u8 unk5;       // at 0x5
    u8 pad6[0x12]; // at 0x6
    u8 unk18;      // at 0x18
    u8 unk19;      // at 0x19
    u8 pad1A[2];   // at 0x1A
    f32 unk1C;     // at 0x1C
    u8 pad20[4];   // at 0x20
    s32 unk24;     // at 0x24
    u8 pad28[4];   // at 0x28
    f32 unk2C;     // at 0x2C
};

const u32 lbl_8038FB70[3] = {142, 144, 143};
const u32 lbl_8038FB7C[3] = {0, 2, 4};
extern "C" void fn_802EBEC0(void* pObj, u32 arg);
extern "C" int fn_801FBE98(void* pObj);
extern "C" int fn_801FBE84(void* pObj);
extern "C" void fn_801FBEB4(void* pObj);
extern "C" void fn_801F8890(void* pObj, u32 value);

extern "C" void fn_802CCA20(Unk802CCA20* pObj) {
    s32 n = (s32)pObj->unk1C;

    switch (pObj->unk18) {
    case 0:
        if (n == 0) {
            f32 value;
            switch (pObj->unk0) {
            case 0:
            case 1:
                value = 3600.0f;
                break;
            case 2:
                value = 3600.0f;
                break;
            case 3:
                value = 4200.0f;
                break;
            case 4:
                value = 3600.0f;
                break;
            default:
                value = 0.0f;
                break;
            }
            pObj->unk2C = value;

            Unk802C9BCC* pEntry = fn_802C9BCC(lbl_804BF958->unk9C, pObj->unk0 & 0xFF);
            Unk802CCA20_Entry zero = {};
            *(Unk802CCA20_Entry*)pEntry = zero;

            lbl_804BF958->unkA4->unk70 = 2;
            if (lbl_804BF958->unk44 == 1) {
                fn_802EBEC0(lbl_804BF958->unkA0, 0xD);
                pObj->unk19 = 2;
            } else {
                fn_802EBEC0(lbl_804BF958->unkA0, 0xC);
            }
        }
        if (n == 0x3C) {
            fn_801FBEB4(lbl_804BF958->unk74);
            pObj->unk24 = 1;
        }
        if (pObj->unk24 == 1 && fn_801FBE98(lbl_804BF958->unk74) != 0) {
            pObj->unk19 = 1;
        }
        break;

    case 1:
        if (fn_801FBE84(lbl_804BF958->unk74) != 0 && n >= 0x1E) {
            fn_802EBEC0(lbl_804BF958->unkA0, 0xD);
            pObj->unk19 = 2;
        }
        break;

    case 2:
        if (n == 0x1E) {
            s32 idx = pObj->unk0 - 2;
            fn_801F8890(lbl_804BF958->unk70, lbl_8038FB70[idx]);
        } else if (n > 0x1E) {
            if (fn_801F8748(lbl_804BF958->unk70) == 0) {
                pObj->unk19 = 3;
            }
        }
        break;

    case 3:
        if (n == 0xA) {
            Unk80306A48_Msg msg;
            fn_80306A48(&msg);
            msg.unk30 = lbl_804BF958->unk9C->unk438->unk68;
            msg.unk34 = 0;
            s32 idx = pObj->unk0 - 2;
            u32 sound = lbl_8038FB7C[idx];
            msg.unk0 = 3;
            msg.unk4 = sound;

            Unk80306A48_Msg tmp;
            tmp.unk0 = msg.unk0;
            tmp.unk4 = msg.unk4;
            tmp.unk8 = msg.unk8;
            tmp.unkC = msg.unkC;
            tmp.unk10 = msg.unk10;
            tmp.unk14[0] = msg.unk14[0];
            tmp.unk14[1] = msg.unk14[1];
            tmp.unk14[2] = msg.unk14[2];
            tmp.unk20 = msg.unk20;
            tmp.unk24 = msg.unk24;
            tmp.unk28 = msg.unk28;
            tmp.unk2C = msg.unk2C;
            tmp.unk30 = msg.unk30;
            tmp.unk34 = msg.unk34;
            tmp.unk38 = msg.unk38;
            tmp.unk3C = msg.unk3C;
            tmp.unk40 = msg.unk40;
            tmp.unk44 = msg.unk44;
            fn_80306FB4(lbl_804BF990, &tmp);
        }
        if (n == 0x1E) {
            pObj->unk5 = 1;
        }
        if (n > 0xA) {
            fn_802CB9F4((Unk802CC8A8*)pObj, 0, 0);
        }
        break;
    }
}

//! @brief Object updated by fn_802CCD48
struct Unk802CCD48 {
    s32 unk0;      // at 0x0
    u8 pad4[3];    // at 0x4
    u8 unk7;       // at 0x7
    u8 pad8[0x10]; // at 0x8
    u8 unk18;      // at 0x18
    u8 unk19;      // at 0x19
    u8 pad1A[2];   // at 0x1A
    f32 unk1C;     // at 0x1C
    u8 pad20[0x18]; // at 0x20
    s32 unk38;     // at 0x38
};

extern void* spCurrent__13RPGrpRenderer;

extern "C" const u8 lbl_804C4D60[2][4];
extern "C" const u8 lbl_804C4D6B;
extern "C" const u8 lbl_804C4D6C;
extern "C" const u8 lbl_804C4D6D;
extern "C" const u8 lbl_804C4D6E;
extern "C" const u8 lbl_804C4DD4;
extern "C" const u8 lbl_804C4DD5;
extern "C" const u8 lbl_804C4DD6;
extern "C" const u8 lbl_804C4DD7;

extern "C" void fn_802E7F04(void* pObj, s32 value);
extern "C" void fn_802CBBF0(void* pObj, u32 arg);
extern "C" void fn_801F5014(void* pObj, u32 a, f32 b, f32 c, u8 d, u32 e);
extern "C" int fn_801F4FA8(void* pObj, u8 value);
extern "C" void fn_802EC938(void* pObj, u32 value);
extern "C" void fn_801EE840(void* pObj);
extern "C" void fn_801F5634(void* pObj, u32 a, u32 b, u8* pColor);

//! @brief Whether the fader at `p` stopped
static inline bool IsFadeDone(const void* p) {
    const u8* pBytes = (const u8*)p;
    return *(const u32*)(pBytes + 8) == 0 || *(const u32*)(pBytes + 4) == 0;
}

//! @brief Whether the screen effect colour is not plain white
static inline bool IsTinted(const u8* pColor) {
    return pColor[0] != 0xFF || pColor[1] != 0xFF || pColor[1] != 0xFF || pColor[0xB] != 0;
}

//! @brief Whether the second boxer landed the finishing hit
static inline bool IsSecondHit(const Unk802CCD48* pObj) {
    return (pObj->unk38 == 2 && pObj->unk0 != 1) || pObj->unk38 == 3;
}

//! @brief Whether this state ends the round
static inline int IsEndRound(const Unk802CCD48* pObj) {
    return pObj->unk0 == 0 || pObj->unk0 == 7;
}

// TODO(fork): 94.8% fake-only: retail also mirrors the written colour bytes into
// a stack colour that is never read. MWCC 3.0a5.2 deletes those stores for every
// form that keeps one colour type; only a copy through a differently-typed alias
// keeps them, and that pointless cast is what the rules refuse.
extern "C" void fn_802CCD48(Unk802CCD48* pObj) {
    s32 n = (s32)pObj->unk1C;

    switch (pObj->unk18) {
    case 0:
        if (n == 0) {
            void* p434 = lbl_804BF958->unk9C->unk434;
            if (pObj->unk38 == 3) {
                fn_802E7F04(p434, -1);
            } else {
                fn_802E7F04(p434, (s8)(pObj->unk38 != 1));
            }

            if (pObj->unk7 != 8 || pObj->unk38 != 3) {
                fn_802EBEC0(lbl_804BF958->unkA0, 8);
            }

            lbl_804BF958->unkA4->unk70 = 2;
            fn_802CBBF0(pObj, 0);
        }
        pObj->unk19 = 1;
        break;

    case 1: {
        u8* pTarget = *(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x84);
        pTarget = *(u8**)(pTarget + 0x18);

        if (IsTinted(pTarget)) {
            f32 t = Ratio((f32)n, 0.0f, 80.0f);

            if (IsSecondHit(pObj)) {
                pTarget[0] = (u8)(255.0f * t);
                pTarget[1] = (u8)(255.0f * t);
                pTarget[2] = (u8)(255.0f * t);
                pTarget[3] = lbl_804C4D6B;
            } else {
                f32 f = 1.0f - t;
                pTarget[8] = lbl_804C4D6C;
                pTarget[9] = lbl_804C4D6D;
                pTarget[10] = lbl_804C4D6E;
                pTarget[11] = (u8)(255.0f * f);
            }
        }

        u8 sel = !IsEndRound(pObj);
        if (n == 0x3C) {
            fn_801F5014(lbl_804BF958->unk6C, 2, 0.0f, 0.0f, lbl_804C4D60[sel][pObj->unk38],
                        1);
        }
        if (n >= 0x3C) {
            if (fn_801F4FA8(lbl_804BF958->unk6C, lbl_804C4D60[sel][pObj->unk38]) != 0) {
                pObj->unk19 = 2;
            }
        }
        if (n == 0x122) {
            fn_802EC938(lbl_804BF958->unkA4, 0);
        }
        break;
    }

    case 2: {
        if (n == 0) {
            fn_802EBEC0(lbl_804BF958->unkA0, 9);
        } else if (IsFadeDone(lbl_804BF958->unkA0)) {
            pObj->unk19 = 3;
        }
        break;
    }

    case 3:
        if (n >= 0x5A) {
            u8 color[4];
            color[0] = lbl_804C4DD4;
            color[1] = lbl_804C4DD5;
            color[2] = lbl_804C4DD6;
            color[3] = lbl_804C4DD7;
            fn_801F5634(lbl_804BF958->unk6C, 7, 0, color);
            pObj->unk19 = 4;
        }
        break;

    case 4:
        if (n == 0) {
            fn_802CC160((Unk802CC160*)pObj);
            fn_802EBEC0(lbl_804BF958->unkA0, 0xA);
        }
        if (n == 0) {
            fn_801EE840(lbl_804BF958);
        }
        break;
    }
}

extern "C" void fn_802EC938(void* pObj, u32 value);
extern "C" void fn_802EBEC0(void* pObj, u32 arg);
extern "C" void fn_802ED628(void* pObj, u32 value);
extern "C" void fn_802ECB84(void* pObj, u32 value);
extern "C" int fn_80306F8C(void* pObj);

extern void* spCurrent__13RPGrpRenderer;
extern "C" const u8 lbl_804C4D6B;
extern "C" const u8 lbl_804C4D6C;
extern "C" const u8 lbl_804C4D6D;
extern "C" const u8 lbl_804C4D6E;
//! @brief Appends one judge result to the message
static inline void SetResult(Unk80306A48_Msg& rMsg, int i, s32 value) {
    rMsg.unk20 = i;
    rMsg.unk14[i] = value;
}

//! @brief The four colour bytes of a screen effect
struct BoxColor {
    u8 r, g, b, a;
};

static inline void SetColor(BoxColor* pDst, const BoxColor& rColor) {
    pDst->r = rColor.r;
    pDst->g = rColor.g;
    pDst->b = rColor.b;
    pDst->a = rColor.a;
}

//! @brief Writes the fading screen colour, white or the flash of the second boxer
static inline void FadeColor(u8* pTarget, f32 t, bool second) {
    if (second) {
        BoxColor color;
        color.a = lbl_804C4D6B;
        color.r = (u8)(255.0f * t);
        color.g = (u8)(255.0f * t);
        color.b = (u8)(255.0f * t);
        SetColor((BoxColor*)pTarget, color);
    } else {
        BoxColor color;
        color.r = lbl_804C4D6C;
        color.g = lbl_804C4D6D;
        color.b = lbl_804C4D6E;
        color.a = (u8)(255.0f * (1.0f - t));
        SetColor((BoxColor*)(pTarget + 8), color);
    }
}

// TODO(fork): 95.7% fake-only: every instruction matches except the two 4-byte
// colour objects retail's FadeColor leaves in the frame and fills a second time
// (8 bytes, which pushes every local here down by 8). MWCC 3.0a5.2 deletes those
// stores for every spelling tried: struct member, array, pointer and reference
// argument, by value, returned by value, static instead of inline, and the body
// written out at the call site. Only a copy of one colour type aliased as another
// keeps them, and that pointless cast is refused.
extern "C" void fn_802CD15C(Unk802CF438* pObj) {
    s32 n = (s32)pObj->sub.mTimer;

    switch (pObj->sub.mState) {
    case 0:
        if (n == 0) {
            fn_802EBEC0(lbl_804BF958->unkA0, 7);
            lbl_804BF958->unkA4->unk70 = 2;
            fn_802CC374((Unk802CC374*)pObj);
        } else if (IsFadeDone(lbl_804BF958->unkA0)) {
            Unk80306A48_Msg msg;
            fn_80306A48(&msg);
            msg.unk0 = 2;
            msg.unk4 = 0;
            Send(msg);
            pObj->sub.mNextState = 1;
        }
        if (n == 8) {
            fn_802EC938(lbl_804BF958->unkA4, 9);
        }
        break;

    case 1:
        if (n != 0 && fn_80306F8C(lbl_804BF990) != 1 && fn_80306F8C(lbl_804BF990) == 2) {
            Unk80306A48_Msg msg;
            fn_80306A48(&msg);
            for (int i = 0; i < 3; i++) {
                SetResult(msg, i, pObj->unk3C[i]);
            }
            msg.unk0 = 2;
            msg.unk4 = 1;
            Send(msg);
            pObj->sub.mNextState = 2;
        }
        break;

    case 2:
        switch (fn_80306F8C(lbl_804BF990)) {
        case 4:
            if (pObj->sub.mUnk18 == 0) {
                pObj->sub.mUnk18 = 1;
                fn_802ED628(lbl_804BF958->unkA4, 2);
            }
            break;
        case 5:
            if (pObj->sub.mUnk18 == 1) {
                pObj->sub.mUnk18 = 2;
                fn_802ED628(lbl_804BF958->unkA4, 2);
                if (pObj->unkD4 == 1) {
                    fn_802ECB84(lbl_804BF958->unkA4, 3);
                }
            }
            break;
        case 6:
            if (pObj->sub.mUnk18 == 2) {
                pObj->sub.mUnk18 = 3;
                fn_802ED628(lbl_804BF958->unkA4, 2);
                if (pObj->unkD4 == 2) {
                    fn_802ECB84(lbl_804BF958->unkA4, 3);
                }
            }
            break;
        case 8:
            if (pObj->sub.mUnk18 == 3) {
                pObj->sub.mNextState = 3;
            }
            break;
        case 9:
            if (pObj->sub.mUnk18 != 5) {
                pObj->sub.mUnk18 = 5;
            }
            break;
        case 0:
            if (pObj->sub.mUnk18 == 5) {
                pObj->sub.mNextState = 4;
            }
            break;
        }
        break;

    case 3:
        if (n == 4) {
            fn_802ED628(lbl_804BF958->unkA4, 2);
        }
        if (n >= 120) {
            Unk80306A48_Msg msg;
            fn_80306A48(&msg);
            msg.unk0 = 2;
            msg.unk4 = 2;
            Send(msg);
            pObj->sub.mNextState = 4;
        }
        break;

    case 4:
        if (pObj->unk38 == 3) {
            pObj->main.mNextState = 9;
        } else {
            s32 kind = pObj->unk38;
            f32 t = Ratio((f32)n, 0.0f, 80.0f);

            u8* pTarget = *(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x84);
            pTarget = *(u8**)(pTarget + 0x18);

            BOOL second = (kind == 2 && pObj->type != 1) || kind == 3;

            FadeColor(pTarget, t, second);

            if (n >= 140) {
                pObj->main.mNextState = 9;
            }
        }
        break;
    }
}

extern "C" const s32 lbl_804C4D58[2];
extern "C" const u8 lbl_804C4DD8;
extern "C" const u8 lbl_804C4DD9;
extern "C" const u8 lbl_804C4DDA;
extern "C" const u8 lbl_804C4DDB;
extern "C" void fn_802CBBF0(void* pObj, u32 arg);
extern "C" void fn_802F57A0(void* pObj, u32 a, f32 b, u32 c, u32 d);
extern "C" void fn_802ED010(void* pObj, u32 a, u32 b);
extern "C" void fn_801F5014(void* pObj, u32 a, f32 b, f32 c, u8 d, u32 e);
extern "C" int fn_801F4FA8(void* pObj, u8 value);
extern "C" void fn_801F4EB0(void* pObj, u32 a, u32 b, u16 c, f32 d, f32 e);
extern "C" void fn_802ED24C(void* pObj, u8 a, u8 b);
extern "C" int fn_801F4E7C(void* pObj, u32 a);
extern "C" void fn_80306FAC(void* pObj, s32 value);
extern "C" void fn_802ECF7C(void* pObj, u32 value);
extern "C" void fn_801F5524(void* pObj, u32 a, u32 b);
extern "C" int fn_801F54B8(void* pObj);
extern "C" void fn_802F6CD8(void* pObj, s32 value);
extern "C" void fn_801F5634(void* pObj, u32 a, u32 b, u8* pColor);
extern "C" int fn_802CC03C(void* pObj);
extern "C" int fn_801F54FC(void* pObj);
extern "C" void fn_80206B30(void* pObj);
extern "C" void fn_80206B24(void* pObj);
extern "C" void fn_802EC8DC(void* pObj);

//! @brief Whether both of the two lowest bits are set
static inline bool IsBothSet(u8 flags) {
    return (flags & 1) && (flags & 2);
}

// TODO(fork): 96.0% fake-only: the two dead colour objects of FadeColor (8 bytes,
// which push every local here down by 8), plus the unkB0 ratio's FPR order (retail
// keeps the difference in f0 and subtracts twice, ours uses f1 and f2).
extern "C" void fn_802CD758(Unk802CF438* pObj) {
    s32 n = (s32)pObj->sub.mTimer;

    switch (pObj->sub.mState) {
    case 0:
        if (n == 0) {
            pObj->unkCD = 0;
            pObj->unkD0 = 0.0f;
            pObj->unkD5 = 0;
            fn_802CBBF0(pObj, 0);
        }
        if (n == 10) {
            fn_802ECB84(lbl_804BF958->unkA4, 7);
        }
        if (n >= 10 && (lbl_804BF958->unkB4->unk33 & lbl_804BF958->unkB4->unk35)) {
            pObj->sub.mNextState = 1;
        }
        lbl_804BF958->unkB0->unk0 |= 1;
        break;

    case 1:
        if (n == 0) {
            fn_802F57A0(lbl_804BF958->unkA8, 0x14, 1.0f, 0, 0);
        }
        if (n == 8) {
            fn_802ED010(lbl_804BF958->unkA4, 5, lbl_804BF958->unkB4->unk33);
        }
        if (n == 8) {
            fn_801F5014(lbl_804BF958->unk6C, 2, 0.0f, 0.0f, 0xD, 0);
        } else if (n > 8) {
            if (fn_801F4FA8(lbl_804BF958->unk6C, 0xD) != 0) {
                pObj->sub.mNextState = 2;
            }
        }
        if (n < 0x26) {
            lbl_804BF958->unkB0->unk0 |= 1;
        }
        break;

    case 2: {
        f32 t = (f32)n / 50.0f;
        pObj->unkD0 = (f32)pObj->unkCD + t;

        if (n == 0) {
            fn_801F4EB0(lbl_804BF958->unk6C, 2, 1, (u16)pObj->unkCD, 0.0f, 0.0f);
        }
        if (n == 2) {
            fn_802ED24C(lbl_804BF958->unkA4, pObj->unkCD, lbl_804BF958->unkB4->unk33);
        }

        if (t >= 1.0f && fn_801F4E7C(lbl_804BF958->unk6C, 1) != 0) {
            if (lbl_804BF958->unkB4->unk33 != 0) {
                pObj->sub.mNextState = 3;
                pObj->unkD0 = 1.0f + (f32)pObj->unkCD;
            } else {
                lbl_804BF958->unkB0->unk0 |= 1;
                if (IsBothSet(lbl_804BF958->unkB4->unk28)) {
                    pObj->sub.mNextState = 4;
                }
            }
        }
        break;
    }

    case 3:
        if (n == 0) {
            if (++pObj->unkCD >= 10) {
                pObj->sub.mNextState = 5;
            }
        } else if (n >= 0) {
            pObj->sub.mNextState = 2;
        }
        break;

    case 4:
        if (n != 2 && n > 0x16) {
            if (IsBothSet(lbl_804BF958->unkB4->unk28)) {
                fn_80306FAC(lbl_804BF990, (s32)pObj->unk2C);
                pObj->main.mNextState = 2;
            }
        }
        lbl_804BF958->unkB0->unk0 |= 1;
        break;

    case 5:
        if (n == 0) {
            u8 flags = lbl_804BF958->unkB4->unk33;
            if ((flags & 1) && (flags & 2)) {
                pObj->unk38 = 3;
            } else if (flags & 2) {
                pObj->unk38 = 1;
            } else {
                pObj->unk38 = 2;
            }
        }
        if (n == 2) {
            fn_802ECF7C(lbl_804BF958->unkA4, 1);
        }
        if (n == 8) {
            fn_802ECB84(lbl_804BF958->unkA4, 4);
        }
        if (n == 0x28) {
            fn_802ED010(lbl_804BF958->unkA4, 4, 3);
        }
        if (n == 0x14) {
            fn_801F5014(lbl_804BF958->unk6C, 2, 0.0f, 0.0f, 0xE, 0);
        } else if (n > 0x14) {
            if (fn_801F4FA8(lbl_804BF958->unk6C, 0xE) != 0) {
                pObj->sub.mNextState = 6;
            }
        }
        break;

    case 6:
        if (n == 0) {
            lbl_804BF958->unkA4->unk70 = 2;
            pObj->unkD5 = 0;
        }

        switch (pObj->sub.mUnk18) {
        case 0: {
            bool ready = false;
            if (pObj->unkD5 == 0) {
                if (n == 0) {
                    fn_801F5524(lbl_804BF958->unk6C, 2, 0);
                } else if (fn_801F54B8(lbl_804BF958->unk6C) != 0) {
                    ready = true;
                }
            } else {
                ready = true;
            }

            if (ready) {
                fn_802F6CD8(lbl_804BF958->unkB0, lbl_804C4D58[pObj->unkD5]);
                fn_802EBEC0(lbl_804BF958->unkA0, 0xB);
                if (pObj->unkD5 == 0) {
                    pObj->sub.mUnk18 = 2;
                } else {
                    pObj->sub.mUnk18 = 1;
                }
            }
            break;
        }

        case 1: {
            Unk804BF958_B0* pB0 = lbl_804BF958->unkB0;
            f32 span = pB0->unkC;
            f32 t = ((f32)pB0->unk10 - pB0->unk8) / span;

            if (lbl_804C4D58[pObj->unkD5] == 1) {
                if (t <= 135.0f) {
                    pObj->sub.mNextState = 8;
                }
            } else if (t <= 8.0f) {
                pObj->unkD5++;

                u8 color[4];
                color[0] = lbl_804C4DD8;
                color[1] = lbl_804C4DD9;
                color[2] = lbl_804C4DDA;
                color[3] = lbl_804C4DDB;
                fn_801F5634(lbl_804BF958->unk6C, 7, 0, color);
                pObj->sub.mUnk18 = 0;
            }

            if (fn_802CC03C(pObj) != 0) {
                pObj->sub.mNextState = 8;
            }
            pObj->unkD6++;
            break;
        }

        case 2:
            if (pObj->unkD5 == 0 && fn_801F54FC(lbl_804BF958->unk6C) != 0) {
                fn_80206B30(lbl_804BF958->unk88);
                fn_802EC938(lbl_804BF958->unkA4, 2);
                pObj->unkD6 = 0;
                pObj->sub.mUnk18 = 1;
            }
            break;
        }
        break;

    case 8:
        if (n == 0) {
            fn_80206B24(lbl_804BF958->unk88);
            fn_802EC910(lbl_804BF958->unkA4, 0x8C);
            fn_802EC8DC(lbl_804BF958->unkA4);
        }

        {
            f32 t = Ratio((f32)n, 0.0f, 80.0f);

            u8* pTarget = *(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x84);
            pTarget = *(u8**)(pTarget + 0x18);

            bool second = IsSecondHit((const Unk802CCD48*)pObj);

            FadeColor(pTarget, t, second);
        }

        if (n >= 140) {
            lbl_804BF958->unkB0->unk20 = 0;
            pObj->main.mNextState = 9;
        } else {
            lbl_804BF958->unkB0->unk0 |= 2;
        }
        break;
    }
}

//! @brief Object updated by fn_802CDFC0
struct Unk802CDFC0 {
    s32 unk0;       // at 0x0
    u8 pad4[1];     // at 0x4
    u8 unk5;        // at 0x5
    u8 pad6[2];     // at 0x6
    f32 unk8;       // at 0x8
    u8 padC[0xC];   // at 0xC
    u8 unk18;       // at 0x18
    u8 unk19;       // at 0x19
    u8 pad1A[2];    // at 0x1A
    f32 unk1C;      // at 0x1C
    u8 pad20[4];    // at 0x20
    s32 unk24;      // at 0x24
    u8 pad28[4];    // at 0x28
    f32 unk2C;      // at 0x2C
    u8 pad30[0xB4]; // at 0x30
    u8 unkE4;       // at 0xE4
};

extern "C" void fn_802CBE54(Unk802CDFC0* pObj, u32 a, u8 b, u32 c);
extern "C" void fn_80306FAC(void* pObj, s32 value);

//! @brief Whether player `i` takes part this round
static inline bool IsPlayerActive(Unk804BF958_B4* p, u8 i) {
    return (p->unk39 & (1 << i)) || (p->unk4 == 7 && (p->unk38 & (1 << i)));
}

extern "C" void fn_802CDFC0(Unk802CDFC0* pObj) {
    f32 t = lbl_804BDC30;
    pObj->unk2C -= t;
    s32 n = (s32)pObj->unk1C;
    s32 i;

    switch (pObj->unk18) {
    case 0:
        if (lbl_804BF958->unkB4->unk4 == 1) {
            if ((u32)lbl_804BF958->unkB4->unk14 == 0) {
                pObj->unkE4 = (lbl_804BF958->unkB4->unk29 & 1) ^ 1;
                fn_802CBE54(pObj, 1, (u8)(1 - pObj->unkE4), 1);
            } else if (lbl_804BF958->unkB4->unk24 >= 0.5f) {
                if (pObj->unk24 == 0) {
                    pObj->unk24 = 1;
                }
            }
        } else if (lbl_804BF958->unkB4->unk4 == 2) {
            fn_802CBE54(pObj, 1, (u8)(1 - pObj->unkE4), 0);
            pObj->unk19 = 1;
        } else if (lbl_804BF958->unkB4->unk4 == 7) {
            for (i = 0; i < 2; i++) {
                if (IsPlayerActive(lbl_804BF958->unkB4, i)) {
                    fn_802CBE54(pObj, 1, (u8)i, 1);
                }
            }
            pObj->unk19 = 2;
        } else if (lbl_804BF958->unkB4->unk33 != 0) {
            pObj->unk5 = 6;
        }
        break;

    case 1:
        if (n == 0) {
            fn_802CBE54(pObj, 0, pObj->unkE4, 1);
            fn_802CBE54(pObj, 1, (u8)(1 - pObj->unkE4), 1);
        } else if (lbl_804BF958->unkB4->unk4 != 2) {
            fn_802CBE54(pObj, 0, pObj->unkE4, 0);
            fn_802CBE54(pObj, 1, (u8)(1 - pObj->unkE4), 0);
            pObj->unk19 = 0;
        }
        break;

    case 2:
        if (lbl_804BF958->unkB4->unk4 != 7) {
            for (i = 0; i < 2; i++) {
                if (IsPlayerActive(lbl_804BF958->unkB4, i)) {
                    fn_802CBE54(pObj, 1, (u8)i, 0);
                }
            }
            pObj->unk19 = 0;
        }
        break;
    }

    if ((u32)pObj->unk8 == 0) {
        fn_802CBBF0(pObj, 1);
    }
    fn_80306FAC(lbl_804BF990, (s32)pObj->unk2C);
}

//! @brief Object tested by fn_802CF2A0
struct Unk802CF2A0 {
    s32 unk0; // at 0x0
};

//! @brief Renderer reached through RPGrpRenderer::spCurrent
struct Unk802CF2A0_Renderer {
    u8 pad00[0x24]; // at 0x0
    u8* unk24;      // at 0x24
};

extern "C" s32 lbl_804BDC0C;
extern "C" u8 lbl_804BF615;
extern "C" void fn_801AF40C();

// TODO(fork): 95.9% register: register allocation
extern "C" void fn_802CF2A0(Unk802CF2A0* pObj) {
    if (lbl_804BDC0C != 5) {
        return;
    }
    switch (lbl_804BF615) {
    case 7:

    switch (pObj->unk0) {
    case 1:
        if (*(u16*)(((Unk802CF2A0_Renderer*)spCurrent__13RPGrpRenderer)->unk24 + 4) & 1) {
            EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR, EGG::DrawGX::ZMODE_ALWAYS);

            nw4r::math::VEC3 points[2];
            points[1].z = 0.0f;
            points[0].z = 0.0f;
            points[1].x = 0.0f;
            points[0].x = 0.0f;
            points[0].y = EGG::Screen::GetSizeYMax() / 2;
            points[1].y = -EGG::Screen::GetSizeYMax() / 2;

            GXColor color = EGG::DrawGX::BLACK;
            EGG::DrawGX::DrawLine(points, 2, color, 8);
        }
        break;

    case 5:
    case 7:
        break;
    }

    fn_801AF40C();
    lbl_804BF990->v2C();
    break;
    }
}

//! @brief Object updated by fn_802CE3A8
struct Unk802CE3A8 {
    s32 unk0;      // at 0x0
    u8 pad4[1];    // at 0x4
    u8 unk5;       // at 0x5
    u8 pad6[0x12]; // at 0x6
    u8 unk18;      // at 0x18
    u8 unk19;      // at 0x19
    u8 pad1A[2];   // at 0x1A
    f32 unk1C;     // at 0x1C
    u8 pad20[4];   // at 0x20
    s32 unk24;     // at 0x24
};

extern "C" s32 fn_80306F98(void* pObj);
extern "C" int fn_802F5AB0(void* pObj);
extern "C" int fn_801EE52C(void* pObj, s8 value);
extern "C" void fn_802EC8E8(void* pObj, u32 value);
extern "C" void fn_802EC938(void* pObj, u32 value);
extern "C" void fn_802ECF7C(void* pObj, u32 value);
extern "C" void fn_802ED010(void* pObj, u32 a, u32 b);

//! @brief Whether the sound played by `pSound` has finished
static inline int IsFinished(Unk804BF958* pGame, void* pSound) {
    return fn_801EE52C(pGame, (s8)fn_802F5AB0(pSound));
}

//! @brief Whether there is a second player whose sound has finished
static inline int IsSecondFinished(const Unk802CE3A8* pObj) {
    int result = 0;
    if (pObj->unk0 == 1 && IsFinished(lbl_804BF958, lbl_804BF958->unk9C->unk418->unkB4) != 0) {
        result = 1;
    }
    return result;
}

//! @brief Whether either player's sound has finished
static inline int IsAnyFinished(const Unk802CE3A8* pObj) {
    int result = 1;
    if (IsFinished(lbl_804BF958, lbl_804BF958->unk9C->unk414->unkB4) == 0 && !IsSecondFinished(pObj)) {
        result = 0;
    }
    return result;
}

// fabricated: the table values select by an enum type (integers compile branchless)
enum SoundId { SOUND_ID_MAX = 0x100 };

// TODO(fork): 99.6% registers: the saved registers of the message copy and of
// IsAnyFinished are numbered differently.
extern "C" void fn_802CE3A8(Unk802CE3A8* pObj) {
    switch (pObj->unk18) {
    case 0: {
        s32 n = (s32)pObj->unk1C;
        int sent = 0;
        int a;

        if (n == 0 || fn_80306F98(lbl_804BF990) == 0) {
            s32 tbl[6];
            int cond = !(lbl_804BF958->unk9C->unk414->unk1E & 0x40);

            tbl[0] = cond ? (SoundId)5 : (SoundId)0x11;
            tbl[1] = cond ? (SoundId)0 : (SoundId)0xC;
            tbl[2] = cond ? (SoundId)1 : (SoundId)0xD;
            tbl[3] = cond ? (SoundId)2 : (SoundId)0xE;
            tbl[4] = cond ? (SoundId)3 : (SoundId)0xF;
            tbl[5] = cond ? (SoundId)4 : (SoundId)0x10;

            if (pObj->unk24 >= 6) {
                pObj->unk19 = 1;
            } else {
                Unk80306A48_Msg msg;
                fn_80306A48(&msg);
                u8 sound = tbl[pObj->unk24];
                msg.unk0 = 4;
                msg.unk8 = 0x258;
                msg.unk4 = sound;
                a = 2;
                if (pObj->unk0 == 1) {
                    a = 1;
                }
                msg.unk44 = a;
                Send(msg);
                pObj->unk24++;
            }
        } else if (IsAnyFinished(pObj)) {
            s32 tbl[6];
            int cond = !(lbl_804BF958->unk9C->unk414->unk1E & 0x40);

            tbl[0] = cond ? 0xB : 0x17;
            tbl[1] = cond ? 6 : 0x12;
            tbl[2] = cond ? 7 : 0x13;
            tbl[3] = cond ? 8 : 0x14;
            tbl[4] = cond ? 9 : 0x15;
            tbl[5] = cond ? 0xA : 0x16;

            Unk80306A48_Msg msg;
            fn_80306A48(&msg);
            s32 idx = pObj->unk24 - 1;
            u8 sound = tbl[idx];
            msg.unk0 = 4;
            msg.unk4 = sound;
            a = 2;
            if (pObj->unk0 == 1) {
                a = 1;
            }
            msg.unk44 = a;
            Send(msg);
            pObj->unk19 = 1;
            fn_802EC8E8(lbl_804BF958->unkA4, 0x3C);
            sent = 1;
        }

        if (sent == 0) {
            if (n == 0x4B) {
                fn_802EC938(lbl_804BF958->unkA4, 6);
            }
            if (n == 0xDFC) {
                fn_802EC8E8(lbl_804BF958->unkA4, 0x3C);
            }
        }
        break;
    }

    case 1: {
        s32 n = (s32)pObj->unk1C;
        if (n > 0x50) {
            pObj->unk19 = 2;
            fn_802ECF7C(lbl_804BF958->unkA4, 0);
        }
        break;
    }

    case 2: {
        s32 n = (s32)pObj->unk1C;
        if (n == 0x1E) {
            fn_801F5014(lbl_804BF958->unk6C, 2, 0.0f, 0.0f, 0xC, 0);
        }
        if (n == 0x34) {
            fn_802ED010(lbl_804BF958->unkA4, 3, 0xF);
        }
        if ((u32)pObj->unk1C >= 0x78) {
            pObj->unk5 = 4;
        }
        break;
    }
    }
}

extern "C" const s32 lbl_8038FB64[];
extern "C" const u8 lbl_804C4DE4;
extern "C" const u8 lbl_804C4DE5;
extern "C" const u8 lbl_804C4DE6;
extern "C" const u8 lbl_804C4DE7;
extern "C" const u8 lbl_804C4DE8;
extern "C" const u8 lbl_804C4DE9;
extern "C" const u8 lbl_804C4DEA;
extern "C" const u8 lbl_804C4DEB;
extern "C" void fn_802CAD10(void* pObj);
extern "C" void fn_802F59CC(void* pObj);
extern "C" s32 fn_803049EC(void* pObj, u8 value);
extern "C" void fn_801F5298(void* pObj, u32 a, u32 b, u32 c);
extern "C" s16 fn_803049DC(void* pObj, u8 value);
extern "C" void fn_801FCD88(void* pObj, s16 value);
extern "C" void fn_801FCDA4(void* pObj);
extern "C" int fn_801FCD90(void* pObj);
extern "C" void fn_801F5248(void* pObj);
extern "C" void fn_801F4FDC(void* pObj, u32 value);
extern "C" void fn_802E82A4(void* pObj);
extern "C" void fn_802E810C(void* pObj);
extern "C" void fn_802E809C(void* pObj);
extern "C" void fn_802E8098(void* pObj);
extern "C" void fn_802E8018(void* pObj);
extern "C" void fn_802E7F98(void* pObj);

//! @brief Sets the two result ids of the round
static inline void SetIds(Unk80306A48_Msg& rMsg, s32 first, s32 second) {
    rMsg.unk30 = first;
    rMsg.unk34 = second;
}

//! @brief Sets the two round counts
static inline void SetCounts(Unk80306A48_Msg& rMsg, s32 first, s32 second) {
    rMsg.unk38 = first;
    rMsg.unk3C = second;
}

//! @brief Whether the round ended by a knockout
static inline bool IsKnockout(const Unk802CF438* pObj) {
    bool result = false;
    if (pObj->unkCC == 0 && (pObj->main.mPrevState == 1 || pObj->main.mState == 1)) {
        if ((pObj->type == 0 && fn_80304A3C(lbl_804BF958->unk9C->unk438, 0) == 0.0f) ||
            (pObj->type == 1 && fn_80304A3C(lbl_804BF958->unk9C->unk438, 0) == 0.0f &&
             fn_80304A3C(lbl_804BF958->unk9C->unk438, 1) == 0.0f)) {
            result = true;
        }
    }
    return result;
}

// TODO(fork): 97.70% registers: n and p434 take r31/r30 where retail keeps them in
// r29/r28, because the case 0 values (count, second) hold retail's r30/r31, so the whole
// colouring sits two registers high and about 85 instructions are pure renames. State 5
// also stores the health through a displacement of pObj where retail keeps &pObj->health
// in a register and stores at 0x0 and 0x30 off it.
extern "C" void fn_802CE89C(Unk802CF438* pObj) {
    s32 n = (s32)pObj->main.mTimer;
    void* p434 = lbl_804BF958->unk9C->unk434;
    u8 color[4];

    switch (pObj->main.mState) {
    case 0:
        if (n == 0) {
            fn_802CAD10(lbl_804BF958);
            fn_802F59CC(lbl_804BF958->unkA8);
            lbl_804BF958->unkA4->unk70 = 2;

            u8 first = lbl_804BF958->unk9C->unk414->unkB8->unk28;
            u8 second = lbl_804BF958->unk9C->unk418->unkB8->unk28;

            Unk80306A48_Msg msg;
            fn_80306A48(&msg);
            msg.unk4 = 2;
            msg.unk0 = 1;
            SetIds(msg, lbl_804BF958->unk9C->unk438->unk18[first].unk0,
                   lbl_804BF958->unk9C->unk438->unk18[second].unk0);
            SetCounts(msg, fn_803049EC(lbl_804BF958->unk9C->unk438, first),
                      fn_803049EC(lbl_804BF958->unk9C->unk438, second));

            s32 count = 2;
            if (pObj->type == 1) {
                count = 1;
            }
            msg.unk44 = count;
            Send(msg);

            if (pObj->type == 7) {
                pObj->main.mNextState = 2;
            } else {
                if (pObj->unkCC == 0) {
                    fn_802EBEC0(lbl_804BF958->unkA0, 1);
                }
                fn_801F5298(lbl_804BF958->unk6C, 2, 3, 4);
                fn_801F5014(lbl_804BF958->unk6C, 2, 0.0f, 0.0f, 3, 0);
                if (fn_803049DC(lbl_804BF958->unk9C->unk438, second) != -1) {
                    fn_801FCD88(lbl_804BF958->unk78,
                                fn_803049DC(lbl_804BF958->unk9C->unk438, second));
                }
                fn_801FCDA4(lbl_804BF958->unk78);
            }
        } else if (fn_801FCD90(lbl_804BF958->unk78) != 0) {
            fn_801F5248(lbl_804BF958->unk6C);
            fn_801F4FDC(lbl_804BF958->unk6C, 3);
            pObj->main.mNextState = 1;
        }

        if (n == 0x14) {
            fn_802EC938(lbl_804BF958->unkA4, 7);
        }
        fn_802E82A4(p434);
        break;

    case 1:
        if (n == 0) {
            pObj->unk2C = pObj->GetDuration();
            fn_802F59CC(lbl_804BF958->unkA8);
            fn_802EBEC0(lbl_804BF958->unkA0, 2);
            lbl_804BF958->unkA4->unk70 = 1;
        }
        if (n == 0) {
            fn_802EC938(lbl_804BF958->unkA4, 8);
        }
        if (n == 0x50) {
            fn_801F4EB0(lbl_804BF958->unk6C, 2, 0, pObj->unkCC, 0.0f, 0.0f);
        }
        if (n == 0x82) {
            fn_802ED010(lbl_804BF958->unkA4, lbl_8038FB64[pObj->unkCC], 0xF);
        }
        fn_802E810C(p434);

        if (n == 0x140) {
            pObj->main.mNextState = 2;
            if (!IsKnockout(pObj)) {
                fn_802ECF7C(lbl_804BF958->unkA4, 0);
            }

            color[0] = lbl_804C4DE4;
            color[1] = lbl_804C4DE5;
            color[2] = lbl_804C4DE6;
            color[3] = lbl_804C4DE7;
            fn_801F5634(lbl_804BF958->unk6C, 7, 0, color);
        }
        lbl_804BF958->unkB0->unk0 |= 1;
        break;

    case 2:
        if (n == 0) {
            pObj->unkCD = -1;
            pObj->unkD0 = -1.0f;
            fn_802F59CC(lbl_804BF958->unkA8);
            fn_802EBEC0(lbl_804BF958->unkA0, 4);
            lbl_804BF958->unkA4->unk70 = 0;
        }
        if (!IsKnockout(pObj)) {
            if (n == 0x1E) {
                fn_801F5014(lbl_804BF958->unk6C, 2, 0.0f, 0.0f, 0xC, 0);
            }
            if (n == 0x34) {
                fn_802ED010(lbl_804BF958->unkA4, 3, 0xF);
            }
        }
        if (n >= 0x50) {
            if (IsKnockout(pObj)) {
                pObj->main.mNextState = 3;
            } else {
                pObj->main.mNextState = 4;
            }
        }
        fn_802E809C(p434);
        fn_80306FAC(lbl_804BF990, (s32)pObj->unk2C);
        lbl_804BF958->unkB0->unk0 |= 1;
        break;

    case 3: {
        Unk804BF958_B4* pFlags = lbl_804BF958->unkB4;
        if (!(pFlags->unk44 & 0x40)) {
            pFlags->unk44 |= 0x80;
        }
        pFlags->unk44 |= 0x20;
        fn_802CE3A8((Unk802CE3A8*)pObj);
        fn_802E809C(p434);
        lbl_804BF958->unkB0->unk0 |= 1;
        break;
    }

    case 4: {
        if (n == 0) {
            fn_802EBEC0(lbl_804BF958->unkA0, 0);
        }
        fn_802CDFC0((Unk802CDFC0*)pObj);
        fn_802E809C(p434);

        bool running = true;
        lbl_804BF958->unkB0->unk0 |= 1;
        if (pObj->unk2C <= 0.0f) {
            pObj->unk2C = 0.0f;
            if (lbl_804BF958->unkB4->unk44 & 8) {
                pObj->main.mNextState = 5;
                running = false;
            }
        }
        if (running) {
            Unk804BF958_B4* pFlags = lbl_804BF958->unkB4;
            if (!(pFlags->unk44 & 2)) {
                pFlags->unk44 |= 4;
            }
            pFlags->unk44 |= 1;
        }
        break;
    }

    case 5:
        if (n == 0) {
            pObj->health.first[pObj->unkCC] = lbl_804BF958->unk9C->unk414->unkD8->unk10;
            pObj->health.second[pObj->unkCC] = lbl_804BF958->unk9C->unk418->unkD8->unk10;
        }
        if (n == 10) {
            fn_802ECF7C(lbl_804BF958->unkA4, 0);
        }
        if (n == 10) {
            void* pA4 = lbl_804BF958->unkA4;
            u32 sound = 5;
            if (pObj->unkCC == 2) {
                sound = 6;
            }
            fn_802ECB84(pA4, sound);
        }
        if (n == 0x3C) {
            fn_802CBBF0(pObj, 0);
        }
        if (n >= 0x78) {
            if (++pObj->unkCC >= 3) {
                pObj->unkCC = 2;
                pObj->main.mNextState = 8;
            } else {
                pObj->main.mNextState = 7;
            }

            color[0] = lbl_804C4DE8;
            color[1] = lbl_804C4DE9;
            color[2] = lbl_804C4DEA;
            color[3] = lbl_804C4DEB;
            fn_801F5634(lbl_804BF958->unk6C, 7, 0, color);
        }
        fn_802E8098(p434);
        break;

    case 6:
        fn_802CD758(pObj);
        fn_80306FAC(lbl_804BF990, (s32)pObj->unk2C);
        break;

    case 7:
        if (n == 0) {
            fn_802CAD10(lbl_804BF958);
        }
        pObj->main.mNextState = 1;
        fn_802E8018(p434);
        break;

    case 8:
        fn_802CD15C(pObj);
        fn_802E7F98(p434);
        break;

    case 9:
        fn_802CCD48((Unk802CCD48*)pObj);
        break;
    }

    pObj->unk30 = pObj->unk2C / pObj->GetDuration();
}

extern "C" void fn_802CF438(Unk802CF438* pObj) {
    pObj->main.Calc(1.0f);

    if ((int)pObj->main.mTimer == 0) {
        pObj->sub.Reset();
    }

    pObj->sub.Calc(1.0f);

    switch (pObj->type) {
    case 0:
    case 1:
    case 7:
        fn_802CE89C(pObj);
        break;

    case 2:
    case 3:
    case 4: {
        void* p434 = lbl_804BF958->unk9C->unk434;

        switch (pObj->main.mState) {
        case 0:
            fn_802CCA20(reinterpret_cast<Unk802CCA20*>(pObj));
            fn_802E7B94(p434);
            break;
        case 1:
            fn_802CC8A8(reinterpret_cast<Unk802CC8A8*>(pObj));
            break;
        case 2:
            fn_802CC4F8(reinterpret_cast<Unk802CC4F8*>(pObj));
            break;
        }

        pObj->unk30 = pObj->unk2C / pObj->GetDuration();
        break;
    }

    case 5:
        if ((int)pObj->main.mTimer == 1) {
            switch (lbl_804BF958->unk44) {
            case 0:
            case 1:
                pObj->type = lbl_8038FB58[lbl_804BF958->unk48];
                break;
            case 2:
                if (fn_801F9410(lbl_804BF740) == 1) {
                    pObj->type = 0;
                } else {
                    pObj->type = 1;
                }
                break;
            }

            reinterpret_cast<Unk804BF958Scene*>(lbl_804BF958)->v64();
        }
        break;
    }
}

/**
 * @brief Initializes the effect object and its renderer colors
 */
extern "C" void fn_802CF718(RPBoxMainGameObjAC* pObj) {
    RPGrpView* pView = RPGrpRenderer::GetCurrent()->GetView(28);
    RPGrpView::ScreenEffect* pScreenEffect = pView->GetScreenEffect();

    GXColor black = {0, 0, 0, 0};
    pScreenEffect->SetColorMultiply(EGG::DrawGX::WHITE);
    pScreenEffect->SetColorBlend(black);

    fn_802CC428((Unk802CC428*)pObj);

    u32 none = 0;
    f32 zero = 0.0f;

    pObj->m7 = 0xFF;
    pObj->m6 = 0xFF;
    pObj->mC = zero;
    pObj->m8 = zero;
    pObj->m10 = none;
    pObj->m5 = none;
    pObj->m4 = none;
    pObj->m1B = 0xFF;
    pObj->m1A = 0xFF;
    pObj->m20 = zero;
    pObj->m1C = zero;
    pObj->m24 = none;
    pObj->m19 = none;
    pObj->m18 = none;
    pObj->mE8 = none;

    lbl_804BF990->v28();

    lbl_804BF958->unkA4->unk70 = 2;
}

