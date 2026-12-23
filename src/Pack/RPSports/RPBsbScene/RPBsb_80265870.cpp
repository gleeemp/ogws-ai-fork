#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80265870.h>

// Extern Data
//! @brief Frame delta of fn_80265870
extern f32 lbl_804C36E0;

//! @brief Zero of fn_80265870 and initial output of fn_80265C10
extern f32 lbl_804C36E4;

extern f32 lbl_804C36E8;
extern f32 lbl_804C36EC;

//! @brief Magnitude the distances of fn_8026592C are divided by
extern f32 lbl_804BE200;

extern f32 lbl_804BE1F4;
extern f32 lbl_804BE1F8;
extern f32 lbl_804BE1FC;

//! @brief Lower bound of the field sum fn_80267338 tests
extern f32 lbl_804BE208;

//! @brief Upper bound of the field sum fn_80267338 tests
extern f32 lbl_804BE204;

//! @brief Number of counters SumRow sums per row
extern s32 lbl_804BE1EC;

//! @brief Out count at which a half-inning ends
extern s32 lbl_804BE1E4;

//! @brief Run difference that decides a close game
extern s32 lbl_804BE1F0;

//! @brief Set while the field blows
extern "C" u8 lbl_804BF7E1;

//! @brief Set while the pitcher is in the box
s8 lbl_804BF7E0;

// Extern Functions
extern "C" void fn_801BF1CC(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pA,
                            const nw4r::math::VEC3* pB);
extern "C" void fn_801C48F4(Unk80265870Obj* pObj, void* pState);
extern "C" void fn_80253060(nw4r::math::VEC3* pOut, RPBsbFieldData* pData);
extern "C" void fn_802539B8(RPBsbField* pDst, RPBsbField* pSrc);
extern "C" void fn_80254AD0(nw4r::math::VEC3* pOut, const void* pMtx);
extern "C" bool fn_80256FD4(Unk80265870Box* pBox,
                            const nw4r::math::VEC3* pVec);
extern "C" int fn_80257164(Unk80265870Box* pBox, const nw4r::math::VEC3* pVec);
extern "C" int fn_802571A0(Unk80265870Box* pBox, const nw4r::math::VEC3* pVec);
extern "C" bool fn_802571DC(Unk80265870Box* pBox,
                            const nw4r::math::VEC3* pVec);
extern "C" void fn_80257470(nw4r::math::VEC3* pOut, Unk80265870Box* pBox,
                            s32 index);
extern "C" bool fn_8025E2F8(Unk80265870Player* pPlayer);
extern "C" int fn_8026299C(Unk80265870Model* pModel);
extern "C" int fn_802629CC(Unk80265870Model* pModel);
extern "C" Unk80265870Model* fn_802640B0(Unk80265870Models* pModels,
                                         s32 value);
extern "C" int fn_80264E78(Unk80265870Models* pModels, s32 index);
extern "C" int fn_80265074(Unk80265870Models* pModels, s32* pOut);
extern "C" void fn_80265870(Unk80265870Obj* pObj);
extern "C" f32 fn_8026592C(Unk80265870Obj* pObj, Unk80265870Model* pModel,
                           f32* pOutA, f32* pOutB, f32* pOutC);
extern "C" int fn_80265B48(Unk80265870Obj* pObj, Unk80265870Context* pContext,
                           int flag) DECOMP_DONT_INLINE;
extern "C" int fn_80265C10(Unk80265870Obj* pObj);
extern "C" int fn_80265DD8(Unk80265870Obj* pObj, s32 state);
extern "C" void fn_80265FF4(Unk80265870Obj* pObj);
extern "C" int fn_802685B0(Unk80265870Obj* pObj, RPBsbField* pField);
extern "C" void fn_80268660(Unk80265870Obj* pObj, int arg1, int arg2,
                            int arg3);
extern "C" int fn_80271178(Unk80265870Judge* pJudge, RPBsbField* pField,
                           int flag);

/**
 * @brief Sums the counters of one row of the score table
 *
 * @param pScore Score table
 * @param row Row index
 * @return Sum of the row
 */
static inline s32 SumRow(const Unk80265870Score* pScore, s32 row) {
    s32 sum = 0;
    for (s32 i = 1; i <= lbl_804BE1EC; i++) {
        sum += pScore->mRows[row][i - 1];
    }
    return sum;
}

/**
 * @brief Flags the side that leads on the score table
 */
extern "C" void fn_80267584(Unk80265870Obj* pObj) {
    if (SumRow(pObj->mpScore, 0) > SumRow(pObj->mpScore, 1)) {
        pObj->mFlags |= 0x800000;
    } else if (SumRow(pObj->mpScore, 0) < SumRow(pObj->mpScore, 1)) {
        pObj->mFlags |= 0x1000000;
    } else {
        pObj->mFlags |= 0x2000000;
    }
}

/**
 * @brief Adds to one of the two words the object keeps at 0x178
 */
extern "C" void fn_8026756C(Unk80265870Obj* pObj, s32 index, u32 value) {
    pObj->mUnk178[index] += value;
}

/**
 * @brief Reads one of the two words the object keeps at 0x178
 */
extern "C" u32 fn_8026755C(Unk80265870Obj* pObj, s32 index) {
    return pObj->mUnk178[index];
}

/**
 * @brief Switches the object to its first state
 */
extern "C" void fn_80267554(Unk80265870Obj* pObj) {
    fn_801C48F4(pObj, &pObj->mStates[0]);
}

extern "C" void fn_80267550() {}

extern "C" void fn_8026754C() {}

extern "C" void fn_80267548() {}

/**
 * @brief Marks a model and switches the object to its third state once the game
 *        has started
 */
extern "C" void fn_802674E4(Unk80265870Obj* pObj) {
    Unk80265870Context* pContext = pObj->mpContext;
    Unk80265870Game* pGame = pContext->mpGame;
    Unk80265870Models* pModels = pContext->mpModels;

    if (pGame->mUnk485 != 0) {
        if (pModels != NULL) {
            Unk80265870Model* pModel = fn_802640B0(pModels, 2);
            pModel->mUnk3FE = 1;
        }
        fn_801C48F4(pObj, &pObj->mStates[2]);
    }
}

extern "C" void fn_802674E0() {}

/**
 * @brief Copies the field when it blows and flags the judge's box when the
 *        pitcher or the swing is inside it
 */
extern "C" void fn_80267338(Unk80265870Obj* pObj) {
    Unk80265870Context* pContext = pObj->mpContext;
    RPBsbField* pField = pContext->mpField;
    Unk80265870Player* pPlayer = pContext->mpPlayer;

    if (fn_802685B0(pObj, pField) != 0) {
        pObj->mUnk170 = 1;
        lbl_804BF7E0 = 1;
    } else {
        lbl_804BF7E0 = 0;
    }

    nw4r::math::VEC3 vec;
    fn_80254AD0(&vec, pField->mpData);

    f32 sum = vec.x + vec.z;
    bool flag = false;
    if (sum < lbl_804BE204 && sum > lbl_804BE208) {
        flag = true;
    }
    if (flag && fn_8025E2F8(pPlayer) != 0) {
        pObj->mUnk171 = 1;
    }

    if (pField->mpData->mUnkAD != 0) {
        fn_802539B8(pObj->mpUnk184, pField);
        fn_801C48F4(pObj, &pObj->mStates[3]);
        return;
    }

    if (fn_80265B48(pObj, pContext, 1) != 0) {
        pObj->mFlags |= 0x10000;
        if (pPlayer->mUnk280 != 0) {
            fn_80268660(pObj, 1, 0, 0);
        } else if (pObj->mUnk170 != 0) {
            fn_80268660(pObj, 1, 0, 0);
        } else if (pObj->mUnk171 != 0) {
            fn_80268660(pObj, 1, 0, 0);
        } else {
            fn_80268660(pObj, 0, 0, 0);
        }
        fn_801C48F4(pObj, &pObj->mStates[5]);
    }
}

extern "C" void fn_80267334() {}

/**
 * @brief Advances the ball state machine of one frame
 */
extern "C" void fn_802671D0(Unk80265870Obj* pObj) {
    RPBsbField* pField = pObj->mpContext->mpField;

    fn_80265870(pObj);

    Unk80265870Models* pModels = pObj->mpContext->mpModels;

    if (pObj->mUnk174 == 0 &&
        (pField->mUnk0E != 0 ||
         (pModels != NULL && fn_80265074(pModels, NULL) != 0))) {
        if (fn_80271178(pObj->mpJudge, pField, 1) != 0) {
            pObj->mUnk174 = 2;
        } else {
            pObj->mUnk174 = 1;
        }
    }

    fn_80265FF4(pObj);

    u32 flags = pObj->mFlags;
    if (flags & 0x200000) {
        fn_801C48F4(pObj, &pObj->mStates[4]);
        return;
    }
    if (flags & 0x800) {
        fn_801C48F4(pObj, &pObj->mStates[5]);
        return;
    }
    if (fn_80265DD8(pObj, pObj->mUnk174) != 0) {
        pObj->mFlags |= 4;
        bool flag;
        if (pObj->mpScore->mUnk04 == 2 && pObj->mUnk172 != 0) {
            flag = true;
        } else {
            flag = false;
        }
        if (flag) {
            pObj->mFlags |= 0x20;
        }
        fn_801C48F4(pObj, &pObj->mStates[5]);
        return;
    }
    if (fn_80265C10(pObj) != 0) {
        fn_801C48F4(pObj, &pObj->mStates[5]);
    }
}

extern "C" void fn_802671CC() {}

/**
 * @brief Sets or clears the flags of the ball state
 */
extern "C" void fn_802670C0(Unk80265870Obj* pObj) {
    Unk80265870Context* pContext = pObj->mpContext;
    RPBsbField* pField = pContext->mpField;
    Unk80265870Models* pModels = pContext->mpModels;

    if (pField->mpData->mUnkAA != 0) {
        switch (pField->mpData2->mUnk0C) {
        case 10:
            pObj->mFlags |= 0x1000;
            fn_801C48F4(pObj, &pObj->mStates[5]);
            break;
        case 11:
            break;
        default:
            if ((pObj->mFlags & 0x2000) || (pObj->mFlags & 0x4000)) {
                pObj->mFlags |= 0x400;
            } else {
                pObj->mFlags |= 0x800;
            }
            fn_801C48F4(pObj, &pObj->mStates[5]);
            break;
        }
    } else if (pModels != NULL && fn_80265074(pModels, NULL) != 0) {
        if ((pObj->mFlags & 0x2000) || (pObj->mFlags & 0x4000)) {
            pObj->mFlags |= 0x400;
        } else {
            pObj->mFlags |= 0x800;
        }
        fn_801C48F4(pObj, &pObj->mStates[5]);
    }
}

extern "C" void fn_802670BC() {}

/**
 * @brief Ends the game when the score, the inning and the outs decide it
 */
static inline bool IsGameDecided(Unk80265870Score* pScore) {
    s32 diffA = SumRow(pScore, 0) - SumRow(pScore, 1);
    s32 diffB = SumRow(pScore, 1) - SumRow(pScore, 0);

    if (pScore->mRows[1][9] < lbl_804BE1EC && pScore->mUnk64 == 1) {
        if (diffA >= lbl_804BE1F0) {
            return lbl_804BE1E4 == pScore->mUnk0C;
        }
        if (diffB >= lbl_804BE1F0) {
            return true;
        }
    }
    return false;
}

/**
 * @brief Ends the game when the score, the inning and the outs decide it
 */
// TODO(fork): 96.11% registers: the calls and logic match; what is left is
// register allocation in the inlined SumRow loops and the shape of the decided
// boolean.
extern "C" void fn_8026614C(Unk80265870Obj* pObj) {
    if (pObj->mFlags & 0x4) {
        fn_80268660(pObj, 1, 1, 0);
    }
    if (pObj->mFlags & 0x20) {
        fn_80268660(pObj, 0, 0, 1);
    }
    if (pObj->mFlags & 0x8) {
        fn_80268660(pObj, 0, 0, 1);
    }

    Unk80265870Score* pScore = pObj->mpScore;

    s32 diff = SumRow(pScore, 1) - SumRow(pScore, 0);
    bool decided;
    if (pScore->mUnk64 == 1) {
        if (lbl_804BE1E4 == pScore->mUnk0C && pScore->mRows[1][9] >= lbl_804BE1EC) {
            decided = true;
        } else {
            decided = IsGameDecided(pScore);
        }
    } else {
        decided = lbl_804BE1E4 == pScore->mUnk0C &&
                  pScore->mRows[1][9] >= lbl_804BE1EC && diff > 0;
    }

    if (decided) {
        pObj->mFlags |= 0x20000;
        if (IsGameDecided(pScore)) {
            pObj->mFlags |= 0x40000;
        }
        if (pScore->mUnk64 == 0) {
            pObj->mFlags |= 0x100000;
        }
    }

    fn_801C48F4(pObj, &pObj->mStates[0]);
}

/**
 * @brief Sets the flags of the state the field's game state selects
 */
extern "C" void fn_80265FF4(Unk80265870Obj* pObj) {
    RPBsbFieldData* pData;
    RPBsbField* pField = pObj->mpContext->mpField;
    nw4r::math::VEC3 vec;

    pData = pField->mpData;

    fn_80254AD0(&vec, pData);

    s32 result = fn_80271178(pObj->mpJudge, pField, 1);

    if (pData->mUnkAA == 0) {
        return;
    }

    if (result != 0) {
        pObj->mFlags |= 0x8000;
    }

    switch (pField->mpData2->mUnk0C) {
    case 11:
        pObj->mFlags |= 0x200000;
        break;
    case 8:
        if (vec.y > 36.0f) {
            pObj->mFlags |= 0x800;
            break;
        }
        if (!(pObj->mFlags & 0x2000)) {
            pObj->mFlags |= 0x4000;
        }
        break;
    case 5:
        if (!(pObj->mFlags & 0x2000) && result == 0) {
            pObj->mFlags |= 0x4000;
        }
        break;
    case 9:
    case 10:
        break;
    case 12:
        pObj->mFlags |= 0x400000;
        break;
    default:
        if (!(pObj->mFlags & 0x2000) && result == 0) {
            pObj->mFlags |= 0x4000;
        }
        pObj->mFlags |= 0x2000;
        break;
    }
}

/**
 * @brief Judges the position of the field against the judge's boxes
 *
 * @param pObj Object
 * @param state Ball state of the object (1 or 2)
 * @return Whether the field or a model of the object is hit
 */
// TODO(fork): 98% registers: the logic, the calls and the instruction count
// match; only the callee-saved GPRs of state/pField/flag are cycled.
extern "C" int fn_80265DD8(Unk80265870Obj* pObj, s32 state) {
    Unk80265870Context* pContext = pObj->mpContext;
    RPBsbField* pField = pContext->mpField;
    RPBsbFieldData* pData = pField->mpData;

    bool flag = false;
    nw4r::math::VEC3 dir;
    fn_80253060(&dir, pData);
    Unk80265870Box* pBox = pObj->mpJudge->mpBoxes->mpBox;
    Unk80265870Models* pModels = pContext->mpModels;
    f32 mag = PSVECMag((const Vec*)&dir);

    if (dir.x > 0.0f && dir.z > 0.0f && mag > lbl_804C36E0) {
        flag = true;
    }

    int judge = fn_80271178(pObj->mpJudge, pField, 1);
    bool notStateOne = state != 1;

    bool hit = false;
    nw4r::math::VEC3 pos;
    fn_80254AD0(&pos, pData);

    nw4r::math::VEC3 scaled;
    scaled.x = pos.x;
    scaled.y = pos.y;
    scaled.z = pos.z;
    scaled.x += pObj->mUnk160.x;
    scaled.y += pObj->mUnk160.y;
    scaled.z += pObj->mUnk160.z;
    scaled.x *= lbl_804C36E8;
    scaled.y *= lbl_804C36E8;
    scaled.z *= lbl_804C36E8;

    if (pObj->mFlags & 0x2000) {
        if (fn_802571DC(pBox, &pos) != 0) {
            flag = false;
        }
        if (judge != 0 && fn_80256FD4(pBox, &pos) == 0) {
            flag = false;
        }
        if (!flag && judge != 0 && notStateOne) {
            if (pObj->mFlags & 0x4000) {
                if (fn_80256FD4(pBox, &scaled) != 0) {
                    hit = true;
                }
            } else {
                hit = true;
            }
        }
        if (pModels != NULL && fn_80265074(pModels, NULL) != 0 &&
            notStateOne && !(pObj->mFlags & 0x4000)) {
            hit = true;
        }
    } else if (pData->mUnkAA != 0 && (pObj->mFlags & 0x8000) &&
               !(pObj->mFlags & 0x4000)) {
        hit = true;
    }

    if (fn_80265B48(pObj, pContext, 0) != 0) {
        hit = true;
    }
    return hit;
}

/**
 * @brief Judges the swing of the object's model against the field
 *
 * @return Whether a model of the object was hit
 */
extern "C" int fn_80265C10(Unk80265870Obj* pObj) {
    Unk80265870Models* pModels = pObj->mpContext->mpModels;
    RPBsbField* pField = pObj->mpContext->mpField;
    s32 id;

    if (pModels != NULL && fn_80265074(pModels, &id) != 0) {
        Unk80265870Model* pModel = fn_802640B0(pModels, id);
        f32 out0 = lbl_804C36E4;
        f32 out1 = lbl_804C36E4;
        f32 out2 = lbl_804C36E4;
        f32 value = fn_8026592C(pObj, pModel, &out0, &out1, &out2);
        u32 flags = pObj->mFlags;

        if ((flags & 0x2000) || (flags & 0x4000)) {
            pModel->mUnk3F4 = 30;
            if (fn_80264E78(pModels, id) != 0) {
                if (pField->mUnk0E != 0) {
                    pObj->mFlags |= 0x80;
                } else if (value + out0 > lbl_804BE1F4) {
                    pObj->mFlags |= 0x80;
                } else {
                    pObj->mFlags |= 0x20;
                    pModel->mUnk3F4 = 10;
                    pModel->mUnk408 = 1;
                }
            } else if (value + out1 > lbl_804BE1FC) {
                pObj->mFlags |= 0x200;
            } else if (value + out1 > lbl_804BE1F8) {
                pObj->mFlags |= 0x100;
            } else {
                pObj->mFlags |= 0x80;
            }
            if (lbl_804BF7E1 != 0) {
                pModel->mUnk408 = 1;
            }
        } else {
            pModel->mUnk3F4 = 10;
            pObj->mFlags |= 0x20;
        }
        return 1;
    }
    return 0;
}

/**
 * @brief Tests whether the field or the object's model is inside one of the
 *        judge's boxes
 */
extern "C" int fn_80265B48(Unk80265870Obj* pObj, Unk80265870Context* pContext,
                           int flag) {
    RPBsbField* pField = pContext->mpField;
    Unk80265870Box* pBox = pObj->mpJudge->mpBoxes->mpBox;
    nw4r::math::VEC3 vec;

    fn_80254AD0(&vec, pField->mpData);

    Unk80265870Models* pModels = pContext->mpModels;

    if (pContext->mUnk20 < 0) {
        if (fn_802571A0(pBox, &vec) != 0) {
            return 1;
        }
    } else {
        Unk80265870Model* pModel = fn_802640B0(pModels, 2);
        if (fn_8026299C(pModel) != 0) {
            return 1;
        }
        if (flag != 0 && fn_80257164(pBox, &vec) != 0) {
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Measures the distances from the object's model to the judge's boxes
 *
 * @param pObj Object
 * @param pModel Model the distances are measured against
 * @param pOutA[out] Distance to the first box
 * @param pOutB[out] Distance to the second box
 * @param pOutC[out] Distance to the third box
 * @return Timer of the field
 */
extern "C" f32 fn_8026592C(Unk80265870Obj* pObj, Unk80265870Model* pModel,
                           f32* pOutA, f32* pOutB, f32* pOutC) {
    nw4r::math::VEC3 dir[3];
    nw4r::math::VEC3 vec;
    nw4r::math::VEC3 tmp;
    RPBsbField* pField = pObj->mpContext->mpField;
    RPBsbFieldData* pData = pField->mpData;

    fn_80254AD0(&vec, pData);

    Unk80265870Box* pBox = pObj->mpJudge->mpBoxes->mpBox;

    fn_801BF1CC(&tmp, &dir[1], &vec);

    if (fn_802629CC(pModel) != 0) {
        nw4r::math::VEC3 d1;
        fn_80257470(&d1, pBox, 1);
        dir[0] = d1;
        nw4r::math::VEC3 diff;
        fn_801BF1CC(&diff, &dir[0], &vec);
        tmp = diff;
        *pOutA = PSVECMag((const Vec*)&tmp) / lbl_804BE200;
    } else {
        nw4r::math::VEC3 d1;
        nw4r::math::VEC3 d2;
        nw4r::math::VEC3 d3;
        nw4r::math::VEC3 diff1;
        nw4r::math::VEC3 diff2;
        nw4r::math::VEC3 diff3;
        fn_80257470(&d1, pBox, 1);
        dir[0] = d1;
        fn_80257470(&d2, pBox, 2);
        dir[1] = d2;
        fn_80257470(&d3, pBox, 3);
        dir[2] = d3;
        fn_801BF1CC(&diff1, &dir[0], &vec);
        tmp = diff1;
        *pOutA = PSVECMag((const Vec*)&tmp) / lbl_804BE200;
        fn_801BF1CC(&diff2, &dir[1], &vec);
        tmp = diff2;
        *pOutB = PSVECMag((const Vec*)&tmp) / lbl_804BE200;
        fn_801BF1CC(&diff3, &dir[2], &vec);
        tmp = diff3;
        *pOutC = PSVECMag((const Vec*)&tmp) / lbl_804BE200;
    }
    return pData->mUnkB8;
}

/**
 * @brief Runs the field's frame update fifty times while the ball is in play
 */
extern "C" void fn_80265870(Unk80265870Obj* pObj) {
    RPBsbField* pField = pObj->mpUnk184;
    const void* pMtx = pField->mpData;

    f32 scale = 0.1f;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 10; j++) {
            nw4r::math::VEC3 vec;
            fn_80254AD0(&vec, pMtx);
            if (vec.y < 0.0f) {
                return;
            }
            pField->VF_18(scale);
        }
    }
}
