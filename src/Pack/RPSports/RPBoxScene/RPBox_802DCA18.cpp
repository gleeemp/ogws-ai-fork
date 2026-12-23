#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBoxGlove.h>
#include <Pack/RPSports/RPBoxScene/RPBoxScene.h>
#include <Pack/RPSports/RPBoxScene/RPBoxStage.h>

#include <egg/core.h>
#include <revolution/MTX.h>

// Extern Functions
extern "C" void fn_802F69F0(Unk80311040Owner* pObj);
extern "C" void fn_802E51F8(IRPGrpModelCallback* pObj);

/**
 * @brief Destroys the objects this unit owns
 *
 * @param pObj Boxing stage
 */
extern "C" void fn_802DD1B8(RPBoxStage* pObj) {
    fn_802F69F0(pObj->mpB4);
    fn_802E51F8(pObj->mpB8);
}

// Extern Functions
extern "C" void fn_802F6928(void* pObj);
extern "C" void fn_80305A64(void* pObj);
extern "C" void fn_80305DE4(void* pObj);
extern "C" void fn_803044D0(void* pObj);
extern "C" void fn_803048C0(void* pObj);
extern "C" void fn_803055D8(void* pObj);
extern "C" void fn_80306BFC(void* pObj);

// Extern Data
extern const f32 lbl_804C4E10;
extern const f32 lbl_804C4E14;
extern f32 VEC3_ZERO__12RPUtlDohMath[3];

/**
 * @brief Resets one pair of a boxer's limb parts
 */
// fabricated
template <typename T>
static inline void ResetParts(T** ppParts) {
    for (int i = 0; i < 2; i++) {
        ppParts[i]->unk28();
    }
}

/**
 * @brief Resets the scene objects of this unit
 *
 * @param pObj Boxer
 */
extern "C" void fn_802DD00C(UnkBoxer* pObj) {
    fn_802F6928(pObj->mpUnkB4);
    fn_80305A64(pObj->mpStrength);
    fn_80305DE4(pObj->mpCondition);
    fn_803044D0(pObj->mpArm);
    fn_803048C0(pObj->mpUnkC8);

    UnkBoxAction* pAction = pObj->mpAction;
    pAction->mUnk08 = -1;
    pAction->mUnk10 = -1;
    pAction->mUnk0C = -1;
    pAction->mUnk18 = lbl_804C4E10;
    pAction->mUnk14 = lbl_804C4E10;
    pAction->mUnk1C = 0;
    pAction->mUnk08 = 0;
    pAction->mKind = 0;
    pAction->mUnk30 = -1;
    pAction->mUnk2C = -1;
    pAction->mUnk38 = lbl_804C4E10;
    pAction->mTimer = lbl_804C4E10;
    pAction->mUnk3C = 0;
    pAction->mUnk28 = 0;
    pAction->mStep = 0;
    pAction->mUnk4A = 0;
    pAction->mUnk48 = 0;
    pAction->mNumFrames = -1;
    pAction->mUnk54 = lbl_804C4E10;
    pAction->mUnk58 = lbl_804C4E14;

    fn_803055D8(pObj->mpPunch);
    fn_80306BFC(pObj->mpGuard);

    ResetParts(pObj->mpArms);
    ResetParts(pObj->mpLegs);
    pObj->mpTorso->unk28();
    pObj->mpHead->unk28();

    pObj->mUnk3E0 = 0;
    pObj->mUnk118 = lbl_804C4E10;
    pObj->mUnk1AC.x = VEC3_ZERO__12RPUtlDohMath[0];
    pObj->mUnk1AC.y = VEC3_ZERO__12RPUtlDohMath[1];
    pObj->mUnk1AC.z = VEC3_ZERO__12RPUtlDohMath[2];
    pObj->mUnk1B8 = lbl_804C4E10;
    pObj->mpUnk3E4 = NULL;
    pObj->mUnk10C = lbl_804C4E10;
    pObj->mUnk108 = lbl_804C4E10;
    pObj->mUnk3CC = lbl_804C4E10;
    pObj->mUnk3D0 = lbl_804C4E10;
    pObj->mUnk3D4 = 0;
    pObj->mUnk3DC = lbl_804C4E10;
    PSMTXIdentity(pObj->mUnk17C);
}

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
extern f32 lbl_804BDC30;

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
 * @brief Updates one boxer of the boxing scene
 *
 * @param pObj Boxer
 */
// TODO(fork): 98.11% registers: 48 instructions differ, mostly saved-register
// and FPR allocation; the leg-range loads and one switch constant load are
// ordered differently.
extern "C" void fn_802DCA18(UnkBoxer* pObj) {
    if (static_cast<RPBoxScene*>(lbl_804BF958)->mpB0->mState == 1) {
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
            RPBoxMittView* pMitt = &pMitts->mMitts[pObj->mNo];
            fn_803037E4(pObj->mpRoot);
            PSMTXConcat(pMitt->mMtx, pObj->mpRoot->mMtx4, pObj->mMtx);
            PSMTXInverse(pObj->mMtx, pObj->mUnk14C);
            fn_80303828(pObj->mpRoot);

            pObj->mpTorso->unk14();
            for (int i = 0; i < 2; i++) {
                pObj->mpArms[i]->unk14();
            }
            pObj->mpHead->unk14();
            for (int i = 0; i < 2; i++) {
                pObj->mpLegs[i]->unk14();
            }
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
        value = 2.0f + (1.0f -
                        Lerp(pObj->mpArms[pObj->mUnk3D4]->mUnk158, 0.0f,
                             pObj->mpArms[pObj->mUnk3D4]->mUnk3C4));
    } else if (pObj->mpArms[pObj->mUnk3D4]->mUnk3D8 > 0.0f) {
        value = pObj->mpArms[pObj->mUnk3D4]->mUnk3C4 +
                Lerp(pObj->mpArms[pObj->mUnk3D4]->mUnk3D8,
                     pObj->mpArms[pObj->mUnk3D4]->mUnk3D0 - pObj->mpArms[pObj->mUnk3D4]->mUnk3C4, 1.0f);
    } else {
        value = pObj->mpArms[pObj->mUnk3D4]->mUnk158;
    }

    pObj->mUnk3CC = value;
    pObj->mUnk3D0 = pObj->mpArms[pObj->mUnk3D4]->mUnk3D8;
    if (value == 0.0f) {
        pObj->mUnk3DC = lbl_804BDC30 + pObj->mUnk3DC;
    } else {
        pObj->mUnk3DC = 0.0f;
    }

    if (pObj->mUnk3CC > 0.0f) {
        if (pObj->mpArms[pObj->mUnk3D4]->mUnk2F4 != 5) {
            pObj->mUnk118 = 0.0f;
        }
    } else {
        pObj->mUnk118 = Lerp(0.05f * lbl_804BDC30, pObj->mUnk118, 1.0f);
    }

    if (fn_802D98BC(pObj, 0x11)) {
        s32 mode = pObj->mpArms[pObj->mUnk3D4]->mUnk3E0;
        if (!(mode != 3 && mode != 4)) {
            pObj->mUnk3C4 += 0.3f;
        }
    } else if (fn_802D98BC(pObj, 0x12)) {
        pObj->mUnk3C4 -= 0.6f;
    } else if (fn_802D98BC(pObj, 0x1B)) {
        pObj->mUnk3C4 -= 0.2f;
    } else {
        pObj->mUnk3C4 = Lerp(0.01f * lbl_804BDC30, pObj->mUnk3C4, 0.0f);
    }

    if (pObj->mUnk3C4 < -1.0f) {
        pObj->mUnk3C4 = -1.0f;
    } else if (pObj->mUnk3C4 > 1.0f) {
        pObj->mUnk3C4 = 1.0f;
    }

    fn_803048BC(pObj->mpUnkC8, pObj);

    {
        RPBoxMittsView* pMitts = static_cast<RPBoxMittsView*>(
            static_cast<RPBoxScene*>(lbl_804BF958)->mp9C->unk434);
        RPBoxMittView* pMitt = &pMitts->mMitts[pObj->mNo];

        fn_803037E4(pObj->mpRoot);
        PSMTXConcat(pMitt->mMtx, pObj->mpRoot->mMtx4, pObj->mMtx);
        PSMTXInverse(pObj->mMtx, pObj->mUnk14C);
        fn_80306B64(pObj->mpGuard);
    }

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
        index = 0;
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
        pObj->mpRoot->mUnk1D0 =
            pObj->mpLegs[i]->mUnk198 > pObj->mpRoot->mUnk1D0
                ? pObj->mpLegs[i]->mUnk198
                : pObj->mpRoot->mUnk1D0;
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
