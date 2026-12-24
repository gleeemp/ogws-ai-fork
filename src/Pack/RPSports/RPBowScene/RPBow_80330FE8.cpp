#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <Pack/RPSports/RPBowScene/RPBowSound.h>
#include <string.h>

extern "C" int rand();
extern u8 lbl_804BF998;

/**
 * @brief Pin number of each pin as it is drawn on the lane display, indexed by the bit the pin
 * occupies in a PinStatus
 */
struct PinDisplayOrder {
    s32 mPins[10]; // at 0x0
};

extern const PinDisplayOrder lbl_80392C08;

namespace Bowling {


// Extern functions:
void fn_80334270(NpcContext* pContext);
void InitNpcContext(NpcContext* pContext, int laneIdx, int npcIdx);
void fn_80324994(PinStatus* pStatus, LaneContext* pLane);
void fn_80327330(LaneContext* pLane, PinStatus* pStatus);
int fn_80324B10(LaneContext* pLane);
void fn_80324DD0(LaneContext* pLane, nw4r::math::VEC3* pVelocity, u8 arg);
void ResetPinSetterState(LaneContext* pLane, u8 isNewRack);
int IsPinSetterActive(LaneContext* pLane);
void CalculateNpcBallTransform(nw4r::math::MTX34* pMtx, const NpcContext* pNpc);
void CalculateNpcThrowVelocity(nw4r::math::VEC3* pVelocity, const RPBowNpcManager* pManager, nw4r::math::VEC3* pPosition, const PinStatus* pPinStatus);
void UpdateNpcLane(u8* pLane, const NpcContext* pNpc);

// fabricated: the throw site reads one column of the ball transform per call, which is what a
// matrix-returning wrapper around the out-parameter function gives when it is inlined.
static inline nw4r::math::MTX34 GetNpcBallTransform(const NpcContext* pNpc) {
    nw4r::math::MTX34 mtx;
    CalculateNpcBallTransform(&mtx, pNpc);
    return mtx;
}

// fabricated: the call hands the callee a copy of the vector, which is what a by-value parameter
// of an inline that takes the vector's address gives.
static inline void StartThrow(LaneContext* pLane, nw4r::math::VEC3 velocity, u8 arg) {
    fn_80324DD0(pLane, &velocity, arg);
}

/**
 * @brief Initializes audio-related structures for the manager
 * @details Allocates memory for sound actors and configures 3D audio settings.
 *
 * @param laneIdx Index of the lane
 */
void RPBowNpcManager::InitAudioActors(int /* laneIdx */) {
    mpSoundAudioMgr = new RPBowBallSndObject();
}

/**
 * @brief Configures internal pointers and prepares initial contexts
 *
 * @param pLaneContext Pointer to the lane physics and gameplay context
 * @param pNpc0 Pointer to the first NPC object
 * @param pNpc1 Pointer to the second NPC object
 * @param pNpc2 Pointer to the third NPC object
 * @param laneIdx Lane index
 * @param pReturnRack Rack containing usable balls
 * @param pAudioStruct Pointer to the audio structure
 */
void RPBowNpcManager::Setup(LaneContext* pLaneContext, NpcContext* pNpc0, NpcContext* pNpc1, NpcContext* pNpc2, int laneIdx, RPBowBallReturnRack* pReturnRack, void* pAudioStruct) {
    mpNpcs[0] = pNpc0;
    mpNpcs[1] = pNpc1;
    mpNpcs[2] = pNpc2;

    mpLaneContext = pLaneContext;
    mLaneIdx = laneIdx;
    mpReturnRack = pReturnRack;
    mpActiveBall = (RPBowActiveBall*)pAudioStruct;

    memset(&mStateId, 0, 12);

    for (int i = 0; i < 3; i++) {
        fn_80334270(mpNpcs[i]);
        InitNpcContext(mpNpcs[i], mLaneIdx, i);
    }

    mpCurrentNpc = mpNpcs[0];
    mCurrentNpcIdx = 0;
}

/**
 * @brief Tests whether the lane is idle
 *
 * @return 1 if idle, 0 otherwise
 */
int RPBowNpcManager::IsLaneIdle() {
    return mStateId == 0;
}

/**
 * @brief Sets the NPC state flag
 *
 * @param flag Status value applied
 */
void RPBowNpcManager::SetStateFlag(u8 flag) {
    mDisableResultSfx = flag;
}

/**
 * @brief Activates a new NPC turn for the lane
 * @details Cycles to the next NPC in the lane (0->1->2->0).
 */
void RPBowNpcManager::ActivateNpcTurn() {
    memset(&mStateId, 0, 12);
    mStateId = 1;
    mStateTimer = -1;
    mpLaneContext->throwContext.throwState = 0;

    mpCurrentNpc = mpNpcs[mCurrentNpcIdx];

    int nextIdx = mCurrentNpcIdx; // TODO: remove?
    mCurrentNpcIdx = mCurrentNpcIdx + 1;
    if (mCurrentNpcIdx == 3) {
        mCurrentNpcIdx = 0;
    }
}

// States for RPBowNpcManager::Update()
enum NpcBowlingStates {
    NPC_BOWLING_STATE_IDLE = 0,               // Inactive, ball hidden off-screen
    NPC_BOWLING_STATE_WAIT_PREPARE_LINE = 1,  // Walk to approach area, pick up ball
    NPC_BOWLING_STATE_PREPARE = 2,            // Idle at line, RNG delay before bowling
    NPC_BOWLING_STATE_RUN = 3,                // Swing and release ball
    NPC_BOWLING_STATE_SEE = 4,                // Watch ball roll, handle result SFX
    NPC_BOWLING_STATE_BACK = 5,               // Walk to ball return or back to seat
};

/**
 * @brief Updates the manager's state machine
 */
// TODO(fork): 98.1% layout/types: the ball position, the by-value throw vector and the pin
// display order now come from the copies and inlines below, which took this from 90.4% and put
// the frame at retail's 0x230. What is left is where the 40-byte order copy lands (r1+0x1a0
// here, r1+0xe0 in retail, so the four ball-transform matrices sit 0x28 low) and the three
// block-scoped PinStatus slots. Separately, retail tests the whole word an IsBallOnRack call
// returns while bowling.h declares it u8, which needs that unit to change with the header.
// Batch 3794 joined this file with RPBow_80330FE8 and the score did not move: the first difference is
// still instruction 24, a switch case body 8 bytes larger, so the frame layout above is still the cause.
void RPBowNpcManager::Update() {
    if (mStateTimer < 0) {
        mStateTimer = 0;
    }

    switch (mStateId) {
    case 0: {
        // Park the ball out of sight while the lane is idle
        nw4r::math::MTX34 mtx;
        mtx._23 = 9999.0f;
        mpLaneContext->throwContext.ballMtx = mtx;
        mActiveSubObjIdx = -1;
        break;
    }
    case 1: {
        if (mActiveSubObjIdx < 0) {
            mActiveSubObjIdx = mpReturnRack->SelectBallForNPC();
        }

        if (mActiveSubObjIdx >= 0) {
            mpCurrentNpc->targetZPos =
                mpReturnRack->mBalls[mActiveSubObjIdx].mPos.z +
                gBallReturnRackConstants.mPositionOffsets[mpReturnRack->mRackIndex].z;
        } else {
            mpCurrentNpc->targetZPos = -999.0f;
        }

        if (mStateTimer == 0) {
            NpcContext* pNpc = mpCurrentNpc;
            pNpc->npcState = NPC_STATE_WALK_TO_APPROACH_AREA;
            pNpc->stateFrameCounter = -1;
            pNpc->triggerTransition = 0;
        }

        if (mpCurrentNpc->triggerTransition) {
            mStateId = 2;
            mStateTimer = -1;
        }

        if (mpCurrentNpc->isHoldingBall) {
            mpLaneContext->throwContext.throwState = 0;
            mpActiveBall->index = mpReturnRack->GetBallSlotIndex(mActiveSubObjIdx);
            if (mpReturnRack->IsBallOnRack(mActiveSubObjIdx)) {
                mpReturnRack->RemoveBallFromRack(mActiveSubObjIdx);
            }
        }

        mHasReleasedBall = false;
        break;
    }
    case 2: {
        if (rand() % 100 == 0 && mStateTimer > 0x50 && !IsPinSetterActive(mpLaneContext)) {
            mStateId = 3;
            mStateTimer = -1;
        }
        break;
    }
    case 3: {
        if (mStateTimer == 0) {
            NpcContext* pNpc = mpCurrentNpc;
            pNpc->npcState = NPC_STATE_BOWL;
            pNpc->stateFrameCounter = -1;
            pNpc->triggerTransition = 0;

            ResetPinSetterState(mpLaneContext, mIsSecondThrow);
            mHasPlayedGutterSfx = false;

            if (mIsSecondThrow) {
                PinStatus status;
                fn_80324994(&status, mpLaneContext);
                fn_80327330(mpLaneContext, &status);
            } else {
                PinStatus status;
                status.pinBits[3] = -1;
                status.pinBits[2] = -1;
                status.pinBits[1] = -1;
                status.pinBits[0] = -1;
                status.pinCount = 10;
                fn_80327330(mpLaneContext, &status);
            }
        }

        u8 throwNow = mpCurrentNpc->triggerThrow;
        mpCurrentNpc->triggerThrow = 0;
        if (throwNow) {

            nw4r::math::VEC3 pos(GetNpcBallTransform(mpCurrentNpc).m[0][3],
                                 GetNpcBallTransform(mpCurrentNpc).m[1][3],
                                 GetNpcBallTransform(mpCurrentNpc).m[2][3]);

            nw4r::math::VEC3 velocity;
            if (mIsSecondThrow) {
                nw4r::math::VEC3 vel;
                CalculateNpcThrowVelocity(&vel, this, &pos, &mPinStatus);
                velocity = vel;
            } else {
                PinStatus status;
                status.pinBits[3] = -1;
                status.pinBits[2] = -1;
                status.pinBits[1] = -1;
                status.pinBits[0] = -1;
                status.pinCount = 10;
                nw4r::math::VEC3 vel;
                CalculateNpcThrowVelocity(&vel, this, &pos, &status);
                velocity = vel;
            }

            StartThrow(mpLaneContext, velocity, 0);
            mHasReleasedBall = true;
        }

        if (mpCurrentNpc->triggerTransition) {
            mStateId = 4;
            mStateTimer = -1;
        }
        break;
    }
    case 4: {
        if (!mHasPlayedGutterSfx && mpLaneContext->throwContext.isGutterBall && !mDisableResultSfx) {
            mpSoundAudioMgr->startSound(0x34u);
            mHasPlayedGutterSfx = true;
        }

        if (!fn_80324B10(mpLaneContext)) {
            break;
        }

        mpReturnRack->SpawnBallOnRack(mActiveSubObjIdx);
        mActiveSubObjIdx = -1;
        mStateId = 5;
        mStateTimer = -1;

        PinStatus status;
        fn_80324994(&status, mpLaneContext);

        if (!mDisableResultSfx) {
            if (!mIsSecondThrow) {
                if (status.GetStandingPinCount() == 0) {
                    mpSoundAudioMgr->startSound(0x2Fu);
                    mpSoundAudioMgr->startSound(0x50u);
                } else if (status.GetStandingPinCount() <= 3) {
                    mpSoundAudioMgr->startSound(0x31u);
                } else if (status.GetStandingPinCount() <= 9) {
                    mpSoundAudioMgr->startSound(0x32u);
                }
            } else if (status.GetStandingPinCount() == 0) {
                bool isSplit;
                if (lbl_804BF998) {
                    isSplit = true;
                } else if (mPinStatus.pinBits[0] & 1) {
                    isSplit = false;
                } else {
                    // The order is read from its own copy, as the display order is walked once
                    // per pin
                    PinDisplayOrder order = lbl_80392C08;
                    u32 pinMask = 0;
                    for (int i = 0; i < mPinStatus.pinCount; i++) {
                        if (mPinStatus.pinBits[i / 30] & (1 << (i % 30))) {
                            pinMask |= 1 << order.mPins[i];
                        }
                    }

                    isSplit = false;
                    for (int j = 0; j < 5 && !isSplit; j++) {
                        if (!(pinMask & (1 << j))) {
                            continue;
                        }
                        if (pinMask & (1 << (j + 1))) {
                            continue;
                        }
                        for (int k = j + 2; k < 7; k++) {
                            if (pinMask & (1 << k)) {
                                isSplit = true;
                                break;
                            }
                        }
                    }
                }

                if (isSplit) {
                    mpSoundAudioMgr->startSound(0x33u);
                    mpSoundAudioMgr->startSound(0x52u);
                } else {
                    mpSoundAudioMgr->startSound(0x30u);
                    mpSoundAudioMgr->startSound(0x51u);
                }
            } else if (status.GetStandingPinCount() != mPinStatus.GetStandingPinCount()) {
                mpSoundAudioMgr->startSound(0x36u);
            } else if (!mHasPlayedGutterSfx) {
                mpSoundAudioMgr->startSound(0x35u);
            }
        }

        PinStatus updated;
        fn_80324994(&updated, mpLaneContext);
        mPinStatus = updated;
        break;
    }
    case 5: {
        if (mStateTimer == 0) {
            if (!mIsSecondThrow) {
                PinStatus status;
                fn_80324994(&status, mpLaneContext);
                mShouldReturnToSeat = status.GetStandingPinCount() == 0;
            } else {
                mShouldReturnToSeat = 1;
            }
        }

        if (mStateTimer == 0) {
            if (mShouldReturnToSeat) {
                PinStatus status;
                fn_80324994(&status, mpLaneContext);
                if (status.GetStandingPinCount() == 0) {
                    mpCurrentNpc->flag_A5 = 1;
                } else {
                    mpCurrentNpc->flag_A5 = 0;
                }
                NpcContext* pNpc = mpCurrentNpc;
                pNpc->npcState = NPC_STATE_WALK_BACK_TO_SEAT;
                pNpc->stateFrameCounter = -1;
                pNpc->triggerTransition = 0;
            } else {
                NpcContext* pNpc = mpCurrentNpc;
                pNpc->npcState = NPC_STATE_WALK_TO_BALL_RETURN;
                pNpc->stateFrameCounter = -1;
                pNpc->triggerTransition = 0;
            }
        }

        if (!mShouldReturnToSeat) {
            if (mActiveSubObjIdx < 0) {
                mActiveSubObjIdx = mpReturnRack->SelectBallForNPC();
            }

            if (mActiveSubObjIdx >= 0) {
                mpCurrentNpc->targetZPos =
                    mpReturnRack->mBalls[mActiveSubObjIdx].mPos.z +
                    gBallReturnRackConstants.mPositionOffsets[mpReturnRack->mRackIndex].z;
            } else {
                mpCurrentNpc->targetZPos = -999.0f;
            }
        }

        if (!mShouldReturnToSeat && mpCurrentNpc->isHoldingBall) {
            mpLaneContext->throwContext.throwState = 0;
            mpActiveBall->index = mpReturnRack->GetBallSlotIndex(mActiveSubObjIdx);
            if (mpReturnRack->IsBallOnRack(mActiveSubObjIdx)) {
                mpReturnRack->RemoveBallFromRack(mActiveSubObjIdx);
            }
        }

        if (mpCurrentNpc->triggerTransition) {
            if (mShouldReturnToSeat) {
                if (mActiveSubObjIdx >= 0) {
                    mpReturnRack->ReleaseBallFromNPC(mActiveSubObjIdx);
                    mActiveSubObjIdx = -1;
                }
                mStateId = 0;
                mStateTimer = -1;
            } else {
                mIsSecondThrow = 1;
                mStateId = 2;
                mStateTimer = -1;
            }
            mpLaneContext->throwContext.throwState = 0;
        }
        break;
    }
    }

    mStateTimer++;

    nw4r::math::VEC3 pos;
    UpdateNpcLane((u8*)&pos, mpCurrentNpc);
    mpSoundAudioMgr->set3DPosition(pos);

    if (mpCurrentNpc->isHoldingBall) {
        nw4r::math::MTX34 mtx;
        CalculateNpcBallTransform(&mtx, mpCurrentNpc);
        mpLaneContext->throwContext.ballMtx = mtx;
    }
}

extern "C" int sprintf(char* pBuf, const char* pFormat, ...);
extern "C" void fn_801C38B8(char* pStr, int arg, f32 x, f32 y, f32 scale,
                            int flags);

/**
 * @brief Prints debug information for this NPC manager
 * @details Example string formats: 'NPC[0(1st)] PREPARE phy:0'
 */
void RPBowNpcManager::DebugPrintNpcState() {
    char buf[0x100];
    const char* names[6] = {"IDLE",  "WAIT_PREPARE_LINE", "PREPARE",
                            "RUN",   "SEE",                "BACK"};

    // One text row per lane: the column is fixed, the row follows the lane
    int posY = mLaneIdx * 20 + 100;
    int phy = mpLaneContext->throwContext.throwState;

    sprintf(buf, "NPC[%d(%s)] %s  phy:%d", mLaneIdx,
            mIsSecondThrow ? "2nd" : "1st",
            names[mStateId], phy);
    int posX = 400;
    fn_801C38B8(buf, -1, (f32)posX, (f32)posY, 1.0f, 1);
}


/**
 * @brief Calculates the throw velocity of an NPC
 *
 * @param[out] pVelocity Output velocity
 * @param pNpcManager NPC manager of the lane
 * @param pPosition Position the throw is aimed from
 * @param pPinStatus Status of the pins on the lane
 */
void CalculateNpcThrowVelocity(nw4r::math::VEC3* pVelocity,
                               const RPBowNpcManager* pNpcManager,
                               nw4r::math::VEC3* pPosition,
                               const PinStatus* pPinStatus) {
    int pinIdx = 0;
    for (int i = 9; i >= 0; i--) {
        if (pPinStatus->pinBits[i / 30] & (1 << (i % 30))) {
            pinIdx = i;
        }
    }

    nw4r::math::VEC3 pinPos(
        pNpcManager->mpLaneContext->GetPinWorldMatrix(pinIdx).m[0][3],
        pNpcManager->mpLaneContext->GetPinWorldMatrix(pinIdx).m[1][3],
        pNpcManager->mpLaneContext->GetPinWorldMatrix(pinIdx).m[2][3]);

    nw4r::math::VEC3 dir;
    nw4r::math::VEC3Sub(&dir, &pinPos, pPosition);
    dir.y = 0.0f;
    PSVECNormalize((Vec*)&dir, (Vec*)&dir);

    nw4r::math::VEC3 up(0.0f, 1.0f, 0.0f);
    nw4r::math::VEC3 cross;
    PSVECCrossProduct((Vec*)&dir, (Vec*)&up, (Vec*)&cross);

    nw4r::math::MTX34 rotMtx(cross.x, up.x, dir.x, 0.0f,
                             cross.y, up.y, dir.y, 0.0f,
                             cross.z, up.z, dir.z, 0.0f);

    f32 speed = 0.05f;
    if (pPinStatus->GetStandingPinCount() == 10) {
        speed = 0.06f;
    }
    if (pPinStatus->GetStandingPinCount() == 1) {
        speed = 0.08f;
    }

    nw4r::math::VEC3 vel;
    vel.z = 3.0f * RPUtlRandom::getF32() + 5.029318f;
    vel.y = 0.5f * RPUtlRandom::getF32() + 1.130258f;
    vel.x = speed * (2.0f * RPUtlRandom::getF32() - 1.0f);

    VEC3TransformNormal(pVelocity, &rotMtx, &vel);
}

} // namespace Bowling
