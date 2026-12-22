#include <types.h>

// Declarations of data defined in other units
extern "C" float lbl_804A4770[3];
extern "C" float lbl_804BF670[2];
extern "C" float lbl_804C2D9C;
extern "C" float lbl_804C2DA0;

/**
 * @brief Object with floats at offsets 0x38 and 0x90..0xB4
 */
struct Unk80240D58 {
    u8 pad_00[0x38];
    float mField38; // offset 0x38, size 0x4
    u8 pad_3C[0x90 - 0x3C];
    float mField90; // offset 0x90, size 0x4
    float mField94; // offset 0x94, size 0x4
    float mField98; // offset 0x98, size 0x4
    float mField9C; // offset 0x9C, size 0x4
    float mFieldA0; // offset 0xA0, size 0x4
    float mFieldA4; // offset 0xA4, size 0x4
    float mFieldA8; // offset 0xA8, size 0x4
    float mFieldAC; // offset 0xAC, size 0x4
    float mFieldB0; // offset 0xB0, size 0x4
    u32 mFieldB4;   // offset 0xB4, size 0x4
};

/**
 * @brief Seeds the object's scale/position fields from the shared transform constants
 */
extern "C" void fn_80240D58(Unk80240D58* pObj) {
    pObj->mField38 = lbl_804C2DA0;
    pObj->mField90 = lbl_804BF670[0];
    pObj->mField94 = lbl_804BF670[1];
    pObj->mField98 = lbl_804A4770[0];
    pObj->mField9C = lbl_804A4770[1];
    pObj->mFieldA0 = lbl_804A4770[2];
    pObj->mFieldA4 = lbl_804A4770[0];
    pObj->mFieldA8 = lbl_804A4770[1];
    pObj->mFieldAC = lbl_804A4770[2];
    pObj->mFieldB0 = lbl_804C2D9C;
    pObj->mField90 = lbl_804BF670[0];
    pObj->mField94 = lbl_804BF670[1];
    pObj->mFieldB4 = 1;
}
