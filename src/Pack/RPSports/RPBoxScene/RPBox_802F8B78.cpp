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

extern const f32 lbl_80390DF0[3] = {-10.0f, 0.0f, 10.0f};
extern const f32 lbl_80390DFC[3] = {2.0f, 3.0f, 2.0f};
extern const f32 lbl_80390E08[3] = {12.0f, 30.0f, 50.0f};
extern const f32 lbl_80390E14[7] = {3.0f, 2.0f, 1.0f, 16.0f, 8.0f, 2.0f, 0.0f};
extern const RPBoxBallThrowLevel lbl_80390E30[4] = {
    {0.1f, 4, 0, 1000, 200},
    {0.3f, 4, 0, 600, 200},
    {0.45f, 4, 0, 400, 100},
    {0.6f, 4, 0, 200, 100},
};
extern const f32 lbl_80390E60[8] = {0.0f, 0.1f, 0.1f, 1.0f,
                                    0.1f, -1.0f, 1.0f, 0.0f};
extern const s32 lbl_80390E80[46] = {
    2, 1, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
    1, 0, 2, 1, 0, 0, 0, 0, 0, 1,
};

// Extern Functions

extern "C" void fn_802F7378(void* p);
extern "C" void fn_802F74B4(void* p);
struct Unk802F8EC0;
extern "C" s32 fn_802F8EC0(Unk802F8EC0* pObj) DECOMP_DONT_INLINE;
struct Unk802F8B78;
extern "C" Unk802F8B78* fn_802F8B78(Unk802F8B78* pObj, void* pOwner, u8 id);
extern "C" void* fn_802F9EC0(void* p, int freeFlag) DECOMP_DONT_INLINE;
extern "C" void fn_802F9F00(void* p) DECOMP_DONT_INLINE;
extern "C" void fn_802F9F0C(void* p) DECOMP_DONT_INLINE;
extern "C" RPBoxBallUnk64* fn_802FD228(RPBoxBallUnk64* pObj,
                                       RPBoxBallBody* pBodyA,
                                       RPBoxBallBody* pBodyB) DECOMP_DONT_INLINE;
extern "C" void fn_801BA284(RPBoxBallBody* pBody, const nw4r::math::VEC3* pVec,
                            f32 a, f32 b, f32 c);
extern "C" void fn_802D0C84(RPBoxBallGlove* pGlove, int arg);
extern "C" s32 fn_801C0FF4(RPBoxBallHit* pA, RPBoxBallHit* pB, f32 f);
extern "C" void fn_802ED6C0(void* p, s32 id, s32 arg);

extern f32 lbl_804BDC30;
extern RPBoxBallScene* lbl_804BF958;

// Not const: retail copies it one byte at a time, yet keeps it in .sdata2
DECL_SECTION(".sdata2") static GXColor scBoxColor = {0x91, 0x7D, 0x73, 0xFF};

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

static inline Unk802F9260Actor* GetActor(Unk802F9260Owner* pOwner, s32 i) {
    return pOwner->unkE8[i];
}

//! Collides one entry with both of the owner's actors
//! fabricated
static inline void HitEntry(Unk802F9404Entry* pEntry, Unk802F9260Owner* pOwner) {
    s32 flag = (pEntry->unk2C != 0) && (pEntry->unk2C != 1);
    if (flag) {
        for (s32 j = 0; j < 2; j++) {
            Unk802F9260Actor* pActor = GetActor(pOwner, j);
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
static inline void SetThrow(RPBoxBallThrow* pInfo, const RPBoxBallThrowLevel& rLevel) {
    pInfo->mUnk4 =
        rLevel.mRate *
        (6.0f * (2.0f * (RPUtlRandom::getF32() - 0.5f)));
    pInfo->mUnk0 =
        rLevel.mMin + rLevel.mVary * RPUtlRandom::getF32();
    pInfo->mUnk2 = rLevel.mWait +
                 rLevel.mWaitVary * RPUtlRandom::getF32();
}

// TODO(fork): 97.33% registers: the free thrower search gives the level, the
// counter and the walker other registers than retail (r10/r6/r7 against
// r5/r8/r4); a const view of mpCurrent fixed the doubled mState load.
extern "C" void fn_802F94E8(Unk803C98D0* pObj) {
    pObj->mStateA.Calc(lbl_804BDC30);

    switch (pObj->mStateA.mState) {
    case ERPBoxBallGameState_0:
    case ERPBoxBallGameState_2:
        f32 timer = pObj->mStateA.mTimer;
        if (0.0f == timer) {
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

            const RPBoxBallThrower* pCur = pObj->mpCurrent;
            if (pCur->mState.mState == ERPBoxState_3 ||
                pCur->IsFree()) {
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
                        RPBoxBallThrow info;

                        SetThrow(&info, lbl_80390E30[level]);
                        info.mKind = lbl_80390E80[pObj->mUnk7C % 44];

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
extern "C" void fn_802F9260(Unk802F9404* pObj, Unk802F9260Owner* pOwner) {
    Unk802F9404Entry* pEntry;
    s32 i;
    for (i = 0; i < 4; i++) {
        pEntry = pObj->unk20[i];
        HitEntry(pEntry, pOwner);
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
// TODO(fork): 97.63% registers: the current entry and the cursor over the
// entries take each other's register.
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

//! Creates the two helper objects at 0x4C
//! fabricated
static inline void CreateUnk4C(Unk802F8B78* pObj) {
    for (s32 i = 0; i < 2; i++) {
        void* r = ::operator new(0x64);
        if (r != NULL) {
            r = fn_802FD228((RPBoxBallUnk64*)r, (RPBoxBallBody*)pObj->unk88,
                            (RPBoxBallBody*)pObj->unk54);
        }
        pObj->unk4C[(u32)i] = r;
    }
}

/**
 * @brief Constructs the object
 */
// TODO(fork): 96.50% registers: the object and the loop offset take each other's register, and
// the two blur parameter stack slots are in the other order.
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

    CreateUnk4C(pObj);
    pObj->unk28 = new RPGrpShadowTexture(0x40, 1, 4);
    pObj->unk28->InitList();
    pObj->unk28->SetLightDir(nw4r::math::VEC3(0.0f, -1.0f, 0.0f));
    pObj->unk28->SHORT_0x70 |= 2;
    pObj->unk28->mUnk74 = 1.2f;
    pObj->unk28->SetBlurRadius(0.5f, 2.0f);

    return pObj;
}
