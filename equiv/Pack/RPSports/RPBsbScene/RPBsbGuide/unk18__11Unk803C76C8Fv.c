#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbGuide.h>

#include <nw4r/lyt/lyt_pane.h>

extern "C" f32 lbl_804C3E64;
extern "C" f32 lbl_804C3E50;

/**
 * @brief Resets the object and hides its panes
 */
extern "C" void unk18__11Unk803C76C8Fv(Unk803C76C8* pThis) {
    pThis->mUnk2C = lbl_804C3E64;
    pThis->mUnk28 = 0;
    pThis->mUnk29 = 0;
    pThis->mUnk24 = 0;
    pThis->mUnk30 = lbl_804C3E50;

    for (int i = 0; i < 7; i++) {
        pThis->mppPane[i]->SetVisible(false);
    }
}
