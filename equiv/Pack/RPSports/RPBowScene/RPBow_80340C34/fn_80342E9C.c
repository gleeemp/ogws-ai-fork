// Behaviour-equivalent tier: the bowling lane's per-frame update, written from
// the disassembly; certified by equiv_test, not by bytes.
#include <Pack/RPAudio.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBowSound.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <revolution/MTX/mtx.h>
#include <revolution/MTX/vec.h>
#include <cmath>
#include <string.h>

// Declarations of functions and data defined in other units
extern "C" s32 fn_80347AC4(void* pObj);
extern "C" u32 fn_80347B0C(void* pObj);
extern "C" char lbl_803930E8[];

namespace Bowling {

void ResetPinSetterState(LaneContext* pLane, u8 arg);
int fn_80324B10(LaneContext* pLane);

/**
 * @brief Flags object reached from Unk80342E9C::p04
 */
struct BowUnkFlags {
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
struct BowUnkState {
    char unk00[0x328];          // at 0x00
    s32 field_328;              // at 0x328
    s32 field_32C;              // at 0x32C
    char unk330[0x334 - 0x330];  // at 0x330
    u8 field_334;               // at 0x334
};

/**
 * @brief Selection object reached from Unk80342E9C::p14
 */
struct BowUnkSel {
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
    char unk00[0x4];                 // at 0x00
    BowUnkFlags* p04;                // at 0x04
    char unk08[0x8];                 // at 0x08
    BowUnkState* p10;                // at 0x10
    BowUnkSel* p14;                  // at 0x14
    char unk18[0x4];                 // at 0x18
    LaneContext* p1C;                // at 0x1C
    char unk20[0x4];                 // at 0x20
    RPBowObstacleManager* p24;       // at 0x24
    void* p28;                       // at 0x28
    char unk2C[0x1C7D4 - 0x2C];       // at 0x2C
    s32 field_1C7D4;                 // at 0x1C7D4
    s32 field_1C7D8;                 // at 0x1C7D8
    u8 field_1C7DC;                  // at 0x1C7DC
    char unk1C7DD[0x1C7EC - 0x1C7DD]; // at 0x1C7DD
    u8 field_1C7EC;                  // at 0x1C7EC
    u8 field_1C7ED;                  // at 0x1C7ED
    u8 field_1C7EE;                  // at 0x1C7EE
    char unk1C7EF[0x1C808 - 0x1C7EF]; // at 0x1C7EF
    u8 field_1C808;                  // at 0x1C808
};

/**
 * @brief Updates the lane's pin state machine, obstacle checks and sound
 *
 * @param p Object the scene state machine drives
 */
extern "C" void fn_80342E9C(Unk80342E9C* p) {
    int transition = 0;

    if (p->field_1C7D8 == 0) {
        if (p->field_1C7EE == 0) {
            LaneContext* pLane = p->p1C;
            pLane->throwContext.flag_0xAC = 1;
            pLane->throwContext.flag_0x58 = 0;
            pLane->throwContext.field_0x104 = 0;
        }

        BowUnkFlags* pFlags = p->p04;
        pFlags->field_07 = 1;
        pFlags->field_22 = 0;
        p->field_1C808 = 0;
    }

    ResetPinSetterState(p->p1C, 0);

    if (p->field_1C7EE != 0) {
        if (p->field_1C7D8 == 0) {
            BowUnkFlags* pFlags = p->p04;
            pFlags->field_1A = 1;
            pFlags->field_22 = 0;
        }

        if (p->field_1C7D8 > 0xB4) {
            transition = 1;
        }
    } else {
        if (p->p14->unk_AF != 0) {
            if (p->field_1C7D8 == 0) {
                if (p->field_1C7EC == 0) {
                    BowUnkState* pState = p->p10;
                    if (pState->field_328 != 0x11) {
                        pState->field_328 = 0x11;
                        pState->field_32C = -1;
                        pState->field_334 = 0;
                    }
                } else {
                    BowUnkState* pState = p->p10;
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
                BowUnkFlags* pFlags = p->p04;
                pFlags->field_17 = 1;
                pFlags->field_22 = 0;
            }
        } else if (p->field_1C7D8 == 0) {
            if (p->field_1C7EC == 0) {
                BowUnkState* pState = p->p10;
                if (pState->field_328 != 0x11) {
                    pState->field_328 = 0x11;
                    pState->field_32C = -1;
                    pState->field_334 = 0;
                }
            } else {
                BowUnkState* pState = p->p10;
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

            BowUnkFlags* pFlags = p->p04;
            pFlags->field_1A = 1;
            pFlags->field_22 = 0;
        }

        if (fn_80324B10(p->p1C) != 0 && p->field_1C7D8 > 0x78) {
            transition = 1;
        }

        nw4r::math::VEC3 vec(p->p1C->throwContext.ballMtx.m[0][3],
                            p->p1C->throwContext.ballMtx.m[1][3],
                            p->p1C->throwContext.ballMtx.m[2][3]);
        int obstacleHit = p->p24->CheckObstacleCollision(p->p14->field_D0, &vec);
        p->p1C->throwContext.flag_0xD0 = (u8)obstacleHit;

        if (p->field_1C808 != 0 && obstacleHit == 0) {
            if (p->p14->unk_AF != 0) {
                nw4r::math::VEC3 vec2(p->p1C->throwContext.ballMtx.m[0][3],
                                     p->p1C->throwContext.ballMtx.m[1][3],
                                     p->p1C->throwContext.ballMtx.m[2][3]);
                if (p->p24->CheckObstaclePassed(p->p14->field_D0, &vec2) != 0) {
                    BowUnkFlags* pFlags = p->p04;
                    pFlags->field_17 = 1;
                    pFlags->field_22 = 0;
                }
            }
        }

        if (p->field_1C808 == 0 && obstacleHit != 0) {
            p->p1C->pBallSound->startSound(0UL, 0);
        }
        p->field_1C808 = (u8)obstacleHit;
    }

    if (p->field_1C7DC != 0) {
        transition = 0;
    }

    if (p->field_1C7D8 > 5 && fn_80347AC4(p->p28) != 0) {
        u32 remote = fn_80347B0C(p->p28);
        const char* pName = lbl_803930E8;
        RPSndAudioMgr::instance()->startSystemSeWithRemote(pName, remote);
        remote = fn_80347B0C(p->p28);
        pName = lbl_803930E8 + 0x23;
        RPSndAudioMgr::instance()->startSystemSeWithRemote(pName, remote);
        transition = 1;
    }

    if (transition != 0) {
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

        p->p04->field_07 = 0;
        p->p04->field_22 = 0;
        p->p04->field_19 = 0;
        p->p04->field_22 = 0;
        p->p04->field_17 = 0;
        p->p04->field_22 = 0;
        p->p04->field_1A = 0;
        p->p04->field_22 = 0;
        p->field_1C7ED = 0;
    }
}

} // namespace Bowling
