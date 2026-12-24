#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGame.h>

#include <nw4r/math.h>

// Extern Functions
extern "C" void fn_801C48F4(RPBsbAreaHit* pObj, void* pAction);
extern "C" void fn_801C4900(RPBsbAreaHit* pObj, void* pAction);
extern "C" void fn_801BFD48(Unk803C17F8* pNode, u32 arg1, u32 arg2);
extern "C" s32 fn_801F8470();
extern "C" void fn_801F8750(void* pObj);
extern "C" void fn_801F9390(void* pMgr, int arg);
extern "C" void fn_801F9150(void* pMgr, void* pArg, int arg2);
extern "C" void fn_80206A10(void* pArg0, int arg1, u32 arg2);
extern "C" void fn_80206A30(void* pArg0, int arg1);
extern "C" void fn_80206AE8(void* pArg0);
extern "C" void fn_8025307C(RPBsbField* pField);
extern "C" void fn_80253DBC(RPBsbField* pField, int arg);
extern "C" void fn_80253470(RPBsbField* pField);
extern "C" void fn_80254AD0(nw4r::math::VEC3* pOut, RPBsbFieldData* pData);
extern "C" s32 fn_802571A0(void* pBound, void* pArg);
extern "C" void fn_802574C0(RPBsbAreaHitBound* pBound, void* pTarget);
extern "C" void fn_80257568(RPBsbAreaHitBound* pBound, void* pTarget);
extern "C" void fn_8025889C(void* pObj);
extern "C" void fn_8025F390(void* pObj, int arg);
extern "C" void fn_80268750(void* pObj);
extern "C" void fn_8026884C(void* pObj);
extern "C" void fn_8026C4DC(RPBsbAreaHitOwner* pOwner);
extern "C" void fn_80270FE0(RPBsbAreaHit* pObj, int arg);
extern "C" void fn_80270F58(RPBsbAreaHit* pObj, int arg);
extern "C" void fn_80271010(RPBsbAreaHit* pObj, int arg);
extern "C" void fn_80271170(RPBsbAreaHit* pObj, int arg);
extern "C" void fn_80271564(RPBsbAreaHit* pObj, f32 arg);
extern "C" void fn_8027169C(RPBsbAreaHit* pObj, void* pTarget);
extern "C" void fn_802717CC(RPBsbAreaHit* pObj, void* pTarget);
extern "C" void fn_802718C8(RPBsbAreaHit* pObj, f32 arg);
extern "C" void fn_802718EC(RPBsbAreaHit* pObj, void* pField);
extern "C" void fn_80271ADC(RPBsbAreaHit* pObj);
extern "C" void fn_80278AF4(void* pObj, int arg);
extern "C" s32 fn_80273E2C(void* pObj);
extern "C" void fn_802817A4(RPBsbAreaHit* pObj, s32 index)
    __attribute__((never_inline));
extern "C" void fn_80281A88(RPBsbAreaHit* pObj, nw4r::math::VEC3* pPos,
                            nw4r::math::VEC3* pUnk);
extern "C" void fn_80281DA0(RPBsbAreaHit* pObj, nw4r::math::VEC3* pPos,
                            u32 arg2);
extern "C" void fn_80281F7C(RPBsbAreaHit* pObj);

// Extern Data
extern s32 lbl_804BE598;
extern s32 lbl_804BE5F0;
extern f32 lbl_804BE624;
extern f32 lbl_804BE5F4;
extern f32 lbl_804BE5F8;
extern f32 lbl_804BE5FC;
extern f32 lbl_804BE600;
extern f32 lbl_804BE618;
extern f32 lbl_804BE61C;
extern f32 lbl_804BE620;
extern f32 lbl_804BE604;
extern f32 lbl_804BE608;
extern f32 lbl_804BF830;
extern f32 lbl_804BF838;
extern void* lbl_804BF740;

extern "C" void fn_802817A0() {}

extern "C" void fn_8028298C() {}

extern "C" void fn_80282A80() {}

//! @brief Returns the hit count of the object scaled by ten
extern "C" u16 fn_80282A00(RPBsbAreaHit* pObj) {
    return (u16)(pObj->mUnk270 * 10);
}

//! @brief Stops the field this hit belongs to
extern "C" void fn_80282A78(RPBsbAreaHit* pObj) {
    fn_8025307C(pObj->mpField);
}

//! @brief Stops the object at 0x11C
extern "C" void fn_80282A84(RPBsbAreaHit* pObj) {
    fn_8025889C(pObj->mpUnk11C);
}

//! @brief Points the action setter at the second table of the object
extern "C" void fn_80282990(RPBsbAreaHit* pObj) {
    fn_801C48F4(pObj, &pObj->mSubActions[0]);
}

//! @brief Converts the global integer to a float
extern "C" void fn_80281770() {
    lbl_804BF830 = (f32)lbl_804BE598;
}

//! @brief Resets the object's hit state
extern "C" void fn_80282894(RPBsbAreaHit* pObj) {
    pObj->mUnkFC = 0;
    pObj->mUnkF8 = 0.0f;
    pObj->mUnk261 = 0;
    pObj->mpUnk27C[0]->mUnk38 = 0;
    pObj->mpUnk27C[1]->mUnk38 = 0;
}

//! @brief Resets the object and flags it when it was idle
extern "C" void fn_802824D0(RPBsbAreaHit* pObj) {
    pObj->mUnkFC = 0;
    pObj->mUnkF8 = 0.0f;
    if (pObj->mUnk260 != 0) {
        return;
    }
    pObj->mUnk261 = 1;
    pObj->mpUnk27C[0]->mUnk38 = 1;
    pObj->mpUnk27C[1]->mUnk38 = 1;
}

//! @brief Updates the area hit object
extern "C" void fn_80282910(RPBsbAreaHit* pObj) {
    pObj->mpUnk204->start();
    pObj->mpField->VF_14();
}

//! @brief Initializes the area hit object
extern "C" void fn_80282954(RPBsbAreaHit* pObj) {
    fn_80281F7C(pObj);
    fn_801C48F4(pObj, &pObj->mActions[0]);
}

//! @brief Advances the timer and tells the hit checker about the remaining time
extern "C" void fn_802825F8(RPBsbAreaHit* pObj) {
    s32 count = ++pObj->mUnk254;
    pObj->mpUnk204->playBall(lbl_804BE5F0 - count);
    pObj->mUnk260 = 0;
}

//! @brief Updates the hit effects with the current speed
extern "C" void fn_802828BC(RPBsbAreaHit* pObj) {
    f32 speed = pObj->mUnkF0;
    fn_80271564(pObj, speed);
    pObj->mpUnk11C->unk30(pObj->mUnkF0);
    fn_801C48F4(pObj, &pObj->mSubActions[1]);
}

//! @brief Updates the hit effect and resets its region when it finished
extern "C" void fn_80282644(RPBsbAreaHit* pObj) {
    pObj->unk8C(pObj->mUnkF0);
    if (pObj->mpUnk11C->mUnk485 != 0) {
        fn_801C48F4(pObj, &pObj->mSubActions[3]);
    }
}

/**
 * @brief Destructor
 */
RPBsbGameRangeBoard::~RPBsbGameRangeBoard() {}

//! @brief Resets the hit state and releases the checker
extern "C" void fn_80282124(RPBsbAreaHit* pObj) {
    pObj->mUnkFC = 0;
    pObj->mUnkF8 = 0.0f;
    pObj->mpUnk204->finish();
    pObj->mUnk261 = 0;
    pObj->mpUnk27C[0]->mUnk38 = 0;
    pObj->mpUnk27C[1]->mUnk38 = 0;
}

//! @brief Releases the three hit checkers
extern "C" void fn_80282A10(RPBsbAreaHit* pObj) {
    ((RPBsbGame*)pObj)->RPBsbGame::VF_0x48();
    pObj->mpUnk204->VF_0x24();
    pObj->mpUnk208->VF_0x24();
    pObj->mpUnk20C->VF_0x24();
}

//! @brief Registers the hit region with the sports manager
extern "C" void fn_80282998(RPBsbAreaHit* pObj) {
    u8 local[0x30];
    void* pMgr = lbl_804BF740;

    fn_80206AE8(local);
    fn_80206A10(local, 0, pObj->mUnk270);
    fn_801F9150(pMgr, local, -1);
    fn_80206A30(local, -1);
}

//! @brief Connects the hit object to its target and updates it
extern "C" void fn_8028269C(RPBsbAreaHit* pObj) {
    RPBsbField* pField = pObj->mpField;
    pField->VF_14();
    RPBsbAreaHitOwner* pOwner = pObj->mpUnk12C[1];
    pOwner->mpField = pField;
    fn_8026C4DC(pOwner);
    fn_8026884C(pObj->mpUnk118);
    fn_802718EC(pObj, pField);
}

//! @brief Sets the speed, updates the effects and frees the hit regions
extern "C" void fn_80282B2C(RPBsbAreaHit* pObj, f32 arg) {
    pObj->mUnkF0 = arg;
    pObj->unk0C();
    for (int i = 0; i < 5; i++) {
        pObj->mpUnk27C[i]->unk1C();
    }
    fn_802718C8(pObj, arg);
    fn_801C4900(pObj, &pObj->mActions[5]);
}

//! @brief Releases the hit effects and the five hit regions
extern "C" void fn_80282A8C(RPBsbAreaHit* pObj) {
    ((RPBsbGame*)pObj)->RPBsbGame::VF_0x28();
    pObj->mpUnk11C->unk34();
    pObj->mpUnk120->unk34();
    fn_80268750(pObj->mpUnk118);
    pObj->mpField->VF_1C();
    for (int i = 0; i < 5; i++) {
        pObj->mpUnk27C[i]->unk20();
    }
}

//! @brief Initializes the hit checkers and clears the hit state
extern "C" void fn_80281F7C(RPBsbAreaHit* pObj) {
    fn_80271ADC(pObj);
    pObj->mpUnk20C->reset();
    fn_801BFD48(pObj->mpUnk20C, 0x3FFE, 0);
    fn_802717CC(pObj, pObj->mpUnk11C);
    fn_8027169C(pObj, pObj->mpUnk120);
    fn_80253DBC(pObj->mpField, 0);
    fn_8025F390(pObj->mpUnk120->mpUnk2A8, 1);
    RPBsbAreaHitBound* pBound = pObj->mpUnk100->mpBound;
    fn_80257568(pBound, pObj->mpUnk120);
    fn_802574C0(pBound, pObj->mpUnk11C);
    pObj->mUnk254 = 0;
    pObj->mUnk270 = 0;
    pObj->mUnk274 = 0;
    pObj->mUnk278 = 0.0f;
    pObj->mUnk264.z = 0.0f;
    pObj->mUnk264.y = 0.0f;
    pObj->mUnk264.x = 0.0f;
}

//! @brief Advances the hit timer and runs the hit sequence
extern "C" void fn_8028204C(RPBsbAreaHit* pObj) {
    pObj->unk8C(pObj->mUnkF0);
    f32 timer = pObj->mUnkF8 + pObj->mUnkF0;
    pObj->mUnkF8 = timer;
    switch (pObj->mUnkFC) {
    case 0:
        if (timer > lbl_804BE604) {
            fn_801F8750(lbl_804BF730->mpUnk70);
            fn_80270FE0(pObj, 5);
            pObj->mpUnk100->mpBound->mUnk5C = 0;
            pObj->mUnkF8 = 0.0f;
            pObj->mUnkFC++;
        }
        break;
    case 1:
        if (timer > lbl_804BE608) {
            fn_80271010(pObj, 1);
            fn_801C48F4(pObj, &pObj->mActions[5]);
        }
        break;
    }
}

//! @brief Updates the hit target and runs the collision response
extern "C" void fn_80282508(RPBsbAreaHit* pObj) {
    nw4r::math::VEC3 pos;
    RPBsbFieldData* pData;
    RPBsbField* pField = pObj->mpField;
    pData = pField->mpData;

    fn_80254AD0(&pos, pData);
    RPBsbAreaHitBound* pBound = pObj->mpUnk100->mpBound;
    pObj->unk8C(pObj->mUnkF0);
    if (pData->mUnkAC != 0) {
        if (pObj->mpUnk120->mUnk280 != 0) {
            pObj->mUnk260 = 0;
        } else {
            pObj->mUnk260 = 1;
        }
        fn_801C48F4(pObj, &pObj->mSubActions[4]);
    } else if (fn_802571A0(pBound, &pos) != 0) {
        fn_80253DBC(pField, 0);
        fn_80253470(pField);
        pObj->mUnkF8 = lbl_804BF838;
        fn_801C48F4(pObj, &pObj->mSubActions[5]);
    }
}

//! @brief Advances the hit timer and runs the second hit sequence
extern "C" void fn_80282180(RPBsbAreaHit* pObj) {
    RPBsbFieldData* pData = pObj->mpField->mpData;
    pObj->unk8C(pObj->mUnkF0);
    f32 timer = pObj->mUnkF8 + pObj->mUnkF0;
    pObj->mUnkF8 = timer;
    switch (pObj->mUnkFC) {
    case 0:
        if (fn_80273E2C(pObj->mpUnk104) == 0) {
            pObj->mUnkF8 = 0.0f;
            pObj->mUnkFC++;
        }
        break;
    case 1:
        if (timer > lbl_804BE600) {
            if (lbl_804BE5F0 - pObj->mUnk254 == 0) {
                fn_801C48F4(pObj, &pObj->mActions[4]);
            } else {
                fn_801C48F4(pObj, &pObj->mSubActions[1]);
            }
        }
        break;
    }
    nw4r::math::VEC3 pos;
    fn_80254AD0(&pos, pData);
    fn_80281A88(pObj, &pos, &pObj->mUnk264);
}

//! @brief Updates the hit region and plays the hit animations for its state
extern "C" void fn_80282274(RPBsbAreaHit* pObj) {
    if (pObj->mUnk260 != 0) {
        pObj->mUnk25C = 0;
    } else {
        fn_80281DA0(pObj, &pObj->mUnk264, pObj->mUnk258);
    }
    pObj->mpUnk204->setResult(lbl_804BE5F0 - pObj->mUnk254, pObj->mUnk25C);
    switch (pObj->mUnk25C) {
    case 3:
        fn_80270F58(pObj, 0x2C);
        fn_80270F58(pObj, 0x3D);
        fn_80271170(pObj, 0x62);
        break;
    case 2:
        fn_80270F58(pObj, 0x2D);
        fn_80270F58(pObj, 0x3C);
        fn_80271170(pObj, 0x61);
        break;
    case 1:
        fn_80270F58(pObj, 0x2E);
        fn_80270F58(pObj, 0x3B);
        fn_80271170(pObj, 0x60);
        break;
    case 0:
        fn_80270F58(pObj, 0x2B);
        fn_80270F58(pObj, 0x3E);
        break;
    }
    pObj->mUnkFC = 0;
}

//! @brief Updates the hit target position and advances the hit state
extern "C" void fn_80282398(RPBsbAreaHit* pObj) {
    RPBsbField* pField = pObj->mpField;
    RPBsbFieldData* pData = pField->mpData;
    RPBsbFieldData2* pData2 = pField->mpData2;

    pObj->unk8C(pObj->mUnkF0);
    f32 timer = pObj->mUnkF8 + pObj->mUnkF0;
    pObj->mUnkF8 = timer;
    switch (pObj->mUnkFC) {
    case 0: {
        nw4r::math::VEC3 pos;
        fn_80254AD0(&pos, pData);
        pObj->mUnk264.x = pos.x;
        pObj->mUnk264.y = pos.y;
        pObj->mUnk264.z = pos.z;
        if (pData->mUnkAA != 0) {
            switch (pData2->mUnk0C) {
            case 4:
                pObj->mUnkFC++;
                break;
            case 1:
            case 2:
            case 3:
            case 6:
            case 7:
                break;
            default:
                pObj->mUnkFC++;
                break;
            }
        }
        break;
    }
    case 1:
        break;
    }
    if (pObj->mUnkF8 > lbl_804BE5FC) {
        fn_801C48F4(pObj, &pObj->mSubActions[5]);
    }
    nw4r::math::VEC3 pos;
    fn_80254AD0(&pos, pData);
    fn_80281A88(pObj, &pos, &pObj->mUnk264);
}

extern "C" void fn_801BEB18(void* pMtx);
extern "C" void fn_801BEB00(void* pMtx, f32 rx, f32 ry, f32 rz);
extern f32 lbl_804BE60C;
extern f32 lbl_804BE610;
extern f32 lbl_804BE614;

//! @brief Sets the effect strength of one hit region, clamped to its range
static inline void SetRegionEffect(RPBsbAreaHitRegion* pRegion, f32 value) {
    f32 clamped = value;
    if (clamped > 90.0f) {
        clamped = 90.0f;
    } else if (clamped < 0.0f) {
        clamped = 0.0f;
    }
    pRegion->mpOwner->mpUnk2C->unk54(5, 0, 100.0f * (clamped / 90.0f));
}

//! @brief Copies a 3x4 matrix into a hit region
static inline void CopyRegionMatrix(RPBsbAreaHitRegion* pRegion,
                                    const f32* pMtx) {
    f32* pDst = (f32*)&pRegion->mMatrix;
    for (s32 i = 0; i < 12; i++) {
        pDst[i] = pMtx[i];
    }
}

//! @brief Rotates the hit matrices and updates the hit effects
extern "C" void fn_802817A4(RPBsbAreaHit* pObj, s32 index)
    __attribute__((never_inline)) {
    nw4r::math::_VEC3 spread = {-lbl_804BE624, 0.0f, lbl_804BE624};
    f32 angle = 0.017453292f * ((f32*)&spread)[index];

    nw4r::math::MTX34 mtx;
    fn_801BEB18(&mtx);
    fn_801BEB00(&mtx, 0.0f, -angle, 0.0f);

    pObj->mpUnk27C[2]->mUnk38 = 1;
    CopyRegionMatrix(pObj->mpUnk27C[2], (f32*)&mtx);
    pObj->mpUnk27C[3]->mUnk38 = 1;
    CopyRegionMatrix(pObj->mpUnk27C[3], (f32*)&mtx);
    pObj->mpUnk27C[4]->mUnk38 = 1;
    CopyRegionMatrix(pObj->mpUnk27C[4], (f32*)&mtx);

    SetRegionEffect(pObj->mpUnk27C[2], lbl_804BE60C);
    SetRegionEffect(pObj->mpUnk27C[3], lbl_804BE610);
    SetRegionEffect(pObj->mpUnk27C[4], lbl_804BE614);
}

// New Functions
extern nw4r::math::VEC3 lbl_8038D6F0;
extern "C" void fn_8025749C(nw4r::math::VEC3* pOut, void* pBound);
extern "C" void fn_801BF1CC(nw4r::math::VEC3* pOut, nw4r::math::VEC3* pA,
                            nw4r::math::VEC3* pB);

// TODO(fork): 97.61% registers: the spread copy's base register, the absolute
// value's destination and the 45-degree index load are allocated differently.
//! @brief Picks the hit reaction from the angle between the target and the object
extern "C" void fn_80281DA0(RPBsbAreaHit* pObj, nw4r::math::VEC3* pPos, u32 index) {
    nw4r::math::VEC3 bound;
    nw4r::math::VEC3 dir;
    nw4r::math::VEC3 spread = lbl_8038D6F0;
    f32 halfRange = lbl_804BE624;
    f32 center = 45.0f;
    spread.x = center - halfRange;
    spread.z = center + halfRange;
    f32 offset = ((f32*)&spread)[index];

    RPBsbFieldData* pData = pObj->mpField->mpData;

    fn_8025749C(&bound, pObj->mpUnk100->mpBound);
    fn_801BF1CC(&dir, pPos, &bound);

    dir.y = 0.0f;
    bool shortDir = dir.LenSq() <= 1.1920929e-07f;
    if (shortDir) {
        dir.y = 0.0f;
        dir.x = 1.0f;
        dir.z = 1.0f;
    }
    nw4r::math::VEC3Normalize(&dir, &dir);

    f32 x = dir.x;
    f32 z = dir.z;
    f32 angle = 1.40625f * nw4r::math::Atan2FIdx(z, x);
    f32 diff = nw4r::math::FAbs(angle - offset);

    f32 weight = 0.0f;
    if (pData->mUnkAD != 0) {
        f32 scale = 0.5f;
        if (diff < scale * lbl_804BE618) {
            pObj->mUnk25C = 3;
            weight = 10.0f;
        } else if (diff < scale * lbl_804BE61C) {
            pObj->mUnk25C = 2;
            weight = 6.0f;
        } else if (diff < scale * lbl_804BE620) {
            pObj->mUnk25C = 1;
            weight = 3.0f;
        } else {
            pObj->mUnk25C = 0;
            weight = 1.0f;
        }
    } else {
        pObj->mUnk25C = 0;
    }
    pObj->mUnk270 += (s32)weight;
    pObj->mUnk274 += (s32)diff;
}

// TODO(fork): 95.20% registers: the second state select is if-converted
// (neg/andc) where retail branches.
//! @brief Updates the hit reaction sequence
extern "C" void fn_80282704(RPBsbAreaHit* pObj) {
    s32 state;
    fn_801F9390(lbl_804BF740, -1);
    s32 flag = fn_801F8470();
    f32 speed = pObj->mUnkF0;
    fn_80271564(pObj, speed);
    pObj->mpUnk11C->unk30(speed);
    f32 timer = pObj->mUnkF8 + speed;
    pObj->mUnkF8 = timer;
    switch (pObj->mUnkFC) {
    case 0: {
        if (pObj->mUnk254 < 4) {
            state = 1;
        } else if (pObj->mUnk254 < 7) {
            state = 0;
            if (flag != 0) {
                state = 2;
            }
        } else {
            state = 2;
            if (flag != 0) {
                state = 0;
            }
        }
        if (pObj->mUnk258 == state) {
            fn_801C48F4(pObj, &pObj->mSubActions[2]);
        } else {
            pObj->mUnk258 = state;
            fn_802817A4(pObj, state);
            fn_80278AF4(pObj->mpUnk108, 7);
            fn_80270F58(pObj, 0x27);
            pObj->mUnkF8 = 0.0f;
            pObj->mUnkFC++;
        }
        break;
    }
    case 1:
        if (timer > lbl_804BE5F4) {
            fn_80278AF4(pObj->mpUnk108, 8);
            pObj->mUnkF8 = 0.0f;
            pObj->mUnkFC++;
        }
        break;
    case 2:
        if (timer > lbl_804BE5F8) {
            fn_801C48F4(pObj, &pObj->mSubActions[2]);
        }
        break;
    }
}

extern "C" void fn_801BF3E8(nw4r::math::VEC3* pOut, nw4r::math::VEC3* pA,
                            nw4r::math::VEC3* pB);
extern "C" void fn_801BF32C(nw4r::math::VEC3* pOut, nw4r::math::VEC3* pIn,
                            f32 scale);

// TODO(fork): 97.59% registers: the position loads use f0..f4 where retail
// uses f2/f4/f3/f1/f0, and the mtx2 block carries an extra float convert
// where retail loads the first matrix's stack slots directly.
//! @brief Builds the two hit matrices from the target positions
extern "C" void fn_80281A88(RPBsbAreaHit* pObj, nw4r::math::VEC3* pPos,
                            nw4r::math::VEC3* pUnk) {
    f32 center = 0.1f;

    nw4r::math::VEC3 bound;
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 unk;
    nw4r::math::VEC3 tmp;
    nw4r::math::VEC3 v;
    nw4r::math::VEC3 up;
    nw4r::math::VEC3 cross;
    nw4r::math::VEC3 proj;
    nw4r::math::VEC3 dir;

    fn_8025749C(&bound, pObj->mpUnk100->mpBound);

    f32 zero = 0.0f;
    f32 px = pPos->x;
    f32 pz = pPos->z;
    f32 ux = pUnk->x;
    f32 uz = pUnk->z;
    bound.y = center;
    pos.x = px;
    pos.z = pz;
    pos.y = zero;
    unk.x = ux;
    unk.z = uz;
    unk.y = zero;

    fn_801BF3E8(&proj, &pos, &unk);

    tmp = proj;
    fn_801BF1CC(&v, &tmp, &bound);
    v.y = 0.0f;

    f32 mag = nw4r::math::VEC3Len(&v);
    bool shortDir = v.LenSq() <= 1.1920929e-07f;
    if (shortDir) {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 1.0f;
    } else {
        nw4r::math::VEC3Normalize(&v, &v);
    }

    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    nw4r::math::VEC3Cross(&cross, &up, &v);

    f32 scale = mag / 1000.0f;

    nw4r::math::MTX34 mtx2;
    nw4r::math::MTX34 mtx;
    mtx._00 = cross.x;
    mtx._10 = cross.y;
    mtx._20 = cross.z;
    mtx._01 = up.x;
    mtx._11 = up.y;
    mtx._21 = up.z;
    fn_801BF32C(&dir, &v, scale);
    mtx._02 = dir.x;
    mtx._12 = dir.y;
    mtx._22 = dir.z;
    mtx._03 = bound.x;
    mtx._13 = bound.y;
    mtx._23 = bound.z;

    pObj->mUnk248.x = 1.0f;
    pObj->mUnk248.y = 1.0f;
    pObj->mUnk248.z = scale;
    CopyRegionMatrix(pObj->mpUnk27C[1], (f32*)&mtx);

    mtx2._00 = mtx._00;
    mtx2._01 = mtx._01;
    mtx2._10 = mtx._10;
    mtx2._11 = mtx._11;
    mtx2._20 = mtx._20;
    mtx2._21 = mtx._21;
    mtx2._02 = v.x;
    mtx2._12 = v.y;
    mtx2._22 = v.z;
    mtx2._03 = pos.x;
    mtx2._13 = center;
    mtx2._23 = pos.z;

    CopyRegionMatrix(pObj->mpUnk27C[0], (f32*)&mtx2);
}

// Extern Functions

// Extern Data

/**
 * @brief Constructor
 */
RPBsbGameRangeBoard::RPBsbGameRangeBoard()
    : mUnk1C4(0), mUnk1C8(0), mUnk1D0(0), mUnk1D4(0), mUnk1E0(-1), mUnk1E4(0.0f) {
    mState6.set(this, &RPBsbGameRangeBoard::VF_0x94, &RPBsbGameRangeBoard::VF_0x98);
    mState7.set(this, &RPBsbGameRangeBoard::VF_0x9C, &RPBsbGameRangeBoard::VF_0xA0);
    mState8.set(this, &RPBsbGameRangeBoard::VF_0xA4, &RPBsbGameRangeBoard::VF_0xA8);
    mState9.set(this, &RPBsbGameRangeBoard::VF_0xAC, &RPBsbGameRangeBoard::VF_0xB0);
}
