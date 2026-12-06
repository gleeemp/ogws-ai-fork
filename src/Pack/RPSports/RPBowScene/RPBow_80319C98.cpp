#include <Pack/RPSports/RPBowScene/bowling.h>

/**
 * @brief Object pointed to by 0x178 of the object this unit operates on
 */
struct Unk80319C98Layout {
    // total size: 0x1C
    u8 pad_00[0x18];  // offset 0x0, size 0x18
    f32 field_0x18;   // offset 0x18, size 0x4
};

/**
 * @brief Block of the object that fn_8031C078 clears
 */
struct Unk80319C98State {
    // total size: 0xDC
    u8 pad_00[0x38];  // offset 0x0, size 0x38
    f32 field_0x38;   // offset 0x38, size 0x4
    u8 pad_3C[0x5C];  // offset 0x3C, size 0x5C
    f32 field_0x98;   // offset 0x98, size 0x4
    u8 pad_9C[0x40];  // offset 0x9C, size 0x40
};

/**
 * @brief Object operated on by this unit
 */
struct Unk80319C98 {
    // total size: 0x338
    u8 pad_00[0x178];            // offset 0x0, size 0x178
    Unk80319C98Layout* pLayout;  // offset 0x178, size 0x4
    Unk80319C98State state;      // offset 0x17C, size 0xDC
    u8 pad_258[0x38];            // offset 0x258, size 0x38
    f32 field_0x290;             // offset 0x290, size 0x4
    f32 field_0x294;             // offset 0x294, size 0x4
    u8 pad_298[0x90];            // offset 0x298, size 0x90
    s32 field_0x328;             // offset 0x328, size 0x4
    u8 pad_32C[0x4];             // offset 0x32C, size 0x4
    void* pUnk80348158;          // offset 0x330, size 0x4
    u8 field_0x334;              // offset 0x334, size 0x1
    u8 pad_335[0x3];             // offset 0x335, size 0x3
};

// Declarations of functions defined in other units
extern "C" void fn_80348810(void* pUnk);

/**
 * @brief Unknown, blend factor used while the state is 3 or 4
 *
 * @param pObj Unknown object
 */
extern "C" f32 fn_8031B388(Unk80319C98* pObj) {
    if ((u32)(pObj->field_0x328 - 3) <= 1) {
        return pObj->state.field_0x98 *
               ((1.0f - pObj->field_0x294) * pObj->state.field_0x38 +
                pObj->field_0x294);
    }

    return 1.0f;
}

/**
 * @brief Unknown, blend factor used while the state is 3 or 4
 *
 * @param pObj Unknown object
 */
extern "C" f32 fn_8031B3C0(Unk80319C98* pObj) {
    if ((u32)(pObj->field_0x328 - 3) <= 1) {
        return pObj->state.field_0x98 *
               (-pObj->field_0x290 * pObj->state.field_0x38 +
                pObj->field_0x290);
    }

    return 1.0f;
}

/**
 * @brief Resets the state of the object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8031C078(Unk80319C98* pObj) {
    pObj->pLayout->field_0x18 = 1.0f;
    fn_80348810(pObj->pUnk80348158);
    memset(&pObj->state, 0, 0xDC);
    pObj->field_0x328 = -1;
    pObj->field_0x334 = 0;
}
