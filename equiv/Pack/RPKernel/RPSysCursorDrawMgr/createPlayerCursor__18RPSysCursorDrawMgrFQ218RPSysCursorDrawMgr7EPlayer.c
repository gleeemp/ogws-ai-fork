#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPSystem/RPSysPlayerMgr.h>

// RPSysCursorDrawMgr's helpers and data are private, so a free function cannot
// name them. This mirror repeats the class's layout to express the inlined
// forms. The flag bits are RPSysCursorDrawMgr::EFlag_*.
enum { EFlag_ActiveCursorEnable = 0, EFlag_Player1CursorValid = 4 };

// RPSysCursorDrawMgr::OUT_OF_SCREEN_POS (private static), same storage
extern "C" EGG::Vector2f OUT_OF_SCREEN_POS__18RPSysCursorDrawMgr;

// RPSysPlayerMgr::spInstance (private singleton storage), same storage
extern "C" RPSysPlayerMgr* spInstance__14RPSysPlayerMgr;

struct CursorDrawMgrView {
    /* 0x00 */ char unk00[0x8];
    /* 0x08 */ u32 mCursorFlagStack[5];
    /* 0x1C */ s32 mActiveCursorIndex;
    /* 0x20 */ s32 mCursorIndex[RPSysCursorDrawMgr::EPlayer_Max];
    /* 0x30 */ char unk30[0x38];
    /* 0x68 */ EGG::Vector2f mCursorPos[RPSysCursorDrawMgr::EPlayer_Max];
};

extern "C" void drawCursor__18RPSysCursorDrawMgrFlbb(RPSysCursorDrawMgr* pMgr,
                                                    s32 cursor, bool visible, bool enabled);
extern "C" void updateCursor__18RPSysCursorDrawMgrFll(RPSysCursorDrawMgr* pMgr, s32 cursor,
                                                     s32 player);

extern "C" void createPlayerCursor__18RPSysCursorDrawMgrFQ218RPSysCursorDrawMgr7EPlayer(
    RPSysCursorDrawMgr* pMgr, RPSysCursorDrawMgr::EPlayer player) {
    CursorDrawMgrView* pView = (CursorDrawMgrView*)pMgr;

    if ((pView->mCursorFlagStack[0] >> EFlag_ActiveCursorEnable) & 1) {
        pView->mActiveCursorIndex = -1;
        pView->mCursorIndex[player] = -1;

        RPSysPlayerMgr* pPlayerMgr = spInstance__14RPSysPlayerMgr;

        if (player < pPlayerMgr->getPlayerNum()) {
            pView->mCursorIndex[player] = pPlayerMgr->getChannel(player);
            pView->mCursorFlagStack[0] =
                (pView->mCursorFlagStack[0] | (1 << (EFlag_Player1CursorValid + player))) & 0xFF;

            for (s32 i = 0; i < RPSysCursorDrawMgr::EPlayer_Max; i++) {
                pView->mCursorPos[i] = OUT_OF_SCREEN_POS__18RPSysCursorDrawMgr;
                drawCursor__18RPSysCursorDrawMgrFlbb(
                    pMgr, i,
                    (pView->mCursorFlagStack[0] >> (EFlag_Player1CursorValid + player)) & 1, true);
                updateCursor__18RPSysCursorDrawMgrFll(pMgr, i, i);
            }
        }
    }
}
