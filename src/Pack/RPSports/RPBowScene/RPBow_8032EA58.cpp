#include <Pack/RPSports/RPBowScene/bowling.h>

// Declarations of functions defined in other units
extern "C" void fn_8031641C(void* pObj, u32 arg);
extern "C" void fn_803165D8(void* pObj);
extern "C" void fn_8031B3C0(void* pObj);
extern "C" void fn_80320EF8(void* pObj);
extern "C" void fn_80320EFC(void* pObj);
extern "C" void fn_8032F514(void* pObj);

/**
 * @brief Object operated on by this unit
 */
struct Unk8032EA58 {
    // total size: 0x84
    u8 pad_00[0x4];                                // offset 0x0, size 0x4
    void* pUnk_0x04;                               // offset 0x4, size 0x4
    void* pUnk_0x08;                               // offset 0x8, size 0x4
    u8 pad_0C[0x4];                                // offset 0xC, size 0x4
    void* pUnk_0x10;                               // offset 0x10, size 0x4
    u8 pad_14[0x4];                                // offset 0x14, size 0x4
    void* pUnk_0x18;                               // offset 0x18, size 0x4
    Bowling::RPBowGlobalLaneManager* pLaneManager; // offset 0x1C, size 0x4
    u8 pad_20[0x4];                                // offset 0x20, size 0x4
    Bowling::RPBowManagerContext* pContext;        // offset 0x24, size 0x4
    void* pUnk_0x28;                               // offset 0x28, size 0x4
    u8 pad_2C[0x4];                               // offset 0x2C, size 0x4
    u32 field_0x30;                               // offset 0x30, size 0x4
    u8 pad_34[0x8];                               // offset 0x34, size 0x8
    s32 field_0x3C;                                // offset 0x3C, size 0x4
    u8 pad_40[0x28];                               // offset 0x40, size 0x28
    u32 field_0x68;                                // offset 0x68, size 0x4
    u32 field_0x6C;                                // offset 0x6C, size 0x4
    u32 field_0x70;                                // offset 0x70, size 0x4
    u32 field_0x74;                                // offset 0x74, size 0x4
    u32 field_0x78;                                // offset 0x78, size 0x4
    u32 field_0x7C;                               // offset 0x7C, size 0x4
    u32 field_0x80;                                // offset 0x80, size 0x4
};

/**
 * @brief Forwards a state change to the parts of the scene it affects
 *
 * @param pObj Unknown object
 * @param state New state
 * @param event Event that triggered the transition
 */
extern "C" void fn_8032EA58(Unk8032EA58* pObj, u32 state, s32 event) {
    if (event == 2) {
        fn_8031B3C0(pObj->pUnk_0x10);
        fn_8031641C(pObj->pUnk_0x08, state);
    }

    if (state == 1 && event == 6) {
        fn_803165D8(pObj->pUnk_0x08);
        pObj->pLaneManager->TickNpcLanes();

        if (pObj->field_0x3C == 2) {
            fn_80320EF8(pObj->pUnk_0x18);
        }
    }

    if (state == 4 && event == 3) {
        fn_8032F514(pObj->pUnk_0x04);
        fn_80320EFC(pObj->pUnk_0x18);
        pObj->pContext->DebugPrintStates();
    }
}

/**
 * @brief Unused stub
 */
extern "C" void fn_8032EFF8() {}

/**
 * @brief Sets the first of three slots of this object
 *
 * @param pObj Unknown object
 * @param value Value stored in the slot
 * @param next Value stored in the slot after the cleared one
 */
extern "C" void fn_8032F6A4(Unk8032EA58* pObj, u32 value, u32 next) {
    pObj->field_0x70 = next;
    pObj->field_0x68 = 0;
    pObj->field_0x6C = 0;
    pObj->field_0x74 = next;
    pObj->field_0x78 = value;
}

/**
 * @brief Sets the second of three slots of this object
 *
 * @param pObj Unknown object
 * @param value Value stored in the slot
 * @param next Value stored in the slot after the cleared one
 */
extern "C" void fn_8032F6C0(Unk8032EA58* pObj, u32 value, u32 next) {
    pObj->field_0x68 = next;
    pObj->field_0x6C = 0;
    pObj->field_0x70 = 0;
    pObj->field_0x74 = next;
    pObj->field_0x78 = value;
}

/**
 * @brief Sets the third of three slots of this object
 *
 * @param pObj Unknown object
 * @param value Value stored in the slot
 * @param next Value stored in the slot after the cleared one
 */
extern "C" void fn_8032F6DC(Unk8032EA58* pObj, u32 value, u32 next) {
    pObj->field_0x6C = next;
    pObj->field_0x68 = 0;
    pObj->field_0x70 = 0;
    pObj->field_0x74 = next;
    pObj->field_0x78 = value;
}

/**
 * @brief Stores a value in the last slot of this object
 *
 * @param pObj Unknown object
 * @param value Value to store
 */
extern "C" void fn_80330824(Unk8032EA58* pObj, u32 value) {
    pObj->field_0x80 = value;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_8033082C() {}

extern "C" void* memset(void* pDst, int value, u32 size);

/**
 * @brief Saved state copied by fn_803305D8
 */
struct Unk8032EA58State {
    u8 pad_00[0x28]; // offset 0x00, size 0x28
    u32 field_28;    // offset 0x28, size 0x4
    u8 pad_2C[0x4];  // offset 0x2C, size 0x4
    u32 field_30;    // offset 0x30, size 0x4
};

/**
 * @brief Resets the state and saves the previous one
 *
 * @param pObj Unknown object
 */
extern "C" void fn_803305D8(Unk8032EA58* pObj) {
    memset(pObj, 0, 0x34);
    *(Unk8032EA58State*)((u8*)pObj + 0x34) = *(Unk8032EA58State*)pObj;
    pObj->field_0x7C = 0;
    pObj->field_0x30 = 0x270f;
}
