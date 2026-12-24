#include <Pack/RPAudio.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBowSound.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPSports/RPSportsCommon/Unk80206A70.h>

#include <string.h>

//! @brief Undecompiled functions
extern "C" f32 fn_8031B3C0(void* pObj);
extern "C" void fn_8031641C(void* pObj, u32 index);
extern "C" void fn_803165D8(void* pObj);
extern "C" void fn_803415A4(void* pObj);
extern "C" void fn_80320EF8(void* pObj);
extern "C" void fn_80320EFC(void* pObj);
extern "C" void fn_8032F514(void* pObj);
extern "C" void fn_80347C9C(void* pObj, s32 index);
extern "C" void fn_80345D88(struct Unk803433E4* pObj, u32 index);
extern "C" void fn_8031FDC4(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_8031F28C(void* pObj, s32 arg1);
extern "C" void fn_8031EFE4(void* pOut, void* pObj);
extern "C" s32 fn_801F93FC(void* pObj);
extern "C" void fn_80347BA8(void* pObj);
extern "C" void fn_803305D8(void* pObj);
extern "C" void fn_8032F6A4(void* pObj, void* arg1, void* arg2);
extern "C" void fn_8031C078(void* pObj);
extern "C" void fn_80316B08(void* pObj, s32 index, u8 value);
extern "C" void fn_80316C04(void* pObj, s32 value);
extern "C" void fn_80329088(Bowling::PhysicsBody* pBody, f32 interactionRadius,
                            f32 angularResponseScale, f32 linearDamping,
                            f32 angularDamping);
extern "C" s32 fn_801F54FC(void* pObj);
extern "C" s32 fn_801F54B8(void* pObj);
namespace Bowling {
struct Unk80342E9C;
extern "C" void fn_80342E9C(Unk80342E9C* p);
} // namespace Bowling
extern "C" void fn_80342D00(Bowling::LaneContext* pLane);
extern "C" void fn_8032AE9C(void* pObj);
extern "C" void fn_80206AE8(Unk80206A70* pEntry);
extern "C" void fn_80206A10(Unk80206A70* pEntry, s32 arg1, u16 arg2);
extern "C" void fn_80206A30(Unk80206A70* pEntry, s32 arg);
extern "C" void fn_801F9150(void* pLayout, Unk80206A70* pEntry, s32 arg);
extern "C" void fn_801EE838(void* pObj);
extern "C" void fn_801E746C(void* pObj, u16 arg);
extern "C" void fn_801E7440(void* pObj);
extern "C" void fn_8031FCB4(nw4r::math::VEC3* pOut, void* pObj);
extern "C" f32 fn_8031B388(void* pObj);
extern "C" void fn_8031B3F4(void* pObj);
extern "C" void fn_80315990(s32 value);
extern "C" void fn_8031663C(Bowling::SceneObjectManager* pMgr, void* pFrustum,
                            void* pCamera);
extern "C" void fn_8032F6F8(void* pObj);
extern "C" void fn_803415D8(nw4r::math::MTX34* pOut, Bowling::LaneContext* pLane,
                            Bowling::PhysicsBody* pBody);
extern void* lbl_804BF708;

namespace Bowling {
void fn_80324994(PinStatus* pStatus, LaneContext* pLane);
s32 fn_80324B10(LaneContext* pLane);
void fn_80327330(LaneContext* pLane, PinStatus* pStatus);
void ResetPinSetterState(LaneContext* pLane, u8 isNewRack);
void fn_8034EADC(void* pArrEntry, int validCount, nw4r::math::MTX34* pResultMtx,
                 nw4r::math::MTX34* pMtx, bool flag);
void fn_8034E974(void* pArrEntry, int validCount);
nw4r::math::MTX34* fn_80316A48(SomeUnkManager0* pSomeMgr, void* pObj, int val);
} // namespace Bowling

struct Unk803433E4;

extern "C" bool fn_80344A6C(Unk803433E4* pObj);
extern "C" void fn_80343F84(Unk803433E4* pObj);
extern "C" void fn_80344400(Unk803433E4* pObj);
extern "C" void fn_803433E4(Unk803433E4* pObj);
extern "C" void fn_80344650(Unk803433E4* pObj, s32 lane, u32 arg2, s32 arg3);
extern "C" s32 fn_80347AC4(void* pObj);
extern "C" u32 fn_80347B0C(void* pObj);
extern "C" void fn_803231A4(void* p18, void* p28, void* p20, void* p1C,
                           void* p0C, u8 arg, f32 value);
extern "C" void fn_80322B68(void* p18, s32 arg, f32 f1, f32 f2);
extern "C" void fn_8032212C(void* p18);
extern "C" u8 fn_80322114(void* p18);
extern "C" f32 fn_80347A80(void* p28);
extern "C" s32 fn_803479A8(void* p28);
extern "C" s32 fn_80347898(void* p28);
extern "C" s32 fn_80347808(void* p28);
extern "C" s32 fn_803477C0(void* p28);
extern "C" s32 fn_80347778(void* p28);
extern "C" s32 fn_803478E0(void* p28);
extern "C" s32 fn_80347A38(void* p28);
extern "C" void fn_801EE518(void* pObj, s32 arg);
extern "C" void* lbl_804BF740;

// Sound labels pooled in this unit's .rodata, in the retail object's order
extern "C" char lbl_803930E8[] =
    "SE_TR_Common_Sports_DemoSkipButton\0"
    "SE_TR_Common_Sports_DemoSkipButton_TVSP\0"
    "FANFARE_Training_Kabeyoke\0"
    "FANFARE_Training_SpareGet\0";

struct BowUnkFlags;
struct BowUnkState;
struct BowUnkSel;
struct Unk28;

//! @brief Pin and obstacle transforms kept for one lane
struct BowLaneData {
    nw4r::math::MTX34 pinMtx[10];       // at 0x0
    Bowling::PhysicsBody pinBodies[10]; // at 0x1E0
    u8 pad_0BB8[0xBE8 - 0xBB8];         // at 0xBB8
    s32 pinCount;                       // at 0xBE8
    nw4r::math::MTX34 obstacleMtx[16];  // at 0xBEC
    f32 obstacleScale[16];              // at 0xEEC
    s32 obstacleCount;                  // at 0xF2C
};

/**
 * @brief Object operated on by this unit
 */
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
    Bowling::RPBowObstacleManager* p24; // at 0x24
    Unk28* p28;                       // at 0x28
    void* p2C;         // at 0x2C
    BowLaneData mLanes[30];  // at 0x30
    RPBowSoundActor* p1C7D0; // at 0x1C7D0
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
    s32 field_1C7F8;   // at 0x1C7F8
    u8 field_1C7FC;    // at 0x1C7FC
    u8 pad_1C7FD[0x3]; // at 0x1C7FD
    s32 field_1C800;   // at 0x1C800
    s32 field_1C804;   // at 0x1C804
    u8 field_1C808;    // at 0x1C808
    u8 field_1C809;    // at 0x1C809

    /**
     * @brief Gets one of the scene's balls
     *
     * @param i Ball number
     */
    // fabricated
    Bowling::RPBowActiveBall* getBall(s32 i) {
        return p08->entities.balls[i];
    }
};

//! @brief Small object reached from Unk803433E4::p04
struct BowUnkFlags {
    u8 pad_00[0x3];  // at 0x0
    bool field_03;   // at 0x3
    u8 pad_04[0x2];  // at 0x4
    u8 field_06;     // at 0x6
    u8 field_07;     // at 0x7
    u8 field_08;     // at 0x8
    u8 pad_09[0x12 - 0x9];
    u8 field_12;     // at 0x12
    bool field_13;   // at 0x13
    u8 field_14;     // at 0x14
    u8 pad_15[0x16 - 0x15];
    u8 field_16;     // at 0x16
    u8 pad_17[0x1B - 0x17];
    u8 field_1B;     // at 0x1B
    u8 field_1C;     // at 0x1C
    u8 field_1D;     // at 0x1D
    u8 pad_1E[0x21 - 0x1E];
    u8 field_21;     // at 0x21
    u8 field_22;     // at 0x22
    u8 pad_23[0x25 - 0x23];
    bool field_25;   // at 0x25
    u8 pad_26[0x2C - 0x26];
    u8 field_2C;     // at 0x2C
    u8 pad_2D[0x2F - 0x2D];
    u8 field_2F;     // at 0x2F
    u8 pad_30[0x7C - 0x30];
    u32 field_7C;    // at 0x7C
};

//! @brief Object at 0x44 reached through Bowling::SceneEntities::unkPtr_0x04
// TODO(fork): placeholder name; nothing yet proves what this scene sub-object is.
struct UnkBowObj44 {
    u8 pad_00[0x44]; // at 0x0
    s32 field_44;    // at 0x44
};

//! @brief Small manager reached from Unk803433E4::p2C
struct BowUnk2C {
    u8 pad_00[0x6C];  // at 0x0
    void* field_6C;   // at 0x6C
};

//! @brief Layout-like object reached from Unk803433E4::p10
struct BowUnkState {
    u8 pad_00[0x178];   // at 0x0
    void* field_178;    // at 0x178
    f32 field_17C;      // at 0x17C
    f32 field_180;      // at 0x180
    f32 field_184;      // at 0x184
    f32 field_188;      // at 0x188
    f32 field_18C;      // at 0x18C
    f32 field_190;      // at 0x190
    f32 field_194;      // at 0x194
    f32 field_198;      // at 0x198
    f32 field_19C;      // at 0x19C
    s32 field_1A0;      // at 0x1A0
    f32 field_1A4;      // at 0x1A4
    u8 field_1A8;       // at 0x1A8
    u8 pad_1A9[0x328 - 0x1A9];
    s32 field_328;      // at 0x328
    s32 field_32C;      // at 0x32C
    u8 pad_330[0x334 - 0x330];
    u8 field_334;       // at 0x334
    u8 pad_335[0x33C - 0x335];
    s32 field_33C;      // at 0x33C
    u8 field_340;       // at 0x340
    u8 pad_341[0x348 - 0x341];
    u8 field_348;       // at 0x348

    /**
     * @brief Changes to a state and restarts it, unless it is already the current one
     *
     * @param state State number
     */
    // fabricated
    void setState(s32 state) {
        if (field_328 != state) {
            field_328 = state;
            field_32C = -1;
            field_334 = 0;
        }
    }

    /**
     * @brief Changes to state 7 and stores its flag
     *
     * @param flag Flag
     */
    // fabricated
    void setState7(s32 flag) {
        setState(7);
        field_33C = flag;
    }
};

//! @brief One entry of BowUnkSel's pin result queue
struct BowPinQueueEntry {
    s32 field_00;        // at 0x0
    s32 count;           // at 0x4
    u8 results[0x1C];    // at 0x8
    s32 field_24;        // at 0x24
};

//! @brief List-like object reached from Unk803433E4::p14
struct BowUnkSel {
    u8 pad_00[0x4];  // at 0x0
    s32 field_04;    // at 0x4
    s32 field_08;    // at 0x8
    BowPinQueueEntry queue[4]; // at 0xC
    u8 unk_AC;       // at 0xAC
    u8 unk_AD;       // at 0xAD
    u8 pad_AE[0x1];  // at 0xAE
    u8 unk_AF;       // at 0xAF
    u8 unk_B0;       // at 0xB0
    u8 field_B1;     // at 0xB1
    u8 pad_B2[0x2];  // at 0xB2
    s32 field_B4;    // at 0xB4
    s32 field_B8;    // at 0xB8
    Bowling::PinStatus pinStatus; // at 0xBC
    s32 field_D0;    // at 0xD0
    u8 field_D4;     // at 0xD4
    u8 pad_D5[0x3];  // at 0xD5
    s32 field_D8;    // at 0xD8
    f32 field_DC;    // at 0xDC
    u32 field_E0;    // at 0xE0

    /**
     * @brief Scores a throw from the pins left standing and advances the queue
     *
     * @param status Pins left standing
     */
    // fabricated
    void addResult(Bowling::PinStatus status) {
        BowPinQueueEntry* pQueue = &queue[field_08];
        s32 r0 = 0;
        if (status.GetStandingPinCount() == 0) {
            r0 = 1;
        }
        if (field_B1 != 0) {
            r0 = 1;
        }

        pQueue->results[pQueue->count] = r0;
        pQueue->count++;
        unk_B0 = 0;
        unk_AD = 0;
        unk_AC = 0;
        if (r0 != 0) {
            s32 n = pQueue->field_24 + 1;
            pQueue->field_24 = n;
            if (n == field_B8) {
                unk_AD = 0;
                unk_AF = 0;
                unk_B0 = 1;
                unk_AC = 1;
                field_08++;
            } else {
                unk_AD = 1;
            }
        } else {
            s32 n = pQueue->field_00 + 1;
            pQueue->field_00 = n;
            if (n == 5) {
                unk_AD = 0;
                unk_AF = 0;
                unk_AC = 1;
                field_08++;
            }
        }
        unk_AF = r0;
    }
};

//! @brief Pin-setter like object reached from Unk803433E4::p18
struct Unk18 {
    u8 pad_00[0x4E8];  // at 0x0
    f32 field_4E8;     // at 0x4E8
    f32 field_4EC;     // at 0x4EC
    f32 field_4F0;     // at 0x4F0
    s32 field_4F4;     // at 0x4F4
    u8 field_4F8;      // at 0x4F8
    u8 field_4F9;      // at 0x4F9
    u8 field_4FA;      // at 0x4FA
    u8 pad_4FB[0x50C - 0x4FB];
    u8 field_50C;      // at 0x50C
};

//! @brief Object reached from Unk803433E4::p28
// TODO(fork): placeholder view; RPBow_80347574.cpp has the same object as its
// BowPad (mField_0xC[4]), which is where the four values at 0xC come from.
struct Unk28 {
    u8 pad_00[0x8];  // at 0x0
    u8 field_08;     // at 0x8
    u8 pad_09[0x3];  // at 0x9
    u32 entries[4];  // at 0xC
};

//! @brief Lane fields this batch reaches that bowling.h keeps padded
struct LaneView {
    u8 pad_00[0x1F08];   // at 0x0
    f32 field_1F08;      // at 0x1F08
    u8 pad_1F0C[0x1F18 - 0x1F0C];
    f32 field_1F18;      // at 0x1F18
    u8 pad_1F1C[0x1F28 - 0x1F1C];
    f32 field_1F28;      // at 0x1F28
    u8 pad_1F2C[0x1FA1 - 0x1F2C];
    u8 field_1FA1;       // at 0x1FA1
    u8 pad_1FA2[0x1FF0 - 0x1FA2];
    u8 field_1FF0;       // at 0x1FF0
    u8 field_1FF1;       // at 0x1FF1
};

//! @brief Trajectory guide reached from Unk08::p0C
struct UnkTrajectory {
    u8 pad_00[0x4C];   // at 0x0
    s32 field_4C;      // at 0x4C
    s32 field_50;      // at 0x50
    f32 field_54;      // at 0x54
    f32 field_58;      // at 0x58
    u8 field_5C;       // at 0x5C
    u8 pad_5D[0x64 - 0x5D];
    f32 field_64;      // at 0x64
    f32 field_68;      // at 0x68
};

static inline Bowling::PinStatus GetBowPinStatus(Bowling::LaneContext* pLane) {
    Bowling::PinStatus status;
    Bowling::fn_80324994(&status, pLane);
    return status;
}

//! @brief Unk803433E4::mLanes as fn_80344650 addresses it, from 0x30 lower
// TODO(fork): the same data as BowLaneData. With mLanes indexed directly that
// function reaches 98.94% (registers only); through this view it has 99.72%.
struct UnkF30Entry {
    u8 pad_00[0x30];                    // at 0x0
    nw4r::math::MTX34 field_0030[10];   // at 0x30
    Bowling::PhysicsBody bodies[10];    // at 0x210
    u8 pad_0BE8[0xC18 - 0xBE8];         // at 0xBE8
    s32 field_0C18;                     // at 0xC18
    nw4r::math::MTX34 field_0C1C[16];   // at 0xC1C
    f32 field_0F1C[16];                 // at 0xF1C
    s32 field_0F5C;                     // at 0xF5C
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
 * @brief Stores the given sub-objects and creates this object's sound actor
 *
 * @param pObj Object to set up
 */
extern "C" void fn_80346440(Unk803433E4* pObj, void* p2C, Unk28* p28,
                            Bowling::SceneObjectManager* p08,
                            BowUnkFlags* p04,
                            Bowling::NpcLaneDataHolder* p0C,
                            BowUnkState* p10, BowUnkSel* p14, Unk18* p18,
                            Bowling::LaneContext* p1C, void* p20,
                            Bowling::RPBowObstacleManager* p24,
                            u8 flag) {
    pObj->p08 = p08;
    pObj->p04 = p04;
    pObj->p0C = p0C;
    pObj->p10 = p10;
    pObj->p14 = p14;
    pObj->p18 = p18;
    pObj->p1C = p1C;
    pObj->p20 = p20;
    pObj->p24 = p24;
    pObj->p28 = p28;
    pObj->p2C = p2C;
    pObj->field_1C7EC = flag;

    pObj->p1C7D0 = new RPBowSoundActor;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_80346568() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_803460F8() {}

/**
 * @brief Sets up the state of this object for the given state IDs
 *
 * @param pObj Unknown object
 * @param stateID State ID
 * @param prevStateID Previous state ID
 */
extern "C" void fn_803449B8(Unk803433E4* pObj, u32 stateID,
                           s32 prevStateID) {
    if (prevStateID == 2) {
        fn_8031B3C0(pObj->p10);
        fn_8031641C(pObj->p08, stateID);
    }

    if (stateID == 1 && prevStateID == 6) {
        fn_803165D8(pObj->p08);
        fn_803415A4(pObj->p1C);

        if (pObj->field_1C7D4 == 2) {
            fn_80320EF8(pObj->p18);
        }
    }

    if (stateID == 4 && prevStateID == 3) {
        fn_8032F514(pObj->p04);
        fn_80320EFC(pObj->p18);
    }
}

//! @brief Shows the score effect or plays the sound for the finished turn
// fabricated: it and the three helpers of fn_80344A6C below give retail's
// stack layout
static inline void StartBowResult(Unk803433E4* pObj) {
    fn_8032AE9C(pObj->p14);

    if (pObj->field_1C7FC != 0) {
        Unk80206A70 entry;
        fn_80206AE8(&entry);
        fn_80206A10(&entry, 0, (u16)pObj->p14->queue[0].field_24);
        fn_801F9150(lbl_804BF740, &entry, fn_801F93FC(lbl_804BF740));
        fn_801EE838(pObj->p2C);
        fn_80206A30(&entry, -1);
    } else if (lbl_804BF708 != NULL) {
        fn_801E746C(lbl_804BF708, (u16)(s32)pObj->p14->field_DC);
        fn_801E7440(lbl_804BF708);
    }
}

//! @brief Part of fn_80344A6C
// fabricated
static inline void UpdateBowLanePins(Unk803433E4* pObj) {
    if (pObj->field_1C7F8 >= 0) {
        for (s32 i = 0; i < pObj->mLanes[pObj->field_1C7F8].pinCount; i++) {
            nw4r::math::MTX34 mtx;
            fn_803415D8(&mtx, pObj->p1C,
                        &pObj->mLanes[pObj->field_1C7F8].pinBodies[i]);
            pObj->mLanes[pObj->field_1C7F8].pinMtx[i] = mtx;
        }
    }
}

//! @brief Part of fn_80344A6C
// fabricated
static inline void UpdateBowActiveBall(Unk803433E4* pObj) {
    Bowling::RPBowActiveBall* pBall = pObj->p08->entities.balls[0];
    nw4r::math::MTX34 ballMtx = pObj->p1C->throwContext.ballMtx;
    pBall->mtx = ballMtx;
    pBall->field_0x74 = Bowling::gBowlingPhysicsData.field_110;
    pBall->alpha = fn_8031B388(pObj->p10);
}

//! @brief Position of the first motion blur among the scene entities
static const s32 BOW_BLUR_ENTITY = 47;

//! @brief Tests whether a lane state is one of the player's throw states
static inline bool IsBowPlayerTurn(BowUnkState* pState) {
    s32 state = pState->field_328;
    if (state >= 3 && state <= 6) {
        return 1;
    }
    if (state >= 10 && state <= 17) {
        return 1;
    }
    return 0;
}

//! @brief Reads the standing flag of one of the lane's pins
static inline u8 IsBowPinActive(Bowling::LaneContext* pLane, s32 pin) {
    return pin >= pLane->pinCount
               ? 0
               : pLane->pPinManager->pPinBodies[pin]->isActive;
}

//! @brief Part of fn_80344A6C
// fabricated
static inline void DrawBowStandingPins(Unk803433E4* pObj,
                                       nw4r::math::MTX34* pResultMtx,
                                       s32& validCount, s32& managerIndex) {
    for (s32 i = 0; i < 10; i++) {
        if (IsBowPinActive(pObj->p1C, i) != 0) {
            void* pEntry = pObj->p08->entities.unkPtrs_0x14[managerIndex];
            if (IsBowPinActive(pObj->p1C, i) != 0 && managerIndex < 7) {
                nw4r::math::MTX34 mtx = pObj->p1C->GetPinWorldMatrix(i);
                bool isTurn = IsBowPlayerTurn(pObj->p10);
                pObj->p1C->VF_0x14();
                Bowling::fn_8034EADC(pEntry, validCount, pResultMtx, &mtx,
                                     isTurn);
                validCount++;
                if (validCount == 10) {
                    validCount = 0;
                    managerIndex++;
                }
            }
        }
    }
}

//! @brief Part of fn_80344A6C
// fabricated
static inline void UpdateBowState(Unk803433E4* pObj) {
    switch (pObj->field_1C7D4) {
    case 0:
        fn_80344400(pObj);
        break;
    case 1:
        fn_80343F84(pObj);
        break;
    case 2:
        fn_803433E4(pObj);
        break;
    case 3: {
        if (pObj->field_1C7D8 == 0) {
            BowUnkFlags* p04 = pObj->p04;
            p04->field_08 = 1;
            p04->field_22 = 0;
            pObj->field_1C804 = 0;
            RPSndAudioMgr::instance()->startSystemSe(0x87u);
        }

        if (pObj->field_1C7D8 > 0x41) {
            if (fn_80347AC4(pObj->p28) != 0) {
                BowUnkFlags* p04 = pObj->p04;
                p04->field_08 = 0;
                p04->field_22 = 0;
                if (pObj->field_1C804 == 0) {
                    RPSndAudioMgr::instance()->startSystemSe(0x88u);
                }
                pObj->field_1C804++;
            }

            BowUnkFlags* p04 = pObj->p04;
            if (p04->field_22 != 0) {
                pObj->field_1C7D4 = 2;
                pObj->field_1C7D8 = -1;
                p04->field_08 = 0;
                p04->field_22 = 0;
            }
        }

        fn_8031B3C0(pObj->p10);
        fn_8031F28C(pObj->p0C, 0);
        break;
    }
    case 4:
        Bowling::fn_80342E9C(reinterpret_cast<Bowling::Unk80342E9C*>(pObj));
        break;
    case 7: {
        if (pObj->field_1C7D8 == 0) {
            StartBowResult(pObj);
        }
        break;
    }
    case 8: {
        if (pObj->field_1C7D8 == 0) {
            BowUnkFlags* p04 = pObj->p04;
            p04->field_16 = 1;
            p04->field_22 = 0;
            fn_80347C9C(pObj->p28, 0);
        }

        s32 flag = 0;
        if (fn_80347AC4(pObj->p28) != 0 && pObj->field_1C7D8 > 0x78) {
            flag = 1;
        }

        if (flag != 0) {
            BowUnkFlags* p04 = pObj->p04;
            p04->field_16 = 0;
            p04->field_22 = 0;
            pObj->field_1C7D4 = 9;
            pObj->field_1C7D8 = -1;
        }
        break;
    }
    case 5: {
        if (pObj->field_1C7D8 == 0) {
            BowUnkFlags* p04 = pObj->p04;
            p04->field_1B = 1;
            p04->field_22 = 0;
        }
        if (pObj->field_1C7D8 == 0x96) {
            BowUnkFlags* p04 = pObj->p04;
            p04->field_1B = 0;
            p04->field_22 = 0;
        }
        if (pObj->field_1C7D8 == 0xB4) {
            pObj->field_1C7D4 = 6;
            pObj->field_1C7D8 = -1;
        }
        break;
    }
    case 6: {
        if (pObj->field_1C7D8 == 0) {
            BowUnkFlags* p04 = pObj->p04;
            p04->field_1D = 1;
            p04->field_22 = 0;
        } else {
            BowUnkFlags* p04 = pObj->p04;
            if (p04->field_22 != 0) {
                p04->field_1D = 0;
                p04->field_22 = 0;
                pObj->field_1C7D4 = 7;
                pObj->field_1C7D8 = -1;
            }
        }
        break;
    }
    }
}

/**
 * @brief Advances the lane state machine and updates the scene objects
 *
 * @param pObj Object to update
 * @return Whether the state machine reached state 9
 */
// TODO(fork): 97.21% scheduling and registers, stack slots and saved registers
// match. Left: the ball and physics data loads around the ball matrix copy, the
// pin matrix address retail keeps in r29, and the manager index: retail forms
// managerIndex + 4 and reads at 0x4, so the entities are one indexed array.
extern "C" bool fn_80344A6C(Unk803433E4* pObj) {
    Bowling::RPBowObstacleManager* pObsMgr = pObj->p24;
    u8 refreshFlag = pObsMgr->field_14;
    pObsMgr->field_14 = 0;
    if (refreshFlag != 0) {
        s32 flag = GetBowUnkSelFlag(pObj->p14);
        s32 idx = fn_801F93FC(lbl_804BF740);
        fn_80344650(pObj, flag, pObj->field_1C7E0[idx], 0);
    }

    pObj->p0C->subData.field_0x14 = Bowling::gBowlingPhysicsData.field_1C;
    ((Unk18*)pObj->p18)->field_4E8 = Bowling::gBowlingPhysicsData.field_1C;

    pObj->p1C->laneStateTarget = fn_80347B0C(pObj->p28);
    pObj->p04->field_7C = fn_80347B0C(pObj->p28);

    s32 isReady = 0;
    if (fn_801F54FC(((BowUnk2C*)pObj->p2C)->field_6C) != 0 ||
        fn_801F54B8(((BowUnk2C*)pObj->p2C)->field_6C) != 0) {
        isReady = 1;
    }

    if (isReady != 0) {
        UpdateBowState(pObj);
        pObj->field_1C7D8++;
    } else {
        fn_8031B3C0(pObj->p10);
        fn_8031F28C(pObj->p0C, 0);
    }

    if (pObj->field_1C7D4 <= 6) {
        if (pObj->field_1C7EC != 0) {
            pObj->p1C7D0->holdSound((unsigned int)0x3C);
        } else {
            pObj->p1C7D0->holdSound((unsigned int)0x3A);
        }
    }

    if (pObj->field_1C7D4 == 7 || pObj->field_1C7D4 == 8) {
        fn_80315990(1);
    } else {
        fn_80315990(0);
    }

    if (pObj->field_1C7ED == 0) {
        fn_80342D00(pObj->p1C);
    }

    UpdateBowLanePins(pObj);

    UpdateBowActiveBall(pObj);

    nw4r::math::VEC3 offset(pObj->field_1C7E8, 0.0f, 0.0f);
    nw4r::math::VEC3 vec;
    fn_8031FCB4(&vec, pObj->p0C);
    BowUnkState* p10 = pObj->p10;
    nw4r::math::VEC3 diff = vec - offset;
    p10->field_17C = diff.x;
    p10->field_180 = diff.y;
    p10->field_184 = diff.z;

    nw4r::math::VEC3 pos(pObj->p1C->throwContext.ballMtx._03,
                         pObj->p1C->throwContext.ballMtx._13,
                         pObj->p1C->throwContext.ballMtx._23);
    p10->field_188 = pos.x;
    p10->field_18C = pos.y;
    p10->field_190 = pos.z;
    fn_8031B3F4(pObj->p10);

    s32 turnFlag;
    BOOL isPlayerTurn = IsBowPlayerTurn(pObj->p10);
    if (isPlayerTurn != 0) {
        if (pObj->field_1C7E8 < 0.1f) {
            turnFlag = 0;
        } else {
            turnFlag = 2;
        }
    } else {
        turnFlag = -1;
    }
    pObj->p08->entities.unkPtr_0x04->field_0x48 = turnFlag;

    s32 validCount = 0;
    s32 managerIndex = 0;
    nw4r::math::MTX34* pResultMtx = Bowling::fn_80316A48((Bowling::SomeUnkManager0*)pObj->p08,
                                      pObj->p10->field_178, (int)pObj->p10);

    DrawBowStandingPins(pObj, pResultMtx, validCount, managerIndex);
    Bowling::fn_8034E974(pObj->p08->entities.unkPtrs_0x14[managerIndex],
                         validCount);
    managerIndex++;

    s32 blurIndex = BOW_BLUR_ENTITY;
    for (s32 i = 0; i < 0x30; i++) {
        Bowling::ObstacleInstance* pObs = &pObj->p24->obstacles[i];
        if (pObs->active != 0) {
            nw4r::math::MTX34 mtx(
                pObs->body.basisX.x, pObs->body.basisY.x,
                pObs->body.basisZ.x, pObs->body.position.x,
                pObs->body.basisX.y, pObs->body.basisY.y,
                pObs->body.basisZ.y, pObs->body.position.y,
                pObs->body.basisX.z, pObs->body.basisY.z,
                pObs->body.basisZ.z, pObs->body.position.z);
            ((Bowling::RPBowMotionBlur*)
                 pObj->p08->entities.unkPtrs2[blurIndex - BOW_BLUR_ENTITY])
                ->UpdateBlurTransform(&mtx, pObs->baseScale);
            blurIndex++;
        }
    }

    // TODO(fork): the array's real size is open: lane + 16 passes 32 on high lanes
    f32 laneOffsets[32];
    s32 curLane = pObj->p14->field_D0;
    f32 f2 = 17.23f;
    f32 f3 = 16.47f;
    f32 laneOffsetValue = 6.0f * -(f2 + f3);
    s32 firstLane = curLane - 11;
    s32 lastLane = curLane + 11;
    if ((curLane & 1) != 0) {
        laneOffsetValue += f2;
    }
    for (s32 lane = firstLane; lane < lastLane; lane++) {
        if (((lane - firstLane) & 1) != 0) {
            laneOffsetValue += f3;
        } else {
            laneOffsetValue += f2;
        }
        laneOffsets[lane + 16] = laneOffsetValue;
    }

    for (s32 dist = 1; dist < 11; dist++) {
        for (s32 side = 0; side < 2; side++) {
            s32 lane = side == 0 ? pObj->p14->field_D0 + dist
                                 : pObj->p14->field_D0 - dist;
            if (lane < 0 || lane >= 0x14) {
                continue;
            }

            for (s32 i = 0; i < pObj->mLanes[lane].pinCount; i++) {
                void* pEntry = pObj->p08->entities.unkPtrs_0x14[managerIndex];
                if (managerIndex < 7) {
                    nw4r::math::MTX34 mtx = pObj->mLanes[lane].pinMtx[i];
                    mtx._03 += laneOffsets[lane + 16];
                    pObj->p1C->VF_0x14();
                    Bowling::fn_8034EADC(pEntry, validCount, pResultMtx, &mtx,
                                         false);
                    validCount++;
                    if (validCount == 10) {
                        validCount = 0;
                        managerIndex++;
                    }
                }
            }

            if (lane == pObj->p14->field_D0 - 1 ||
                lane == pObj->p14->field_D0 + 1) {
                continue;
            }

            for (s32 i = 0; i < pObj->mLanes[lane].obstacleCount; i++) {
                if (blurIndex < BOW_BLUR_ENTITY + 64) {
                    Bowling::RPBowMotionBlur* pBlur =
                        (Bowling::RPBowMotionBlur*)pObj->p08->entities
                            .unkPtrs2[blurIndex - BOW_BLUR_ENTITY];
                    blurIndex++;
                    nw4r::math::MTX34 mtx = pObj->mLanes[lane].obstacleMtx[i];
                    mtx._03 += laneOffsets[lane + 16];
                    pBlur->UpdateBlurTransform(
                        &mtx, pObj->mLanes[lane].obstacleScale[i]);
                }
            }
        }
    }

    for (; managerIndex < 7; managerIndex++) {
        Bowling::fn_8034E974(pObj->p08->entities.unkPtrs_0x14[managerIndex],
                             validCount);
        validCount = 0;
    }

    for (; blurIndex < BOW_BLUR_ENTITY + 64; blurIndex++) {
        nw4r::math::MTX34 dummy;
        ((Bowling::RPBowMotionBlur*)
             pObj->p08->entities.unkPtrs2[blurIndex - BOW_BLUR_ENTITY])
            ->UpdateBlurTransform(&dummy, 0.0f);
    }

    fn_8031663C(pObj->p08, pObj->p10->field_178, pObj->p10);
    fn_8032F6F8(pObj->p04);

    return pObj->field_1C7D4 == 9;
}

//! @brief Copies active pin and obstacle transforms into the lane data
extern "C" void fn_8034588C(Unk803433E4* pObj);

//! @brief Any of the direction-guide hit tests
static inline s32 DirectionHit(void* pGuide) {
    if (fn_80347A80(pGuide) > 250.0f) {
        return 1;
    }
    return fn_803479A8(pGuide) || fn_80347898(pGuide) || fn_80347808(pGuide) ||
           fn_803477C0(pGuide) || fn_80347778(pGuide) || fn_803478E0(pGuide) ||
           fn_80347A38(pGuide);
}

//! @brief Stops the wave sound channel when it has an attached sound
static inline void StopBowWaveSound() {
    nw4r::snd::SoundHandle* pHandle =
        RPSndAudioMgr::instance()->getWaveSoundHandle();
    if (pHandle->IsAttachedSound()) {
        pHandle->Stop(0x19);
    }
}

//! @brief Stops the stream sound channel when it has an attached sound
static inline void StopBowStreamSound(int frames) {
    nw4r::snd::SoundHandle* pHandle =
        RPSndAudioMgr::instance()->getStreamHandle();
    if (pHandle->IsAttachedSound()) {
        pHandle->Stop(frames);
    }
}

// TODO(fork): 99.92% registers: in the guide block retail keeps p18, pObj +
// 0x20000 and the 0x50C byte in r7, r6 and r5, ours in r6, r5 and r7.
// Permutation move+hoist edits measured 99.90% (worse); an inline
// permutation rerun (929 builds) found no further improvement.
/**
 * @brief Updates the bowling lane state machine
 *
 * @param pObj Unknown object
 */
extern "C" void fn_803433E4(Unk803433E4* pObj) {
    if (pObj->field_1C7D8 == 0) {
        BowUnkState* p10 = pObj->p10;
        p10->setState(3);

        fn_80347C9C(pObj->p28, fn_801F93FC(lbl_804BF740));
        s32 idx = fn_801F93FC(lbl_804BF740);
        fn_803231A4(pObj->p18, pObj->p28, pObj->p20, pObj->p1C, pObj->p0C,
                    pObj->field_1C7E0[idx], pObj->field_1C7E8);

        Unk18* p18 = (Unk18*)pObj->p18;
        f32 limit = pObj->field_1C7F0 + pObj->field_1C7E8;
        f32 aim = pObj->field_1C7F4;
        p18->field_4F0 = limit;
        p18->field_4EC = aim;

        s32 flag = GetBowUnkSelFlag(pObj->p14);
        s32 dir = fn_801F93FC(lbl_804BF740);
        fn_80344650(pObj, flag, pObj->field_1C7E0[dir], 0);

        if (pObj->field_1C7E4 != 0) {
            BowUnkFlags* p04 = pObj->p04;
            p04->field_1C = 1;
            p04->field_22 = 0;
            pObj->p28->field_08 = 0;
        } else {
            BowUnkFlags* p04 = pObj->p04;
            p04->field_13 = 1;
            p04->field_22 = 0;
            p04 = pObj->p04;
            p04->field_03 = 1;
            p04->field_22 = 0;

            if (pObj->field_1C7EC != 0) {
                RPSndAudioMgr::instance()->startStreamUnsigned(0x41);
            } else {
                RPSndAudioMgr::instance()->startStreamUnsigned(0x43);
            }

            StopBowWaveSound();

            pObj->field_1C800 = 0;
            pObj->field_1C809 = 0;
        }
    } else if (pObj->field_1C7E4 != 0 && pObj->p04->field_22 != 0) {
        BowUnkFlags* p04 = pObj->p04;
        p04->field_1C = 0;
        p04->field_22 = 0;
        p04 = pObj->p04;
        p04->field_13 = 1;
        p04->field_22 = 0;
        p04 = pObj->p04;
        p04->field_03 = 1;
        p04->field_22 = 0;
        pObj->p28->field_08 = 1;
        pObj->field_1C7E4 = 0;

        StopBowWaveSound();
    }

    fn_80322B68(pObj->p18, 0, -1.0f, -1.0f);

    Unk18* p18 = (Unk18*)pObj->p18;
    pObj->field_1C7F0 = p18->field_4F0 - pObj->field_1C7E8;
    pObj->field_1C7F4 = p18->field_4EC;
    pObj->p0C->subData.field_0x18 = p18->field_4EC;
    pObj->p10->field_19C = ((Unk18*)pObj->p18)->field_4EC;
    pObj->p0C->subData.field_0x1C = ((Unk18*)pObj->p18)->field_4F0;
    pObj->p10->field_198 =
        ((Unk18*)pObj->p18)->field_4F0 - pObj->field_1C7E8;
    pObj->p10->field_1A8 = ((Unk18*)pObj->p18)->field_50C;
    pObj->p04->field_2C = ((Unk18*)pObj->p18)->field_50C;

    if (pObj->field_1C7E4 == 0) {
        BowUnkFlags* p04 = pObj->p04;
        p04->field_03 = ((Unk18*)pObj->p18)->field_50C == 0;
        p04->field_22 = 0;
        p04 = pObj->p04;
        p04->field_13 = ((Unk18*)pObj->p18)->field_50C == 0;
        p04->field_22 = 0;
    }

    if (fn_8031B3C0(pObj->p10) > 0.02f || pObj->field_1C7D8 < 0xA) {
        fn_8031B3C0(pObj->p10);
        fn_8031F28C(pObj->p0C, 0);
    }

    fn_8032212C(pObj->p18);
    if (((Unk18*)pObj->p18)->field_4F8 != 0) {
        BowUnkState* p10 = pObj->p10;
        p10->setState(4);
        BowUnkFlags* p04 = pObj->p04;
        p04->field_21 = 0;
        p04->field_25 = 0;
        p04->field_22 = 0;
        fn_801EE518(pObj->p2C, 0);
    } else if (pObj->field_1C7E4 == 0) {
        bool isOne = ((Unk18*)pObj->p18)->field_4F4 == 1;
        BowUnkFlags* p04 = pObj->p04;
        p04->field_21 = 1;
        p04->field_25 = isOne;
        p04->field_22 = 0;
    }

    if (((Unk18*)pObj->p18)->field_4F9 != 0) {
        BowUnkFlags* p04 = pObj->p04;
        p04->field_03 = 0;
        p04->field_22 = 0;
        p04 = pObj->p04;
        p04->field_13 = 0;
        p04->field_22 = 0;

        if (((Unk18*)pObj->p18)->field_4FA != 0) {
            BowUnkState* p10 = pObj->p10;
            p10->setState(5);
            p10->field_348 = 0;
            pObj->field_1C7D4 = 3;
            pObj->field_1C7D8 = -1;
            fn_801EE518(pObj->p2C, 1);
        } else {
            BowUnkState* p10 = pObj->p10;
            p10->field_194 = 1.0f;
            p10->field_1A0 = -1;
        }
    }

    if (((LaneView*)pObj->p1C)->field_1FF0 != 0) {
        fn_801EE518(pObj->p2C, 1);
        pObj->field_1C7D4 = 3;
        pObj->field_1C7D8 = -1;
    }

    Bowling::RPBowTrajectoryGuide* pGuide =
        pObj->p08->entities.trajectoryGuide;
    if (pObj->field_1C7D8 == 0) {
        pGuide->Reset();
    }

    p18 = (Unk18*)pObj->p18;
    f32 limit = pObj->field_1C7E8;
    bool single = p18->field_4F4 == 1;
    u8 unk5C = p18->field_50C;
    f32 angle = p18->field_4EC;
    f32 startX = p18->field_4F0;
    pGuide->mStartX = startX;
    pGuide->mAngle = angle;
    pGuide->mActiveModelIndex = !single;
    pGuide->unk_0x5C = unk5C;
    pGuide->mLimitCenter = limit;
    pGuide->mLimitWidth = 6.8f;

    s32 flag = 0;
    if (((Unk18*)pObj->p18)->field_4F8 == 0 && pObj->field_1C7E4 == 0) {
        flag = 1;
    }
    pGuide->mIsVisible = flag;

    if (((Unk18*)pObj->p18)->field_4F9 != 0) {
        BowUnkFlags* p04 = pObj->p04;
        p04->field_06 = 0;
        p04->field_22 = 0;
        goto after_direction;
    }

    pObj->field_1C800++;
    pObj->p04->field_2F = fn_80322114(pObj->p18);

    if ((s32)fn_80347A80(pObj->p28) == 0) {
        if (((Unk18*)pObj->p18)->field_50C != 0) {
            pObj->field_1C800 = 0;
        }
        if (pObj->field_1C800 > 0x28 && ((Unk18*)pObj->p18)->field_4F8 == 0 &&
            pObj->field_1C7E4 == 0) {
            BowUnkFlags* p04 = pObj->p04;
            p04->field_06 = 1;
            p04->field_22 = 0;
            goto after_direction;
        }
        BowUnkFlags* p04 = pObj->p04;
        p04->field_06 = 0;
        p04->field_22 = 0;
        goto after_direction;
    }

    {
        s32 hit;
        if (pObj->p04->field_06 == 0) {
            hit = DirectionHit(pObj->p28);
            if (hit) {
                pObj->field_1C800 = 0;
            }
            if (pObj->field_1C800 == 0x12C) {
                BowUnkFlags* p04 = pObj->p04;
                p04->field_06 = 1;
                p04->field_22 = 0;
            }
        } else {
            if (pObj->field_1C800 > 0x186) {
                hit = DirectionHit(pObj->p28);
                if (hit) {
                    BowUnkFlags* p04 = pObj->p04;
                    p04->field_06 = 0;
                    p04->field_22 = 0;
                    pObj->field_1C800 = 0;
                }
            }
            goto after_direction;
        }
    }

after_direction:
    if (pObj->field_1C809 == 0) {
        LaneView* pLane = (LaneView*)pObj->p1C;
        if (pLane->field_1FF1 != 0 || pLane->field_1FA1 != 0) {
            StopBowStreamSound(5);
            pObj->field_1C809 = 1;
        }
    }

    if (Bowling::fn_80324B10(pObj->p1C) != 0) {
        fn_801EE518(pObj->p2C, 1);

        if (pObj->field_1C809 == 0) {
            StopBowStreamSound(5);
        }

        Bowling::LaneContext* pLane = pObj->p1C;
        nw4r::math::VEC3 v(pLane->throwContext.ballMtx._03,
                           pLane->throwContext.ballMtx._13,
                           pLane->throwContext.ballMtx._23);
        pObj->field_1C7EE = v.z > -180.0f;
        if (pObj->p14->field_B1 != 0) {
            pObj->field_1C7EE = 0;
        }

        BowUnkFlags* p04 = pObj->p04;
        p04->field_1C = 0;
        p04->field_22 = 0;
        p04 = pObj->p04;
        p04->field_13 = 0;
        p04->field_22 = 0;
        p04 = pObj->p04;
        p04->field_03 = 0;
        p04->field_22 = 0;
        pObj->field_1C7D4 = 4;
        pObj->field_1C7D8 = -1;

        pObj->p14->addResult(GetBowPinStatus(pObj->p1C));
    }

    if (pObj->field_1C7EE == 0) {
        fn_8034588C(pObj);
    }
}

// TODO(fork): 99.29% registers: flag/p10 and SE sound temporaries take
// different callee-saved registers than retail; all instructions and operands
// otherwise match.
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

        pObj->p10->setState7(GetBowUnkSelFlag(pObj->p14));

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

        Bowling::RPBowActiveBall* pBall = pObj->getBall(0);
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

//! @brief One pin matrix of the current lane
// fabricated
static inline nw4r::math::MTX34& GetBowPinMtx(Unk803433E4* pObj, s32 pin) {
    return pObj->mLanes[pObj->p14->field_D0].pinMtx[pin];
}

// TODO(fork): 99.04% scheduling: nine slots are left. Retail groups the pin
// matrix read as laneOffset + (pObj + pinIndex * 0x30) and keeps it live until
// the pin body is filled, where ours rebuilds the lane base and adds the index
// to it, and retail advances the obstacle loop's two index accumulators at
// their last use where ours advances them at the end of the slot. Neither a
// counter declared in the for-init, a u32 counter nor the matrix read after the
// body copy moves any of it.
/**
 * @brief Copies active pin and obstacle transforms into the current lane's data
 *
 * @param pObj Object to update
 */
extern "C" void fn_8034588C(Unk803433E4* pObj) {
    s32 pinIndex = 0;
    nw4r::math::MTX34 m;

    for (s32 i = 0; i < 10; i++) {
        u8 active = i >= pObj->p1C->pinCount
                        ? 0
                        : pObj->p1C->pPinManager->pPinBodies[i]->isActive;
        if (active != 0) {
            pObj->mLanes[pObj->p14->field_D0].pinMtx[pinIndex] =
                pObj->p1C->GetPinWorldMatrix(i);
            pObj->mLanes[pObj->p14->field_D0].pinMtx[pinIndex]._03 -=
                pObj->field_1C7E8;

            m = GetBowPinMtx(pObj, pinIndex);
            pObj->mLanes[pObj->p14->field_D0].pinBodies[pinIndex] =
                *pObj->p1C->pPinManager->pPinBodies[i];

            nw4r::math::VEC3 position(m._03, m._13, m._23);
            nw4r::math::VEC3 basisX(m._00, m._10, m._20);
            nw4r::math::VEC3 basisY(m._01, m._11, m._21);
            nw4r::math::VEC3 basisZ(m._02, m._12, m._22);

            pObj->mLanes[pObj->p14->field_D0].pinBodies[pinIndex].position =
                position;
            pObj->mLanes[pObj->p14->field_D0].pinBodies[pinIndex].basisX =
                basisX;
            pObj->mLanes[pObj->p14->field_D0].pinBodies[pinIndex].basisY =
                basisY;
            pObj->mLanes[pObj->p14->field_D0].pinBodies[pinIndex].basisZ =
                basisZ;

            pinIndex++;
            pObj->field_1C7F8 = pObj->p14->field_D0;
        }
    }

    s32 obstacleIndex = 0;
    for (s32 i = 0; i < 16; i++) {
        Bowling::ObstacleInstance* pObs = &pObj->p24->obstacles[i];
        if (pObs->active != 0) {
            nw4r::math::MTX34 mtx(
                pObs->body.basisX.x, pObs->body.basisY.x,
                pObs->body.basisZ.x, pObs->body.position.x,
                pObs->body.basisX.y, pObs->body.basisY.y,
                pObs->body.basisZ.y, pObs->body.position.y,
                pObs->body.basisX.z, pObs->body.basisY.z,
                pObs->body.basisZ.z, pObs->body.position.z);

            pObj->mLanes[pObj->p14->field_D0].obstacleScale[obstacleIndex] =
                pObs->baseScale;
            pObj->mLanes[pObj->p14->field_D0].obstacleMtx[obstacleIndex] = mtx;
            pObj->mLanes[pObj->p14->field_D0].obstacleMtx[obstacleIndex]._03 -=
                pObj->field_1C7E8;
            obstacleIndex++;
        }
    }
}

// TODO(fork): 96.70% registers: retail keeps the lane base plus its matrix
// arrays at 0x30 and 0xC1C as two extra induction pointers (three pointers
// stepping by 0xF30, _savegpr_21) and stores through them at offset 0, where we
// fold the field offset into the store and need only the lane base
// (_savegpr_23). Taking the two tables as source pointers reaches retail's
// instruction shape but MWCC still folds them into the loop body, and the score
// drops to 95.86%.
/**
 * @brief Refreshes the pin and obstacle matrices for each lane
 *
 * @param pObj Unknown object
 * @param arg Obstacle mapping flag
 */
extern "C" void fn_80345D88(Unk803433E4* pObj, u32 arg) {
    for (s32 i = 0; i < 20; i++) {
        pObj->p1C->laneXOffset = 0.0f;
        pObj->p24->ResetLaneObstacles(i, arg, 0.0f);
        pObj->p24->UpdateObstacleCollisionBounds();

        Bowling::PinStatus status;
        Bowling::UpdatePinHitState(&status, pObj->p24, i, arg);
        Bowling::fn_80327330(pObj->p1C, &status);

        pObj->mLanes[i].pinCount = 0;

        for (s32 pin = 0; pin < 10; pin++) {
            u8 active = IsBowPinActive(pObj->p1C, pin);
            if (active != 0) {
                pObj->mLanes[i].pinMtx[pObj->mLanes[i].pinCount] =
                    pObj->p1C->GetPinWorldMatrix(pin);
                pObj->mLanes[i].pinCount++;
            }
        }

        pObj->mLanes[i].obstacleCount = 0;
        for (s32 j = 0; j < 16; j++) {
            Bowling::ObstacleInstance* pObs = &pObj->p24->obstacles[j];
            if (pObs->active != 0) {
                nw4r::math::MTX34 mtx(
                    pObs->body.basisX.x, pObs->body.basisY.x,
                    pObs->body.basisZ.x, pObs->body.position.x,
                    pObs->body.basisX.y, pObs->body.basisY.y,
                    pObs->body.basisZ.y, pObs->body.position.y,
                    pObs->body.basisX.z, pObs->body.basisY.z,
                    pObs->body.basisZ.z, pObs->body.position.z);
                pObj->mLanes[i].obstacleScale[pObj->mLanes[i].obstacleCount] =
                    pObs->baseScale;
                pObj->mLanes[i].obstacleMtx[pObj->mLanes[i].obstacleCount] =
                    mtx;
                pObj->mLanes[i].obstacleCount++;
            }
        }
    }
}

/**
 * @brief Updates the bowling lane state machine
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80344400(Unk803433E4* pObj) {
    if (pObj->field_1C7D8 == 0) {
        BowUnkSel* p14 = pObj->p14;
        f32 f = (GetBowUnkSelFlag(p14) & 1) ? 17.5f : 0.0f;

        pObj->field_1C7E8 = f;
        pObj->p10->field_1A4 = (f32)(f64)f;

        pObj->p14->field_D0 = GetBowUnkSelFlag(pObj->p14);

        BowUnkState* p10 = pObj->p10;
        p10->setState(2);

        fn_8031FDC4(pObj->p0C, 0, 1);
        pObj->p1C->throwContext.throwState = 0;
        BowUnkFlags* p04 = pObj->p04;
        p04->field_12 = 1;
        p04->field_22 = 0;

        s32 idx = fn_801F93FC(lbl_804BF740);
        fn_80347C9C(pObj->p28, idx);

        pObj->p0C->field_0x08 = fn_801F93FC(lbl_804BF740);

        Bowling::RPBowActiveBall* pBall = pObj->p08->entities.balls[0];
        idx = fn_801F93FC(lbl_804BF740);
        pBall->index = pObj->p28->entries[idx];

        idx = fn_801F93FC(lbl_804BF740);
        fn_80345D88(pObj, pObj->field_1C7E0[idx]);
        pObj->field_1C7E4 = 1;
        ((UnkBowObj44*)pObj->p08->entities.unkPtr_0x04)->field_44 = 8;
    }

    BowUnkFlags* p04 = pObj->p04;
    if (p04->field_22 != 0) {
        p04->field_12 = 0;
        p04->field_22 = 0;
        pObj->field_1C7D4 = 1;
        pObj->field_1C7D8 = -1;
        ((UnkBowObj44*)pObj->p08->entities.unkPtr_0x04)->field_44 = 1;
    }

    fn_8031B3C0(pObj->p10);
    fn_8031F28C(pObj->p0C, 0);

    nw4r::math::MTX34 local;
    fn_8031EFE4(&local, pObj->p0C);
    pObj->p1C->throwContext.ballMtx = local;
}

// TODO(fork): 99.72% registers: taking the scale array as a f32* makes us form
// pLaneData + 0xF1C (addi, then a 0-offset load) where retail keeps the lane
// base in the register and folds the member into the 0xF1C load. Reading it as
// field_0F1C[n] gives retail's folded walker exactly, but it moves the entry
// pointer from r28 to r27, 36 differing slots against these 2, whatever the
// declaration order or a named result; the whole-lane getter is worse still
// (66), and *pScale++ is these same 2, so the pointer form is kept.
/**
 * @brief Rebuilds the obstacle set, pin status and mesh pose for a lane
 *
 * @param pObj Object to update
 * @param lane Lane index
 * @param arg2 Obstacle set index
 * @param arg3 Whether the throw is the second ball
 */
extern "C" void fn_80344650(Unk803433E4* pObj, s32 lane, u32 arg2, s32 arg3) {
    pObj->p1C->laneXOffset = pObj->field_1C7E8;
    pObj->p24->ResetLaneObstacles(lane, arg2, pObj->field_1C7E8);

    f32 f31 = 17.23f;
    f32 f30 = 16.47f;
    Bowling::ObstacleInstance* pEntry;
    f32* pScale;
    UnkF30Entry* pLaneData;

    for (s32 i = 0; i < 2; i++) {
        pEntry = (Bowling::ObstacleInstance*)((u8*)pObj->p24->obstacles +
                (i + 1) * 16 * sizeof(Bowling::ObstacleInstance));
        s32 idx = (i == 0) ? lane - 1 : lane + 1;
        if (idx < 0 || idx >= 0x14) {
            continue;
        }
        for (s32 j = 0; j < 16; j++) {
            pEntry[j].active = 0;
        }

        pLaneData = (UnkF30Entry*)((u8*)pObj + idx * 0xF30);
        pScale = pLaneData->field_0F1C;
        for (s32 n = 0; n < pLaneData->field_0F5C; n++) {
            nw4r::math::MTX34 mtx = pLaneData->field_0C1C[n];

            f32 f2;
            if ((lane & 1) == 0) {
                if (i == 0) {
                    f2 = -f30;
                } else {
                    f2 = f31;
                }
            } else {
                if (i == 0) {
                    f2 = 0.0f;
                } else {
                    f2 = f31 + f30;
                }
            }

            mtx._03 += f2;

            fn_80329088(&pEntry->body, 10.0f, 0.5f, 1.0f, 0.0f);

            nw4r::math::VEC3 position(mtx._03, mtx._13, mtx._23);
            nw4r::math::VEC3 basisX(mtx._00, mtx._10, mtx._20);
            nw4r::math::VEC3 basisY(mtx._01, mtx._11, mtx._21);
            nw4r::math::VEC3 basisZ(mtx._02, mtx._12, mtx._22);

            pEntry->body.position = position;
            pEntry->body.basisX = basisX;
            pEntry->body.basisY = basisY;
            pEntry->body.basisZ = basisZ;

            pEntry->baseScale = pScale[0];
            pScale++;
            pEntry->active = 1;
            pEntry++;
        }
    }

    pObj->p24->UpdateObstacleCollisionBounds();
    pObj->p1C->field_0x20CC = lane;

    Bowling::PinStatus status;
    Bowling::UpdatePinHitState(&status, pObj->p24, lane, arg2);
    Bowling::fn_80327330(pObj->p1C, &status);
    Bowling::ResetPinSetterState(pObj->p1C, 0);

    Bowling::LaneContext* pLane = pObj->p1C;
    pLane->field_1EC4 = 0;
    pLane->field_1EC0 = 0;

    Bowling::PinStatus statusCopy;
    Bowling::PinStatus status2;
    Bowling::UpdatePinHitState(&status2, pObj->p24, lane, arg2);
    statusCopy = status2;
    BowUnkSel* p14 = pObj->p14;
    p14->pinStatus = statusCopy;

    if (arg3 != 0) {
        fn_8031FDC4(pObj->p0C, 0, 1);
    } else {
        fn_8031FDC4(pObj->p0C, 1, 0);
    }
}

/**
 * @brief Initializes the scene state for a new throw
 *
 * @param pObj Object to initialize
 * @param arg2 Byte stored at 0x1C7DC
 * @param pPinBytes Four pin bytes
 * @param arg4 Byte stored at 0xB1 of the selection object
 * @param arg5 Value stored at 0xB4 of the selection object
 * @param arg6 Value used for 0xB8 of the selection object
 * @param arg7 Selects the throw state and stored at 0x1C7FC
 */
extern "C" void fn_803460FC(Unk803433E4* pObj, s32, u8 arg2, u8* pPinBytes,
                            u8 arg4, s32 arg5, s32 arg6, s32 arg7) {
    if (fn_801F93FC(lbl_804BF740) == 0) {
        fn_80347BA8(pObj->p28);
    }

    pObj->p1C->unkPtr_0x20C8 = pObj->p24;
    fn_80345D88(pObj, pPinBytes[0]);

    if (arg7 != 0) {
        pObj->field_1C7D4 = 0;
        pObj->field_1C7D8 = -1;
    } else {
        pObj->field_1C7D4 = 1;
        pObj->field_1C7D8 = -1;
    }
    pObj->field_1C7D8 = 0;

    BowUnkSel* p14;
    u8 flag;
    s32 idx = fn_801F93FC(lbl_804BF740);
    u32 entry = pObj->p28->entries[idx];
    p14 = pObj->p14;
    flag = pObj->field_1C7EC;

    p14->field_04 = 4;
    p14->field_08 = 0;
    memset(p14->queue, 0, 0xA0);
    p14->unk_AC = 0;
    p14->unk_AD = 0;
    p14->unk_AF = 0;

    p14->field_D0 = GetBowUnkSelFlag(p14);
    p14->field_B1 = arg4;
    p14->field_B4 = arg5;
    p14->field_B8 = arg6 >= 0 ? arg6 + 1 : 0x14;
    p14->field_D0 = GetBowUnkSelFlag(p14);
    p14->field_D4 = flag;
    p14->field_D8 = 0;
    p14->field_E0 = entry;

    pObj->p14->field_D8 = fn_801F93FC(lbl_804BF740);

    f32 f = (GetBowUnkSelFlag(pObj->p14) & 1) ? 17.5f : 0.0f;
    pObj->field_1C7E8 = f;

    fn_80344650(pObj, GetBowUnkSelFlag(pObj->p14), pPinBytes[0], 1);
    fn_803305D8(pObj->p04);
    fn_8032F6A4(pObj->p04, pObj->p2C, pObj->p14);
    fn_803231A4(pObj->p18, pObj->p28, pObj->p20, pObj->p1C, pObj->p0C,
                pPinBytes[0], pObj->field_1C7E8);
    fn_8031C078(pObj->p10);
    pObj->p10->field_340 = pObj->field_1C7EC;
    pObj->field_1C7DC = arg2;
    pObj->p10->field_1A4 = pObj->field_1C7E8;

    for (s32 i = 0; i < 4; i++) {
        fn_80316B08(pObj->p08, i, pPinBytes[i]);
    }

    pObj->field_1C7E0 = pPinBytes;
    pObj->field_1C7ED = 0;
    fn_80316C04(pObj->p08, 0);
    pObj->p08->field_0x1F1 = 1;

    f = pObj->field_1C7EC ? -5.0f : -9999.0f;
    pObj->p1C->field_0x2074 = f;

    pObj->field_1C7F0 = pObj->field_1C7F4 = 0.0f;
    pObj->field_1C7F8 = -1;
    pObj->field_1C7FC = arg7;

    idx = fn_801F93FC(lbl_804BF740);
    fn_80347C9C(pObj->p28, idx);

    idx = fn_801F93FC(lbl_804BF740);
    pObj->p0C->field_0x08 = idx;

    Bowling::RPBowActiveBall* pBall = pObj->p08->entities.balls[0];
    idx = fn_801F93FC(lbl_804BF740);
    pBall->index = pObj->p28->entries[idx];

    pObj->field_1C7E4 = 1;
}

namespace Bowling {

/**
 * @brief Flags object reached from Unk80342E9C::p04
 */
struct Unk80342E9CFlags {
    char unk00[0x7];         // at 0x00
    u8 field_07;             // at 0x07
    char unk08[0x17 - 0x08];  // at 0x08
    u8 field_17;             // at 0x17
    char unk18[0x19 - 0x18];  // at 0x18
    u8 field_19;             // at 0x19
    u8 field_1A;             // at 0x1A
    char unk1B[0x22 - 0x1B];  // at 0x1B
    u8 field_22;             // at 0x22
};

/**
 * @brief Animation state object reached from Unk80342E9C::p10
 */
struct Unk80342E9CState {
    char unk00[0x328];        // at 0x00
    s32 field_328;           // at 0x328
    s32 field_32C;           // at 0x32C
    char unk330[0x334 - 0x330]; // at 0x330
    u8 field_334;            // at 0x334
};

/**
 * @brief Selection object reached from Unk80342E9C::p14
 */
struct Unk80342E9CSelect {
    char unk00[0xAC];        // at 0x00
    u8 unk_AC;               // at 0xAC
    u8 unk_AD;               // at 0xAD
    char unkAE[0xAF - 0xAE];  // at 0xAE
    u8 unk_AF;               // at 0xAF
    u8 unk_B0;               // at 0xB0
    char unkB1[0xD0 - 0xB1];  // at 0xB1
    u32 field_D0;            // at 0xD0
};

/**
 * @brief Object fn_80342E9C updates
 *
 * The same object the scene state machine in RPBow_803433E4.cpp drives; only the
 * members this function touches are modeled here.
 */
struct Unk80342E9C {
    char unk00[0x4];             // at 0x00
    Unk80342E9CFlags* p04;       // at 0x04
    char unk08[0x8];             // at 0x08
    Unk80342E9CState* p10;      // at 0x10
    Unk80342E9CSelect* p14;     // at 0x14
    char unk18[0x4];             // at 0x18
    LaneContext* p1C;            // at 0x1C
    char unk20[0x4];             // at 0x20
    RPBowObstacleManager* p24;   // at 0x24
    void* p28;                   // at 0x28
    char unk2C[0x1C7D4 - 0x2C];   // at 0x2C
    s32 field_1C7D4;             // at 0x1C7D4
    s32 field_1C7D8;             // at 0x1C7D8
    u8 field_1C7DC;              // at 0x1C7DC
    char unk1C7DD[0x1C7EC - 0x1C7DD]; // at 0x1C7DD
    u8 field_1C7EC;              // at 0x1C7EC
    u8 field_1C7ED;              // at 0x1C7ED
    u8 field_1C7EE;              // at 0x1C7EE
    char unk1C7EF[0x1C808 - 0x1C7EF]; // at 0x1C7EF
    u8 field_1C808;              // at 0x1C808
};

/**
 * @brief Updates the lane's pin state machine, obstacle checks and sound
 *
 * @param p Object the scene state machine drives
 */
// TODO(fork): 99.59% registers: the sound block's inlined manager calls emit the
// right instructions but rotate r27-r31 against retail (manager, id, name, remote).
extern "C" void fn_80342E9C(Unk80342E9C* p) {
    u8* q;
    int flag;

    if (p->field_1C7D8 == 0) {
        if (p->field_1C7EE == 0) {
            LaneContext* pLane = p->p1C;
            pLane->throwContext.flag_0xAC = 1;
            pLane->throwContext.flag_0x58 = 0;
            pLane->throwContext.field_0x104 = 0;
        }
        q = (u8*)p->p04;
        q[7] = 1;
        q[0x22] = 0;
        p->field_1C808 = 0;
    }

    ResetPinSetterState(p->p1C, 0);
    flag = 0;

    if (p->field_1C7EE != 0) {
        if (p->field_1C7D8 == 0) {
            q = (u8*)p->p04;
            q[0x1A] = 1;
            q[0x22] = 0;
        }
        if (p->field_1C7D8 > 0xB4) {
            flag = 1;
        }
        goto L_803431C0;
    } else if (p->p14->unk_AF != 0) {
        if (p->field_1C7D8 == 0) {
            if (p->field_1C7EC == 0) {
                Unk80342E9CState* pState = p->p10;
                if (pState->field_328 != 0x11) {
                    pState->field_328 = 0x11;
                    pState->field_32C = -1;
                    pState->field_334 = 0;
                }
            } else {
                Unk80342E9CState* pState = p->p10;
                if (pState->field_328 != 0x10) {
                    pState->field_328 = 0x10;
                    pState->field_32C = -1;
                    pState->field_334 = 0;
                }
            }
            LaneContext* pLane = p->p1C;
            pLane->throwContext.flag_0xAC = 1;
            pLane->throwContext.flag_0x58 = 0;
            pLane->throwContext.field_0x104 = 0;
        } else if (p->p1C->throwContext.flag_0xF9 != 0) {
            q = (u8*)p->p04;
            q[0x17] = 1;
            q[0x22] = 0;
        }
    } else if (p->field_1C7D8 == 0) {
        if (p->field_1C7EC == 0) {
            Unk80342E9CState* pState = p->p10;
            if (pState->field_328 != 0x11) {
                pState->field_328 = 0x11;
                pState->field_32C = -1;
                pState->field_334 = 0;
            }
        } else {
            Unk80342E9CState* pState = p->p10;
            if (pState->field_328 != 0x10) {
                pState->field_328 = 0x10;
                pState->field_32C = -1;
                pState->field_334 = 0;
            }
        }
        LaneContext* pLane = p->p1C;
        pLane->throwContext.flag_0xAC = 1;
        pLane->throwContext.flag_0x58 = 0;
        pLane->throwContext.field_0x104 = 0;
        q = (u8*)p->p04;
        q[0x1A] = 1;
        q[0x22] = 0;
    }

L_803430AC:
    if (fn_80324B10(p->p1C) != 0 && p->field_1C7D8 > 0x78) {
        flag = 1;
    }

    nw4r::math::VEC3 vec(p->p1C->throwContext.ballMtx.m[0][3],
                         p->p1C->throwContext.ballMtx.m[1][3],
                         p->p1C->throwContext.ballMtx.m[2][3]);
    int r29 = p->p24->CheckObstacleCollision(p->p14->field_D0, &vec);
    p->p1C->throwContext.flag_0xD0 = (u8)r29;

    if (p->field_1C808 != 0 && r29 == 0) {
        if (p->p14->unk_AF != 0) {
            nw4r::math::VEC3 vec2(p->p1C->throwContext.ballMtx.m[0][3],
                                  p->p1C->throwContext.ballMtx.m[1][3],
                                  p->p1C->throwContext.ballMtx.m[2][3]);
            if (p->p24->CheckObstaclePassed(p->p14->field_D0, &vec2) != 0) {
                q = (u8*)p->p04;
                q[0x17] = 1;
                q[0x22] = 0;
            }
        }
    }

    if (p->field_1C808 == 0 && r29 != 0) {
        p->p1C->pBallSound->startSound(0u, 0);
    }
    p->field_1C808 = (u8)r29;

L_803431C0:
    if (p->field_1C7DC != 0) {
        flag = 0;
    }

    if (p->field_1C7D8 > 5 && fn_80347AC4(p->p28) != 0) {
        u32 remote = fn_80347B0C(p->p28);
        const char* pName = (const char*)lbl_803930E8;
        RPSndAudioMgr::instance()->startSystemSeWithRemote(pName, remote);
        remote = fn_80347B0C(p->p28);
        pName = (const char*)(lbl_803930E8 + 0x23);
        RPSndAudioMgr::instance()->startSystemSeWithRemote(pName, remote);
        flag = 1;
    }

    if (flag != 0) {
        if (p->p14->unk_AC != 0) {
            if (p->p14->unk_B0 != 0) {
                p->field_1C7D4 = 5;
                p->field_1C7D8 = -1;
            } else {
                p->field_1C7D4 = 6;
                p->field_1C7D8 = -1;
            }
        } else if (p->p14->unk_AD != 0) {
            p->field_1C7D4 = 1;
            p->field_1C7D8 = -1;
        } else {
            p->field_1C7D4 = 2;
            p->field_1C7D8 = -1;
        }
        q = (u8*)p->p04;
        q[7] = 0;
        q[0x22] = 0;
        q = (u8*)p->p04;
        q[0x19] = 0;
        q[0x22] = 0;
        q = (u8*)p->p04;
        q[0x17] = 0;
        q[0x22] = 0;
        q = (u8*)p->p04;
        q[0x1A] = 0;
        q[0x22] = 0;
        p->field_1C7ED = 0;
    }
}

} // namespace Bowling
