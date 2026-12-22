// Behaviour-equivalent tier: the bowling unit's "a pad is held down" query, written from the
// disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <egg/core/eggController.h>
#include <revolution/PAD.h>

// Pad wrapper: the controller index is at 0x4
struct BowPad {
    s32 mId;           // at 0x0
    s32 mIndex;        // at 0x4
    u8 mEnabled;       // at 0x8
    u8 mLatch;         // at 0x9
    u8 pad_0xA[0x2];   // at 0xA
    s32 mField_0xC[4]; // at 0xC
};

/**
 * @brief Whether the pad's core controller holds either shoulder button
 */
extern "C" s32 fn_803478E0(BowPad* pPad) {
    EGG::CoreControllerMgr* pMgr = EGG::CoreControllerMgr::instance();
    if (!pPad->mEnabled) {
        return 0;
    }
    return pMgr->getNthController(pPad->mIndex)->down(PAD_BUTTON_L) ||
           pMgr->getNthController(pPad->mIndex)->down(PAD_BUTTON_R);
}
