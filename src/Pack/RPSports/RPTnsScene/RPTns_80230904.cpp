#include <Pack/RPAudio/RPSndAudioMgr.h>

#include <Pack/RPAudio/RPSndObject.h>

#include <Pack/RPAudio/RPTnsSndObject.h>

#include <Pack/RPGraphics.h>

#include <Pack/RPGraphics/RPGrpModel.h>

#include <Pack/RPGraphics/RPGrpModelAnm.h>

#include <Pack/RPGraphics/RPGrpModelResManager.h>

#include <Pack/RPKernel/RPSysEffectBase.h>

#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

#include <Pack/RPUtility/RPUtlModel.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8022F1EC.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8024846C.h>

#include <nw4r/math.h>

#include <nw4r/snd/snd_SoundArchive.h>

#include <Pack/types_pack.h>

#include <revolution/GX.h>

#include <revolution/MTX/mtx.h>

#include <types.h>

#include <Pack/RPSports/RPTnsScene/RPTnsScene.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80221664.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80230904.h>

//! Game state of the session, the object at lbl_804BF770
extern "C" Unk803C38C8* lbl_804BF770;
//! Sound name the case-5 arm plays
extern "C" const char lbl_8038B670[];
//! Tests whether the sound entry still has a sound object to play
extern "C" s32 fn_8021C480(RPTnsSndObject* pObj);
//! Switches the session to the given mode and forwards it to the entry
extern "C" void fn_80216C9C(Unk803C45E0* pObj, RPTnsSndEntry* pArg, s32 mode);
//! Passes the entry's position on to the draw list
extern "C" void fn_80216B98(Unk803C45E0* pObj, RPTnsSndEntry* pArg, s32 index,
                            s32 value);
//! Rebuilds the object's look-up table from its slot indices
extern "C" void fn_80216D5C(Unk803C45E0* pObj);
//! Starts one of the per-player objects of the scene
extern "C" void fn_8022EF18(Unk8022EEB4* pObj);
//! Interpolates one of the per-player widgets of the scene
extern "C" void fn_8022DF20(Unk803C4438* pObj);
//! Returns the entry to the sound object's ring of entries
extern "C" void fn_8021BE50(RPTnsSndObject* pObj, RPTnsSndEntry* pArg,
                            s32 flag);

/**
 * @brief Destructor
 */
Unk803C45E0::~Unk803C45E0() {}

/**
 * @brief Constructor
 */
Unk803C45E0::Unk803C45E0() {}

/**
 * @brief Initializes the object state
 */
extern "C" void fn_80230EAC(Unk803C45E0* pObj) {
    pObj->mPoints = 0;
    pObj->mUnk40 = 50;
    pObj->mUnk44 = 50;
    pObj->mUnk3C = 0;
    pObj->mUnk48 = 0;
    pObj->mUnk4C = 0;
    pObj->mUnk50 = 0.0f;
    pObj->mUnk54 = 0;
}

/**
 * @brief Empty function
 */
extern "C" void fn_80230EA8(void) {}

/**
 * @brief Initializes the object state
 */
extern "C" void fn_80230E8C(Unk803C45E0* pObj) {
    pObj->mUnk08 = 1;
    pObj->mMode = 2;
    pObj->mUnk10 = 0;
}

/**
 * @brief Empty function
 */
extern "C" void fn_80230E88(void) {}

/**
 * @brief Handles a training command on the object
 */
extern "C" void fn_80230904(Unk803C45E0* pObj, RPTnsSndEntry* pArg, s32 index) {
    if (pObj->mMode == 3) {
        return;
    }
    if (pArg->mUnk1C4 == 4) {
        return;
    }

    switch (index) {
    case 0:
        if (fn_8021C480(pArg->mpSound) != 0) {
            fn_80216C9C(pObj, pArg, 6);
            pObj->mUnk50 += 0.008f;
            fn_80216B98(pObj, pArg, 0, 0xA0);
        }
        break;
    case 1:
        if (fn_8021C480(pArg->mpSound) != 0) {
            fn_80216C9C(pObj, pArg, 6);
            pObj->mUnk50 += 0.008f;
        }
        break;
    case 2:
        if (fn_8021C480(pArg->mpSound) != 0 || pObj->mMode != 2) {
            break;
        }
        fn_80216B98(pObj, pArg, 2, 0xA0);
        {
            u32 flag = pObj->mSlotIndex[0] & 2;
            pObj->mUnk44--;
            s32 count = ++pObj->mUnk54;
            if (flag == 0) {
                if (count >= 10) {
                    goto body2;
                }
            } else {
                if (count >= 5) {
                    goto body2;
                }
            }
            goto after2;
        body2:
            {
                s32 tmp = pObj->mSlotIndex[0];
                pObj->mUnk54 = 0;
                pObj->mSlotIndex[0] = pObj->mSlotIndex[2];
                pObj->mSlotIndex[2] = tmp;
                fn_80216D5C(pObj);
                fn_8022EF18(lbl_804BF768->GetPlayerObjects()->mpEEB4[0]);
            }
        }
    after2:
        fn_8021BE50(lbl_804BF768->GetPlayerObjects()->mpSndObjects[0], pArg, 1);
        fn_80216C9C(pObj, pArg, 6);
        break;
    case 5:
        pObj->mPoints++;
        if (pObj->mPoints > 999) {
            pObj->mPoints = 999;
        }
        pArg->mUnk1C4 = 4;
        const char* pName = lbl_8038B670;
        RPSndAudioMgr::instance()->startSystemSe(pName);
        if (lbl_804BF770->mUnk1C == 0) {
            break;
        }
        pObj->mUnk48++;
        if (pObj->mUnk48 > pObj->mUnk4C) {
            pObj->mUnk4C = pObj->mUnk48;
        }
        pObj->mUnk50 += 0.02f;
        if (pObj->mMode != 3 && pObj->mUnk3C + pObj->mPoints >= 50) {
            f32 ratio = (f32)pObj->mUnk4C / 50.0f;
            f32 sqrtTerm = (ratio <= 0.0f) ? 0.0f
                                                   : ratio * nw4r::math::FrSqrt(ratio);
            f32 ratio2 = (f32)(50 - pObj->mUnk3C) / 50.0f;
            if (ratio2 < 0.0f) {
                ratio2 = 0.0f;
            }
            pObj->mMode = 3;
            pObj->mUnk50 *= ratio2 * sqrtTerm;
        }
        break;
    case 6:
        pArg->mUnk1C4 = 4;
        RPSndAudioMgr::instance()->startSystemSe(0x26u);
        RPSndAudioMgr::instance()->startSystemSe(0x3Du);
        if (lbl_804BF770->mUnk1C != 0) {
            pObj->mUnk3C++;
            pObj->mUnk48 = 0;
            if (pObj->mMode != 3 && pObj->mUnk3C + pObj->mPoints >= 50) {
                f32 ratio = (f32)pObj->mUnk4C / 50.0f;
                f32 sqrtTerm = (ratio <= 0.0f) ? 0.0f
                                               : ratio * nw4r::math::FrSqrt(ratio);
                f32 ratio2 = (f32)(50 - pObj->mUnk3C) / 50.0f;
                if (ratio2 < 0.0f) {
                    ratio2 = 0.0f;
                }
                pObj->mMode = 3;
                pObj->mUnk50 *= ratio2 * sqrtTerm;
            } else {
                fn_8022DF20(lbl_804BF768->GetPlayerObjects()->mp4438[1]);
            }
        } else {
            pObj->mMode = 3;
        }
        break;
    case 7:
        if (lbl_804BF770->mUnk1C != 0) {
            if (--pObj->mUnk40 <= 0) {
                pObj->mUnk40 = 0;
                lbl_804BF768->GetPlayerObjects()->mpSndObjects[1]->mFlagsC0 &= ~1;
            }
        }
        break;
    case 8:
        {
            u32 flag = pObj->mSlotIndex[0] & 2;
            pObj->mUnk44--;
            s32 count = ++pObj->mUnk54;
            if (flag == 0) {
                if (count >= 10) {
                    goto body8;
                }
            } else {
                if (count >= 5) {
                    goto body8;
                }
            }
            break;
        body8:
            {
                s32 tmp = pObj->mSlotIndex[0];
                pObj->mUnk54 = 0;
                pObj->mSlotIndex[0] = pObj->mSlotIndex[2];
                pObj->mSlotIndex[2] = tmp;
                fn_80216D5C(pObj);
                fn_8022EF18(lbl_804BF768->GetPlayerObjects()->mpEEB4[0]);
            }
        }
        break;
    default:
        break;
    }
}
