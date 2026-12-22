// Behaviour-equivalent tier: the saved controller data restore test.
#include <decomp/decomp.h>

#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>
#include <Pack/RPSystem/RPSysPlayerMgr.h>
#include <Pack/RPSystem/RPSysQueuedScene.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSystem/RPSysSceneMgr.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsMenuBgModel.h>

extern "C" void fn_801D95A0(void* pObj, s32 channel);

/**
 * @brief Tests whether the saved controller data can be restored
 *
 * @param pObj Scene
 */
extern "C" s32 fn_801D3538(RPSysPlayerSelectScene* pObj) {
    RPSysPlayerMgr* pMgr = RP_GET_INSTANCE(RPSysPlayerMgr);
    s32 count = pMgr->getPlayerNum();
    // One restore flag per player slot, from mUnk4D upwards
    u8* pRestoreFlags = &pObj->mUnk4D;
    s32 result = 0;

    if (pRestoreFlags[count]) {
        pMgr->loadOldData();
        result = pMgr->isValidOldData();

        if (result) {
            for (s32 i = 0; i < count; i++) {
                if (pMgr->isCtrlOldData(i)) {
                    u8 channel = pMgr->getChannel(i);

                    if (RP_GET_CORE_CTRL(channel)->isCoreBaseDevice()) {
                        fn_801D95A0(pObj->mpUnk88,
                                    RP_GET_CORE_CTRL(channel)->getChannelID());
                    } else {
                        result = 0;
                    }
                }
            }
        }
    }

    if (result) {
        pRestoreFlags[count] = 0;
    }

    return result;
}
