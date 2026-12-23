#ifndef RP_BOX_BALL_H
#define RP_BOX_BALL_H
#include <Pack/types_pack.h>

#include <nw4r/math/math_types.h>
#include <revolution/MTX.h>

#include <Pack/RPUtility/RPUtlDebugStub1Obj.h>
#include <Pack/RPSports/RPBoxScene/RPBoxState.h>
#include <Pack/RPUtility/RPUtlState.h>
#include <revolution/GX.h>

//! @addtogroup rp_box
//! @{

/**
 * @brief Boxing ball sub-object of 0x3C bytes, vtable pointer at 0x8
 *
 * TODO(fork): placeholder name. The unit's data holds three vtables of this
 * shape (lbl_803C9B08, lbl_803C9B20, lbl_803C9B38): a deleting destructor, an
 * empty slot, a reset method that stores the angle at 0x4 and the identity
 * matrix at 0xC, and the shared base slot fn_802F56A4. The class is not named
 * in symbols.txt, and its vtable is stored by the constructor because there is
 * no declaration of the real class.
 */
class RPBoxBallUnk3C {
public:
    u32 mUnk0;      // at 0x0
    f32 mUnk4;      // at 0x4
    void* mpUnkVtbl; // at 0x8
    Mtx mMtx;       // at 0xC
};

/**
 * @brief Boxing ball sub-object of 0xB4 bytes, vtable pointer at 0x8
 *
 * TODO(fork): placeholder name; the constructor fn_803000BC is allocated 0xB4
 * bytes by its caller. Its reset method fn_80300050 clears the fields at
 * 0xC..0x20 and the three matrices. The vtable is stored by hand for the same
 * reason as RPBoxBallUnk3C.
 */
class RPBoxBallUnkB4 {
public:
    u32 mUnk0;                 // at 0x0
    f32 mUnk4;                 // at 0x4
    void* mpUnkVtbl;           // at 0x8
    f32 mUnkC;                 // at 0xC
    s8 mUnk10;                 // at 0x10
    char unk11[0x14 - 0x11];    // at 0x11
    f32 mUnk14;                // at 0x14
    f32 mUnk18;                // at 0x18
    f32 mUnk1C;                // at 0x1C
    f32 mUnk20;                // at 0x20
    Mtx mMtx24;                // at 0x24
    Mtx mMtx54;                // at 0x54
    Mtx mMtx84;                // at 0x84
};

class RPSysEffect;
class RPGrpModel;
struct RPUtlCollisionGrid;
struct RPUtlCollisionTri;

/**
 * @brief View of the object whose state word sits at 0x3C
 *
 * TODO(fork): placeholder name; the function is reached through the adjustor
 * thunks at 0x803C9910, a secondary base at +0x10. The class is not named in
 * symbols.txt.
 */
struct RPBoxBallState3CView {
    char unk00[0x3C]; // at 0x0
    u32 mState;      // at 0x3C
};

/**
 * @brief Data of the frame-counted state machine shared by this unit's objects
 *
 * TODO(fork): placeholder name.
 */
struct RPBoxBallStateBase {
    s32 mState;      // at 0x0
    s32 mNextState;  // at 0x4
    s32 mPrevState;  // at 0x8
    s32 mLastState;  // at 0xC
    f32 mTimer;      // at 0x10
    f32 mPrevTimer;  // at 0x14
    s32 mCount;      // at 0x18

    void Reset(s32 state) {
        mLastState = -1;
        mPrevState = -1;
        mPrevTimer = 0.0f;
        mTimer = 0.0f;
        mCount = 0;
        mNextState = state;
        mState = state;
    }

    void Calc(f32 step) {
        mPrevTimer = mTimer;
        if (mNextState != -1) {
            if (mNextState != mState) {
                mPrevState = mState;
                mState = mNextState;
            }
            mNextState = -1;
        }

        if (mState != mPrevState) {
            mLastState = mPrevState;
            mPrevTimer = 0.0f;
            mTimer = 0.0f;
            mCount = 0;
        } else {
            mTimer += step;
        }
        mPrevState = mState;
    }
};

/**
 * @brief State machine whose vtable is still stored by hand
 *
 * TODO(fork): placeholder name; the owners' constructors are written as free
 * functions.
 */
struct RPBoxBallStateRaw : public RPBoxBallStateBase {
    void* mpUnkVtbl; // at 0x1C
};

/**
 * @brief Frame-counted state machine (0x20 bytes, vtable at 0x1C)
 *
 * TODO(fork): placeholder name. The unit holds one vtable for each use
 * (lbl_803C9984, lbl_803C9990, lbl_803C9A58, lbl_803C9A64), so this is a
 * template; the parameter only tells the uses apart (fabricated).
 */
template <int N>
class RPBoxBallState : public RPBoxBallStateBase {
public:
    RPBoxBallState() {
        mState = mPrevState = mLastState = mNextState = -1;
        mTimer = mPrevTimer = 0.0f;
        mCount = 0;
    }
    virtual ~RPBoxBallState() {} // at 0x8
};

//! State of one ball
// fabricated: only the values are known
enum ERPBoxBallEntryState {
    ERPBoxBallEntryState_None = -1,
    ERPBoxBallEntryState_0 = 0,
    ERPBoxBallEntryState_1 = 1,
    ERPBoxBallEntryState_2 = 2,

    ERPBoxBallEntryState_ForceS32 = 0x7FFFFFFF
};

//! State of the ball manager
// fabricated: only the values are known
enum ERPBoxBallManagerState {
    ERPBoxBallManagerState_None = -1,
    ERPBoxBallManagerState_0 = 0,
    ERPBoxBallManagerState_1 = 1,
    ERPBoxBallManagerState_2 = 2,
    ERPBoxBallManagerState_3 = 3,
    ERPBoxBallManagerState_4 = 4,
    ERPBoxBallManagerState_5 = 5,

    ERPBoxBallManagerState_ForceS32 = 0x7FFFFFFF
};

//! State of the throwing game (Unk803C98D0::mStateA)
// fabricated: only the values are known
enum ERPBoxBallGameState {
    ERPBoxBallGameState_None = -1,
    ERPBoxBallGameState_0 = 0,
    ERPBoxBallGameState_1 = 1,
    ERPBoxBallGameState_2 = 2,

    ERPBoxBallGameState_ForceS32 = 0x7FFFFFFF
};

//! State of the referee reaction (Unk803C98D0::mStateB)
// fabricated: only the values are known
enum ERPBoxBallCheerState {
    ERPBoxBallCheerState_None = -1,
    ERPBoxBallCheerState_0 = 0,
    ERPBoxBallCheerState_1 = 1,
    ERPBoxBallCheerState_2 = 2,
    ERPBoxBallCheerState_3 = 3,

    ERPBoxBallCheerState_ForceS32 = 0x7FFFFFFF
};

/**
 * @brief Second base of the ball objects (vtable pointer at 0xC)
 *
 * TODO(fork): placeholder name.
 */
class RPBoxBallGame {
public:
    f32 mScore;       // at 0x0
    u16 mMissCount;   // at 0x4
    u16 mHitCount;    // at 0x6
    u16 mServeCount;  // at 0x8
    char unk0A[0x2];  // at 0xA

    virtual ~RPBoxBallGame() {} // at 0x8
    virtual void unkGame0C();   // at 0xC
    virtual void unkGame10();   // at 0x10
    virtual int unkGame14();    // at 0x14
};

class Unk80311DB8;
class Unk803C98D0;
class RPBoxBallBody;
class RPBoxRope;
struct RPBoxBallUnk64;

/**
 * @brief What fn_802F77C8 puts into a thrower (0xC bytes)
 *
 * TODO(fork): placeholder name.
 */
struct RPBoxBallThrow {
    u16 mUnk0;  // at 0x0
    u16 mUnk2;  // at 0x2
    f32 mUnk4;  // at 0x4
    s32 mKind;  // at 0x8
};

/**
 * @brief Point of the chain at 0xBC of a thrower (0x1C bytes)
 *
 * TODO(fork): placeholder name.
 */
struct RPBoxBallThrowerEntry {
    nw4r::math::VEC3 mPos;   // at 0x0
    nw4r::math::VEC3 mUnk0C; // at 0xC
    f32 mUnk18;              // at 0x18
};

/**
 * @brief One of the four objects the box scene throws (0x110 bytes)
 *
 * TODO(fork): placeholder name; the class belongs to fn_802F8B78.
 */
struct RPBoxBallThrower {
    char unk00[0xC];            // at 0x0
    Unk803C98D0* mpOwner;       // at 0xC
    char unk10[0x2C - 0x10];    // at 0x10
    RPBoxStateRaw mState;       // at 0x2C
    RPBoxBallUnk64* mUnk4C[2];  // at 0x4C
    RPBoxBallBody* mUnk54;      // at 0x54
    char unk58[0x88 - 0x58];    // at 0x58
    RPBoxRope* mpBody;          // at 0x88
    u16 mUnk8C;                 // at 0x8C
    u16 mUnk8E;                 // at 0x8E
    f32 mUnk90;                 // at 0x90
    s32 mKind;                  // at 0x94
    s32 mUnk98;                 // at 0x98
    f32 mUnk9C;                 // at 0x9C
    f32 mUnkA0;                 // at 0xA0
    f32 mUnkA4;                 // at 0xA4
    f32 mUnkA8;                 // at 0xA8
    char unkAC[0xB8 - 0xAC];    // at 0xAC
    f32 mUnkB8;                 // at 0xB8
    RPBoxBallThrowerEntry mEntries[3]; // at 0xBC

    bool IsFree() const {
        return mState.GetState() == ERPBoxState_0 &&
               mState.mNextState == ERPBoxState_None;
    }

    bool IsActive() const {
        bool flag = false;
        if (mState.mState != ERPBoxState_4 &&
            mState.mNextState != ERPBoxState_4) {
            flag = true;
        }
        bool active = false;
        if (flag && mState.mState != ERPBoxState_3) {
            active = true;
        }
        return active;
    }
};

/**
 * @brief Throw parameters of one level (0xC bytes)
 */
struct RPBoxBallThrowLevel {
    f32 mRate; // at 0x0
    u16 mMin;  // at 0x4
    u16 mVary; // at 0x6
    u16 mWait; // at 0x8
    u16 mWaitVary; // at 0xA
};

struct RPBoxBallThrowTable {
    f32 mUnk0[7];                   // at 0x0
    RPBoxBallThrowLevel mLevels[4]; // at 0x1C
};

struct RPBoxBallThrowPattern {
    f32 mUnk0[8];    // at 0x0
    s32 mKinds[46];  // at 0x20
};

/**
 * @brief Boxing object whose vtable is lbl_803C98D0 (0xA8 bytes)
 *
 * RPBoxBall.cpp holds its constructor, RPBox_802F8B78.cpp its destructor.
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
class Unk803C98D0 : public Unk803C18A0, public RPBoxBallGame {
public:
    Unk803C98D0();
    virtual ~Unk803C98D0(); // at 0x8

    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24

    //! RPBoxBallGame overrides
    virtual void unkGame0C(); // at 0xC
    virtual void unkGame10(); // at 0x10
    virtual int unkGame14();  // at 0x14

    RPBoxBallThrower* mpUnk20[4];  // at 0x20
    RPBoxBallThrower* mpCurrent;   // at 0x30
    GXColor mColor;                // at 0x34
    RPUtlState<ERPBoxBallGameState> mStateA;     // at 0x38
    RPUtlState<ERPBoxBallCheerState> mStateB;     // at 0x58
    s32 mLevel;                    // at 0x78
    u16 mUnk7C;                    // at 0x7C
    char unk7E[0xA0 - 0x7E];       // at 0x7E
    Unk80311DB8* mpLife;           // at 0xA0
    u16 mTimerA4;                  // at 0xA4
    char unkA6[0xA8 - 0xA6];       // at 0xA6
};

/**
 * @brief Simulated body of a ball (0xE8 bytes, vtable at 0xE4)
 *
 * TODO(fork): placeholder name; the class belongs to another unit.
 */
class RPBoxBallBody {
public:
    f32 mMass;                  // at 0x0
    char unk04[0x34 - 0x4];     // at 0x4
    f32 mInvMass;               // at 0x34
    char unk38[0x68 - 0x38];    // at 0x38
    nw4r::math::VEC3 mPos;      // at 0x68
    nw4r::math::VEC3 mVelocity; // at 0x74
    nw4r::math::VEC3 mRotSpeed; // at 0x80
    nw4r::math::VEC3 mForce;    // at 0x8C
    nw4r::math::VEC3 mTorque;   // at 0x98
    Quaternion mRot;            // at 0xA4
    nw4r::math::VEC3 mUnkB4;    // at 0xB4
    char unkC0[0xE4 - 0xC0];    // at 0xC0

    virtual void unk08();               // at 0x8
    virtual void unk0C();               // at 0xC
    virtual void unk10(f32 step);       // at 0x10
    virtual void unk14();               // at 0x14
    virtual void unk18(nw4r::math::MTX34* pMtx); // at 0x18

    void SetMass(f32 mass) {
        mMass = mass;
        mInvMass = 1.0f / mass;
    }
};

/**
 * @brief Collision shape base (vtable at 0x5C)
 *
 * TODO(fork): placeholder name; the class belongs to another unit, which holds
 * the virtuals at 0x10..0x18.
 */
class RPBoxBallHitBase {
public:
    RPBoxBallHitBase()
        : mFlags(0),
          mUnk1(1),
          mUnk4(0),
          mPos(0.0f, 0.0f, 0.0f),
          mUnk14(0.0f, 0.0f, 0.0f) {
        mUnk24.x = mUnk24.y = mUnk24.z = mUnk30.x = mUnk30.y = mUnk30.z = 0.0f;
        mpData = NULL;
    }

    u8 mFlags;                 // at 0x0
    u8 mUnk1;                  // at 0x1
    s32 mUnk4;                 // at 0x4
    nw4r::math::VEC3 mPos;     // at 0x8
    nw4r::math::VEC3 mUnk14;   // at 0x14
    s32 mUnk20;                // at 0x20
    nw4r::math::VEC3 mUnk24;   // at 0x24
    nw4r::math::VEC3 mUnk30;   // at 0x30
    void* mpUnk3C;             // at 0x3C
    struct RPBoxBallHitData* mpData; // at 0x40
    // 0x44 is a scalar extent for a sphere, a plane vector (three words) for a
    // plane and a collision grid pointer for a grid-walking shape;
    // fn_801C01C8 reads it as the first two, fn_801BFEA8 as the last.
    union {
        f32 mUnk44;                 // at 0x44
        RPUtlCollisionGrid* mpGrid; // at 0x44
    };
    f32 mUnk48;                // at 0x48
    f32 mUnk4C;                // at 0x4C
    char unk50[0x5C - 0x50];   // at 0x50

    virtual ~RPBoxBallHitBase(); // at 0x8
    virtual void unk0C();        // at 0xC
    virtual void unk10();        // at 0x10
    virtual void unk14(const nw4r::math::VEC3& rDelta,
                       nw4r::math::VEC3& rSep); // at 0x14
    virtual s32 unk18(RPBoxBallHitBase* pOther, RPUtlCollisionTri* pTri,
                      f32 dist, const nw4r::math::VEC3* pFace); // at 0x18
    virtual void unk1C(RPBoxBallHitBase* pOther,
                       const struct RPBoxBallContact* pContact,
                       f32 scale); // at 0x1C
};

struct RPBoxBallEntry;
class RPBoxBallManager;

/**
 * @brief Data the collision shape of a ball points to (0x10 bytes)
 *
 * TODO(fork): placeholder name.
 */
struct RPBoxBallHitData {
    s32 mKind;               // at 0x0
    u16 mId;                 // at 0x4
    u8 mUnk6;                // at 0x6
    u16 mUnk8;               // at 0x8
    void* mpOwner; // at 0xC
};

/**
 * @brief Contact the collision system hands to a shape
 *
 * TODO(fork): placeholder name.
 */
struct RPBoxBallContact {
    s32 mHit;                  // at 0x0
    nw4r::math::VEC3 mNormal;   // at 0x4
    nw4r::math::VEC3 mForce;    // at 0x10
    nw4r::math::VEC3* mpOffset; // at 0x1C
};

/**
 * @brief Flags of the object behind a punching shape
 *
 * TODO(fork): placeholder name.
 */
struct RPBoxBallHitSource {
    char unk00[0x4];  // at 0x0
    s32 mUnk4;        // at 0x4
    char unk08[0x39 - 0x8]; // at 0x8
    u8 mUnk39;        // at 0x39
    char unk3A[0x44 - 0x3A]; // at 0x3A
    u32 mFlags;       // at 0x44
};

/**
 * @brief Collision shape of a ball (0x64 bytes)
 *
 * TODO(fork): placeholder name.
 */
class RPBoxBallHit : public RPBoxBallHitBase {
public:
    RPBoxBallHit(RPBoxBallEntry* pEntry);

    virtual ~RPBoxBallHit(); // at 0x8
    virtual void unk0C();    // at 0xC
    virtual void unk1C(RPBoxBallHitBase* pOther,
                       const struct RPBoxBallContact* pContact,
                       f32 scale); // at 0x1C

    RPBoxBallEntry* mpEntry; // at 0x60
};

/**
 * @brief Collision shape of one thrower entry (0x6C bytes)
 *
 * TODO(fork): placeholder name; fn_802F8D5C creates four of them per thrower.
 */
class RPBoxBallThrowerHit : public RPBoxBallHitBase {
public:
    RPBoxBallBody* mpBody;      // at 0x60
    RPBoxBallThrower* mpOwner;  // at 0x64
    u8 mIndex;                  // at 0x68
};

/**
 * @brief One ball of the ball manager (0x60 bytes)
 *
 * TODO(fork): placeholder name.
 */
struct RPBoxBallEntry {
    RPBoxBallEntry(u8 id, RPBoxBallManager* pOwner)
        : mId(id), mType(0), mpOwner(pOwner), mpModel(NULL), mpShadow(NULL) {
        mpHit = new RPBoxBallHit(this);
        mpBody = new RPBoxBallBody;
    }

    u8 mId;                   // at 0x0
    s32 mType;                // at 0x4
    RPBoxBallManager* mpOwner; // at 0x8
    u8 mAnmFrame;             // at 0xC
    RPGrpModel* mpModel;      // at 0x10
    RPGrpModel* mpShadow;     // at 0x14
    RPBoxBallBody* mpBody;    // at 0x18
    RPSysEffect* mpEffect;    // at 0x1C
    RPBoxBallHit* mpHit;      // at 0x20
    RPUtlState<ERPBoxBallEntryState> mState; // at 0x24
    s16 mUnk44;               // at 0x44
    f32 mUnk48;               // at 0x48
    u8 mUnk4C;                // at 0x4C
    u8 mUnk4D;                // at 0x4D
    u8 mSide;                 // at 0x4E
    u8 mUnk4F;                // at 0x4F
    u16 mHitFlags;            // at 0x50
    u8 mUnk52;                // at 0x52
    u8 mUnk53;                // at 0x53
    u8 mUnk54;                // at 0x54
    s32 mResult;              // at 0x58
    f32 mUnk5C;               // at 0x5C

    bool IsFlying() const {
        return mState.GetState() == ERPBoxBallEntryState_1 ||
               mState.GetState() == ERPBoxBallEntryState_2;
    }
    bool IsUsed() const {
        return IsFlying() || mState.mNextState == ERPBoxBallEntryState_1;
    }
};

/**
 * @brief Request for the next ball, one for each side
 *
 * TODO(fork): placeholder name.
 */
struct RPBoxBallRequest {
    s16 mUnk0;  // at 0x0
    f32 mUnk4;  // at 0x4
    u8 mUnk8;   // at 0x8
    u8 mUnk9;   // at 0x9
    u8 mSide;   // at 0xA
    u8 mUnkB;   // at 0xB
};

/**
 * @brief Timed event of a ball pattern
 *
 * TODO(fork): placeholder name.
 */
struct RPBoxBallSlot {
    s32 mKind;  // at 0x0
    f32 mTimer; // at 0x4
    f32 mSpeed; // at 0x8
};

/**
 * @brief Owner of the 0x80 balls
 *
 * TODO(fork): placeholder name; the vtable is stored in this unit's data
 * (0x803C99E8).
 */
class RPBoxBallManager : public Unk803C18A0, public RPBoxBallGame {
public:
    RPBoxBallManager();
    virtual ~RPBoxBallManager(); // at 0x8

    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20

    u8 mUnk20[0x24 - 0x20];          // at 0x20
    RPBoxBallEntry* mpEntries[0x80]; // at 0x24
    RPUtlState<ERPBoxBallManagerState> mState;        // at 0x224
    u8 mLevel;                       // at 0x244
    char unk245[0x248 - 0x245];      // at 0x245
    RPBoxBallSlot mSlots[4];         // at 0x248
    RPBoxBallRequest mRequests[2];   // at 0x278
    RPBoxBallEntry* mpNextEntries[2]; // at 0x290
    Mtx mMtx[2];                     // at 0x298
    nw4r::math::VEC3 mPos[2];        // at 0x2F8
    nw4r::math::VEC3 mDir[2];        // at 0x310
    u8 mUnk328;                      // at 0x328
    u16 mTimer32A;                   // at 0x32A
    u16 mUnk32C;                     // at 0x32C
    u16 mNextEntry;                  // at 0x32E
    f32 mUnk330;                     // at 0x330
    u16 mUnk334;                     // at 0x334
    u16 mSoundTimer;                 // at 0x336
    f32 mUnk338;                     // at 0x338
    union {
        s32 mUnk33C;                 // at 0x33C
        s32 mKind;                   // at 0x33C
    };
    u8 mUnk340;                      // at 0x340
};

/**
 * @brief Parameters of one kind of punch (0x38 bytes)
 *
 * TODO(fork): placeholder name.
 */
struct RPBoxBallPunchParam {
    f32 mUnk0;                  // at 0x0
    f32 mUnk4;                  // at 0x4
    f32 mUnk8;                  // at 0x8
    f32 mUnkC;                  // at 0xC
    f32 mUnk10;                 // at 0x10
    f32 mUnk14;                 // at 0x14
    f32 mUnk18;                 // at 0x18
    f32 mHeightLow;             // at 0x1C
    f32 mHeightHigh;            // at 0x20
    f32 mAngleALow;             // at 0x24
    f32 mAngleAHigh;            // at 0x28
    f32 mAngleBLow;             // at 0x2C
    f32 mAngleBHigh;            // at 0x30
    f32 mUnk34;                 // at 0x34
};

/**
 * @brief Cubic Hermite segment (0x1C bytes)
 *
 * TODO(fork): placeholder name.
 */
struct RPBoxBallCurve {
    f32 mStart;        // at 0x0
    f32 mStartValue;   // at 0x4
    f32 mStartSlope;   // at 0x8
    f32 mEnd;          // at 0xC
    f32 mEndValue;     // at 0x10
    f32 mEndSlope;     // at 0x14
    char unk18[0x1C - 0x18]; // at 0x18

    f32 Calc(f32 x) const {
        f32 offset = x - mStart;
        f32 t = offset / (mEnd - mStart);
        f32 square = t * t;
        f32 diff = square - t;
        return ((t + t) * diff - square) * (mStartValue - mEndValue) +
               mStartValue -
               offset * (t * mStartSlope -
                         (mEndSlope * diff +
                          (mStartSlope * diff + mStartSlope)));
    }
};

/**
 * @brief Curves of the punch, static objects of this unit
 *
 * TODO(fork): placeholder name; the gaps are the destructor records between
 * the objects.
 */
struct RPBoxBallCurveTable {
    char unk0[0xC];                      // at 0x0
    RPBoxBallCurve mPushBlend;           // at 0xC
    char unk28[0x34 - 0x28];             // at 0x28
    RPBoxBallCurve mPushRate;            // at 0x34
    char unk50[0x5C - 0x50];             // at 0x50
    RPBoxBallCurve mHold;                // at 0x5C
    char unk78[0x84 - 0x78];             // at 0x78
    RPBoxBallCurve mPushOffset;          // at 0x84
    char unkA0[0xE8 - 0xA0];             // at 0xA0
    RPBoxBallCurve mBlend[8];            // at 0xE8
    char unk1C8[0x1D8 - 0x1C8];          // at 0x1C8
    RPBoxBallCurve mOffsetPhase[8];      // at 0x1D8
    char unk2B8[0x2C8 - 0x2B8];          // at 0x2B8
    RPBoxBallCurve mOffset[6];           // at 0x2C8
};

struct RPBoxBallPunch;

/**
 * @brief Receiver of a punch
 *
 * TODO(fork): placeholder name.
 */
class RPBoxBallPunchTarget {
public:
    virtual void unk08(); // at 0x8
    virtual int unk0C(RPBoxBallPunch* pOwner, RPBoxBallPunchParam* pParam,
                      f32 power, f32 time); // at 0xC
};

/**
 * @brief Puncher object that owns the state and the effect parameters
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt. Its
 * two vtable pointers (0x20 and 0x140) are stored by hand.
 */
struct RPBoxBallPunch {
    u32 mUnk0;                        // at 0x0
    RPBoxStateRaw mState;         // at 0x4
    s32 mKind;                        // at 0x24
    f32 mUnk28;                       // at 0x28
    nw4r::math::VEC3 mAxis;           // at 0x2C
    char unk38[0x44 - 0x38];          // at 0x38
    nw4r::math::VEC3 mUnk44;          // at 0x44
    nw4r::math::VEC3 mUnk50;          // at 0x50
    nw4r::math::VEC3 mUnk5C;          // at 0x5C
    f32 mUnk68;                       // at 0x68
    f32 mUnk6C;                       // at 0x6C
    f32 mUnk70;                       // at 0x70
    f32 mUnk74;                       // at 0x74
    u16 mUnk78;                       // at 0x78
    nw4r::math::MTX34 mMtx;           // at 0x7C
    f32 mUnkAC;                       // at 0xAC
    f32 mUnkB0;                       // at 0xB0
    nw4r::math::VEC3 mUnkB4;          // at 0xB4
    nw4r::math::VEC3 mUnkC0;          // at 0xC0
    u16 mUnkCC;                       // at 0xCC
    f32 mUnkD0;                       // at 0xD0
    f32 mUnkD4;                       // at 0xD4
    f32 mUnkD8;                       // at 0xD8
    f32 mUnkDC;                       // at 0xDC
    f32 mUnkE0;                       // at 0xE0
    f32 mUnkE4;                       // at 0xE4
    f32 mUnkE8;                       // at 0xE8
    f32 mUnkEC;                       // at 0xEC
    f32 mUnkF0;                       // at 0xF0
    f32 mUnkF4;                       // at 0xF4
    f32 mUnkF8;                       // at 0xF8
    f32 mUnkFC;                       // at 0xFC
    f32 mUnk100;                      // at 0x100
    f32 mUnk104;                      // at 0x104
    f32 mUnk108;                      // at 0x108
    u16 mFlags;                       // at 0x10C
    u16 mUnk10E;                      // at 0x10E
    u32 mMode;                        // at 0x110
    u32 mStrength;                    // at 0x114
    nw4r::math::VEC3 mUnk118;         // at 0x118
    nw4r::math::VEC3 mUnk124;         // at 0x124
    nw4r::math::VEC3 mUnk130;         // at 0x130
    RPBoxBallPunchTarget* mpTarget;   // at 0x13C
    void* mpUnkVtbl140;               // at 0x140
};

/**
 * @brief Object whose angle the frame eases towards a target
 *
 * TODO(fork): placeholder name; the fields of another unit's object that
 * fn_802FFE04 reads.
 */
struct RPBoxBallAngleArg {
    char unk00[0x148];         // at 0x0
    u32 mUnk148;               // at 0x148
    char unk14C[0x4D4 - 0x14C]; // at 0x14C
    s32 mUnk4D4;               // at 0x4D4
};

/**
 * @brief Damped spring between two bodies (0x64 bytes, vtable at 0x60)
 *
 * TODO(fork): placeholder name; allocated as 0x64 bytes by its caller and
 * initialised by fn_802FD228.
 */
struct RPBoxBallUnk64 {
    RPBoxBallBody* mpBody[2];       // at 0x0
    nw4r::math::VEC3 mOffset[2];    // at 0x8
    nw4r::math::VEC3 mPos[2];       // at 0x20
    nw4r::math::VEC3 mPrevPos[2];   // at 0x38
    f32 mLength;                    // at 0x50
    f32 mRestLength;                // at 0x54
    f32 mScale[2];                  // at 0x58
    void* mpUnk60;                  // at 0x60
};

/**
 * @brief View of the matrices at 0x4, 0x34 and 0x68
 *
 * TODO(fork): placeholder name; the owning class is not named in symbols.txt.
 */
struct RPBoxBallMtxView {
    u32 mUnk0;              // at 0x0
    Mtx mMtx4;              // at 0x4
    Mtx mMtx34;             // at 0x34
    f32 mUnk64;             // at 0x64
    Mtx mMtx68;             // at 0x68
};

/**
 * @brief Array element constructed by fn_802FFD24 (0x68 bytes)
 *
 * TODO(fork): placeholder name.
 */
struct RPBoxBallElem68 {
    RPBoxStateRaw mState;    // at 0x0
    nw4r::math::VEC3 mUnk20;     // at 0x20
    nw4r::math::VEC3 mUnk2C;     // at 0x2C
    nw4r::math::VEC3 mUnk38;     // at 0x38
    nw4r::math::VEC3 mUnk44;     // at 0x44
    f32 mUnk50;                  // at 0x50
    f32 mUnk54;                  // at 0x54
    f32 mUnk58;                  // at 0x58
    f32 mUnk5C;                  // at 0x5C
    f32 mUnk60;                  // at 0x60
    u16 mUnk64;                  // at 0x64
};

/**
 * @brief Object of 0xFC bytes holding two elements
 *
 * TODO(fork): placeholder name; constructed by fn_802FFC18.
 */
struct RPBoxBallUnkFC {
    RPBoxStateRaw mState;   // at 0x0
    RPBoxBallElem68 mElem[2];   // at 0x20
    u16 mUnkF0;                 // at 0xF0
    u16 mUnkF2;                 // at 0xF2
    u8 mUnkF4;                  // at 0xF4
    void* mpUnkVtbl;            // at 0xF8
};

/**
 * @brief Glove side that a ball can hit
 *
 * TODO(fork): placeholder name; the class belongs to another unit.
 */
class RPBoxBallGlove {
public:
    char unk00[0x144]; // at 0x0

    virtual void unk08();   // at 0x8
    virtual void unk0C();   // at 0xC
    virtual void unk10();   // at 0x10
    virtual void unk14();   // at 0x14
    virtual void unk18();   // at 0x18
    virtual void unk1C();   // at 0x1C
    virtual void unk20();   // at 0x20
    virtual void unk24();   // at 0x24
    virtual void unk28();   // at 0x28
    virtual void unk2C();   // at 0x2C
    virtual void unk30();   // at 0x30
    virtual void unk34();   // at 0x34
    virtual void unk38();   // at 0x38
    virtual bool IsHit();   // at 0x3C

    char unk148[0x154 - 0x148]; // at 0x148
    RPBoxBallHit* mpHit;        // at 0x154
};

/**
 * @brief Parts of a boxer's body that a ball can hit
 *
 * TODO(fork): placeholder names; only the collision shapes are read here.
 */
struct RPBoxBallHead {
    char unk00[0x270];   // at 0x0
    RPBoxBallHit* mpHit; // at 0x270
};

struct RPBoxBallTrunk {
    char unk00[0x4F4];   // at 0x0
    RPBoxBallHit* mpHit; // at 0x4F4
};

struct RPBoxBallBoxer {
    char unk00[0xE0];            // at 0x0
    RPBoxBallHead* mpHead;       // at 0xE0
    RPBoxBallTrunk* mpTrunk;     // at 0xE4
    RPBoxBallGlove* mpGloves[2]; // at 0xE8
};

/**
 * @brief Physics parameters of one kind of ball (0x2C bytes)
 *
 * TODO(fork): placeholder name.
 */
struct RPBoxBallParam {
    f32 mMass;     // at 0x0
    f32 mRadius;   // at 0x4
    f32 mDamp;     // at 0x8
    f32 mRotDamp;  // at 0xC
    f32 mUnk10;    // at 0x10
    f32 mUnk14;    // at 0x14
    f32 mUnk18;    // at 0x18
    f32 mUnk1C;    // at 0x1C
    f32 mUnk20;    // at 0x20
    f32 mUnk24;    // at 0x24
    f32 mUnk28;    // at 0x28
};

/**
 * @brief Ball pattern of one level (0x18 bytes)
 *
 * TODO(fork): placeholder name.
 */
struct RPBoxBallLevel {
    f32 mTimer;     // at 0x0
    f32 mSpeed;     // at 0x4
    u16 mUnk8;      // at 0x8
    u16 mUnkA;      // at 0xA
    f32 mRate;      // at 0xC
    s32 mKind;      // at 0x10
    s32 mOtherKind; // at 0x14
};

/**
 * @brief Views of the two objects added by fn_803001BC
 *
 * TODO(fork): placeholder names; the first holds a vector at 0x8, the second a
 * vector pointer at 0x1C.
 */
struct RPBoxBallVecAView {
    char unk00[0x8];        // at 0x0
    nw4r::math::VEC3 mVec;   // at 0x8
};

struct RPBoxBallVecBView {
    char unk00[0x1C];       // at 0x0
    nw4r::math::VEC3* mpVec; // at 0x1C
};

/**
 * @brief Parts of the scene that the ball reads
 *
 * TODO(fork): placeholder names; the classes belong to other units.
 */
struct RPBoxBallView {
    char unk00[0x11C]; // at 0x0
    Mtx mMtx;          // at 0x11C
};

struct RPBoxBallReferee {
    char unk00[0x3DC]; // at 0x0
    f32 mUnk3DC;       // at 0x3DC
};

struct RPBoxBallCamera {
    char unk00[0x414];            // at 0x0
    RPBoxBallReferee* mpReferee;  // at 0x414
    RPBoxBallView* mpView;        // at 0x418
};

struct RPBoxBallScene {
    char unk00[0x9C];          // at 0x0
    RPBoxBallCamera* mpCamera; // at 0x9C
    char unkA0[0xA4 - 0xA0];   // at 0xA0
    void* mpSound;             // at 0xA4
    char unkA8[0xC0 - 0xA8];   // at 0xA8
    class RPGrpView* mpUnkC0;  // at 0xC0
};

/**
 * @brief List that collects the models to draw
 *
 * TODO(fork): placeholder name.
 */
struct RPBoxBallModelList {
    char unk00[0x4];         // at 0x0
    u16 mNum;                // at 0x4
    char unk06[0x8 - 0x6];   // at 0x6
    RPGrpModel* mpModels[1]; // at 0x8
};

/**
 * @brief Sound ids, one for each kind of ball
 */
struct RPBoxBallSoundIds {
    s32 mIds[6]; // at 0x0
};

//! @}

#endif
