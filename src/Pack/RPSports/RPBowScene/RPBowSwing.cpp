#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>
#include <string.h>

/**
 * @brief Object pointed to by 0x8 of the object this unit operates on
 */
struct Unk8031C3C0Inner {
    // total size: 0x1A4
    u8 pad_00[0x198];  // offset 0x0, size 0x198
    s32 field_0x198;   // offset 0x198, size 0x4
    s32 field_0x19C;   // offset 0x19C, size 0x4
    s32 field_0x1A0;   // offset 0x1A0, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk8031C388 {
    // total size: 0x14C
    u8 pad_00[0x4];                // offset 0x0, size 0x4
    u32 field_0x04;                // offset 0x4, size 0x4
    Unk8031C3C0Inner* pInner;      // offset 0x8, size 0x4
    u8 pad_0C[0x54];               // offset 0xC, size 0x54
    s32 field_0x60;                // offset 0x60, size 0x4
    u8 pad_64[0x88];               // offset 0x64, size 0x88
    f32 field_0xEC;                // offset 0xEC, size 0x4
    f32 field_0xF0;                // offset 0xF0, size 0x4
    f32 field_0xF4;                // offset 0xF4, size 0x4
    f32 field_0xF8;                // offset 0xF8, size 0x4
    s32 field_0xFC;                // offset 0xFC, size 0x4
    f32 field_0x100;               // offset 0x100, size 0x4
    f32 field_0x104;               // offset 0x104, size 0x4
    s32 field_0x108;               // offset 0x108, size 0x4
    s32 field_0x10C;               // offset 0x10C, size 0x4
    s32 field_0x110;               // offset 0x110, size 0x4
    u8 field_0x114;                // offset 0x114, size 0x1
    u8 pad_115[0x3];               // offset 0x115, size 0x3
    f32 field_0x118;               // offset 0x118, size 0x4
    s32 field_0x11C;               // offset 0x11C, size 0x4
    s32 field_0x120;               // offset 0x120, size 0x4
    u8 pad_124[0x4];               // offset 0x124, size 0x4
    s32 field_0x128;               // offset 0x128, size 0x4
    f32 field_0x12C;               // offset 0x12C, size 0x4
    s32 field_0x130;               // offset 0x130, size 0x4
    f32 field_0x134;               // offset 0x134, size 0x4
    f32 field_0x138;               // offset 0x138, size 0x4
    s32 field_0x13C;               // offset 0x13C, size 0x4
    f32 field_0x140;               // offset 0x140, size 0x4
    f32 field_0x144;               // offset 0x144, size 0x4
    s32 field_0x148;               // offset 0x148, size 0x4
};

/**
 * @brief Block of the object that fn_8031EB18 clears
 */
struct Unk8031EB18State {
    // total size: 0xDC
    u8 pad_00[0xC];   // offset 0x0, size 0xC
    s32 field_0x0C;   // offset 0xC, size 0x4
    s32 field_0x10;   // offset 0x10, size 0x4
    u8 pad_14[0xC8];  // offset 0x14, size 0xC8
};

/**
 * @brief Object reset by fn_8031EB18 and fn_8031EB70
 */
struct Unk8031EB18 {
    // total size: 0xEC
    u8 pad_00[0xC];         // offset 0x0, size 0xC
    u8 field_0x0C;          // offset 0xC, size 0x1
    u8 pad_0D[0x3];         // offset 0xD, size 0x3
    Unk8031EB18State state; // offset 0x10, size 0xDC
};

// Declarations of functions defined in other units
extern "C" void* fn_801C71F4(void* pObj, u32 arg);

/**
 * @brief Unused
 */
extern "C" void fn_8031ECB0() {}

/**
 * @brief Initializes the swing object and creates its state object
 *
 * @param pObj Unknown object
 * @param arg Unknown
 */
extern "C" void fn_8031EBC8(Unk8031C388* pObj, u32 arg) {
    void* pChild;

    pObj->field_0x04 = arg;

    pChild = ::operator new(0x1B8);
    if (pChild != NULL) {
        pChild = fn_801C71F4(pChild, 0x200);
    }

    pObj->pInner = (Unk8031C3C0Inner*)pChild;

    pObj->field_0xEC = 0.5f;
    pObj->field_0xF0 = 2.0f;
    pObj->field_0xF4 = 1.2f;
    pObj->field_0xF8 = 1.2f;
    pObj->field_0xFC = 8;
    pObj->field_0x100 = 7.0f;
    pObj->field_0x104 = 3.8f;
    pObj->field_0x108 = 8;
    pObj->field_0x10C = 8;
    pObj->field_0x110 = 5;
    pObj->field_0x114 = 1;
    pObj->field_0x118 = 1.0f;
    pObj->field_0x11C = 3;
    pObj->field_0x120 = 6;
    pObj->field_0x128 = 6;
    pObj->field_0x12C = -0.15f;
    pObj->field_0x130 = 0x28;
    pObj->field_0x134 = -2.6f;
    pObj->field_0x138 = -0.6f;
    pObj->field_0x13C = 8;
    pObj->field_0x140 = -2.1991131f;
    pObj->field_0x144 = -0.6f;
    pObj->field_0x148 = 0xA;
}

/**
 * @brief Resets the state of the object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8031EB70(Unk8031EB18* pObj) {
    memset(&pObj->state, 0, 0xDC);
    memset(&pObj->field_0x0C, 0, 1);
    pObj->state.field_0x0C = 0;
    pObj->state.field_0x10 = -1;
}

/**
 * @brief Resets the state of the object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8031EB18(Unk8031EB18* pObj) {
    memset(&pObj->state, 0, 0xDC);
    memset(&pObj->field_0x0C, 0, 1);
    pObj->state.field_0x0C = 0;
    pObj->state.field_0x10 = -1;
}

/**
 * @brief Tests whether any of the three counters is still running
 *
 * @param pObj Unknown object
 */
extern "C" BOOL fn_8031C3C0(Unk8031C388* pObj) {
    Unk8031C3C0Inner* pInner = pObj->pInner;

    if (pInner->field_0x198 < 0 && pInner->field_0x19C < 0 &&
        pInner->field_0x1A0 < 0) {
        return FALSE;
    }

    return TRUE;
}

/**
 * @brief Unknown, reports the index tracked by the state machine
 *
 * @param pObj Unknown object
 * @param[out] pOut Value written when the index is valid
 * @param[out] pIndex Index written when it is valid
 *
 * @return Whether the index was valid
 */
extern "C" BOOL fn_8031C388(Unk8031C388* pObj, f32* pOut, u32* pIndex) {
    if (pObj->field_0x60 != 0 && pObj->field_0x60 < pObj->field_0x11C) {
        *pOut = 1.0f;
        *pIndex = pObj->field_0x120;
        return TRUE;
    }

    return FALSE;
}
