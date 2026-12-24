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

extern const f32 lbl_80390E08[3] = {12.0f, 30.0f, 50.0f};
extern const RPBoxBallThrowTable lbl_80390E14 = {
    {3.0f, 2.0f, 1.0f, 16.0f, 8.0f, 2.0f, 0.0f},
    {{0.1f, 4, 0, 1000, 200},
     {0.3f, 4, 0, 600, 200},
     {0.45f, 4, 0, 400, 100},
     {0.6f, 4, 0, 200, 100}},
};
extern const RPBoxBallThrowPattern lbl_80390E60 = {
    {0.0f, 0.1f, 0.1f, 1.0f, 0.1f, -1.0f, 1.0f, 0.0f},
    {2, 1, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
     1, 0, 2, 1, 0, 0, 0, 0, 0, 1},
};

// Extern Functions

extern "C" void fn_802F7378(void* p);
extern "C" void fn_802F74B4(void* p);
struct Unk802F8EC0;
extern "C" s32 fn_802F8EC0(Unk802F8EC0* pObj) DECOMP_DONT_INLINE;
struct Unk802F8B78;
extern "C" Unk802F8B78* fn_802F8B78(Unk802F8B78* pObj, void* pOwner, u8 id);
extern "C" void fn_801B9EC0(RPBoxBallBody* pBody,
                            const nw4r::math::VEC3& rForce,
                            const nw4r::math::VEC3& rPos, f32 a, f32 b, f32 c,
                            f32 d, f32 e);

extern "C" void* fn_802F9EC0(void* p, int freeFlag) DECOMP_DONT_INLINE;
extern "C" void fn_802F9F00(void* p) DECOMP_DONT_INLINE;
extern "C" void fn_802F9F0C(void* p) DECOMP_DONT_INLINE;
extern "C" RPBoxBallUnk64* fn_802FD228(RPBoxBallUnk64* pObj,
                                       RPBoxBallBody* pBodyA,
                                       RPBoxBallBody* pBodyB) DECOMP_DONT_INLINE;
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
extern const RPBoxBallParam lbl_80390FE8[];
extern const RPBoxBallSoundIds lbl_80391228;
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
                       : lbl_80390FE8[pEntry->mType].mDamp;
        RPBoxBallBody* pBody = pEntry->mpBody;
        nw4r::math::VEC3Scale(&pBody->mVelocity, &pBody->mVelocity, damp);
        nw4r::math::VEC3Scale(&pBody->mRotSpeed, &pBody->mRotSpeed,
                              lbl_80390FE8[pEntry->mType].mRotDamp);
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

extern const RPBoxBallLevel lbl_80391118[];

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

extern const u16 lbl_80391208[2][8];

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
// TODO(fork): 97.78% registers: retail addresses the parameter, level and cue tables from one base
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
            if (score > lbl_80391118[mLevel].mUnkA &&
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
            if (timer >= lbl_80391208[0][mUnk33C] / mUnk338) {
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
                f32 cue = lbl_80391208[1][mUnk33C] / mUnk338;
                if (timer - lbl_804BDC30 <= cue && cue < timer) {
                    for (int i = 0; i < 2; i++) {
                        if (mpNextEntries[i] != NULL) {
                            mpNextEntries[i]->mUnk52 = 1;
                        }
                    }
                }
                moveHands = true;
            }

            if (!(mUnk20[0] & 1) && timer >= 34.0f / mUnk338) {
                mUnk20[0] |= 1;
                fn_802ED6C0(lbl_804BF958->mpSound, 9, -1);
            }
        }
        break;
    case ERPBoxBallManagerState_4:
        if (timer >= mUnk32C + lbl_80391118[mLevel].mUnk8) {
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

        const RPBoxBallParam& rParam = lbl_80390FE8[pEntry->mType];
        fn_801BA284(pEntry->mpBody, &vec, rParam.mUnk10, rParam.mUnk14, 1.0f);
    }
}

/**
 * @brief Chooses the next pattern of the level
 */
extern "C" void fn_802FB494(RPBoxBallManager* pObj) {
    s32 kind;

    if (RPUtlRandom::getF32() < 0.7f) {
        kind = lbl_80391118[pObj->mLevel].mKind;
    } else {
        kind = lbl_80391118[pObj->mLevel].mOtherKind;
    }

    if (lbl_80391118[pObj->mLevel].mRate > RPUtlRandom::getF32()) {
        if (RPUtlRandom::getF32() < 0.5f) {
            kind = 4;
        } else {
            kind = 5;
        }
    }

    for (int i = 0; i < 4; i++) {
        pObj->mSlots[i].mKind = 0;
        pObj->mSlots[i].mTimer = 1.0f;
        pObj->mSlots[i].mSpeed = lbl_80391118[pObj->mLevel].mSpeed;
    }

    int i = 0;
    bool more = true;
    for (; more && i < 4; i++) {
        RPBoxBallSlot& rSlot = pObj->mSlots[i];
        rSlot.mTimer = lbl_80391118[pObj->mLevel].mTimer;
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
    pObj->mUnk32C = (wait - lbl_80391208[0][pObj->mUnk33C]) / pObj->mUnk338;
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
// TODO(fork): 87.22% registers, plus one block that only a fake spelling would close. Retail keeps the
// parameter table base in a callee-saved register and reuses it for the type-indexed read as well; a
// table-pointer local measures worse (111 differing instructions against 96) and spelling the case-2
// reference as the array subscript drops to 86.49%. The multiply order in the case-1 position sum, the
// declaration order of that block and where the timer local first appears all stay at 96, so what is
// left is the allocator's register choice. Retail also scales the remaining fraction by the constant
// one in mForce.z before adding the scaled part, which rule R17 refuses, so that block stays open.
extern "C" void fn_802FA794(RPBoxBallEntry* pEntry) {
    const RPBoxBallParam& rParam = lbl_80390FE8[6];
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
        f32 k = 0.8f * ((f32)(-b) * lbl_80390FE8[pEntry->mType].mRadius);
        RPBoxBallManager* pOwner = pEntry->mpOwner;
        nw4r::math::VEC3 pos;

        pos.x = pOwner->mDir[pEntry->mSide].x * k + pOwner->mPos[pEntry->mSide].x;
        pos.y = pOwner->mDir[pEntry->mSide].y * k + pOwner->mPos[pEntry->mSide].y;
        pos.z = pOwner->mDir[pEntry->mSide].z * k + pOwner->mPos[pEntry->mSide].z;
        pEntry->mpBody->mPos = pos;

        pEntry->mUnk53 = 0;
        return;
    }
    case 2: {
        if (0.0f != timer) {
            break;
        }

        pEntry->mpBody->mPos.x =
            5.0f * (0.5f + ((f32)(s32)pEntry->mUnk4C - 2.5f)) + rParam.mMass;
        pEntry->mpBody->mPos.y =
            1.5f * (0.5f + ((f32)(s32)pEntry->mUnk4D - 0.5f)) + rParam.mRadius;
        pEntry->mpBody->mPos.z = rParam.mDamp;

        PSMTXMultVec(lbl_804BF958->mpCamera->mpView->mMtx,
                     pEntry->mpBody->mPos, pEntry->mpBody->mPos);

        pEntry->mpBody->mForce.y = rParam.mUnk10;

        f32 t = pEntry->mUnk48;
        pEntry->mpBody->mForce.z =
            rParam.mUnk14 * (1.35f * t + (1.0f - t));

        pEntry->mpBody->mTorque.x =
            2.0f * (rParam.mUnk18 * (RPUtlRandom::getF32() - 0.5f));
        pEntry->mpBody->mTorque.y =
            2.0f * (rParam.mUnk1C * (RPUtlRandom::getF32() - 0.5f));
        pEntry->mpBody->mTorque.z =
            2.0f * (rParam.mUnk20 * (RPUtlRandom::getF32() - 0.5f));

        pEntry->mState.mNextState = ERPBoxBallEntryState_2;
        pEntry->mUnk53 = 1;
        break;
    }
    default:
        return;
    }

    if (pEntry->mResult == 0 && IsPastLine(pEntry->mpBody->mPos.z)) {
        pEntry->mResult = 3;
        RPBoxBallManager* pOwner = pEntry->mpOwner;
        if (pOwner->mState.mState != ERPBoxBallManagerState_5 && pOwner->mState.mNextState != ERPBoxBallManagerState_5) {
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
            RPBoxBallSoundIds ids = lbl_80391228;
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
        f32 scale = lbl_80390FE8[pEntry->mType].mRadius;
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

    f32 mass = lbl_80390FE8[pEntry->mType].mMass;
    RPBoxBallBody* pBody = pEntry->mpBody;
    pBody->mMass = mass;
    pBody->mInvMass = 1.0f / mass;
    fn_801BA634(pEntry->mpBody, lbl_80390FE8[pEntry->mType].mRadius, 1.0f);

    f32 radius = 1.1f * lbl_80390FE8[pEntry->mType].mRadius;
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
// Not const: retail copies it one byte at a time, yet keeps it in .sdata2
DECL_SECTION(".sdata2") static GXColor scBoxColor = {0x91, 0x7D, 0x73, 0xFF};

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

    const RPBoxBallParam& rParam = lbl_80390FE8[mpEntry->mType];
    fn_801B9EC0(mpEntry->mpBody, force, pos, rParam.mUnk18, rParam.mUnk1C,
                rParam.mUnk20, rParam.mUnk24, rParam.mUnk28);
}

extern "C" void fn_802F9F40(void* p) {
    fn_802F9F0C((u8*)p - 0x10);
}

extern "C" void fn_802F9F38(void* p) {
    fn_802F9F00((u8*)p - 0x10);
}

extern "C" void fn_802F9F30(void* p) {
    fn_802F8EC0((Unk802F8EC0*)((u8*)p - 0x10));
}

extern "C" void fn_802F9F28(void* p, int freeFlag) {
    fn_802F9EC0((u8*)p - 4, freeFlag);
}

extern "C" void fn_802F9F20(void* p) {
    fn_802F74B4((u8*)p - 4);
}

extern "C" void fn_802F9F18(void* p) {
    fn_802F7378((u8*)p - 4);
}

/**
 * @brief Sets the state at 0x3C to 1
 */
extern "C" void fn_802F9F0C(void* p) {
    RPBoxBallState3CView* pObj = (RPBoxBallState3CView*)p;
    pObj->mState = 1;
}
extern "C" void fn_802F9F00(void* p) {
    RPBoxBallState3CView* pObj = (RPBoxBallState3CView*)p;
    pObj->mState = 2;
}
DECOMP_DELETING_DTOR(fn_802F9EC0)

/**
 * @brief Sets the state at 0x3C to 2
 */
DECOMP_DELETING_DTOR(fn_802F9E80)
DECOMP_DELETING_DTOR(fn_802F9E40)
DECOMP_DELETING_DTOR(fn_802F9E00)

/**
 * @brief Constructor; creates the four objects the box scene draws
 */
Unk803C98D0::Unk803C98D0() : mColor(scBoxColor) {
    for (int i = 0; i < 4; i++) {
        void* p = ::operator new(0x110);
        if (p != NULL) {
            p = fn_802F8B78((Unk802F8B78*)p, this, i);
        }
        mpUnk20[i] = static_cast<RPBoxBallThrower*>(p);
    }
}

// Extern Functions
extern "C" void* fn_801C1314(void* pObj, s32 arg);
struct Unk802F8D5C;
extern "C" void fn_802F8D5C(Unk802F8D5C* pObj,
                            void* pArg) DECOMP_DONT_INLINE;
extern "C" u8 lbl_803C1720[];
extern "C" u8 lbl_803C9920[];
extern "C" u8 lbl_803C9978[];

/**
 * @brief Object constructed by fn_802F8B78
 */
struct Unk802F8B78 {
    void* unk0;             // at 0x0
    void* unk4;             // at 0x4
    u8 unk8;                // at 0x8
    u8 pad9[0x3];           // at 0x9
    void* unkC;             // at 0xC
    u8 pad10[0x28 - 0x10];   // at 0x10
    RPGrpShadowTexture* unk28; // at 0x28
    s32 unk2C;              // at 0x2C
    s32 unk30;              // at 0x30
    s32 unk34;              // at 0x34
    s32 unk38;              // at 0x38
    f32 unk3C;              // at 0x3C
    f32 unk40;              // at 0x40
    s32 unk44;              // at 0x44
    void* unk48;            // at 0x48
    void* unk4C[2];         // at 0x4C
    void* unk54;            // at 0x54
    u8 pad58[0x88 - 0x58];   // at 0x58
    void* unk88;            // at 0x88
};

// Extern Functions
extern "C" void fn_802F7C84(void* pObj);
extern "C" void fn_802F85E8(void* pObj);
extern "C" void fn_802F8A30(void* pObj);
extern "C" s32 fn_801C0D90(void* pObj, void* pOut);
extern "C" void fn_802DFEDC(s32 arg0, void* pObj);
extern "C" void fn_801C0F28(void* pObjA, void* pObjB, f32 a);

// Extern Data
struct Unk804C53F8 {
    f32 unk0; // at 0x0
    f32 unk4; // at 0x4
};
extern Unk804C53F8 lbl_804C53F8;

// Forward declarations
struct Unk802F8ED4Sub88;

/**
 * @brief Object operated on by fn_802F8EC0
 */
struct Unk802F8EC0 {
    u8 pad00[0x38]; // at 0x00
    u32 unk38;      // at 0x38
};

/**
 * @brief Sub-object operated on by fn_802F8ED4
 */
struct Unk802F8ED4Sub30 {
    u8 pad00[0x88];          // at 0x00
    Unk802F8ED4Sub88* unk88; // at 0x88
};

/**
 * @brief Sub-object operated on by fn_802F8ED4
 */
struct Unk802F8ED4Sub88 {
    u8 pad00[0x68]; // at 0x00
    f32 unk68;      // at 0x68
    f32 unk6C;      // at 0x6C
    f32 unk70;      // at 0x70
};

/**
 * @brief Object operated on by fn_802F8ED4
 */
struct Unk802F8ED4 {
    u8 pad00[0x30];           // at 0x00
    Unk802F8ED4Sub30* unk30; // at 0x30
};

/**
 * @brief Entry of the array walked by fn_802F9404 and fn_802F9474
 */
struct Unk802F9404Entry {
    u8 pad00[0x2C]; // at 0x00
    s32 unk2C;      // at 0x2C
    s32 unk30;      // at 0x30
    u8 pad34[0x54]; // at 0x34
    void* unk88;    // at 0x88
};

/**
 * @brief Object operated on by fn_802F9404 and fn_802F9474
 */
struct Unk802F9404 {
    u8 pad00[0x20];                // at 0x00
    Unk802F9404Entry* unk20[4];   // at 0x20
    Unk802F9404Entry* unk30;      // at 0x30
};

extern "C" void fn_801C1220(void* pObj, u8 index, f32* pVec, f32 a);
extern u8 lbl_803C9958[];

struct Unk802F8D5CVtbl {
    u8 pad00[0xC];        // at 0x0
    void (*unk0C)(void*); // at 0xC
};

/**
 * @brief Element created by fn_802F8D5C
 */
struct Unk802F8D5CSub {
    u8 unk0;               // at 0x0
    u8 unk1;               // at 0x1
    u8 pad02[0x4 - 0x2];   // at 0x2
    s32 unk4;              // at 0x4
    f32 unk8;              // at 0x8
    f32 unkC;              // at 0xC
    f32 unk10;             // at 0x10
    f32 unk14;             // at 0x14
    f32 unk18;             // at 0x18
    f32 unk1C;             // at 0x1C
    u8 pad20[0x24 - 0x20];  // at 0x20
    f32 unk24;             // at 0x24
    f32 unk28;             // at 0x28
    f32 unk2C;             // at 0x2C
    f32 unk30;             // at 0x30
    f32 unk34;             // at 0x34
    f32 unk38;             // at 0x38
    u8 pad3C[0x40 - 0x3C];  // at 0x3C
    s32 unk40;             // at 0x40
    u8 pad44[0x5C - 0x44];  // at 0x44
    Unk802F8D5CVtbl* unk5C; // at 0x5C
    void* unk60;           // at 0x60
    void* unk64;           // at 0x64
    u8 unk68;              // at 0x68
};

struct Unk802F8D5CSlot {
    Unk802F8D5CSub* unk0;  // at 0x0
    u8 pad04[0x3C - 0x04]; // at 0x4
};

struct Unk802F8D5CSubPolyBase {
    u8 pad00[0x5C];
};

struct Unk802F8D5CSubPoly : Unk802F8D5CSubPolyBase {
    virtual void V0();
    virtual void V1();
};

struct Unk802F8D5C {
    u8 pad00[0xE8];         // at 0x0
    u8 unkE8;               // at 0xE8
    u8 padE9[0xEC - 0xE9];  // at 0xE9
    Unk802F8D5CSlot* unkEC; // at 0xEC
};

struct Unk802F8F10Color {
    u8 pad00[0x34]; // at 0x00
    u8 unk34;       // at 0x34
    u8 unk35;       // at 0x35
    u8 unk36;       // at 0x36
    u8 unk37;       // at 0x37
};

struct Unk802F8F10Sub {
    u8 pad00[0x68]; // at 0x00
    f32 unk68;      // at 0x68
    u8 pad6C[0x4];  // at 0x6C
    f32 unk70;      // at 0x70
};

struct Unk802F8F10Entry {
    u8 pad00[0x0C];            // at 0x00
    Unk802F8F10Color* unk0C;   // at 0x0C
    u8 pad10[0x28 - 0x10];     // at 0x10
    RPGrpShadowTexture* unk28; // at 0x28
    s32 unk2C;                 // at 0x2C
    u8 pad30[0x88 - 0x30];     // at 0x30
    Unk802F8F10Sub* unk88;     // at 0x88
    u8 pad8C[0xA8 - 0x8C];     // at 0x8C
    f32 unkA8;                 // at 0xA8
    u8 padAC[0xB8 - 0xAC];     // at 0xAC
    f32 unkB8;                 // at 0xB8
};

struct Unk802F8F10 {
    u8 pad00[0x20];              // at 0x00
    Unk802F8F10Entry* unk20[4]; // at 0x20
};

//! Blends one color channel from a base color
//! fabricated
static inline f32 MixChannel(f32 base, f32 t, f32 channel, f32 blend) {
    return (base * t) + (channel * blend);
}

//! Draws the shadow of one entry
//! fabricated
static inline void DrawShadow(Unk802F8F10Entry* pEntry) {
    s32 flag = (pEntry->unk2C != 0) && (pEntry->unk2C != 1);
    if (flag) {
        nw4r::math::MTX34 mtx;
        GXColor color;
        f32 scale = 80.0f;

        PSMTXScale(mtx, scale, 1.0f, scale);
        Unk802F8F10Sub* pSub = pEntry->unk88;
        PSMTXTransApply(mtx, mtx, pSub->unk68, 0.1f, pSub->unk70);

        f32 blend = pEntry->unkB8 * (1.0f - pEntry->unkA8);
        f32 t = 1.0f - blend;

        color.r = MixChannel(255.0f, t, pEntry->unk0C->unk34, blend);
        color.g = MixChannel(255.0f, t, pEntry->unk0C->unk35, blend);
        color.b = MixChannel(255.0f, t, pEntry->unk0C->unk36, blend);
        color.a = pEntry->unk0C->unk37;

        pEntry->unk28->DrawQuad(mtx, color);
    }
}

// Extern Functions

/**
 * @brief Actor operated on by fn_802F9260
 */
struct Unk802F9260Actor {
    u8 pad00[0x144];          // at 0x000 (non-polymorphic base)
    u8 pad144[0x154 - 0x144]; // at 0x144 (vptr is 4 bytes)
    u32 unk154;              // at 0x154
};

/**
 * @brief Non-polymorphic base of the actor, ending at the vptr
 */
struct Unk802F9260ActorBase {
    u8 pad00[0x144]; // at 0x000
};

/**
 * @brief Polymorphic view of the actor: the vptr sits at 0x144
 */
class Unk802F9260ActorPoly : public Unk802F9260ActorBase {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12(s32 arg);
    virtual s32 V13();
};

/**
 * @brief Owner of the actors used by fn_802F9260
 */
struct Unk802F9260Owner {
    u8 pad00[0xE8];             // at 0x00
    Unk802F9260Actor* unkE8[2]; // at 0xE8
};

//! Lets one actor block the entry
//! fabricated
static inline void HitActor(Unk802F9404Entry* pEntry, Unk802F9260Actor* pActor) {
    fn_802D0C84((RPBoxBallGlove*)pActor, 0);
    if (((Unk802F9260ActorPoly*)pActor)->V13() != 0) {
        for (s32 k = 0; k < 4; k++) {
            if (fn_801C0FF4((RPBoxBallHit*)pEntry->unk88,
                            (RPBoxBallHit*)pActor->unk154, 0.5f) != 0) {
                ((Unk802F9260ActorPoly*)pActor)->V12(0x400);
            }
        }
    }
}

//! Collides one entry with both of the owner's actors
//! fabricated
static inline void HitEntry(Unk802F9404Entry* pEntry, Unk802F9260Owner* pOwner) {
    s32 flag = (pEntry->unk2C != 0) && (pEntry->unk2C != 1);
    if (flag) {
        for (s32 j = 0; j < 2; j++) {
            HitActor(pEntry, pOwner->unkE8[j]);
        }
    }
}

extern "C" void fn_803126B8(Unk80311DB8* pObj, s32 mode);
extern "C" void fn_80312790(Unk80311DB8* pObj, f32 max, f32 value);
extern "C" void fn_80311DB8(Unk80311DB8* pObj, f32 scale);
extern "C" s32 fn_802D98BC(RPBoxBallReferee* pObj, s32 kind);
extern "C" void fn_802F77C8(RPBoxBallThrower* pObj, const RPBoxBallThrow* pThrow);
extern "C" void fn_802F87DC(RPBoxBallThrower* pObj);

/**
 * @brief Destructor
 */
Unk803C98D0::~Unk803C98D0() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802F9C94() {}

struct Unk802F9BE8Owner {
    u8 pad00[0x20];            // at 0x00
    void* unk20[4];            // at 0x20
    u8 pad30[0xA0 - 0x30];      // at 0x30
    Unk80311DB8* unkA0;        // at 0xA0
};

extern "C" void fn_802F9BE8(Unk802F9BE8Owner* pObj) {
    for (s32 i = 0; i < 4; i++) {
        fn_802F8A30(pObj->unk20[i]);
    }
    pObj->unkA0 = new Unk80311DB8;
    pObj->unkA0->unk20(0, 1);
}

struct Unk802F9AC0Entry {
    u8 pad00[0x28]; // at 0x00
    void* unk28;    // at 0x28
    s32 unk2C;      // at 0x2C
    s32 unk30;      // at 0x30
    s32 unk34;      // at 0x34
    s32 unk38;      // at 0x38
    f32 unk3C;      // at 0x3C
    f32 unk40;      // at 0x40
    s32 unk44;      // at 0x44
    u8 pad48[0x9C - 0x48]; // at 0x48
    f32 unk9C;      // at 0x9C
    u8 padA0[0xA4 - 0xA0]; // at 0xA0
    f32 unkA4;      // at 0xA4
    f32 unkA8;      // at 0xA8
};

struct Unk802F9AC0 {
    u8 pad00[0x20];             // at 0x00
    Unk802F9AC0Entry* unk20[4]; // at 0x20
    s32 unk30;                  // at 0x30
    u8 pad34[0x38 - 0x34];       // at 0x34
    s32 unk38;                  // at 0x38
    s32 unk3C;                  // at 0x3C
    s32 unk40;                  // at 0x40
    s32 unk44;                  // at 0x44
    f32 unk48;                  // at 0x48
    f32 unk4C;                  // at 0x4C
    s32 unk50;                  // at 0x50
    u8 pad54[0x58 - 0x54];       // at 0x54
    s32 unk58;                  // at 0x58
    s32 unk5C;                  // at 0x5C
    s32 unk60;                  // at 0x60
    s32 unk64;                  // at 0x64
    f32 unk68;                  // at 0x68
    f32 unk6C;                  // at 0x6C
    s32 unk70;                  // at 0x70
    u8 pad74[0x78 - 0x74];       // at 0x74
    s32 unk78;                  // at 0x78
    u16 unk7C;                  // at 0x7C
    u16 unk7E;                  // at 0x7E
    u8 pad80[0xA0 - 0x80];       // at 0x80
    void* unkA0;                // at 0xA0
    u16 unkA4;                  // at 0xA4
};

class IUnk802F9AC0 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
};

//! Puts one entry back to its initial state
//! fabricated
static inline void InitEntry(Unk802F9AC0Entry* pEntry) {
    pEntry->unk38 = -1;
    pEntry->unk34 = -1;
    pEntry->unk40 = 0.0f;
    pEntry->unk3C = 0.0f;
    pEntry->unk44 = 0;
    pEntry->unk30 = 0;
    pEntry->unk2C = 0;
    pEntry->unkA4 = 1.0f;
    pEntry->unk9C = 1.0f;
    pEntry->unkA8 = 1.0f;
    RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathShadowTexture()->SetTexture(
        (RPGrpShadowTexture*)pEntry->unk28);
}

/**
 * @brief Resets the entries and the object
 */
// TODO(fork): 97.30% scheduling: retail loads unkA0 above the trailing stores
extern "C" void fn_802F9AC0(Unk802F9AC0* pObj) {
    for (s32 i = 0; i < 4; i++) {
        InitEntry(pObj->unk20[i]);
    }
    pObj->unk30 = 0;
    pObj->unk44 = -1;
    pObj->unk40 = -1;
    pObj->unk4C = 0.0f;
    pObj->unk48 = 0.0f;
    pObj->unk50 = 0;
    pObj->unk3C = 0;
    pObj->unk38 = 0;
    pObj->unk7E = 0;
    pObj->unk78 = 0;
    pObj->unk64 = -1;
    pObj->unk60 = -1;
    pObj->unk6C = 0.0f;
    pObj->unk68 = 0.0f;
    pObj->unk70 = 0;
    pObj->unk5C = 0;
    pObj->unk58 = 0;
    ((IUnk802F9AC0*)pObj->unkA0)->V7();
    pObj->unkA4 = 0;
    pObj->unk7C = 0;
}

/**
 * @brief Updates the throwers and the life display for one frame
 */
// TODO(fork): 91.47% registers, on a data split. Retail holds one base pointer to lbl_80390DF0, whose
// members at +0x18, +0x24 and +0x70 are the three table objects this file defines separately, and
// spends three more callee-saved registers in the thrower search loop because of it. Naming that one
// base here would move a definition owned by RPBox_802FD228.cpp, which this ticket may not change.
// Flipping either float compare, a named zero local and a named cheer timer measure the same or worse.
extern "C" void fn_802F94E8(Unk803C98D0* pObj) {
    pObj->mStateA.Calc(lbl_804BDC30);

    switch (pObj->mStateA.mState) {
    case ERPBoxBallGameState_0:
    case ERPBoxBallGameState_2:
        if (0.0f == pObj->mStateA.mTimer) {
            fn_803126B8(pObj->mpLife, 0);
            pObj->mpCurrent = NULL;
        }
        break;
    case ERPBoxBallGameState_1:
        if (pObj->mpCurrent != NULL) {
            if (pObj->mTimerA4 != 0 && --pObj->mTimerA4 == 0) {
                fn_803126B8(pObj->mpLife, 0);
            }

            f32 max = lbl_80390E08[pObj->mpCurrent->mKind];
            f32 value = pObj->mpCurrent->mUnk9C / max;
            f32 next = pObj->mpCurrent->mUnkA0 / max;
            if (next - value > 0.0f) {
                fn_80312790(pObj->mpLife, next, value);
                pObj->mTimerA4 = 120;
            }

            if (pObj->mpCurrent->mState.mState == ERPBoxState_3 ||
                pObj->mpCurrent->IsFree()) {
                pObj->mpCurrent = NULL;
                fn_803126B8(pObj->mpLife, 0);
            }
        } else {
            switch (pObj->mLevel) {
            case 0:
                if (pObj->mServeCount > 4) {
                    pObj->mLevel = 1;
                }
                break;
            case 1:
                if (pObj->mServeCount > 9) {
                    pObj->mLevel = 2;
                }
                break;
            case 2:
                if (pObj->mServeCount > 14) {
                    pObj->mLevel = 3;
                }
                break;
            case 3:
                break;
            }

            s32 level = pObj->mLevel;
            if (pObj->mpCurrent == NULL) {
                for (s32 i = 0; i < 4; i++) {
                    if (pObj->mpUnk20[i]->IsFree()) {
                        const RPBoxBallThrowLevel& rLevel =
                            lbl_80390E14.mLevels[level];
                        RPBoxBallThrow info;

                        info.mUnk4 =
                            rLevel.mRate *
                            (6.0f * (2.0f * (RPUtlRandom::getF32() - 0.5f)));
                        info.mUnk0 =
                            rLevel.mMin + rLevel.mVary * RPUtlRandom::getF32();
                        info.mUnk2 = rLevel.mWait +
                                     rLevel.mWaitVary * RPUtlRandom::getF32();
                        info.mKind = lbl_80390E60.mKinds[pObj->mUnk7C % 44];

                        fn_802F77C8(pObj->mpUnk20[i], &info);
                        pObj->mpCurrent = pObj->mpUnk20[i];
                        break;
                    }
                }
            }
        }
        break;
    }

    nw4r::math::VEC2 pos(70.0f, 64.0f);
    pObj->mpLife->unk30(lbl_804BF958->mpUnkC0, &pos, 10.0f);
    fn_80311DB8(pObj->mpLife, 1.0f);
    pObj->mpLife->unk28(true);

    RPBoxBallReferee* pReferee = lbl_804BF958->mpCamera->mpReferee;
    if (pObj->mStateB.mTimer > 30.0f) {
        if (fn_802D98BC(pReferee, 0x11)) {
            pObj->mStateB.mNextState = ERPBoxBallCheerState_1;
        } else if (pReferee->mUnk3DC >= 120.0f) {
            pObj->mStateB.mNextState = ERPBoxBallCheerState_3;
        }
    }

    pObj->mStateB.Calc(lbl_804BDC30);

    switch (pObj->mStateB.mState) {
    case ERPBoxBallCheerState_0:
        break;
    case ERPBoxBallCheerState_1:
        if (pObj->mStateB.mTimer >= 120.0f) {
            pObj->mStateB.mNextState = ERPBoxBallCheerState_0;
        }
        break;
    case ERPBoxBallCheerState_2:
        break;
    case ERPBoxBallCheerState_3:
        if (pObj->mStateB.mTimer >= 60.0f && pReferee->mUnk3DC <= 60.0f) {
            pObj->mStateB.mNextState = ERPBoxBallCheerState_2;
        }
        break;
    }

    for (s32 i = 0; i < 4; i++) {
        fn_802F87DC(pObj->mpUnk20[i]);
    }
}
/**
 * @brief Does nothing
 */
extern "C" void fn_802F94E4() {}

/**
 * @brief Updates the four entries at 0x20
 */
extern "C" void fn_802F9474(Unk802F9404* pObj) {
    for (s32 i = 0; i < 4; i++) {
        Unk802F9404Entry* pEntry = pObj->unk20[i];
        s32 flag = (pEntry->unk2C != 0) && (pEntry->unk2C != 1);
        if (flag) {
            fn_802F85E8(pEntry);
        }
    }
}

/**
 * @brief Updates the four entries at 0x20
 */
extern "C" void fn_802F9404(Unk802F9404* pObj) {
    for (s32 i = 0; i < 4; i++) {
        Unk802F9404Entry* pEntry = pObj->unk20[i];
        s32 flag = (pEntry->unk2C != 0) && (pEntry->unk2C != 1);
        if (flag) {
            fn_802F7C84(pEntry);
        }
    }
}

/**
 * @brief Destroys the object and frees it when requested
 */

extern "C" void fn_802F9354(Unk802F9404* pObj, s32 arg1) {
    s32 flag2;
    for (s32 i = 0; i < 4; i++) {
        Unk802F9404Entry* pEntry = pObj->unk20[i];
        s32 state = pEntry->unk2C;
        s32 flag = 0;
        if (state != 0 && state != 1) {
            flag = 1;
        }
        if (flag != 0) {
            flag2 = 0;
            if (state == 4 || pEntry->unk30 == 4 || state == 3) {
                flag2 = 1;
            }
            if (flag2 != 0) {
                fn_802DFEDC(arg1, pEntry->unk88);
            }
        }
    }
}

/**
 * @brief Updates the active entries
 */
// TODO(fork): 98.77% registers: only the callee-saved registers of the locals differ
extern "C" void fn_802F9260(Unk802F9404* pObj, Unk802F9260Owner* pOwner) {
    s32 i;
    for (i = 0; i < 4; i++) {
        HitEntry(pObj->unk20[i], pOwner);
    }
}

/**
 * @brief Compares each pair of live entries
 */
extern "C" void fn_802F917C(Unk802F9404* pObj) {
    for (s32 i = 0; i < 4; i++) {
        Unk802F9404Entry* pEntry = pObj->unk20[i];
        s32 flag = (pEntry->unk2C != 0) && (pEntry->unk2C != 1);
        if (flag && pEntry != pObj->unk30) {
            for (s32 j = i + 1; j < 4; j++) {
                Unk802F9404Entry* pOther = pObj->unk20[j];
                s32 flag2 = (pOther->unk2C != 0) && (pOther->unk2C != 1);
                if (flag2 && pOther != pObj->unk30) {
                    fn_801C0F28(pObj->unk20[i]->unk88, pOther->unk88, 0.5f);
                }
            }
        }
    }
}

extern "C" void fn_802F90D0(Unk802F9404* pObj) {
    Unk802F9404Entry* pEntry;
    for (s32 i = 0; i < 4; i++) {
        pEntry = pObj->unk20[i];
        s32 flag = (pEntry->unk2C != 0) && (pEntry->unk2C != 1);
        if (flag) {
            f32 sp8[6];
            if (fn_801C0D90(pEntry->unk88, sp8) != 0) {
                fn_801BA284((RPBoxBallBody*)pEntry->unk88, (nw4r::math::VEC3*)sp8,
                            lbl_804C53F8.unk0, lbl_804C53F8.unk4, 1.0f);
            }
        }
    }
}

/**
 * @brief Draws the four entries at 0x20
 */
// TODO(fork): 97.63% registers: retail keeps `pObj` in r29 as a cursor and the entry in r28 (ours moves
// the argument to r28 late), and the blend weight uses f1/f2 the other way round
extern "C" void fn_802F8F10(Unk802F8F10* pObj) {
    s32 i;
    for (i = 0; i < 4; i++) {
        DrawShadow(pObj->unk20[i]);
    }
}

/**
 * @brief Does nothing
 */
extern "C" void fn_802F8F0C() {}

/**
 * @brief Copies the three values at 0x68..0x70 into the output
 */
extern "C" s32 fn_802F8ED4(Unk802F8ED4* pObj, f32* pOut) {
    if (pObj->unk30 != NULL) {
        Unk802F8ED4Sub88* pSub = pObj->unk30->unk88;
        pOut[0] = pSub->unk68;
        pOut[1] = pSub->unk6C;
        pOut[2] = pSub->unk70;
        return 1;
    }
    return 0;
}

/**
 * @brief Tests whether the value at 0x38 is 2
 */
extern "C" s32 fn_802F8EC0(Unk802F8EC0* pObj) {
    return pObj->unk38 == 2;
}

/**
 * @brief Destroys the object and frees it when requested
 */
extern "C" void* fn_802F8E80(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void fn_802F8D5C(Unk802F8D5C* pObj, void* pArg) {
    f32 value = 0.0f;
    for (s32 i = 0; i < pObj->unkE8; i++) {
        Unk802F8D5CSub* pSub = (Unk802F8D5CSub*)::operator new(0x6C);
        if (pSub != NULL) {
            pSub->unk0 = 0;
            pSub->unk1 = 1;
            pSub->unk4 = 0;
            pSub->unk8 = value;
            pSub->unkC = value;
            pSub->unk10 = value;
            pSub->unk14 = value;
            pSub->unk18 = value;
            pSub->unk1C = value;
            pSub->unk38 = value;
            pSub->unk34 = value;
            pSub->unk30 = value;
            pSub->unk2C = value;
            pSub->unk28 = value;
            pSub->unk24 = value;
            pSub->unk40 = 0;
            pSub->unk60 = pObj;
            pSub->unk64 = pArg;
            pSub->unk68 = i;
            pSub->unk5C = (Unk802F8D5CVtbl*)lbl_803C9958;
        }
        pObj->unkEC[i].unk0 = pSub;
        pObj->unkEC[i].unk0->unk40 = i;
        ((Unk802F8D5CSubPoly*)pObj->unkEC[i].unk0)->V1();

        f32 vec[3];
        vec[0] = value;
        vec[1] = value;
        vec[2] = value;
        fn_801C1220(pObj, (u8)i, vec, value);
    }
}

/**
 * @brief Constructs the object
 */
// TODO(fork): 96.30% registers: the loop keeps a walking pointer where retail
// adds i * 4 to the object, and the two blur parameter stack slots are in the
// other order.
extern "C" Unk802F8B78* fn_802F8B78(Unk802F8B78* pObj, void* pArg, u8 arg2) {
    pObj->unk0 = lbl_803C9920;
    pObj->unk4 = lbl_803C9920 + 0x1C;
    pObj->unk8 = arg2;
    pObj->unkC = pArg;
    pObj->unk48 = lbl_803C9978;
    pObj->unk30 = -1;
    pObj->unk38 = -1;
    pObj->unk34 = -1;
    pObj->unk2C = -1;
    pObj->unk40 = 0.0f;
    pObj->unk3C = 0.0f;
    pObj->unk44 = 0;

    void* p = ::operator new(0x10C);
    if (p != NULL) {
        p = fn_801C1314(p, 4);
    }
    pObj->unk88 = p;
    fn_802F8D5C((Unk802F8D5C*)pObj->unk88, pObj);

    void* q = ::operator new(0xE8);
    if (q != NULL) {
        *(void**)((u8*)q + 0xE4) = lbl_803C1720;
    }
    pObj->unk54 = q;

    for (s32 i = 0; i < 2; i++) {
        void* r = ::operator new(0x64);
        if (r != NULL) {
            r = fn_802FD228((RPBoxBallUnk64*)r, (RPBoxBallBody*)pObj->unk88,
                            (RPBoxBallBody*)pObj->unk54);
        }
        pObj->unk4C[(u32)i] = r;
    }

    pObj->unk28 = new RPGrpShadowTexture(0x40, 1, 4);
    pObj->unk28->InitList();
    pObj->unk28->SetLightDir(nw4r::math::VEC3(0.0f, -1.0f, 0.0f));
    pObj->unk28->SHORT_0x70 |= 2;
    pObj->unk28->mUnk74 = 1.2f;
    pObj->unk28->SetBlurRadius(0.5f, 2.0f);

    return pObj;
}
