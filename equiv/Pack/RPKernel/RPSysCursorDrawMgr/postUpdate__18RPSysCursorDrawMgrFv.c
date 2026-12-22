#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPSystem.h>

// RPSysCursorDrawMgr's helpers and data are private, so a free function cannot
// name them. This mirror repeats the class's layout to express the inlined forms.
// The flag bits are RPSysCursorDrawMgr::EFlag_*.
enum { EFlag_ActiveCursorEnable = 0, EFlag_ActiveCursorValid = 8 };

struct CursorDrawMgrView {
    /* 0x00 */ char unk00[0x8];
    /* 0x08 */ u32 mCursorFlagStack[5];
};

extern "C" RPSysProjectLocal* spInstance__17RPSysProjectLocal;

extern "C" void updateCursor__18RPSysCursorDrawMgrFll(RPSysCursorDrawMgr* pMgr,
                                                      s32 cursor, s32 player);
extern "C" void postUpdatePlayer__18RPSysCursorDrawMgrFv(RPSysCursorDrawMgr* pMgr);

extern "C" void postUpdate__18RPSysCursorDrawMgrFv(RPSysCursorDrawMgr* pMgr) {
    CursorDrawMgrView* pView = (CursorDrawMgrView*)pMgr;

    // RPSysCursorDrawMgr::checkActiveCursorEnable(), inlined
    if ((pView->mCursorFlagStack[0] >> EFlag_ActiveCursorEnable) & 1) {
        // RPSysCursorDrawMgr::postUpdateActive(), inlined
        if (pView->mCursorFlagStack[0] & 1 << EFlag_ActiveCursorValid) {
            s32 playerNum = spInstance__17RPSysProjectLocal->getPack() ==
                                    RPSysSceneCreator::EPackID_PartyPack
                                ? RP_PARTY_MAX_PLAYERS
                                : RP_MAX_PLAYERS;

            for (int i = 0; i < playerNum; i++) {
                updateCursor__18RPSysCursorDrawMgrFll(pMgr, i, i);
            }
        }

        postUpdatePlayer__18RPSysCursorDrawMgrFv(pMgr);
    }
}
