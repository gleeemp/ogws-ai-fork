#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802385EC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022C4A4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80233BF4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80234488.h>

/**
 * @brief Object whose mode word fn_80238920 updates
 */
struct Unk80238920Arg {
    char unk00[0xBC]; // at 0x0
    s32 unkBC;        // at 0xBC
};

extern Unk804BF768* lbl_804BF768;

// Declarations of functions defined in other units
extern "C" void fn_80216B98(void* pObj, void* pArg, s32 arg, s32 arg2);
extern "C" void fn_80216C9C(void* pObj, void* pArg, s32 arg);
extern "C" void fn_8023C74C(void* pObj);
extern "C" void fn_8023C760(void* pObj);

// Declarations of data defined in other units
extern Unk802356E4At770* lbl_804BF770;

/**
 * @brief Destructor
 */
Unk803C48D0::~Unk803C48D0() {}

/**
 * @brief Constructor
 */
Unk803C48D0::Unk803C48D0() {}

/**
 * @brief Clears the match's counters
 */
extern "C" void fn_8023895C(Unk803C48D0* pSelf) {
    pSelf->mUnk38 = 0;
    pSelf->mUnk3C = 10;
    pSelf->mUnk40 = 0;
    pSelf->mUnk44 = 0;
    pSelf->mUnk48 = 0.0f;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80238958(void) {}

/**
 * @brief Resets the match to its starting state
 */
extern "C" void fn_80238944(Unk803C48D0* pSelf) {
    pSelf->mState = 1;
    pSelf->mUnk10 = 0;
}

/**
 * @brief Leaves the match in state 2, or does nothing in state 1
 *
 * @param pArg Object whose mode word changes
 * @param mode Event that fired
 */
extern "C" void fn_80238920(Unk803C48D0* pSelf, Unk80238920Arg* pArg,
                            int mode) {
    switch (mode) {
    case 0:
        pArg->unkBC = 2;
        pSelf->mState = 2;
        break;
    case 1:
        break;
    }
}

/**
 * @brief Updates the training result state on the given event
 *
 * @param pSelf Match object
 * @param pArg Player slot object
 * @param event Event that fired
 */
extern "C" void fn_802385EC(Unk803C48D0* pSelf, Unk8022C708Obj* pArg,
                            s32 event) {
    if (pSelf->mState == 3) {
        return;
    }
    if (pArg->mUnk1C4 == 4) {
        return;
    }

    switch (event) {
    case 2:
        if (pSelf->mState != 2) {
            break;
        }
        fn_80216C9C(pSelf, pArg, 6);
        if (pArg->mUnk10 > 0.0f) {
            fn_80216B98(pSelf, pArg, 2, 0xA0);
        }
        break;
    case 5:
        if (pSelf->mState == 2 && pArg->mUnk10 < 0.0f) {
            fn_80216C9C(pSelf, pArg, 6);
        }
        break;
    case 6:
        if (pSelf->mState != 3) {
            pSelf->mState = 3;
            RPSndAudioMgr::instance()->startSystemSe(0x3Fu);
            fn_8023C74C(((Unk80238A18At28*)lbl_804BF768->mpUnk28)->mpUnk44);
            ((Unk80238A18At28*)lbl_804BF768->mpUnk28)->mpUnk30->mUnk18 = 1;
            pSelf->mUnk40++;
            pSelf->mUnk44++;
            if (lbl_804BF770->mUnk1C == 0) {
                RPSndAudioMgr::instance()->startSystemSe(
                    "SE_TR_Common_Sports_Training_NotGood");
            }
        }
        break;
    case 11:
        if (lbl_804BF770->mUnk1C != 0) {
            if (pSelf->mState == 3) {
                break;
            }
            pSelf->mUnk38++;
            s32 count = pSelf->mUnk40 + 1;
            f32 scale = 0.1f;
            f32 base = 0.9f;
            base *= base;
            if (count > 2) {
                if (count >= 9) {
                    scale = 0.1f * base;
                } else {
                    s32 remaining = 9 - count;
                    scale = 0.1f *
                            (base + ((1.0f - base) * (f32)remaining) / 7.0f);
                }
            }

            f32 rate = pArg->mUnk1D8 / 0.5f;
            if (rate > 1.0f) {
                rate = 1.0f;
            }

            pSelf->mUnk40 = 0;
            pSelf->mUnk48 += scale * rate;
            pSelf->mUnk3C--;
            if (pSelf->mUnk3C <= 0) {
                f32 fade = (f32)(10 - pSelf->mUnk44) / 10.0f;
                if (fade < 0.0f) {
                    fade = 0.0f;
                }
                pSelf->mUnk3C = 0;
                pSelf->mState = 3;
                pSelf->mUnk48 *= fade * fade;
                break;
            }
        } else {
            pSelf->mUnk38++;
            if (pSelf->mUnk38 > 999) {
                pSelf->mUnk38 = 999;
            }
        }
        fn_8023C760(((Unk80238A18At28*)lbl_804BF768->mpUnk28)->mpUnk44);
        break;
    case 12:
        pSelf->mUnk40++;
        break;
    default:
        break;
    }
}
