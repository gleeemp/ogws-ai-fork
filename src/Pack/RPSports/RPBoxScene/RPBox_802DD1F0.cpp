#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBoxGlove.h>
#include <Pack/RPSports/RPBoxScene/RPBoxStage.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

#include <revolution/MTX.h>

// Extern Functions
extern "C" void fn_802E5728(IRPGrpModelCallback* pObj);
extern "C" void fn_802E77B4(Unk802E5B24Obj* pObj);
extern "C" void fn_80305AA8(UnkBoxStrength* pObj);
extern "C" void fn_802F69F0(Unk80311040Owner* pObj);
extern "C" void fn_80303964(UnkBoxRoot* pRoot);
extern "C" void fn_803037E4(UnkBoxRoot* pRoot);
extern "C" void fn_80303828(UnkBoxRoot* pRoot);
extern "C" void fn_802E7550(UnkBoxTrail* pTrail);
extern "C" void fn_802DD00C(UnkBoxer* pObj);

// Extern Data
extern "C" UnkBoxPose lbl_8038FC08;

/**
 * @brief Creates the models and effects of the stage's two glove objects
 *
 * @param pObj Boxing stage
 */
extern "C" void fn_802DD520(RPBoxStage* pObj) {
    fn_802E5728(pObj->mpB8);
    fn_802E77B4(pObj->mpBC);
}

/**
 * @brief Resets the state of a boxer
 *
 * @param pObj Boxer
 */
// TODO(fork): 88.27% layout: the record copy from lbl_8038FC08 keeps a stack
// temporary (frame 0xA0 against retail's 0x40) and its twenty dead stores; written
// without one, the compiler copies two words at a time instead of loading all
// twenty-one first, and a direct copy, a named source pointer, memcpy, a const
// table and a field-wise copy all come out the same or worse. The v14 limb loops
// still hold their counter and pointer in each other's registers, and one mUnk80
// store lands after the mpTorso load instead of before it.
extern "C" void fn_802DD1F0(UnkBoxer* pObj) {
    pObj->mLook.mUnk1B = (s8)-1;
    pObj->mLook.mUnk1A = (s8)-1;
    pObj->mLook.mUnk1C = 0;
    pObj->mpPartner = NULL;
    pObj->mpUnk104 = NULL;
    pObj->mpUnk100 = NULL;
    pObj->mUnk2C = 0;
    pObj->mUnk20 = 0.0f;
    pObj->mUnk24 = -1.0f;
    pObj->mUnk28 = 0.0f;
    pObj->mUnk44 = 0;
    pObj->mUnk38 = 0.0f;
    pObj->mUnk3C = -1.0f;
    pObj->mUnk40 = 0.0f;

    fn_80305AA8(pObj->mpStrength);
    fn_802F69F0(pObj->mpUnkB4);
    fn_80303964(pObj->mpRoot);
    pObj->mpUnkC0->Reset();

    PSMTXIdentity(pObj->mMtx);
    PSMTXIdentity(pObj->mUnk14C);

    pObj->mUnk80 = (u32)-1;
    pObj->mUnk7C = (u32)-1;
    pObj->mUnk88 = 0.0f;
    pObj->mUnk84 = 0.0f;
    pObj->mUnk8C = 0;
    pObj->mUnk78 = 1;
    pObj->mUnk74 = 1;
    pObj->mUnk5C = (u32)-1;
    pObj->mUnk58 = (u32)-1;
    pObj->mUnk64 = 0.0f;
    pObj->mUnk60 = 0.0f;
    pObj->mUnk68 = 0;
    pObj->mUnk54 = 0;
    pObj->mUnk50 = 0;
    pObj->mUnkA0 = (u32)-1;
    pObj->mUnk9C = (u32)-1;
    pObj->mUnkA8 = 0.0f;
    pObj->mUnkA4 = 0.0f;
    pObj->mUnkAC = 0;
    pObj->mUnk98 = 0;
    pObj->mUnk94 = 0;
    pObj->mUnk70 = 1;

    pObj->mpTorso->unk10();
    for (int i = 0; i < 2; i++) {
        pObj->mpArms[i]->unk10();
    }
    pObj->mpHead->unk10();
    for (int i = 0; i < 2; i++) {
        pObj->mpLegs[i]->unk10();
    }

    fn_803037E4(pObj->mpRoot);
    PSMTXConcat(RPUtlDohMath::MTX34_IDENT, pObj->mpRoot->mMtx4, pObj->mMtx);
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

    pObj->mUnk3D8 = 0;
    pObj->mUnk110 = 0.0f;
    pObj->mUnk114 = 0.0f;

    fn_802E7550(pObj->mpUnkBC);
    fn_802DD00C(pObj);

    UnkBoxPose pose = lbl_8038FC08;
    pObj->mUnk3C8 = 0;
    pObj->mPose = pose;
    pObj->mUnk3E2 = 0;
    pObj->unk3E3 = 0x0A;
    pObj->mUnk3C4 = 0.0f;
}
