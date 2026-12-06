#include <Pack/RPGraphics/RPGrpModel.h>
#include <nw4r/math.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

// Extern Data
extern u8 lbl_804BF9D8;
extern void* lbl_804BFA00;

// Extern Functions
extern "C" void __dl__FPv(void* pMem);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, s32 freeFlag);

extern "C" void fn_8031B3C0(void* pObj);
extern "C" void fn_8031EFE4(nw4r::math::MTX34* pMtx, void* pObj);
extern "C" void fn_8031F28C(void* pObj, s32 arg);
extern "C" void fn_8031FDC4(void* pObj, s32 arg0, s32 arg1);
extern "C" void fn_80347C9C(void* pObj, s32 idx);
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
    u8 pad_00[0x328]; // at 0x0
    s32 mUnk328;      // at 0x328
    s32 mUnk32C;      // at 0x32C
    u8 pad_330[0x4];  // at 0x330
    u8 mUnk334;       // at 0x334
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
 * @brief Object operated on by this unit
 */
struct Unk8032ADD8 {
    u8 pad_00[0xC];          // at 0x0
    Unk8032ADD8FlagSet mSet; // at 0xC
    u8 pad_28[0x38];         // at 0x28
    f32 mUnk60;            // at 0x60
    f32 mUnk64;            // at 0x64
    f32 mUnk68;            // at 0x68
    f32 mUnk6C;            // at 0x6C
    f32 mUnk70;            // at 0x70
    u8 pad_74[0x64];       // at 0x74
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
            __dl__FPv(pObj);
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
