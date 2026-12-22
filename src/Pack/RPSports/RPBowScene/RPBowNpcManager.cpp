#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPSports/RPBowScene/RPBowSound.h>
#include <Pack/RPKernel.h>
#include <string.h>

extern "C" int rand();

extern u8 lbl_804BF998;
extern const s32 lbl_80392C08[10];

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
void CalculateNpcThrowVelocity(nw4r::math::VEC3* pVelocity, const RPBowNpcManager* pManager, const nw4r::math::VEC3* pPosition, const PinStatus* pPinStatus);
void UpdateNpcLane(u8* pLane, const NpcContext* pNpc);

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
// TODO(fork): 88.1% registers: the frame is 0x150 against retail's 0x230 (fewer stacked
// temporaries), so every r1-relative operand differs and the register allocation follows it.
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
            mpCurrentNpc->npcState = NPC_STATE_WALK_TO_APPROACH_AREA;
            mpCurrentNpc->stateFrameCounter = -1;
            mpCurrentNpc->triggerTransition = 0;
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
            mpCurrentNpc->npcState = NPC_STATE_BOWL;
            mpCurrentNpc->stateFrameCounter = -1;
            mpCurrentNpc->triggerTransition = 0;

            ResetPinSetterState(mpLaneContext, mIsSecondThrow);
            mHasPlayedGutterSfx = false;

            if (mIsSecondThrow) {
                PinStatus status;
                fn_80324994(&status, mpLaneContext);
                fn_80327330(mpLaneContext, &status);
            } else {
                PinStatus status = { { -1, -1, -1, -1 }, 10 };
                fn_80327330(mpLaneContext, &status);
            }
        }

        if (mpCurrentNpc->triggerThrow) {
            mpCurrentNpc->triggerThrow = 0;

            nw4r::math::MTX34 mtx;
            CalculateNpcBallTransform(&mtx, mpCurrentNpc);
            nw4r::math::VEC3 pos(mtx._03, mtx._13, mtx._23);

            nw4r::math::VEC3 velocity;
            if (mIsSecondThrow) {
                CalculateNpcThrowVelocity(&velocity, this, &pos, &mPinStatus);
            } else {
                PinStatus status = { { -1, -1, -1, -1 }, 10 };
                CalculateNpcThrowVelocity(&velocity, this, &pos, &status);
            }

            fn_80324DD0(mpLaneContext, &velocity, 0);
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
            mpSoundAudioMgr->startSound((u32)0x34);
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
                    mpSoundAudioMgr->startSound((u32)0x2F);
                    mpSoundAudioMgr->startSound((u32)0x50);
                } else if (status.GetStandingPinCount() <= 3) {
                    mpSoundAudioMgr->startSound((u32)0x31);
                } else if (status.GetStandingPinCount() <= 9) {
                    mpSoundAudioMgr->startSound((u32)0x32);
                }
            } else if (status.GetStandingPinCount() == 0) {
                bool isSplit;
                if (lbl_804BF998) {
                    isSplit = true;
                } else if (mPinStatus.pinBits[0] & 1) {
                    isSplit = false;
                } else {
                    u32 pinMask = 0;
                    for (int i = 0; i < mPinStatus.pinCount; i++) {
                        if (mPinStatus.pinBits[i / 30] & (1 << (i % 30))) {
                            pinMask |= 1 << lbl_80392C08[i];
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
                    mpSoundAudioMgr->startSound((u32)0x33);
                    mpSoundAudioMgr->startSound((u32)0x52);
                } else {
                    mpSoundAudioMgr->startSound((u32)0x30);
                    mpSoundAudioMgr->startSound((u32)0x51);
                }
            } else if (status.GetStandingPinCount() != mPinStatus.GetStandingPinCount()) {
                mpSoundAudioMgr->startSound((u32)0x36);
            } else if (!mHasPlayedGutterSfx) {
                mpSoundAudioMgr->startSound((u32)0x35);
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
                if (status.GetStandingPinCount() == 0) {
                    mShouldReturnToSeat = 1;
                } else {
                    mShouldReturnToSeat = 0;
                }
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
                mpCurrentNpc->npcState = NPC_STATE_WALK_BACK_TO_SEAT;
                mpCurrentNpc->stateFrameCounter = -1;
                mpCurrentNpc->triggerTransition = 0;
            } else {
                mpCurrentNpc->npcState = NPC_STATE_WALK_TO_BALL_RETURN;
                mpCurrentNpc->stateFrameCounter = -1;
                mpCurrentNpc->triggerTransition = 0;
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
extern "C" char lbl_80392C48[];
extern const f32 lbl_804C618C;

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

    sprintf(buf, lbl_80392C48 + 0x2C, mLaneIdx,
            mIsSecondThrow ? lbl_80392C48 + 0x43 : lbl_80392C48 + 0x47,
            names[mStateId], phy);
    int posX = 400;
    fn_801C38B8(buf, -1, (f32)posX, (f32)posY, lbl_804C618C, 1);
}

} // namespace Bowling
