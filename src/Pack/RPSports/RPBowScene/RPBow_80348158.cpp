#include <Pack/RPSports/RPBowScene/bowling.h>

/**
 * @brief One entry of the object's track table
 */
struct BowEntry {
    // total size: 0x74
    u8 pad_0x00[0x4C];  // at 0x0
    f32 field_0x4C;    // at 0x4C
    f32 field_0x50;    // at 0x50
    u8 pad_0x54[0x18];  // at 0x54
    f32 field_0x6C;    // at 0x6C
    u8 pad_0x70[0x4];   // at 0x70
};

/**
 * @brief Object operated on by this unit
 */
struct Unk80348158 {
    // total size: 0x17D0
    u8 pad_00[0x30];         // offset 0x0, size 0x30
    u32 field_0x30;          // offset 0x30, size 0x4
    BowEntry entries[0x34];  // offset 0x34, size 0x1790
    f32 field_0x17C4[3];     // offset 0x17C4, size 0xC
};

extern "C" int sprintf(char* pBuf, const char* pFormat, ...);
extern "C" void fn_801C38B8(char* pStr, int arg, f32 x, f32 y, f32 scale, int flags);

extern "C" {
char lbl_803931C0[];
}

// Declarations of functions defined in other units
extern "C" void fn_803486B0(Unk80348158* pObj);

/**
 * @brief Draws the debug text of the active track entry
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80348158(Unk80348158* pObj) {
    char buf[0x100];
    BowEntry* pEntry = &pObj->entries[pObj->field_0x30];

    sprintf(buf, lbl_803931C0, pEntry);
    fn_801C38B8(buf, -1, 40.0f, 50.0f, 1.0f, 0);
    sprintf(buf, lbl_803931C0 + 0xC, pObj->field_0x17C4[0]);
    fn_801C38B8(buf, -1, 40.0f, 70.0f, 1.0f, 0);
    sprintf(buf, lbl_803931C0 + 0x19, pObj->field_0x17C4[1] * pEntry->field_0x6C);
    fn_801C38B8(buf, -1, 40.0f, 90.0f, 1.0f, 0);
    sprintf(buf, lbl_803931C0 + 0x2A, 1.0f / pEntry->field_0x6C);
    fn_801C38B8(buf, -1, 40.0f, 110.0f, 0.8f, 0);
}

/**
 * @brief Tests whether the object has reached its target height
 *
 * @param pObj Unknown object
 */
extern "C" BOOL fn_80348694(Unk80348158* pObj) {
    return pObj->field_0x17C4[0] >= 0.999f;
}

/**
 * @brief Clears the tracked heights and stores the new identifier
 *
 * @param pObj Unknown object
 * @param id Identifier to store
 */
extern "C" void fn_803487C8(Unk80348158* pObj, u32 id) {
    memset(pObj->field_0x17C4, 0, 0xC);
    pObj->field_0x30 = id;
}

/**
 * @brief Clears the tracked heights and rebuilds the profile
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80348810(Unk80348158* pObj) {
    memset(pObj->field_0x17C4, 0, 0xC);
    pObj->field_0x30 = 0;
    fn_803486B0(pObj);
}
