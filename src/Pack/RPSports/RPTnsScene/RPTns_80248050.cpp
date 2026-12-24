#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpDrawPathDOF.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023E50C.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80248050.h>
#include <nw4r/math.h>

// Extern Functions

// Extern Functions
extern "C" void fn_801F5634(void* pMgr, s32 arg1, s32 arg2, u8* pColor);
extern "C" void fn_801BD924(nw4r::math::MTX33* pOut,
                           const nw4r::math::MTX33* pIn);

// Extern Data
extern "C" u8 lbl_804C2F40;
extern "C" u8 lbl_804C2F41;
extern "C" u8 lbl_804C2F42;
extern "C" u8 lbl_804C2F43;

// The ten position entries and the ten matrices unk0C picks a pair of: the
// first style for its slots 0..4, the second for slots 5..9.
extern "C" nw4r::math::VEC3 lbl_804A6320[10];
extern "C" nw4r::math::MTX33 lbl_804A61B8[10];

// Mode object whose word at +0x20 picks the pair
extern "C" Unk802356E4At770* lbl_804BF770;

// State of the two-word linear congruential generator the sports code shares
extern "C" u32 lbl_804BF678;
extern "C" u32 lbl_804BF67C;

// Extern Data

/**
 * @brief Destructor
 *
 * The destructive destructor rechecks the pointer it receives, then frees it
 * when the flag asks for it.
 */
Unk80248050::~Unk80248050() {}

/**
 * @brief Constructor
 */
Unk80248050::Unk80248050() {}

/**
 * @brief Points the object at one of the two position and matrix table pairs and loads its first entry
 */
void Unk80248050::unk0C() {
    switch (lbl_804BF770->mUnk20) {
    case 0:
        mpPosArray = lbl_804A6320;
        mpEntryArray = lbl_804A61B8;
        break;
    case 1:
        mpPosArray = &lbl_804A6320[5];
        mpEntryArray = &lbl_804A61B8[5];
        break;
    }

    mIndex = 0;
    s32 index = mIndex;

    nw4r::math::VEC3* pPos = &mpPosArray[index];
    nw4r::math::MTX33* pEntry = &mpEntryArray[index];

    mPos.x = pPos->x;
    mPos.y = pPos->y;
    mPos.z = pPos->z;

    *(Unk8023E50CMtx*)&mRot = *(Unk8023E50CMtx*)pEntry;

    fn_801BD924(&mRot, &mRot);
    f32 value = 35.0f;

    mTimer = 0x1E0;
    mUnk38 = value;
}

/**
 * @brief Picks a random entry of the position and matrix tables and loads it
 */
void Unk80248050::unk14() {
    lbl_804BF678 = lbl_804BF678 * 0x41C64E6D + 0x3039;
    if ((lbl_804BF67C & 1) != 0) {
        lbl_804BF67C ^= 0x11020;
    }
    lbl_804BF67C >>= 1;
    u32 r = lbl_804BF678 ^ lbl_804BF67C;

    s32 index = (s32)(r >> 1) % 5;
    mIndex = index;

    nw4r::math::VEC3* pPos = &mpPosArray[index];
    nw4r::math::MTX33* pEntry = &mpEntryArray[index];

    mPos.x = pPos->x;
    mPos.y = pPos->y;
    mPos.z = pPos->z;

    *(Unk8023E50CMtx*)&mRot = *(Unk8023E50CMtx*)pEntry;

    fn_801BD924(&mRot, &mRot);

    mTimer = 0x1E0;
}

/**
 * @brief Empty virtual function stub
 */
void Unk80248050::unk10() {}

/**
 * @brief Per-frame update of the scene object
 */
// TODO(fork): 99.06% registers: retail keeps the reloaded index in r5 and the
// position pointer in r6 where this body swaps the two; the other 83 of the 85
// instructions are equal. Refuted: the declaration order of the two table
// pointers, `const` on either or on what they point at, a member read in place
// of the local, the reload in a fresh local or through an inline getter,
// pointer arithmetic, a whole-vector copy, the copy block moved into a
// file-local inline helper that takes the index, the advance written as
// `++mIndex` or `mIndex++` with both subscripts read from the member, and the
// position copy as one `mPos = *pPos` assignment (eight sweeps, sixteen
// differing every time). A helper that takes the index by const reference
// reaches eight, but drops retail's updating load and walks the entry pointer
// instead, so it is farther from retail, not closer.
void Unk80248050::unk1C() {
    if (--mTimer == 0) {
        void* pMgr = lbl_804BF730->mpUnk6C;
        u8 color[4];
        color[0] = lbl_804C2F40;
        color[1] = lbl_804C2F41;
        color[2] = lbl_804C2F42;
        color[3] = lbl_804C2F43;
        fn_801F5634(pMgr, 7, 0, color);
    } else if (mTimer < 0) {
        s32 index = mIndex + 1;
        mIndex = index;
        if (index >= 5) {
            mIndex = index - 5;
        }

        index = mIndex;
        nw4r::math::VEC3* pPos = &mpPosArray[index];
        nw4r::math::MTX33* pEntry = &mpEntryArray[index];
        mPos.x = pPos->x;
        mPos.y = pPos->y;
        mPos.z = pPos->z;

        *(Unk8023E50CMtx*)&mRot = *(Unk8023E50CMtx*)pEntry;
        fn_801BD924(&mRot, &mRot);
        mTimer = 0x1E0;
    }

    RPGrpDrawPathDOF* pDrawPath =
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathDOF();
    pDrawPath->mpDOF->mFocusDepth = 250.0f;
    pDrawPath->mpDOF->mFocusRange = 300.0f;
    pDrawPath->mpDOF->unk90 = 1.8f;
}
