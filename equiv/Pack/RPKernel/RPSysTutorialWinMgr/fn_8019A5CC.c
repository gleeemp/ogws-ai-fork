// Behaviour-equivalent tier: opens or moves the tutorial window. A manager whose window is not shown
// records its first position in mUnk264..mUnk26C and clears the current position; one whose window is
// still on its way out flags the move instead, swapping the out bit (0x8) for the move bit (0x40) and
// recording the new position in mUnk270..mUnk278. Both accepted paths return 1, anything else 0.
#include <types.h>

#include <Pack/RPKernel/RPSysTutorialWinMgr.h>

// The class's field order follows the header, but retail stores the two reset u16s of the open path at
// 0x58 and 0x60, and this compiler places mUnk60 at 0x5E. Debug builds of the period that do not count
// `char unk64[...]` place the six u16s at 0x58..0x62; this mirror carries that layout (the same offsets
// for every member this function touches), and the flag bits are the manager's own (0x1 shown, 0x8 going
// out, 0x40 moving).
struct TutorialWinMgrView {
    /* 0x00 */ char unk00[0x4C];
    /* 0x4C */ u32 mFlags;
    /* 0x50 */ char unk50[0x8];
    /* 0x58 */ u16 mUnk58;
    /* 0x5A */ char unk5A[0x6];
    /* 0x60 */ u16 mUnk60;
    /* 0x62 */ char unk62[0x202];
    /* 0x264 */ u32 mUnk264;
    /* 0x268 */ u32 mUnk268;
    /* 0x26C */ u32 mUnk26C;
    /* 0x270 */ u32 mUnk270;
    /* 0x274 */ u32 mUnk274;
    /* 0x278 */ u32 mUnk278;
};

enum {
    EFlag_Visible = 0x1,
    EFlag_Hiding = 0x8,
    EFlag_Moving = 0x40,
};

extern "C" int fn_8019A5CC(RPSysTutorialWinMgr* pMgr, u32 x, u32 y, u32 z) {
    TutorialWinMgrView* pMgrView = (TutorialWinMgrView*)pMgr;
    u16 zero;

    if (!(pMgrView->mFlags & EFlag_Visible)) {
        pMgrView->mUnk264 = x;
        zero = 0;
        pMgrView->mUnk58 = zero;
        pMgrView->mUnk60 = zero;
        pMgrView->mUnk268 = y;
        pMgrView->mUnk26C = z;
        pMgrView->mUnk270 = zero;
        pMgrView->mUnk274 = zero;
        pMgrView->mUnk278 = zero;
        return 1;
    }

    if (pMgrView->mFlags & EFlag_Hiding) {
        pMgrView->mUnk58 = 0;
        pMgrView->mUnk60 = 0;
        pMgrView->mFlags = (pMgrView->mFlags & ~EFlag_Hiding) | EFlag_Moving;
        pMgrView->mUnk270 = x;
        pMgrView->mUnk274 = y;
        pMgrView->mUnk278 = z;
        return 1;
    }

    return 0;
}
