// Behaviour-equivalent tier: player-select entry setup for the current player.
#include <types.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsObj.h>
#include <Pack/RPUtility/RPUtlLytBase.h>
#include <Pack/RPSystem/RPSysPlayerMgr.h>

#include <egg/core/eggController.h>

extern "C" RPSysPlayerMgr* spInstance__14RPSysPlayerMgr;
extern "C" EGG::CoreControllerMgr* sInstance__Q23EGG17CoreControllerMgr;

extern "C" void fn_801E01E4(RPSportsObj* pObj);
extern "C" void fn_801D7220(void* pFrame, int a, int b);
extern "C" void fn_801DF338(void* pLyt, void* pMessage, int player, int flag);
extern "C" void fn_801DF0A4(void* pLyt, int arg0, int arg1, int arg2);
extern "C" void fn_801DE958(void* pSelect, int a, int b, int c);
extern "C" void fn_801DF264(void* pLyt, void* pMessage);
extern "C" void fn_801E02B0(RPSportsObj* pObj, int arg);
extern "C" void fn_801D930C(void* pMgr, int flag);
extern "C" void fn_801D95E0(void* pMgr, int channel);

/**
 * @brief Sets up the player select entries for the current player
 *
 * @param pObj Object
 * @param channel Player index
 */
extern "C" void fn_801E2970(RPSportsObj* pObj, int channel) {
    pObj->mPlayer = channel;
    pObj->mChannel = spInstance__14RPSysPlayerMgr->getChannel(channel);

    RPSportsObjEntry* pEntry = &pObj->mpEntries[0];
    pEntry->mActive = 1;
    pEntry->mUnk4 = 0;
    pEntry->mUnk8 = ((u8*)pObj->mpKokeshiMgr)[0x53];
    pEntry->mUnkC = 0;
    pEntry->mUnk10 = (pEntry->mUnk8 - 1) / 10 + 1;
    pEntry->mUnk14 = pEntry->mUnk8 < 10 ? pEntry->mUnk8 : 10;

    pEntry = &pObj->mpEntries[1];
    pEntry->mActive = 1;
    pEntry->mUnk4 = 0;
    pEntry->mUnk8 = ((u8*)pObj->mpKokeshiMgr)[0x54];
    pEntry->mUnkC = 0;
    pEntry->mUnk10 = 1;
    pEntry->mUnk14 = ((u8*)pObj->mpKokeshiMgr)[0x54];

    fn_801E01E4(pObj);

    pObj->mState = 0;
    pObj->mSubState = 0;
    pObj->mUnk14 = 0xF;
    fn_801D7220(pObj->mpMenuFrame, 0, -1);
    pObj->mpUnk30->reset();
    pObj->mpUnk34->reset();
    pObj->mpPlayerSelect->reset();

    fn_801DF338(pObj->mpPlayerSelect, pObj->mpMessage, pObj->mPlayer,
                spInstance__14RPSysPlayerMgr->getPlayerNum() - 1 == 0);
    fn_801DF0A4(pObj->mpPlayerSelect, pObj->mMode, 2, 1);

    int idx;
    switch (pObj->mMode) {
    case 0:
        idx = 0;
        break;
    case 1:
        idx = 1;
        break;
    case 2: {
        EGG::CoreController* pCtrl =
            sInstance__Q23EGG17CoreControllerMgr->getNthController(pObj->mChannel);
        idx = pCtrl->getChannelID() + 2;
        break;
    }
    default:
        idx = 1;
        break;
    }

    if (pObj->mpEntries[idx].mUnk10 > 1) {
        fn_801DE958(pObj->mpPlayerSelect, 1, 1, 0);
    }

    fn_801DF264(pObj->mpPlayerSelect, pObj->mpMessage);
    fn_801E02B0(pObj, 0);
    fn_801D930C(pObj->mpKokeshiMgr, 1);
    fn_801D95E0(pObj->mpKokeshiMgr, pObj->mPlayer);
}
