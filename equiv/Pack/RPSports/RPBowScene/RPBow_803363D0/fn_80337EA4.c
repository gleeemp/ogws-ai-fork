#include <types.h>
#include <string.h>

#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>

// Declarations of functions defined in other units
extern "C" s32 fn_801F93FC(void* pObj);
extern "C" void fn_80347BA8(void* pObj);

extern "C" void fn_80327330__7BowlingFPQ27Bowling11LaneContextPQ27Bowling9PinStatus(void* pLane, void* pPinStatus);
extern "C" void ResetPinSetterState__7BowlingFPQ27Bowling11LaneContextUc(void* pLane, u8 state);
extern "C" void fn_803305D8(void* pObj);
extern "C" void fn_8032F6DC(void* pObj, void* p1, void* p2);
extern "C" void fn_803231A4(void* p1, void* p2, void* p3, void* p4,
                            void* p5, u8 arg, f32 f);
extern "C" void fn_8031C078(void* pObj);
extern "C" void fn_80316B08(void* pObj, s32 index, u8 value);
extern "C" void fn_80316C04(void* pObj, s32 value);

// Data defined in other units
extern void* lbl_804BF740;
extern f32 lbl_804C62A0;

/**
 * @brief Object operated on by this function (the unit's Unk803363D0)
 */
struct SceneState {
    u8 pad_00[0x4];         // offset 0x0, size 0x4
    void* pUnk_0x04;        // offset 0x4, size 0x4
    void* pUnk_0x08;        // offset 0x8, size 0x4
    void* pUnk_0x0C;        // offset 0xC, size 0x4
    void* pUnk_0x10;       // offset 0x10, size 0x4
    void* pLane;            // offset 0x14, size 0x4
    void* pUnk_0x18;        // offset 0x18, size 0x4
    void* pUnk_0x1C;        // offset 0x1C, size 0x4
    void* pUnk_0x20;        // offset 0x20, size 0x4
    void** pTable;          // offset 0x24, size 0x4
    void* pUnk_0x28;        // offset 0x28, size 0x4
    u8 pad_2C[0x8];         // offset 0x2C, size 0x8
    s32 field_0x34;         // offset 0x34, size 0x4
    s32 field_0x38;         // offset 0x38, size 0x4
    u8 field_0x3C;          // offset 0x3C, size 0x1
    u8 pad_3D[0x3];         // offset 0x3D, size 0x3
    u32 field_0x40;         // offset 0x40, size 0x4
    s32 field_0x44;         // offset 0x44, size 0x4
    u32 field_0x48;         // offset 0x48, size 0x4
    u32 field_0x4C;         // offset 0x4C, size 0x4
    u8 field_0x50;          // offset 0x50, size 0x1
    u8 field_0x51;          // offset 0x51, size 0x1
    u8 field_0x52;          // offset 0x52, size 0x1
    u8 pad_53[0x1];         // offset 0x53, size 0x1
    f32 field_0x54;         // offset 0x54, size 0x4
    f32 field_0x58;         // offset 0x58, size 0x4
    u8 pad_5C[0xC];         // offset 0x5C, size 0xC
    u32 field_0x68;         // offset 0x68, size 0x4
};

/**
 * @brief Per-lane state block that this function clears and fills in
 */
struct LaneState {
    u8 pad_00[0x4];         // offset 0x0, size 0x4
    u32 field_0x04;        // offset 0x4, size 0x4
    u32 field_0x08;         // offset 0x8, size 0x4
    u8 buf_0x0C[0x380];     // offset 0xC, size 0x380 (cleared by memset)
    s32 field_0x38C;        // offset 0x38C, size 0x4
    s32 field_0x390;        // offset 0x390, size 0x4
    s32 field_0x394;        // offset 0x394, size 0x4
    s32 field_0x398;        // offset 0x398, size 0x4
    s32 field_0x39C;        // offset 0x39C, size 0x4
    s32 field_0x3A0;        // offset 0x3A0, size 0x4
    s32 field_0x3A4;        // offset 0x3A4, size 0x4
    s32 field_0x3A8;        // offset 0x3A8, size 0x4
    s32 field_0x3AC;        // offset 0x3AC, size 0x4
    s32 field_0x3B0;        // offset 0x3B0, size 0x4
    s32 field_0x3B4;        // offset 0x3B4, size 0x4
    s32 field_0x3B8;        // offset 0x3B8, size 0x4
    s32 field_0x3BC;        // offset 0x3BC, size 0x4
    s32 field_0x3C0;        // offset 0x3C0, size 0x4
    s32 field_0x3C4;        // offset 0x3C4, size 0x4
    u8 field_0x3C8;         // offset 0x3C8, size 0x1
    u8 field_0x3C9;         // offset 0x3C9, size 0x1
    u8 field_0x3CA;         // offset 0x3CA, size 0x1
    u8 pad_3CB[0x1];        // offset 0x3CB, size 0x1
    u32 field_0x3CC;        // offset 0x3CC, size 0x4
    u8 pad_3D0[0x8];        // offset 0x3D0, size 0x8
    u32 field_0x3D8;        // offset 0x3D8, size 0x4
    u32 field_0x3DC;        // offset 0x3DC, size 0x4
};

/**
 * @brief Initializes the lane state of this object
 *
 * Behaviour-equivalent C, not a byte match. The first byte of pValues is read
 * before the calls (retail reads it after them); the 0x38 = -1 store is kept
 * volatile so the write order matches retail.
 *
 * @param pThis Unknown object
 * @param arg1 Stored as a byte at 0x3C
 * @param pValues Four bytes copied into the object at 0x8, one per index
 * @param laneFlag Stored as a byte in the lane
 * @param count Clamped to 9 when it reaches 10
 * @param active Zero selects state 0, otherwise state 1
 */
extern "C" void fn_80337EA4(SceneState* pThis, u32 /*unused*/, u32 arg1,
                            u8* pValues, u32 laneFlag, s32 count,
                            u32 /*unused*/, u32 active) {
    const u8 firstValue = pValues[0];
    if (fn_801F93FC(lbl_804BF740) == 0) {
        fn_80347BA8(pThis->pTable);
    }

    if (count >= 10) {
        count = 9;
    }

    if (active != 0) {
        pThis->field_0x34 = 0;
    } else {
        pThis->field_0x34 = 1;
    }
    *(volatile s32*)&pThis->field_0x38 = -1;
    pThis->field_0x38 = 0;

    s32 idx = fn_801F93FC(lbl_804BF740);
    LaneState* pLane = static_cast<LaneState*>(pThis->pLane);
    u32 value = *(u32*)((u8*)pThis->pTable + idx * 4 + 0xC);

    pLane->field_0x04 = 4;
    pLane->field_0x08 = 0;
    memset(pLane->buf_0x0C, 0, 0x380);

    pLane->field_0x3CA = (u8)laneFlag;
    pLane->field_0x398 = -1;
    pLane->field_0x394 = -1;
    pLane->field_0x390 = -1;
    pLane->field_0x38C = -1;
    pLane->field_0x39C = 10;
    pLane->field_0x3B4 = -1;
    pLane->field_0x3B8 = -1;
    pLane->field_0x3BC = -1;
    pLane->field_0x3C0 = -1;
    pLane->field_0x3C4 = 10;
    pLane->field_0x3C8 = 0;
    pLane->field_0x3C9 = 0;
    pLane->field_0x3A0 = -1;
    pLane->field_0x3A4 = -1;
    pLane->field_0x3A8 = -1;
    pLane->field_0x3AC = -1;
    pLane->field_0x3B0 = 10;
    pLane->field_0x3CC = (u32)count;
    pLane->field_0x3D8 = 0;
    pLane->field_0x3DC = value;

    pLane->field_0x3D8 = fn_801F93FC(lbl_804BF740);
    *(s32*)((u8*)pThis->pUnk_0x1C + 0x294C) = 3;

    fn_80327330__7BowlingFPQ27Bowling11LaneContextPQ27Bowling9PinStatus(pThis->pUnk_0x1C, (u8*)pThis->pLane + 0x38C);
    ResetPinSetterState__7BowlingFPQ27Bowling11LaneContextUc(pThis->pUnk_0x1C, 0);
    fn_803305D8(pThis->pUnk_0x04);
    fn_8032F6DC(pThis->pUnk_0x04, pThis->pUnk_0x28, pThis->pLane);
    fn_803231A4(pThis->pUnk_0x18, pThis->pTable, pThis->pUnk_0x20,
                pThis->pUnk_0x1C, pThis->pUnk_0x0C, firstValue,
                lbl_804C62A0);
    fn_8031C078(pThis->pUnk_0x10);

    pThis->field_0x3C = (u8)arg1;

    for (s32 i = 0; i < 4; i++) {
        fn_80316B08(pThis->pUnk_0x08, i, pValues[i]);
    }

    pThis->field_0x40 = (u32)pValues;
    pThis->field_0x44 = 3;
    pThis->field_0x48 = 0;
    pThis->field_0x4C = 0;
    fn_80316C04(pThis->pUnk_0x08, 1);

    *(u8*)((u8*)pThis->pUnk_0x08 + 0x1F3) = 0;
    *(s32*)((u8*)*(void**)((u8*)pThis->pUnk_0x08 + 0x4) + 0x44) = 2;
    pThis->field_0x51 = 0;
    pThis->field_0x52 = (u8)active;
    pThis->field_0x58 = lbl_804C62A0;
    pThis->field_0x54 = lbl_804C62A0;
    pThis->field_0x68 = 0;
    *(u8*)((u8*)pThis->pUnk_0x1C + 0x1FF3) = 0;
    pThis->field_0x50 = 1;
}
