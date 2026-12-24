// Behaviour-equivalent tier: the bowling unit's shot setup. When the state
// timer is zero it reads the current selection, derives the 17.5/0.0 lane
// offset, resets the layout state and the flags, hands the selected lane to the
// scene, stores the selected entry on the active ball's index and plays the
// training fanfare; then, on a finished selection or at timer 0x258, it moves
// the state machine on, and finally copies the lane matrix into the throw
// context.
// Types as the unit's own source (RPBow_803433E4.cpp) uses them.
#include <Pack/RPAudio.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBowSound.h>
#include <Pack/RPSports/RPBowScene/bowling.h>

// Declarations of data defined in this unit
extern "C" void* lbl_804BF740;
extern "C" char lbl_803930E8[];

extern "C" s32 fn_801F93FC(void* pObj);
extern "C" void fn_80344650(void* pObj, s32 lane, u32 arg2, s32 arg3);
extern "C" void fn_80347C9C(void* pObj, s32 index);
extern "C" s32 fn_80347AC4(void* pObj);
extern "C" u32 fn_80347B0C(void* pObj);
extern "C" f32 fn_8031B3C0(void* pObj);
extern "C" void fn_8031F28C(void* pObj, s32 arg);
extern "C" void fn_8031EFE4(void* pOut, void* pObj);

struct BowUnkFlags;
struct BowUnkState;
struct BowUnkSel;
struct Unk28;

//! @brief Object operated on by this unit
//! @note Skipped from 0x20 to 0x1C7D0
struct Unk803433E4 {
    u8 pad_00[0x4];                   // at 0x0
    BowUnkFlags* p04;                 // at 0x4
    Bowling::SceneObjectManager* p08; // at 0x8
    Bowling::NpcLaneDataHolder* p0C;  // at 0xC
    BowUnkState* p10;                 // at 0x10
    BowUnkSel* p14;                   // at 0x14
    void* p18;                        // at 0x18
    Bowling::LaneContext* p1C;        // at 0x1C
    void* p20;                        // at 0x20
    void* p24;                        // at 0x24
    Unk28* p28;                       // at 0x28
    void* p2C;                        // at 0x2C
    u8 pad_30[0x1C7D0 - 0x30];
    void* p1C7D0;      // at 0x1C7D0
    s32 field_1C7D4;   // at 0x1C7D4
    s32 field_1C7D8;   // at 0x1C7D8
    u8 field_1C7DC;    // at 0x1C7DC
    u8 pad_1C7DD[0x3]; // at 0x1C7DD
    u8* field_1C7E0;   // at 0x1C7E0
    u8 field_1C7E4;    // at 0x1C7E4
    u8 pad_1C7E5[0x3]; // at 0x1C7E5
    f32 field_1C7E8;   // at 0x1C7E8
    u8 field_1C7EC;    // at 0x1C7EC
    u8 field_1C7ED;    // at 0x1C7ED
    u8 field_1C7EE;    // at 0x1C7EE
    u8 pad_1C7EF[0x1]; // at 0x1C7EF
    f32 field_1C7F0;   // at 0x1C7F0
    f32 field_1C7F4;   // at 0x1C7F4
};

//! @brief Small object reached from Unk803433E4::p04
struct BowUnkFlags {
    u8 pad_00[0x7];  // at 0x0
    u8 field_07;     // at 0x7
    u8 pad_08[0x14 - 0x8];
    u8 field_14;     // at 0x14
    u8 pad_15[0x22 - 0x15];
    u8 field_22;     // at 0x22
};

//! @brief Layout-like object reached from Unk803433E4::p10
struct BowUnkState {
    u8 pad_00[0x1A4]; // at 0x0
    f32 field_1A4;    // at 0x1A4
    u8 pad_1A8[0x328 - 0x1A8];
    s32 field_328;    // at 0x328
    s32 field_32C;    // at 0x32C
    u8 pad_330[0x334 - 0x330];
    u8 field_334;     // at 0x334
    u8 pad_335[0x33C - 0x335];
    s32 field_33C;    // at 0x33C
};

//! @brief One entry of BowUnkSel's pin result queue
struct BowPinQueueEntry {
    s32 field_00;     // at 0x0
    s32 count;        // at 0x4
    u8 results[0x1C]; // at 0x8
    s32 field_24;     // at 0x24
};

//! @brief List-like object reached from Unk803433E4::p14
struct BowUnkSel {
    u8 pad_00[0x8];               // at 0x0
    s32 field_08;                // at 0x8
    BowPinQueueEntry queue[4];   // at 0xC
    u8 pad_AC[0xB4 - 0xAC];       // at 0xAC
    s32 field_B4;                // at 0xB4
    s32 field_B8;                // at 0xB8
    Bowling::PinStatus pinStatus; // at 0xBC
    s32 field_D0;                // at 0xD0
};

//! @brief Object reached from Unk803433E4::p28
struct Unk28 {
    u8 pad_00[0x8]; // at 0x0
    u8 field_08;    // at 0x8
    u8 pad_09[0x3]; // at 0x9
    u32 entries[4]; // at 0xC
};

//! @brief Clears two flags through a fresh pointer, as retail does
static inline void ClearBowFlags(BowUnkFlags* p) {
    p->field_07 = 0;
    p->field_22 = 0;
}

//! @brief Looks up the current entry flag from a BowUnkSel
static inline s32 GetBowUnkSelFlag(BowUnkSel* p) {
    s32 v = p->field_B4;
    return v >= 0 ? v : p->queue[p->field_08].field_24;
}

/**
 * @brief Sets up a lane's next shot state
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80343F84(Unk803433E4* pObj) {
    if (pObj->field_1C7D8 == 0) {
        f32 f = (GetBowUnkSelFlag(pObj->p14) & 1) ? 17.5f : 0.0f;

        pObj->field_1C7E8 = f;
        pObj->p10->field_1A4 = (f32)(f64)f;

        pObj->p14->field_D0 = GetBowUnkSelFlag(pObj->p14);

        s32 flag = GetBowUnkSelFlag(pObj->p14);
        BowUnkState* p10 = pObj->p10;
        if (p10->field_328 != 7) {
            p10->field_328 = 7;
            p10->field_32C = -1;
            p10->field_334 = 0;
        }
        p10->field_33C = flag;

        BowUnkFlags* p04 = pObj->p04;
        p04->field_14 = 1;
        p04->field_22 = 0;

        s32 flag4 = GetBowUnkSelFlag(pObj->p14);
        s32 idx = fn_801F93FC(lbl_804BF740);
        fn_80344650(pObj, flag4, pObj->field_1C7E0[idx], 1);

        pObj->field_1C7F4 = 0.0f;
        pObj->field_1C7F0 = 0.0f;

        fn_80347C9C(pObj->p28, fn_801F93FC(lbl_804BF740));
        pObj->p0C->field_0x08 = fn_801F93FC(lbl_804BF740);

        Bowling::RPBowActiveBall* pBall = pObj->p08->entities.balls[0];
        s32 idx2 = fn_801F93FC(lbl_804BF740);
        pBall->index = pObj->p28->entries[idx2];

        if (pObj->field_1C7EC != 0) {
            const char* pName = (const char*)lbl_803930E8 + 0x4B;
            RPSndAudioMgr::instance()->startWaveSound(pName);
        } else {
            const char* pName = (const char*)lbl_803930E8 + 0x65;
            RPSndAudioMgr::instance()->startWaveSound(pName);
        }
    }

    s32 flag = 0;
    if (fn_80347AC4(pObj->p28) != 0 && pObj->field_1C7D8 > 0xA) {
        u32 remote = fn_80347B0C(pObj->p28);
        const char* pName = (const char*)lbl_803930E8;
        RPSndAudioMgr::instance()->startSystemSeWithRemote(pName, remote);
        remote = fn_80347B0C(pObj->p28);
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            (const char*)lbl_803930E8 + 0x23, remote);
        flag = 1;
    }

    if (pObj->field_1C7D8 == 0x258) {
        flag = 1;
    }

    if (flag != 0) {
        pObj->field_1C7D4 = 2;
        pObj->field_1C7D8 = -1;
        BowUnkFlags* p04 = pObj->p04;
        p04->field_14 = 0;
        p04->field_22 = 0;
        ClearBowFlags(pObj->p04);
    }

    fn_8031B3C0(pObj->p10);
    fn_8031F28C(pObj->p0C, 0);

    nw4r::math::MTX34 local;
    fn_8031EFE4(&local, pObj->p0C);
    pObj->p1C->throwContext.ballMtx = local;
}
