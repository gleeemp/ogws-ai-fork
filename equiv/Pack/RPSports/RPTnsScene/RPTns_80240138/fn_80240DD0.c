#include <types.h>

// Declarations of data defined in other units
extern "C" f32 lbl_804A4770[3];
extern "C" f32 lbl_804BF670[2];
extern "C" f32 lbl_804C2DA0;
extern "C" f32 lbl_804C2DD8;
extern "C" u32 lbl_804A47AC[];

/**
 * @brief Nine-word block copied verbatim from lbl_804A47AC
 */
struct Unk36 {
    u32 words[9];
};

/**
 * @brief Object initialized with the shared transform values
 */
struct Unk80240DD0 {
    u8 pad_00[0x8];
    f32 mField08;   // offset 0x8, size 0x4
    f32 mField0C;   // offset 0xC, size 0x4
    f32 mField10;   // offset 0x10, size 0x4
    Unk36 mField14; // offset 0x14, size 0x24
    f32 mField38;   // offset 0x38, size 0x4
    u8 pad_3C[0x24];
    u32 mField60;   // offset 0x60, size 0x4
    Unk36 mField64; // offset 0x64, size 0x24
    u8 pad_88[0x8];
    f32 mField90;   // offset 0x90, size 0x4
    f32 mField94;   // offset 0x94, size 0x4
    f32 mField98;   // offset 0x98, size 0x4
    f32 mField9C;   // offset 0x9C, size 0x4
    f32 mFieldA0;   // offset 0xA0, size 0x4
    f32 mFieldA4;   // offset 0xA4, size 0x4
    f32 mFieldA8;   // offset 0xA8, size 0x4
    f32 mFieldAC;   // offset 0xAC, size 0x4
    f32 mFieldB0;   // offset 0xB0, size 0x4
    u32 mFieldB4;   // offset 0xB4, size 0x4
};

/**
 * @brief Initializes the object's transform and scale fields
 */
extern "C" void fn_80240DD0(Unk80240DD0* pObj) {
    f32 scale = lbl_804C2DD8;
    pObj->mField08 = lbl_804A4770[0];
    pObj->mField0C = lbl_804A4770[1];
    pObj->mField10 = lbl_804A4770[2];
    pObj->mField14 = *(Unk36*)lbl_804A47AC;
    pObj->mField64 = *(Unk36*)lbl_804A47AC;
    pObj->mField38 = lbl_804C2DA0;
    pObj->mField60 = 0;
    pObj->mField98 = lbl_804A4770[0];
    pObj->mField9C = lbl_804A4770[1];
    pObj->mFieldA0 = lbl_804A4770[2];
    pObj->mFieldA4 = lbl_804A4770[0];
    pObj->mFieldA8 = lbl_804A4770[1];
    pObj->mFieldAC = lbl_804A4770[2];
    pObj->mFieldB0 = scale;
    pObj->mField90 = lbl_804BF670[0];
    pObj->mField94 = lbl_804BF670[1];
    pObj->mFieldB4 = 0;
}
