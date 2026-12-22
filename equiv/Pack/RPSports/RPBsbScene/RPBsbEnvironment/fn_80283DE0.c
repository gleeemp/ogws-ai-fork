// Behaviour-equivalent tier: the hit checker's fade state machine, written from the
// disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

// The layout the animations run on: the update only holds its pointer.
struct RPSysLayoutView {
    u8 unk00; // at 0x0
};

// Fields the update reads: the layout view, the fade state and its timer.
struct RPBsbAreaHitChecker {
    u8 pad00[0x14];         // at 0x0
    RPSysLayoutView* mpLyt; // at 0x14
    s32 mState;             // at 0x18
    f32 mTimer;             // at 0x1C
};

// Declarations of data defined in other units
extern f32 lbl_804C3D70;
extern f32 lbl_804C3D74;
extern f32 lbl_804BE644;

/**
 * @brief Advances the area hit checker's fade-in, fade-out and finish states
 *
 * @param pObj Hit checker
 *
 * @return nothing (retail leaves 0 in r3, the switch's own register)
 *
 * State 0 starts the layout's out animation, 2 its in animation (resetting the
 * timer to its start value), 3 counts the timer down and, once it reaches the
 * floor, clamps it there and moves to state 4; the completed state then runs the
 * checker's hit test. Any other state does nothing.
 */
extern "C" void fn_80283DE0(RPBsbAreaHitChecker* pObj) {
    extern void startDynAnmIn__11RPSysLayoutFs(RPSysLayoutView* pLyt, s16 id);
    extern void startDynAnmOut__11RPSysLayoutFs(RPSysLayoutView* pLyt, s16 id);
    extern void fn_801BFD20(RPBsbAreaHitChecker* pObj);

    switch (pObj->mState) {
    case 0:
        startDynAnmOut__11RPSysLayoutFs(pObj->mpLyt, 0);
        pObj->mState++;
        break;
    case 2:
        startDynAnmIn__11RPSysLayoutFs(pObj->mpLyt, 0);
        pObj->mTimer = lbl_804C3D70;
        pObj->mState++;
        break;
    case 3:
        pObj->mTimer -= lbl_804BE644;
        if (pObj->mTimer < lbl_804C3D74) {
            pObj->mTimer = lbl_804C3D74;
            pObj->mState++;
            fn_801BFD20(pObj);
        }
        break;
    }
}
