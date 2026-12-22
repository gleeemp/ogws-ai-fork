// Behaviour-equivalent tier: counts the ready controllers and updates each
// player's layout icon state, then plays the check sounds and sets the remote
// for the newly connected players.
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem/RPSysNunchukCheckScene.h>
#include <Pack/RPSystem/RPSysPlayerMgr.h>

// Functions defined in this unit
extern "C" void fn_801E3578(RPSysNunchukCheckScene* pObj);

// Data defined in this unit
extern "C" char lbl_80386558[];

/**
 * @brief Re-checks each player's controller and assigns the remote of new ones
 *
 * @param pObj Scene object
 */
extern "C" void fn_801E3760(RPSysNunchukCheckScene* pObj) {
    bool ready;
    u8 count = 0;
    bool ch0 = true;
    bool ch1 = true;
    bool ch2 = true;
    bool ch3 = true;
    u32 remote = 0;
    bool anyReady = false;

    pObj->mIconIndex = 0;
    while (pObj->mIconIndex < pObj->mPlayerNum) {
        u8 index = pObj->mIconIndex;

        if (pObj->mUnk60 != 0) {
            EGG::CoreController* pController =
                EGG::CoreControllerMgr::instance()->getNthController(
                    RPSysPlayerMgr::instance()->getChannel(index));
            ready = (pController->getDevType() == EGG::cDEV_FREESTYLE) ==
                    pObj->mUnk60;
        } else {
            EGG::CoreController* pController =
                EGG::CoreControllerMgr::instance()->getNthController(
                    RPSysPlayerMgr::instance()->getChannel(index));
            if (pController->getDevType() == EGG::cDEV_CORE) {
                pObj->mUnk55[index] = pObj->mUnk55[index] + 1;
                if (pObj->mUnk55[index] >= 0x14) {
                    pObj->mUnk55[index] = 0x14;
                    ready = true;
                } else {
                    ready = false;
                }
            } else {
                pObj->mUnk55[index] = 0;
                ready = false;
            }
        }

        RPSysNunchukCheckLyt* pLyt = pObj->mpLyts[pObj->mIconIndex];
        if (pLyt->mUnk08 == 0 && ready) {
            anyReady = true;
            u8 channel =
                RPSysPlayerMgr::instance()->getChannel(pObj->mIconIndex);
            switch (channel) {
            case 0:
                if (ch0) {
                    ch0 = false;
                    remote += 1;
                }
                break;
            case 1:
                if (ch1) {
                    ch1 = false;
                    remote += 2;
                }
                break;
            case 2:
                if (ch2) {
                    ch2 = false;
                    remote += 4;
                }
                break;
            case 3:
                if (ch3) {
                    ch3 = false;
                    remote += 8;
                }
                break;
            }
        }

        pLyt = pObj->mpLyts[pObj->mIconIndex];
        count += ready;
        pLyt->mUnk08 = ready;
        pObj->mIconIndex++;
    }

    if (pObj->mIconIndex == count) {
        fn_801E3578(pObj);
        return;
    }
    if (!anyReady) {
        return;
    }

    RPSndAudioMgr::instance()->startSystemSeWithRemote(lbl_80386558 + 0x36E,
                                                       remote);
    RPSndAudioMgr::instance()->startSystemSeWithRemote(lbl_80386558 + 0x38B,
                                                       remote);
}
