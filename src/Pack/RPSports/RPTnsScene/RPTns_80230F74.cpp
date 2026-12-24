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

#include <Pack/RPSports/RPTnsScene/RPTns_80230904.h>

extern "C" void* lbl_804BF768;
extern s32 sTVMode__Q23EGG6Screen;
extern "C" s32 fn_8021C480(void* pObj);
extern "C" void fn_80216C9C(void* pObj, void* pArg, s32 arg);
extern "C" void fn_80216B98(void* pObj, void* pArg, s32 arg0, s32 arg1);
extern "C" void fn_8021BE50(void* pObj, void* pArg, s32 arg);
extern "C" void fn_80241D88(void* pObj, f32* pVec, s32 index, u32 value);
extern "C" void* lbl_804BF770;
extern "C" u8 lbl_8038B698[];
extern "C" void fn_802233D8(void* pObj, s32 count, Vec* pPos, Vec* pVec);
extern "C" void fn_80222B04(void* pObj);
extern "C" void (Unk803C4570::*lbl_803C4528[])();

struct Unk8022F1ECMode {
    u8 pad_00[0x1C];
    void* mpUnk1C; // at 0x1C
};

extern "C" void fn_802300E8(Unk8022F1EC* pObj);

extern "C" bool fn_8022F7A4(void*, const nw4r::math::VEC3* pValue);

/**
 * @brief Copies a vector, scaling X for the widescreen mode
 */
extern "C" void fn_8023191C(void*, const Vec* pSrc, Vec* pDst) {
    *pDst = *pSrc;

    if (sTVMode__Q23EGG6Screen == EGG::Screen::TV_MODE_WIDE) {
        pDst->x = pSrc->x *
                  ((f32)EGG::Screen::GetSizeXMax(EGG::Screen::TV_MODE_STD) /
                   (f32)EGG::Screen::GetSizeXMax(EGG::Screen::TV_MODE_WIDE));
    }
}

/**
 * @brief Turns the depth of field of the scene on
 */
extern "C" void fn_802318E0(void) {
    RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathDOF()->On();
}

/**
 * @brief Turns the depth of field of the scene off
 */
extern "C" void fn_802318A4(void) {
    RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathDOF()->Off();
}

/**
 * @brief Destructor
 */
Unk803C4638::~Unk803C4638() {}

/**
 * @brief Constructor
 */
Unk803C4638::Unk803C4638() {}

/**
 * @brief Initializes the object state
 */
extern "C" void fn_802317E4(Unk8022F1EC* pObj) {
    pObj->field_38 = 0;
    pObj->field_40 = 30;
    pObj->field_44 = 30;
    pObj->field_3C = 0;
    *(f32*)&pObj->field_48 = 0.0f;
    pObj->field_4C = 0;
}

// TODO(fork): 99.86% registers: the final sound manager temporary uses r29
// where retail reuses the first loop's r28; every other instruction matches.
/**
 * @brief Plays a sound when a nearby actor reaches a boundary
 */
extern "C" void fn_802314A4(Unk8022F1EC* pObj) {
    Unk80244BF768* pCtx = (Unk80244BF768*)lbl_804BF768;
    Unk8022A750Obj* pListObj = (Unk8022A750Obj*)pCtx->mpUnk1C;
    Unk802314A4Actor* pActor;
    Unk802314A4Actor* pActor2;

    {
        void* pUnk = pCtx->mpUnk28->GetUnk28();

        Unk8022A750List* pList = pListObj->mpUnk8->mpList;
        pList->mpPrev = NULL;
        pList->mpNext = pList->mpFirst;

        while ((pActor = NextActor802314A4(pListObj)) != NULL) {
            if (pActor->mUnk1CC < 2) {
                continue;
            }
            if (pActor->mState == 3) {
                if (pObj->field_04 == 3) {
                    continue;
                }

                Vec pos;
                Vec vec;
                fn_802233D8(pActor, 0x1E0, &pos, &vec);
                if (!fn_8022F7A4(pUnk, (const nw4r::math::VEC3*)&pos)) {
                    if (vec.z >= 0.0f ||
                        PSVECMag(&vec) <= 0.01f) {
                        fn_80216C9C(pObj, pActor, 0xC);
                    }
                } else if (pActor->mUnk1CC > 0x64) {
                    fn_80216C9C(pObj, pActor, 0xC);
                    fn_80222B04(pActor);
                }
            } else if (pActor->mVelZ < 0.0f &&
                       PSVECMag((Vec*)&pActor->mVelX) <= 0.01f) {
                fn_80222B04(pActor);
            }
        }
    }

    {
        Unk8022A750List* pList = pListObj->mpUnk8->mpList;
        pList->mpPrev = NULL;
        pList->mpNext = pList->mpFirst;
    }

    while ((pActor2 = NextActor802314A4(pListObj)) != NULL) {
        if (pActor2->mState == 3 &&
            pActor2->mUnk10 <= 80.0f &&
            ((pActor2->mUnk08 >= 80.0f &&
              pActor2->mVelX >= 0.01f) ||
             (pActor2->mUnk08 <= (-80.0f) &&
              pActor2->mVelX <= -0.01f) ||
             (pActor2->mUnk10 >= -100.0f &&
              pActor2->mVelZ >= 0.01f))) {
            fn_80216C9C(pObj, pActor2, 0xC);
        }
    }

    if (pObj->field_04 != 3 && pObj->field_4C > 0) {
        if (--pObj->field_4C == 0) {
            RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x3C);
        }
    }
}

/**
 * @brief Initializes the object state
 */
extern "C" void fn_80231488(Unk8022F1EC* pObj) {
    pObj->field_08 = 1;
    pObj->field_04 = 2;
    *(s32*)&pObj->field_10 = 0;
}

/**
 * @brief Empty function
 */
extern "C" void fn_80231484(void) {}

/**
 * @brief Handles a training command on the object
 */
extern "C" void fn_80230F80(Unk8022F1EC* pObj, Unk80230904Arg* pArg, s32 index) {
    if (pObj->field_04 == 3) {
        return;
    }
    if (pArg->field_1C4 == 4) {
        return;
    }

    switch (index) {
    case 1:
        if (fn_8021C480(pArg->field_1DC) != 0) {
            fn_80241D88(((Unk80244BF768*)lbl_804BF768)->mpUnk30->mpUnk0C,
                        (f32*)&pArg->mVec08, 1, 0xA0);
            fn_80216C9C(pObj, pArg, 0xC);
        }
        break;
    case 2:
        if (fn_8021C480(pArg->field_1DC) != 0 || pObj->field_04 != 2) {
            break;
        }
        fn_80216B98(pObj, pArg, 2, 0xA0);
        pObj->field_44--;
        fn_8021BE50(((Unk80244BF768*)lbl_804BF768)->mppPlayer[1], pArg, 1);
        fn_80216C9C(pObj, pArg, 6);
        break;
    case 11:
        pArg->field_1C4 = 4;
        {
            const char* pName = (const char*)lbl_8038B698;
            RPSndAudioMgr::instance()->startSystemSe(pName);
        }
        if (pObj->field_04 != 3 && pObj->field_4C > 0) {
            RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x37);
            pObj->field_4C = 0;
        }
        (*(s32*)&pObj->field_38)++;
        if (*(s32*)&pObj->field_38 > 999) {
            *(s32*)&pObj->field_38 = 999;
        }
        if (((Unk8022F1ECMode*)lbl_804BF770)->mpUnk1C == NULL) {
            break;
        }
        if ((pArg->field_1E8 & 0x20) != 0) {
            *(f32*)&pObj->field_48 += 0.026666667f;
        } else {
            *(f32*)&pObj->field_48 += 0.033333335f;
        }
        if (pObj->field_04 == 3 || pObj->field_3C + *(s32*)&pObj->field_38 < 30) {
            break;
        }
        {
            f32 ratio = (f32)(30 - pObj->field_3C) / 30.0f;
            if (ratio < 0.0f) {
                ratio = 0.0f;
            }
            pObj->field_04 = 3;
            *(f32*)&pObj->field_48 *= ratio * ratio;
        }
        break;
    case 12:
        fn_80241D88(((Unk80244BF768*)lbl_804BF768)->mpUnk30->mpUnk0C,
                    (f32*)&pArg->mVec08, 1, 0xA0);
        if (((Unk8022F1ECMode*)lbl_804BF770)->mpUnk1C != NULL) {
            if (pObj->field_04 == 3) {
                break;
            }
            if ((pArg->field_1E8 & 0x20) != 0) {
                *(f32*)&pObj->field_48 += 0.013333334f;
            } else {
                *(f32*)&pObj->field_48 += 0.0033333334f;
            }
            fn_80216C9C(pObj, pArg, 6);
            break;
        } else {
            fn_80216C9C(pObj, pArg, 6);
            break;
        }
    case 6:
        pArg->field_1C4 = 4;
        RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x3E);
        if (((Unk8022F1ECMode*)lbl_804BF770)->mpUnk1C != NULL) {
            pObj->field_3C++;
            if (pObj->field_04 != 3 &&
                pObj->field_3C + *(s32*)&pObj->field_38 >= 30) {
                f32 ratio = (f32)(30 - pObj->field_3C) / 30.0f;
                if (ratio < 0.0f) {
                    ratio = 0.0f;
                }
                pObj->field_04 = 3;
                *(f32*)&pObj->field_48 *= ratio * ratio;
            } else {
                fn_802300E8(
                    (Unk8022F1EC*)((Unk80244BF768*)lbl_804BF768)->mpUnk28->mpUnk28);
            }
        } else {
            const char* pName = (const char*)(lbl_8038B698 + 0x26);
            RPSndAudioMgr::instance()->startSystemSe(pName);
            pObj->field_04 = 3;
        }
        break;
    case 7:
        if (((Unk8022F1ECMode*)lbl_804BF770)->mpUnk1C != NULL) {
            if (--pObj->field_40 <= 0) {
                pObj->field_40 = 0;
                RPTnsSndObject* pSnd =
                    (RPTnsSndObject*)((Unk80244BF768*)lbl_804BF768)->mppPlayer[2];
                pSnd->mFlagsC0 &= ~1u;
            }
        }
        break;
    case 8:
        pObj->field_44--;
        break;
    default:
        break;
    }
}

/**
 * @brief Sets the object's mode
 */
extern "C" void fn_80230F74(Unk8022F1EC* pObj) DECOMP_DONT_INLINE {
    pObj->field_4C = 5;
}
