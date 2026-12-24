#include <Pack/RPSports/RPBoxScene/RPBoxGlovePriv.h>

//! Blends two values // fabricated
static inline f32 Lerp(f32 start, f32 end, f32 t) {
    return start * (1.0f - t) + end * t;
}

/**
 * @brief Destroys the object and frees it when requested
 */
extern "C" void* fn_802E87B4(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_802E8098() {}

//! Object the scene global's pointer at 0xAC points at (a pause/mode state)
struct Unk802E7F04State {
    s32 mUnk0;           // at 0x0
    char unk04[0x8 - 4]; // at 0x4
    f32 mUnk8;           // at 0x8
};

//! Scene object the global lbl_804BF958 points at
struct Unk802E7F04Scene {
    char unk00[0xAC];          // at 0x0
    Unk802E7F04State* mpUnkAC; // at 0xAC
};
extern "C" void fn_802E7CCC(Unk802E7F04Obj* pObj);

s8 lbl_804BE920[8] = {1, -1, 0, 0, 0, 0, 0, 0};

/**
 * @brief Blends the pose from the two hands' players
 */
// TODO(fork): 73.83% scheduling: the two-hand sum loop's int-to-float magic
// word stores are scheduled differently than retail
extern "C" void fn_802E7CCC(Unk802E7F04Obj* pObj) {
    f32 speed = 1.0f;
    f32 step = lbl_804BDC30;
    f32 power = 0.0f;
    f32 weight = 0.0f;

    for (int i = 0; i < 2; i++) {
        UnkBoxer* pPlayer = pObj->mHands[i].mpPlayer;

        weight += pPlayer->mpArm->mUnk38 * lbl_804BE920[i];
        power += pPlayer->mUnk3C4 * lbl_804BE920[i];
        speed *= pPlayer->mUnk118;
    }

    f32 rate = 0.1f * step;
    pObj->mUnk1C0 = Lerp(pObj->mUnk1C0, speed, rate);

    f32 blend = pObj->mBlend.x * pObj->mUnk94 * pObj->mUnk1C0;
    pObj->mCurrent.mUnk10 =
        Lerp(pObj->mCurrent.mUnk10, weight * pObj->mUnk90, blend);

    f32 length = PSVECMag(&pObj->mCurrent.mUnk00) / pObj->mUnkA0;
    if (length > 1.0f) {
        length = 1.0f;
    }

    f32 keep = pObj->mUnk1C0 * pObj->mUnk9C;
    f32 gain = Lerp(0.5f, 1.0f, length);
    pObj->mUnk1B0 =
        Lerp(pObj->mUnk1B0, pObj->mUnk98 * (gain * power), keep);

    f32 move = pObj->mBlend.y * (step * pObj->mUnk1B0);
    pObj->mCurrent.mUnk00.x = pObj->mUnk1A4.x * move + pObj->mCurrent.mUnk00.x;
    pObj->mCurrent.mUnk00.y = pObj->mUnk1A4.y * move + pObj->mCurrent.mUnk00.y;
    pObj->mCurrent.mUnk00.z = pObj->mUnk1A4.z * move + pObj->mCurrent.mUnk00.z;

    f32 mag = PSVECMag(&pObj->mCurrent.mUnk00);
    if (mag >= pObj->mUnkA0) {
        nw4r::math::VEC3* pPos = (nw4r::math::VEC3*)&pObj->mCurrent.mUnk00;
        nw4r::math::VEC3Scale(pPos, pPos, pObj->mUnkA0 / mag);
    }

    pObj->mCurrent.mUnk0C = Lerp(pObj->mCurrent.mUnk0C,
                                 pObj->mParam[0].mUnk0C, pObj->mBlend.z);
}

/**
 * @brief Advances the three blend values and updates the pose
 */
extern "C" void fn_802E809C(Unk802E7F04Obj* pObj) {
    pObj->mBlend.x += pObj->mBlendRate.x;
    if (pObj->mBlend.x >= 1.0f) {
        pObj->mBlend.x = 1.0f;
    }

    pObj->mBlend.y += pObj->mBlendRate.y;
    if (pObj->mBlend.y >= 1.0f) {
        pObj->mBlend.y = 1.0f;
    }

    pObj->mBlend.z += pObj->mBlendRate.z;
    if (pObj->mBlend.z >= 1.0f) {
        pObj->mBlend.z = 1.0f;
    }

    fn_802E7CCC(pObj);
}

/**
 * @brief Restarts the blend from one parameter set unless the game is paused
 */
extern "C" void fn_802E7F98(Unk802E7F04Obj* pObj) {
    if ((s32)((Unk802E7F04Scene*)lbl_804BF958)->mpUnkAC->mUnk8 != 0) {
        return;
    }

    pObj->mCurrent = pObj->mParam[2];
    pObj->mBlend.x = 0.0f;
    pObj->mBlend.y = 0.0f;
    pObj->mBlend.z = 0.0f;
    pObj->mFlags |= 8;
}

/**
 * @brief Restarts the blend from one parameter set unless the game is paused
 */
extern "C" void fn_802E8018(Unk802E7F04Obj* pObj) {
    if ((s32)((Unk802E7F04Scene*)lbl_804BF958)->mpUnkAC->mUnk8 != 0) {
        return;
    }

    pObj->mCurrent = pObj->mParam[1];
    pObj->mBlend.x = 0.0f;
    pObj->mBlend.y = 0.0f;
    pObj->mBlend.z = 0.0f;
    pObj->mFlags |= 8;
}

/**
 * @brief Restarts the blend from one parameter set unless the game is paused
 */
extern "C" void fn_802E82A4(Unk802E7F04Obj* pObj) {
    if ((s32)((Unk802E7F04Scene*)lbl_804BF958)->mpUnkAC->mUnk8 != 0) {
        return;
    }

    pObj->mCurrent = pObj->mParam[1];
    pObj->mBlend.x = 0.0f;
    pObj->mBlend.y = 0.0f;
    pObj->mBlend.z = 0.0f;
    pObj->mFlags |= 8;
}

/**
 * @brief Refreshes the object's transform when the game is paused
 */
extern "C" void fn_802E7F04(Unk802E7F04Obj* pObj, s8 index) {
    if ((s32)((Unk802E7F04Scene*)lbl_804BF958)->mpUnkAC->mUnk8 != 0) {
        return;
    }

    pObj->mBlend.x = 0.0f;
    pObj->mBlend.y = 0.0f;
    pObj->mBlend.z = 0.0f;
    pObj->mFlags |= 8;

    if (index != -1) {
        pObj->mHands[index].mActive = 1;
        pObj->mHands[1 - index].mActive = 0;
    } else {
        pObj->mHands[1].mActive = 0;
        pObj->mHands[0].mActive = 0;
    }

    pObj->mFlags |= 8;
}

/**
 * @brief Resets the motion state and both hands
 */
extern "C" void fn_802E8698(Unk802E7F04Obj* pObj) {
    pObj->mUnk1C8 = 0;
    pObj->mFlags = 0;

    for (int i = 0; i < 2; i++) {
        pObj->mHands[i].mpPlayer = static_cast<UnkBoxScene*>(lbl_804BF958)
                                       ->mpMgr->mpPlayers[(u8)i];
        PSMTXIdentity(pObj->mHands[i].mMtx);
        pObj->mHands[i].mCamState = pObj->mUnk124[0];
        pObj->mHands[i].mActive = 0;
    }

    pObj->mUnk1B0 = 0.0f;
    pObj->mUnk1A4 = RPUtlDohMath::AXIS_ZP;
    pObj->mBlend.x = 0.0f;
    pObj->mBlend.y = 0.0f;
    pObj->mBlend.z = 0.0f;
    pObj->mUnk1C0 = 1.0f;
    pObj->mCurrent = pObj->mParam[0];
}

//! Four-word block copied by fn_802E7B94
/**
 * @brief Copies the active camera state into the glove
 */
extern "C" void fn_802E7B94(Unk802E7F04Obj* pObj) {
    Unk802E7F04State* pState = ((Unk802E7F04Scene*)lbl_804BF958)->mpUnkAC;

    if ((s32)pState->mUnk8 != 0) {
        return;
    }

    switch (pState->mUnk0) {
    case 2:
        pObj->mHands[0].mCamState = pObj->mUnk124[0];
        pObj->mHands[1].mCamState = pObj->mUnk154[0];
        break;
    case 3:
        pObj->mHands[0].mCamState = pObj->mUnk124[1];
        pObj->mHands[1].mCamState = pObj->mUnk154[1];
        break;
    case 4:
        pObj->mHands[0].mCamState = pObj->mUnk124[2];
        pObj->mHands[1].mCamState = pObj->mUnk154[2];
        break;
    }

    f32 zero = 0.0f;
    u32 flags = pObj->mFlags;

    pObj->mBlend.x = 0.0f;
    pObj->mBlend.y = 0.0f;
    pObj->mBlend.z = 0.0f;
    pObj->mFlags = flags | 8;
}

//! Frame count of the scene's state // fabricated
static inline s32 GetSceneFrame() {
    return ((Unk802E7F04Scene*)lbl_804BF958)->mpUnkAC->mUnk8;
}

/**
 * @brief Blends from the first parameter set to the second over time
 */

extern "C" void fn_802E810C(Unk802E7F04Obj* pObj) {
    s32 frame = GetSceneFrame();

    if (frame < pObj->mStartFrame) {
        (void)RangeRatio(frame, 0.0f, pObj->mStartFrame);
    } else if (frame <= pObj->mStartFrame + pObj->mBlendFrames) {
        f32 ratio = RangeRatio(frame, pObj->mStartFrame,
                               pObj->mStartFrame + pObj->mBlendFrames);

        if (frame == pObj->mStartFrame) {
            pObj->mFlags |= 4;
        }
        if (ratio >= 0.9f) {
            pObj->mFlags |= 2;
        }

        pObj->mCurrent.mUnk0C = Lerp(pObj->mParam[1].mUnk0C,
                                     pObj->mParam[0].mUnk0C, ratio);
        pObj->mBlend.x = ratio * ratio;
    } else {
        pObj->mFlags |= 1;
    }

    fn_802E7CCC(pObj);
}

//! One of the two training mitts
struct UnkBoxMitt {
    nw4r::math::MTX34 mMtx; // at 0x0
    u8 unk30[0x34 - 0x30];  // at 0x30
    Vec mPos;               // at 0x34
    f32 mAngle;             // at 0x40
    u8 mFlag;               // at 0x44
    u8 unk45[0x48 - 0x45];  // at 0x45
};

//! Placement of the pair of mitts
struct UnkBoxMittState {
    Vec mPos;     // at 0x0
    f32 mUnkC;    // at 0xC
    f32 mAngle;   // at 0x10
    f32 mTurn[2]; // at 0x14
};

//! Position and turn the mitts move to
struct UnkBoxMittAim {
    Vec mPos;   // at 0x0
    f32 mAngle; // at 0xC
};

//! The training mitts
struct UnkBoxMitts {
    UnkBoxMitt mMitts[2];          // at 0x0
    f32 mUnk90[8];                 // at 0x90
    UnkBoxMittState mStart;        // at 0xB0
    UnkBoxMittState mMiddle;       // at 0xCC
    UnkBoxMittState mNext;         // at 0xE8
    UnkBoxMittAim mAim0;           // at 0x104
    UnkBoxMittAim mAim1;           // at 0x114
    UnkBoxMittAim mAim2;           // at 0x124
    UnkBoxMittAim mAim3;           // at 0x134
    UnkBoxMittAim mAim4;           // at 0x144
    UnkBoxMittAim mAim5;           // at 0x154
    UnkBoxMittAim mAim6;           // at 0x164
    UnkBoxMittAim mAim7;           // at 0x174
    u16 mUnk184;                   // at 0x184
    u16 mUnk186;                   // at 0x186
    UnkBoxMittState mCurrent;      // at 0x188
    nw4r::math::VEC3 mUnk1A4;      // at 0x1A4
    u8 unk1B0[0x1B4 - 0x1B0];      // at 0x1B0
    Vec mUnk1B4;                   // at 0x1B4
    u8 unk1C0[0x1C4 - 0x1C0];      // at 0x1C0
    u32 mCount;                    // at 0x1C4
    u32 mPrevCount;                // at 0x1C8
    const void* mpVtable;          // at 0x1CC
};

/**
 * @brief Builds the matrices of the training mitts
 */
extern "C" void fn_802E8324(UnkBoxMitts* pMitts) {
    UnkBoxMode* pMode = static_cast<UnkBoxScene*>(lbl_804BF958)->mpMode;

    switch (pMode->mUnk00) {
    case 0:
    case 1:
    case 7: {
        bool update = true;

        if (pMode->mUnk04 == 9) {
            if (pMitts->mMitts[0].mFlag != 0 || pMitts->mMitts[1].mFlag != 0) {
                for (s32 i = 0; i < 2; i++) {
                    nw4r::math::MTX34 rot;
                    nw4r::math::MTX34 trans;
                    f32 sign = i == 0 ? -1.0f : 1.0f;

                    if (pMitts->mMitts[i].mFlag != 0) {
                        PSMTXRotRad(rot, 'y',
                                    NW4R_MATH_DEG_TO_RAD(
                                        180.0f * pMitts->mAim0.mAngle +
                                        (i == 1 ? 180.0f : 0.0f)));
                        PSMTXTrans(trans, pMitts->mAim0.mPos.x, pMitts->mAim0.mPos.y,
                                   sign * pMitts->mAim0.mPos.z);
                    } else {
                        PSMTXRotRad(rot, 'y',
                                    NW4R_MATH_DEG_TO_RAD(
                                        180.0f * -pMitts->mAim1.mAngle +
                                        180.0f * (i == 0 ? 0.0f : 1.0f)));
                        PSMTXTrans(trans, pMitts->mAim1.mPos.x * sign,
                                   pMitts->mAim1.mPos.y, pMitts->mAim1.mPos.z * sign);
                    }

                    PSMTXConcat(trans, rot, pMitts->mMitts[i].mMtx);
                }

                update = false;
            } else {
                update = true;
                pMitts->mCurrent = pMitts->mNext;
                pMitts->mUnk1B4.x = 0.0f;
                pMitts->mUnk1B4.y = 0.0f;
                pMitts->mUnk1B4.z = 0.0f;
            }
        }

        if (update) {
            nw4r::math::MTX34 baseRot;
            PSMTXRotRad(baseRot, 'y',
                        NW4R_MATH_DEG_TO_RAD(180.0f * pMitts->mCurrent.mAngle));
            PSMTXMultVec(baseRot, RPUtlDohMath::AXIS_ZP, pMitts->mUnk1A4);

            for (s32 i = 0; i < 2; i++) {
                nw4r::math::MTX34 local;
                PSMTXTrans(pMitts->mMitts[i].mMtx, 0.0f, 0.0f,
                           lbl_804BE920[i] * pMitts->mCurrent.mUnkC);
                PSMTXRotRad(local, 'y',
                            NW4R_MATH_DEG_TO_RAD(180.0f *
                                                 pMitts->mCurrent.mTurn[i]));
                nw4r::math::MTX34Mult(&pMitts->mMitts[i].mMtx, &pMitts->mMitts[i].mMtx, &local);
                nw4r::math::MTX34Mult(&pMitts->mMitts[i].mMtx, &baseRot, &pMitts->mMitts[i].mMtx);
                PSMTXTrans(local, pMitts->mCurrent.mPos.x,
                           pMitts->mCurrent.mPos.y, pMitts->mCurrent.mPos.z);
                nw4r::math::MTX34Mult(&pMitts->mMitts[i].mMtx, &local, &pMitts->mMitts[i].mMtx);
            }
        }
        break;
    }
    case 2:
    case 3:
    case 4:
        for (s32 i = 0; i < 2; i++) {
            nw4r::math::MTX34 rot;
            nw4r::math::MTX34 trans;
            PSMTXRotRad(rot, 'y',
                        NW4R_MATH_DEG_TO_RAD(180.0f * pMitts->mMitts[i].mAngle));
            PSMTXTrans(trans, pMitts->mMitts[i].mPos.x,
                       pMitts->mMitts[i].mPos.y, pMitts->mMitts[i].mPos.z);
            PSMTXConcat(trans, rot, pMitts->mMitts[i].mMtx);
        }
        break;
    }

    pMitts->mPrevCount = pMitts->mCount;
    pMitts->mCount = 0;
}

extern u32 lbl_803C9330[];

/**
 * @brief Constructs the training mitts
 */
extern "C" UnkBoxMitts* fn_802E87F4(UnkBoxMitts* pMitts) {
    Vec zero0 = {0.0f, 0.0f, 0.0f};
    Vec zero1 = {0.0f, 0.0f, 0.0f};

    pMitts->mpVtable = lbl_803C9330;
    pMitts->mUnk90[0] = -0.5f;
    pMitts->mUnk90[1] = 0.005f;
    pMitts->mUnk90[2] = -0.1f;
    pMitts->mUnk90[3] = 0.1f;
    pMitts->mUnk90[4] = 16.0f;
    pMitts->mUnk90[5] = 0.01f;
    pMitts->mUnk90[6] = 0.01f;
    pMitts->mUnk90[7] = 0.01f;

    UnkBoxMittState start = {{0.0f, 0.0f, 0.0f}, 10.0f, 0.0f, {1.0f, 0.0f}};
    start.mPos = zero0;
    pMitts->mStart = start;

    UnkBoxMittState middle = {{0.0f, 0.0f, 0.0f}, 32.0f, -0.25f, {1.0f, 0.0f}};
    middle.mPos = zero1;
    pMitts->mMiddle = middle;

    UnkBoxMittState next = {{0.0f, 0.0f, 0.0f}, 10.0f, -0.5f, {0.6f, 0.4f}};
    Vec nextPos = {0.0f, 0.0f, -6.0f};
    next.mPos = nextPos;
    pMitts->mNext = next;

    UnkBoxMittAim aim0 = {{0.0f, 0.0f, -4.0f}, 0.0f};
    pMitts->mAim0 = aim0;

    UnkBoxMittAim aim1 = {{19.0f, 0.0f, -19.0f}, -0.9f};
    pMitts->mAim1 = aim1;

    UnkBoxMittAim aim2 = {{75.0f, 4.0f, -45.0f}, 1.0f};
    pMitts->mAim2 = aim2;

    UnkBoxMittAim aim5 = {{75.0f, 4.0f, -65.0f}, 0.0f};
    pMitts->mAim5 = aim5;

    UnkBoxMittAim aim3 = {{-85.0f, 0.0f, -30.0f}, 1.0f};
    pMitts->mAim3 = aim3;

    UnkBoxMittAim aim6 = {{-85.0f, 0.0f, -70.0f}, 0.0f};
    pMitts->mAim6 = aim6;

    UnkBoxMittAim aim4 = {{0.0f, 0.0f, 0.0f}, 1.0f};
    pMitts->mAim4 = aim4;

    UnkBoxMittAim aim7 = {{-16.0f, 0.0f, -45.0f}, 0.13f};
    pMitts->mAim7 = aim7;

    pMitts->mUnk184 = 250;
    pMitts->mUnk186 = 60;

    return pMitts;
}
