#include <Pack/RPSports/RPBsbScene/RPBsb_80265870.h>

#include <Pack/RPUtility/RPUtlVec3.h>

#include <nw4r/math/math_arithmetic.h>
#include <revolution/MTX/vec.h>

/**
 * @brief Virtual view of the scene the umpire judges for
 *
 * TODO(fork): placeholder; only the slot fn_80268754 calls is known.
 */
class Unk80268754Judge : public RPUtlBaseSequence {
public:
    virtual void VF_18(); // at 0x18
    virtual void VF_1C(); // at 0x1C
    virtual void VF_20(); // at 0x20
    virtual void VF_24(); // at 0x24
    virtual void VF_28(); // at 0x28
    virtual void VF_2C(); // at 0x2C
    virtual void VF_30(); // at 0x30
    virtual void VF_34(); // at 0x34
    virtual void VF_38(); // at 0x38
    virtual void VF_3C(); // at 0x3C
    virtual void VF_40(); // at 0x40
    virtual void VF_44(); // at 0x44
    virtual void VF_48(); // at 0x48
    virtual void VF_4C(); // at 0x4C
    virtual void VF_50(); // at 0x50
    virtual void VF_54(); // at 0x54
};

// Extern Functions
extern "C" void fn_801BEABC(void* pOut, void* pMtx);
extern "C" void fn_801BEB00(void* pMtx, f32 x, f32 y, f32 z);
extern "C" void fn_801BEB18(void* pMtx, const void* pVec);
extern "C" nw4r::math::VEC3 fn_801BEC50(void* pA, void* pB);
extern "C" void fn_801BF308(void* pOut, const void* pA, const void* pMtx);
extern "C" s32 fn_80289ACC(void* pObj);
extern "C" RPBsbField* fn_80254340(RPBsbField* pObj);
extern "C" void fn_801BF1CC(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pA,
                            const nw4r::math::VEC3* pB);
extern "C" void fn_801C48F4(RPUtlBaseSequence* pObj,
                            RPUtlSequenceStateBase* pState);
extern "C" void fn_801C4914(RPUtlBaseSequence* pObj);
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
extern "C" void fn_80265870(RPBsbUmpire* pObj);
extern "C" f32 fn_8026592C(RPBsbUmpire* pObj, Unk80265870Model* pModel,
                           f32* pOutA, f32* pOutB, f32* pOutC);
extern "C" int fn_80265B48(RPBsbUmpire* pObj, Unk80265870Context* pContext,
                           int flag) DECOMP_DONT_INLINE;
extern "C" int fn_80265C10(RPBsbUmpire* pObj);
extern "C" int fn_80265DD8(RPBsbUmpire* pObj, s32 state);
extern "C" void fn_80265FF4(RPBsbUmpire* pObj);
extern "C" s32 fn_802685B0(RPBsbUmpire* pObj,
                            RPBsbField* pField) DECOMP_DONT_INLINE;
extern "C" void fn_80268660(RPBsbUmpire* pObj, s32 arg1, s32 arg2,
                            s32 arg3);
extern "C" s32 fn_802656BC(RPBsbScore* pScore, s32 side);
extern "C" int fn_80271178(Unk80265870Judge* pJudge, RPBsbField* pField,
                           int flag);

//! @brief Set while the field blows
extern "C" u8 lbl_804BF7E1;

//! @brief Set while the pitcher is in the box
s8 lbl_804BF7E0;

//! Lower edge of the strike zone
static f32 sZoneBottom = 6.0f;
//! Upper edge of the strike zone
static f32 sZoneTop = 9.0f;
static f32 sZoneWidth = 6.0f;
static f32 sZoneDepth = 6.0f;
static f32 sZoneOffset = 1.0f;
//! Outs that end a half inning
static s32 sOutMax = 3;
//! Strikes that make an out
static s32 sStrikeMax = 3;
//! Innings of a game
static s32 sInningNum = 3;
//! Lead that ends a game early
static s32 sMercyRuns = 5;
static f32 sInfieldRange = 270.0f;
static f32 sDoubleRange = 400.0f;
static f32 sTripleRange = 660.0f;
static f32 sRunSpeed = 4.0f;
static f32 sBatterMax = 6.0f;
static f32 sBatterMin = -6.0f;

//! Size of the strike zone
static RPUtlVec3 sZoneSize(sZoneWidth, sZoneTop - sZoneBottom, sZoneDepth);

/**
 * @brief Constructor
 */
RPBsbUmpire::RPBsbUmpire()
    : mpContext(NULL), mpJudge(NULL), mUnk170(0), mUnk171(0), mUnk172(0),
      mUnk174(0), mpScore(NULL), mpUnk184(NULL), mFlags(0) {
    mpScore = new RPBsbScore();

    RPBsbField* pField = (RPBsbField*)::operator new(0x94);
    if (pField != NULL) {
        pField = fn_80254340(pField);
    }
    mpUnk184 = pField;

    mpContext = new Unk80265870Context();

    mIdleState.set(this, &RPBsbUmpire::enterIdle, &RPBsbUmpire::calcIdle);
    mReadyState.set(this, &RPBsbUmpire::enterReady, &RPBsbUmpire::calcReady);
    mPitchState.set(this, &RPBsbUmpire::enterPitch, &RPBsbUmpire::calcPitch);
    mHitState.set(this, &RPBsbUmpire::enterHit, &RPBsbUmpire::calcHit);
    mFlyState.set(this, &RPBsbUmpire::enterFly, &RPBsbUmpire::calcFly);
    mResultState.set(this, &RPBsbUmpire::enterResult, &RPBsbUmpire::calcResult);
}

/**
 * @brief Destructor
 */
RPBsbUmpire::~RPBsbUmpire() {}

/**
 * @brief Starts a new game
 */
extern "C" void fn_80268954(RPBsbUmpire* pObj) {
    RPBsbScore* pScore = pObj->mpScore;

    pObj->mUnk16C = 0;
    pObj->mUnk170 = 0;
    pObj->mUnk171 = 0;
    pObj->mUnk172 = 0;
    pObj->mUnk174 = 0;
    pObj->mUnk160.x = pObj->mUnk160.y = pObj->mUnk160.z = 0.0f;
    pObj->mFlags = 0;
    pObj->mUnk178[0] = 0;
    pObj->mUnk178[1] = 0;
    pScore->reset();
    fn_801C4914(pObj);
}

/**
 * @brief Builds a rotation matrix from the position and orientation of the object
 */
extern "C" void fn_80268894(RPBsbUmpire* pObj, const nw4r::math::VEC3* pPos) {
    nw4r::math::VEC3 v;
    nw4r::math::VEC3 cross;
    pObj->mUnk154 = *pPos;
    v.x = sZoneOffset;
    v.y = 0.5f * (sZoneTop + sZoneBottom);
    v.z = sZoneOffset;
    fn_801BEB18(&pObj->mUnkF4, pPos);
    fn_801BEB00(&pObj->mUnkF4, 0.0f, 0.7853982f, 0.0f);
    fn_801BF308(&cross, pPos, &v);

    f32* pMtx = pObj->mUnkF4;
    pMtx[3] = cross.x;
    pMtx[7] = cross.y;
    pMtx[11] = cross.z;
    fn_801BEABC(pObj->mUnk124, pMtx);
}

/**
 * @brief Initializes the object and its attached layout
 */
extern "C" void fn_8026884C(RPBsbUmpire* pObj) {
    fn_801C48F4(pObj, &pObj->mReadyState);
    pObj->mFlags = 0;
    pObj->mUnk170 = 0;
    pObj->mUnk171 = 0;
    pObj->mUnk172 = 0;
    pObj->mUnk174 = 0;
}

/**
 * @brief Clears two score counters
 */
extern "C" void fn_80268838(RPBsbUmpire* pObj) {
    RPBsbScore* pScore = pObj->mpScore;

    pScore->mStrikes = 0;
    pScore->mBalls = 0;
}

/**
 * @brief Toggles a score state
 */
extern "C" void fn_802687FC(RPBsbUmpire* pObj) {
    RPBsbScore* pScore = pObj->mpScore;

    if (pScore->mBottom == 1) {
        pScore->mInning++;
    }
    pScore->mBottom ^= 1;
    pScore->mStrikes = 0;
    pScore->mBalls = 0;
    pScore->mOuts = 0;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_802687F8() {}

/**
 * @brief Updates the virtual objects and the position of the object
 */
extern "C" void fn_80268754(RPBsbUmpire* pObj) {
    RPBsbFieldData* pData;
    Unk80265870Context* pContext;
    nw4r::math::VEC3 v;

    pContext = pObj->mpContext;
    pData = pContext->mpField->mpData;
    pObj->update();
    if (pContext->mpUnk10 != NULL && fn_80289ACC(pContext->mpUnk10) != 0) {
        ((Unk80268754Judge*)pObj->mpJudge)->VF_54();
    }
    fn_80254AD0(&v, pData);
    pObj->mUnk160 = v;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_80268750() {}

/**
 * @brief Clamps three counters and sets flags when they reach a limit
 */
extern "C" void fn_80268660(RPBsbUmpire* pObj, s32 arg1, s32 arg2, s32 arg3) {
    RPBsbScore* pScore = pObj->mpScore;

    if (arg3 != 0) {
        pScore->mStrikes = 0;
        pScore->mBalls = 0;
        if (++pScore->mOuts > 3) {
            pScore->mOuts = 3;
        }
        if (sOutMax == pScore->mOuts) {
            pObj->mFlags |= 0x40;
        }
    } else if (arg1 != 0) {
        pObj->mFlags |= 0x1;
        if (++pScore->mStrikes > 3) {
            pScore->mStrikes = 3;
        }
        if (arg2 == 0 && sStrikeMax == pScore->mStrikes) {
            pObj->mFlags |= 0x8;
        }
    } else {
        pObj->mFlags |= 0x2;
        if (++pScore->mBalls > 4) {
            pScore->mBalls = 4;
        }
        if (pScore->mBalls == 4) {
            pObj->mFlags |= 0x10;
        }
    }
}

/**
 * @brief Tests whether the field's position is inside the unit's box
 *
 * @param pObj Object
 * @param pField Field holding the position
 * @return Whether the position is inside the box
 */
extern "C" s32 fn_802685B0(RPBsbUmpire* pObj, RPBsbField* pField) {
    nw4r::math::VEC3 v;
    nw4r::math::VEC3 scaled;
    f32 x;
    f32 y;
    f32 z;
    s32 result;

    fn_80254AD0(&v, pField->mpData);
    result = 0;
    scaled = fn_801BEC50(&pObj->mUnk124, &v);
    x = nw4r::math::FAbs(scaled.x) * 2.0f;
    y = nw4r::math::FAbs(scaled.y) * 2.0f;
    z = nw4r::math::FAbs(scaled.z) * 2.0f;

    if (x < sZoneSize.x && y < sZoneSize.y && z < sZoneSize.z) {
        result = 1;
    }

    return result;
}

/**
 * @brief Copies the position of the object's field into a vector
 *
 * @param pOut Destination vector
 * @param pObj Object
 */
extern "C" void fn_802685A4(nw4r::math::VEC3* pOut, RPBsbUmpire* pObj) {
    fn_80254AD0(pOut, pObj->mpUnk184->mpData);
}

/**
 * @brief Tests whether the score, the score state and the runs decide the game
 *
 * @param pScore Score table
 * @return Whether the game is decided
 */
static inline bool IsGameDecided(RPBsbScore* pScore) {
    s32 diffA = fn_802656BC(pScore, 0) - fn_802656BC(pScore, 1);
    s32 diffB = fn_802656BC(pScore, 1) - fn_802656BC(pScore, 0);
    if (pScore->mInning < sInningNum && pScore->mBottom == 1) {
        if (diffA >= sMercyRuns) {
            if (sOutMax == pScore->mOuts) {
                return true;
            }
        } else if (diffB >= sMercyRuns) {
            return true;
        }
    }
    return false;
}

extern "C" void fn_80267B40(RPBsbUmpire* pObj, s32 arg1) {
    RPBsbScore* pScore = pObj->mpScore;

    if (fn_802656BC(pScore, arg1) < 99) {
        pScore->mRuns[arg1][pScore->mInning]++;
    }

    if (IsGameDecided(pObj->mpScore)) {
        pObj->mFlags |= 0x60000;
    }

    s32 diff = fn_802656BC(pObj->mpScore, 1) - fn_802656BC(pObj->mpScore, 0);
    if (arg1 == 1 && pObj->mpScore->mInning >= sInningNum && diff > 0) {
        pObj->mFlags |= 0xA0000;
    }
}

/**
 * @brief Flags the side that leads on the score table
 */
extern "C" void fn_80267584(RPBsbUmpire* pObj) {
    if (fn_802656BC(pObj->mpScore, 0) > fn_802656BC(pObj->mpScore, 1)) {
        pObj->mFlags |= 0x800000;
    } else if (fn_802656BC(pObj->mpScore, 0) < fn_802656BC(pObj->mpScore, 1)) {
        pObj->mFlags |= 0x1000000;
    } else {
        pObj->mFlags |= 0x2000000;
    }
}

/**
 * @brief Adds to one of the two words the object keeps at 0x178
 */
extern "C" void fn_8026756C(RPBsbUmpire* pObj, s32 index, u32 value) {
    pObj->mUnk178[index] += value;
}

/**
 * @brief Reads one of the two words the object keeps at 0x178
 */
extern "C" u32 fn_8026755C(RPBsbUmpire* pObj, s32 index) {
    return pObj->mUnk178[index];
}

/**
 * @brief Switches the object to its first state
 */
void RPBsbUmpire::calcStart() {
    fn_801C48F4(this, &mIdleState);
}

void RPBsbUmpire::enterIdle() {}

void RPBsbUmpire::calcIdle() {}

void RPBsbUmpire::enterReady() {}

/**
 * @brief Marks a model and switches the object to its third state once the game
 *        has started
 */
void RPBsbUmpire::calcReady() {
    Unk80265870Context* pContext = mpContext;
    Unk80265870Game* pGame = pContext->mpGame;
    Unk80265870Models* pModels = pContext->mpModels;

    if (pGame->mUnk485 != 0) {
        if (pModels != NULL) {
            Unk80265870Model* pModel = fn_802640B0(pModels, 2);
            pModel->mUnk3FE = 1;
        }
        fn_801C48F4(this, &mPitchState);
    }
}

void RPBsbUmpire::enterPitch() {}

/**
 * @brief Copies the field when it blows and flags the judge's box when the
 *        pitcher or the swing is inside it
 */
void RPBsbUmpire::calcPitch() {
    Unk80265870Context* pContext = mpContext;
    RPBsbField* pField = pContext->mpField;
    Unk80265870Player* pPlayer = pContext->mpPlayer;

    if (fn_802685B0(this, pField) != 0) {
        mUnk170 = 1;
        lbl_804BF7E0 = 1;
    } else {
        lbl_804BF7E0 = 0;
    }

    nw4r::math::VEC3 vec;
    fn_80254AD0(&vec, pField->mpData);

    f32 sum = vec.x + vec.z;
    bool flag = false;
    if (sum < sBatterMax && sum > sBatterMin) {
        flag = true;
    }
    if (flag && fn_8025E2F8(pPlayer) != 0) {
        mUnk171 = 1;
    }

    if (pField->mpData->mUnkAD != 0) {
        fn_802539B8(mpUnk184, pField);
        fn_801C48F4(this, &mHitState);
        return;
    }

    if (fn_80265B48(this, pContext, 1) != 0) {
        mFlags |= 0x10000;
        if (pPlayer->mUnk280 != 0) {
            fn_80268660(this, 1, 0, 0);
        } else if (mUnk170 != 0) {
            fn_80268660(this, 1, 0, 0);
        } else if (mUnk171 != 0) {
            fn_80268660(this, 1, 0, 0);
        } else {
            fn_80268660(this, 0, 0, 0);
        }
        fn_801C48F4(this, &mResultState);
    }
}

void RPBsbUmpire::enterHit() {}

/**
 * @brief Advances the ball state machine of one frame
 */
void RPBsbUmpire::calcHit() {
    RPBsbField* pField = mpContext->mpField;

    fn_80265870(this);

    Unk80265870Models* pModels = mpContext->mpModels;

    if (mUnk174 == 0 &&
        (pField->mUnk0E != 0 ||
         (pModels != NULL && fn_80265074(pModels, NULL) != 0))) {
        if (fn_80271178(mpJudge, pField, 1) != 0) {
            mUnk174 = 2;
        } else {
            mUnk174 = 1;
        }
    }

    fn_80265FF4(this);

    u32 flags = mFlags;
    if (flags & 0x200000) {
        fn_801C48F4(this, &mFlyState);
        return;
    }
    if (flags & 0x800) {
        fn_801C48F4(this, &mResultState);
        return;
    }
    if (fn_80265DD8(this, mUnk174) != 0) {
        mFlags |= 4;
        bool flag;
        if (mpScore->mStrikes == 2 && mUnk172 != 0) {
            flag = true;
        } else {
            flag = false;
        }
        if (flag) {
            mFlags |= 0x20;
        }
        fn_801C48F4(this, &mResultState);
        return;
    }
    if (fn_80265C10(this) != 0) {
        fn_801C48F4(this, &mResultState);
    }
}

void RPBsbUmpire::enterFly() {}

/**
 * @brief Sets or clears the flags of the ball state
 */
void RPBsbUmpire::calcFly() {
    Unk80265870Context* pContext = mpContext;
    RPBsbField* pField = pContext->mpField;
    Unk80265870Models* pModels = pContext->mpModels;

    if (pField->mpData->mUnkAA != 0) {
        switch (pField->mpData2->mUnk0C) {
        case 10:
            mFlags |= 0x1000;
            fn_801C48F4(this, &mResultState);
            break;
        case 11:
            break;
        default:
            if ((mFlags & 0x2000) || (mFlags & 0x4000)) {
                mFlags |= 0x400;
            } else {
                mFlags |= 0x800;
            }
            fn_801C48F4(this, &mResultState);
            break;
        }
    } else if (pModels != NULL && fn_80265074(pModels, NULL) != 0) {
        if ((mFlags & 0x2000) || (mFlags & 0x4000)) {
            mFlags |= 0x400;
        } else {
            mFlags |= 0x800;
        }
        fn_801C48F4(this, &mResultState);
    }
}

void RPBsbUmpire::enterResult() {}

/**
 * @brief Tests whether the game is over after this pitch
 */
static inline bool IsGameOver(RPBsbScore* pScore) {
    s32 diff = fn_802656BC(pScore, 1) - fn_802656BC(pScore, 0);

    if (pScore->mBottom == 1) {
        if (sOutMax == pScore->mOuts && pScore->mInning >= sInningNum) {
            return true;
        }
        if (IsGameDecided(pScore)) {
            return true;
        }
    } else if (sOutMax == pScore->mOuts && pScore->mInning >= sInningNum &&
               diff > 0) {
        return true;
    }
    return false;
}

/**
 * @brief Counts the strike, ball or out and ends the game when it is decided
 */
void RPBsbUmpire::calcResult() {
    if (mFlags & 0x4) {
        fn_80268660(this, 1, 1, 0);
    }
    if (mFlags & 0x20) {
        fn_80268660(this, 0, 0, 1);
    }
    if (mFlags & 0x8) {
        fn_80268660(this, 0, 0, 1);
    }

    if (IsGameOver(mpScore)) {
        mFlags |= 0x20000;
        if (IsGameDecided(mpScore)) {
            mFlags |= 0x40000;
        }
        if (mpScore->mBottom == 0) {
            mFlags |= 0x100000;
        }
    }

    fn_801C48F4(this, &mIdleState);
}

/**
 * @brief Sets the flags of the state the field's game state selects
 */
extern "C" void fn_80265FF4(RPBsbUmpire* pObj) {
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
// TODO(fork): 99.5% registers: only pField/pData/judge are cycled.
extern "C" int fn_80265DD8(RPBsbUmpire* pObj, s32 state) {
    Unk80265870Context* pContext = pObj->mpContext;
    RPBsbField* pField = pContext->mpField;
    RPBsbFieldData* pData = pField->mpData;

    nw4r::math::VEC3 dir;
    fn_80253060(&dir, pData);
    Unk80265870Box* pBox = pObj->mpJudge->mpBoxes->mpBox;
    Unk80265870Models* pModels = pContext->mpModels;
    f32 mag = PSVECMag((const Vec*)&dir);
    bool flag = false;

    if (dir.x > 0.0f && dir.z > 0.0f && mag > 0.1f) {
        flag = true;
    }

    int judge = fn_80271178(pObj->mpJudge, pField, 1);
    BOOL notStateOne = state != 1;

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
    scaled.x *= 0.5f;
    scaled.y *= 0.5f;
    scaled.z *= 0.5f;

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
extern "C" int fn_80265C10(RPBsbUmpire* pObj) {
    Unk80265870Models* pModels = pObj->mpContext->mpModels;
    RPBsbField* pField = pObj->mpContext->mpField;
    s32 id;

    if (pModels != NULL && fn_80265074(pModels, &id) != 0) {
        Unk80265870Model* pModel = fn_802640B0(pModels, id);
        f32 out0 = 0.0f;
        f32 out1 = 0.0f;
        f32 out2 = 0.0f;
        f32 value = fn_8026592C(pObj, pModel, &out0, &out1, &out2);
        u32 flags = pObj->mFlags;

        if ((flags & 0x2000) || (flags & 0x4000)) {
            pModel->mUnk3F4 = 30;
            if (fn_80264E78(pModels, id) != 0) {
                if (pField->mUnk0E != 0) {
                    pObj->mFlags |= 0x80;
                } else if (value + out0 > sInfieldRange) {
                    pObj->mFlags |= 0x80;
                } else {
                    pObj->mFlags |= 0x20;
                    pModel->mUnk3F4 = 10;
                    pModel->mUnk408 = 1;
                }
            } else if (value + out1 > sTripleRange) {
                pObj->mFlags |= 0x200;
            } else if (value + out1 > sDoubleRange) {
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
extern "C" int fn_80265B48(RPBsbUmpire* pObj, Unk80265870Context* pContext,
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
extern "C" f32 fn_8026592C(RPBsbUmpire* pObj, Unk80265870Model* pModel,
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
        *pOutA = PSVECMag((const Vec*)&tmp) / sRunSpeed;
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
        *pOutA = PSVECMag((const Vec*)&tmp) / sRunSpeed;
        fn_801BF1CC(&diff2, &dir[1], &vec);
        tmp = diff2;
        *pOutB = PSVECMag((const Vec*)&tmp) / sRunSpeed;
        fn_801BF1CC(&diff3, &dir[2], &vec);
        tmp = diff3;
        *pOutC = PSVECMag((const Vec*)&tmp) / sRunSpeed;
    }
    return pData->mUnkB8;
}

/**
 * @brief Runs the field's frame update fifty times while the ball is in play
 */
extern "C" void fn_80265870(RPBsbUmpire* pObj) {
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

/**
 * @brief Destructor
 */
RPBsbScore::~RPBsbScore() {}

/**
 * @brief Gets the number of innings of a game
 */
extern "C" s32 fn_80265828(RPBsbScore*) {
    return sInningNum;
}

/**
 * @brief Gets the runs of one side
 */
extern "C" s32 fn_802656BC(RPBsbScore* pScore, s32 side) {
    s32 sum = 0;
    for (int i = 1; i <= sInningNum; i++) {
        sum += pScore->mRuns[side][i];
    }
    return sum;
}

/**
 * @brief Gets the runs of one side in one inning
 */
extern "C" s32 fn_802656A4(RPBsbScore* pScore, s32 side, s32 inning) {
    return pScore->mRuns[side][inning];
}
