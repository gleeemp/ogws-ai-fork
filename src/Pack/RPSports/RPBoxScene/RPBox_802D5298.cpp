#include <Pack/types_pack.h>

// Extern Functions
extern "C" void* __nw__FUl(u32 size);

// Extern Data
extern f32 lbl_804C4E10;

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
 * @brief Adds the specified bits to the two masks of the object
 *
 * @param pObj Object to update
 * @param bits Bits to add
 */
extern "C" void fn_802D5570(Unk802D5298* pObj, u32 bits) {
    pObj->unk138 |= bits;
    pObj->unk13C |= bits;
}
