#ifndef RP_BOX_GLOVE_H
#define RP_BOX_GLOVE_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/IRPGrpModelCallback.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpShadowTexture.h>
#include <Pack/RPSports/RPBoxScene/RPBoxBody.h>
#include <Pack/RPSports/RPBoxScene/RPBoxState.h>
#include <Pack/RPUtility/RPUtlDebugStub1Obj.h>

#include <nw4r/math.h>
#include <Pack/RPUtility/RPUtlState.h>

//! @addtogroup rp_box
//! @{

// Forward declarations
class RPGrpScreen;
struct Unk80311040Owner;
struct UnkBoxTrail;

/**
 * @brief Camera pose (position, rotation and distance) the glove camera saves
 */
struct UnkBlock1C {
    nw4r::math::_VEC3 mPosition; // at 0x0
    nw4r::math::_VEC3 mRotation; // at 0xC
    f32 mDistance;               // at 0x18
};

/**
 * @brief Four-word block holding one hand's camera state
 */
struct UnkBlock10 {
    Vec unk00; // at 0x0
    f32 unk0C; // at 0xC
};

/**
 * @brief Blendable motion parameters
 */
struct UnkGloveParam {
    Vec mUnk00;  // at 0x0
    f32 mUnk0C;  // at 0xC
    f32 mUnk10;  // at 0x10
    u32 mUnk14;  // at 0x14
    u32 mUnk18;  // at 0x18
};

//! Arm of the boxer that a hand follows
struct UnkGloveArm {
    u8 unk00[0x38];  // at 0x0
    f32 mUnk38;      // at 0x38
    u8 unk3C[0x40 - 0x3C]; // at 0x3C
    f32 mUnk40;      // at 0x40
    f32 mUnk44;      // at 0x44
    f32 mUnk48;      // at 0x48
    f32 mUnk4C;      // at 0x4C
    u8 unk50[0x88 - 0x50]; // at 0x50
    f32 mUnk88;      // at 0x88
    f32 mUnk8C;      // at 0x8C
    u8 unk90[0x94 - 0x90]; // at 0x90
    f32 mUnk94;      // at 0x94
};

//! Object holding a tracked position
struct UnkPosHolder {
    u8 unk00[0x68];          // at 0x0
    nw4r::math::VEC3 mPos;   // at 0x68
};

//! Head and body of a boxer
typedef RPBoxHead UnkBoxHead;
typedef RPBoxTorso UnkBoxTorso;

//! Arm of a boxer
struct UnkBoxArm {
    u8 unk0[0x44 - 0x0];         // at 0x0
    u32 mUnk44;                  // at 0x44
    u8 unk48[0x64 - 0x48];       // at 0x48
    nw4r::math::MTX34 mUnk64;    // at 0x64
    u8 unk94[0x108 - 0x94];      // at 0x94
    nw4r::math::MTX34 mMtx;      // at 0x108
    u8 unk138[0x140 - 0x138];    // at 0x138
    UnkPosHolder* mpHolder;      // at 0x140

    // Only the slot at 0x40 is known; the vtable pointer sits at 0x144
    virtual void unk08();             // at 0x8
    virtual void unk0C();             // at 0xC
    virtual void unk10();             // at 0x10
    virtual void unk14();             // at 0x14
    virtual void unk18();             // at 0x18
    virtual void unk1C();             // at 0x1C
    virtual void unk20();             // at 0x20
    virtual void unk24();             // at 0x24
    virtual void unk28();             // at 0x28
    virtual void unk2C();             // at 0x2C
    virtual void unk30();             // at 0x30
    virtual void unk34();             // at 0x34
    virtual void unk38();             // at 0x38
    virtual void unk3C();             // at 0x3C
    virtual bool unk40(s32 kind);     // at 0x40

    //! Gets the timer that is zero while the arm is free
    f32 GetUnk4E4() const {
        return mUnk4E4;
    }

    u8 unk148[0x14C - 0x148];    // at 0x148
    s32 mUnk14C;                 // at 0x14C
    u8 unk150[0x158 - 0x150];    // at 0x150
    f32 mUnk158;                 // at 0x158
    u8 unk15C[0x21C - 0x15C];    // at 0x15C
    nw4r::math::VEC3 mUnk21C;    // at 0x21C
    u8 unk228[0x2B0 - 0x228];    // at 0x228
    RPBoxStateRaw mState;        // at 0x2B0
    u8 unk2D0[0x2F4 - 0x2D0];    // at 0x2D0
    s32 mUnk2F4;                 // at 0x2F4
    f32 mUnk2F8;                 // at 0x2F8
    u8 unk2FC[0x3C0 - 0x2FC];    // at 0x2FC
    f32 mUnk3C0;                 // at 0x3C0
    f32 mUnk3C4;                 // at 0x3C4
    u8 unk3C8[0x3D0 - 0x3C8];    // at 0x3C8
    f32 mUnk3D0;                 // at 0x3D0
    u8 unk3D4[0x3D8 - 0x3D4];    // at 0x3D4
    f32 mUnk3D8;                 // at 0x3D8
    u16 mUnk3DC;                 // at 0x3DC
    u8 unk3DE[0x3E0 - 0x3DE];    // at 0x3DE
    s32 mUnk3E0;                 // at 0x3E0
    s32 mUnk3E4;                 // at 0x3E4
    nw4r::math::VEC3 mUnk3E8;    // at 0x3E8
    u8 unk3F4[0x498 - 0x3F4];    // at 0x3F4
    nw4r::math::VEC3 mUnk498;    // at 0x498
    u8 unk4A4[0x4B0 - 0x4A4];    // at 0x4A4
    nw4r::math::VEC3 mUnk4B0;    // at 0x4B0
    nw4r::math::VEC3 mUnk4BC;    // at 0x4BC
    u8 unk4C8[0x4D4 - 0x4C8];    // at 0x4C8
    s32 mUnk4D4;                 // at 0x4D4
    u8 unk4D8[0x4E4 - 0x4D8];    // at 0x4D8
    f32 mUnk4E4;                 // at 0x4E4
    u8 unk4E8[0x544 - 0x4E8];    // at 0x4E8
    nw4r::math::MTX34 mUnk544;   // at 0x544
    u8 unk574[0x5A8 - 0x574];    // at 0x574
    nw4r::math::MTX34 mUnk5A8;   // at 0x5A8
    u8 unk5D8[0x5E0 - 0x5D8];    // at 0x5D8
    nw4r::math::MTX34 mUnk5E0;   // at 0x5E0
    u8 unk610[0x644 - 0x610];    // at 0x610
    nw4r::math::MTX34 mUnk644;   // at 0x644
    u8 unk674[0x680 - 0x674];    // at 0x674
    u32 mUnk680;                 // at 0x680
};

//! Leg of a boxer
struct UnkBoxLeg {
    u8 unk0[0x44 - 0x0];         // at 0x0
    u32 mUnk44;                  // at 0x44
    u8 unk48[0x64 - 0x48];       // at 0x48
    nw4r::math::MTX34 mUnk64;    // at 0x64
    u8 unk94[0x108 - 0x94];      // at 0x94
    nw4r::math::MTX34 mMtx;      // at 0x108
    u8 unk138[0x140 - 0x138];    // at 0x138
    RPBoxBallBody* mpHolder;     // at 0x140

    // Only the slots at 0x14 and 0x18 are known; the vtable pointer sits at 0x144
    virtual void unk08();             // at 0x8
    virtual void unk0C();             // at 0xC
    virtual void unk10();             // at 0x10
    virtual void unk14();             // at 0x14
    virtual void unk18();             // at 0x18
    virtual void unk1C();             // at 0x1C
    virtual void unk20();             // at 0x20
    virtual void unk24();             // at 0x24
    virtual void unk28();             // at 0x28
    virtual void unk2C();             // at 0x2C
    virtual void unk30();             // at 0x30
    virtual void unk34();             // at 0x34
    virtual void unk38();             // at 0x38
    virtual void unk3C();             // at 0x3C
    virtual bool unk40(s32 kind);     // at 0x40

    u8 unk148[0x198 - 0x148];    // at 0x148
    f32 mUnk198;                 // at 0x198
    u8 unk19C[0x1A4 - 0x19C];    // at 0x19C
    f32 mUnk1A4;                 // at 0x1A4
    u8 unk1A8[0x260 - 0x1A8];    // at 0x1A8
    nw4r::math::MTX34 mUnk260;   // at 0x260
    u8 unk290[0x2C4 - 0x290];    // at 0x290
    nw4r::math::MTX34 mUnk2C4;   // at 0x2C4
    u8 unk2F4[0x2FC - 0x2F4];    // at 0x2F4
    nw4r::math::MTX34 mUnk2FC;   // at 0x2FC
    u8 unk32C[0x360 - 0x32C];    // at 0x32C
    nw4r::math::MTX34 mUnk360;   // at 0x360
};

//! Position and matrices of a boxer's root
struct UnkBoxRoot {
    u8 unk00[0x4];               // at 0x0
    nw4r::math::MTX34 mMtx4;     // at 0x4
    nw4r::math::MTX34 mMtx;      // at 0x34
    nw4r::math::MTX34 mUnk64;    // at 0x64
    nw4r::math::MTX34 mUnk94;    // at 0x94
    u8 unkC4[0xD4 - 0xC4];       // at 0xC4
    nw4r::math::MTX34 mUnkD4;    // at 0xD4
    u8 unk104[0x170 - 0x104];    // at 0x104
    s32 mUnk170;                 // at 0x170
    u8 unk174[0x1D0 - 0x174];    // at 0x174
    f32 mUnk1D0;                 // at 0x1D0
    u8 unk1D4[0x260 - 0x1D4];    // at 0x1D4
    f32 mUnk260;                 // at 0x260
};

class RPBoxGlove;

//! Action a boxer is performing
struct UnkBoxAction {
    u8 unk00[0x4];            // at 0x0
    s32 mKind;                // at 0x4
    s32 mUnk08;               // at 0x8
    s32 mUnk0C;               // at 0xC
    s32 mUnk10;               // at 0x10
    f32 mUnk14;               // at 0x14
    f32 mUnk18;               // at 0x18
    s32 mUnk1C;               // at 0x1C
    u8 unk20[0x24 - 0x20];    // at 0x20
    s32 mStep;                // at 0x24
    s32 mUnk28;               // at 0x28
    s32 mUnk2C;               // at 0x2C
    s32 mUnk30;               // at 0x30
    f32 mTimer;               // at 0x34
    f32 mUnk38;               // at 0x38
    s32 mUnk3C;               // at 0x3C
    u8 unk40[0x48 - 0x40];    // at 0x40
    u16 mUnk48;               // at 0x48
    u16 mUnk4A;               // at 0x4A
    s16 mNumFrames;           // at 0x4C
    u8 unk4E[0x50 - 0x4E];    // at 0x4E
    f32 mFrame;               // at 0x50
    f32 mUnk54;               // at 0x54
    f32 mUnk58;               // at 0x58
};

//! Condition of a boxer
struct UnkBoxCondition {
    u8 unk00[0x10]; // at 0x0
    f32 mDamage;    // at 0x10
};

//! Opponent state a hit reaction reads
struct UnkBoxReactionA {
    u8 unk00[0x58]; // at 0x0
    u32 mKind;      // at 0x58
};

//! Opponent state a dodge reaction reads
struct UnkBoxReactionB {
    u8 unk00[0x33C]; // at 0x0
    u32 mKind;       // at 0x33C
};

//! Guard state of a boxer
struct UnkBoxGuard {
    u8 unk00[0xC]; // at 0x0
    f32 mUnkC;     // at 0xC
};

//! Figures of a boxer's fighting strength
struct UnkBoxStrength {
    u8 unk00[0x8];           // at 0x0
    f32 mUnk8;               // at 0x8
    f32 mUnkC;               // at 0xC
    u8 unk10[0x14 - 0x10];   // at 0x10
    f32 mUnk14;              // at 0x14
    u8 unk18[0x1C - 0x18];   // at 0x18
    f32 mUnk1C;              // at 0x1C
    u8 unk20[0x2C - 0x20];   // at 0x20
    f32 mUnk2C;              // at 0x2C
};

//! Appearance record a boxer copies as a whole
struct UnkBoxerLook {
    s8 mUnk1A;  // at 0x0
    s8 mUnk1B;  // at 0x1
    u8 mUnk1C;  // at 0x2
    u16 mFlags; // at 0x4
};

class Unk80311DB8;
class RPSysEffect;

class Unk802E9604Cam;
class Unk802EB22CCam;

//! Boxer, as far as this unit reads it
/**
 * @brief Pose record reset from the table at lbl_8038FC08
 *
 * TODO(fork): placeholder name; the record is four vectors followed by
 * nine angles, as fn_802DAA84 interpolates them.
 */
struct UnkBoxPose {
    nw4r::math::VEC3 mVec[4]; // at 0x0
    f32 mAngle[9];            // at 0x30
};

struct UnkBoxAttack;

/**
 * @brief Interface at 0x10 of a boxer
 *
 * TODO(fork): placeholder names; no symbol names the interface or its virtuals.
 */
class UnkBoxHitTarget {
public:
    virtual ~UnkBoxHitTarget() {}                               // at 0x8
    virtual bool OnAttack(UnkBoxAttack* pAttack, f32 a, f32 b) = 0; // at 0xC
    virtual void CalcHitVec(nw4r::math::VEC3* pOut,
                            const nw4r::math::VEC3& rPos,
                            const nw4r::math::VEC3& rDir) = 0; // at 0x10
};

/**
 * @brief One boxer (0x43C bytes)
 */
struct UnkBoxer : public Unk803C18A0, public UnkBoxHitTarget {
    UnkBoxer(s32 no);
    virtual ~UnkBoxer(); // at 0x8

    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24
    virtual bool OnAttack(UnkBoxAttack* pAttack, f32 a, f32 b);
    virtual void CalcHitVec(nw4r::math::VEC3* pOut,
                            const nw4r::math::VEC3& rPos,
                            const nw4r::math::VEC3& rDir);

    s32 mUnk14;                  // at 0x14
    u8 mNo;                      // at 0x18
    u8 unk19[0x1A - 0x19];       // at 0x19
    UnkBoxerLook mLook;          // at 0x1A
    f32 mUnk20;                  // at 0x20
    f32 mUnk24;                  // at 0x24
    f32 mUnk28;                  // at 0x28
    u32 mUnk2C;                  // at 0x2C
    u8 unk30[0x38 - 0x30];       // at 0x30
    f32 mUnk38;                  // at 0x38
    f32 mUnk3C;                  // at 0x3C
    f32 mUnk40;                  // at 0x40
    u32 mUnk44;                  // at 0x44
    u8 unk48[0x50 - 0x48];       // at 0x48
    RPBoxState<0> mState50;      // at 0x50
    s32 mUnk70;                  // at 0x70
    RPBoxState<1> mState74;      // at 0x74
    RPBoxState<2> mState94;      // at 0x94
    Unk80311040Owner* mpUnkB4;   // at 0xB4
    RPBoxGlove* mpGlove;         // at 0xB8
    UnkBoxTrail* mpUnkBC;        // at 0xBC
    Unk802EB22CCam* mpUnkC0;     // at 0xC0
    UnkBoxRoot* mpRoot;          // at 0xC4
    void* mpUnkC8;               // at 0xC8
    UnkGloveArm* mpArm;          // at 0xCC
    Unk803C9CD8* mpPunch;        // at 0xD0
    UnkBoxCondition* mpCondition; // at 0xD4
    UnkBoxStrength* mpStrength;  // at 0xD8
    UnkBoxGuard* mpGuard;        // at 0xDC
    UnkBoxHead* mpHead;          // at 0xE0
    UnkBoxTorso* mpTorso;        // at 0xE4
    UnkBoxArm* mpArms[2];        // at 0xE8
    UnkBoxLeg* mpLegs[2];        // at 0xF0
    UnkBoxAction* mpAction;      // at 0xF8
    UnkBoxer* mpPartner;         // at 0xFC
    UnkBoxReactionA* mpUnk100;   // at 0x100
    RPBoxBallManager* mpUnk104;  // at 0x104
    f32 mUnk108;                 // at 0x108
    f32 mUnk10C;                 // at 0x10C
    f32 mUnk110;                 // at 0x110
    f32 mUnk114;                 // at 0x114
    f32 mUnk118;                 // at 0x118
    nw4r::math::MTX34 mMtx;      // at 0x11C
    nw4r::math::MTX34 mUnk14C;   // at 0x14C
    nw4r::math::MTX34 mUnk17C;   // at 0x17C
    nw4r::math::VEC3 mUnk1AC;    // at 0x1AC
    f32 mUnk1B8;                 // at 0x1B8
    u8 unk1BC[0x1C8 - 0x1BC];    // at 0x1BC
    f32 mUnk1C8;                 // at 0x1C8
    f32 mUnk1CC;                 // at 0x1CC
    f32 mUnk1D0;                 // at 0x1D0
    f32 mUnk1D4;                 // at 0x1D4
    f32 mUnk1D8;                 // at 0x1D8
    f32 mUnk1DC;                 // at 0x1DC
    f32 mUnk1E0;                 // at 0x1E0
    u8 unk1E4[0x1F8 - 0x1E4];    // at 0x1E4
    u16 mUnk1F8;                 // at 0x1F8
    u8 unk1FA[0x364 - 0x1FA];    // at 0x1FA
    f32 mUnk364;                 // at 0x364
    f32 mUnk368;                 // at 0x368
    f32 mUnk36C;                 // at 0x36C
    u8 unk370[0x380 - 0x370];    // at 0x370
    f32 mUnk380;                 // at 0x380
    u8 unk384[0x3A0 - 0x384];    // at 0x384
    f32 mUnk3A0;                 // at 0x3A0
    f32 mUnk3A4;                 // at 0x3A4
    f32 mUnk3A8;                 // at 0x3A8
    u8 unk3AC[0x3B8 - 0x3AC];    // at 0x3AC
    f32 mUnk3B8;                 // at 0x3B8
    f32 mUnk3BC;                 // at 0x3BC
    f32 mUnk3C0;                 // at 0x3C0
    f32 mUnk3C4;                 // at 0x3C4
    u32 mUnk3C8;                 // at 0x3C8
    f32 mUnk3CC;                 // at 0x3CC
    f32 mUnk3D0;                 // at 0x3D0
    u32 mUnk3D4;                 // at 0x3D4
    u16 mUnk3D8;                 // at 0x3D8
    u8 unk3DA[0x3DC - 0x3DA];    // at 0x3DA
    f32 mUnk3DC;                 // at 0x3DC
    u16 mUnk3E0;                 // at 0x3E0
    u8 mUnk3E2;                  // at 0x3E2
    u8 unk3E3;                   // at 0x3E3
    RPBoxBodyPart* mpUnk3E4;     // at 0x3E4
    UnkBoxPose mPose;            // at 0x3E8
};

/**
 * @brief Gloves of one boxer, posed through the model callbacks
 *
 * TODO(fork): assumed name, taken from the unit; its vtable is the model
 * callback's.
 */
class RPBoxGlove : public IRPGrpModelCallback {
public:
    RPBoxGlove(UnkBoxer* pBoxer);
    virtual ~RPBoxGlove(); // at 0x8
    virtual void EditJointLocalMtx(RPGrpModel* pModel, u16 index,
                                   nw4r::math::MTX34* pMtx,
                                   nw4r::math::VEC3* pPos); // at 0xC
    virtual void EditJointWorldMtx(RPGrpModel* pModel, u16 index,
                                   nw4r::math::MTX34* pMtx); // at 0x10
    virtual void EditWorldMtx(RPGrpModel* pModel);           // at 0x14
    virtual void ReferViewMtx(RPGrpModel* pModel);           // at 0x18

    UnkBoxer* mpBoxer;                 // at 0x4
    RPGrpModel* mpModels[6];           // at 0x8
    RPGrpShadowTexture* mpShadow;      // at 0x20
    u8* mpUnk24;                       // at 0x24
    u8 mUnk28;                         // at 0x28
    u8* mpExpressions;                 // at 0x2C
    s16 mAnmIndex;                     // at 0x30
    s16 mPrevAnmIndex;                 // at 0x32
    f32 mPrevAnmFrame;                 // at 0x34
    u16 mAnmFlags;                     // at 0x38
    f32 mBlendFrame;                   // at 0x3C
    u16 mBlendLength;                  // at 0x40
    s32 mType;                         // at 0x44
    u32 mUnk48;                        // at 0x48
    GXColor mColor;                    // at 0x4C
    nw4r::math::MTX34 mMtx;            // at 0x50
    f32 mEffectTimer;                  // at 0x80
};

/**
 * @brief One of the two hands the glove drives
 *
 * TODO(fork): placeholder name; the hand is not named in symbols.txt yet. Its
 * fields are the ones this unit's functions write: the pose matrix, the camera
 * state copied from the scene's hand table and the "active" byte.
 */
struct Unk802E7F04Hand {
    nw4r::math::MTX34 mMtx;  // at 0x0
    UnkBoxer* mpPlayer;      // at 0x30
    UnkBlock10 mCamState;    // at 0x34
    u8 mActive;              // at 0x44
    char unk45[0x48 - 0x45]; // at 0x45
};

/**
 * @brief Object that poses the glove's two hands
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt yet.
 */
class Unk802E7F04Obj {
public:
    Unk802E7F04Hand mHands[2];      // at 0x0
    f32 mUnk90;                     // at 0x90
    f32 mUnk94;                     // at 0x94
    f32 mUnk98;                     // at 0x98
    f32 mUnk9C;                     // at 0x9C
    f32 mUnkA0;                     // at 0xA0
    nw4r::math::VEC3 mBlendRate;    // at 0xA4
    UnkGloveParam mParam[4];        // at 0xB0
    char unk120[0x124 - 0x120];     // at 0x120
    UnkBlock10 mUnk124[3];          // at 0x124
    UnkBlock10 mUnk154[3];          // at 0x154
    u16 mStartFrame;                // at 0x184
    u16 mBlendFrames;               // at 0x186
    UnkGloveParam mCurrent;         // at 0x188
    nw4r::math::VEC3 mUnk1A4;       // at 0x1A4
    f32 mUnk1B0;                    // at 0x1B0
    nw4r::math::VEC3 mBlend;        // at 0x1B4
    f32 mUnk1C0;                    // at 0x1C0
    u32 mFlags;                     // at 0x1C4
    u32 mUnk1C8;                    // at 0x1C8
};

/**
 * @brief Object whose mode word the glove reads
 *
 * TODO(fork): placeholder name; only the field at 0x14 is reached.
 */
struct Unk802E5B24Mode {
    char unk00[0x14 - 0x0]; // at 0x0
    s32 mUnk14;             // at 0x14
};

/**
 * @brief Object that owns the two per-player objects of the boxing glove
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt yet. It
 * holds the interfaces (vtable pointers at 0x3164 and 0x3168) and the per-round
 * state this unit's functions reset.
 */
struct Unk802E5B24Obj {
    Unk802E5B24Mode* mpMode;     // at 0x0
    char unk04[0x3120 - 0x4];    // at 0x4
    void* mpPlayers[2];          // at 0x3120
    u8 mPlayerFlags[2];          // at 0x3128
    char unk312A[0x3140 - 0x312A]; // at 0x312A
    u8 mUnk3140;                 // at 0x3140
    char unk3141[0x3148 - 0x3141]; // at 0x3141
    u32 mUnk3148;                // at 0x3148
};

/**
 * @brief One recorded sample of a punch trail
 */
struct UnkTrailSample {
    UnkTrailSample() {}

    //! Empties the sample
    void Clear() {
        mFlags = 0;
        mBone[1] = -1;
        mBone[0] = -1;
    }

    u32 mFlags;                  // at 0x0
    s8 mBone[2];                 // at 0x4
    nw4r::math::MTX34 mMtx[2];   // at 0x8
    nw4r::math::VEC3 mUnk68;     // at 0x68
    f32 mUnk74;                  // at 0x74
    f32 mUnk78;                  // at 0x78
};

/**
 * @brief State of a punch trail
 */
enum EUnkTrailState {
    EUnkTrailState_None = -1,
    EUnkTrailState_0,
    EUnkTrailState_1,
    EUnkTrailState_2,
};

/**
 * @brief Sample ring and effect state of a punch trail
 *
 * TODO(fork): placeholder name; it ends with its own vtable pointer.
 */
struct UnkTrailState {
    UnkTrailState() {
        mpSamples = NULL;
        mState.Clear();
    }

    UnkTrailSample* mpSamples;   // at 0x0
    u16 mNumHistory;             // at 0x4
    nw4r::math::MTX34 mMtx;      // at 0x8
    nw4r::math::VEC3 mOffset;    // at 0x38
    u16 mUnk44;                  // at 0x44
    u16 mTimer;                  // at 0x46
    u16 mIndex;                  // at 0x48
    Unk80311DB8* mpDrivers[2];   // at 0x4C
    s8 mActive[2];               // at 0x54
    nw4r::math::VEC2 mPos[2];    // at 0x58
    u16 mUnk68;                  // at 0x68
    u16 mUnk6A;                  // at 0x6A
    u8 mUnk6C;                   // at 0x6C
    f32 mUnk70;                  // at 0x70
    RPUtlStateBase<EUnkTrailState> mState; // at 0x74

    virtual ~UnkTrailState() {} // at 0x8
};

/**
 * @brief Punch trail of one boxer
 *
 * TODO(fork): placeholder name; it is the object
 * that Unk802E5B24Obj views.
 */
struct UnkBoxTrail {
    UnkBoxTrail(UnkBoxer* pBoxer);

    UnkBoxer* mpBoxer;                    // at 0x0
    RPSysEffect* mpPunchEffects[10][2];   // at 0x4
    RPSysEffect* mpEffect54;              // at 0x54
    RPSysEffect* mpEffect58;              // at 0x58
    RPSysEffect* mpEffect;                // at 0x5C
    RPSysEffect* mpEffect60;              // at 0x60
    UnkTrailSample mHistory[100];         // at 0x64
    UnkTrailState mState;                 // at 0x30D4

    virtual ~UnkBoxTrail() {} // at 0x8
};

/**
 * @brief Camera of the boxing glove scene
 *
 * TODO(fork): placeholder name. Reset is defined as fn_802E958C, because the
 * avatar unit calls it by that name.
 */
class Unk802E9604Cam : public RPGrpCamera {
public:
    Unk802E9604Cam() DECOMP_DONT_INLINE;

    virtual void Reset();  // at 0x10
    virtual void Update(); // at 0x14

    u32 mUnk178;               // at 0x178
    u32 mUnk17C;               // at 0x17C
    u32 mUnk180;               // at 0x180
    nw4r::math::MTX33 mUnk184; // at 0x184
    UnkBlock1C mUnk1A8;        // at 0x1A8
    u32 mUnk1C4;               // at 0x1C4
    nw4r::math::MTX33 mUnk1C8; // at 0x1C8
    UnkBlock1C mUnk1EC;        // at 0x1EC
    f32 mUnk208;               // at 0x208
    f32 mUnk20C;               // at 0x20C
    u16 mUnk210;               // at 0x210
    char unk212[0x214 - 0x212]; // at 0x212
    RPGrpScreen* mpUnk214;      // at 0x214
    bool mUnk218;               // at 0x218
    char unk219[0x21C - 0x219]; // at 0x219
    f32 mUnk21C;                // at 0x21C
};

/**
 * @brief Nine values that one camera table entry adds to the shared ones
 */
struct UnkViewBase {
    f32 mValue[9]; // at 0x0
};

/**
 * @brief One camera table entry
 */
struct UnkViewParam {
    //! One value
    struct Single {
        f32 x; // at 0x0
    };

    //! Two values, copied together
    struct Pair {
        f32 x; // at 0x0
        f32 y; // at 0x4
    };

    Single mUnk0; // at 0x0
    Pair mPair0;  // at 0x4
    Single mUnkC; // at 0xC
    Pair mPair1; // at 0x10
    Pair mPair2; // at 0x18
    Pair mPair3; // at 0x20
    Pair mPair4; // at 0x28
    Pair mPair5; // at 0x30
    Pair mPair6; // at 0x38
    Pair mPair7; // at 0x40
    Pair mPair8; // at 0x48
};

/**
 * @brief Eased value of the fight camera
 *
 * TODO(fork): placeholder name; its vtable only holds the destructor.
 */
class UnkViewValue {
public:
    UnkViewValue() {}

    f32 mValue;  // at 0x0
    u16 mFrames; // at 0x4

    virtual ~UnkViewValue() {} // at 0x8
};

/**
 * @brief Camera that follows the fight
 *
 * TODO(fork): placeholder name.
 */
class Unk802EB22CCam : public Unk802E9604Cam {
public:
    Unk802EB22CCam(void* pStage);

    virtual void Reset();  // at 0x10
    virtual void Update(); // at 0x14

    UnkBoxer* mpStage;               // at 0x220
    s32 mUnk224;                     // at 0x224
    f32 mUnk228;                     // at 0x228
    f32 mUnk22C;                     // at 0x22C
    f32 mUnk230;                     // at 0x230
    nw4r::math::VEC3 mUnk234;        // at 0x234
    nw4r::math::MTX34 mUnk240;       // at 0x240
    nw4r::math::VEC3 mUnk270;        // at 0x270
    f32 mUnk27C;                     // at 0x27C
    f32 mUnk280;                     // at 0x280
    f32 mUnk284;                     // at 0x284
    f32 mUnk288;                     // at 0x288
    UnkViewBase mViewBase;           // at 0x28C
    UnkViewParam mViewParams[4];     // at 0x2B0
    f32 mUnk3F0;                     // at 0x3F0
    f32 mUnk3F4;                     // at 0x3F4
    UnkViewParam* mpViewParam;       // at 0x3F8
    f32 mUnk3FC;                     // at 0x3FC
    f32 mUnk400;                     // at 0x400
    f32 mUnk404;                     // at 0x404
    f32 mUnk408;                     // at 0x408
    f32 mUnk40C;                     // at 0x40C
    f32 mUnk410;                     // at 0x410
    f32 mUnk414;                     // at 0x414
    f32 mUnk418;                     // at 0x418
    f32 mUnk41C;                     // at 0x41C
    f32 mUnk420;                     // at 0x420
    nw4r::math::VEC3 mUnk424;        // at 0x424
    nw4r::math::VEC3 mUnk430;        // at 0x430
    nw4r::math::VEC3 mUnk43C;        // at 0x43C
    f32 mUnk448;                     // at 0x448
    f32 mUnk44C;                     // at 0x44C
    f32 mUnk450;                     // at 0x450
    nw4r::math::VEC3 mUnk454;        // at 0x454
    nw4r::math::VEC3 mUnk460;        // at 0x460
    nw4r::math::VEC3 mUnk46C;        // at 0x46C
    nw4r::math::VEC3 mUnk478;        // at 0x478
    nw4r::math::VEC3 mUnk484;        // at 0x484
    nw4r::math::VEC3 mUnk490;        // at 0x490
    nw4r::math::VEC3 mUnk49C;        // at 0x49C
    UnkViewValue mValue0;            // at 0x4A8
    UnkViewValue mValue1;            // at 0x4B4
    UnkViewValue mValue2;            // at 0x4C0
};

//! @}

#endif
