#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>
#include <Pack/RPSports/RPGolScene/RPGol_802C16A4.h>

extern "C" RPGolWindManager* lbl_804BF920;
extern "C" RPGolWind948* lbl_804BF948;
extern "C" RPGolWind8D0* lbl_804BF8D0;
extern "C" u8* lbl_804BF860;

extern "C" void fn_802AB30C(void*);
extern "C" s32 fn_802AB198(void*, s32, s32);
extern "C" s32 fn_802AB230(void*, s32, s32);
extern "C" s32 fn_802AB2D4(void*);
extern "C" s32 fn_802AB2B8(void*);
extern "C" s32 fn_802AB138(void*);
extern "C" void fn_802AB144(void*);
extern "C" void fn_802AC2A0(void*);
extern "C" void fn_802BABE8(RPGolWind948*, s32, s32);
extern "C" s32 fn_8028ED30(u8*, void*);
extern "C" void fn_8028EC84(u8*);
extern "C" void fn_8028EB20(void);
extern "C" void fn_8028EBCC(void);
extern "C" s32 fn_8029CB74(void);
extern "C" s32 fn_8029CCBC(s32, s32);
extern "C" u32 OSGetTick(void);

/**
 * @brief Updates the golf shot sound state and wind parameters
 *
 * @param pStream Message stream
 */
extern "C" void fn_802C3FC4(RPGolBitStream* pStream) {
    fn_802AB30C(pStream);

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        fn_8028EC84(lbl_804BF860);

        RPGolWind948* pWind = lbl_804BF948;
        pWind->mpSound->m4 = lbl_804BF8D0->m338;
        pWind->mpSound->m1C = fn_8029CB74();

        s32 count = lbl_804BF8D0->m338;
        for (s32 i = 0; i < count; i++) {
            pWind->mpSound->m20[i] = fn_8029CCBC(i, 0);
        }

        fn_802BABE8(pWind, 4, 1);
        fn_802BABE8(pWind, 1, 1);

        RPGolWindSndMgr* pSnd = (RPGolWindSndMgr*)RPSndAudioMgr::instance();
        bool isPlayingFanfare =
            pSnd->mpStreamSound != NULL && pSnd->mpStreamSound->GetId() == 0x68;
        if (!isPlayingFanfare && !pSnd->mIsDisableFanfare) {
            if (pSnd->mpStreamSound != NULL) {
                pSnd->mpStreamSound->Stop(0);
            }
            pSnd->m940 = OSGetTick();
            pSnd->m944 = 0;
            ((RPSndAudioMgrVt*)pSnd)->V44((u8*)pSnd + 0x924, 0x68);
        }
    }

    RPSysCoreController* pController = RPSysCoreController::getActiveController();
    s32 bit = (pController->getCoreStatus()->getTrigger() >> 11) & 1;
    s32 mode = fn_8028ED30(lbl_804BF860, pController);
    if (fn_802AB198(pStream, mode, bit) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        RPGolWind948* pWind = lbl_804BF948;
        fn_802BABE8(pWind, 4, 0);
        fn_802BABE8(pWind, 1, 0);

        RPGolWindSndMgr* pSnd = (RPGolWindSndMgr*)RPSndAudioMgr::instance();
        if (pSnd->mpStreamSound != NULL) {
            pSnd->mpStreamSound->Stop(0x3C);
        }
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        fn_802AB144(pStream);
    }

    if (fn_802AB230(pStream, 1, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        if (lbl_804BF8D0->m338 == 1) {
            fn_8028EB20();
        } else {
            fn_8028EBCC();
        }
    }

    if (fn_802AB198(pStream, fn_802AB138(pStream) == 0, 0) != 0) {
        return;
    }

    fn_802AC2A0(&lbl_804BF920->mpGroup08->mStates[2]);
}
