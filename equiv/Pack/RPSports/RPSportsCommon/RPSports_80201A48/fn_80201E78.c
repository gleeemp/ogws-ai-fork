// Behaviour-equivalent tier: advances the training result screen through its
// four states: on a timer, plays the state's sound pair and binds the state's
// animation, then runs its effect creators and finally triggers the finish
// helper, advancing the timer and computing the layout every frame.
#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPSports/RPSportsCommon/RPSports_80201A48.h>

#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

struct Unk80201A48;

extern "C" {

// Functions defined in other units
void fn_801C48F4(void* pObj, void* pUnk);
void fn_80201240(Unk80201A48* pObj);

// Data defined in this unit
extern char lbl_80389958[];
extern f32 lbl_804BDD2C;
extern f32 lbl_804BF758;
extern f32 lbl_804C21B4;
extern f32 lbl_804C21BC;

/**
 * @brief Object operated on by this unit, as far as this function sees it
 */
struct Unk80201A48 {
    char unk00[0xAC];           // at 0x0
    char unkAC[0x170 - 0xAC];   // at 0xAC
    RPSysLayout* pLayout;       // at 0x170
    RPSysLytAnmObj* pAnmObj;    // at 0x174
    RPSysLytAnmObj* pAnmObj178; // at 0x178
    char unk17C[0x1A0 - 0x17C]; // at 0x17C
    nw4r::lyt::Pane* pPane1A0;  // at 0x1A0
    char unk1A4[0x224 - 0x1A4]; // at 0x1A4
    RPSysEffect* mEffects[9];   // at 0x224
    u32 field_0x248;            // at 0x248
    s32 field_0x24C;            // at 0x24C
    s32 field_0x250;            // at 0x250
    s32 field_0x254;            // at 0x254
    f32 field_0x258;            // at 0x258
};

/**
 * @brief Advances the training result screen
 *
 * @param pObj Object
 */
void fn_80201E78(Unk80201A48* pObj) {
    switch (pObj->field_0x248) {
    case 0:
        if (pObj->field_0x258 > lbl_804BF758) {
            switch (pObj->field_0x254) {
            case 0:
                RPSndAudioMgr::instance()->startSystemSe(lbl_80389958 + 0x416);
                RPSndAudioMgr::instance()->startSystemSe(lbl_80389958 + 0x430);
                break;
            case 1:
                RPSndAudioMgr::instance()->startSystemSe(lbl_80389958 + 0x44C);
                RPSndAudioMgr::instance()->startSystemSe(lbl_80389958 + 0x466);
                break;
            case 2:
                RPSndAudioMgr::instance()->startSystemSe(lbl_80389958 + 0x482);
                RPSndAudioMgr::instance()->startSystemSe(lbl_80389958 + 0x49A);
                break;
            case 3:
                RPSndAudioMgr::instance()->startSystemSe(lbl_80389958 + 0x4B4);
                RPSndAudioMgr::instance()->startSystemSe(lbl_80389958 + 0x4D0);
                break;
            }

            pObj->pPane1A0->SetVisible(true);
            RPSysLayout::bindAnmObjToPane(pObj->pAnmObj178, pObj->pPane1A0,
                                          true);

            RPSysFrameCtrl* pFrameCtrl = &pObj->pAnmObj178->mFrameCtrl;
            pFrameCtrl->mUpdateRate = lbl_804C21BC;
            pFrameCtrl->restart();

            pObj->field_0x258 = lbl_804C21B4;
            pObj->field_0x248++;
        }
        break;
    case 1:
        fn_80201240(pObj);
        pObj->field_0x248++;
        break;
    case 2:
        if (pObj->field_0x258 > lbl_804BDD2C) {
            switch (pObj->field_0x254) {
            case 0:
                pObj->mEffects[7]->create();
                pObj->mEffects[8]->create();
                break;
            case 1:
                pObj->mEffects[5]->create();
                pObj->mEffects[6]->create();
                break;
            case 2:
                pObj->mEffects[3]->create();
                pObj->mEffects[4]->create();
                break;
            case 3:
                pObj->mEffects[0]->create();
                pObj->mEffects[1]->create();
                pObj->mEffects[2]->create();
                break;
            }
            pObj->field_0x248++;
        }
        break;
    case 3:
        if (pObj->pAnmObj178->mFrameCtrl.mFlags & 1) {
            fn_801C48F4(pObj, pObj->unkAC);
        }
        break;
    }

    pObj->field_0x258 += lbl_804C21BC;
    pObj->pLayout->calc();
}

} // extern "C"
