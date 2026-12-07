#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <nw4r/math.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

namespace Bowling {
// Extern Functions
void fn_80327330(LaneContext* pLane, PinStatus* pStatus);
void ResetPinSetterState(LaneContext* pLane, u8 state);
} // namespace Bowling

// Extern Data
extern u8 lbl_804BF9D8;
extern u8 lbl_804BF9D9;
extern u8 lbl_804BF9E0;
extern u8 lbl_804BF9E9;
extern u8 lbl_804BF9F8;
extern void* lbl_804BFA00;
extern void* lbl_804BF740;
extern "C" u8* spInstance__13RPSndAudioMgr;
extern u8 lbl_804C6128;
extern u8 lbl_804C6129;
extern u8 lbl_804C612A;
extern u8 lbl_804C612B;
extern "C" f32 lbl_804C612C;
extern "C" f32 lbl_804C6130;
extern "C" f32 lbl_804C614C;
extern "C" s32 lbl_804BF9F0;
extern "C" s32 lbl_804BF9F4;

// Extern Functions
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, s32 freeFlag);
extern "C" void fn_801F5634(void* pObj, u32 arg0, u32 arg1, u8* pColor);
extern "C" void fn_801EE518(void* pObj, s32 arg);
extern "C" f32 fn_801EFA00(void* pObj, s32 arg);
extern "C" void fn_801EF944(void* pObj, s32 arg);
extern "C" void* fn_801F9390(void* pLayout, s32 index);
extern "C" s32 fn_801F7E54(void* pObj);
extern "C" void fn_801F7E38(void* pObj, u32 value);
extern "C" u32 fn_801F7E1C(void* pObj);
extern "C" void fn_801F7E00(void* pObj, u32 value);
extern "C" u32 OSGetTick();

extern "C" void fn_8031B3C0(void* pObj);
extern "C" void fn_8031EFE4(nw4r::math::MTX34* pMtx, void* pObj);
extern "C" void fn_8031F28C(void* pObj, s32 arg);
extern "C" void fn_8031FDC4(void* pObj, s32 arg0, s32 arg1);
extern "C" void fn_80347C9C(void* pObj, s32 idx);
extern "C" s32 fn_80347AC4(void* pObj);
extern "C" s32 fn_80347AB4(void* pObj);
extern "C" bool fn_8034F570(void* pObj, s32 idx);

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
    u8 mBytes[0x24]; // at 0x0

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
    u8 pad_00[0x328];  // at 0x0
    s32 mUnk328;       // at 0x328
    s32 mUnk32C;       // at 0x32C
    u8 pad_330[0x4];   // at 0x330
    u8 mUnk334;        // at 0x334
    u8 pad_335[0xF];   // at 0x335
    s32 mUnk344;       // at 0x344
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
struct Unk8032E2C4Set {
    u32 mBits[4]; // at 0x0
    s32 mCount;   // at 0x10
};

/**
 * @brief Entry of one group of the object below
 */
struct Unk8032E2C4Entry {
    Unk8032E2C4Set mSetA; // at 0x0
    Unk8032E2C4Set mSetB; // at 0x14
    u8 pad_28[0x24];      // at 0x28
};

/**
 * @brief Group of the object below, holding its flags
 */
struct Unk8032E2C4 {
    u8 pad_00[0x8];               // at 0x0
    s32 mUnk08;                   // at 0x8
    s32 mUnk0C;                   // at 0xC
    s32 mUnk10;                   // at 0x10
    u8 pad_14[0x4];               // at 0x14
    s32 mUnk18;                   // at 0x18
    u8 pad_1C[0x58];              // at 0x1C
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
 * @brief Set of flags packed 30 to a word
 */
struct Unk8032E43C {
    u32 mBits[4]; // at 0x0
    s32 mCount;   // at 0x10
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
struct Unk8032AFE4 {
    virtual s32 vf08(); // at 0x8
    u8 pad_04[0x14];    // at 0x4
    s32 mCount;         // at 0x18
    u8 pad_1C[0x44];    // at 0x1C
    f32 mUnk60;         // at 0x60
    f32 mUnk64;         // at 0x64
    f32 mUnk68;         // at 0x68
    f32 mUnk6C;         // at 0x6C
    f32 mUnk70;         // at 0x70
};

/**
 * @brief Object holding the manager used by the scene update below
 */
struct Unk8032B6B4Local {
    u8 pad_00[0x68]; // at 0x0
    void* mp68;      // at 0x68
};

/**
 * @brief Holder of the lane context
 */
struct Unk8032B6B4LaneHolder {
    u8 pad_00[0x4];                  // at 0x0
    Bowling::LaneContext* mpLane;    // at 0x4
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
    Unk8032AFE4* mpSel;              // at 0x14
    u8 pad_18[0x4];                  // at 0x18
    Unk8032B6B4LaneHolder* mpLane;   // at 0x1C
    u8 pad_20[0xC];                  // at 0x20
    Unk8032B6B4Local* mpLocal;       // at 0x2C
    u8 pad_30[0xC];                  // at 0x30
    s32 mUnk3C;                      // at 0x3C
    s32 mUnk40;                      // at 0x40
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
 * @brief Stream handled by the sound manager of fn_8032E71C
 */
struct Unk8032E71CStream {
    u8 pad_00[0x78];  // at 0x0
    u32 mId78;        // at 0x78
};

/**
 * @brief View of the sound manager used by fn_8032E71C
 */
struct Unk8032E71CSnd {
    u8 pad_00[0x100];                            // at 0x0
    nw4r::snd::SoundArchive* mpArchive;          // at 0x100
    u8 pad_104[0x820];                           // at 0x104
    Unk8032E71CStream* mpStream;                 // at 0x924
    u8 pad_928[0x4];                             // at 0x928
    u8* mpHandle92C;                             // at 0x92C
    u8 pad_930[0x10];                            // at 0x930
    u32 mTick940;                                // at 0x940
    u32 mUnk944;                                 // at 0x944
    u8 pad_948[0x28];                            // at 0x948
    u8 mUnk970;                                  // at 0x970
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

/**
 * @brief Does nothing
 */
extern "C" void fn_8032ADF4() {}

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
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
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
 * @brief Updates the state of the object and plays its system sound effect
 *
 * @param pObj Object
 */
extern "C" void fn_8032B3D8(Unk8032ADD8* pObj) {
    if (pObj->mUnk40 == 0) {
        pObj->mpFlags->set();

        u8* pHandle = *(u8**)((u8*)spInstance__13RPSndAudioMgr + 0x924);
        if (pHandle != NULL) {
            if (pHandle != NULL) {
                ((RPSndAudioMgrVt*)pHandle)->V04(0x3C);
            }
        }

        u8* pSnd = spInstance__13RPSndAudioMgr;
        if (*(u8*)(pSnd + 0x970) != 0) {
            nw4r::snd::SoundArchive* pArchive =
                *(nw4r::snd::SoundArchive**)(pSnd + 0x100);
            const char* pName = pArchive->GetSoundLabelString(0x49);
            if (pName[0] == 'B' && pName[1] == 'g' && pName[2] == 'm') {
                goto done;
            }
        }

        ((RPSndAudioMgrVt*)pSnd)->V44(pSnd + 0x92C, 0x49);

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
 * @brief Counts the flags that are not set
 *
 * @param pObj Set
 */
extern "C" s32 fn_8032E43C(Unk8032E43C* pObj) {
    s32 count = 0;

    for (s32 i = 0; i < pObj->mCount; i++) {
        if (pObj->mBits[i / 30] & (1 << (i % 30))) {
            count++;
        }
    }

    return pObj->mCount - count;
}

/**
 * @brief Counts the flags that are set
 *
 * @param pObj Set
 */
extern "C" s32 fn_8032E4B4(Unk8032E43C* pObj) {
    s32 count = 0;

    for (s32 i = 0; i < pObj->mCount; i++) {
        if (pObj->mBits[i / 30] & (1 << (i % 30))) {
            count++;
        }
    }

    return count;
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
 * @brief Updates the scene: scores the lanes and resets the pin state
 *
 * @param pObj Scene object
 */
// TODO(fork): 99.59% layout/types: retail reads the manager's stream handle a
// second time for the stop call, and only the untyped offset form compiles to
// that load; typed members let mwcc reuse it.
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

        Bowling::LaneContext* pLane = pObj->mpLane->mpLane;

        Bowling::PinStatus status;
        status.pinBits[3] = -1;
        status.pinBits[2] = -1;
        status.pinBits[1] = -1;
        status.pinBits[0] = -1;
        status.pinCount = 10;
        Bowling::fn_80327330(pLane, &status);

        pObj->mpLane->mpLane->throwContext.throwState = 0;
        Bowling::ResetPinSetterState(pObj->mpLane->mpLane, 0);

        pObj->mpFlags->setFlag(0x09);
        pObj->mpFlags->mBytes[0x23] = 1;
        pObj->mpFlags->setFlag(0x01);

        Unk8032E528State* pState = pObj->mpState;

        if (pState->mUnk328 != 9) {
            pState->mUnk328 = 9;
            pState->mUnk32C = -1;
            pState->mUnk334 = 0;
        }

        u8* pHandle = *(u8**)((u8*)spInstance__13RPSndAudioMgr + 0x924);
        if (pHandle != NULL) {
            if (pHandle != NULL) {
                ((RPSndAudioMgrVt*)pHandle)->V04(0x1E);
            }
        }

        u8* pSnd = spInstance__13RPSndAudioMgr;
        u8* pStream = *(u8**)(pSnd + 0x924);
        if (pStream == NULL ||
            (pStream != NULL ? *(u32*)(pStream + 0x78) : 0xFFFFFFFF) != 0x3F) {
            if (*(u8*)(pSnd + 0x970) == 0) {
                if (pStream != NULL) {
                    ((RPSndAudioMgrVt*)pStream)->V04(0);
                }

                *(u32*)(pSnd + 0x940) = OSGetTick();
                *(u32*)(pSnd + 0x944) = 0;
                ((RPSndAudioMgrVt*)pSnd)->V44(pSnd + 0x924, 0x3F);
            }
        }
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
        pObj->mpLane->mpLane->throwContext.ballMtx = mtx;
    }

    lbl_804BF9E0 = 0;
    lbl_804BF9D9 = 0;
    lbl_804BF9F8 = 1;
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
        bool over = pObj->mpFloatOwner->mpHolder->mUnk1FD4 > lbl_804C612C;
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
        bool over = pObj->mpFloatOwner->mpHolder->mUnk1FD4 > lbl_804C612C;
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
 * @brief Picks the lane mode at random and stops the playing sound
 *
 * @param pObj Scene object
 */
// TODO(fork): 99.52% registers: retail reloads the stream handle for the
// stop call; the typed member form lets mwcc reuse the earlier load (the
// same wall as fn_8032B6B4, released there too).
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

        Unk8032E71CSnd* pSnd = (Unk8032E71CSnd*)spInstance__13RPSndAudioMgr;
        if (pSnd->mUnk970 != 0) {
            const char* pName = pSnd->mpArchive->GetSoundLabelString(0x4A);
            if (pName[0] == 'B' && pName[1] == 'g' && pName[2] == 'm') {
                goto pickMode;
            }
        }

        ((RPSndAudioMgrVt*)pSnd)->V44((u8*)&pSnd->mpHandle92C, 0x4A);
    }

pickMode:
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

        u8* pHandle = (u8*)((Unk8032E71CSnd*)spInstance__13RPSndAudioMgr)
                          ->mpHandle92C;
        if (pHandle != NULL) {
            if (pHandle != NULL) {
                ((RPSndAudioMgrVt*)pHandle)->V04(0x3C);
            }
        }

        Unk8032E71CSnd* pSnd = (Unk8032E71CSnd*)spInstance__13RPSndAudioMgr;
        Unk8032E71CStream* pStream = pSnd->mpStream;

        if (pStream == NULL ||
            (pStream != NULL ? pStream->mId78 : 0xFFFFFFFF) != 0x3E) {
            if (pSnd->mUnk970 == 0) {
                pStream = pSnd->mpStream;
                if (pStream != NULL) {
                    ((RPSndAudioMgrVt*)pStream)->V04(0);
                }

                pSnd->mTick940 = OSGetTick();
                pSnd->mUnk944 = 0;
                ((RPSndAudioMgrVt*)pSnd)->V44((u8*)&pSnd->mpStream, 0x3E);

                pStream = pSnd->mpStream;
                if (pStream != NULL) {
                    u32 userParamId =
                        pStream != NULL ? pStream->mId78 : 0xFFFFFFFF;
                    f32 send = (f32)(u8)pSnd->mpArchive->GetSoundUserParam(
                                     userParamId) /
                               lbl_804C614C;

                    if (send != lbl_804C6130) {
                        pStream = pSnd->mpStream;
                        if (pStream != NULL) {
                            ((nw4r::snd::detail::BasicSound*)pStream)
                                ->SetFxSend(nw4r::snd::AUX_A, send);
                        }
                    }
                }
            }
        }
    }

    fn_8031B3C0(pObj->mpState);
    fn_8031F28C(pObj->mpIndex, 0);

    nw4r::math::MTX34 mtx;
    fn_8031EFE4(&mtx, pObj->mpIndex);
    pObj->mpMtxOwner->mpMtx->mMtx = mtx;
}
