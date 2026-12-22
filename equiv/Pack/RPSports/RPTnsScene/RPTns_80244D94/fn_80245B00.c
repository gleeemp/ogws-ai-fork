// Behaviour-equivalent tier: refreshes the per-player cursor entries and
// restarts the sound/rumble feedback for each entry whose pointer changed;
// written from the disassembly, certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPKernel/RPSysControllerMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>

extern "C" void fn_80244D94(Unk80244D28* pObj);
extern "C" void fn_802449E8(Unk80244D28* pObj);
extern "C" void fn_8024471C(Unk80244D28* pObj);

extern "C" void fn_80245B00(Unk80244D28* pObj) {
    bool hidden = false;
    bool playing = false;

    if (!(pObj->mFlags & 2)) {
        if (pObj->mFlags & 4) {
            playing = true;
        }
    }
    if (playing) {
        if (!(pObj->mFlags & 0x20)) {
            hidden = true;
        }
    }
    if (hidden) {
        return;
    }

    s32 saved[4];
    s32 i = pObj->mNumEntries - 1;
    Unk80244D28Entry* pEntry = &pObj->mEntry[i];
    do {
        saved[i] = pEntry->mUnk2C;
        pEntry->mUnk2C = 0;
        pEntry--;
    } while (--i >= 0);

    fn_80244D94(pObj);
    fn_802449E8(pObj);
    fn_8024471C(pObj);

    if (pObj->mFlags & 8) {
        return;
    }

    i = pObj->mNumEntries - 1;
    pEntry = &pObj->mEntry[i];
    s32* pSaved = saved + i;
    do {
        s32 p = pEntry->mUnk2C;
        if (p != 0 && p != *pSaved) {
            RPSysCoreController* pCtrl = static_cast<RPSysCoreController*>(
                EGG::CoreControllerMgr::instance()->getNthController(
                    pEntry->mPadIndex));
            pCtrl->rumble(RPSysCoreController::ERumblePattern_Cursor);
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                0x11, 1 << pEntry->mPadIndex);
            RPSndAudioMgr::instance()->startSystemSeWithRemote(0x12, 0xF);
        }
        pSaved--;
        pEntry--;
    } while (--i >= 0);
}
