// Behaviour-equivalent tier: collects the distinct remote channels of the
// connected players, plays the two nunchuk check sounds through them and
// moves the scene on to its next state.
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem/RPSysNunchukCheckScene.h>
#include <Pack/RPSystem/RPSysPlayerMgr.h>

// Data defined in this unit
extern "C" char lbl_80386558[];

/**
 * @brief Collects the connected remote channels and starts the nunchuk check
 *
 * @param pObj Scene object
 */
extern "C" void fn_801E3578(RPSysNunchukCheckScene* pObj) {
    bool ch0 = true;
    bool ch1 = true;
    bool ch2 = true;
    bool ch3 = true;
    u32 remote = 0;

    pObj->mIconIndex = 0;
    while (pObj->mIconIndex < pObj->mPlayerNum) {
        switch (RPSysPlayerMgr::instance()->getChannel(pObj->mIconIndex)) {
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
        pObj->mIconIndex++;
    }

    RPSndAudioMgr::instance()->startSystemSeWithRemote(lbl_80386558 + 0x334,
                                                       remote);
    RPSndAudioMgr::instance()->startSystemSeWithRemote(lbl_80386558 + 0x351,
                                                       remote);

    pObj->mState = 2;
    pObj->mUnk5C = 0x30;
}
