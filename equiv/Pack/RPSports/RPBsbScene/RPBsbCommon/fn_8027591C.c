// Behaviour-equivalent tier: resets the timed layout object's counters, timer,
// word at 0x24 and word at 0x28, clears the flag at 0x2C, then tells the layout
// at 0x14 that the two animations 0x5687 and 0x5686 are over.
#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80274CF0.h>

// Extern Functions
extern "C" void fn_8027B9C0(void* pObj, s32 id, s32 arg);
extern "C" void fn_8027BA5C(void* pObj, s32 id, s32 arg);

// Extern Data
extern "C" f32 lbl_804C3904;

/**
 * @brief Resets the object state and releases its handles
 */
extern "C" void fn_8027591C(RPBsbLytTimer* pThis) {
    f32 zero = lbl_804C3904;
    pThis->mpUnk18 = NULL;
    pThis->mUnk1C = 0;
    pThis->mUnk20 = zero;
    pThis->mUnk24 = 0;
    pThis->mUnk28 = 0;
    *(u8*)&pThis->mUnk2C = 0;
    fn_8027B9C0(pThis->mpUnk14, 0x5687, 0);
    fn_8027BA5C(pThis->mpUnk14, 0x5686, 0);
}
