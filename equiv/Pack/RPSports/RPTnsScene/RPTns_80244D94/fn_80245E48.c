// Behaviour-equivalent tier: the scene's player-display reset, written from the
// disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>
#include <Pack/RPSports/RPTnsScene/RPTnsScene.h>

// Extern Functions
extern "C" void fn_80240074(void* pObj);

// Extern Data
extern "C" s32 lbl_804A6000[];
extern "C" f32 lbl_804BF670[2];
extern "C" Unk803C38C8* lbl_804BF770;
extern "C" f32 lbl_804C2EC0;

// fabricated: tail of Unk80244D28 that the unit header leaves as raw bytes.
// The four position pairs are read at 0x2B0 by fn_80244D94; fn_802449E8 writes
// the two target indices and fn_802383B4 tests them.
struct Unk80245E48Tail {
    EGG::Vector2f mPos[4]; // at 0x2B0
    s32 mUnk2D0;           // at 0x2D0
    s32 mUnk2D4;           // at 0x2D4
};

extern "C" void fn_80245E48(Unk80244D28* pObj) {
    pObj->mFlags = 4;
    pObj->mpLayout->startDynAnmOut(0);
    pObj->mpLayout->unbindAllAnmObj();

    Unk80244D28Target* pTarget = &pObj->mTarget[lbl_804A6000[4] + 4];

    s32 i;
    for (i = 3; i >= 0; i--) {
        Unk80244D28Entry* pEntry = &pObj->mEntry[i];
        pEntry->mState = 1;
        pEntry->mpUnk04 = pTarget;
        pEntry->mPadIndex = i;
        pEntry->mUnk0C = lbl_804BF670[0];
        pEntry->mUnk10 = lbl_804BF670[1];
        pEntry->mUnk14 = lbl_804BF670[0];
        pEntry->mUnk18 = lbl_804BF670[1];
        pEntry->mUnk1C = lbl_804BF670[0];
        pEntry->mUnk20 = lbl_804BF670[1];
        pEntry->mBlend = lbl_804C2EC0;
        pEntry->mTimer = 0;
        pEntry->mUnk2C = 0;
        pEntry->mUnk30 = 0;
    }

    pObj->mNumEntries = lbl_804BF770->mNumPlayers;

    for (i = 7; i >= 0; i--) {
        pObj->mTarget[i].mUnk10 = lbl_804BF670[0];
        pObj->mTarget[i].mUnk14 = lbl_804BF670[1];
        pObj->mTarget[i].mpUnk18 = NULL;
        pObj->mTarget[i].mUnk28 = 0;
    }

    Unk80245E48Tail* pTail = (Unk80245E48Tail*)pObj->unk2B0;
    for (i = 3; i >= 0; i--) {
        pTail->mPos[i].x = lbl_804BF670[0];
        pTail->mPos[i].y = lbl_804BF670[1];
    }

    pTail->mUnk2D4 = -1;
    pTail->mUnk2D0 = -1;

    for (i = 3; i >= 0; i--) {
        fn_80240074(pObj->mpWidget[i]);
        fn_80240074(pObj->mpIndicator[i]);
    }
}
