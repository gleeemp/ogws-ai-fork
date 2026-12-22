#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802437EC.h>

/**
 * @brief Rewinds the VS score display's blink animation and binds it to the panes of the current side
 *
 * @param pObj VS score display
 */
extern "C" void fn_802437EC(Unk803C4D00* pObj) {
    pObj->mpAnm[0]->restart();
    pObj->mFlags = (pObj->mFlags & ~0x30) | 8;
    pObj->mpLayout->unbindAllAnmObj();

    if (pObj->mUnk4C[0] == 3 && pObj->mUnk4C[1] == 3) {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[5], true);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[6], true);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[7], true);
    } else if (pObj->mUnk4C[0] == 5 || pObj->mUnk4C[1] == 5) {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[5], true);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[6], true);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[7], true);
    } else if (pObj->mUnk54[0] == 3 && pObj->mUnk54[1] == 3) {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[8], true);
    } else if (pObj->mUnk54[0] != pObj->mUnk4C[0]) {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[5], true);
    } else {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[6], true);
    }
}
