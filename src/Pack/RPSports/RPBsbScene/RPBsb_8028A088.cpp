#include <Pack/RPSports/RPBsbScene/RPBsb_80287E04.h>
#include <Pack/types_pack.h>

#include <nw4r/math.h>

//! Retail runs an empty initialiser for this file; what it built is not known
static nw4r::math::VEC3 sUnused;

// Declarations of functions defined in other units
extern "C" void fn_802589C0(void* pObj, void* pArg);
extern "C" void fn_802573EC(void* pOut, void* pA, u32 b);
extern "C" void fn_801BEB18(void* pOut);

/**
 * @brief Initializes the batting state data with a vtable
 */
Unk803C7560::Unk803C7560() {
    f32 value = 0.0f;

    mUnk4 = 0;
    mUnk8 = 0;
    mUnkC = value;
    mpUnk3C = 0;
    mpUnk18[0] = 0;
    mpUnk18[1] = 0;
    mpUnk18[2] = 0;
    mpUnk18[3] = 0;
    mpUnk18[4] = 0;
    mpUnk18[5] = 0;
    mpUnk18[6] = 0;
    mpUnk18[7] = 0;
    mpUnk18[8] = 0;
    mUnk10[1] = -1;
    mUnk10[0] = -1;
}

/**
 * @brief Destructor
 */
Unk803C7560::~Unk803C7560() {}

extern "C" void fn_8028A244(Unk803C7560* pObj, u32 arg) {
    pObj->mpUnk3C = (RPBsbBattingSubObj*)arg;
}

extern "C" void fn_8028A234(Unk803C7560* pObj, u32, u32 idx, u32 arg) {
    pObj->mpUnk18[idx] = (RPBsbBattingSubObj*)arg;
}

extern "C" void fn_8028A21C(Unk803C7560* pObj) {
    pObj->mUnk4 = 0;
    pObj->mUnk10[1] = -1;
    pObj->mUnk10[0] = -1;
}

void Unk803C7560::calc(f32) {}

void Unk803C7560::draw() {}

/**
 * @brief Advances the pane index and wraps at nine
 */
extern "C" void fn_8028A1D8(Unk803C7560* pObj) {
    s32 idx = pObj->mUnk8;
    pObj->mUnk10[idx] = pObj->mUnk10[idx] + 1;
    idx = pObj->mUnk8;
    if (pObj->mUnk10[idx] < 9) {
        return;
    }
    pObj->mUnk10[idx] = 0;
}

/**
 * @brief Returns the pane selected by the two indices
 */
extern "C" void* fn_8028A1B8(Unk803C7560* pObj) {
    u32 idx1 = pObj->mUnk8;
    u32 idx2 = pObj->mUnk10[idx1];
    return pObj->mpUnk18[idx2];
}

extern "C" u32 fn_8028A1B0(Unk803C7560* pObj) {
    return (u32)pObj->mpUnk18[0];
}

/**
 * @brief Copies the batting matrix into each pane and updates it
 */
extern "C" void fn_8028A0E4(Unk803C7560* pObj) {
    f32 pos[4];
    f32 mtx[12];

    fn_802573EC(pos, pObj->mpUnk3C, pObj->mUnk8);
    fn_801BEB18(mtx);
    mtx[3] = pos[0];
    mtx[7] = pos[1];
    mtx[11] = pos[2];
    for (int i = 0; i < 9; i++) {
        RPBsbBattingSubObj* pInner = pObj->mpUnk18[i];
        for (int j = 0; j < 12; j++) {
            pInner->mUnk7C[j] = mtx[j];
        }
    }
}

/**
 * @brief Tells each of the nine panes about the layout
 */
extern "C" void fn_8028A088(Unk803C7560* pObj, void* pArg) {
    for (int i = 0; i < 9; i++) {
        fn_802589C0(pObj->mpUnk18[i], pArg);
    }
}
