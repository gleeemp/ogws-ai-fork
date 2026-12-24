#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBoxGlove.h>
#include <Pack/RPSports/RPBoxScene/RPBoxScene.h>
#include <Pack/RPSports/RPBoxScene/RPBoxStage.h>

#include <egg/core.h>
#include <revolution/MTX.h>
#include <Pack/RPUtility/RPUtlFrameStep.h>

// Extern Functions
extern "C" s32 fn_802F5AB0(Unk80311040Owner* pObj);
extern "C" s32 fn_802CB9CC(void* pObj, s32 index);
extern "C" void fn_802F678C(Unk80311040Owner* pObj);
extern "C" void fn_802DB700(UnkBoxer* pObj);
extern "C" void fn_802DB098(UnkBoxer* pObj);
extern "C" void fn_802DAA84(UnkBoxer* pObj);
extern "C" s32 fn_802D98BC(UnkBoxer* pObj, s32 id);
extern "C" void fn_803037E4(UnkBoxRoot* pRoot);
extern "C" void fn_80303828(UnkBoxRoot* pRoot);
extern "C" void fn_803048BC(void* pObj, UnkBoxer* pOwner);
extern "C" void fn_80306B64(UnkBoxGuard* pObj);
extern "C" void fn_80303DB4(UnkGloveArm* pArm, s32 index, f32 step);
extern "C" void fn_80303214(UnkBoxRoot* pRoot);
extern "C" void fn_802E5BB8(UnkBoxTrail* pTrail);

// Extern Data
extern "C" RPBoxScene* lbl_804BF958;

// The shared float constants the unit references, as the original code did
extern f32 lbl_804C4E10; // 0.0f
extern f32 lbl_804C4E14; // 1.0f
extern f32 lbl_804C4E18; // 2.0f
extern f32 lbl_804C4E40; // -1.0f
extern f32 lbl_804C4E6C; // 0.01f
extern f32 lbl_804C4EA4; // 0.6f
extern f32 lbl_804C4EAC; // 0.2f
extern f32 lbl_804C4EF0; // 0.05f
extern f32 lbl_804C4EFC; // 0.3f

/**
 * @brief One of the training mitts (fabricated view)
 */
struct RPBoxMittView {
    nw4r::math::MTX34 mMtx; // at 0x0
    u8 unk30[0x48 - 0x30];  // at 0x30
};

/**
 * @brief Training mitts held by the boxing scene (fabricated view)
 */
struct RPBoxMittsView {
    RPBoxMittView mMitts[2]; // at 0x0
    u8 unk90[0x1C8 - 0x90];  // at 0x90
    u32 mFlags;              // at 0x1C8
};

/**
 * @brief Mixes two values by a ratio
 */
// fabricated
static inline f32 Lerp(f32 t, f32 from, f32 to) {
    return from * (1.0f - t) + to * t;
}

/**
 * @brief Moves the arms
 */
static inline void CalcArms(UnkBoxer* pObj) {
    for (int i = 0; i < 2; i++) {
        pObj->mpArms[i]->unk14();
    }
}

/**
 * @brief Moves the legs
 */
static inline void CalcLegs(UnkBoxer* pObj) {
    for (int i = 0; i < 2; i++) {
        pObj->mpLegs[i]->unk14();
    }
}

/**
 * @brief Takes over the mitts' matrix
 */
static inline void CalcMtx(UnkBoxer* pObj) {
    RPBoxMittsView* pMitts = static_cast<RPBoxMittsView*>(
        static_cast<RPBoxScene*>(lbl_804BF958)->mp9C->unk434);
    RPBoxMittView* pMitt = &pMitts->mMitts[pObj->mNo];
    fn_803037E4(pObj->mpRoot);
    PSMTXConcat(pMitt->mMtx, pObj->mpRoot->mMtx4, pObj->mMtx);
    PSMTXInverse(pObj->mMtx, pObj->mUnk14C);
}

/**
 * @brief Raises the lean of the root to that of a leg
 */
static inline void Grow(UnkBoxRoot* pRoot, f32 value) {
    pRoot->mUnk1D0 = value > pRoot->mUnk1D0 ? value : pRoot->mUnk1D0;
}

/**
 * @brief Updates one boxer of the boxing scene
 *
 * @param pObj Boxer
 */
extern "C" void fn_802DCA18(UnkBoxer* pObj) {
    if (static_cast<RPBoxScene*>(lbl_804BF958)->mpB0->mState.mState == EUnk802F6CD8State_Shake) {
        return;
    }

    if (pObj->unk3E3 == 1) {
        s8 controller = fn_802F5AB0(pObj->mpUnkB4);
        if (controller != -1) {
            EGG::CoreController* pCtrl =
                EGG::CoreControllerMgr::instance()->getNthController(controller);
            if (pCtrl->getReadLength() > 0) {
                EGG::CoreStatus* pStatus = pCtrl->getCoreStatus(0);
                if (pStatus->down(EGG::cCORE_BUTTON_1)) {
                    if (fn_802CB9CC(
                            static_cast<RPBoxScene*>(lbl_804BF958)->mpAC,
                            (u8)controller)) {
                        pObj->mLook.mFlags |= 0x400;
                    }
                }
            }
        }
    }

    if (pObj->unk3E3 != 0) {
        pObj->unk3E3--;
    }

    {
        RPBoxMittsView* pMitts = static_cast<RPBoxMittsView*>(
            static_cast<RPBoxScene*>(lbl_804BF958)->mp9C->unk434);

        if (pMitts->mFlags & 8) {
            CalcMtx(pObj);
            fn_80303828(pObj->mpRoot);

            pObj->mpTorso->unk14();
            CalcArms(pObj);
            pObj->mpHead->unk14();
            CalcLegs(pObj);
        }
    }

    fn_802F678C(pObj->mpUnkB4);
    fn_802DB700(pObj);
    fn_802DB098(pObj);
    fn_802DAA84(pObj);

    if (pObj->mpArms[0]->mUnk14C > pObj->mpArms[1]->mUnk14C) {
        pObj->mUnk3D4 = 0;
    } else {
        pObj->mUnk3D4 = 1;
    }

    f32 value;
    if (pObj->mpArms[pObj->mUnk3D4]->mState.mState == 3) {
        value = lbl_804C4E18 + (lbl_804C4E14 -
                        Lerp(pObj->mpArms[pObj->mUnk3D4]->mUnk158, lbl_804C4E10,
                             pObj->mpArms[pObj->mUnk3D4]->mUnk3C4));
    } else if (pObj->mpArms[pObj->mUnk3D4]->mUnk3D8 > lbl_804C4E10) {
        f32 t = pObj->mpArms[pObj->mUnk3D4]->mUnk3D8;
        f32 base = pObj->mpArms[pObj->mUnk3D4]->mUnk3C4;
        f32 top = pObj->mpArms[pObj->mUnk3D4]->mUnk3D0;
        value = base + Lerp(t, top - base, lbl_804C4E14);
    } else {
        value = pObj->mpArms[pObj->mUnk3D4]->mUnk158;
    }

    pObj->mUnk3CC = value;
    pObj->mUnk3D0 = pObj->mpArms[pObj->mUnk3D4]->mUnk3D8;
    if (pObj->mUnk3CC == lbl_804C4E10) {
        pObj->mUnk3DC = GetFrameStep() + pObj->mUnk3DC;
    } else {
        pObj->mUnk3DC = lbl_804C4E10;
    }

    if (pObj->mUnk3CC > lbl_804C4E10) {
        if (pObj->mpArms[pObj->mUnk3D4]->mUnk2F4 != 5) {
            pObj->mUnk118 = lbl_804C4E10;
        }
    } else {
        pObj->mUnk118 = Lerp(lbl_804C4EF0 * GetFrameStep(), pObj->mUnk118, lbl_804C4E14);
    }

    if (fn_802D98BC(pObj, 0x11)) {
        s32 mode = pObj->mpArms[pObj->mUnk3D4]->mUnk3E0;
        if (!(mode != 3 && mode != 4)) {
            pObj->mUnk3C4 += lbl_804C4EFC;
        }
    } else if (fn_802D98BC(pObj, 0x12)) {
        pObj->mUnk3C4 -= lbl_804C4EA4;
    } else if (fn_802D98BC(pObj, 0x1B)) {
        pObj->mUnk3C4 -= lbl_804C4EAC;
    } else {
        pObj->mUnk3C4 = Lerp(lbl_804C4E6C * GetFrameStep(), pObj->mUnk3C4, lbl_804C4E10);
    }

    if (pObj->mUnk3C4 < lbl_804C4E40) {
        pObj->mUnk3C4 = lbl_804C4E40;
    } else if (pObj->mUnk3C4 > lbl_804C4E14) {
        pObj->mUnk3C4 = lbl_804C4E14;
    }

    fn_803048BC(pObj->mpUnkC8, pObj);

    CalcMtx(pObj);
    fn_80306B64(pObj->mpGuard);

    if (pObj->mpTorso->unk40(0)) {
        pObj->mUnk1AC.x = pObj->mpTorso->mUnkFC.x;
        pObj->mUnk1AC.y = pObj->mpTorso->mUnkFC.y;
        pObj->mUnk1AC.z = pObj->mpTorso->mUnkFC.z;
    } else if (pObj->mpHead->unk40(0)) {
        pObj->mUnk1AC.x = pObj->mpHead->mUnkFC.x;
        pObj->mUnk1AC.y = pObj->mpHead->mUnkFC.y;
        pObj->mUnk1AC.z = pObj->mpHead->mUnkFC.z;
    }

    for (int i = 0; i < 2; i++) {
        pObj->mpArms[i]->unk18();
    }

    s32 index = 0;
    switch (pObj->mUnk74) {
    case 1:
        break;
    case 10:
        index = 3;
        break;
    case 4:
        index = 2;
        break;
    case 6:
    case 7:
    case 8:
        index = 4;
        break;
    }

    fn_80303DB4(pObj->mpArm, index, pObj->mUnk118);

    for (int i = 0; i < 2; i++) {
        Grow(pObj->mpRoot, pObj->mpLegs[i]->mUnk198);
    }

    fn_80303214(pObj->mpRoot);

    pObj->mpTorso->unk18();
    pObj->mpHead->unk18();
    for (int i = 0; i < 2; i++) {
        pObj->mpLegs[i]->unk18();
    }

    pObj->mpUnk3E4 = NULL;
    fn_802E5BB8(pObj->mpUnkBC);
}
