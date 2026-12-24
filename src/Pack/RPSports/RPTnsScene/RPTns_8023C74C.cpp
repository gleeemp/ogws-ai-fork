#include <Pack/RPSports/RPTnsScene/RPTnsRandom.h>
#include <Pack/RPSports/RPTnsScene.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelMaterial.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023A7D4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023D650_inline.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <cstring>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPUtility/RPUtlModel.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023BD9C.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023D650.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023D998.h>
#include <nw4r/g3d/g3d_scnobj.h>
#include <nw4r/math.h>
#include <revolution/MTX.h>

extern "C" {
// Extern Functions
void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pStub, int flags);
void fn_80218998(void* pArg);
void fn_80218AE4(void* pArg);
void fn_80218C28(void* pArg);
void fn_801BE340(void* pArg);
void fn_801BE348(void* pArg);

// Extern Data
extern u8 lbl_803C4990[];      // Virtual function table
extern f32 lbl_804A60F0[4];
extern Unk8023A7D4Context* lbl_804BF768;

// Extern Functions
void fn_801BC564(void* p1, void* p2, void* p3, f32* p4);
int fn_801BC418(void* p1, void* p2);
int fn_8023A7D4(Unk803C4990* pSelf, f32 a, f32 b, f32 c,
                const nw4r::math::VEC3* pPos, const nw4r::math::VEC3* pDir);
}

// Released functions: stubs kept so the unit builds; see the attempts directory.
struct Unk8023A7D4Node;

/**
 * @brief One link of the lists this unit walks
 */
struct Unk8023A7D4Link {
    void* pEntry;           // at 0x0
    Unk8023A7D4Link* pNext; // at 0x4
    Unk8023A7D4Link* pPrev; // at 0x8
};

/**
 * @brief List walked by this unit, including its cursor
 */
struct Unk8023A7D4List {
    u8 pad_00[0xC];              // at 0x0
    Unk8023A7D4Link* pHead;      // at 0xC
    u8 pad_10[0x8];              // at 0x10
    Unk8023A7D4Link* pFree;      // at 0x18
    u8 pad_1C[0x4];              // at 0x1C
    Unk8023A7D4Link* pCursor_0x20; // at 0x20
    Unk8023A7D4Link* pCursor_0x24; // at 0x24
};

/**
 * @brief Node of the list walked by this unit
 */
struct Unk8023A7D4Node {
    void* pEntry;           // at 0x0
    f32 unk04;              // at 0x4
    s32 unk08;              // at 0x8
    u8 pad_0C[0x18 - 0xC];   // at 0xC
    s32 unk18;              // at 0x18
    u8 pad_1C[0x20 - 0x1C];  // at 0x1C
    void* pObj_0x20;        // at 0x20
};

/**
 * @brief Object holding the list
 */
struct Unk8023A7D4Holder {
    u8 pad_00[0xC];           // at 0x0
    Unk8023A7D4List* pList;   // at 0xC
};

/**
 * @brief Object operated on by the list walkers below
 */
struct Unk8023A7D4Walker {
    u8 pad_00[0x8];               // at 0x0
    Unk8023A7D4Holder* pHolder;   // at 0x8
};

/**
 * @brief Advances the cursor of the list and returns the next node
 *
 * @param pList List
 */
static inline Unk8023A7D4Node* cursorNext(Unk8023A7D4List* pList) {
    Unk8023A7D4Link* pLink = pList->pCursor_0x24;

    if (pLink == NULL) {
        return NULL;
    }

    pList->pCursor_0x20 = pLink;
    pList->pCursor_0x24 = pLink->pNext;

    return *(Unk8023A7D4Node**)pLink->pEntry;
}

extern "C" void fn_8023DE04(void* pNode, void* p4, void* p5);
extern "C" nw4r::math::VEC3 lbl_804A4770;

/**
 * @brief Gives the item that the walk stands at back to its manager
 *
 * @param pItem Item
 */
static inline void releaseItem(Unk8023D650Item* pItem) {
    Unk803C4A40* pManager = pItem->mpScene->mpManager;
    pManager->ReleaseCurrent();
}

/**
 * @brief Updates one item's animation, returning it to the free list when its
 *        timer runs out
 *
 * @param pItem Item
 */
static inline void calcItem(Unk8023D650Item* pItem) {
    if (--pItem->mUnk18 > 0) {
        return;
    }
    pItem->mUnk04 -= 0.08f;
    if (pItem->mUnk04 < 0.0f) {
        pItem->mUnk04 = 0.0f;

        releaseItem(pItem);
    }

    RPGrpModelAnm* pAnm = pItem->mpAnim->mpModel->GetModelAnm();
    pAnm->SetFrame(RPGrpModelAnm::Anm_Clr, 0, 1.0f - pItem->mUnk04);
}

// Declarations of functions defined in other units
extern "C" void fn_8023DFD4(Unk8023D650Item* pObj);

extern "C" void fn_8023E738(Unk8023D998Entry* pEntry);

/**
 * @brief Restarts the ten animations of the object, last one first
 *
 * @param pObj Object
 */
extern "C" void fn_8023D5F4(Unk803C4A4C* pObj) {
    for (s32 i = 9; i >= 0; i--) {
        fn_8023DFD4(pObj->mpManager->mpObject[i]);
    }
}

/**
 * @brief Resets the ten items and places the first one
 *
 * @param pObj Object
 */
extern "C" void fn_8023D020(Unk803C4A4C* pObj) {
    pObj->mpManager->Reset();

    s32 i = 9;
    do {
        pObj->mpManager->GetObject(i)->Reset();
    } while (--i >= 0);

    Unk8023D650Item* pItem = pObj->mpManager->Acquire();

    if (pItem == NULL) {
        return;
    }

    nw4r::math::VEC3 pos(0.0f, 17.0f, 1.0f);

    pItem->Reset();
    pItem->mPos = pos;

    Unk803C4A90* pAnim = pItem->mpAnim;

    pAnim->mPos = pItem->mPos;
    *(UnkRow*)&pAnim->mRot.m[0][0] = lbl_804A47AC[0];
    *(UnkRow*)&pAnim->mRot.m[1][0] = lbl_804A47AC[1];
    *(UnkRow*)&pAnim->mRot.m[2][0] = lbl_804A47AC[2];
    pAnim->mUnk50 = 0;

    nw4r::math::MTX34 mtx;
    fn_801BE098(&mtx, &pAnim->mPos, &pAnim->mRot);

    nw4r::g3d::ScnObj* pScnObj = pAnim->mpModel->GetScnObj();
    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }

    pAnim->mpModel->Calc();
    pAnim->mUnk50 = 1;
    pAnim->SetLightMtx();

    if (pAnim->mCount == 1) {
        pAnim->mpModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_Clr, 0, 0.0f);
    }

    pAnim->mpModel->unk4 = 8;

    pObj->mPos = pos;
    pObj->mUnk18 = 0.0f;
}

/**
 * @brief Updates the animations of every active entry of the list
 *
 * @param pObj Object
 */
extern "C" void fn_8023CF58(Unk803C4A4C* pObj) {
    Unk8023D650Item* pItem;

    pObj->mpManager->mpActiveList->Rewind();

    while ((pItem = pObj->mpManager->mpActiveList->Next()) != NULL) {
        if (pItem->mState == 2) {
            Unk803C4A90* pAnim = pItem->mpAnim;
            Unk8023D998Entry* pEntry = pAnim->mpEntries + (pAnim->mCount - 1);

            do {
                fn_8023E738(pEntry);
                pEntry--;
            } while (pEntry >= pAnim->mpEntries);
        }
    }
}

extern "C" void fn_8023CD60(Unk803C4A4C* pObj) {
    Unk8023D650Item* pItem;

    pObj->mpManager->mpActiveList->Rewind();

    while ((pItem = pObj->mpManager->mpActiveList->Next()) != NULL) {
        switch (pItem->mState) {
        case 0:
        case 1:
            break;
        case 2: {
            calcItem(pItem);
            break;
        }
        }
        fn_801BE348(pItem->mpAnim);
    }
}

extern "C" void fn_8023CCDC(Unk8023A7D4Walker* pObj) {
    Unk8023A7D4List* pList = pObj->pHolder->pList;
    Unk8023A7D4Node* pNode;

    pList->pCursor_0x20 = NULL;
    pList->pCursor_0x24 = pList->pHead;

    while ((pNode = cursorNext(pObj->pHolder->pList)) != NULL) {
        fn_801BE340(pNode->pObj_0x20);
    }
}

extern "C" void fn_8023CC3C(Unk8023A7D4Walker* pObj, void* p4, void* p5) {
    Unk8023A7D4List* pList = pObj->pHolder->pList;
    Unk8023A7D4Node* pNode;

    pList->pCursor_0x20 = NULL;
    pList->pCursor_0x24 = pList->pHead;

    while ((pNode = cursorNext(pObj->pHolder->pList)) != NULL) {
        fn_8023DE04(pNode, p4, p5);
    }
}

/**
 * @brief Places a free item at a random spot away from the last one
 *
 * @param pObj Object
 */
extern "C" void fn_8023C760(Unk803C4A4C* pObj) {
    Unk8023D650Item* pItem = pObj->mpManager->Acquire();

    if (pItem == NULL) {
        return;
    }

    pObj->mUnk18 += 3.0f;
    if (pObj->mUnk18 > 143.0f) {
        pObj->mUnk18 = 143.0f;
    }

    f32 limitSq = 34.0f;
    limitSq *= limitSq;
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 delta;
    s32 count = 100;

    do {
        pos.x = pObj->mUnk18 * RPTnsRandom::getSignedF32();
        pos.y = 11.0f * RPTnsRandom::getF32() + 17.0f;
        pos.z = 1.0f;

        delta.x = pos.x - pObj->mPos.x;
        delta.y = pos.y - pObj->mPos.y;
        if (delta.x * delta.x + delta.y * delta.y >= limitSq) {
            break;
        }
    } while (--count >= 0);

    pItem->Reset();
    pItem->mPos = pos;

    Unk803C4A90* pAnim = pItem->mpAnim;

    pAnim->mPos = pItem->mPos;
    *(UnkRow*)&pAnim->mRot.m[0][0] = lbl_804A47AC[0];
    *(UnkRow*)&pAnim->mRot.m[1][0] = lbl_804A47AC[1];
    *(UnkRow*)&pAnim->mRot.m[2][0] = lbl_804A47AC[2];
    pAnim->mUnk50 = 0;

    nw4r::math::MTX34 mtx;
    fn_801BE098(&mtx, &pAnim->mPos, &pAnim->mRot);

    nw4r::g3d::ScnObj* pScnObj = pAnim->mpModel->GetScnObj();
    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }

    pAnim->mpModel->Calc();
    pAnim->mUnk50 = 1;
    pAnim->SetLightMtx();

    if (pAnim->mCount == 1) {
        pAnim->mpModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_Clr, 0, 0.0f);
    }

    pAnim->mpModel->unk4 = 8;

    pObj->mPos = pos;
}

/**
 * @brief Scales the value of the object
 */
extern "C" void fn_8023C74C(Unk803C4A4C* pObj) {
    pObj->mUnk18 = 0.5f * pObj->mUnk18;
}
