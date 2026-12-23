#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPSports/RPBowScene/RPBowSound.h>
#include <Pack/RPKernel.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <nw4r/math.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

namespace Bowling {
// Extern Functions
void fn_80327330(LaneContext* pLane, Bowling::PinStatus* pStatus);
void ResetPinSetterState(LaneContext* pLane, u8 state);
int fn_80324B10(LaneContext* pLane);
void fn_80324994(PinStatus* pStatus, LaneContext* pLane);
} // namespace Bowling

// Extern Data
extern u8 lbl_804BF9D8;
extern u8 lbl_804BF998;
extern u8 lbl_804BF9D9;
extern u8 lbl_804BF9E0;
extern u8 lbl_804BF9E8;
extern u8 lbl_804BF9E9;
extern u8 lbl_804BF9F8;
extern void* lbl_804BFA00;
extern void* lbl_804BF740;
extern "C" u8* spInstance__13RPSndAudioMgr;
extern u8 lbl_804C6128;
extern u8 lbl_804C6129;
extern u8 lbl_804C612A;
extern u8 lbl_804C612B;
extern "C" f32 lbl_804C6130;
extern "C" f32 lbl_804C614C;
extern "C" s32 lbl_804BF9F0;
extern "C" s32 lbl_804BF9F4;

// Extern Functions
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, s32 freeFlag);
extern "C" void fn_801F5634(void* pObj, u32 arg0, u32 arg1, u8* pColor);
extern "C" void fn_801EE518(void* pObj, s32 arg);
extern "C" void fn_801F5524(void* pObj, s32 arg0, s32 arg1);
extern "C" f32 fn_801EFA00(void* pObj, s32 arg);
extern "C" void fn_801EF944(void* pObj, s32 arg);
extern "C" void* fn_801F9390(void* pLayout, s32 index);
extern "C" s32 fn_801F7E54(void* pObj);
extern "C" void fn_801F7E38(void* pObj, u32 value);
extern "C" u32 fn_801F7E1C(void* pObj);
extern "C" void fn_801F7E00(void* pObj, u32 value);
extern "C" u32 OSGetTick();
extern "C" char lbl_80392B58[];

extern "C" f32 fn_8031B3C0(void* pObj);
extern "C" void fn_8031EFE4(nw4r::math::MTX34* pMtx, void* pObj);
extern "C" void fn_8031F28C(void* pObj, s32 arg);
extern "C" void fn_8031FDC4(void* pObj, s32 arg0, s32 arg1);
extern "C" void fn_80347C9C(void* pObj, s32 idx);
extern "C" s32 fn_80347AC4(void* pObj);
extern "C" u32 fn_80347B0C(void* pObj);
extern "C" s32 fn_80347AB4(void* pObj);
extern "C" bool fn_8034F570(void* pObj, s32 idx);
extern "C" void fn_803231A4(void* p1, void* p2, void* p3, void* p4,
                            void* p5, u8 arg, f32 value);
extern "C" void fn_80322B68(void* pObj, s32 arg, f32 f1, f32 f2);
extern "C" void fn_8032212C(void* pObj);
extern "C" u8 fn_80322114(void* pObj);
extern "C" f32 fn_80347A80(void* pObj);
extern "C" s32 fn_803479A8(void* pObj);
extern "C" s32 fn_80347898(void* pObj);
extern "C" s32 fn_80347808(void* pObj);
extern "C" s32 fn_803477C0(void* pObj);
extern "C" s32 fn_80347778(void* pObj);
extern "C" s32 fn_803478E0(void* pObj);
extern "C" s32 fn_80347A38(void* pObj);
extern "C" void fn_80324AA8(Bowling::PinStatus* pStatus);
extern "C" void fn_80324AF4(Bowling::PinStatus* pStatus, u32 value);
extern "C" s32 fn_803248F8(Bowling::LaneContext* pLane);

//! Number of models the table below holds
static const int MODEL_COUNT = 20;

//! Number of flags the sets below hold
static const int FLAG_COUNT = 20;

//! Number of lanes the holder below keeps
static const int LANE_COUNT = 4;

/**
 * @brief Model registered in the table below
 */
struct Unk8032ADD8Entry {
    RPGrpModel* mpModel; // at 0x0
    u32 mUnk4;           // at 0x4
};

/**
 * @brief Table of the models built by one object
 */
struct Unk8032ADD8Models {
    u8 pad_00[0x4];                          // at 0x0
    Unk8032ADD8Entry mEntries[MODEL_COUNT];  // at 0x4
};

/**
 * @brief Object whose state is cleared per lane
 */
struct Unk8032B558Obj {
    u8 pad_00[0x2C]; // at 0x0
    u8 mState;       // at 0x2C
};

/**
 * @brief Lane model switched by this unit
 */
struct Unk8032B558Lane {
    u8 pad_00[0x94]; // at 0x0
    u8 mUnk94;       // at 0x94
};

/**
 * @brief Object at offset 0x4 of the holder below
 */
struct Unk8032B558Unk4 {
    u8 pad_00[0x44]; // at 0x0
    u32 mUnk44;      // at 0x44
};

/**
 * @brief Holder of the lanes of the scene
 */
struct Unk8032B558Models {
    u8 pad_00[0x4];                // at 0x0
    Unk8032B558Unk4* mpUnk4;       // at 0x4
    u8 pad_08[0x8C];               // at 0x8
    Unk8032B558Obj* mpObjs[LANE_COUNT];  // at 0x94
    u8 pad_A4[0x12C];              // at 0xA4
    Unk8032B558Lane* mpLanes[LANE_COUNT]; // at 0x1D0
    u8 pad_1E0[0x14];              // at 0x1E0
    u8 mUnk1F4;                    // at 0x1F4
};

/**
 * @brief Object selecting the lane the camera looks at
 */
class IRPBowSel {
public:
    virtual void vf08(); // at 0x8
    virtual s32 vf0C();  // at 0xC
};

/**
 * @brief Scene object switched between its two modes by this unit
 */
struct Unk8032B558 {
    u8 pad_00[0x8];               // at 0x0
    Unk8032B558Models* mpModels;  // at 0x8
    u8 pad_0C[0x8];               // at 0xC
    IRPBowSel* mpSel;             // at 0x14
    u8 pad_18[0x5A];              // at 0x18
    u8 mUnk72;                    // at 0x72
};

/**
 * @brief Object switched by the byte fields below
 */
struct Unk8032E528Flags {
    u8 mBytes[0x30]; // at 0x0
    u32 mUnk30;      // at 0x30

    void setFlag(s32 idx) {
        mBytes[idx] = 1;
        mBytes[0x22] = 0;
    }

    void clearFlag(s32 idx) {
        mBytes[idx] = 0;
        mBytes[0x22] = 0;
    }
};

/**
 * @brief Object holding the index picked by the selector
 */
struct Unk8032E528Index {
    u8 pad_00[0x8]; // at 0x0
    s32 mUnk08;     // at 0x8
};

/**
 * @brief Object holding the state of the lanes
 */
struct Unk8032E528State {
    u8 pad_00[0x194];  // at 0x0
    f32 mUnk194;       // at 0x194
    f32 mUnk198;       // at 0x198
    f32 mUnk19C;       // at 0x19C
    s32 mUnk1A0;       // at 0x1A0
    u8 pad_1A4[0x4];   // at 0x1A4
    u8 mUnk1A8;        // at 0x1A8
    u8 pad_1A9[0x17F]; // at 0x1A9
    s32 mUnk328;       // at 0x328
    s32 mUnk32C;       // at 0x32C
    u8 pad_330[0x4];   // at 0x330
    u8 mUnk334;        // at 0x334
    u8 pad_335[0xF];   // at 0x335
    s32 mUnk344;       // at 0x344
    u8 mUnk348;        // at 0x348
};

/**
 * @brief Object holding the matrix uploaded by this unit
 */
struct Unk8032E528Mtx {
    u8 pad_00[0x1EF8];            // at 0x0
    s32 mUnk1EF8;                 // at 0x1EF8
    nw4r::math::MTX34 mMtx;       // at 0x1EFC
};

/**
 * @brief Object holding the transform of one lane
 */
struct Unk8032E528Xform {
    u8 pad_00[0x78]; // at 0x0
    s32 mUnk78;      // at 0x78
};

/**
 * @brief Object holding the transform of every lane
 */
struct Unk8032E528XformHolder {
    u8 pad_00[0x30];             // at 0x0
    Unk8032E528Xform* mpXform;   // at 0x30
};

/**
 * @brief Object holding the parent of the matrix owner
 */
struct Unk8032E528MtxOwner {
    u8 pad_00[0x4];               // at 0x0
    Unk8032E528Mtx* mpMtx;        // at 0x4
};

/**
 * @brief Object holding the values indexed by the selector
 */
struct Unk8032E528Values {
    u8 pad_00[0xC]; // at 0x0
    s32 mValues[];  // at 0xC
};

/**
 * @brief Object operated on by fn_8032E528
 */
struct Unk8032E528 {
    u8 pad_00[0x4];                     // at 0x0
    Unk8032E528Flags* mpFlags;          // at 0x4
    Unk8032E528XformHolder* mpXform;    // at 0x8
    Unk8032E528Index* mpIndex;          // at 0xC
    Unk8032E528State* mpState;          // at 0x10
    IRPBowSel* mpSel;                   // at 0x14
    u8 pad_18[0x4];                     // at 0x18
    Unk8032E528MtxOwner* mpMtxOwner;    // at 0x1C
    u8 pad_20[0x8];                     // at 0x20
    Unk8032E528Values* mpValues;        // at 0x28
    u8 pad_2C[0x10];                    // at 0x2C
    s32 mUnk3C;                         // at 0x3C
    s32 mUnk40;                         // at 0x40
};

/**
 * @brief Set of flags packed 30 to a word, with its own count
 */
struct Unk8032E43C {
    u32 mBits[4]; // at 0x0
    s32 mCount;   // at 0x10
};

/**
 * @brief Entry of one group of the object below
 */
struct Unk8032E2C4Entry {
    Unk8032E43C mSetA; // at 0x0
    Unk8032E43C mSetB; // at 0x14
    Unk8032E43C mSetC; // at 0x28
    u8 mFlags[3];            // at 0x3C
    u8 pad_3F;               // at 0x3F
    s32 mScore;              // at 0x40
    u8 mHasScore;            // at 0x44
    u8 pad_45[0x3];          // at 0x45
    s32 mTotalScore;         // at 0x48
};

/**
 * @brief Group of the object below, holding its flags
 */
struct Unk8032E2C4 {
    virtual s32 vf08();  // at 0x8
    virtual s32 vf0C();  // at 0xC
    virtual s32 vf10();  // at 0x10
    virtual s32 vf14();  // at 0x14
    virtual s32 vf18();  // at 0x18

    u8 pad_04[0x4];               // at 0x4
    s32 mUnk08;                   // at 0x8
    s32 mUnk0C;                   // at 0xC
    s32 mUnk10;                   // at 0x10
    s32 mUnk14;                   // at 0x14
    union {
        s32 mUnk18;               // at 0x18
        s32 mCount;               // at 0x18
    };
    u8 mUnk1C;                    // at 0x1C
    u8 mUnk1D;                    // at 0x1D
    u8 pad_1E[0x2];               // at 0x1E
    s32 mUnk20;                   // at 0x20
    u8 mUnk24;                    // at 0x24
    u8 mUnk25;                    // at 0x25
    u8 pad_26[0x6];               // at 0x26
    u8 mLaneFlags[4];             // at 0x2C
    s32 mUnk30;                   // at 0x30
    s32 mUnk34;                   // at 0x34
    Bowling::PinStatus mPinStatus;         // at 0x38
    union {
        Unk8032E43C mSet;          // at 0x4C
        Bowling::PinStatus mPinStatusCopy;     // at 0x4C
    };
    f32 mUnk60;                   // at 0x60
    f32 mUnk64;                   // at 0x64
    f32 mUnk68;                   // at 0x68
    f32 mUnk6C;                   // at 0x6C
    f32 mUnk70;                   // at 0x70
    Unk8032E2C4Entry mEntries[9]; // at 0x74
    u8 pad_320[0x24];             // at 0x320
};

/**
 * @brief Set of flags counted by this unit
 */
struct Unk8032ADD8FlagSet {
    u32 mUnk0;             // at 0x0
    s32 mCount;            // at 0x4
    u8 mFlags[FLAG_COUNT]; // at 0x8
};

/**
 * @brief Object holding the flags and the effect manager of the unit
 */
struct Unk8032ADD8Local {
    u8 pad_00[0x6C]; // at 0x0
    void* mpMgr;     // at 0x6C
};

/**
 * @brief Flags set and cleared by the state machine below
 */
struct Unk8032ADD8Flags {
    u8 pad_00[0xB];  // at 0x0
    u8 mUnk0B;       // at 0xB
    u8 pad_0C[0x16]; // at 0xC
    u8 mUnk22;       // at 0x22

    void set() {
        mUnk0B = 1;
        mUnk22 = 0;
    }

    void clear() {
        mUnk0B = 0;
        mUnk22 = 0;
    }
};

/**
 * @brief Object operated on by this unit
 */
struct Unk8032ADD8 {
    u8 pad_00[0x4];         // at 0x0
    Unk8032ADD8Flags* mpFlags; // at 0x4
    u8 pad_08[0x4];         // at 0x8
    Unk8032ADD8FlagSet mSet; // at 0xC
    u8 pad_28[0x4];         // at 0x28
    Unk8032ADD8Local* mpLocal; // at 0x2C
    u8 pad_30[0xC];        // at 0x30
    s32 mUnk3C;            // at 0x3C
    s32 mUnk40;            // at 0x40
    u8 pad_44[0x1C];       // at 0x44
    f32 mUnk60;            // at 0x60
    f32 mUnk64;            // at 0x64
    f32 mUnk68;            // at 0x68
    f32 mUnk6C;            // at 0x6C
    f32 mUnk70;            // at 0x70
    s32 mUnk74;            // at 0x74
    u8 pad_78[0x60];       // at 0x78
    s32 mUnkD8;            // at 0xD8
    f32 mUnkDC;            // at 0xDC
    u8 pad_E0[0x300];      // at 0xE0
    f32 mUnk3E0;           // at 0x3E0
};

/**
 * @brief One lane of the scoring data
 */
struct Unk8032AFE4Lane {
    u8 pad_00[0x60];        // at 0x0
    Unk8032E43C mSets[4];   // at 0x60
    u8 mFlags[3];           // at 0xB0
    u8 pad_B3;              // at 0xB3
    s32 mUnkB4;             // at 0xB4
};

/**
 * @brief Object scored by fn_8032AFE4
 */
typedef Unk8032E2C4 Unk8032AFE4;

/**
 * @brief Object holding the manager used by the scene update below
 */
struct Unk8032B6B4Local {
    u8 pad_00[0x68]; // at 0x0
    void* mp68;      // at 0x68
    void* mp6C;      // at 0x6C
};

/**
 * @brief Scene object updated by fn_8032B6B4
 */
struct Unk8032B6B4 {
    u8 pad_00[0x4];                  // at 0x0
    Unk8032E528Flags* mpFlags;       // at 0x4
    u8 pad_08[0x4];                  // at 0x8
    void* mpRenderer;                // at 0xC
    Unk8032E528State* mpState;       // at 0x10
    Unk8032E2C4* mpSel;              // at 0x14
    u8 pad_18[0x4];                  // at 0x18
    Bowling::RPBowGlobalLaneManager* mpLane; // at 0x1C
    u8 pad_20[0x8];                  // at 0x20
    void* mpPad;                     // at 0x28
    Unk8032B6B4Local* mpLocal;       // at 0x2C
    u8 pad_30[0xC];                  // at 0x30
    s32 mUnk3C;                      // at 0x3C
    s32 mUnk40;                      // at 0x40
    s32 mUnk44;                      // at 0x44
    s32 mUnk48;                      // at 0x48
    u8 mUnk4C;                       // at 0x4C
    u8 pad_4D[0x7];                  // at 0x4D
    u8 mUnk54;                       // at 0x54
    u8 pad_55[0xF];                  // at 0x55
    u8 mUnk64;                       // at 0x64
    u8 pad_65[0xC];                  // at 0x65
    u8 mUnk71;                       // at 0x71
};

/**
 * @brief Flags toggled by fn_8032C144
 */
struct Unk8032C144Flags {
    u8 pad_00[0x8];   // at 0x0
    u8 mUnk08;        // at 0x8
    u8 pad_09[0x19];  // at 0x9
    u8 mUnk22;        // at 0x22

    void set() {
        mUnk08 = 1;
        mUnk22 = 0;
    }

    void clear() {
        mUnk08 = 0;
        mUnk22 = 0;
    }
};

/**
 * @brief Holder of the float read by fn_8032C144
 */
struct Unk8032C144FloatHolder {
    u8 pad_00[0x1FD4];  // at 0x0
    f32 mUnk1FD4;       // at 0x1FD4
};

/**
 * @brief Object holding the float holder of fn_8032C144
 */
struct Unk8032C144FloatOwner {
    u8 pad_00[0x4];                       // at 0x0
    Unk8032C144FloatHolder* mpHolder;     // at 0x4
};

/**
 * @brief View of the sound manager used by this unit
 */
struct Unk8032C144Snd {
    u8 pad_00[0x100];                            // at 0x0
    nw4r::snd::SoundArchive* mpArchive;          // at 0x100
    u8 pad_104[0x824];                           // at 0x104
    u8 mHandle928[0x48];                         // at 0x928
    u8 mUnk970;                                  // at 0x970
};

/**
 * @brief Object updated by fn_8032C144
 */
struct Unk8032C144 {
    u8 pad_00[0x4];                       // at 0x0
    Unk8032C144Flags* mpFlags;            // at 0x4
    u8 pad_08[0x4];                       // at 0x8
    void* mpRenderer;                     // at 0xC
    void* mpState;                        // at 0x10
    u8 pad_14[0x8];                       // at 0x14
    Unk8032C144FloatOwner* mpFloatOwner;  // at 0x1C
    u8 pad_20[0x8];                       // at 0x20
    void* mpPad;                          // at 0x28
    u8 pad_2C[0x10];                      // at 0x2C
    s32 mUnk3C;                           // at 0x3C
    s32 mUnk40;                           // at 0x40
    u8 pad_44[0x28];                      // at 0x44
    s32 mCounter;                         // at 0x6C
};

/**
 * @brief Object updated by fn_8032E71C
 */
struct Unk8032E71C {
    u8 pad_00[0x4];                     // at 0x0
    Unk8032E528Flags* mpFlags;          // at 0x4
    u8 pad_08[0x4];                     // at 0x8
    void* mpIndex;                      // at 0xC
    Unk8032E528State* mpState;          // at 0x10
    u8 pad_14[0x8];                     // at 0x14
    Unk8032E528MtxOwner* mpMtxOwner;    // at 0x1C
    u8 pad_20[0x8];                     // at 0x20
    void* mpPad;                        // at 0x28
    u8 pad_2C[0x10];                    // at 0x2C
    s32 mUnk3C;                         // at 0x3C
    s32 mUnk40;                         // at 0x40
    u8 pad_44[0x24];                    // at 0x44
    s32 mRandom;                        // at 0x68
};

extern "C" void fn_8032B558(Unk8032B558* pObj, bool state);
extern "C" f32 fn_8032AFE4(Unk8032AFE4* pObj, u32 idx, f32 value);

/**
 * @brief Counts the flags set in a packed set
 *
 * @param pSet Set
 */
static s32 CountFlags(const u32* pBits, s32 numBits) {
    s32 count = 0;

    for (s32 i = 0; i < numBits; i++) {
        if (pBits[i / 30] & (1 << (i % 30))) {
            count++;
        }
    }

    return count;
}

/**
 * @brief Picks the lane mode at random and stops the playing sound
 *
 * @param pObj Scene object
 */
extern "C" void fn_8032E71C(Unk8032E71C* pObj) {
    if (pObj->mUnk40 == 0) {
        pObj->mRandom = (s32)(RPUtlRandom::getU32() % 3);
        pObj->mpFlags->setFlag(0);

        Unk8032E528State* pState = pObj->mpState;
        s32 random = pObj->mRandom;
        if (pState->mUnk328 != 0) {
            pState->mUnk328 = 0;
            pState->mUnk32C = -1;
            pState->mUnk334 = 0;
        }
        pState->mUnk344 = random;

        fn_8031FDC4(pObj->mpIndex, 0, 1);

        RPSndAudioMgr::instance()->startWaveSoundUnsigned(0x4A);
    }

    if (pObj->mRandom == 2) {
        fn_8032B558((Unk8032B558*)pObj, 0);
    } else {
        fn_8032B558((Unk8032B558*)pObj, 1);
    }

    if (pObj->mUnk40 == 0x12C) {
        pObj->mpFlags->clearFlag(0);
    }

    if (pObj->mUnk40 > 0xA) {
        if (fn_80347AB4(pObj->mpPad) != 0) {
            pObj->mpFlags->clearFlag(0);
        }
    }

    if (pObj->mpFlags->mBytes[0x22] != 0) {
        pObj->mUnk3C = 1;
        pObj->mUnk40 = -1;

        RPSndAudioMgr::instance()->stopWaveSound(0x3C);
        RPSndAudioMgr::instance()->startStreamWithFx(0x3E);
    }

    fn_8031B3C0(pObj->mpState);
    fn_8031F28C(pObj->mpIndex, 0);

    nw4r::math::MTX34 mtx;
    fn_8031EFE4(&mtx, pObj->mpIndex);
    pObj->mpMtxOwner->mpMtx->mMtx = mtx;
}

/**
 * @brief Starts one lane and uploads the transform of the selected lane
 *
 * @param pObj Scene object
 */
extern "C" void fn_8032E528(Unk8032E528* pObj) {
    if (pObj->mUnk40 == 0) {
        Unk8032E528State* pState = pObj->mpState;

        if (pState->mUnk328 != 1) {
            pState->mUnk328 = 1;
            pState->mUnk32C = -1;
            pState->mUnk334 = 0;
        }

        fn_8031FDC4(pObj->mpIndex, 0, 1);

        pObj->mpMtxOwner->mpMtx->mUnk1EF8 = 0;

        pObj->mpFlags->mBytes[0x23] = 1;
        pObj->mpFlags->setFlag(0x01);
        pObj->mpFlags->setFlag(0x04);
        pObj->mpFlags->setFlag(0x05);

        fn_80347C9C(pObj->mpValues, pObj->mpSel->vf0C());

        pObj->mpIndex->mUnk08 = pObj->mpSel->vf0C();

        Unk8032E528Xform* pXform = pObj->mpXform->mpXform;

        s32 idx = pObj->mpSel->vf0C();
        pXform->mUnk78 = pObj->mpValues->mValues[idx];

        fn_8032B558((Unk8032B558*)pObj, 0);
    }

    bool flag = false;
    if (pObj->mUnk40 != 0 && fn_8034F570(lbl_804BFA00, 2)) {
        flag = true;
    }

    if (flag) {
        pObj->mUnk3C = 2;
        pObj->mUnk40 = -1;
    }

    fn_8031B3C0(pObj->mpState);
    fn_8031F28C(pObj->mpIndex, 0);

    nw4r::math::MTX34 mtx;
    fn_8031EFE4(&mtx, pObj->mpIndex);
    pObj->mpMtxOwner->mpMtx->mMtx = mtx;
}

/**
 * @brief Updates the scene object through its sound and counter states
 *
 * @param pObj Scene object
 */
extern "C" void fn_8032C144(Unk8032C144* pObj) {
    if (pObj->mUnk40 == 0) {
        pObj->mpFlags->set();
        pObj->mCounter = 0;

        Unk8032C144Snd* pSnd = (Unk8032C144Snd*)spInstance__13RPSndAudioMgr;
        if (pSnd->mUnk970 != 0) {
            const char* pName = pSnd->mpArchive->GetSoundLabelString(0x87);
            if (pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M') {
                goto check32;
            }
        }

        ((RPSndAudioMgrVt*)pSnd)->V44(pSnd->mHandle928, 0x87);
    }

check32:
    if (pObj->mUnk40 == 0x32) {
        bool over = pObj->mpFloatOwner->mpHolder->mUnk1FD4 > 1.7f;
        if (over) {
            Unk8032C144Snd* pSnd =
                (Unk8032C144Snd*)spInstance__13RPSndAudioMgr;
            if (pSnd->mUnk970 != 0) {
                const char* pName =
                    pSnd->mpArchive->GetSoundLabelString(0x38);
                if (pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M') {
                    goto check50;
                }
            }

            ((RPSndAudioMgrVt*)pSnd)->V44(pSnd->mHandle928, 0x38);
        }
    }

check50:
    if (pObj->mUnk40 == 0x50) {
        bool over = pObj->mpFloatOwner->mpHolder->mUnk1FD4 > 1.7f;
        if (over) {
            lbl_804BF9F0 = 1;
            lbl_804BF9F4++;
        }
    }

    if (pObj->mUnk40 > 0x41) {
        if (fn_80347AC4(pObj->mpPad) != 0) {
            pObj->mpFlags->clear();

            if (pObj->mCounter == 0) {
                Unk8032C144Snd* pSnd =
                    (Unk8032C144Snd*)spInstance__13RPSndAudioMgr;
                if (pSnd->mUnk970 != 0) {
                    const char* pName =
                        pSnd->mpArchive->GetSoundLabelString(0x88);
                    if (pName[7] == 'B' && pName[8] == 'G' &&
                        pName[9] == 'M') {
                        goto count;
                    }
                }

                ((RPSndAudioMgrVt*)pSnd)->V44(pSnd->mHandle928, 0x88);
            }

        count:
            pObj->mCounter++;
        }

        if (pObj->mpFlags->mUnk22 != 0) {
            pObj->mUnk3C = 2;
            pObj->mUnk40 = -1;
            pObj->mpFlags->clear();
        }
    }

    fn_8031B3C0(pObj->mpState);
    fn_8031F28C(pObj->mpRenderer, 0);
}


extern "C" s32 fn_8032E4B4(Unk8032E43C* pObj) __attribute__((never_inline));
extern "C" s32 fn_8032E43C(Unk8032E43C* pObj) __attribute__((never_inline));
extern "C" s32 fn_8032E2C4(Unk8032E2C4* pObj);

/**
 * @brief View of the pin setter object held at offset 0x18 of the scene
 */
struct Unk8032C39CLaneData {
    u8 pad_00[0x4EC];              // at 0x0
    f32 mField4EC;                 // at 0x4EC
    f32 mField4F0;                 // at 0x4F0
    s32 mField4F4;                 // at 0x4F4
    u8 mField4F8;                  // at 0x4F8
    u8 mField4F9;                  // at 0x4F9
    u8 mField4FA;                  // at 0x4FA
    u8 pad_4FB[0x50C - 0x4FB];     // at 0x4FB
    u8 mField50C;                  // at 0x50C
};

/**
 * @brief Tests whether the selected entry of the lane table is active
 *
 * @param pObj Lane table
 */
static inline u8 IsEntryActive(Unk8032E2C4* pObj) {
    if (pObj->mUnk08 == pObj->mUnk18) {
        s32 mode = pObj->mUnk0C;

        if (mode == 0) {
            return 0;
        }

        if (mode == 1) {
            Unk8032E2C4Entry* pEntry =
                &pObj[pObj->mUnk10].mEntries[pObj->mUnk08];
            Unk8032E43C* pSet = &pEntry->mSetA;

            s32 count = 0;
            for (s32 i = 0; i < pSet->mCount; i++) {
                if (pSet->mBits[i / 30] & (1 << (i % 30))) {
                    count++;
                }
            }

            if (count == 0) {
                return 0;
            }
        }

        if (mode == 2) {
            Unk8032E2C4Entry* pEntry =
                &pObj[pObj->mUnk10].mEntries[pObj->mUnk08];
            Unk8032E43C* pSet = &pEntry->mSetB;

            s32 count = 0;
            for (s32 i = 0; i < pSet->mCount; i++) {
                if (pSet->mBits[i / 30] & (1 << (i % 30))) {
                    count++;
                }
            }

            if (count == 0) {
                return 0;
            }
        }

        return 1;
    }

    return pObj->mUnk0C == 1;
}

/**
 * @brief Tests whether the given pin status is a split
 *
 * @param rStatus Pin status
 */
static inline bool IsSplitPinStatus(const Bowling::PinStatus& rStatus) {
    if (lbl_804BF998 != 0) {
        return true;
    }

    if (rStatus.pinBits[0] & 1) {
        return false;
    }

    s32 pinOrder[10] = {3, 2, 4, 1, 3, 5, 0, 2, 4, 6};
    u32 pinMask = 0;
    for (s32 i = 0; i < rStatus.pinCount; i++) {
        if (rStatus.pinBits[i / 30] & (1 << (i % 30))) {
            pinMask |= 1 << pinOrder[i];
        }
    }

    for (s32 j = 0; j < 5; j++) {
        if (!(pinMask & (1 << j))) {
            continue;
        }
        if (pinMask & (1 << (j + 1))) {
            continue;
        }
        for (s32 k = j + 2; k < 7; k++) {
            if (pinMask & (1 << k)) {
                return true;
            }
        }
    }

    return false;
}

/**
 * @brief Plays a system sound effect unless the id names a BGM track
 *
 * @param id Sound id
 */
static inline void PlayBowSceneSound(u32 id) {
    Unk8032C144Snd* pSnd = (Unk8032C144Snd*)spInstance__13RPSndAudioMgr;

    if (pSnd->mUnk970 != 0) {
        const char* pName = pSnd->mpArchive->GetSoundLabelString(id);
        if (pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M') {
            return;
        }
    }

    ((RPSndAudioMgrVt*)pSnd)->V44(pSnd->mHandle928, id);
}

/**
 * @brief Updates the lane table and the sounds of the second bowling state
 *
 * @param pObj Scene object
 */
// TODO(fork): partial port of the large state update; registers and the
// scoring table's loop temporaries still differ from retail.
extern "C" void fn_8032C39C(Bowling::Unk8032EA58* pObj) {
    if (pObj->view_0x34.field_0x40 == 0) {
        lbl_804BF9E9 = 0;
        lbl_804BF9E8 = 0;

        Unk8032E528State* pState =
            (Unk8032E528State*)pObj->view_0x00.pUnk_0x10;
        if (pState->mUnk328 != 3) {
            pState->mUnk328 = 3;
            pState->mUnk32C = -1;
            pState->mUnk334 = 0;
        }

        Bowling::LaneContext* pLaneArg =
            pObj->view_0x00.pLaneManager->pLanes[0];
        s32 selIdx =
            ((Unk8032E2C4*)pObj->view_0x00.pUnk_0x14)->vf0C();
        u8* pPinBytes = (u8*)pObj->view_0x34.pUnk_0x50;
        fn_803231A4(pObj->view_0x00.pUnk_0x18, pObj->view_0x00.pUnk_0x28,
                    pObj->view_0x00.pUnk_0x20, pLaneArg,
                    pObj->view_0x00.pUnk_0x0C, pPinBytes[selIdx], 0.0f);

        f32 f0;
        f32 f1;
        f1 = pObj->view_0x34.field_0x5C;
        f0 = pObj->view_0x34.field_0x58;
        Unk8032C39CLaneData* pSetter =
            (Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18;
        pSetter->mField4F0 = f0;
        pSetter->mField4EC = f1;

        fn_8031FDC4(pObj->view_0x00.pUnk_0x0C, 1, 0);
        Bowling::fn_80327330(
            pObj->view_0x00.pLaneManager->pLanes[0],
            &((Unk8032E2C4*)pObj->view_0x00.pUnk_0x14)->mPinStatus);

        s32 active = IsEntryActive((Unk8032E2C4*)pObj->view_0x00.pUnk_0x14);
        Bowling::ResetPinSetterState(
            pObj->view_0x00.pLaneManager->pLanes[0], active);

        Bowling::LaneContext* pLaneReset =
            pObj->view_0x00.pLaneManager->pLanes[0];
        pLaneReset->field_1EC4 = 0;
        pLaneReset->field_1EC0 = 0;

        ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->setFlag(3);
        ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->mBytes[0x23] = 1;
        ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->mBytes[0x2F] = 0;

        fn_80347C9C(pObj->view_0x00.pUnk_0x28,
                    ((Unk8032E2C4*)pObj->view_0x00.pUnk_0x14)->vf0C());
        pObj->view_0x34.field_0x60 = 0;
        pObj->view_0x34.field_0x38 = 0;
        pObj->view_0x34.field_0x55 = 0;
        pObj->view_0x34.field_0x56 = 0;
        pObj->view_0x34.field_0x57 = 0;
        ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->clearFlag(4);
        ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->clearFlag(1);
        ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->clearFlag(5);
        fn_8032B558((Unk8032B558*)pObj, 1);
        pObj->bytes_0x70.unk70 = 0;
    } else {
        ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->mBytes[0x23] = 0;
    }

    fn_80322B68((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18, 0, -1.0f,
                -1.0f);

    pObj->view_0x34.field_0x58 =
        ((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)->mField4F0;
    pObj->view_0x34.field_0x5C =
        ((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)->mField4EC;

    ((Bowling::NpcLaneDataHolder*)pObj->view_0x00.pUnk_0x0C)
        ->subData.field_0x18 =
        ((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)->mField4EC;
    ((Unk8032E528State*)pObj->view_0x00.pUnk_0x10)->mUnk19C =
        ((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)->mField4EC;

    ((Bowling::NpcLaneDataHolder*)pObj->view_0x00.pUnk_0x0C)
        ->subData.field_0x1C =
        ((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)->mField4F0;
    ((Unk8032E528State*)pObj->view_0x00.pUnk_0x10)->mUnk198 =
        ((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)->mField4F0;

    ((Unk8032E528State*)pObj->view_0x00.pUnk_0x10)->mUnk1A8 =
        ((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)->mField50C;

    ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->mBytes[2] =
        (((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)->mField50C == 0);
    ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->mBytes[0x22] = 0;

    ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->mBytes[3] =
        (((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)->mField50C == 0);
    ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->mBytes[0x22] = 0;

    ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->mBytes[0x2C] =
        ((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)->mField50C;

    if (fn_8031B3C0(pObj->view_0x00.pUnk_0x10) > 0.02f ||
        pObj->view_0x34.field_0x40 < 10) {
        fn_8031B3C0(pObj->view_0x00.pUnk_0x10);
        fn_8031F28C(pObj->view_0x00.pUnk_0x0C, 0);
    }

    fn_8032212C(pObj->view_0x00.pUnk_0x18);

    if (((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)->mField4F8 != 0) {
        Unk8032E528State* pState1 =
            (Unk8032E528State*)pObj->view_0x00.pUnk_0x10;
        if (pState1->mUnk328 != 4) {
            pState1->mUnk328 = 4;
            pState1->mUnk32C = -1;
            pState1->mUnk334 = 0;
        }

        Unk8032E528Flags* pFlags1 =
            (Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04;
        pFlags1->mBytes[0x21] = 0;
        pFlags1->mBytes[0x25] = 0;
        pFlags1->mBytes[0x22] = 0;
        fn_801EE518(pObj->view_0x00.pUnk_0x2C, 0);
    } else {
        Unk8032E528Flags* pFlags1 =
            (Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04;
        pFlags1->mBytes[0x21] = 1;
        pFlags1->mBytes[0x25] =
            (((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)->mField4F4 ==
             1);
        pFlags1->mBytes[0x22] = 0;
    }

    if (((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)->mField4F9 != 0) {
        ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->clearFlag(2);
        ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->clearFlag(3);

        if (((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)->mField4FA !=
            0) {
            bool over = pObj->view_0x00.pLaneManager->pLanes[0]
                            ->throwContext.direction.z > 1.7f;

            Unk8032E528State* pState2 =
                (Unk8032E528State*)pObj->view_0x00.pUnk_0x10;
            if (pState2->mUnk328 != 5) {
                pState2->mUnk328 = 5;
                pState2->mUnk32C = -1;
                pState2->mUnk334 = 0;
            }
            pState2->mUnk348 = over ? 1 : 0;
            pObj->view_0x34.field_0x3C = 3;
            pObj->view_0x34.field_0x40 = -1;
            fn_801EE518(pObj->view_0x00.pUnk_0x2C, 1);
        } else {
            Unk8032E528State* pState2 =
                (Unk8032E528State*)pObj->view_0x00.pUnk_0x10;
            pState2->mUnk194 = 1.0f;
            pState2->mUnk1A0 = -1;
        }
    }

    if (pObj->view_0x00.pLaneManager->pLanes[0]->throwContext.flag_0xF8 !=
        0) {
        pObj->view_0x34.field_0x3C = 3;
        pObj->view_0x34.field_0x40 = -1;
        pObj->bytes_0x70.unk70 = 1;
        fn_801EE518(pObj->view_0x00.pUnk_0x2C, 1);
    }

    Bowling::RPBowTrajectoryGuide* pTraj =
        ((Bowling::SceneObjectManager*)pObj->view_0x00.pUnk_0x08)
            ->entities.trajectoryGuide;
    if (pObj->view_0x34.field_0x40 == 0) {
        pTraj->Reset();
    }

    pTraj->mStartX =
        ((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)->mField4F0;
    pTraj->mAngle =
        ((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)->mField4EC;
    pTraj->mActiveModelIndex =
        (((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)->mField4F4 != 1);
    pTraj->unk_0x5C =
        ((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)->mField50C;
    pTraj->mLimitCenter = 0.0f;
    pTraj->mLimitWidth = 6.8f;
    pTraj->mIsVisible =
        (((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)->mField4F8 == 0);

    if (((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)->mField4F9 != 0) {
        ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->clearFlag(6);
    } else {
        pObj->view_0x34.field_0x60++;
        ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->mBytes[0x2F] =
            fn_80322114(pObj->view_0x00.pUnk_0x18);

        if ((s32)fn_80347A80(pObj->view_0x00.pUnk_0x28) == 0) {
            if (((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)
                    ->mField50C != 0) {
                pObj->view_0x34.field_0x60 = 0;
            }

            if (pObj->view_0x34.field_0x60 > 0x28 &&
                ((Unk8032C39CLaneData*)pObj->view_0x00.pUnk_0x18)
                        ->mField4F8 == 0) {
                ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->setFlag(6);
            } else {
                ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->clearFlag(6);
            }
        } else if (((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)
                       ->mBytes[6] == 0) {
            bool hit =
                fn_80347A80(pObj->view_0x00.pUnk_0x28) > 250.0f ||
                fn_803479A8(pObj->view_0x00.pUnk_0x28) != 0 ||
                fn_80347898(pObj->view_0x00.pUnk_0x28) != 0 ||
                fn_80347808(pObj->view_0x00.pUnk_0x28) != 0 ||
                fn_803477C0(pObj->view_0x00.pUnk_0x28) != 0 ||
                fn_80347778(pObj->view_0x00.pUnk_0x28) != 0 ||
                fn_803478E0(pObj->view_0x00.pUnk_0x28) != 0 ||
                fn_80347A38(pObj->view_0x00.pUnk_0x28) != 0;

            if (hit) {
                pObj->view_0x34.field_0x60 = 0;
            }
            if (pObj->view_0x34.field_0x60 == 0x12C) {
                ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->setFlag(6);
            }
        } else if (pObj->view_0x34.field_0x60 > 0x186) {
            bool hit =
                fn_80347A80(pObj->view_0x00.pUnk_0x28) > 250.0f ||
                fn_803479A8(pObj->view_0x00.pUnk_0x28) != 0 ||
                fn_80347898(pObj->view_0x00.pUnk_0x28) != 0 ||
                fn_80347808(pObj->view_0x00.pUnk_0x28) != 0 ||
                fn_803477C0(pObj->view_0x00.pUnk_0x28) != 0 ||
                fn_80347778(pObj->view_0x00.pUnk_0x28) != 0 ||
                fn_803478E0(pObj->view_0x00.pUnk_0x28) != 0 ||
                fn_80347A38(pObj->view_0x00.pUnk_0x28) != 0;

            if (hit) {
                ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->clearFlag(6);
                pObj->view_0x34.field_0x60 = 0;
            }
        }
    }

    if (pObj->view_0x34.field_0x38 == 0) {
        if (pObj->view_0x00.pLaneManager->pLanes[0]
                ->throwContext.isGutterBall != 0) {
            PlayBowSceneSound(0x34);
            pObj->view_0x34.field_0x38 = 1;
        }
    }

    if (!IsEntryActive((Unk8032E2C4*)pObj->view_0x00.pUnk_0x14)) {
        if (pObj->view_0x34.field_0x55 == 0) {
            if (fn_803248F8(pObj->view_0x00.pLaneManager->pLanes[0]) >= 7) {
                PlayBowSceneSound(0x31);
                pObj->view_0x34.field_0x55 = 1;
            }
        }

        if (pObj->view_0x34.field_0x56 == 0) {
            if (fn_803248F8(pObj->view_0x00.pLaneManager->pLanes[0]) >=
                10) {
                PlayBowSceneSound(0x2F);
                ((RPBowBallSndObject*)pObj->view_0x34.pUnk_0x34)
                    ->startSound((u32)0x54);
                pObj->view_0x34.field_0x56 = 1;
            }
        }
    }

    if (pObj->view_0x34.field_0x57 == 0) {
        if (pObj->view_0x00.pLaneManager->pLanes[0]
                ->throwContext.flag_0xD1 != 0) {
            ((RPBowBallSndObject*)pObj->view_0x34.pUnk_0x34)
                ->startSound((u32)0x37);
            pObj->view_0x34.field_0x57 = 1;
            pObj->view_0x34.field_0x38 = 1;
        }
    }

    nw4r::math::VEC3 pos(0.0f, 0.0f, 60.0f);
    ((RPBowBallSndObject*)pObj->view_0x34.pUnk_0x34)->set3DPosition(pos);

    if (Bowling::fn_80324B10(pObj->view_0x00.pLaneManager->pLanes[0]) ==
        0) {
        return;
    }

    fn_801EE518(pObj->view_0x00.pUnk_0x2C, 1);
    pObj->bytes_0x70.field_0x71 = 0;
    ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->clearFlag(3);
    ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->clearFlag(2);

    Unk8032E2C4* pSelOld = (Unk8032E2C4*)pObj->view_0x00.pUnk_0x14;
    Bowling::PinStatus oldStatus = pSelOld->mPinStatusCopy;
    s32 wasActive = IsEntryActive(pSelOld);

    Bowling::PinStatus status;
    Bowling::fn_80324994(&status, pObj->view_0x00.pLaneManager->pLanes[0]);
    Bowling::PinStatus newStatus = status;
    Unk8032E2C4* pSel = (Unk8032E2C4*)pObj->view_0x00.pUnk_0x14;
    if (pSel->mUnk24 != 0) {
        fn_80324AA8(&newStatus);
    }

    pSel->mPinStatus = newStatus;
    pSel->mPinStatusCopy = newStatus;
    pSel->mUnk1C = 0;
    pSel->mUnk1D = 0;
    pSel->mUnk30 = 0;

    *(Bowling::PinStatus*)(&pSel[pSel->mUnk10]
                                .mEntries[pSel->mUnk08]
                                .mSetA +
                            pSel->mUnk0C) = newStatus;
    pSel[pSel->mUnk10].mEntries[pSel->mUnk08].mFlags[pSel->mUnk0C] = 1;

    for (s32 i = 0; i < 11; i++) {
        s32 score = -1;

        if (i == pSel->mUnk18) {
            if (pSel[pSel->mUnk10].mEntries[i].mFlags[0] != 0 &&
                fn_8032E4B4(&pSel[pSel->mUnk10].mEntries[i].mSetA) ==
                    0) {
                if (pSel[pSel->mUnk10].mEntries[i].mFlags[1] != 0 &&
                    fn_8032E4B4(
                        &pSel[pSel->mUnk10].mEntries[i].mSetB) == 0) {
                    if (pSel[pSel->mUnk10].mEntries[i].mFlags[2] != 0) {
                        score =
                            fn_8032E43C(
                                &pSel[pSel->mUnk10].mEntries[i].mSetC) +
                            20;
                    }
                } else {
                    if (pSel[pSel->mUnk10].mEntries[i].mFlags[2] != 0) {
                        score =
                            fn_8032E43C(
                                &pSel[pSel->mUnk10].mEntries[i].mSetC) +
                            10;
                    }
                }
            } else {
                if (pSel[pSel->mUnk10].mEntries[i].mFlags[1] != 0) {
                    if (fn_8032E4B4(
                            &pSel[pSel->mUnk10].mEntries[i].mSetB) !=
                        0) {
                        score = fn_8032E43C(
                            &pSel[pSel->mUnk10].mEntries[i].mSetB);
                    } else if (pSel[pSel->mUnk10].mEntries[i].mFlags[2] !=
                               0) {
                        score =
                            fn_8032E43C(
                                &pSel[pSel->mUnk10].mEntries[i].mSetC) +
                            10;
                    }
                }
            }
        } else {
            if (pSel[pSel->mUnk10].mEntries[i].mFlags[0] != 0 &&
                fn_8032E4B4(&pSel[pSel->mUnk10].mEntries[i].mSetA) ==
                    0) {
                if (pSel[pSel->mUnk10].mEntries[i + 1].mFlags[0] != 0 &&
                    fn_8032E4B4(
                        &pSel[pSel->mUnk10].mEntries[i + 1].mSetA) ==
                        0) {
                    if (i + 1 == pSel->mUnk18) {
                        if (pSel[pSel->mUnk10].mEntries[i + 1].mFlags[1] !=
                            0) {
                            score = fn_8032E43C(
                                        &pSel[pSel->mUnk10]
                                             .mEntries[i + 1]
                                             .mSetB) +
                                    20;
                        }
                    } else {
                        if (pSel[pSel->mUnk10].mEntries[i + 2].mFlags[0] !=
                            0) {
                            score = fn_8032E43C(
                                        &pSel[pSel->mUnk10]
                                             .mEntries[i + 2]
                                             .mSetA) +
                                    20;
                        }
                    }
                } else {
                    if (pSel[pSel->mUnk10].mEntries[i + 1].mFlags[1] !=
                        0) {
                        score = fn_8032E43C(
                                    &pSel[pSel->mUnk10].mEntries[i + 1]
                                         .mSetB) +
                                10;
                    }
                }
            } else {
                if (pSel[pSel->mUnk10].mEntries[i].mFlags[1] != 0 &&
                    fn_8032E4B4(
                        &pSel[pSel->mUnk10].mEntries[i].mSetB) == 0) {
                    if (pSel[pSel->mUnk10].mEntries[i + 1].mFlags[0] !=
                        0) {
                        score = fn_8032E43C(
                                    &pSel[pSel->mUnk10].mEntries[i + 1]
                                         .mSetA) +
                                10;
                    }
                } else {
                    if (pSel[pSel->mUnk10].mEntries[i].mFlags[1] != 0) {
                        score = fn_8032E43C(
                            &pSel[pSel->mUnk10].mEntries[i].mSetB);
                    }
                }
            }
        }

        if (score != -1) {
            pSel[pSel->mUnk10].mEntries[i].mScore = score;
            pSel[pSel->mUnk10].mEntries[i].mHasScore = 1;
        }
    }

    pSel->mUnk25 = 0;
    s32 done = 0;

    if (pSel->mUnk08 == pSel->mUnk18) {
        if (pSel->mUnk0C == 1) {
            if (fn_8032E4B4(
                    &pSel[pSel->mUnk10].mEntries[pSel->mUnk08].mSetA) !=
                    0 &&
                fn_8032E4B4(
                    &pSel[pSel->mUnk10].mEntries[pSel->mUnk08].mSetB) !=
                    0) {
                done = 1;
            }
        }

        if (pSel->mUnk0C == 2) {
            done = 1;
        }

        if (pSel[pSel->mUnk10].mEntries[pSel->mUnk08].mFlags[2] != 0) {
            pSel->mUnk25 = 1;
            for (s32 i = 0; i <= pSel->mUnk18; i++) {
                for (s32 j = 0; j < 3; j++) {
                    if (pSel[pSel->mUnk10].mEntries[i].mFlags[j] != 0 &&
                        fn_8032E4B4(
                            &pSel[pSel->mUnk10].mEntries[i].mSetA + j) !=
                            0) {
                        pSel->mUnk25 = 0;
                    }
                }
            }
        }
    } else {
        if (fn_8032E4B4((Unk8032E43C*)&newStatus) == 0 &&
            pSel->mUnk0C == 0) {
            done = 1;
        }
        if (pSel->mUnk0C == 1) {
            done = 1;
        }
    }

    if (fn_8032E4B4((Unk8032E43C*)&newStatus) != 0) {
        if (pSel->mUnk0C != 0 &&
            fn_8032E4B4(
                &pSel[pSel->mUnk10]
                     .mEntries[pSel->mUnk08]
                     .mSetA +
                (pSel->mUnk0C - 1)) != 0) {
            s32 a = fn_8032E43C((Unk8032E43C*)&newStatus);
            s32 b = fn_8032E43C(&pSel[pSel->mUnk10]
                                     .mEntries[pSel->mUnk08]
                                     .mSetA +
                                 (pSel->mUnk0C - 1));
            pSel->mUnk20 = a - b;
        } else {
            pSel->mUnk20 = fn_8032E43C((Unk8032E43C*)&newStatus);
        }
    } else {
        if (pSel->mUnk0C == 0 ||
            fn_8032E4B4(&pSel[pSel->mUnk10]
                             .mEntries[pSel->mUnk08]
                             .mSetA +
                         (pSel->mUnk0C - 1)) == 0) {
            pSel->mUnk1C = 1;
        } else {
            pSel->mUnk1D = 1;
        }
        pSel->mUnk20 = 10;
    }

    s32 total = 0;
    for (s32 i = 0; i < 11; i++) {
        if (pSel[pSel->mUnk10].mEntries[i].mHasScore != 0) {
            total += pSel[pSel->mUnk10].mEntries[i].mScore;
            pSel[pSel->mUnk10].mEntries[i].mTotalScore = total;
        }
    }

    pSel->mUnk30 = 0;
    for (s32 lane = 0; lane < 11; lane++) {
        for (s32 j = 0; j < 3; j++) {
            if (pSel[pSel->mUnk10].mEntries[lane].mFlags[j] == 0) {
                continue;
            }

            s32 flag = 0;
            if (fn_8032E4B4(
                    &pSel[pSel->mUnk10].mEntries[lane].mSetA + j) == 0) {
                if (j == 0 ||
                    fn_8032E4B4(&pSel[pSel->mUnk10]
                                     .mEntries[lane]
                                     .mSetA +
                                 (j - 1)) == 0) {
                    flag = 1;
                }
            }

            if (flag != 0) {
                pSel->mUnk30++;
            } else {
                pSel->mUnk30 = 0;
            }
        }
    }

    if (done != 0) {
        pSel->mUnk0C = 0;
        pSel->mUnk10++;
        if (pSel->mUnk10 == pSel->mUnk34) {
            pSel->mUnk08++;
            pSel->mUnk10 = 0;
        }
    } else {
        pSel->mUnk0C++;
    }

    if (fn_8032E2C4(pSel) == 0) {
        fn_80324AF4(&pSel->mPinStatus, 10);
    }

    pSel->mUnk14 = 0;
    pObj->view_0x34.field_0x3C = 4;
    pObj->view_0x34.field_0x40 = -1;
    pObj->view_0x34.field_0x54 = 0;

    if (wasActive == 0) {
        if (CountFlags(((Unk8032E2C4*)pObj->view_0x00.pUnk_0x14)->mPinStatusCopy.pinBits,
                       ((Unk8032E2C4*)pObj->view_0x00.pUnk_0x14)->mPinStatusCopy.pinCount) == 0) {
            if (((Unk8032E2C4*)pObj->view_0x00.pUnk_0x14)->mUnk30 >= 2) {
                fn_801F5524(
                    ((Unk8032ADD8Local*)pObj->view_0x00.pUnk_0x2C)->mpMgr,
                    1, 2);
            } else {
                fn_801F5524(
                    ((Unk8032ADD8Local*)pObj->view_0x00.pUnk_0x2C)->mpMgr,
                    1, 1);
            }
            ((Unk8032E528Flags*)pObj->view_0x00.pUnk_0x04)->setFlag(0x26);
            pObj->view_0x34.field_0x54 = 1;
        }
    } else {
        if (CountFlags(((Unk8032E2C4*)pObj->view_0x00.pUnk_0x14)->mPinStatusCopy.pinBits,
                       ((Unk8032E2C4*)pObj->view_0x00.pUnk_0x14)->mPinStatusCopy.pinCount) == 0) {
            if (IsSplitPinStatus(oldStatus)) {
                fn_801F5524(
                    ((Unk8032ADD8Local*)pObj->view_0x00.pUnk_0x2C)->mpMgr,
                    1, 0);
                pObj->view_0x34.field_0x54 = 1;
            }
        }
    }

    if (wasActive == 0) {
        if (CountFlags(((Unk8032E2C4*)pObj->view_0x00.pUnk_0x14)->mPinStatusCopy.pinBits,
                       ((Unk8032E2C4*)pObj->view_0x00.pUnk_0x14)->mPinStatusCopy.pinCount) >= 4 &&
            CountFlags(((Unk8032E2C4*)pObj->view_0x00.pUnk_0x14)->mPinStatusCopy.pinBits,
                       ((Unk8032E2C4*)pObj->view_0x00.pUnk_0x14)->mPinStatusCopy.pinCount) <= 9) {
            PlayBowSceneSound(0x32);
        }
    } else {
        if (CountFlags(((Unk8032E2C4*)pObj->view_0x00.pUnk_0x14)->mPinStatusCopy.pinBits,
                       ((Unk8032E2C4*)pObj->view_0x00.pUnk_0x14)->mPinStatusCopy.pinCount) == 0) {
            if (IsSplitPinStatus(oldStatus)) {
                PlayBowSceneSound(0x33);
                pObj->bytes_0x70.field_0x71 = 1;
            } else {
                PlayBowSceneSound(0x30);
            }
            ((RPBowBallSndObject*)pObj->view_0x34.pUnk_0x34)
                ->startSound((u32)0x55);
        } else {
            s32 newStanding =
                CountFlags(((Unk8032E2C4*)pObj->view_0x00.pUnk_0x14)->mPinStatusCopy.pinBits,
                           ((Unk8032E2C4*)pObj->view_0x00.pUnk_0x14)->mPinStatusCopy.pinCount);
            s32 oldStanding = 0;
            for (s32 i = 0; i < oldStatus.pinCount; i++) {
                if (oldStatus.pinBits[i / 30] & (1 << (i % 30))) {
                    oldStanding++;
                }
            }

            if (newStanding != oldStanding) {
                PlayBowSceneSound(0x36);
            } else if (pObj->view_0x34.field_0x38 == 0) {
                PlayBowSceneSound(0x35);
            }
        }
    }

    pObj->view_0x34.field_0x5C = 0.0f;
    pObj->view_0x34.field_0x58 = 0.0f;
}

/**
 * @brief Counts the flags that are set
 *
 * @param pObj Set
 */
extern "C" s32 fn_8032E4B4(Unk8032E43C* pObj) __attribute__((never_inline)) {
    s32 count = 0;

    for (s32 i = 0; i < pObj->mCount; i++) {
        if (pObj->mBits[i / 30] & (1 << (i % 30))) {
            count++;
        }
    }

    return count;
}

/**
 * @brief Counts the flags that are not set
 *
 * @param pObj Set
 */
extern "C" s32 fn_8032E43C(Unk8032E43C* pObj) __attribute__((never_inline));
extern "C" s32 fn_8032E43C(Unk8032E43C* pObj) __attribute__((never_inline)) {
    s32 count = 0;

    for (s32 i = 0; i < pObj->mCount; i++) {
        if (pObj->mBits[i / 30] & (1 << (i % 30))) {
            count++;
        }
    }

    return pObj->mCount - count;
}

/**
 * @brief Tells whether the entry the object points at holds any flag
 *
 * @param pObj Object
 */
extern "C" s32 fn_8032E2C4(Unk8032E2C4* pObj) {
    if (pObj->mUnk08 == pObj->mUnk18) {
        s32 mode = pObj->mUnk0C;

        if (mode == 0) {
            return 0;
        }

        if (mode == 1) {
            Unk8032E2C4Entry* pEntry = &pObj[pObj->mUnk10].mEntries[pObj->mUnk08];

            s32 count = 0;
            for (s32 i = 0; i < pEntry->mSetA.mCount; i++) {
                if (pEntry->mSetA.mBits[i / 30] & (1 << (i % 30))) {
                    count++;
                }
            }

            if (count == 0) {
                return 0;
            }
        }

        if (mode == 2) {
            Unk8032E2C4Entry* pEntry = &pObj[pObj->mUnk10].mEntries[pObj->mUnk08];

            s32 count = 0;
            for (s32 i = 0; i < pEntry->mSetB.mCount; i++) {
                if (pEntry->mSetB.mBits[i / 30] & (1 << (i % 30))) {
                    count++;
                }
            }

            if (count == 0) {
                return 0;
            }
        }

        return 1;
    }

    return pObj->mUnk0C == 1;
}

/**
 * @brief Advances the demo skip state of the object and plays its skip sound
 *
 * @param pObj Scene object
 */
// TODO(fork): 94.33% registers: the inline set check's loop temporaries and
// the sound-cue block use different callee-saved registers.
extern "C" void fn_8032BA7C(Unk8032B6B4* pObj) {
    if (pObj->mUnk40 == 0) {
        Unk8032E528State* pState = pObj->mpState;

        if (pState->mUnk328 != 10) {
            pState->mUnk328 = 10;
            pState->mUnk32C = -1;
            pState->mUnk334 = 0;
        }

        Bowling::LaneContext* pLane = pObj->mpLane->pLanes[0];
        pLane->throwContext.flag_0xAC = 1;
        pLane->throwContext.flag_0x58 = 0;
        pLane->throwContext.field_0x104 = 0;
        pObj->mUnk64 = 0;

        if (pObj->mpSel->vf10()) {
            pObj->mpFlags->setFlag(0x1E);
            pObj->mUnk64 = 1;
        } else if (!pObj->mpSel->vf18()) {
            pObj->mpFlags->setFlag(0x20);
            pObj->mUnk64 = 1;
        }

        pObj->mUnk44 = 0;
        pObj->mUnk48 = 0;
        pObj->mpFlags->setFlag(0x27);
        lbl_804BF9E8 = 1;
        lbl_804BF9E9 = 1;
    }

    bool flag = false;

    if (pObj->mpLane->pLanes[0]->throwContext.flag_0xF9 != 0) {
        if (pObj->mUnk40 != 0 && pObj->mUnk64 == 0) {
            if (pObj->mpSel->vf14()) {
                u8 value = pObj->mUnk71;
                Unk8032E528Flags* pFlags = pObj->mpFlags;

                pFlags->mBytes[0x1F] = 1;
                pFlags->mBytes[0x2D] = value;
                pFlags->mBytes[0x22] = 0;
            } else {
                pObj->mpFlags->setFlag(0x20);
            }
        }
    }

    if (Bowling::fn_80324B10(pObj->mpLane->pLanes[0]) != 0) {
        pObj->mUnk44++;

        if (CountFlags(pObj->mpSel->mSet.mBits,
                       pObj->mpSel->mSet.mCount) == 0) {
            if (pObj->mUnk44 == 1) {
                lbl_804BF9E9 = 0;
                Bowling::LaneContext* pLane = pObj->mpLane->pLanes[0];

                pLane->throwContext.flag_0xAC = 1;
                pLane->throwContext.flag_0x58 = 0;
                pLane->throwContext.field_0x104 = 0;

                Unk8032E528State* pState = pObj->mpState;
                if (pState->mUnk328 != 11) {
                    pState->mUnk328 = 11;
                    pState->mUnk32C = -1;
                    pState->mUnk334 = 0;
                }
                pObj->mUnk48 = 0;
            }
            if (pObj->mUnk44 == 2) {
                lbl_804BF9E9 = 1;
                Bowling::LaneContext* pLane = pObj->mpLane->pLanes[0];

                pLane->throwContext.flag_0xAC = 1;
                pLane->throwContext.flag_0x58 = 0;
                pLane->throwContext.field_0x104 = 0;

                Unk8032E528State* pState = pObj->mpState;
                if (pState->mUnk328 != 12) {
                    pState->mUnk328 = 12;
                    pState->mUnk32C = -1;
                    pState->mUnk334 = 0;
                }
                pObj->mUnk48 = 0;
            }
            if (pObj->mUnk44 >= 3 && pObj->mUnk48 > 0xB4) {
                flag = true;
            }
        } else if (pObj->mUnk48 > 0x8C) {
            flag = true;
        }
    }

    if (pObj->mUnk44 >= 2) {
        pObj->mpLane->pLanes[0]->throwContext.field_0xB0 = 0x5A;
    }

    pObj->mUnk48++;
    pObj->mpLane->pLanes[0]->throwContext.animationMode =
        (pObj->mUnk44 >= 2) + 1;
    if (pObj->mUnk4C != 0) {
        flag = false;
    }

    if (fn_80347AC4(pObj->mpPad) != 0) {
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            lbl_80392B58, fn_80347B0C(pObj->mpPad));
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            lbl_80392B58 + 0x23, fn_80347B0C(pObj->mpPad));
        pObj->mpFlags->mUnk30 = 0;
        flag = true;
    }

    if (!flag) {
        return;
    }

    Unk8032E2C4* pSel = pObj->mpSel;

    if (pSel->mUnk25 != 0) {
        pObj->mUnk3C = 6;
        pObj->mUnk40 = -1;
    } else if (pSel->mUnk08 > pSel->mUnk18) {
        pObj->mUnk3C = 9;
        pObj->mUnk40 = -1;
    } else {
        s32 active;

        if (pSel->mUnk08 == pSel->mUnk18) {
            s32 mode = pSel->mUnk0C;

            if (mode == 0) {
                active = 0;
                goto laneStateReady;
            }

            if (mode == 1) {
                Unk8032E2C4Entry* pEntry =
                    &pSel[pSel->mUnk10].mEntries[pSel->mUnk08];
                s32 count = 0;
                for (s32 i = 0; i < pEntry->mSetA.mCount; i++) {
                    if (pEntry->mSetA.mBits[i / 30] & (1 << (i % 30))) {
                        count++;
                    }
                }
                if (count == 0) {
                    active = 0;
                    goto laneStateReady;
                }
            }

            if (mode == 2) {
                Unk8032E2C4Entry* pEntry =
                    &pSel[pSel->mUnk10].mEntries[pSel->mUnk08];
                s32 count = 0;
                for (s32 i = 0; i < pEntry->mSetB.mCount; i++) {
                    if (pEntry->mSetB.mBits[i / 30] & (1 << (i % 30))) {
                        count++;
                    }
                }
                if (count == 0) {
                    active = 0;
                    goto laneStateReady;
                }
            }

            active = 1;
        } else {
            active = pSel->mUnk0C == 1;
        }

    laneStateReady:
        if (active) {
            pObj->mUnk3C = 2;
            pObj->mUnk40 = -1;
        } else {
            pObj->mUnk3C = 1;
            pObj->mUnk40 = -1;
        }

        if (pObj->mUnk54 != 0) {
            fn_801F5524(pObj->mpLocal->mp6C, 1, 0);
        }
    }

    pObj->mpFlags->clearFlag(0x1E);
    {
        Unk8032E528Flags* pFlags = pObj->mpFlags;

        pFlags->mBytes[0x1F] = 0;
        pFlags->mBytes[0x2D] = 0;
        pFlags->mBytes[0x22] = 0;
    }
    pObj->mpFlags->clearFlag(0x20);
    pObj->mpFlags->clearFlag(0x27);
    pObj->mpLane->field_0x21 = 0;
}

/**
 * @brief Updates the scene: scores the lanes and resets the pin state
 *
 * @param pObj Scene object
 */
extern "C" void fn_8032B6B4(Unk8032B6B4* pObj) {
    if (pObj->mUnk40 == 0) {
        fn_801EE518(pObj->mpLocal, 0);
        lbl_804BF9E9 = 0;

        for (s32 i = 0; i < pObj->mpSel->vf08(); i++) {
            f32 value = fn_801EFA00(pObj->mpLocal->mp68, i);
            fn_8032AFE4(pObj->mpSel, i, value);
            fn_801EF944(pObj->mpLocal->mp68, i);
        }

        for (s32 i = 0; i < pObj->mpSel->vf08(); i++) {
            void* pPane = fn_801F9390(lbl_804BF740, i);
            s32 value = fn_801F7E54(pPane);
            u16 limit = (u16)*(s32*)((u8*)pObj->mpSel + i * 0x344 +
                                    pObj->mpSel->mCount * 0x4C + 0xBC);

            if ((u16)value <= limit) {
                fn_801F7E38(pPane, limit);
            }

            if (limit == 0x12C) {
                *(u8*)((u8*)pPane + 0x3A) = 1;

                if ((u8)fn_801F7E1C(pPane) < 0xFF) {
                    fn_801F7E00(pPane, (u8)(fn_801F7E1C(pPane) + 1));
                }
            }

            if ((u16)value < limit) {
                *(u8*)((u8*)pObj->mpSel + i + 0x2C) = 1;
            } else {
                *(u8*)((u8*)pObj->mpSel + i + 0x2C) = 0;
            }
        }

        fn_8031FDC4(pObj->mpRenderer, 0, 1);

        Bowling::LaneContext* pLane = pObj->mpLane->pLanes[0];

        Bowling::PinStatus status;
        status.pinBits[3] = -1;
        status.pinBits[2] = -1;
        status.pinBits[1] = -1;
        status.pinBits[0] = -1;
        status.pinCount = 10;
        Bowling::fn_80327330(pLane, &status);

        pObj->mpLane->pLanes[0]->throwContext.throwState = 0;
        Bowling::ResetPinSetterState(pObj->mpLane->pLanes[0], 0);

        pObj->mpFlags->setFlag(0x09);
        pObj->mpFlags->mBytes[0x23] = 1;
        pObj->mpFlags->setFlag(0x01);

        Unk8032E528State* pState = pObj->mpState;

        if (pState->mUnk328 != 9) {
            pState->mUnk328 = 9;
            pState->mUnk32C = -1;
            pState->mUnk334 = 0;
        }

        RPSndAudioMgr::instance()->stopStream(0x1E);
        RPSndAudioMgr::instance()->startStreamUnsigned(0x3F);
    }

    bool flag = false;
    if (pObj->mUnk40 != 0 && pObj->mpFlags->mBytes[0x22] != 0) {
        flag = true;
    }

    if (flag) {
        pObj->mpFlags->clearFlag(0x09);
        pObj->mpFlags->clearFlag(0x01);
        pObj->mUnk3C = 7;
        pObj->mUnk40 = -1;
    }

    if (pObj->mUnk40 == 0) {
        fn_8031B3C0(pObj->mpState);
        fn_8031F28C(pObj->mpRenderer, 0);

        nw4r::math::MTX34 mtx;
        fn_8031EFE4(&mtx, pObj->mpRenderer);
        pObj->mpLane->pLanes[0]->throwContext.ballMtx = mtx;
    }

    lbl_804BF9E0 = 0;
    lbl_804BF9D9 = 0;
    lbl_804BF9F8 = 1;
}

/**
 * @brief Switches the lanes of the scene between their two modes
 *
 * @param pObj Scene object
 * @param state New mode
 */
extern "C" void fn_8032B558(Unk8032B558* pObj, bool state) {
    if (state) {
        lbl_804BF9D8 = 0;

        for (s32 i = 0; i < LANE_COUNT; i++) {
            pObj->mpModels->mpObjs[i]->mState = 0;
        }

        for (s32 i = 0; i < LANE_COUNT; i++) {
            pObj->mpModels->mpLanes[i]->mUnk94 = 0;
        }

        pObj->mpModels->mUnk1F4 = 1;
        pObj->mpModels->mpUnk4->mUnk44 = 5;
    } else {
        lbl_804BF9D8 = 1;

        for (s32 i = 0; i < LANE_COUNT; i++) {
            Unk8032B558Obj* pObj2 = pObj->mpModels->mpObjs[i];

            if (pObj->mpSel->vf0C() != i) {
                pObj2->mState = 1;
            }
        }

        for (s32 i = 0; i < LANE_COUNT; i++) {
            pObj->mpModels->mpLanes[i]->mUnk94 = 1;
        }

        pObj->mpModels->mUnk1F4 = 0;
        pObj->mpModels->mpUnk4->mUnk44 = 8;
    }

    pObj->mUnk72 = state;
}

/**
 * @brief Updates the state of the object and plays its system sound effect
 *
 * @param pObj Object
 */
extern "C" void fn_8032B3D8(Unk8032ADD8* pObj) {
    if (pObj->mUnk40 == 0) {
        pObj->mpFlags->set();

        RPSndAudioMgr::instance()->stopStream(0x3C);

        RPSndAudioMgr* pSnd = RPSndAudioMgr::instance();
        if (pSnd->isFanfareDisabled()) {
            const char* pName = pSnd->getSoundArchive().GetSoundLabelString(0x49);
            if (pName[0] == 'B' && pName[1] == 'g' && pName[2] == 'm') {
                goto done;
            }
        }

        pSnd->startSound(pSnd->getWaveSoundHandle(), 0x49u);

    done:
        pObj->mUnk74 = 0;
    }

    if (pObj->mpFlags->mUnk22 != 0 && pObj->mUnk74 == 0) {
        pObj->mUnk74 = 1;
        pObj->mpFlags->clear();
    }

    if (pObj->mUnk74 != 0) {
        pObj->mUnk74++;

        if (pObj->mUnk74 == 0x14) {
            pObj->mpFlags->clear();

            u8 color[4];
            color[0] = lbl_804C6128;
            color[1] = lbl_804C6129;
            color[2] = lbl_804C612A;
            color[3] = lbl_804C612B;

            fn_801F5634(pObj->mpLocal->mpMgr, 1, 0, color);
            pObj->mUnk3C = 5;
            pObj->mUnk40 = -1;
        }
    }
}

/**
 * @brief Resets the five parameters of the object to their defaults
 *
 * @param pObj Object
 */
extern "C" void fn_8032B3AC(Unk8032ADD8* pObj) {
    pObj->mUnk60 = 0.99f;
    pObj->mUnk64 = 10.0f;
    pObj->mUnk68 = 2.0f;
    pObj->mUnk6C = 0.97f;
    pObj->mUnk70 = 0.3f;
}

/**
 * @brief Scores the lanes of the object
 *
 * @param pObj Object
 * @param idx Lane index
 * @param value Running score
 */
// TODO(fork): 99.01% registers: mCount and the lane base still take r10/r11
// the other way round, and the walking entry pointer is copied two slots
// later than retail's.
extern "C" f32 fn_8032AFE4(Unk8032AFE4* pObj, u32 idx, f32 value) {
    s32 count = pObj->mCount;
    Unk8032AFE4Lane* pLane = (Unk8032AFE4Lane*)((u8*)pObj + idx * 0x344);

    for (s32 i = 0; i <= count; i++) {
        Unk8032AFE4Lane* pEntry = (Unk8032AFE4Lane*)((u8*)pLane + i * 0x4C);

        for (s32 j = 0; j < 3; j++) {
            if (pEntry->mFlags[j] == 0) {
                continue;
            }

            s32 x;
            if (j == 0 || CountFlags(pEntry->mSets[j].mBits,
                                    pEntry->mSets[j].mCount) == 0) {
                s32 total = pEntry->mSets[j + 1].mCount;
                x = total - CountFlags(pEntry->mSets[j + 1].mBits, total);
            } else {
                x = CountFlags(pEntry->mSets[j].mBits,
                               pEntry->mSets[j].mCount) -
                    CountFlags(pEntry->mSets[j + 1].mBits,
                               pEntry->mSets[j + 1].mCount);
            }

            value = value * pObj->mUnk60 +
                    pObj->mUnk68 * ((f32)x * (f32)x / pObj->mUnk64);
        }
    }

    s32 sum = 0;
    for (s32 k = 0; k <= pObj->mCount; k++) {
        sum += *(s32*)((u8*)pLane + k * 0x4C + 0xB4);
    }

    return value * pObj->mUnk6C + (f32)sum * pObj->mUnk70;
}

/**
 * @brief Counts the flags that are set and the longest run of set flags, then
 * updates the score of the object from both
 *
 * @param pObj Object
 */
extern "C" void fn_8032AE9C(Unk8032ADD8* pObj) {
    Unk8032ADD8FlagSet* pSet = &pObj->mSet;
    s32 count = 0;
    s32 score = 0;

    for (s32 i = 0; i < pObj->mSet.mCount; i++) {
        if (!pSet->mFlags[i]) {
            continue;
        }

        count++;

        s32 pts;
        if (count >= 1 && count <= 5) {
            pts = 50;
        }
        if (count >= 6 && count <= 10) {
            pts = 50;
        }
        if (count >= 11 && count <= 15) {
            pts = 50;
        }
        if (count >= 16 && count <= 20) {
            pts = 50;
        }

        score += pts;
    }

    s32 best = 0;
    s32 run;
    for (s32 i = 0; i < pObj->mSet.mCount - 1; i++) {
        if (!pSet->mFlags[i]) {
            continue;
        }

        i++;
        run = 1;

        for (; i < pObj->mSet.mCount; i++) {
            if (!pSet->mFlags[i]) {
                break;
            }

            run++;
        }

        if (best < run) {
            best = run;
        }
    }

    pObj->mUnkDC = 0.8f * (f32)score + (f32)(best * 10);
}

/**
 * @brief Updates the progress value of the object from its time counter
 *
 * @param pObj Object
 */
extern "C" void fn_8032AE54(Unk8032ADD8* pObj) {
    f32 value = 1.2f * (f32)pObj->mUnkD8;

    if (value > 1000.0f) {
        value = 1000.0f;
    }

    pObj->mUnk3E0 = value;
}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" RP_DEBUG_STUB_1* fn_8032ADF8(RP_DEBUG_STUB_1* pObj, s32 freeFlag) {
    // The destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            // TODO(fork): R13 kept: retail passes freeFlag 0 to the destructor,
            // and an explicit p->~T() call passes -1 (measured 99.96%); only a
            // generated destructor emits the 0.
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_8032ADF4() {}

/**
 * @brief Registers a model in the table and builds its bounding info
 *
 * @param pObj Object
 * @param idx Index of the entry to fill
 * @param pModel Model to register
 * @param unk Unknown value stored next to the model
 */
extern "C" void fn_8032ADD8(Unk8032ADD8Models* pObj, u32 idx, RPGrpModel* pModel,
                            u32 unk) {
    pObj->mEntries[idx].mpModel = pModel;
    pObj->mEntries[idx].mUnk4 = unk;

    pModel->CreateBoundingInfo(1);
}
