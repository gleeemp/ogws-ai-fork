#include <Pack/types_pack.h>

#include <nw4r/math.h>

// Extern Functions
extern "C" void* __nw__FUl(u32 size);
extern "C" void fn_801B9EC0(u32 obj, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5,
                            void* pVecA, void* pVecB);

// Extern Data
extern f32 lbl_804C4E10;
extern f32 lbl_804C4E14;
extern f32 lbl_804C4E40;
extern f32 lbl_8038FBD4[];
extern f32 lbl_8038FBE8[];

/**
 * @brief Owner of the byte read into the new object by fn_802D54EC
 */
struct Unk802D54EC_Data {
    u8 pad00[0x18]; // at 0x00
    u8 unk18;       // at 0x18
};

/**
 * @brief Object pointed to by field 0x64
 */
struct Unk802D54EC_Owner {
    Unk802D54EC_Data* unk0; // at 0x0
};

/**
 * @brief Object allocated by fn_802D54EC
 */
struct Unk802D54EC_Entry {
    u32 unk0;   // at 0x0
    u16 unk4;   // at 0x4
    u8 unk6;    // at 0x6
    u8 pad7[1]; // at 0x7
    u16 unk8;   // at 0x8
    u8 padA[2]; // at 0xA
    void* unkC; // at 0xC
};

/**
 * @brief Object of the functions of this unit
 */
struct Unk802D5298 {
    u8 pad00[0x20];          // at 0x00
    u32 unk20;               // at 0x20
    f32 unk24;               // at 0x24
    f32 unk28;               // at 0x28
    f32 unk2C;               // at 0x2C
    f32 unk30;               // at 0x30
    f32 unk34;               // at 0x34
    f32 unk38;               // at 0x38
    u8 pad3C[0x4];           // at 0x3C
    Unk802D54EC_Entry* unk40; // at 0x40
    u32 unk44;               // at 0x44
    u8 pad48[0x1C];          // at 0x48
    Unk802D54EC_Owner* unk64; // at 0x64
    u8 unk68;                // at 0x68
    u8 pad69[0xCF];          // at 0x69
    u32 unk138;              // at 0x138
    u32 unk13C;              // at 0x13C
};

// ---- retry T2147: fn_802D5298 ----
/**
 * @brief Object with a bit flag word
 */
struct Unk802D5298_Flags {
    u8 pad00[0x44]; // at 0x00
    u32 unk44;      // at 0x44
};

/**
 * @brief Object nested two levels below the root
 */
struct Unk802D5298_Sub {
    u8 pad00[0x170]; // at 0x00
    s32 unk170;      // at 0x170
};

/**
 * @brief Root object of the owner
 */
struct Unk802D5298_Root {
    u8 pad00[0x74];          // at 0x00
    s32 unk74;               // at 0x74
    u8 pad78[0x4C];          // at 0x78
    Unk802D5298_Sub* unkC4;  // at 0xC4
    u8 padC8[0x18];          // at 0xC8
    Unk802D5298_Flags* unkE0; // at 0xE0
    Unk802D5298_Flags* unkE4; // at 0xE4
};

/**
 * @brief Interface with the virtual function of the owner
 */
struct Unk802D5298_Iface {
    u8 pad00[0x44];             // at 0x00
    s32 (*unk44)(void* pObj);    // at 0x44
};

/**
 * @brief Owner of the state of the function
 */
struct Unk802D5298_Owner {
    Unk802D5298_Root* unk0;       // at 0x0
    u8 pad04[0x40];               // at 0x04
    u32 unk44;                    // at 0x44
    u8 pad48[0xF8];               // at 0x48
    u32 unk140;                   // at 0x140
    Unk802D5298_Iface* unk144;     // at 0x144
};

/**
 * @brief First argument of the function
 */
struct Unk802D5298_A {
    u8 pad00[0x8];              // at 0x00
    nw4r::math::VEC3 unk8;      // at 0x08
    u8 pad14[0x50];             // at 0x14
    Unk802D5298_Owner* unk64;    // at 0x64
};

/**
 * @brief Dispatch data of the second argument
 */
struct Unk802D5298_Dispatch {
    s32 unk0;  // at 0x0
    u8 pad4[2]; // at 0x4
    u8 unk6;   // at 0x6
};

/**
 * @brief Second argument of the function
 */
struct Unk802D5298_B {
    u8 pad00[0x40];                 // at 0x00
    Unk802D5298_Dispatch* unk40;     // at 0x40
};

/**
 * @brief Third argument of the function
 */
struct Unk802D5298_C {
    u8 pad00[0x10];             // at 0x00
    nw4r::math::VEC3 unk10;     // at 0x10
    nw4r::math::VEC3* unk1C;    // at 0x1C
};

/**
 * @brief Updates the state of the owner from the given arguments
 *
 * @param pA First argument
 * @param pB Second argument
 * @param pC Third argument
 * @param f Value compared against the threshold
 */
extern "C" void fn_802D5298(Unk802D5298_A* pA, Unk802D5298_B* pB,
                            Unk802D5298_C* pC, f32 f) {
    s32 mode = pB->unk40->unk0;
    nw4r::math::VEC3 vec;
    nw4r::math::VEC3Add(&vec, &pA->unk8, pC->unk1C);

    switch (mode) {
    case 0: {
        if (pB->unk40->unk6 > 3) {
            break;
        }
        Unk802D5298_Owner* pOwner = pA->unk64;
        nw4r::math::VEC3 scale =
            pC->unk10 *
            (f > lbl_804C4E10 ? lbl_804C4E14 : lbl_804C4E40);
        fn_801B9EC0(pOwner->unk140, lbl_8038FBD4[0], lbl_8038FBD4[1],
                    lbl_8038FBD4[2], lbl_8038FBD4[3], lbl_8038FBD4[4],
                    &scale, &vec);
        break;
    }
    case 1: {
        Unk802D5298_Owner* pOwner = pA->unk64;
        nw4r::math::VEC3 scale =
            pC->unk10 *
            (f > lbl_804C4E10 ? lbl_804C4E14 : lbl_804C4E40);
        fn_801B9EC0(pOwner->unk140, lbl_8038FBE8[0], lbl_8038FBE8[1],
                    lbl_8038FBE8[2], lbl_8038FBE8[3], lbl_8038FBE8[4],
                    &scale, &vec);
        if (pOwner->unk0->unk74 == 4) {
            if (pOwner->unk144->unk44(pOwner) == 1 &&
                pOwner->unk0->unkC4->unk170 == 2) {
                pOwner->unk44 |= 0x40;
            }
        }
        if (!(pOwner->unk44 & 0x10)) {
            if (pOwner->unk144->unk44(pOwner) == 1 ||
                pOwner->unk144->unk44(pOwner) == 0) {
                if (!(pOwner->unk0->unkE0->unk44 & 0x10) &&
                    !(pOwner->unk0->unkE4->unk44 & 0x10)) {
                    pOwner->unk44 |= 0x20;
                    pOwner->unk0->unkE0->unk44 |= 0x10;
                    pOwner->unk0->unkE4->unk44 |= 0x10;
                }
            }
            pOwner->unk44 |= 0x10;
        }
        break;
    }
    }
}

/**
 * @brief Clears the counters of the specified object
 *
 * @param pObj Object to reset
 */
extern "C" void fn_802D54C4(Unk802D5298* pObj) {
    f32 value = lbl_804C4E10;

    pObj->unk20 = 0;
    pObj->unk38 = value;
    pObj->unk34 = value;
    pObj->unk30 = value;
    pObj->unk2C = value;
    pObj->unk28 = value;
    pObj->unk24 = value;
}

/**
 * @brief Creates the entry held by the specified object
 *
 * @param pObj Object to set up
 */
extern "C" void fn_802D54EC(Unk802D5298* pObj) {
    Unk802D54EC_Entry* pEntry =
        static_cast<Unk802D54EC_Entry*>(__nw__FUl(sizeof(Unk802D54EC_Entry)));

    pEntry->unk0 = 0;
    pEntry->unk4 = pObj->unk64->unk0->unk18;
    pEntry->unk6 = 3;
    pEntry->unk8 = pObj->unk68;
    pEntry->unkC = pObj->unk64;
    pObj->unk40 = pEntry;
}

/**
 * @brief Tests whether the object is in the given mode
 *
 * @param pObj Object to test
 * @param flag Which flag to test
 */
extern "C" int fn_802D5550(Unk802D5298* pObj, int flag) {
    switch (flag) {
    case 0:
        return (pObj->unk44 >> 2) & 1;
    default:
        return 0;
    }
}

/**
 * @brief Adds the specified bits to the two masks of the object
 *
 * @param pObj Object to update
 * @param bits Bits to add
 */
extern "C" void fn_802D5570(Unk802D5298* pObj, u32 bits) {
    pObj->unk138 |= bits;
    pObj->unk13C |= bits;
}
