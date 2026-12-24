// Behaviour-equivalent tier: the bowling scene's context reset (fn_8032EFFC), written
// from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPSports/RPBowScene/RPBowSceneObjects.h>

// Callees of this unit: their bodies are matched in RPBow_8032EA58.cpp, so the harness
// compares a call to them by its arguments instead of running either side's copy.
extern "C" void fn_8032F6C0(Bowling::Unk8032EA58* pObj, u32 value, u32 next);
extern "C" void fn_803305D8(Bowling::Unk8032EA58* pObj);

// Callees of other units
extern "C" void fn_80347BA8(void* pPad);
extern "C" void fn_803231A4(void* p1, void* p2, void* p3, void* p4, void* p5,
                            u8 flag, f32 scale);
extern "C" void fn_8031C078(void* pObj);
extern "C" void fn_80316B08(void* pObj, s32 index, u8 value);
extern "C" void fn_80316C04(void* pObj, s32 value);
extern "C" void fn_803472EC(void* pNpc);

// Globals of the units beside this one
extern "C" u8 lbl_804BF9E8;
extern "C" u8 lbl_804BF9E9;

/**
 * @brief Controller pad wrapper the scene keeps at unkPtr_0x114
 *
 * // fabricated: RPBow_803475E4.cpp keeps this type locally, not in a header
 */
struct BowPad {
    s32 mId;             // at 0x0
    s32 mIndex;          // at 0x4
    u8 mEnabled;         // at 0x8
    u8 mLatch;           // at 0x9
    u8 pad_0A[0x2];      // at 0xA
    s32 mField_0xC[4];   // at 0xC
};

/**
 * @brief Flat view of the lane state's header, the part Unk803CA274 leaves unnamed
 *
 * // fabricated: the names say what fn_8032EFFC stores there, the offsets come from the
 * disassembly; Unk803CA274 covers the pin status and the entry array behind them
 */
struct Unk803CA274State {
    u8 pad_00[0x8];    // at 0x00
    s32 field_0x08;    // at 0x08
    s32 field_0x0C;    // at 0x0C
    s32 field_0x10;    // at 0x10
    s32 field_0x14;    // at 0x14
    s32 field_0x18;    // at 0x18
    u8 field_0x1C;     // at 0x1C
    u8 field_0x1D;     // at 0x1D
    u8 pad_1E[0x2];    // at 0x1E
    s32 field_0x20;    // at 0x20
    u8 field_0x24;     // at 0x24
    u8 pad_25[0x3];    // at 0x25
    u32 field_0x28;    // at 0x28
    u8 pad_2C[0x8];    // at 0x2C
    s32 field_0x34;    // at 0x34
};

/**
 * @brief Resets the bowling scene's lane state, pin status and object manager for a new run
 *
 * @param pObj Scene object
 * @param count Number of byte entries
 * @param value Value stored in the saved state's byte
 * @param pFlags Flags array
 * @param flag Flag stored in the lane state
 * @param unused Unused
 * @param state Initial state
 */
extern "C" void fn_8032EFFC(Bowling::Unk8032EA58* pObj, s32 count, void* value,
                            u8* pFlags, void* flag, void* unused, s32 state) {
    (void)unused;

    fn_80347BA8(pObj->view_0x00.pUnk_0x28);

    Unk803CA274* pLane = pObj->view_0x00.pLaneState;
    Unk803CA274State* pLaneState = (Unk803CA274State*)pLane;

    pObj->view_0x34.field_0x3C = 0;
    pObj->view_0x34.field_0x40 = 0;
    pLaneState->field_0x28 = (u32)pFlags;
    pLaneState->field_0x08 = 0;
    pLaneState->field_0x0C = 0;
    pLaneState->field_0x10 = 0;
    pLaneState->field_0x14 = 0;
    pLane->field_0x38.pinBits[0] = pLane->field_0x38.pinBits[1] =
        pLane->field_0x38.pinBits[2] = pLane->field_0x38.pinBits[3] = -1;
    pLane->field_0x38.pinCount = 10;
    pLaneState->field_0x18 = state >= 0 ? state : 9;
    pLaneState->field_0x1C = 0;
    pLaneState->field_0x1D = 0;
    pLaneState->field_0x20 = 0;
    pLaneState->field_0x34 = count;
    pLaneState->field_0x24 = (u8)(u32)flag;

    for (s32 i = 0; i < 44; i++) {
        pLane->mEntries[i].unk3C[0] = pLane->mEntries[i].unk3C[1] =
            pLane->mEntries[i].unk3C[2] = pLane->mEntries[i].unk3C[8] = 0;
    }

    pObj->view_0x00.pLaneManager->ResetLanePinsAndAnimations();
    fn_803305D8(pObj->view_0x00.pSceneState);
    fn_8032F6C0(pObj->view_0x00.pSceneState, (u32)pObj->view_0x00.pUnk_0x2C,
                (u32)pObj->view_0x00.pLaneState);
    fn_803231A4(pObj->view_0x00.pUnk_0x18, pObj->view_0x00.pUnk_0x28,
                pObj->view_0x00.pUnk_0x20, pObj->view_0x00.pLaneManager->pLanes[0],
                pObj->view_0x00.pUnk_0x0C, pFlags[0], 0.0f);
    pObj->view_0x00.pContext->LinkNpcLanes(
        pObj->view_0x00.pLaneManager,
        (Bowling::SceneObjectManager*)pObj->view_0x00.pUnk_0x08);
    fn_8031C078(pObj->view_0x00.pUnk_0x10);

    pObj->view_0x34.field_0x4C = (u8)(u32)value;
    for (s32 i = 0; i < count; i++) {
        fn_80316B08(pObj->view_0x00.pUnk_0x08, i, pFlags[i]);
    }
    pObj->view_0x34.pUnk_0x50 = pFlags;

    for (s32 i = 0; i < 4; i++) {
        fn_803472EC(
            ((Bowling::SceneObjectManager*)pObj->view_0x00.pUnk_0x08)->entities.playerLaneNpcs[i]);
    }
    for (s32 i = 0; i < 4; i++) {
        ((Bowling::SceneObjectManager*)pObj->view_0x00.pUnk_0x08)->entities.BackgroundNpcs[i]->Reset();
    }

    ((Bowling::SceneObjectManager*)pObj->view_0x00.pUnk_0x08)->field_0x1F2 = 1;
    ((Bowling::SceneObjectManager*)pObj->view_0x00.pUnk_0x08)->field_0x1F1 = 1;
    fn_80316C04(pObj->view_0x00.pUnk_0x08, 0);

    pObj->view_0x34.field_0x54 = 0;
    pObj->bytes_0x70.field_0x71 = 0;
    pObj->bytes_0x70.field_0x72 = 1;
    pObj->view_0x34.field_0x5C = 0.0f;
    pObj->view_0x34.field_0x58 = 0.0f;
    ((Bowling::SceneObjectManager*)pObj->view_0x00.pUnk_0x08)->entities.balls[0]->index =
        ((BowPad*)pObj->view_0x00.pUnk_0x28)->mField_0xC[0];
    lbl_804BF9E9 = 0;
    lbl_804BF9E8 = 0;
}
