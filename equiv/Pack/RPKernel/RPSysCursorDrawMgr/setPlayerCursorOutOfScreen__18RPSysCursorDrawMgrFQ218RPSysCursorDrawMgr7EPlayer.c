#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysCursorDrawMgr.h>

// RPSysCursorDrawMgr's helpers and data are private, so a free function cannot
// name them. This mirror repeats the class's layout to express the inlined forms.
// The flag bits are RPSysCursorDrawMgr::EFlag_*.
enum { EFlag_ActiveCursorEnable = 0, EFlag_Player1CursorValid = 4 };

// RPSysCursorDrawMgr::OUT_OF_SCREEN_POS (private static), same storage
extern "C" EGG::Vector2f OUT_OF_SCREEN_POS__18RPSysCursorDrawMgr;

struct CursorDrawMgrView {
    /* 0x00 */ char unk00[0x8];
    /* 0x08 */ u32 mCursorFlagStack[5];
    /* 0x1C */ char unk1C[0x4C];
    /* 0x68 */ EGG::Vector2f mCursorPos[RPSysCursorDrawMgr::EPlayer_Max];
};

extern "C" void drawCursor__18RPSysCursorDrawMgrFlbb(RPSysCursorDrawMgr* pMgr,
                                                    s32 cursor, bool visible, bool enabled);

extern "C" void setPlayerCursorOutOfScreen__18RPSysCursorDrawMgrFQ218RPSysCursorDrawMgr7EPlayer(
    RPSysCursorDrawMgr* pMgr, RPSysCursorDrawMgr::EPlayer player) {
    CursorDrawMgrView* pView = (CursorDrawMgrView*)pMgr;

    // RPSysCursorDrawMgr::checkActiveCursorEnable(), inlined
    if ((pView->mCursorFlagStack[0] >> EFlag_ActiveCursorEnable) & 1) {
        // The flag words are byte-masked when written back, as retail does.
        pView->mCursorFlagStack[0] =
            (pView->mCursorFlagStack[0] & ~(1 << (EFlag_Player1CursorValid + player))) & 0xFF;
        pView->mCursorPos[player] = OUT_OF_SCREEN_POS__18RPSysCursorDrawMgr;

        drawCursor__18RPSysCursorDrawMgrFlbb(pMgr, player, false, false);
    }
}
