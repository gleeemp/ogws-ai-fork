// Behaviour-equivalent tier: resets the timed object for the given camera
// index, scaling its count to the target frame rate, then tells the layout at
// 0x14 which two animation ids the index selects.
#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80274CF0.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>

// Extern Functions
extern "C" void fn_8027BAF8(Unk8027B9C0Obj* pObj, u32 id, u32 arg);
extern "C" void fn_801BFD48(Unk803C66F8* pObj, u32 mask, s32 value);

// Extern Data
extern "C" f32 lbl_804C3904;
extern "C" f32 lbl_804C3908;
extern "C" f32 lbl_804C390C;
extern "C" f32 lbl_804C3910;
extern "C" f32 lbl_804C3914;
extern "C" f32 lbl_804BE3A0;
extern "C" u32 lbl_804BE3A4;

/**
 * @brief Animation id and argument the camera index selects
 *
 * The eight words at 0x8038D048, the unit's own `.rodata`: four (id, arg)
 * pairs that fn_80275810 picks by camera index and copies out whole before
 * the layout is handed one.
 *
 * TODO(fork): no symbol in the binary names the pairs.
 */
struct Unk8038D048 {
    u32 mId;  // at 0x0
    u32 mArg; // at 0x4
};

extern "C" Unk8038D048 lbl_8038D048[4];

/**
 * @brief Resets the timed object for the given camera index
 *
 * @param pThis Object to reset
 * @param index Camera index
 * @param scale Frame-rate scale factor
 */
extern "C" void fn_80275810(Unk803C66F8* pThis, s32 index, f32 scale) {
    f32 f1 = (lbl_804C3910 + lbl_804C3908 * (lbl_804C390C * scale)) * lbl_804BE3A0;
    if (RPSysProjectLocal::instance()->getFrameRate() ==
        RPSysProjectLocal::EFrameRate_50Hz) {
        f1 = lbl_804C3914 * f1;
    }
    s32 i = (s32)f1;
    pThis->mUnk28 = index;
    pThis->mUnk18 = 0;
    pThis->mUnk24 = i;
    pThis->mUnk1C = lbl_804BE3A4;
    pThis->mUnk20 = lbl_804C3904;

    // The four pairs are copied out whole before one is picked.
    Unk8038D048 pairs[4];
    for (s32 k = 0; k < 4; k++) {
        pairs[k] = lbl_8038D048[k];
    }

    fn_8027BAF8(pThis->mpUnk14, pairs[index].mId, pairs[index].mArg);
    fn_801BFD48(pThis, 0x4000, 0);
}
