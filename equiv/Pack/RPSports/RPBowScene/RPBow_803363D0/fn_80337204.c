// Behaviour-equivalent tier: starts the lane's round, resets the pin setter
// and audio, and uploads the lane transform each frame; written from the
// disassembly, certified by equiv_test, not by bytes.
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel.h>
#include <string.h>

// Declarations of functions defined in other units
extern "C" s32 fn_801F93FC(void* pObj);
extern "C" void fn_8031B3C0(void* pObj);
extern "C" void fn_8031F28C(void* pObj, s32 arg);
extern "C" void fn_8031FDC4(void* pObj, s32 arg0, s32 arg1);
extern "C" void fn_8031EFE4(nw4r::math::MTX34* pOut, void* pObj);
extern "C" s32 fn_80347AC4(void* pPad);
extern "C" u32 fn_80347B0C(void* pPad);
extern "C" void fn_80347C9C(void* pPad, s32 id);

namespace Bowling {

void fn_80327330(LaneContext* pLane, PinStatus* pStatus);
void ResetPinSetterState(LaneContext* pLane, u8 state);

} // namespace Bowling

// Data defined in other units
extern void* lbl_804BF740;
extern char lbl_80392CC0[];

/**
 * @brief Flags object toggled by the scene state
 */
struct SceneFlags {
    u8 mBytes[0x24]; // at 0x0

    void setFlag(s32 idx) {
        mBytes[idx] = 1;
        mBytes[0x22] = 0;
    }

    void clearFlag(s32 idx) {
        mBytes[idx] = 0;
        mBytes[0x22] = 0;
    }
};

/**
 * @brief Controller pad wrapper
 */
struct BowPad {
    s32 mId;           // at 0x0
    s32 mIndex;        // at 0x4
    u8 mEnabled;       // at 0x8
    u8 mLatch;         // at 0x9
    u8 pad_0xA[0x2];   // at 0xA
    s32 mField_0xC[4]; // at 0xC
};

/**
 * @brief State object of the lane renderer
 */
struct LaneRenderState {
    u8 pad_00[0x328]; // at 0x0
    s32 field_0x328;  // at 0x328
    s32 field_0x32C;  // at 0x32C
    u8 pad_330[0x4];  // at 0x330
    u8 field_0x334;   // at 0x334
    u8 pad_335[0x3];  // at 0x335
    s32 field_0x338;  // at 0x338
};

/**
 * @brief Transform index object of the lane renderer
 */
struct LaneIndex {
    u8 pad_00[0x8]; // at 0x0
    s32 field_0x08; // at 0x8
};

/**
 * @brief One entry of the lane's four-entry table
 */
struct LaneEntry {
    u8 pad_00[0xD0]; // at 0x0
    s32 field_0xD0;  // at 0xD0
    u8 pad_D4[0xC];  // at 0xD4
};

/**
 * @brief Per-lane state block operated on by this function
 */
struct LaneState {
    u8 pad_00[0x4];                // at 0x0
    u32 field_0x04;                // at 0x4
    s32 field_0x08;                // at 0x8
    LaneEntry entries[4];          // at 0xC, size 0x380
    Bowling::PinStatus pinStatus;  // at 0x38C
    Bowling::PinStatus pinStatus2; // at 0x3A0
    Bowling::PinStatus pinStatus3; // at 0x3B4
    u8 field_0x3C8;                // at 0x3C8
    u8 field_0x3C9;                // at 0x3C9
    u8 field_0x3CA;                // at 0x3CA
    u8 pad_3CB;                    // at 0x3CB
    s32 field_0x3CC;               // at 0x3CC
    u8 pad_3D0[0x8];               // at 0x3D0
    u32 field_0x3D8;               // at 0x3D8
    u32 field_0x3DC;               // at 0x3DC
};

/**
 * @brief Object operated on by this function (the unit's Unk803363D0)
 */
struct SceneState {
    u8 pad_00[0x4];                       // at 0x0
    SceneFlags* pFlags;                   // at 0x4
    Bowling::SceneObjectManager* pObjects; // at 0x8
    LaneIndex* pIndex;                    // at 0xC
    LaneRenderState* pRenderState;        // at 0x10
    LaneState* pLane;                     // at 0x14
    u8 pad_18[0x4];                       // at 0x18
    Bowling::LaneContext* pLaneContext;   // at 0x1C
    u8 pad_20[0x4];                       // at 0x20
    BowPad* pPad;                         // at 0x24
    u8 pad_28[0xC];                       // at 0x28
    s32 field_0x34;                       // at 0x34
    s32 field_0x38;                       // at 0x38
};

/**
 * @brief Returns the lane's current value, falling back to the indexed entry
 */
static s32 GetLaneValue(LaneState* pLane) {
    s32 value = pLane->field_0x3CC;
    if (value < 0) {
        value = pLane->entries[pLane->field_0x08].field_0xD0;
    }
    return value;
}

/**
 * @brief Updates the lane state of this object each frame
 *
 * @param pThis Unknown object
 */
extern "C" void fn_80337204(SceneState* pThis) {
    if (pThis->field_0x38 == 0) {
        LaneState* pLane = pThis->pLane;
        s32 value = GetLaneValue(pLane);

        LaneRenderState* pRenderState = pThis->pRenderState;
        if (pRenderState->field_0x328 != 8) {
            pRenderState->field_0x328 = 8;
            pRenderState->field_0x32C = -1;
            pRenderState->field_0x334 = 0;
        }
        pRenderState->field_0x338 = value;

        pThis->pFlags->setFlag(0x11);
        fn_8031FDC4(pThis->pIndex, 1, 0);

        pLane = pThis->pLane;
        value = GetLaneValue(pLane);

        pThis->pLaneContext->field_0x294C = value + 3;
        Bowling::fn_80327330(pThis->pLaneContext, &pLane->pinStatus);
        Bowling::ResetPinSetterState(pThis->pLaneContext, 0);
        fn_80347C9C(pThis->pPad, fn_801F93FC(lbl_804BF740));
        pThis->pIndex->field_0x08 = fn_801F93FC(lbl_804BF740);

        s32 idx = fn_801F93FC(lbl_804BF740);
        pThis->pObjects->entities.balls[0]->index = pThis->pPad->mField_0xC[idx];

        RPSndAudioMgr::instance()->startWaveSound(lbl_80392CC0 + 0x4B);
    }

    bool flag = false;

    if (fn_80347AC4(pThis->pPad) != 0 && pThis->field_0x38 > 10) {
        u32 remote = fn_80347B0C(pThis->pPad);
        RPSndAudioMgr::instance()->startSystemSeWithRemote(lbl_80392CC0,
                                                           remote);

        remote = fn_80347B0C(pThis->pPad);
        RPSndAudioMgr::instance()->startSystemSeWithRemote(lbl_80392CC0 + 0x23,
                                                           remote);
        flag = true;
    }

    if (pThis->field_0x38 == 0x258) {
        flag = true;
    }

    if (flag) {
        pThis->field_0x34 = 2;
        pThis->field_0x38 = -1;
        pThis->pFlags->clearFlag(0x11);
        pThis->pFlags->clearFlag(0x07);
    }

    fn_8031B3C0(pThis->pRenderState);
    fn_8031F28C(pThis->pIndex, 0);

    nw4r::math::MTX34 mtx;
    fn_8031EFE4(&mtx, pThis->pIndex);
    pThis->pLaneContext->throwContext.ballMtx = mtx;
}
