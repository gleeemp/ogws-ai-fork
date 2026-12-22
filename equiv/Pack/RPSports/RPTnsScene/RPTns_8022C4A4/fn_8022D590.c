// Behaviour-equivalent tier: the widget's per-frame step. Argument 0 counts the
// widget's timer toward its next roll; 1 closes a finished roll and, when its
// sound is still playing, stops it; 2 arms the timer; any other value only
// records the argument. Every path ends by storing the argument at +0xC.
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022C4A4.h>

extern "C" {
extern Unk803C4418Entry* lbl_804BDDF0;
extern const f32 lbl_804C2938;
extern const f32 lbl_804C293C;
}

extern "C" void fn_8022D590(Unk803C4438* pThis, s32 arg) {
    if (arg == 0) {
        pThis->mUnk10 = (s32)(lbl_804C2938 * (lbl_804C293C - pThis->mUnk30)) + 70;

        s32 mode = 0;
        if (lbl_804BDDF0->mUnk00 == 0) {
            if (pThis->mUnk28 > 10) {
                if (pThis->mUnk28 >= 15) {
                    pThis->mUnk28 = 0;
                    mode = 2;
                }
            } else if (pThis->mUnk28 == 10) {
                mode = 1;
            }
        }

        switch (mode) {
        case 1:
            pThis->mUnk2C = 1;
            pThis->mUnk10 += 100;
            break;
        case 2:
            pThis->mUnk2C = 1;
            pThis->mUnk10 += 40;
            break;
        }

        pThis->mUnk10 -= pThis->mUnk14;
        if (pThis->mUnk10 < 1) {
            pThis->mUnk10 = 1;
        }
    } else if (arg == 1) {
        if (pThis->mUnk2C != 0) {
            RPSndAudioMgr* pSnd = RPSndAudioMgr::instance();

            if (*(u32*)((u8*)pThis->mpUnk04 + 0xC0) & 1) {
                bool isBgm = false;

                if (pSnd->isFanfareDisabled()) {
                    const char* pLabel =
                        pSnd->getSoundArchive().GetSoundLabelString(0x31);
                    isBgm = pLabel[7] == 'B' && pLabel[8] == 'G' &&
                            pLabel[9] == 'M';
                }

                if (!isBgm) {
                    ((RPSndAudioMgrVt*)pSnd)->V44(
                        (u8*)pSnd->getSystemSeHandle(), (u32)0x31);
                }
            }

            pThis->mUnk2C = 0;
        }

        pThis->mUnk20 += lbl_804BDDF0->mUnk04;
        if (pThis->mUnk20 > lbl_804C293C) {
            pThis->mUnk20 = lbl_804C293C;
        }
    } else if (arg == 2) {
        pThis->mUnk14 = 0;
        pThis->mUnk10 = 50;
    }

    pThis->mUnk0C = arg;
}
