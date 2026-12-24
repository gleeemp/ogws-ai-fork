#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>

#include <Pack/RPSports/RPBoxScene/RPBoxCurve.h>

#include <Pack/RPSports/RPBoxScene/RPBox_802CF94C.h>

#include <nw4r/math/math_types.h>

#include <Pack/RPKernel/RPSysEffectBase.h>

#include <Pack/RPGraphics/RPGrpModel.h>

#include <Pack/RPGraphics/RPGrpModelAnm.h>

#include <Pack/RPGraphics/RPGrpModelResManager.h>

#include <egg/gfx.h>

#include <nw4r/g3d.h>

#include <Pack/RPUtility/RPUtlDohMath.h>

#include <Pack/RPUtility/RPUtlRandom.h>

#include <revolution/MTX.h>

#include <Pack/RPGraphics/RPGrpModelManager.h>

#include <Pack/RPGraphics/RPGrpShadowTexture.h>

#include <Pack/RPGraphics/RPGrpDrawPathManager.h>

#include <Pack/RPGraphics/RPGrpDrawPathShadowTexture.h>

#include <Pack/RPSports/RPBoxScene/RPBoxLytLife.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

#include <Pack/RPSports/RPBoxScene/RPBoxBallUtl.h>

static const RPBoxBallParam scBallParams[6] = {
    {1.0f, 0.9f, 0.999f, 0.995f, 0.1f, 1.0f, 4.0f, 0.5f, 1.0f, 0.5f, 0.1f},
    {1.0f, 1.0f, 0.999f, 0.995f, 0.0f, 1.0f, 2.0f, 0.5f, 1.2f, 0.6f, 0.1f},
    {1.0f, 0.5f, 0.999f, 0.995f, 0.2f, 1.0f, 0.0f, 0.6f, 1.0f, 0.5f, 0.1f},
    {1.0f, 2.0f, 0.999f, 0.995f, 0.0f, 1.0f, 0.0f, 0.01f, 2.5f, 0.0f, 0.0f},
    {1.0f, 0.25f, 0.999f, 0.995f, 0.5f, 1.0f, 0.0f, 0.5f, 0.01f, 0.0f, 0.0f},
    {1.0f, 0.75f, 0.999f, 0.995f, 0.0f, 1.0f, 0.0f, 0.03f, 1.0f, 0.0f, 0.0f},
};
static const f32 scServePos[3] = {0.0f, 9.0f, 0.0f};
static const f32 scServeForce[3] = {0.0f, 2.0f, 32.0f};
static const f32 scServeTorque[3] = {0.3f, 0.1f, 0.01f};
static const RPBoxBallLevel scLevels[10] = {
    {0.8f, 0.1f, 20, 3, 0.0f, 1, 1},
    {1.0f, 0.1f, 16, 6, 0.0f, 1, 1},
    {1.1f, 0.5f, 4, 10, 0.1f, 2, 1},
    {1.1f, 0.6f, 8, 15, 0.4f, 3, 1},
    {1.3f, 1.0f, 2, 25, 0.6f, 3, 3},
    {2.0f, 0.3f, 3, 35, 0.1f, 1, 3},
    {0.7f, 1.5f, 3, 40, 0.1f, 3, 1},
    {2.0f, 0.3f, 5, 50, 0.5f, 3, 1},
    {1.5f, 0.0f, 10, 55, 0.0f, 3, 2},
    {2.0f, 1.0f, 5, 1000, 0.25f, 1, 1},
};
static const u16 scServeTimes[8] = {36, 36, 36, 36, 36, 36, 36, 36};
static const u16 scCueTimes[8] = {1, 1, 1, 1, 1, 1, 1, 1};
static const RPBoxBallSoundIds scSoundIds = {{3, 4, 5, 6, 2, 6}};

// Extern Functions

extern "C" void fn_801B9EC0(RPBoxBallBody* pBody,
                            const nw4r::math::VEC3& rForce,
                            const nw4r::math::VEC3& rPos, f32 a, f32 b, f32 c,
                            f32 d, f32 e);

extern "C" int fn_802FAC40(RPBoxBallManager* pObj) DECOMP_DONT_INLINE;
extern "C" void fn_802FC7C0(void* p) DECOMP_DONT_INLINE;
extern "C" void fn_802FC7CC(void* p) DECOMP_DONT_INLINE;
extern "C" void* fn_802FC528(void* p, int freeFlag) DECOMP_DONT_INLINE;

extern "C" void fn_802FC7F0(void* p, int freeFlag) {
    fn_802FC528((u8*)p - 0x10, freeFlag);
}

extern "C" void fn_802FC7E8(void* p) {
    fn_802FC7CC((u8*)p - 0x10);
}

extern "C" void fn_802FC7E0(void* p) {
    fn_802FC7C0((u8*)p - 0x10);
}

extern "C" void fn_802FC7D8(void* p) {
    fn_802FAC40((RPBoxBallManager*)((u8*)p - 0x10));
}

/**
 * @brief Requests manager state 1
 */
extern "C" void fn_802FC7CC(void* p) {
    RPBoxBallManager* pObj = (RPBoxBallManager*)p;
    pObj->mState.mNextState = ERPBoxBallManagerState_1;
}

/**
 * @brief Requests manager state 5
 */
extern "C" void fn_802FC7C0(void* p) {
    RPBoxBallManager* pObj = (RPBoxBallManager*)p;
    pObj->mState.mNextState = ERPBoxBallManagerState_5;
}
DECOMP_DELETING_DTOR(fn_802FC780)

DECOMP_DELETING_DTOR(fn_802FC740)
extern "C" void PSMTXIdentity(Mtx m);
// TODO(fork): R13 kept: no honest form keeps the bytes. `p->~T()` passes freeFlag -1
// where retail passes 0 (measured here: 100% -> 84.30%) and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* p, int freeFlag);

/**
 * @brief Constructor; creates the 0x80 balls
 */
RPBoxBallManager::RPBoxBallManager() {
    for (int i = 0; i < 0x80; i++) {
        mpEntries[i] = new RPBoxBallEntry(i, this);
    }
}

/**
 * @brief Initializes the collision shape of a ball
 */
RPBoxBallHit::RPBoxBallHit(RPBoxBallEntry* pEntry) : mpEntry(pEntry) {
    RPBoxBallHitData* pData = new RPBoxBallHitData;
    pData->mKind = 3;
    pData->mId = mpEntry->mId;
    pData->mUnk6 = 0;
    pData->mUnk8 = 0;
    pData->mpOwner = mpEntry;
    mpData = pData;
}

/**
 * @brief Deleting destructor
 */
extern "C" void* fn_802FC528(void* p, int freeFlag) {
    if (p != NULL) {
        if (p != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(p, 0);
        }
        if (freeFlag > 0) {
            ::operator delete(p);
        }
    }
    return p;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_802FC524(void) {}

extern "C" void fn_802FA3A4(RPBoxBallEntry* pEntry,
                            RPBoxBallBoxer* pBoxer) DECOMP_DONT_INLINE;
extern "C" void fn_802DFF60(RPBoxBallBoxer* pBoxer, RPBoxBallHit* pHit);
extern f32 lbl_804BDC30;

//! Left-right sign of each hand
extern s8 lbl_804C4E08[];

extern f32 lbl_804BDC30;

extern "C" void fn_802FA478(RPBoxBallEntry* pEntry);

extern "C" void fn_802FA180(RPBoxBallEntry* pEntry,
                            const RPBoxBallRequest* pRequest) DECOMP_DONT_INLINE;
extern "C" void fn_802FB494(RPBoxBallManager* pObj) DECOMP_DONT_INLINE;

static inline bool IsKeepEntry(void* p) {
    return *(s32*)((u8*)p + 0x24) == 1 || *(s32*)((u8*)p + 0x24) == 2 ||
           *(s32*)((u8*)p + 0x28) == 1;
}

extern "C" void fn_802ED3F8(void* p, s32 id, f32 value, s32 arg);
extern "C" void fn_802ED628(void* p, s32 arg);

extern "C" void fn_802ED3F8(void* p, s32 id, f32 value, s32 arg);
extern "C" void fn_802ED628(void* p, s32 arg);

extern RPBoxBallScene* lbl_804BF958;
extern RPBoxBallModelList* lbl_804BF6B8;
const char* lbl_803C99A0[6] = {
    "box_ball_tns",
    "box_ball_bbl",
    "box_ball_glf",
    "box_ball_bwg",
    "box_ball_pin",
    "box_ball_bad",
};
const char* lbl_803C99B8[6] = {
    "Box_tennisball_tail",
    "Box_baseball_tail",
    "Box_golfball_tail",
    "Box_bowlingball_tail",
    "Box_pingball_tail",
    "Box_golfball_tail",
};
const char* lbl_803C99D0[6] = {
    "Box_hit02_yellow",
    "Box_hit02_yellow",
    "Box_hit01_yellow",
    "Box_hit03_yellow",
    "Box_hit01_yellow",
    "Box_hit03_yellow",
};
extern f32 lbl_804C54DC;
extern f32 lbl_804BDC30;

//! Appends a model to the global model list
static void AppendModel(RPGrpModel* pModel) {
    RPBoxBallModelList* pList = lbl_804BF6B8;
    pList->mpModels[pList->mNum++] = pModel;
}

// fabricated: name
static inline bool IsPastLine(f32 z) {
    return z >= -22.0f;
}

extern f32 lbl_804BDC2C;

extern "C" void fn_801C01C8(RPBoxBallHit* pA, RPBoxBallHit* pB, f32 f);

extern f32 lbl_804BDC2C;

extern "C" void fn_801BA284(RPBoxBallBody* pBody, const nw4r::math::VEC3* pVec,
                            f32 a, f32 b, f32 c);
extern "C" void fn_802D0C84(RPBoxBallGlove* pGlove, int arg);
extern "C" void fn_802D75B4(RPBoxBallHead* pHead, int arg);
extern "C" s32 fn_801C0FF4(RPBoxBallHit* pA, RPBoxBallHit* pB, f32 f);

//! Raises one glove and lets it block the ball
//! fabricated
static inline void GuardGlove(RPBoxBallEntry* pEntry, RPBoxBallGlove* pGlove) {
    fn_802D0C84(pGlove, 1);
    if (pGlove->IsHit()) {
        fn_801C01C8(pEntry->mpHit, pGlove->mpHit, 1.0f);
    }
}

/**
 * @brief Applies gravity to a ball in use and clears its hit flags
 */
static inline void ApplyGravity(RPBoxBallEntry* pEntry) {
    if (pEntry->IsUsed()) {
        if (pEntry->mState.GetState() == ERPBoxBallEntryState_2) {
            f32 gravity = pEntry->mUnk54 == 0 ? 0.08f : 0.3f;
            RPBoxBallBody* pBody = pEntry->mpBody;
            pBody->mForce.y -= pBody->mMass * gravity;
        }
        pEntry->mHitFlags = 0;
    }
}

//! Moves one ball in use and bounces it off the floor
//! fabricated
static inline void MoveEntry(RPBoxBallEntry* pEntry) {
    if (pEntry->IsUsed() && pEntry->mState.GetState() == ERPBoxBallEntryState_2) {
        f32 damp = pEntry->mUnk54 == 0
                       ? 0.99f
                       : scBallParams[pEntry->mType].mDamp;
        RPBoxBallBody* pBody = pEntry->mpBody;
        nw4r::math::VEC3Scale(&pBody->mVelocity, &pBody->mVelocity, damp);
        nw4r::math::VEC3Scale(&pBody->mRotSpeed, &pBody->mRotSpeed,
                              scBallParams[pEntry->mType].mRotDamp);
        pBody->unk10(lbl_804BDC2C * lbl_804BDC30);
        RPBoxBallHit* pHit = pEntry->mpHit;
        pHit->mPos = pEntry->mpBody->mPos;
        pEntry->mpHit->unk10();

        if (pEntry->mUnk4F == 0 && pEntry->mpBody->mPos.z > -14.0f) {
            pEntry->mpBody->mPos.z = -14.0f;
            f32 t = RPUtlRandom::getF32();
            f32 rate = Lerp(0.6f, 1.0f, t);
            pEntry->mpBody->mVelocity.z *= -rate;
            pEntry->mHitFlags |= 2;
        }
    }
}

extern "C" void fn_801BA634(RPBoxBallBody* pBody, f32 radius, f32 density);

//! Puts one ball back to its initial state
//! fabricated
static inline void ResetEntry(RPBoxBallManager* pObj, int i) {
    RPBoxBallEntry* pEntry = pObj->mpEntries[i];
    pEntry->mpBody->unk0C();
    pEntry->mState.Reset(ERPBoxBallEntryState_0);
}

extern "C" void* fn_802CA8D0(const char* pName);

extern char lbl_80391240[];

//! Creates the models and effect of one ball
//! fabricated
static inline void CreateModels(RPBoxBallEntry* pEntry) {
    RPGrpHandle handle = RPGrpModelResManager::GetCurrent()->CreateData(
        RPGrpModelResManager::Type_ResFile,
        fn_802CA8D0(&lbl_80391240[0xE0]));

    pEntry->mpModel = RPGrpModel::Construct(
        handle, lbl_803C99A0[pEntry->mType], 3, 0,
        pEntry->mType == 3 || pEntry->mType == 5 ? 3 : 0);
    pEntry->mpModel->mDrawGroup = 0;

    pEntry->mpEffect = new RPSysEffect(lbl_803C99B8[pEntry->mType], 0, 0);

    if (pEntry->mType == 3 || pEntry->mType == 5) {
        pEntry->mpModel->GetModelAnm()->CreateBuffer(
            RPGrpModelAnm::Anm_TexPat, 1);
        pEntry->mpModel->GetModelAnm()->RegistFromResFile(
            RPGrpModelAnm::Anm_TexPat, 0, handle,
            pEntry->mType == 3 ? &lbl_80391240[0x27] : &lbl_80391240[0x41]);
    }

    pEntry->mpShadow =
        RPGrpModel::Construct(handle, &lbl_80391240[0xF3], 3, 0, 0);
}

/**
 * @brief Creates the models and effect of every ball
 */
extern "C" void fn_802FC3AC(RPBoxBallManager* pObj) {
    for (int i = 0; i < 0x80; i++) {
        CreateModels(pObj->mpEntries[i]);
    }
}

/**
 * @brief Resets the manager and every ball
 */
extern "C" void fn_802FC214(RPBoxBallManager* pObj) {
    for (int i = 0; i < 0x80; i++) {
        ResetEntry(pObj, i);
    }

    pObj->mState.mNextState = ERPBoxBallManagerState_None;
    pObj->mState.Reset(ERPBoxBallManagerState_0);
    pObj->mUnk33C = 0;
    pObj->mUnk338 = 1.0f;
    pObj->mUnk340 = 0;
    pObj->mTimer32A = 10;
    pObj->mUnk32C = 0;

    for (int i = 0; i < 2; i++) {
        PSMTXIdentity(pObj->mMtx[i]);
        pObj->mpNextEntries[i] = NULL;
        pObj->mPos[i] = RPUtlDohMath::VEC3_ZERO;
        pObj->mDir[i] = RPUtlDohMath::AXIS_ZP;
    }

    for (int i = 0; i < 4; i++) {
        pObj->mSlots[i].mKind = 0;
        pObj->mSlots[i].mTimer = 0.0f;
    }

    pObj->mUnk328 = 0;
    pObj->mLevel = 0;
    pObj->mUnk330 = 0.0f;
    pObj->mNextEntry = 0;
    pObj->mSoundTimer = 0;
    fn_802FB494(pObj);
}

//! How hard the next serve is, from 0 to 4
static inline s32 ServeLevel(f32 rating) {
    if (rating < -0.8f) {
        return 4;
    }
    if (rating < -0.1f) {
        return 3;
    }
    if (rating < 0.1f) {
        return 2;
    }
    return rating < 0.8f;
}

static inline f32 ClampCue(f32 value) {
    if (value < 0.0f) {
        value = 0.0f;
    } else if (value > 4.0f) {
        value = 4.0f;
    }
    return value;
}

extern "C" void fn_802ED6C0(void* p, s32 id, s32 arg);

extern "C" int fn_802FAE40(RPBoxBallManager* pObj);

extern "C" void fn_802FAD10(u8* pObj);

extern "C" void fn_802FA794(RPBoxBallEntry* pEntry);

/**
 * @brief Updates the balls and the serve for one frame
 */
void RPBoxBallManager::unk18() {
    mUnk340 = 0;
    bool moveHands = false;

    mState.Calc(lbl_804BDC30);
    f32 timer = mState.mTimer;

    switch (mState.mState) {
    case ERPBoxBallManagerState_0:
        if (0.0f == timer) {
            mUnk340 = 1;
            mUnk33C = 0;
            mUnk338 = 1.0f;
        }
        break;
    case ERPBoxBallManagerState_1:
        mState.mNextState = ERPBoxBallManagerState_2;
        break;
    case ERPBoxBallManagerState_2:
        if (0.0f == timer) {
            int score = static_cast<int>(mScore);
            if (score > scLevels[mLevel].mUnkA &&
                mLevel < 9) {
                mLevel++;
            }
            fn_802FB494(this);
        } else if (timer >= mTimer32A) {
            mState.mNextState = ERPBoxBallManagerState_3;
        }
        break;
    case ERPBoxBallManagerState_3:
        if (0.0f == timer) {
            if (fn_802FAE40(this)) {
                fn_802FAD10(reinterpret_cast<u8*>(this));
            } else {
                mState.mNextState = ERPBoxBallManagerState_2;
            }
            mUnk20[0] &= ~1;
        } else {
            if (timer >= scServeTimes[mUnk33C] / mUnk338) {
                for (int i = 0; i < 2; i++) {
                    RPBoxBallEntry* pNext = mpNextEntries[i];
                    if (pNext != NULL) {
                        pNext->mState.mNextState = ERPBoxBallEntryState_2;
                        pNext->mHitFlags = 0;
                    }
                }

                f32 ratio = ClampedRatio(mUnk338, 1.0f, 2.0f);
                fn_802ED3F8(lbl_804BF958->mpSound, 1,
                            Lerp(0.1f, 1.0f, ratio), -1);
                mState.mNextState = ERPBoxBallManagerState_4;
            } else {
                f32 cue = scCueTimes[mUnk33C] / mUnk338;
                if (timer - lbl_804BDC30 <= cue && cue < timer) {
                    for (int i = 0; i < 2; i++) {
                        if (mpNextEntries[i] != NULL) {
                            mpNextEntries[i]->mUnk52 = 1;
                        }
                    }
                }
                moveHands = true;
            }
        }

        if (!(mUnk20[0] & 1) && timer >= 34.0f / mUnk338) {
            mUnk20[0] |= 1;
            fn_802ED6C0(lbl_804BF958->mpSound, 9, -1);
        }
        break;
    case ERPBoxBallManagerState_4:
        if (timer >= mUnk32C + scLevels[mLevel].mUnk8) {
            mState.mNextState = ERPBoxBallManagerState_3;
        }
        break;
    case ERPBoxBallManagerState_5:
        if (0.0f == timer) {
            mUnk340 = 1;
            mUnk33C = 0;
            mUnk338 = 1.0f;
        }
        moveHands = true;
        break;
    }

    if (moveHands) {
        for (int i = 0; i < 2; i++) {
            if (mpNextEntries[i] != NULL) {
                nw4r::math::VEC3 pos;
                pos.x = mMtx[i][0][3];
                pos.y = mMtx[i][1][3];
                pos.z = mMtx[i][2][3];
                nw4r::math::VEC3 dir;
                dir.x = mMtx[i][0][2];
                dir.y = mMtx[i][1][2];
                dir.z = mMtx[i][2][2];
                if (i == 0) {
                    nw4r::math::VEC3Scale(&dir, &dir, -1.0f);
                }
                mPos[i] = pos;
                mDir[i] = dir;
            }
        }
    }

    if (mSoundTimer != 0) {
        mSoundTimer--;
    }

    for (int i = 0; i < 0x80; i++) {
        fn_802FA794(mpEntries[i]);
    }

    mScore = mMissCount - mHitCount;
    if (mScore < 0.0f) {
        mScore = 0.0f;
    }
}

/**
 * @brief Applies gravity to every ball
 */
// TODO(fork): 99.57% registers: the gravity constant and the mass take each other's register
extern "C" void fn_802FBBE4(RPBoxBallManager* pObj) {
    for (int i = 0; i < 0x80; i++) {
        ApplyGravity(pObj->mpEntries[i]);
    }
}

/**
 * @brief Updates every entry of the array at 0x24
 */
extern "C" void fn_802FBB98(void* p) {
    RPBoxBallManager* pObj = (RPBoxBallManager*)p;
    for (int i = 0; i < 0x80; i++) {
        fn_802FA478(pObj->mpEntries[i]);
    }
}

/**
 * @brief Moves every ball in use and bounces it off the floor
 */
extern "C" void fn_802FB958(RPBoxBallManager* pObj) {
    for (int i = 0; i < 0x80; i++) {
        MoveEntry(pObj->mpEntries[i]);
    }
}

/**
 * @brief Updates every active entry of the array at 0x24
 */
extern "C" void fn_802FB8EC(void* p, RPBoxBallBoxer* arg) {
    RPBoxBallManager* pObj = (RPBoxBallManager*)p;
    for (int i = 0; i < 0x80; i++) {
        RPBoxBallEntry* pEntry = pObj->mpEntries[i];
        if (pEntry->mState.mState == ERPBoxBallEntryState_2) {
            fn_802DFF60(arg, pEntry->mpHit);
        }
    }
}

/**
 * @brief Updates every active entry of the array at 0x24
 */
extern "C" void fn_802FB884(void* p, RPBoxBallBoxer* arg) {
    RPBoxBallManager* pObj = (RPBoxBallManager*)p;
    for (int i = 0; i < 0x80; i++) {
        RPBoxBallEntry* pEntry = pObj->mpEntries[i];
        if (pEntry->mState.mState == ERPBoxBallEntryState_2) {
            fn_802FA3A4(pEntry, arg);
        }
    }
}

/**
 * @brief Pairs every object in state 2 with every later one
 */
extern "C" void fn_802FB7E8(RPBoxBallManager* p) {
    for (s32 i = 0; i < 0x80; i++) {
        if (p->mpEntries[i]->mState.mState != ERPBoxBallEntryState_2) {
            continue;
        }

        for (s32 j = i + 1; j < 0x80; j++) {
            if (p->mpEntries[j]->mState.mState != ERPBoxBallEntryState_2) {
                continue;
            }

            fn_801C01C8(p->mpEntries[i]->mpHit, p->mpEntries[j]->mpHit,
                        0.5f);
        }
    }
}

/**
 * @brief Pushes every flying ball whose shape asks for it
 */
extern "C" void fn_802FB720(RPBoxBallManager* pObj) {
    RPBoxBallHit* pHit;
    for (s32 i = 0; i < 0x80; i++) {
        RPBoxBallEntry* pEntry = pObj->mpEntries[i];
        if (pEntry->mState.mState != ERPBoxBallEntryState_2) {
            continue;
        }

        pHit = pEntry->mpHit;
        if (pHit->mUnk20 != 1) {
            continue;
        }

        nw4r::math::VEC3 vec;
        vec.x = pHit->mUnk24.x + pHit->mUnk30.x;
        vec.y = pHit->mUnk24.y + pHit->mUnk30.y;
        vec.z = pHit->mUnk24.z + pHit->mUnk30.z;

        const RPBoxBallParam& rParam = scBallParams[pEntry->mType];
        fn_801BA284(pEntry->mpBody, &vec, rParam.mUnk10, rParam.mUnk14, 1.0f);
    }
}

/**
 * @brief Chooses the next pattern of the level
 */
extern "C" void fn_802FB494(RPBoxBallManager* pObj) {
    s32 kind;

    if (RPUtlRandom::getF32() < 0.7f) {
        kind = scLevels[pObj->mLevel].mKind;
    } else {
        kind = scLevels[pObj->mLevel].mOtherKind;
    }

    if (scLevels[pObj->mLevel].mRate > RPUtlRandom::getF32()) {
        if (RPUtlRandom::getF32() < 0.5f) {
            kind = 4;
        } else {
            kind = 5;
        }
    }

    for (int i = 0; i < 4; i++) {
        pObj->mSlots[i].mKind = 0;
        pObj->mSlots[i].mTimer = 1.0f;
        pObj->mSlots[i].mSpeed = scLevels[pObj->mLevel].mSpeed;
    }

    int i = 0;
    bool more = true;
    for (; more && i < 4; i++) {
        RPBoxBallSlot& rSlot = pObj->mSlots[i];
        rSlot.mTimer = scLevels[pObj->mLevel].mTimer;
        switch (kind) {
        case 1:
            rSlot.mKind = 1;
            more = false;
            break;
        case 2:
            if (i == 0) {
                rSlot.mKind = 1;
            } else if (i == 1) {
                rSlot.mKind = 2;
                more = false;
            }
            break;
        case 3:
            if (i == 0) {
                rSlot.mKind = 1;
            } else if (i == 1) {
                rSlot.mKind = 3;
                more = false;
            }
            break;
        case 4:
            rSlot.mKind = 4;
            more = false;
            break;
        case 5:
            rSlot.mKind = 5;
            more = false;
            break;
        }
    }

    pObj->mUnk328 = 0;
    pObj->mTimer32A = 0;
}

/**
 * @brief Fills the two requests of the next serve from the current slot
 *
 * @return 0 when the pattern has no slot left
 */
// TODO(fork): 99.84% registers: the pair loop swaps f4 and f5
extern "C" int fn_802FAE40(RPBoxBallManager* pObj) {
    static const u8 scSwayCue[5] = {1, 1, 0, 0, 0};
    static u8 sDoubleCue[2][2] = {{3, 2}, {2, 1}};

    pObj->mUnk340 = 1;

    if (pObj->mUnk328 >= 4 || pObj->mSlots[pObj->mUnk328].mKind == 0) {
        pObj->mUnk33C = 0;
        pObj->mUnk338 = 1.0f;
        return 0;
    }

    s32 level = ServeLevel(pObj->mUnk330);

    s32 prevCue[2] = {-1, -1};
    s32 lastCue = pObj->mUnk33C;

    for (s32 i = 0; i < 2; i++) {
        RPBoxBallRequest& rRequest = pObj->mRequests[i];
        if (rRequest.mUnk0 != -1) {
            prevCue[i] = rRequest.mUnk8;
        }
        rRequest.mUnk0 = -1;
        pObj->mpNextEntries[i] = NULL;
        rRequest.mUnk8 = 0;
        rRequest.mUnk9 = 0;
        rRequest.mUnk4 = 1.0f;
        rRequest.mSide = 0;
    }

    s32 single = -2;
    s32 pair = -2;
    f32 rate = 1.0f;

    switch (pObj->mSlots[pObj->mUnk328].mKind) {
    case 1: {
        f32 value = level;
        if (RPUtlRandom::getF32() >= 0.5f) {
            value += 2.0f * (RPUtlRandom::getF32() - 0.5f) > 0.0f ? 1.0f
                                                                 : -1.0f;
        }
        single = static_cast<s16>(ClampCue(value));
        break;
    }
    case 2: {
        f32 value = prevCue[0] + (3.0f * RPUtlRandom::getF32() - 1.0f);
        single = static_cast<s16>(ClampCue(value));
        rate = 1.5f;
        break;
    }
    case 3:
        single = level;
        break;
    case 4:
        pair = static_cast<s16>(2.0f * RPUtlRandom::getF32());
        break;
    case 5:
        if (level == 2) {
            pair = static_cast<s16>(2.0f * RPUtlRandom::getF32());
        } else {
            pair = scSwayCue[level];
        }
        break;
    }

    f32 power = pObj->mSlots[pObj->mUnk328].mSpeed;
    if (RPUtlRandom::getF32() <= 0.1f) {
        power = 0.0f;
    }

    if (single >= 0) {
        pObj->mRequests[0].mSide = single < 3;
        s16 ball = 6.0f * RPUtlRandom::getF32();
        pObj->mRequests[0].mUnk8 = single;
        pObj->mRequests[0].mUnk9 = 0;
        pObj->mRequests[0].mUnk4 = power;
        pObj->mUnk33C = 5 - single;
        pObj->mRequests[0].mUnk0 = ball;
    }

    if (pair >= 0) {
        for (s32 i = 0; i < 2; i++) {
            f32 ball = 6.0f * RPUtlRandom::getF32();
            pObj->mRequests[i].mUnk0 = ball;
            pObj->mRequests[i].mSide = i;
            pObj->mRequests[i].mUnk8 = sDoubleCue[pair][i];
            pObj->mRequests[i].mUnk9 = 0;
            pObj->mRequests[i].mUnk4 = power;
            pObj->mUnk33C = pair + 6;
        }
    }

    s32 wait = pObj->mUnk33C != lastCue ? 56 : 66;
    pObj->mUnk32C = (wait - scServeTimes[pObj->mUnk33C]) / pObj->mUnk338;
    pObj->mUnk338 = rate * pObj->mSlots[pObj->mUnk328].mTimer;
    pObj->mUnk328++;
    return 1;
}

/**
 * @brief Advances the two entry cursors and stores the next entries
 */
// TODO(fork): R4 kept: the typed rewrite (members of a 0x330-byte object) measured
// 98.42% at best; retail's register allocation of the parameter, i and idx is not
// reproduced, so the offset body stays until its classes are known.
extern "C" void fn_802FAD10(u8* pObj) {
    RPBoxBallRequest* pEntry = (RPBoxBallRequest*)(pObj + 0x278);
    for (s32 i = 0; i < 2; i++, pEntry++) {
        if (*(s16*)(pObj + i * 0xC + 0x278) != -1) {
            void* p;
            s32 idx = *(u16*)(pObj + 0x32E);

            while (IsKeepEntry(p = *(void**)(pObj + idx++ * 4 + 0x24))) {
                idx %= 0x80;
            }

            *(u8*)(pObj + i * 0xC + 0x283) = (*(u16*)(pObj + 0x18) % 2) != 0;
            fn_802FA180(*(RPBoxBallEntry**)(pObj + idx * 4 + 0x20), pEntry);
            *(void**)(pObj + *(u8*)(pObj + i * 0xC + 0x282) * 4 + 0x290) =
                *(void**)(pObj + idx * 4 + 0x20);

            *(u16*)(pObj + 0x32E) = idx % 0x80;
            *(u16*)(pObj + 0x18) += 1;
        }
    }
}

/**
 * @brief Tests that no ball in use is still unjudged
 *
 * @return 1 when all entries pass, 0 otherwise
 */
extern "C" int fn_802FAC40(RPBoxBallManager* pObj) {
    for (int i = 0; i < 0x80; i++) {
        if (pObj->mpEntries[i]->IsUsed() && pObj->mpEntries[i]->mResult == 0) {
            return 0;
        }
    }
    return 1;
}

extern "C" void* fn_802FAC00(void* p, int freeFlag) {
    if (p != NULL && freeFlag > 0) {
        ::operator delete(p);
    }
    return p;
}

/**
 * @brief Updates the ball's state machine, position and effect parameters
 */
extern "C" void fn_802FA794(RPBoxBallEntry* pEntry) {
    pEntry->mState.Calc(lbl_804BDC30);
    f32 timer = pEntry->mState.mTimer;

    switch (pEntry->mState.mState) {
    case ERPBoxBallEntryState_0:
        if (0.0f == timer) {
            pEntry->mpEffect->forceKill();
        }
        return;
    case ERPBoxBallEntryState_1: {
        s8 b = lbl_804C4E08[pEntry->mSide];
        f32 k = 0.8f * ((f32)(-b) * scBallParams[pEntry->mType].mRadius);
        RPBoxBallManager* pOwner = pEntry->mpOwner;
        nw4r::math::VEC3 pos;

        const nw4r::math::VEC3& rDir = pOwner->mDir[pEntry->mSide];
        const nw4r::math::VEC3& rHand = pOwner->mPos[pEntry->mSide];
        pos.x = rDir.x * k + rHand.x;
        pos.y = rDir.y * k + rHand.y;
        pos.z = rDir.z * k + rHand.z;
        pEntry->mpBody->mPos = pos;

        pEntry->mUnk53 = 0;
        return;
    }
    case 2: {
        if (0.0f == timer) {
            pEntry->mpBody->mPos.x =
                5.0f * (0.5f + ((f32)(s32)pEntry->mUnk4C - 2.5f)) + scServePos[0];
            pEntry->mpBody->mPos.y =
                1.5f * (0.5f + ((f32)(s32)pEntry->mUnk4D - 0.5f)) + scServePos[1];
            pEntry->mpBody->mPos.z = scServePos[2];

            PSMTXMultVec(lbl_804BF958->mpCamera->mpView->mMtx,
                         pEntry->mpBody->mPos, pEntry->mpBody->mPos);

            pEntry->mpBody->mForce.y = scServeForce[1];

            f32 t = pEntry->mUnk48;
            pEntry->mpBody->mForce.z =
                scServeForce[2] * Lerp(1.0f, 1.35f, t);

            pEntry->mpBody->mTorque.x =
                2.0f * (scServeTorque[0] * (RPUtlRandom::getF32() - 0.5f));
            pEntry->mpBody->mTorque.y =
                2.0f * (scServeTorque[1] * (RPUtlRandom::getF32() - 0.5f));
            pEntry->mpBody->mTorque.z =
                2.0f * (scServeTorque[2] * (RPUtlRandom::getF32() - 0.5f));

            pEntry->mState.mNextState = ERPBoxBallEntryState_2;
            pEntry->mUnk53 = 1;
        }

        if (pEntry->mResult == 0 && IsPastLine(pEntry->mpBody->mPos.z)) {
            pEntry->mResult = 3;
            RPBoxBallManager* pOwner = pEntry->mpOwner;
            if (pOwner->mState.mState != ERPBoxBallManagerState_5 &&
                pOwner->mState.mNextState != ERPBoxBallManagerState_5) {
                if (pOwner->mSoundTimer == 0) {
                    fn_802ED628(lbl_804BF958->mpSound, 0);
                }
                pOwner->mMissCount += 1;
                pOwner->mSoundTimer = 2;
            }
        }

        if (pEntry->mResult != 0 && pEntry->mUnk4F != 0 && timer >= 100.0f) {
            pEntry->mState.mNextState = ERPBoxBallEntryState_0;
        }
        break;
    }
    }
}

/**
 * @brief Updates the ball's effect and models
 */
extern "C" void fn_802FA478(RPBoxBallEntry* pEntry) {
    if (!pEntry->IsUsed()) {
        return;
    }

    s32 result = pEntry->mResult;

    if (result == 0) {
        if (pEntry->mHitFlags & 1) {
            f32 f3 = pEntry->mUnk48;
            RPBoxBallSoundIds ids = scSoundIds;
            f32 value = 0.1f * (lbl_804C54DC - f3) + lbl_804C54DC * f3;

            fn_802ED3F8(lbl_804BF958->mpSound, ids.mIds[pEntry->mType],
                        value, -1);
            fn_802ED628(lbl_804BF958->mpSound, 1);

            RPSysEffect effect(lbl_803C99D0[pEntry->mType], 0, 0);
            effect.create();
            effect.setPos(pEntry->mpBody->mPos);
            effect.update();

            pEntry->mResult = 1;
            if (pEntry->mpOwner->mState.mState != ERPBoxBallManagerState_5) {
                pEntry->mpOwner->mHitCount += 1;
            }
        }
    } else if ((pEntry->mHitFlags & 2) && result != 2) {
        pEntry->mpEffect->fade();
        pEntry->mUnk53 = 0;
        pEntry->mResult = 2;
    }

    if (pEntry->mHitFlags != 0) {
        pEntry->mUnk54 = 1;
    }

    if (pEntry->mUnk52 != 0) {
        nw4r::math::MTX34 mtx1;
        Mtx mtx2;

        pEntry->mpBody->unk18(&mtx1);

        nw4r::g3d::ScnObj* pScnObj =
            pEntry->mpModel->GetScnObj();
        if (pScnObj != NULL) {
            pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx1);
        }

        PSMTXIdentity(mtx2);
        mtx2[0][3] = mtx1._03;
        mtx2[1][3] = 0.0f;
        mtx2[2][3] = mtx1._23;

        pEntry->mpModel->Calc();
        f32 one = 1.0f;
        AppendModel(pEntry->mpModel);

        RPGrpModel* pShadow = pEntry->mpShadow;
        f32 scale = scBallParams[pEntry->mType].mRadius;
        pShadow->SetBaseScale(scale, one, scale);

        pScnObj = pEntry->mpShadow->GetScnObj();
        if (pScnObj != NULL) {
            pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL,
                            (nw4r::math::MTX34*)mtx2);
        }

        pEntry->mpShadow->Calc();
        AppendModel(pEntry->mpShadow);

        if (pEntry->mUnk53 != 0) {
            RPSysEffect* pEffect = pEntry->mpEffect;
            pEffect->create();
            pEffect->setPos(pEntry->mpBody->mPos);
            pEffect->update();
        }
    }
}

/**
 * @brief Collides this ball with the gloves and body of a boxer
 */
extern "C" void fn_802FA3A4(RPBoxBallEntry* pEntry, RPBoxBallBoxer* pBoxer) {
    if (pEntry->mUnk53 != 0 && pEntry->mUnk54 == 0) {
        for (s32 i = 0; i < 2; i++) {
            GuardGlove(pEntry, pBoxer->mpGloves[i]);
        }
        fn_802D75B4(pBoxer->mpHead, 0);
        fn_801C01C8(pEntry->mpHit, pBoxer->mpHead->mpHit, 1.0f);
        fn_801C0FF4(pBoxer->mpTrunk->mpHit, pEntry->mpHit, 0.0f);
    }
}

/**
 * @brief Puts a ball in play for a request
 */
// TODO(fork): 99.93% registers: the 1.0f of the inverse mass is loaded into f0, retail f2
extern "C" void fn_802FA180(RPBoxBallEntry* pEntry,
                            const RPBoxBallRequest* pRequest) {
    pEntry->mUnk44 = pRequest->mUnk0;
    pEntry->mUnk48 = pRequest->mUnk4;
    pEntry->mUnk4C = pRequest->mUnk8;
    pEntry->mUnk4D = pRequest->mUnk9;
    pEntry->mSide = pRequest->mSide;
    pEntry->mUnk4F = pRequest->mUnkB;

    pEntry->mpBody->unk0C();

    f32 mass = scBallParams[pEntry->mType].mMass;
    RPBoxBallBody* pBody = pEntry->mpBody;
    pBody->mMass = mass;
    pBody->mInvMass = 1.0f / mass;
    fn_801BA634(pEntry->mpBody, scBallParams[pEntry->mType].mRadius, 1.0f);

    f32 radius = 1.1f * scBallParams[pEntry->mType].mRadius;
    RPBoxBallHit* pHit = pEntry->mpHit;
    pHit->mUnk4 = 1;
    pHit->mUnk44 = radius;
    if (!(pHit->mFlags & 1)) {
        pHit->mUnk14.z = radius;
        pHit->mUnk14.y = radius;
        pHit->mUnk14.x = radius;
    }

    pEntry->mHitFlags = 0;
    pEntry->mUnk5C = 0.0f;
    pEntry->mState.Reset(ERPBoxBallEntryState_1);
    pEntry->mResult = 0;
    pEntry->mUnk52 = 0;
    pEntry->mUnk53 = 0;
    pEntry->mUnk54 = 0;

    s32 frameNum = 0;
    if (pEntry->mType == 3) {
        frameNum = 4;
    } else if (pEntry->mType == 5) {
        frameNum = 9;
    }

    pEntry->mAnmFrame = frameNum * RPUtlRandom::getF32();

    if (pEntry->mType == 3 || pEntry->mType == 5) {
        pEntry->mpModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_TexPat, 0,
                                              pEntry->mAnmFrame);
    }
}

/**
 * @brief Does nothing
 */
extern "C" void fn_802FA17C(void) {}

/**
 * @brief Judges a punch or a miss against this ball and pushes its body
 */
void RPBoxBallHit::unk1C(RPBoxBallHitBase* pOther,
                         const RPBoxBallContact* pContact, f32 scale) {
    RPBoxBallHitData* pData = pOther->mpData;

    nw4r::math::VEC3 pos = mPos + *pContact->mpOffset;
    nw4r::math::VEC3 force = pContact->mForce * scale;

    switch (pData->mKind) {
    case 0: {
        f32 speed = PSVECMag(mpEntry->mpBody->mVelocity);
        if (speed > 0.0f) {
            nw4r::math::VEC3 dir =
                mpEntry->mpBody->mVelocity * (1.0f / speed);
            nw4r::math::VEC3 punch = pContact->mForce * scale;

            f32 power = PSVECMag(punch);
            if (power > 0.0f) {
                nw4r::math::VEC3Scale(&punch, &punch, 1.0f / power);
                f32 dot = nw4r::math::VEC3Dot(&dir, &punch);

                f32 rate;
                if (dot <= -1.0f) {
                    rate = 0.0f;
                } else if (dot >= -0.1f) {
                    rate = 1.0f;
                } else {
                    rate = (dot - -1.0f) / 0.9f;
                }

                mpEntry->mUnk5C = 1.0f - rate;
                if (mpEntry->mUnk5C > 0.0f) {
                    mpEntry->mHitFlags |= 1;
                    static_cast<RPBoxBallHitSource*>(pData->mpOwner)->mFlags |=
                        8;
                }
            }
        }
        break;
    }
    case 1:
        mpEntry->mHitFlags |= 2;
        break;
    }

    const RPBoxBallParam& rParam = scBallParams[mpEntry->mType];
    fn_801B9EC0(mpEntry->mpBody, force, pos, rParam.mUnk18, rParam.mUnk1C,
                rParam.mUnk20, rParam.mUnk24, rParam.mUnk28);
}
