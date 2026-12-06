#include <Pack/types_pack.h>
#include <nw4r/math.h>
#include <revolution/MTX/mtx.h>
#include <revolution/MTX/vec.h>

// Extern Functions
extern "C" void fn_801BA284(void* pObj, void* pIn, f32 a, f32 b, f32 c);
extern "C" void fn_802E4538(void* pObj, u16 value);

// Extern Data
struct Unk804BF958 {
    u8 pad00[0xFC]; // at 0x00
    u32 unkFC;      // at 0xFC
};
extern "C" Unk804BF958* lbl_804BF958;

/**
 * @brief Does nothing
 */
extern "C" void fn_802D6190() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802D72A8() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802D8FF8() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802D984C() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802DA27C() {}

/**
 * @brief Forwards an object to fn_801BA284
 */
struct Unk802D8840 {
    u8 pad00[0x140]; // at 0x00
    void* unk140;    // at 0x140
};
extern "C" void fn_802D8840(Unk802D8840* pObj, void* pIn, f32 a, f32 b, f32 c) {
    fn_801BA284(pObj->unk140, pIn, a, b, c);
}

/**
 * @brief Returns the float at 0x138
 */
struct Unk802D97B0 {
    u8 pad00[0x138]; // at 0x00
    f32 unk138;     // at 0x138
};
extern "C" f32 fn_802D97B0(Unk802D97B0* pObj) {
    return pObj->unk138;
}

/**
 * @brief Forwards an object to fn_802E4538
 */
struct Unk802DA280 {
    u8 pad00[0xB8]; // at 0x00
    void* unkB8;    // at 0xB8
};
extern "C" void fn_802DA280(Unk802DA280* pObj, u16 value) {
    fn_802E4538(pObj->unkB8, value);
}

/**
 * @brief Clears the value at 0x138
 */
struct Unk802D8C18 {
    u8 pad00[0x138]; // at 0x00
    u32 unk138;     // at 0x138
};
extern "C" void fn_802D8C18(Unk802D8C18* pObj) {
    pObj->unk138 = 0;
}

/**
 * @brief Tests whether bit 8 of the flags at 0x1E is clear
 */
struct Unk802D97B8 {
    u8 pad00[0x1E]; // at 0x00
    u16 unk1E;      // at 0x1E
};
extern "C" bool fn_802D97B8(Unk802D97B8* pObj) {
    return !(pObj->unk1E & 0x100);
}

/**
 * @brief Tests whether the global's field at 0xFC is one
 */
extern "C" bool fn_802D9818() {
    return lbl_804BF958->unkFC == 1;
}

/**
 * @brief Adds a scaled value to a field of a sub-object
 */
struct Unk802D61FCSub {
    f32 unk00;      // at 0x00
    u8 pad04[0x8C]; // at 0x04
    f32 unk90;      // at 0x90
};
struct Unk802D61FC {
    u8 pad00[0x4F4];        // at 0x00
    Unk802D61FCSub* unk4F4; // at 0x4F4
};
extern "C" void fn_802D61FC(Unk802D61FC* pObj, f32 value) {
    Unk802D61FCSub* pSub = pObj->unk4F4;
    pSub->unk90 += value * pSub->unk00;
}

/**
 * @brief Clears flags and a field
 */
struct Unk802D6214 {
    u8 pad00[0x44]; // at 0x00
    u32 unk44;      // at 0x44
    u8 pad48[0x13C - 0x48]; // at 0x48
    u32 unk13C;     // at 0x13C
};
extern "C" void fn_802D6214(Unk802D6214* pObj) {
    pObj->unk13C = 0;
    pObj->unk44 &= ~0xC;
    pObj->unk44 &= ~0x20;
}

/**
 * @brief Sets bits in a pair of fields
 */
struct Unk802D7684 {
    u8 pad00[0x138]; // at 0x00
    u32 unk138;      // at 0x138
    u32 unk13C;      // at 0x13C
};
extern "C" void fn_802D7684(Unk802D7684* pObj, u32 value) {
    pObj->unk138 |= value;
    pObj->unk13C |= value;
}

/**
 * @brief Clears a field and calls a virtual function
 */
struct Unk802D7A94Pad {
    u8 pad00[0x5C]; // at 0x00
};
struct Unk802D7A94Sub : Unk802D7A94Pad {
    virtual void V0();
    virtual void V1();
    virtual void V2();
};
struct Unk802D7A94 {
    u8 pad00[0x138];         // at 0x00
    u32 unk138;             // at 0x138
    u8 pad13C[0x270 - 0x13C]; // at 0x13C
    Unk802D7A94Sub* unk270;  // at 0x270
};
extern "C" void fn_802D7A94(Unk802D7A94* pObj) {
    pObj->unk138 = 0;
    pObj->unk270->V2();
}

/**
 * @brief Sets bits in a pair of fields
 */
struct Unk802D8BFC {
    u8 pad00[0x138]; // at 0x00
    u32 unk138;      // at 0x138
    u32 unk13C;      // at 0x13C
};
extern "C" void fn_802D8BFC(Unk802D8BFC* pObj, u32 value) {
    pObj->unk138 |= value;
    pObj->unk13C |= value;
}

/**
 * @brief Clears flags and a field
 */
struct Unk802D8E0C {
    u8 pad00[0x44]; // at 0x00
    u32 unk44;      // at 0x44
    u8 pad48[0x13C - 0x48]; // at 0x48
    u32 unk13C;     // at 0x13C
};
extern "C" void fn_802D8E0C(Unk802D8E0C* pObj) {
    pObj->unk13C = 0;
    pObj->unk44 &= ~0xC;
    pObj->unk44 &= ~0x20;
}

/**
 * @brief Tests a flag bit when the argument is zero
 */
struct Unk802D7594 {
    u8 pad00[0x44]; // at 0x00
    u32 unk44;      // at 0x44
};
extern "C" bool fn_802D7594(Unk802D7594* pObj, s32 arg) {
    switch (arg) {
    case 0:
        return (pObj->unk44 & 0x4) != 0;
    default:
        return false;
    }
}

/**
 * @brief Tests a flag bit when the argument is zero
 */
struct Unk802D87D4 {
    u8 pad00[0x44]; // at 0x00
    u32 unk44;      // at 0x44
};
extern "C" bool fn_802D87D4(Unk802D87D4* pObj, s32 arg) {
    switch (arg) {
    case 0:
        return (pObj->unk44 & 0x4) != 0;
    default:
        return false;
    }
}

/**
 * @brief Clamps a field and sets a value
 */
struct Unk802D8820 {
    u8 pad00[0x28]; // at 0x00
    u32 unk28;      // at 0x28
    u8 pad2C[0x48 - 0x2C]; // at 0x2C
    f32 unk48;      // at 0x48
    u8 pad4C[0x5C - 0x4C]; // at 0x4C
    s32 unk5C;      // at 0x5C
};
extern "C" void fn_802D8820(Unk802D8820* pObj, s32 value, f32 f) {
    if (value <= pObj->unk5C) {
        pObj->unk5C = value;
    }
    pObj->unk28 = 1;
    pObj->unk48 = f;
}

/**
 * @brief Interpolates between two constants
 */
extern "C" f32 lbl_804BDC30;
extern "C" f32 lbl_804C4E14;
extern "C" f32 lbl_804C4DF0[2];
extern "C" f32 lbl_804C4DF8[2];
extern "C" f32 fn_802D9790() {
    f32 x = lbl_804BDC30;
    return lbl_804C4DF8[0] * (lbl_804C4E14 - x) + lbl_804C4DF0[0] * x;
}

/**
 * @brief Forwards a set of values to fn_802FCE9C
 */
struct Unk802D7A70 {
    u8 pad00[0x18C]; // at 0x00
    f32 unk18C;      // at 0x18C
    f32 unk190;      // at 0x190
    f32 unk194;      // at 0x194
    u8 pad198[0x26C - 0x198]; // at 0x198
    void* unk26C;    // at 0x26C
};
extern "C" void fn_802FCE9C(void* pA, void* pB, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
extern "C" void fn_802D7A70(Unk802D7A70* pObj) {
    fn_802FCE9C(pObj->unk26C, pObj, pObj->unk18C, pObj->unk190, pObj->unk18C, pObj->unk190,
                lbl_804C4E14, pObj->unk194);
}

/**
 * @brief Interpolates between two constants
 */
extern "C" f32 fn_802D976C() {
    f32 x = lbl_804BDC30;
    f32 y = lbl_804C4DF0[1] * x;
    return lbl_804C4DF8[0] * (lbl_804C4E14 - x) + y;
}

/**
 * @brief Resets a state when the id changes or a flag is set
 */
struct Unk802D87F4 {
    u8 pad00[0x28]; // at 0x00
    s32 unk28;      // at 0x28
    u8 pad2C[0x48 - 0x2C]; // at 0x2C
    f32 unk48;      // at 0x48
    u8 pad4C[0x5C - 0x4C]; // at 0x4C
    s32 unk5C;      // at 0x5C
};
extern "C" void fn_802D87F4(Unk802D87F4* pObj, s32 id, s32 force, f32 value) {
    if (pObj->unk5C == id || force != 0) {
        pObj->unk28 = 0;
        pObj->unk5C = 8;
        pObj->unk48 = value;
    }
}

/**
 * @brief Frees the given object when a positive free flag is set
 */
extern "C" void __dl__FPv(void* pBlock);
extern "C" void* fn_802D72AC(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

/**
 * @brief Releases the sub-objects
 */
struct Unk802DA288 {
    u8 pad00[0xB8]; // at 0x00
    void* unkB8;    // at 0xB8
    void* unkBC;    // at 0xBC
};
extern "C" void fn_802E45E0(void* pObj);
extern "C" void fn_802E467C(void* pObj);
extern "C" void fn_802E6A00(void* pObj);
extern "C" void fn_802DA288(Unk802DA288* pObj) {
    fn_802E45E0(pObj->unkB8);
    fn_802E467C(pObj->unkB8);
    fn_802E6A00(pObj->unkBC);
}

/**
 * @brief Tests a flag bit or a condition of the object
 */
struct Unk802D97CC {
    u8 pad00[0x1E]; // at 0x00
    u16 unk1E;      // at 0x1E
};
extern "C" s32 fn_802D98BC(void* pObj, s32 arg);
extern "C" bool fn_802D97CC(Unk802D97CC* pObj) {
    return (pObj->unk1E & 0x10) != 0 || fn_802D98BC(pObj, 0x1D) != 0;
}

/**
 * @brief Copies a matrix and its third column into a vector
 */
struct Unk802D8338Sub {
    u8 pad00[0x11C]; // at 0x00
    Mtx unk11C;     // at 0x11C
};
struct Unk802D8338 {
    Unk802D8338Sub* unk00; // at 0x00
    u8 pad04[0x1AC - 0x04]; // at 0x04
    Vec unk1AC;     // at 0x1AC
    u8 pad1B8[0x23C - 0x1B8]; // at 0x1B8
    Mtx unk23C;     // at 0x23C
};
extern "C" void fn_802D8338(Unk802D8338* pObj) {
    PSMTXCopy(pObj->unk00->unk11C, pObj->unk23C);
    pObj->unk1AC.x = pObj->unk23C[0][2];
    pObj->unk1AC.y = pObj->unk23C[1][2];
    pObj->unk1AC.z = pObj->unk23C[2][2];
}

/**
 * @brief Calls a virtual function and forwards
 */
struct Unk802D8C94Base {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
};
struct Unk802D8C94Pad {
    u8 pad00[0x144]; // at 0x00
};
struct Unk802D8C94Vtbl {
    void* unk00[2];              // at 0x00
    void (*unk08[18])(void*, void*); // at 0x08
};
struct Unk802D8C94 : Unk802D8C94Pad {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17(void* pArg);
};
extern "C" void fn_802D8848(void* pObj, void* pArg);
extern "C" void fn_802D8C94(Unk802D8C94* pObj, void* pArg) {
    pObj->V17(pArg);
    fn_802D8848(pObj, pArg);
}

/**
 * @brief Reads a vector and forwards it with constants
 */
extern "C" f32 lbl_804C4E00[2];
struct Unk802D5EB0 {
    u8 pad00[0x140]; // at 0x00
    void* unk140;    // at 0x140
    u8 pad144[0x4F4 - 0x144]; // at 0x144
    void* unk4F4;    // at 0x4F4
};
extern "C" s32 fn_801C0D90(void* pObj, void* pOut);
extern "C" void fn_802D5EB0(Unk802D5EB0* pObj) {
    f32 vec[2];
    if (fn_801C0D90(pObj->unk4F4, vec) != 0) {
        fn_801BA284(pObj->unk140, vec, lbl_804C4E00[0], lbl_804C4E00[1], lbl_804C4E14);
    }
}

/**
 * @brief Resets and calls two sub-objects
 */
struct Unk802D6194 {
    u8 pad00[0x138]; // at 0x00
    u32 unk138;     // at 0x138
    u8 pad13C[0x4F4 - 0x13C]; // at 0x13C
    void* unk4F4;   // at 0x4F4
    Unk802D7A94Sub* unk4F8[2]; // at 0x4F8
};
extern "C" void fn_801C1084(void* pObj);
extern "C" void fn_802D6194(Unk802D6194* pObj) {
    pObj->unk138 = 0;
    fn_801C1084(pObj->unk4F4);
    for (int i = 0; i < 2; i++) {
        pObj->unk4F8[i]->V2();
    }
}

/**
 * @brief Runs scene logic for the current mode
 */
extern "C" s32 lbl_804BDC0C;
extern "C" u8 lbl_804BF615;
struct Unk802D9850 {
    u8 pad00[0x0C]; // at 0x00
    u16 unk0C;      // at 0x0C
    u8 pad0E[0xB8 - 0x0E]; // at 0x0E
    void* unkB8;    // at 0xB8
    void* unkBC;    // at 0xBC
};
extern "C" void fn_802E43EC(void* pObj);
extern "C" void fn_802E5B24(void* pObj, u8 value);
extern "C" void fn_802D9850(Unk802D9850* pObj) {
    if ((pObj->unk0C & 1) == 0) {
        return;
    }
    switch (lbl_804BDC0C) {
    case 1:
        fn_802E43EC(pObj->unkB8);
        fn_802E5B24(pObj->unkBC, lbl_804BF615);
        break;
    case 9:
        break;
    }
}

/**
 * @brief Transforms a vector and stores the result
 */
struct Unk802D8C24Sub {
    u8 pad00[0x68]; // at 0x00
    f32 unk68;      // at 0x68
    f32 unk6C;      // at 0x6C
    f32 unk70;      // at 0x70
    u8 pad74[0xB4 - 0x74]; // at 0x74
    nw4r::math::VEC3 unkB4; // at 0xB4
};
struct Unk802D8C24 {
    u8 pad00[0x108];         // at 0x00
    nw4r::math::MTX34 unk108; // at 0x108
    u32 unk138;             // at 0x138
    u32 unk13C;             // at 0x13C
    Unk802D8C24Sub* unk140; // at 0x140
};
extern "C" void fn_802D8C24(Unk802D8C24* pObj) {
    nw4r::math::VEC3 vec;
    nw4r::math::VEC3TransformNormal(&vec, &pObj->unk108, &pObj->unk140->unkB4);
    pObj->unk108._03 = vec.x + pObj->unk140->unk68;
    pObj->unk108._13 = vec.y + pObj->unk140->unk6C;
    pObj->unk108._23 = vec.z + pObj->unk140->unk70;
}

/**
 * @brief Creates a sub-object
 */
struct Unk802D7520New {
    u32 unk00;  // at 0x00
    u16 unk04;  // at 0x04
    u8 unk06;   // at 0x06
    u8 pad07;   // at 0x07
    u16 unk08;  // at 0x08
    u8 pad0A[2]; // at 0x0A
    void* unk0C; // at 0x0C
};
struct Unk802D7520 {
    u8 pad00[0x40]; // at 0x00
    Unk802D7520New* unk40; // at 0x40
    u8 pad44[0x60 - 0x44]; // at 0x44
    u32 unk60;      // at 0x60
    void* unk64;    // at 0x64
};
extern "C" void* __nw__FUl(u32 size);
extern "C" void fn_802D7520(Unk802D7520* pObj) {
    pObj->unk60 = 0;
    Unk802D7520New* pNew = (Unk802D7520New*)__nw__FUl(0x10);
    pNew->unk00 = 0;
    pNew->unk04 = *(u8*)(*(u32*)pObj->unk64 + 0x18);
    pNew->unk06 = 2;
    pNew->unk08 = pObj->unk60 & 0xFF;
    pNew->unk0C = pObj->unk64;
    pObj->unk40 = pNew;
}

/**
 * @brief Adds a scaled value to a sub-object
 */
struct Unk802D7AB0 {
    void* unk00;    // at 0x00
    u8 pad04[0x140 - 0x04]; // at 0x04
    Unk802D61FCSub* unk140; // at 0x140
    u8 pad144[0x198 - 0x144]; // at 0x144
    f32 unk198;     // at 0x198
};
extern "C" s32 fn_802D98BC(void* pObj, s32 arg);
extern "C" void fn_802D7AB0(Unk802D7AB0* pObj, f32 value) {
    f32 scale;
    if (fn_802D98BC(pObj->unk00, 8) != 0) {
        scale = lbl_804C4E14;
    } else {
        scale = pObj->unk198;
    }
    Unk802D61FCSub* pSub = pObj->unk140;
    pSub->unk90 += scale * (value * pSub->unk00);
}

/**
 * @brief Forwards an offset position
 */
struct Unk802D78A8Sub {
    u8 pad00[0x20]; // at 0x00
    s32 unk20;      // at 0x20
    f32 unk24;      // at 0x24
    f32 unk28;      // at 0x28
    f32 unk2C;      // at 0x2C
    f32 unk30;      // at 0x30
    f32 unk34;      // at 0x34
    f32 unk38;      // at 0x38
};
struct Unk802D78A8 {
    u8 pad00[0x140]; // at 0x00
    void* unk140;    // at 0x140
    u8 pad144[0x270 - 0x144]; // at 0x144
    Unk802D78A8Sub* unk270; // at 0x270
};
extern "C" void fn_802D78A8(Unk802D78A8* pObj) {
    Unk802D78A8Sub* pSub = pObj->unk270;
    if (pSub->unk20 == 1) {
        Vec vec;
        vec.x = pSub->unk24 + pSub->unk30;
        vec.y = pSub->unk28 + pSub->unk34;
        vec.z = pSub->unk2C + pSub->unk38;
        fn_801BA284(pObj->unk140, &vec, lbl_804C4E00[0], lbl_804C4E00[1], lbl_804C4E14);
    }
}

/**
 * @brief Constructs the object
 */
extern u8 lbl_803C8FF0[];
extern u8 lbl_803C9040[];
extern u8 lbl_803C904C[];
extern u8 lbl_803C90A0[];
extern "C" f32 lbl_804C4E10;
struct Unk802D8FFC {
    void* unk00;  // at 0x00
    s32 unk04;    // at 0x04
    s32 unk08;    // at 0x08
    s32 unk0C;    // at 0x0C
    s32 unk10;    // at 0x10
    f32 unk14;    // at 0x14
    f32 unk18;    // at 0x18
    s32 unk1C;    // at 0x1C
    void* unk20;  // at 0x20
    s32 unk24;    // at 0x24
    s32 unk28;    // at 0x28
    s32 unk2C;    // at 0x2C
    s32 unk30;    // at 0x30
    f32 unk34;    // at 0x34
    f32 unk38;    // at 0x38
    s32 unk3C;    // at 0x3C
    void* unk40;  // at 0x40
    u8 pad44[0xF8 - 0x44]; // at 0x44
    void* unkF8;  // at 0xF8
    u8 padFC[0x140 - 0xFC]; // at 0xFC
    void* unk140; // at 0x140
    void* unk144; // at 0x144
};
extern "C" void fn_802D8FFC(Unk802D8FFC* pObj, void* arg) {
    f32 c = lbl_804C4E10;
    pObj->unk144 = lbl_803C8FF0;
    pObj->unk00 = arg;
    pObj->unk20 = lbl_803C904C;
    pObj->unk08 = -1;
    pObj->unk10 = -1;
    pObj->unk0C = -1;
    pObj->unk04 = -1;
    pObj->unk18 = c;
    pObj->unk14 = c;
    pObj->unk1C = 0;
    pObj->unk40 = lbl_803C9040;
    pObj->unk28 = -1;
    pObj->unk30 = -1;
    pObj->unk2C = -1;
    pObj->unk24 = -1;
    pObj->unk38 = c;
    pObj->unk34 = c;
    pObj->unk3C = 0;
    pObj->unkF8 = lbl_803C90A0;
    pObj->unk140 = 0;
}

/**
 * @brief Scales sub-object values and calls a virtual function
 */
extern "C" f32 lbl_804BDC2C;
struct Unk802D8B74SubBase {
    u8 pad00[0x74];        // at 0x00
    f32 unk74;             // at 0x74
    f32 unk78;             // at 0x78
    f32 unk7C;             // at 0x7C
    f32 unk80;             // at 0x80
    f32 unk84;             // at 0x84
    f32 unk88;             // at 0x88
    u8 pad8C[0xE4 - 0x8C]; // at 0x8C
};
struct Unk802D8B74Sub : Unk802D8B74SubBase {
    virtual void vf00();          // at 0x8
    virtual void vf01();          // at 0xC
    virtual void vf02(f32 value); // at 0x10
};
struct Unk802D8B74 {
    u8 pad00[0x140];        // at 0x00
    Unk802D8B74Sub* unk140; // at 0x140
};
extern "C" void fn_802D8B74(Unk802D8B74* pObj, f32 f1, f32 f2) {
    f32 k = lbl_804C4E14;

    pObj->unk140->unk74 *= f1;
    pObj->unk140->unk78 *= f1;
    pObj->unk140->unk7C *= f1;
    pObj->unk140->unk80 *= f2;
    pObj->unk140->unk84 *= f2;
    pObj->unk140->unk88 *= f2;

    pObj->unk140->vf02(k * (lbl_804BDC2C * lbl_804BDC30));
}

/**
 * @brief Updates the scene transform and state
 */
struct Unk802D5DE0Sub {
    u8 pad00[0x68]; // at 0x00
    f32 unk68;      // at 0x68
    f32 unk6C;      // at 0x6C
    f32 unk70;      // at 0x70
    u8 pad74[0xB4 - 0x74]; // at 0x74
    nw4r::math::VEC3 unkB4; // at 0xB4
};
struct Unk802D5DE0 {
    u8 pad00[0x44];  // at 0x00
    u32 unk44;       // at 0x44
    u8 pad48[0x4C - 0x48]; // at 0x48
    f32 unk4C;       // at 0x4C
    u8 pad50[0xC4 - 0x50]; // at 0x50
    f32 unkC4;       // at 0xC4
    u8 padC8[0x108 - 0xC8]; // at 0xC8
    nw4r::math::MTX34 unk108; // at 0x108
    u32 unk138;      // at 0x138
    u32 unk13C;      // at 0x13C
    Unk802D5DE0Sub* unk140; // at 0x140
    u8 pad144[0x1A8 - 0x144]; // at 0x144
    nw4r::math::MTX34 unk1A8; // at 0x1A8
    u8 pad1D8[0x208 - 0x1D8]; // at 0x1D8
    u8 unk208[0x34]; // at 0x208
    nw4r::math::MTX34 unk23C; // at 0x23C
    f32 unk26C;      // at 0x26C
    u8 pad270[0x3D4 - 0x270]; // at 0x270
    nw4r::math::MTX34 unk3D4; // at 0x3D4
};
extern "C" void fn_802FC7F8(void* pObj);
extern "C" void fn_802D5B3C(void* pObj);
extern "C" void fn_802D558C(void* pObj);
extern "C" void fn_802D5DE0(Unk802D5DE0* pObj) {
    nw4r::math::VEC3 vec;
    VEC3TransformNormal(&vec, &pObj->unk108, &pObj->unk140->unkB4);
    pObj->unk108._03 = vec.x + pObj->unk140->unk68;
    pObj->unk108._13 = vec.y + pObj->unk140->unk6C;
    pObj->unk108._23 = vec.z + pObj->unk140->unk70;
    if ((pObj->unk44 & 0x40) == 0) {
        PSMTXCopy(pObj->unk108, pObj->unk3D4);
    }
    PSMTXConcat(pObj->unk108, pObj->unk1A8, pObj->unk23C);
    f32 f = pObj->unk4C;
    pObj->unk26C = pObj->unkC4 * (lbl_804C4E14 - f) + lbl_804C4E10 * f;
    fn_802FC7F8(pObj->unk208);
    fn_802D5B3C(pObj);
    fn_802D558C(pObj);
}

/**
 * @brief Sets a sub-object value by mode
 */
extern "C" f32 lbl_804C4EA4;
struct Unk802D75B4Sub {
    u8 unk00;   // at 0x00
    u8 pad01[0x04 - 0x01]; // at 0x01
    s32 unk04;  // at 0x04
    f32 unk14;  // at 0x14
    f32 unk18;  // at 0x18
    f32 unk1C;  // at 0x1C
    u8 pad20[0x40 - 0x20]; // at 0x20
    void* unk40; // at 0x40
    f32 unk44;  // at 0x44
    u8 pad48[0x60 - 0x48]; // at 0x48
    s32 unk60;  // at 0x60
};
struct Unk802D75B4 {
    u8 pad00[0x148]; // at 0x00
    f32 unk148;     // at 0x148
    f32 unk14C;     // at 0x14C
    u8 pad150[0x270 - 0x150]; // at 0x150
    Unk802D75B4Sub* unk270; // at 0x270
};
struct Unk802D75B4New {
    u8 pad00[0x08]; // at 0x00
    u16 unk08;     // at 0x08
};
extern "C" void fn_802D75B4(Unk802D75B4* pObj, s32 mode) {
    switch (mode) {
    case 0: {
        Unk802D75B4Sub* pSub = pObj->unk270;
        f32 value = pObj->unk148;
        pSub->unk04 = 1;
        pSub->unk44 = value;
        if ((pSub->unk00 & 1) == 0) {
            pSub->unk1C = value;
            pSub->unk18 = value;
            pSub->unk14 = value;
        }
        break;
    }
    case 1: {
        Unk802D75B4Sub* pSub = pObj->unk270;
        f32 value = lbl_804C4EA4 * pObj->unk148;
        pSub->unk04 = 1;
        pSub->unk44 = value;
        if ((pSub->unk00 & 1) == 0) {
            pSub->unk1C = value;
            pSub->unk18 = value;
            pSub->unk14 = value;
        }
        break;
    }
    case 2: {
        Unk802D75B4Sub* pSub = pObj->unk270;
        f32 value = pObj->unk14C;
        pSub->unk04 = 1;
        pSub->unk44 = value;
        if ((pSub->unk00 & 1) == 0) {
            pSub->unk1C = value;
            pSub->unk18 = value;
            pSub->unk14 = value;
        }
        break;
    }
    }

    Unk802D75B4Sub* pSub = pObj->unk270;
    pSub->unk60 = mode;
    ((Unk802D75B4New*)pSub->unk40)->unk08 = (u16)mode;
}

// ---- T1798 ----
struct Unk802D9830 {
    u8 pad00[0x1A]; // at 0x00
    s8 unk1A;       // at 0x1A
};
extern "C" bool fn_802D9830(Unk802D9830* pObj) {
    return pObj->unk1A == lbl_804BF615;
}








// best 98.2838% registers
struct Unk802D8CE4 {
    u8 pad00[0x24]; // at 0x00
    s32 unk24;      // at 0x24
    s32 unk28;      // at 0x28
    s32 unk2C;      // at 0x2C
    s32 unk30;      // at 0x30
    f32 unk34;      // at 0x34
    f32 unk38;      // at 0x38
    s32 unk3C;      // at 0x3C
    u8 pad40[0x44 - 0x40]; // at 0x40
    u32 unk44;      // at 0x44
    f32 unk48;      // at 0x48
    f32 unk4C;      // at 0x4C
    f32 unk50;      // at 0x50
};
extern "C" f32 lbl_804C4E18;
extern "C" void fn_802D8CE4(Unk802D8CE4* pObj) {
    s32 mode = pObj->unk28;
    pObj->unk44 = (pObj->unk44 & ~0x3) | 0x2;
    pObj->unk38 = pObj->unk34;
    if (mode != -1) {
        if (mode != pObj->unk24) {
            pObj->unk2C = pObj->unk24;
            pObj->unk24 = mode;
        }
        pObj->unk28 = -1;
    }
    if (pObj->unk24 != pObj->unk2C) {
        pObj->unk30 = pObj->unk2C;
        pObj->unk38 = 0.0f;
        pObj->unk34 = 0.0f;
        pObj->unk3C = 0;
    } else {
        pObj->unk34 += 1.0f;
    }
    s32 next = pObj->unk24;
    pObj->unk2C = pObj->unk24;
    switch (next) {
    case 0: {
        f32 x = pObj->unk4C - pObj->unk48 * (lbl_804BDC2C * lbl_804BDC30);
        pObj->unk4C = x;
        if (x <= 0.0f) {
            pObj->unk4C = 0.0f;
        }
        pObj->unk50 = -(pObj->unk4C - lbl_804C4E18) * pObj->unk4C;
        break;
    }
    case 1: {
        f32 x = pObj->unk4C + pObj->unk48 * (lbl_804BDC2C * lbl_804BDC30);
        pObj->unk4C = x;
        if (x >= 1.0f) {
            pObj->unk4C = 1.0f;
        }
        pObj->unk50 = pObj->unk4C * pObj->unk4C;
        break;
    }
    }
}

// best 89.3582% jump table
extern "C" f32 lbl_804C4E70;
struct Unk802D822CAlt {
    u8 pad00[0x04]; // at 0x00
    s32 unk04;      // at 0x04
};
struct Unk802D822C {
    u8 pad00[0x04]; // at 0x00
    s32 unk04;      // at 0x04
    s32 unk08;      // at 0x08
    s32 unk0C;      // at 0x0C
    s32 unk10;      // at 0x10
    f32 unk14;      // at 0x14
    f32 unk18;      // at 0x18
    s32 unk1C;      // at 0x1C
    u8 pad20[0x58 - 0x20]; // at 0x20
    f32 unk58;      // at 0x58
};
extern "C" void fn_802D822C(Unk802D822C* pObj) {
    s32 mode = pObj->unk08;
    f32 step = lbl_804BDC30;
    pObj->unk18 = pObj->unk14;
    if (mode != -1) {
        if (mode != pObj->unk04) {
            pObj->unk0C = pObj->unk04;
            pObj->unk04 = mode;
        }
        pObj->unk08 = -1;
    }
    if (pObj->unk04 != pObj->unk0C) {
        pObj->unk10 = pObj->unk0C;
        pObj->unk18 = 0.0f;
        pObj->unk14 = 0.0f;
        pObj->unk1C = 0;
    } else {
        pObj->unk14 += step;
    }
    f32 x = pObj->unk14;
    pObj->unk0C = pObj->unk04;
    switch (((Unk802D822CAlt*)pObj)->unk04) {
    case 1: {
        f32 t;
        if (x <= 0.0f) {
            t = 0.0f;
        } else if (x >= lbl_804C4E70) {
            t = 1.0f;
        } else {
            t = (x - lbl_804C4E10) / lbl_804C4E70;
        }
        pObj->unk58 = 1.0f - t * t * t * t;
        if (pObj->unk58 <= 0.0f) {
            pObj->unk58 = 0.0f;
            pObj->unk08 = 2;
        }
        return;
    }
    case 2:
        pObj->unk08 = 0;
        return;
    }
}

// best 89.3582% jump table
extern "C" f32 lbl_804C4E70;
struct Unk802D8E28 {
    u8 pad00[0x04]; // at 0x00
    s32 unk04;      // at 0x04
    s32 unk08;      // at 0x08
    s32 unk0C;      // at 0x0C
    s32 unk10;      // at 0x10
    f32 unk14;      // at 0x14
    f32 unk18;      // at 0x18
    s32 unk1C;      // at 0x1C
    u8 pad20[0x58 - 0x20]; // at 0x20
    f32 unk58;      // at 0x58
};
extern "C" void fn_802D8E28(Unk802D8E28* pObj) {
    s32 mode = pObj->unk08;
    f32 step = lbl_804BDC30;
    pObj->unk18 = pObj->unk14;
    if (mode != -1) {
        if (mode != pObj->unk04) {
            pObj->unk0C = pObj->unk04;
            pObj->unk04 = mode;
        }
        pObj->unk08 = -1;
    }
    if (pObj->unk04 != pObj->unk0C) {
        pObj->unk10 = pObj->unk0C;
        pObj->unk18 = 0.0f;
        pObj->unk14 = 0.0f;
        pObj->unk1C = 0;
    } else {
        pObj->unk14 += step;
    }
    f32 x = pObj->unk14;
    pObj->unk0C = pObj->unk04;
    switch (pObj->unk04) {
    case 1: {
        f32 t;
        if (x <= 0.0f) {
            t = 0.0f;
        } else if (x >= lbl_804C4E70) {
            t = 1.0f;
        } else {
            t = (x - lbl_804C4E10) / lbl_804C4E70;
        }
        pObj->unk58 = 1.0f - t * t * t * t;
        if (pObj->unk58 <= 0.0f) {
            pObj->unk58 = 0.0f;
            pObj->unk08 = 2;
        }
        return;
    }
    case 2:
        pObj->unk08 = 0;
        return;
    }
}

// best 81.1225% scheduling
#include <Pack/RPUtility/RPUtlDohMath.h>

struct Unk802D8F34 {
    u8 pad00[0x04]; // at 0x00
    s32 unk04;      // at 0x04
    s32 unk08;      // at 0x08
    s32 unk0C;      // at 0x0C
    s32 unk10;      // at 0x10
    f32 unk14;      // at 0x14
    f32 unk18;      // at 0x18
    s32 unk1C;      // at 0x1C
    u8 pad20[0x04]; // at 0x20
    s32 unk24;      // at 0x24
    s32 unk28;      // at 0x28
    s32 unk2C;      // at 0x2C
    s32 unk30;      // at 0x30
    f32 unk34;      // at 0x34
    f32 unk38;      // at 0x38
    s32 unk3C;      // at 0x3C
    u8 pad40[0x04]; // at 0x40
    s32 unk44;      // at 0x44
    f32 unk48;      // at 0x48
    f32 unk4C;      // at 0x4C
    f32 unk50;      // at 0x50
    f32 unk54;      // at 0x54
    f32 unk58;      // at 0x58
    s32 unk5C;      // at 0x5C
    u8 pad60[0x9C]; // at 0x60
    f32 unkFC;      // at 0xFC
    f32 unk100;     // at 0x100
    f32 unk104;     // at 0x104
    nw4r::math::MTX34 unk108; // at 0x108
    s32 unk138;     // at 0x138
};
extern "C" void fn_802FCA2C(void* pObj);
extern "C" void fn_802D8F34(Unk802D8F34* pObj) {
    fn_802FCA2C((u8*)pObj + 0x60);
    PSMTXIdentity(pObj->unk108);
    f32 one = lbl_804C4E14;
    f32 zero = lbl_804C4E10;
    pObj->unk4C = zero;
    pObj->unk10 = -1;
    pObj->unk0C = -1;
    pObj->unk18 = zero;
    pObj->unk14 = zero;
    pObj->unk1C = 0;
    pObj->unk08 = 0;
    pObj->unk04 = 0;
    pObj->unk30 = -1;
    pObj->unk2C = -1;
    pObj->unk38 = zero;
    pObj->unk34 = zero;
    pObj->unk3C = 0;
    pObj->unk28 = 0;
    pObj->unk24 = 0;
    pObj->unk138 = 0;
    pObj->unk44 = 0;
    pObj->unk58 = zero;
    pObj->unk50 = zero;
    pObj->unk48 = zero;
    pObj->unk54 = one;
    pObj->unkFC = RPUtlDohMath::VEC3_ZERO.x;
    pObj->unk100 = RPUtlDohMath::VEC3_ZERO.y;
    pObj->unk104 = RPUtlDohMath::VEC3_ZERO.z;
    pObj->unk5C = 8;
}

struct Unk802D76A0Sub {
    u8 pad00[0x68];        // at 0x00
    nw4r::math::VEC3 unk68; // at 0x68
    u8 pad74[0xB4 - 0x74]; // at 0x74
    nw4r::math::VEC3 unkB4; // at 0xB4
};
struct Unk802D76A0 {
    u8 pad00[0x108];           // at 0x00
    nw4r::math::MTX34 unk108;  // at 0x108
    u8 pad138[0x140 - 0x138];  // at 0x138
    Unk802D76A0Sub* unk140;    // at 0x140
    u8 pad144[0x1E8 - 0x144];  // at 0x144
    nw4r::math::VEC3 unk1E8;   // at 0x1E8
    nw4r::math::VEC3 unk1F4;   // at 0x1F4
};
extern "C" f32 lbl_804C4EA0;
extern "C" void fn_802D76A0(Unk802D76A0* pObj) {
    nw4r::math::VEC3 diff;
    nw4r::math::VEC3 prev;
    nw4r::math::VEC3 vec;

    nw4r::math::VEC3TransformNormal(&vec, &pObj->unk108, &pObj->unk140->unkB4);
    pObj->unk108._03 = vec.x + pObj->unk140->unk68.x;
    pObj->unk108._13 = vec.y + pObj->unk140->unk68.y;
    pObj->unk108._23 = vec.z + pObj->unk140->unk68.z;

    nw4r::math::VEC3Sub(&diff, &pObj->unk140->unk68, &pObj->unk1F4);
    f32 magDiff = PSVECMag((Vec*)&diff);
    f32 magPrev = PSVECMag((Vec*)&pObj->unk1E8);
    if (magDiff > 0.0f) {
        nw4r::math::VEC3Scale(&diff, &diff, lbl_804C4E14 / magDiff);
    }
    if (magPrev > 0.0f) {
        nw4r::math::VEC3Scale(&prev, &pObj->unk1E8, lbl_804C4E14 / magPrev);
    }

    f32 t = lbl_804BDC30 * lbl_804C4EA0;
    f32 blend = magPrev * (lbl_804C4E14 - t) + magDiff * t;
    if (lbl_804C4E10 == t) {
        pObj->unk1E8 = prev;
    } else if (lbl_804C4E14 == t) {
        pObj->unk1E8 = diff;
    } else {
        pObj->unk1E8.x = prev.x + t * (diff.x - prev.x);
        pObj->unk1E8.y = prev.y + t * (diff.y - prev.y);
        pObj->unk1E8.z = prev.z + t * (diff.z - prev.z);
    }

    f32 mag = PSVECMag((Vec*)&pObj->unk1E8);
    if (mag > 0.0f) {
        nw4r::math::VEC3Scale(&pObj->unk1E8, &pObj->unk1E8, blend / mag);
    }
    pObj->unk1F4.x = pObj->unk140->unk68.x;
    pObj->unk1F4.y = pObj->unk140->unk68.y;
    pObj->unk1F4.z = pObj->unk140->unk68.z;
}

struct Unk802D7184Vt {
    u8 pad00[0x0C];       // at 0x00
    void (*unk0C)(void*); // at 0x0C
};

struct Unk802D7184Elem {
    u8 unk00;              // at 0x00
    u8 unk01;              // at 0x01
    u8 pad02[0x04 - 0x02]; // at 0x02
    s32 unk04;             // at 0x04
    f32 unk08;             // at 0x08
    f32 unk0C;             // at 0x0C
    f32 unk10;             // at 0x10
    f32 unk14;             // at 0x14
    f32 unk18;             // at 0x18
    f32 unk1C;             // at 0x1C
    u8 pad20[0x24 - 0x20]; // at 0x20
    f32 unk24;             // at 0x24
    f32 unk28;             // at 0x28
    f32 unk2C;             // at 0x2C
    f32 unk30;             // at 0x30
    f32 unk34;             // at 0x34
    f32 unk38;             // at 0x38
    u8 pad3C[0x40 - 0x3C]; // at 0x3C
    s32 unk40;             // at 0x40
    u8 pad44[0x5C - 0x44]; // at 0x44
    Unk802D7184Vt* unk5C;  // at 0x5C
    void* unk60;           // at 0x60
    void* unk64;           // at 0x64
    u8 unk68;              // at 0x68
};

struct Unk802D7184Entry {
    Unk802D7184Elem* unk00; // at 0x00
    u8 pad04[0x3C - 0x04];  // at 0x04
};

struct Unk802D7184ElemPolyBase {
    u8 pad00[0x5C]; // at 0x00
};

struct Unk802D7184ElemPoly : Unk802D7184ElemPolyBase {
    virtual void V0();
    virtual void V1();
};

struct Unk802D7184 {
    u8 pad00[0xE8];             // at 0x00
    u8 unkE8;                   // at 0xE8
    u8 padE9[0xEC - 0xE9];      // at 0xE9
    Unk802D7184Entry* unkEC;    // at 0xEC
};

extern u8 lbl_803C8F50[];
extern "C" void* __nw__FUl(u32 size);
extern "C" void fn_801C1220(void* pObj, u8 idx, nw4r::math::VEC3* pVec, f32 value);
extern "C" void fn_802D7184(Unk802D7184* pObj, void* pArg) {
    f32 value = lbl_804C4E10;
    for (s32 i = 0; i < pObj->unkE8; i++) {
        Unk802D7184Elem* pElem = (Unk802D7184Elem*)__nw__FUl(0x6C);
        if (pElem != NULL) {
            pElem->unk00 = 0;
            pElem->unk01 = 1;
            pElem->unk04 = 0;
            pElem->unk08 = value;
            pElem->unk0C = value;
            pElem->unk10 = value;
            pElem->unk14 = value;
            pElem->unk18 = value;
            pElem->unk1C = value;
            pElem->unk38 = value;
            pElem->unk34 = value;
            pElem->unk30 = value;
            pElem->unk2C = value;
            pElem->unk28 = value;
            pElem->unk24 = value;
            pElem->unk40 = 0;
            pElem->unk60 = pObj;
            pElem->unk64 = pArg;
            pElem->unk68 = i;
            pElem->unk5C = (Unk802D7184Vt*)lbl_803C8F50;
        }
        pObj->unkEC[i].unk00 = pElem;
        pObj->unkEC[i].unk00->unk40 = i;
        ((Unk802D7184ElemPoly*)pObj->unkEC[i].unk00)->V1();

        nw4r::math::VEC3 vec;
        vec.x = value;
        vec.y = value;
        vec.z = value;
        fn_801C1220(pObj, i, &vec, value);
    }
}

// @@T2058 fn_802D8388
struct Unk802D8388Vt {
    u8 pad00[0x0C];          // at 0x00
    void (*unk0C)(void*);    // at 0x0C
};
struct Unk802D8388Sub {
    f32 unk00;               // at 0x00
    u8 pad04[0x34 - 0x04];   // at 0x04
    f32 unk34;               // at 0x34
    u8 pad38[0xB8 - 0x38];   // at 0x38
    f32 unkB8;               // at 0xB8
    u8 padBC[0xE4 - 0xBC];   // at 0xBC
    Unk802D8388Vt* unkE4;    // at 0xE4
};
struct Unk802D8388 {
    s32 unk00;                // at 0x00
    s32 unk04;                // at 0x04
    s32 unk08;                // at 0x08
    s32 unk0C;                // at 0x0C
    s32 unk10;                // at 0x10
    f32 unk14;                // at 0x14
    f32 unk18;                // at 0x18
    s32 unk1C;                // at 0x1C
    u8 pad20[0x24 - 0x20];    // at 0x20
    s32 unk24;                // at 0x24
    s32 unk28;                // at 0x28
    s32 unk2C;                // at 0x2C
    s32 unk30;                // at 0x30
    f32 unk34;                // at 0x34
    f32 unk38;                // at 0x38
    s32 unk3C;                // at 0x3C
    u8 pad40[0x44 - 0x40];    // at 0x40
    u32 unk44;                // at 0x44
    f32 unk48;                // at 0x48
    f32 unk4C;                // at 0x4C
    f32 unk50;                // at 0x50
    f32 unk54;                // at 0x54
    f32 unk58;                // at 0x58
    s32 unk5C;                // at 0x5C
    u8 pad60[0xFC - 0x60];    // at 0x60
    f32 unkFC;                // at 0xFC
    f32 unk100;               // at 0x100
    f32 unk104;               // at 0x104
    nw4r::math::MTX34 unk108; // at 0x108
    s32 unk138;               // at 0x138
    u8 pad13C[0x140 - 0x13C]; // at 0x13C
    Unk802D8388Sub* unk140;   // at 0x140
    u8 pad144[0x148 - 0x144]; // at 0x144
    f32 unk148;               // at 0x148
    u8 pad14C[0x150 - 0x14C]; // at 0x14C
    f32 unk150;               // at 0x150
    u8 pad154[0x17C - 0x154]; // at 0x154
    f32 unk17C;               // at 0x17C
    f32 unk180;               // at 0x180
    f32 unk184;               // at 0x184
    f32 unk188;               // at 0x188
    u8 pad18C[0x19C - 0x18C]; // at 0x18C
    f32 unk19C;               // at 0x19C
    f32 unk1A0;               // at 0x1A0
    f32 unk1A4;               // at 0x1A4
    u16 unk1A8;               // at 0x1A8
    u8 pad1AA[0x1AC - 0x1AA]; // at 0x1AA
    nw4r::math::VEC3 unk1AC;  // at 0x1AC
    nw4r::math::VEC3 unk1B8;  // at 0x1B8
    nw4r::math::VEC3 unk1C4;  // at 0x1C4
    nw4r::math::VEC3 unk1D0;  // at 0x1D0
    nw4r::math::VEC3 unk1DC;  // at 0x1DC
    nw4r::math::VEC3 unk1E8;  // at 0x1E8
    nw4r::math::VEC3 unk1F4;  // at 0x1F4
    nw4r::math::VEC3 unk200;  // at 0x200
    nw4r::math::MTX34 unk20C; // at 0x20C
    nw4r::math::MTX34 unk23C; // at 0x23C
    void* unk26C;             // at 0x26C
};
extern "C" void fn_802FCA2C(void* pObj);
extern "C" void fn_801BA6B0(void* pObj, f32 a, f32 b, f32 c);
extern "C" void fn_802FD1A4(void* pObj);
extern "C" f32 lbl_804C4EE8;
extern "C" f32 lbl_804C4E40;
extern "C" void fn_802D8388(Unk802D8388* pObj) {
    fn_802FCA2C((u8*)pObj + 0x60);
    PSMTXIdentity(pObj->unk108);

    f32 one = lbl_804C4E14;
    f32 zero = lbl_804C4E10;
    pObj->unk4C = zero;
    pObj->unk10 = -1;
    pObj->unk0C = -1;
    pObj->unk18 = zero;
    pObj->unk14 = zero;
    pObj->unk1C = 0;
    pObj->unk08 = 0;
    pObj->unk04 = 0;
    pObj->unk30 = -1;
    pObj->unk2C = -1;
    pObj->unk38 = zero;
    pObj->unk34 = zero;
    pObj->unk3C = 0;
    pObj->unk28 = 0;
    pObj->unk24 = 0;
    pObj->unk138 = 0;
    pObj->unk44 = 0;
    pObj->unk58 = zero;
    pObj->unk50 = zero;
    pObj->unk48 = zero;
    pObj->unk54 = one;
    pObj->unkFC = RPUtlDohMath::VEC3_ZERO.x;
    pObj->unk100 = RPUtlDohMath::VEC3_ZERO.y;
    pObj->unk104 = RPUtlDohMath::VEC3_ZERO.z;
    pObj->unk5C = 8;

    pObj->unk140->unkE4->unk0C(pObj->unk140);

    f32 f = pObj->unk17C;
    pObj->unk140->unk00 = f;
    pObj->unk140->unk34 = lbl_804C4E14 / f;
    fn_801BA6B0(pObj->unk140, pObj->unk180, pObj->unk184, pObj->unk188);
    pObj->unk140->unkB8 = -pObj->unk148;
    fn_802FD1A4(pObj->unk26C);

    PSMTXIdentity(pObj->unk23C);
    PSMTXIdentity(pObj->unk20C);

    pObj->unk20C._13 = pObj->unk150;
    pObj->unk1B8.x = lbl_804C4E10;
    pObj->unk1B8.y = lbl_804C4E10;
    pObj->unk1B8.z = lbl_804C4EE8;
    PSVECNormalize((Vec*)&pObj->unk1B8, (Vec*)&pObj->unk1AC);

    pObj->unk19C = lbl_804C4E14;
    pObj->unk1A0 = lbl_804C4E14;

    f32 zx = RPUtlDohMath::VEC3_ZERO.x;
    f32 zy = RPUtlDohMath::VEC3_ZERO.y;
    f32 zz = RPUtlDohMath::VEC3_ZERO.z;
    pObj->unk1DC.x = zx;
    pObj->unk1DC.y = zy;
    pObj->unk1DC.z = zz;
    pObj->unk1D0.x = zx;
    pObj->unk1D0.y = zy;
    pObj->unk1D0.z = zz;
    pObj->unk1C4.x = zx;
    pObj->unk1C4.y = zy;
    pObj->unk1C4.z = zz;
    pObj->unk1A4 = lbl_804C4E40;
    pObj->unk1A8 = 0;
    pObj->unk1E8.x = zx;
    pObj->unk1E8.y = zy;
    pObj->unk1E8.z = zz;
    pObj->unk1F4.x = zx;
    pObj->unk1F4.y = zy;
    pObj->unk1F4.z = zz;
    pObj->unk200.x = zx;
    pObj->unk200.y = zy;
    pObj->unk200.z = zz;
    pObj->unk1AC.x = RPUtlDohMath::AXIS_ZP.x;
    pObj->unk1AC.y = RPUtlDohMath::AXIS_ZP.y;
    pObj->unk1AC.z = RPUtlDohMath::AXIS_ZP.z;
}
// @@T2058 end
