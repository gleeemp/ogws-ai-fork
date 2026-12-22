// Behaviour-equivalent tier: hit-tests the cursor against one skill graph
// node's bounding pane; on the first hit it plays the cursor sound and
// rumbles the controller, and it remembers the hit test's result.
#include <types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytBounding.h>

#include <nw4r/math.h>

/**
 * @brief Node tested by fn_801F125C (fabricated)
 */
struct Unk801F125CNode {
    u8 mPad00[0x4];               // at 0x0
    RPSysLayout* mpLayout;        // at 0x4
    u8 mPad08[0x4];               // at 0x8
    RPSysLytBounding* mpBounding; // at 0xC
    u8 mPad10[0x28];              // at 0x10
    s32 mHit;                     // at 0x38
};

// Sound name table of the unit
extern "C" char lbl_80387DE0[];

/**
 * @brief Tests whether the cursor is over this node and reacts to the first hit
 *
 * @param pNode Node
 * @param pPos Cursor position
 * @param active Whether the cursor is active
 * @return Whether the cursor is inside the node's bounding pane
 */
extern "C" s32 fn_801F125C(Unk801F125CNode* pNode,
                           const nw4r::math::_VEC2* pPos, s32 active) {
    if (active != 0) {
        EGG::Vector2f pos(pPos->x, pPos->y);

        s32 hit = pNode->mpLayout->isInsideBounding(pNode->mpBounding, pos);
        if (hit != 0 && pNode->mHit == 0) {
            RPSndAudioMgr* pSnd = RPSndAudioMgr::instance();
            const char* pName = lbl_80387DE0;
            if (!(pSnd->isFanfareDisabled() && pName[7] == 'B' &&
                  pName[8] == 'G' && pName[9] == 'M')) {
                ((RPSndAudioMgrVt*)pSnd)
                    ->V45((u8*)pSnd->getSystemSeHandle(), pName);
            }
            RPSysCoreController::getActiveController()->rumble(
                RPSysCoreController::ERumblePattern_Cursor);
        }
        pNode->mHit = hit;
    } else {
        pNode->mHit = 0;
    }

    return pNode->mHit;
}
