// Behaviour-equivalent tier: toggles pane visibility while one system window is up. The argument is
// always kept in mUnk98; the text window (0x378) hides the first text pane when the argument is 0 and
// shows it otherwise, while every other window hides the second pane on the same rule. The button panes
// follow the opposite rule: shown only when the argument is exactly 1. Both toggles are the
// nw4r::lyt::Pane::SetVisible bit write (bit 0 of the pane's mFlag), and the ID of the window (mUnk96)
// is tested again after the first branch, as retail does.
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysSystemWinMgr.h>

//! ID of the text window, the one whose panes sit at different offsets
enum { WINDOW_ID_TEXT = 0x378 };

extern "C" void fn_801A4014(RPSysSystemWinMgr* pWinMgr, u32 show) {
    pWinMgr->mUnk98 = show;

    if (pWinMgr->mUnk96 == WINDOW_ID_TEXT) {
        pWinMgr->mpUnk68->SetVisible(show == 0);
    } else {
        pWinMgr->mpUnk70->SetVisible(show == 0);
    }

    if (pWinMgr->mUnk96 == WINDOW_ID_TEXT) {
        pWinMgr->mpUnk6C->SetVisible(show == 1);
    } else {
        pWinMgr->mpUnk74->SetVisible(show == 1);
    }
}
