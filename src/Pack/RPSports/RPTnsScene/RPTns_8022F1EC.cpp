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

struct Unk8022F1EC;
struct Unk803C4564Entry {
    RPSysEffect* mpEffect;     // at 0x0
    nw4r::math::VEC3 mPos;     // at 0x4
    f32 mLife;                 // at 0x10
};


// Extern Functions
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 size, u32 count);
extern "C" const f32 lbl_804C2A60;
extern "C" void* lbl_804BF768;
extern s32 sTVMode__Q23EGG6Screen;
extern "C" void fn_8022FAE8(void* pObj, int arg);
extern "C" u32 lbl_804A60C0[];
extern nw4r::math::MTX33 lbl_804A47AC;
extern "C" nw4r::math::VEC3 lbl_804A4794;
extern "C" f32 s_cameraMtx__Q23EGG6DrawGX[3][4];
extern "C" u8 lbl_804C2A08;
extern "C" u8 lbl_804C2A0C;
extern "C" int fn_801BE1A8(void* pDst, void* pSrc);
extern "C" void fn_801BE004(nw4r::math::MTX34* pMtx, const nw4r::math::VEC3& rPos,
                           const nw4r::math::MTX33& rRot, const nw4r::math::VEC3& rScale);
extern "C" s32 fn_8021C480(void* pObj);
extern "C" void fn_80216C9C(void* pObj, void* pArg, s32 arg);
extern "C" void fn_80216B98(void* pObj, void* pArg, s32 arg0, s32 arg1);
extern "C" void fn_80216D5C(void* pObj);
extern "C" void fn_801BE3CC(void* pObj, u16 id, const char* pName, s32 arg3,
                            s32 arg4, s32 arg5, s32 arg6);
extern "C" u8 lbl_8038B630[];
extern "C" f32 lbl_804A4770[];
extern "C" void fn_8022EF18(void* pObj);
extern "C" void fn_8022DF20(void* pObj);
extern "C" void fn_8021BE50(void* pObj, void* pArg, s32 arg);
extern "C" void fn_80241D88(void* pObj, f32* pVec, s32 index, u32 value);
extern "C" void* lbl_804BF770;
extern "C" const f32 lbl_804C2AB0;
extern "C" u8 lbl_8038B670[];
extern "C" u8 lbl_8038B698[];
extern "C" void fn_802233D8(void* pObj, s32 count, Vec* pPos, Vec* pVec);
extern "C" void fn_80222B04(void* pObj);
extern "C" s32 fn_80223F7C(void* pObj, nw4r::math::VEC3* pVec, f32 a, f32 b,
                          f32 c);
extern "C" void fn_801BE348(void* pObj);
extern "C" void (Unk803C4570::*lbl_803C4528[])();
extern "C" int fn_8022F7C8(Unk8022F1EC* pObj, const Vec* pValue, f32 arg);


/**
 * @brief Object operated on by this unit
 */
struct Unk8022F1EC {
    u8 pad_00[0x4];
    s32 field_04;  // at 0x4
    s32 field_08;  // at 0x8
    s32 field_0C;  // at 0xC
    f32 field_10;  // at 0x10
    f32 field_14;  // at 0x14
    f32 field_18;  // at 0x18
    u8 pad_1C[0x4];
    f32 field_20;  // at 0x20
    s32 field_24;  // at 0x24
    f32 field_28;  // at 0x28
    TRPSndObject<4>* field_2C; // at 0x2C
    void* field_30; // at 0x30
    void* field_34; // at 0x34
    void* field_38; // at 0x38
    s32 field_3C;   // at 0x3C
    s32 field_40;   // at 0x40
    s32 field_44;   // at 0x44
    s32 field_48;   // at 0x48
    s32 field_4C;   // at 0x4C
    f32 field_50;   // at 0x50
    s32 field_54;   // at 0x54
};

/**
 * @brief Second object operated on by fn_80230904, as seen by this unit
 */
struct Unk80230904Arg {
    u8 pad_00[0x8];              // at 0x0
    nw4r::math::VEC3 mVec08;     // at 0x8
    u8 pad_14[0x1B4 - 0x14];     // at 0x14
    TRPSndObject<4>* mpSound;    // at 0x1B4
    u8 pad_1B8[0x1C4 - 0x1B8];   // at 0x1B8
    s32 field_1C4;               // at 0x1C4
    u8 pad_1C8[0x14];            // at 0x1C8
    void* field_1DC;             // at 0x1DC
    u8 pad_1E0[0x4];             // at 0x1E0
    u32 field_1E4;               // at 0x1E4
    u32 field_1E8;               // at 0x1E8
};

/**
 * @brief Tests whether a value is below a threshold
 */
extern "C" bool fn_8022F7A4(void*, const nw4r::math::VEC3* pValue)
    DECOMP_DONT_INLINE {
    f32 value = pValue->z;

    return !(value >= -117.0f);
}

/**
 * @brief Counts down and resets the object when it reaches zero
 */
extern "C" void fn_8022FAC8(Unk8022F1EC* pObj) {
    if (--pObj->field_24 <= 0) {
        fn_8022FAE8(pObj, 2);
    }
}

/**
 * @brief Switches the object to another state
 *
 * @param pObjArg Object
 * @param state New state
 */
extern "C" void fn_8022FAE8(void* pObjArg, int state) {
    Unk8022F1EC* pObj = (Unk8022F1EC*)pObjArg;

    pObj->field_0C = state;

    u8* pChain;

    switch (state) {
    case 1:
        pObj->field_24 = 300;
        break;
    case 2:
        pObj->field_24 = 60;

        pChain = (u8*)pObj + 0x4;

        for (int i = 1; i >= 0; i--) {
            u8* p = *(u8**)(pChain + 0x34);
            p = *(u8**)(p + 0x4);
            p = *(u8**)(p + 0x2C);
            ((RPGrpModelAnm*)p)->Start(RPGrpModelAnm::Anm_Chr, 0, 0.0f);
            pChain -= 4;
        }
        break;
    case 3:
        pChain = (u8*)pObj + 0x4;

        for (int i = 1; i >= 0; i--) {
            u8* p = *(u8**)(pChain + 0x34);
            p = *(u8**)(p + 0x4);
            p = *(u8**)(p + 0x2C);
            ((RPGrpModelAnm*)p)->Cancel(RPGrpModelAnm::Anm_Chr, 0);
            pChain -= 4;
        }
        break;
    }
}

/**
 * @brief Empty function
 */
extern "C" void fn_8022FAE4(void) {}

/**
 * @brief Interpolates a field towards a target and updates the object
 */
extern "C" void fn_802300E8(Unk8022F1EC* pObj) DECOMP_DONT_INLINE {
    f32 target = lbl_804C2A60;
    f32 value = pObj->field_14;

    pObj->field_18 = 0.5f * (target - value) + value;
    fn_8022FAE8(pObj, 4);
}

/**
 * @brief Empty function
 */
extern "C" void* fn_80230698(void* pEntry) DECOMP_DONT_INLINE {
    return pEntry;
}

// TODO(fork): 99.29% registers: the two flag-counter blocks test the same bit and
// reach the same targets, but retail branches to the 5-count arm first
/**
 * @brief Handles a training command on the object
 */
extern "C" void fn_80230904(Unk8022F1EC* pObj, Unk80230904Arg* pArg, s32 index) {
    if (pObj->field_04 == 3) {
        return;
    }
    if (pArg->field_1C4 == 4) {
        return;
    }

    switch (index) {
    case 0:
        if (fn_8021C480(pArg->field_1DC) != 0) {
            fn_80216C9C(pObj, pArg, 6);
            pObj->field_50 += 0.008f;
            fn_80216B98(pObj, pArg, 0, 0xA0);
        }
        break;
    case 1:
        if (fn_8021C480(pArg->field_1DC) != 0) {
            fn_80216C9C(pObj, pArg, 6);
            pObj->field_50 += 0.008f;
        }
        break;
    case 2:
        if (fn_8021C480(pArg->field_1DC) != 0 || pObj->field_04 != 2) {
            break;
        }
        fn_80216B98(pObj, pArg, 2, 0xA0);
        {
            u32 flag = *(u32*)&pObj->field_18 & 2;
            pObj->field_44--;
            s32 count = ++pObj->field_54;
            if ((flag && count >= 5) || count >= 10) {
                s32 tmp = *(s32*)&pObj->field_18;
                pObj->field_54 = 0;
                *(s32*)&pObj->field_18 = *(s32*)&pObj->field_20;
                *(s32*)&pObj->field_20 = tmp;
                fn_80216D5C(pObj);
                fn_8022EF18(*(void**)((u8*)*(void**)((u8*)lbl_804BF768 + 0x18) + 0x1F8));
            }
        }
        fn_8021BE50(*(void**)((u8*)*(void**)((u8*)lbl_804BF768 + 0x18) + 0x4), pArg, 1);
        fn_80216C9C(pObj, pArg, 6);
        break;
    case 5:
        (*(s32*)&pObj->field_38)++;
        if (*(s32*)&pObj->field_38 > 999) {
            *(s32*)&pObj->field_38 = 999;
        }
        pArg->field_1C4 = 4;
        const char* pName = (const char*)lbl_8038B670;
        RPSndAudioMgr::instance()->startSystemSe(pName);
        if (*(void**)((u8*)lbl_804BF770 + 0x1C) == NULL) {
            break;
        }
        pObj->field_48++;
        if (pObj->field_48 > pObj->field_4C) {
            pObj->field_4C = pObj->field_48;
        }
        pObj->field_50 += 0.02f;
        if (pObj->field_04 != 3 && pObj->field_3C + *(s32*)&pObj->field_38 >= 50) {
            f32 ratio = (f32)pObj->field_4C / 50.0f;
            f32 sqrtTerm = (ratio <= 0.0f) ? 0.0f
                                                   : ratio * nw4r::math::FrSqrt(ratio);
            f32 ratio2 = (f32)(50 - pObj->field_3C) / 50.0f;
            if (ratio2 < 0.0f) {
                ratio2 = 0.0f;
            }
            pObj->field_04 = 3;
            pObj->field_50 *= ratio2 * sqrtTerm;
        }
        break;
    case 6:
        pArg->field_1C4 = 4;
        RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x26);
        RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x3D);
        if (*(void**)((u8*)lbl_804BF770 + 0x1C) != NULL) {
            pObj->field_48 = 0;
            pObj->field_3C++;
            if (pObj->field_04 != 3 &&
                pObj->field_3C + *(s32*)&pObj->field_38 >= 50) {
                f32 ratio = (f32)pObj->field_4C / 50.0f;
                f32 sqrtTerm = (ratio <= 0.0f) ? 0.0f
                                               : ratio * nw4r::math::FrSqrt(ratio);
                f32 ratio2 = (f32)(50 - pObj->field_3C) / 50.0f;
                if (ratio2 < 0.0f) {
                    ratio2 = 0.0f;
                }
                pObj->field_04 = 3;
                pObj->field_50 *= ratio2 * sqrtTerm;
            } else {
                fn_8022DF20(*(void**)((u8*)*(void**)((u8*)lbl_804BF768 + 0x18) + 0x1DC));
            }
        } else {
            pObj->field_04 = 3;
        }
        break;
    case 7:
        if (*(void**)((u8*)lbl_804BF770 + 0x1C) != NULL) {
            if (--pObj->field_40 <= 0) {
                pObj->field_40 = 0;
                u8* pObj2 = *(u8**)((u8*)*(void**)((u8*)lbl_804BF768 + 0x18) + 0x8);
                *(u32*)(pObj2 + 0xC0) &= ~1;
            }
        }
        break;
    case 8:
        {
            u32 flag = *(u32*)&pObj->field_18 & 2;
            pObj->field_44--;
            s32 count = ++pObj->field_54;
            if ((flag && count >= 5) || count >= 10) {
                s32 tmp = *(s32*)&pObj->field_18;
                pObj->field_54 = 0;
                *(s32*)&pObj->field_18 = *(s32*)&pObj->field_20;
                *(s32*)&pObj->field_20 = tmp;
                fn_80216D5C(pObj);
                fn_8022EF18(*(void**)((u8*)*(void**)((u8*)lbl_804BF768 + 0x18) + 0x1F8));
            }
        }
        break;
    default:
        break;
    }
}

/**
 * @brief Initializes the object state
 */
extern "C" void fn_80230E8C(Unk8022F1EC* pObj) {
    pObj->field_08 = 1;
    pObj->field_04 = 2;
    *(s32*)&pObj->field_10 = 0;
}

/**
 * @brief Empty function
 */
extern "C" void fn_80230E88(void) {}

/**
 * @brief Empty function
 */
extern "C" void fn_80230EA8(void) {}

/**
 * @brief Sets the object's mode
 */
extern "C" void fn_80230F74(Unk8022F1EC* pObj) DECOMP_DONT_INLINE {
    pObj->field_4C = 5;
}

struct Unk8022F1ECMode {
    u8 pad_00[0x1C];
    void* mpUnk1C; // at 0x1C
};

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
 * @brief Empty function
 */
extern "C" void fn_80231484(void) {}

/**
 * @brief Initializes the object state
 */
extern "C" void fn_80231488(Unk8022F1EC* pObj) {
    pObj->field_08 = 1;
    pObj->field_04 = 2;
    *(s32*)&pObj->field_10 = 0;
}

struct Unk802314A4Actor {
    char unk00[0x8];
    f32 mUnk08; // at 0x8
    char unk0C[0x10 - 0xC];
    f32 mUnk10; // at 0x10
    char unk14[0x1B8 - 0x14];
    f32 mVelX;  // at 0x1B8
    f32 mVelY;  // at 0x1BC
    f32 mVelZ;  // at 0x1C0
    s32 mState; // at 0x1C4
    char unk1C8[0x1CC - 0x1C8];
    s32 mUnk1CC; // at 0x1CC
};

static Unk802314A4Actor* NextActor802314A4(Unk8022A750Obj* pObj) {
    Unk8022A750Node* pNode;
    Unk8022A750List* pList = pObj->mpUnk8->mpList;
    pNode = pList->mpNext;
    if (pNode == NULL) {
        return NULL;
    }

    pList->mpPrev = pNode;
    pList->mpNext = pNode->mpNext;
    return (Unk802314A4Actor*)*pNode->ppUnk0;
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
        void* pUnk = pCtx->mpUnk28->mpUnk28;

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
             (pActor2->mUnk10 >= lbl_804C2AB0 &&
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

// Extern Functions
extern "C" void fn_80216EA8(void* pObj);
extern "C" void fn_801BE340(void* pObj);

// Extern Data
extern "C" u8 lbl_803C45E0[];
extern "C" u8 lbl_803C4638[];
extern "C" u8 lbl_803C4570[];

/**
 * @brief Node of a list
 */
struct TListNode80230654 {
    u32* mpValue;                  // at 0x0
    TListNode80230654* mpNext;     // at 0x4
    TListNode80230654* mpPrev;     // at 0x8
};

/**
 * @brief Constructs one node
 */
extern "C" TListNode80230654* fn_80230654(TListNode80230654* pNode) {
    pNode->mpValue = new u32;
    pNode->mpNext = NULL;
    pNode->mpPrev = NULL;

    return pNode;
}

/**
 * @brief Destructor
 */
Unk803C4564::~Unk803C4564() {}

/**
 * @brief Destructor
 */
Unk803C45E0::~Unk803C45E0() {}

/**
 * @brief Destructor
 */
Unk803C4638::~Unk803C4638() {}

/**
 * @brief Destructor
 */
Unk803C4570::~Unk803C4570() {}

/**
 * @brief Constructs the object and installs its vtable
 */
extern "C" void* fn_80230EDC(void* pObj) {
    fn_80216EA8(pObj);
    *(u32*)pObj = (u32)lbl_803C45E0;

    return pObj;
}

/**
 * @brief Constructs the object and installs its vtable
 */
extern "C" void* fn_8023180C(void* pObj) {
    fn_80216EA8(pObj);
    *(u32*)pObj = (u32)lbl_803C4638;

    return pObj;
}

/**
 * @brief List of nodes, as seen by this unit
 */
struct TListNodeList80230574 {
    TListNode80230654* mpNodeArray; // at 0x0
    TListNode80230654* mpLastNode;  // at 0x4
    TListNode80230654 mHead;        // at 0x8
    u32* mpValue;                  // at 0x14
    TListNode80230654* mpFreeNode; // at 0x18
    u32 field_0x1C;                 // at 0x1C
    u32 field_0x20;                 // at 0x20
    u32 field_0x24;                 // at 0x24
};

//! Depth object at 0x1C of the sports context, as the ball code reads it
struct Unk8022F318Depth {
    u8 unk00[0xC]; // at 0x0
    f32 mUnk0C;    // at 0xC
};

/**
 * @brief Takes the head entry of the list and frees its node
 */
static inline Unk803C4564Entry* PopListHead(TListNodeList80230574* pList) {
    TListNode80230654* pNode = pList->mHead.mpNext;
    if (pNode == NULL) {
        return NULL;
    }

    Unk803C4564Entry* pEntry = (Unk803C4564Entry*)*pNode->mpValue;
    if (pNode->mpNext != NULL) {
        pNode->mpNext->mpPrev = pNode->mpPrev;
    }
    if (pNode->mpPrev != NULL) {
        pNode->mpPrev->mpNext = pNode->mpNext;
    }
    if (pNode == (TListNode80230654*)pList->field_0x24) {
        pList->field_0x24 = (u32)pNode->mpNext;
    }
    pNode->mpNext = pList->mpFreeNode;
    pList->mpFreeNode = pNode;
    return pEntry;
}

/**
 * @brief Takes the entry the cursor points at and frees its node
 */
static inline Unk803C4564Entry* RemoveCurrentEntry(
    TListNodeList80230574* pList) {
    TListNode80230654* pNode = (TListNode80230654*)pList->field_0x20;
    if (pNode == NULL) {
        return NULL;
    }

    Unk803C4564Entry* pEntry = (Unk803C4564Entry*)*pNode->mpValue;
    if (pNode->mpNext != NULL) {
        pNode->mpNext->mpPrev = pNode->mpPrev;
    }
    if (pNode->mpPrev != NULL) {
        pNode->mpPrev->mpNext = pNode->mpNext;
    }
    if (pNode == (TListNode80230654*)pList->field_0x24) {
        pList->field_0x24 =
            (u32)((TListNode80230654*)pList->field_0x24)->mpNext;
    }
    pNode->mpNext = pList->mpFreeNode;
    pList->mpFreeNode = pNode;
    return pEntry;
}

/**
 * @brief Appends an entry at the head of the list
 */
static inline void PushListEntry(TListNodeList80230574* pList,
                                 Unk803C4564Entry* pEntry) {
    TListNode80230654* pNode = pList->mpFreeNode;
    if (pNode != NULL) {
        pList->mpFreeNode = pNode->mpNext;
    }
    if (pNode != NULL) {
        *pNode->mpValue = (u32)pEntry;
        pNode->mpNext = pList->mHead.mpNext;
        pNode->mpPrev = &pList->mHead;
        if (pList->mHead.mpNext != NULL) {
            pList->mHead.mpNext->mpPrev = pNode;
        }
        pList->mHead.mpNext = pNode;
    }
}

/**
 * @brief Constructs a list of nodes
 *
 * @param pList List
 * @param numNodes Number of nodes to allocate
 */
extern "C" TListNodeList80230574* fn_80230574(TListNodeList80230574* pList, s32 numNodes) {
    pList->mHead.mpValue = new u32;
    pList->mHead.mpNext = NULL;
    pList->mHead.mpPrev = NULL;
    pList->mpValue = new u32;
    pList->mpFreeNode = NULL;
    pList->field_0x1C = 0;

    TListNode80230654* pNodeArray = (TListNode80230654*)__construct_new_array(
        ::operator new[](numNodes * sizeof(TListNode80230654) + 0x10),
        (void*)fn_80230654, NULL, sizeof(TListNode80230654), numNodes);

    pList->mpNodeArray = pNodeArray;
    pList->mHead.mpNext = NULL;
    pList->mHead.mpPrev = NULL;
    pList->mpLastNode = pNodeArray + numNodes - 1;
    pList->field_0x1C = 0;
    pList->mpFreeNode = pNodeArray;

    TListNode80230654* pNode = pNodeArray;
    do {
        pNode->mpNext = pNode + 1;
        pNode++;
    } while (pNode < pList->mpLastNode);

    pNode->mpNext = NULL;
    pList->field_0x20 = 0;
    pList->field_0x24 = 0;

    return pList;
}

/**
 * @brief Initializes the object state
 */
extern "C" void fn_80230EAC(Unk8022F1EC* pObj) {
    pObj->field_38 = 0;
    pObj->field_40 = 50;
    pObj->field_44 = 50;
    pObj->field_3C = 0;
    pObj->field_48 = 0;
    pObj->field_4C = 0;
    pObj->field_50 = 0.0f;
    pObj->field_54 = 0;
}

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

/**
 * @brief Releases the two models of the object
 */
extern "C" void fn_8022FBC8(Unk8022F1EC* pObj) {
    fn_801BE340(pObj->field_34);
    fn_801BE340(pObj->field_38);
}

/**
 * @brief Clamps a moving field between two limits
 */
extern "C" void fn_8022F9E4(Unk8022F1EC* pObj) {
    f32 value = pObj->field_10 + pObj->field_20;
    f32 delta = 0.5f * pObj->field_14;
    f32 limit = 60.0f - delta;

    pObj->field_10 = value;

    if (value > limit) {
        pObj->field_10 = limit;
        fn_8022FAE8(pObj, 1);
    } else {
        limit = (-60.0f) + delta;

        if (value < limit) {
            pObj->field_10 = limit;
            fn_8022FAE8(pObj, 1);
        }
    }
}

/**
 * @brief Turns the depth of field of the scene off
 */
extern "C" void fn_802318A4(void) {
    RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathDOF()->Off();
}

/**
 * @brief Turns the depth of field of the scene on
 */
extern "C" void fn_802318E0(void) {
    RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathDOF()->On();
}

/**
 * @brief Sets a field from the first player's record flag
 */
extern "C" void fn_8022F2B8(Unk8022F1EC* pObj) {
    fn_8022FAE8(pObj, 3);

    Unk80244BF768* pContext = (Unk80244BF768*)lbl_804BF768;
    Unk8024846C* pRecord = (Unk8024846C*)pContext->mppPlayer[1]->mpRecord;

    if (pRecord->field_0x14 != 0) {
        pObj->field_20 = -0.2f;
    } else {
        pObj->field_20 = 0.2f;
    }
}

/**
 * @brief Finds the point where a segment enters a sphere
 *
 * @param pA Segment start
 * @param pB Segment end
 * @param radius Sphere radius
 * @param pOut Closest point
 * @param pOutDist Distance to the sphere
 *
 * @return Whether the segment touches the sphere
 */
extern "C" int fn_8022F64C(void*, const nw4r::math::VEC3* pA,
                          const nw4r::math::VEC3* pB, f32 radius,
                          nw4r::math::VEC3* pOut, f32* pOutDist) {
    nw4r::math::VEC3 delta;

    delta.x = pB->x - pA->x;
    delta.y = pB->y - pA->y;
    delta.z = pB->z - pA->z;

    if (delta.y >= 12.5f + radius) {
        return 0;
    }

    f32 distSq = delta.x * delta.x + delta.z * delta.z;
    f32 dist;

    if (distSq <= 0.0f) {
        dist = 0.0f;
    } else {
        dist = distSq * nw4r::math::FrSqrt(distSq);
    }

    if (dist >= 1.0f + radius) {
        return 0;
    }

    pOut->x = delta.x;
    pOut->y = 0.0f;
    pOut->z = delta.z;

    if (fn_801BE1A8(pOut, pOut) == 0) {
        pOut->x = lbl_804A4794.x;
        pOut->y = lbl_804A4794.y;
        pOut->z = lbl_804A4794.z;
    }

    *pOutDist = (1.0f + radius) - dist;

    return 1;
}

/**
 * @brief Advances a field and clamps it between two limits
 */
extern "C" void fn_8022F958(Unk8022F1EC* pObj) {
    pObj->field_14 += 0.5f;

    if (pObj->field_14 > pObj->field_18) {
        pObj->field_14 = pObj->field_18;
        fn_8022FAE8(pObj, 3);
    }

    f32 delta = 0.5f * pObj->field_14;
    f32 limit = 60.0f - delta;

    if (pObj->field_10 > limit) {
        pObj->field_10 = limit;
    } else {
        limit = (-60.0f) + delta;

        if (pObj->field_10 < limit) {
            pObj->field_10 = limit;
        }
    }
}

/**
 * @brief Updates a field and the object state each step
 */
extern "C" void fn_8022FA3C(Unk8022F1EC* pObj) {
    pObj->field_14 -= 0.1f;

    if (pObj->field_14 < 10.0f) {
        pObj->field_14 = 10.0f;
    }

    if (pObj->field_20 >= 0.0f) {
        pObj->field_10 = 60.0f - 0.5f * pObj->field_14;
    } else {
        pObj->field_10 = (-60.0f) + 0.5f * pObj->field_14;
    }

    if (--pObj->field_24 <= 0) {
        pObj->field_20 *= -1.0f;
        fn_8022FAE8(pObj, 3);
    }
}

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
 * @brief Object with the two node lists, as seen by fn_80230478
 */
struct Unk80230478 {
    u8 pad_00[0x4];
    void** mpObject;                      // at 0x4
    s32 mNumValues;                       // at 0x8
    TListNodeList80230574* mpNodeList[2]; // at 0xC
};


/**
 * @brief Reinterprets a float as its bit pattern
 */
static u32 FloatBits(f32 value) {
    return *(u32*)&value;
}

/**
 * @brief Fills the 12-entry table of float bit patterns at lbl_804A60C0
 */
// TODO(fork): 63.80% layout/types: the table is built through the stack in the original; the stores are right but the order differs
extern "C" void fn_8022F1EC(void) {
    u32* pTable = lbl_804A60C0;

    pTable[0] = FloatBits(0.0f);
    pTable[1] = FloatBits(0.0f);
    pTable[2] = FloatBits(125.0f);
    pTable[3] = FloatBits(0.0f);
    pTable[4] = FloatBits(0.0f);
    pTable[5] = FloatBits(50.0f);
    pTable[6] = FloatBits(-12.0f);
    pTable[7] = FloatBits(0.0f);
    pTable[8] = FloatBits(122.0f);
    pTable[9] = FloatBits(-10.0f);
    pTable[10] = FloatBits(0.0f);
    pTable[11] = FloatBits(25.0f);
}



/**
 * @brief Color of four bytes
 */
struct Color4 {
    u8 r; // at 0x0
    u8 g; // at 0x1
    u8 b; // at 0x2
    u8 a; // at 0x3
};



/**
 * @brief Tests a position against the object bounds
 */
extern "C" int fn_8022F7C8(Unk8022F1EC* pObj, const Vec* pValue, f32 arg) {
    Vec v;
    v.x = pValue->x - pObj->field_10;
    v.y = pValue->y;
    v.z = pValue->z - (-117.0f);

    int result;

    if (v.z >= 0.0f) {
        result = 0;
    } else if (v.z <= (-1.0f) - arg - 1.0f) {
        result = 2;
    } else {
        f32 limit = 0.5f * pObj->field_14 - 1.0f;

        if (v.x >= limit) {
            result = 0;
        } else if (v.x <= -limit) {
            result = 0;
        } else {
            result = !(v.y >= 25.0f + arg);
        }
    }

    return result;
}

/**
 * @brief Handles a ball contact with the racket markers and spawns the hit effect
 *
 * @param pObj Marker object
 * @param pArg Ball object
 * @param count Hit test count; the function does nothing when zero
 */
// TODO(fork): 97.55% registers: the inlined list pop and push use different
// scratch registers than retail and keep one redundant null test; every
// operation and referent matches.
extern "C" void fn_8022F318(Unk8022F1EC* pObj, Unk80230904Arg* pArg,
                            s32 count) {
    if (count == 0) {
        return;
    }

    Unk80244BF768* pCtx = (Unk80244BF768*)lbl_804BF768;
    u8* pChild = *(u8**)((u8*)pCtx->mpMgr + 0x184);
    f32 radius = ((Unk8022F318Depth*)pCtx->mpUnk1C)->mUnk0C;

    nw4r::math::VEC3 vec;
    nw4r::math::VEC3 pos;
    f32 dist;

    nw4r::math::VEC3* pBallPos = &pArg->mVec08;

    pos.y = 12.5f;
    pos.z = -117.0f;
    pos.x = pObj->field_10 + 0.5f * pObj->field_14;
    int hit = fn_8022F64C(pObj, &pos, pBallPos, radius, &vec, &dist);
    pos.x = pObj->field_10 - 0.5f * pObj->field_14;
    hit |= fn_8022F64C(pObj, &pos, pBallPos, radius, &vec, &dist);

    if (hit == 0) {
        goto check;
    }

    if (fn_80223F7C(pArg, &vec, dist, 0.0f, 1.0f) != 0) {
        if (pArg->field_1C4 != 4) {
            pArg->mpSound->startSound((u32)0x20, (u32)0);
            fn_80230F74((Unk8022F1EC*)pChild);
        }
        pArg->field_1E4 |= 0x20;
        pArg->field_1E8 |= 0x20;
    }

check:
    if (pArg->field_1C4 == 4) {
        return;
    }
    if ((pArg->field_1E8 & 0x80) != 0) {
        return;
    }

    s32 result = fn_8022F7C8(pObj, (const Vec*)pBallPos, radius);
    if (result == 1) {
        pArg->field_1E4 |= 0x80;
        pArg->field_1E8 |= 0x80;
        pObj->field_28 = 1.0f;
        fn_80216C9C(pChild, pArg, 0xB);

        nw4r::math::VEC3 effectPos = pArg->mVec08;
        effectPos.z = -116.0f;

        RPSysEffect effect((const char*)lbl_8038B630, 0, 0);
        effect.create();
        effect.setPos(effectPos);
        effect.update();

        effectPos.x -= pObj->field_10;

        Unk803C4564Entry* pEntry =
            PopListHead(((Unk80230478*)pObj->field_30)->mpNodeList[1]);
        if (pEntry != NULL) {
            PushListEntry(((Unk80230478*)pObj->field_30)->mpNodeList[0],
                          pEntry);
        }
        if (pEntry != NULL) {
            pEntry->mpEffect->create();
            pEntry->mPos.x = effectPos.x;
            pEntry->mPos.y = effectPos.y;
            pEntry->mPos.z = effectPos.z;
            pEntry->mLife = 1.0f;
        }
    } else if (result == 2) {
        fn_80216C9C(pChild, pArg, 0xC);
    }
}

static inline Unk803C4564Entry* NextListEntry(
    TListNodeList80230574* pList) {
    TListNode80230654* pNode = (TListNode80230654*)pList->field_0x24;
    if (pNode == NULL) {
        return NULL;
    }
    pList->field_0x20 = (u32)pNode;
    pList->field_0x24 = (u32)pNode->mpNext;
    return (Unk803C4564Entry*)*pNode->mpValue;
}

/**
 * @brief Updates the marker geometry, its sound position and the active marks
 */
// TODO(fork): 96.32% scheduling: the colour lerp FPR order, the matrix copy
// load/store grouping and the kill-block scratch registers differ; the logic
// and every call match.
extern "C" void fn_8022FC00(Unk8022F1EC* pObj) {
    pObj->field_28 -= 0.05f;
    if (pObj->field_28 < 0.0f) {
        pObj->field_28 = 0.0f;
    }

    f32 inv = 1.0f - pObj->field_28;
    f32 t = pObj->field_28;
    u8* pFrom = (u8*)&lbl_804C2A08;
    u8* pTo = (u8*)&lbl_804C2A0C;
    u8 r = (u8)(inv * (f32)pFrom[0] + t * (f32)pTo[0]);
    u8 g = (u8)(inv * (f32)pFrom[1] + t * (f32)pTo[1]);
    u8 b = (u8)(inv * (f32)pFrom[2] + t * (f32)pTo[2]);
    u8 a = (u8)(inv * (f32)pFrom[3] + t * (f32)pTo[3]);
    u8* pColor = (u8*)pObj + 0x1C;
    pColor[1] = g;
    pColor[0] = r;
    pColor[2] = b;
    pColor[3] = a;

    Unk803C4570* pThis = (Unk803C4570*)pObj;
    (pThis->*lbl_803C4528[pObj->field_0C])();

    Unk803C17E8* pModel = (Unk803C17E8*)pObj->field_34;
    pModel->mPos.x = pObj->field_10 + 0.5f * pObj->field_14;
    pModel->mPos.y = 0.0f;
    pModel->mPos.z = -117.0f;
    pModel = (Unk803C17E8*)pObj->field_34;
    pModel->mRot = lbl_804A47AC;
    pModel->mRot.m[2][2] = -1.0f;
    pModel->mRot.m[0][0] = -1.0f;

    pModel = (Unk803C17E8*)pObj->field_38;
    pModel->mPos.x = pObj->field_10 - 0.5f * pObj->field_14;
    pModel->mPos.y = 0.0f;
    pModel->mPos.z = -117.0f;
    pModel = (Unk803C17E8*)pObj->field_38;
    pModel->mRot = lbl_804A47AC;

    fn_801BE348(pObj->field_34);
    fn_801BE348(pObj->field_38);

    nw4r::math::VEC3 soundPos;
    soundPos.x = pObj->field_10;
    soundPos.y = 12.5f;
    soundPos.z = -117.0f;
    pObj->field_2C->set3DPosition(soundPos);

    TListNodeList80230574* pList =
        ((Unk80230478*)pObj->field_30)->mpNodeList[0];
    pList->field_0x20 = 0;
    pList->field_0x24 = (u32)pList->mHead.mpNext;

    Unk803C4564Entry* pEntry;
    while ((pEntry = NextListEntry(
                ((Unk80230478*)pObj->field_30)->mpNodeList[0])) != NULL) {

        nw4r::math::VEC3 pos = pEntry->mPos;

        pEntry->mLife += -0.01f;

        if (pEntry->mLife <= 0.0f ||
            pos.x > 0.5f * pObj->field_14 ||
            pos.x < -pObj->field_14 * 0.5f) {
            pEntry->mLife = 0.0f;
            pEntry->mpEffect->forceKill();

            Unk80230478* pObject = (Unk80230478*)pObj->field_30;
            TListNodeList80230574* pRemoveList = pObject->mpNodeList[0];
            TListNode80230654* pNode =
                (TListNode80230654*)pRemoveList->field_0x20;
            Unk803C4564Entry* pRemoved;
            if (pNode == NULL) {
                pRemoved = NULL;
            } else {
                pRemoved = (Unk803C4564Entry*)*pNode->mpValue;
                if (pNode->mpNext != NULL) {
                    pNode->mpNext->mpPrev = pNode->mpPrev;
                }
                if (pNode->mpPrev != NULL) {
                    pNode->mpPrev->mpNext = pNode->mpNext;
                }
                if ((TListNode80230654*)pRemoveList->field_0x20 ==
                    (TListNode80230654*)pRemoveList->field_0x24) {
                    pRemoveList->field_0x24 =
                        (u32)((TListNode80230654*)pRemoveList->field_0x24)
                            ->mpNext;
                }
                pNode->mpNext = pRemoveList->mpFreeNode;
                pRemoveList->mpFreeNode = pNode;
            }
            if (pRemoved != NULL) {
                PushListEntry(pObject->mpNodeList[1], pRemoved);
            }
        } else {
            pos.x += pObj->field_10;
            pEntry->mpEffect->setPos(pos);
            pEntry->mpEffect->setColor(0xFF, 0xFF, 0xFF,
                                       (u8)(255.0f * pEntry->mLife));
            pEntry->mpEffect->update();
        }
    }
}

/**
 * @brief Draws the object marker
 */
extern "C" void fn_8022F890(Unk8022F1EC* pObj) {
    nw4r::math::MTX34 mtx1;
    nw4r::math::MTX34 mtx0;
    nw4r::math::VEC3 v0;
    nw4r::math::VEC3 v1;
    GXColor color;

    v0.x = pObj->field_10;
    v0.y = 12.5f;
    v0.z = -117.0f;
    v1.x = pObj->field_14;
    v1.y = 25.0f;
    v1.z = 2.0f;

    fn_801BE004(&mtx1, v0, lbl_804A47AC, v1);
    EGG::DrawGX::BeginDrawCube();
    EGG::DrawGX::SetZMode(EGG::DrawGX::ZMODE_XLU);

    u8* pColor = (u8*)pObj + 0x1C;
    color.r = pColor[0];
    color.g = pColor[1];
    color.b = pColor[2];
    color.a = pColor[3];

    PSMTXConcat(s_cameraMtx__Q23EGG6DrawGX, mtx1, mtx0);
    EGG::DrawGX::DrawDL(EGG::DrawGX::DL_CUBE, mtx0, color);
}

// TODO(fork): 96.31% scheduling: f0 is loaded before the colour bytes and the call zero before them (retail after)
/**
 * @brief Initializes the object and refills its queue
 */
extern "C" void fn_80230108(Unk8022F1EC* pObj) {
    u8 r = ((u8*)&lbl_804C2A08)[0];
    u8 g = ((u8*)&lbl_804C2A08)[1];
    u8 b = ((u8*)&lbl_804C2A08)[2];
    u8 a = ((u8*)&lbl_804C2A08)[3];
    pObj->field_10 = 0.0f;
    pObj->field_14 = lbl_804C2A60;
    *(Color4*)((u8*)pObj + 0x1C) = (Color4){r, g, b, a};
    pObj->field_20 = 0.2f;
    pObj->field_24 = 0;
    pObj->field_28 = 0.0f;
    fn_8022FAE8(pObj, 0);

    Unk80230478* pObject = (Unk80230478*)pObj->field_30;

    {
        TListNodeList80230574* pList = pObject->mpNodeList[0];

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->field_0x1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        TListNode80230654* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->field_0x20 = 0;
        pList->field_0x24 = 0;
    }

    {
        TListNodeList80230574* pList = pObject->mpNodeList[1];

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->field_0x1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        TListNode80230654* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->field_0x20 = 0;
        pList->field_0x24 = 0;
    }

    TListNodeList80230574* pList;
    void* pObject2;
    TListNode80230654* pFreeNode;
    s32 offset;
    s32 i = pObject->mNumValues - 1;

    offset = i * 4;
    do {
        pList = pObject->mpNodeList[1];
        pFreeNode = pList->mpFreeNode;
        pObject2 = *(void**)((u8*)pObject->mpObject + offset);

        if (pFreeNode != NULL) {
            pList->mpFreeNode = pFreeNode->mpNext;
        }

        if (pFreeNode != NULL) {
            *pFreeNode->mpValue = (u32)pObject2;
            pFreeNode->mpNext = pList->mHead.mpNext;
            pFreeNode->mpPrev = &pList->mHead;

            if (pList->mHead.mpNext != NULL) {
                pList->mHead.mpNext->mpPrev = pFreeNode;
            }

            pList->mHead.mpNext = pFreeNode;
        }

        i--;
        offset -= 4;
    } while (i >= 0);
}

/**
 * @brief Initializes the queues of the object
 */
extern "C" void fn_80230478(Unk80230478* pObject) {

    {
        TListNodeList80230574* pList = pObject->mpNodeList[0];

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->field_0x1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        TListNode80230654* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->field_0x20 = 0;
        pList->field_0x24 = 0;
    }

    {
        TListNodeList80230574* pList = pObject->mpNodeList[1];

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->field_0x1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        TListNode80230654* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->field_0x20 = 0;
        pList->field_0x24 = 0;
    }

    TListNodeList80230574* pList;
    void* pObject2;
    TListNode80230654* pFreeNode;
    s32 offset;
    s32 i = pObject->mNumValues - 1;

    offset = i * 4;
    do {
        pList = pObject->mpNodeList[1];
        pFreeNode = pList->mpFreeNode;
        pObject2 = *(void**)((u8*)pObject->mpObject + offset);

        if (pFreeNode != NULL) {
            pList->mpFreeNode = pFreeNode->mpNext;
        }

        if (pFreeNode != NULL) {
            *pFreeNode->mpValue = (u32)pObject2;
            pFreeNode->mpNext = pList->mHead.mpNext;
            pFreeNode->mpPrev = &pList->mHead;

            if (pList->mHead.mpNext != NULL) {
                pList->mHead.mpNext->mpPrev = pFreeNode;
            }

            pList->mHead.mpNext = pFreeNode;
        }

        i--;
        offset -= 4;
    } while (i >= 0);
}


/**
 * @brief Constructor
 */
inline Unk803C4564::Unk803C4564() {
    s32 i;
    mCount = 0x32;
    mppEffectEntries = new Unk803C4564Entry*[mCount];
    i = mCount - 1;
    do {
        Unk803C4564Entry* pEntry = (Unk803C4564Entry*)::operator new(0x14);
        if (pEntry != NULL) {
            pEntry = (Unk803C4564Entry*)fn_80230698(pEntry);
        }
        mppEffectEntries[i] = pEntry;
    } while (--i >= 0);

    TListNodeList80230574* pList =
        (TListNodeList80230574*)::operator new(0x28);
    if (pList != NULL) {
        pList = fn_80230574(pList, mCount);
    }
    mpNodeList[0] = pList;

    pList = (TListNodeList80230574*)::operator new(0x28);
    if (pList != NULL) {
        pList = fn_80230574(pList, mCount);
    }
    mpNodeList[1] = pList;

    fn_80230478((Unk80230478*)this);
}

//! View of the object that owns the effect table and the two models
struct Unk80230280Obj {
    char unk00[0x30];              // at 0x0
    Unk803C4564* mpTable;          // at 0x30
    Unk803C17E8* mpModels[2];      // at 0x34
};

//! Vtable view of RPGrpModelAnm at its vptr (0x68)
class Unk80230280Anm {
public:
    u8 pad[0x68];

    virtual ~Unk80230280Anm();
    virtual void VF8();
    virtual void Regist(u32 anm, u16 idx, u16 handle, const char* pName,
                        u32 flags);
};

/**
 * @brief Builds the effect table and loads the two models of the tennis scene
 *
 * @param pObjArg Object
 */
// TODO(fork): 98.77% registers: the constructor, count and entry loops use
// r28/r25/r26/r27 where retail has r27/r25/r26 over r26/r27; every instruction
// otherwise matches.
extern "C" void fn_80230280(Unk8022F1EC* pObjArg) {
    Unk80230280Obj* pObj = (Unk80230280Obj*)pObjArg;
    Unk803C4564Entry* pEntry;
    void* pFile;
    RPGrpHandle handle;
    s32 i;
    s32 j;
    Unk803C4564* pTable = new Unk803C4564();

    pObj->mpTable = pTable;

    i = pTable->mCount - 1;
    do {
        pEntry = pObj->mpTable->mppEffectEntries[i];
        pEntry->mpEffect =
            new RPSysEffect((const char*)(lbl_8038B630 + 0xF), 0, 0);
        pEntry->mPos.x = lbl_804A4770[0];
        pEntry->mPos.y = lbl_804A4770[1];
        pEntry->mPos.z = lbl_804A4770[2];
    } while (--i >= 0);

    pFile = RPUtlGameResourceMgr::instance()->getFile(
        (const char*)(lbl_8038B630 + 0x1D), 0);
    handle = RPGrpModelResManager::GetCurrent()->CreateData(
        RPGrpModelResManager::Type_ResFile, pFile, 0);

    j = 1;
    do {
        Unk803C17E8* pModel = pObj->mpModels[j];
        fn_801BE3CC(pModel, handle, (const char*)(lbl_8038B630 + 0x30), 2, -1,
                    0, 0);
        RPGrpModelAnm* pAnm = pModel->mpModel->GetModelAnm();
        pAnm->CreateBuffer(RPGrpModelAnm::Anm_Chr, 1);
        ((Unk80230280Anm*)pAnm)->Regist(0, 0, handle,
                                        (const char*)(lbl_8038B630 + 0x30), 0);
    } while (--j >= 0);
}

extern "C" void fn_80232A34(void* pObj);

class Unk803C3D38 : public TRPSndObject<4> {
public:
    Unk803C3D38(nw4r::snd::SoundArchivePlayer& rPlayer,
                nw4r::snd::Sound3DManager& rManager)
        : TRPSndObject<4>(rPlayer, rManager), unk84(0), unk88(0), unk8C(0) {}

    virtual u32 addOffset(u32 a, u32 b) { return a + b; } // at 0xD0
    virtual const char* findLabel(const char*, u32) { return NULL; } // at 0xD4
    virtual void updateSlot() {} // at 0xD8

public:
    u32 unk84; // at 0x84
    u32 unk88; // at 0x88
    u32 unk8C; // at 0x8C
};

/**
 * @brief Constructs the scene sound object and its two models
 *
 * @param pObj Object
 * @return Object
 */
extern "C" void* fn_8023069C(Unk803C4570* pObj) {
    fn_80232A34(pObj);
    *(u32*)pObj = (u32)lbl_803C4570;

    pObj->mpSound = new Unk803C3D38(
        RPSndAudioMgr::instance()->getPlayer(),
        RPSndAudioMgr::instance()->getSound3DManager(0));
    pObj->mpModels[0] = new Unk803C17E8();
    pObj->mpModels[1] = new Unk803C17E8();

    return pObj;
}
