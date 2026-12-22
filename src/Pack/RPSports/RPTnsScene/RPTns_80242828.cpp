#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80242828.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

#include <egg/gfxe/eggScreen.h>

// Extern Data
//! @brief Position shared by every instance
extern f32 lbl_804A4770[3];
//! @brief Layout resource names
extern char lbl_8038BBD8[];
//! @brief Sports context holding the scene's layout manager
extern "C" u8* lbl_804BF768;

//! @brief Functions of the scene's layout manager in RPTns_8023198C.cpp
extern "C" s32 fn_8023198C(void* pMgr, s32 index, const EGG::Vector3f* pSrc,
                           EGG::Vector3f* pDst);
extern "C" void fn_8023191C(void* pMgr, const EGG::Vector3f* pSrc,
                            EGG::Vector3f* pDst);

/**
 * @brief Sports context as fn_80242828 sees it
 */
struct Unk80242828Ctx {
    u8 pad_00[0x14]; // at 0x0
    void* mpUnk14;   // at 0x14
};

/**
 * @brief Node of the selector entry lists
 */
struct Unk80242828Node {
    Unk803C4C68** mpValue;      // at 0x0
    Unk80242828Node* mpNext;    // at 0x4
    Unk80242828Node* mpPrev;    // at 0x8
};

/**
 * @brief List of selector entries with its free node pool
 */
struct Unk80242828List {
    u8 pad_00[0x8];              // at 0x0
    Unk80242828Node mHead;       // at 0x8
    u8 pad_14[0x18 - 0x14];      // at 0x14
    Unk80242828Node* mpFreeNode; // at 0x18
    u8 pad_1C[0x24 - 0x1C];      // at 0x1C
    Unk80242828Node* mpNext;     // at 0x24
};

/**
 * @brief Holder of the two selector entry lists
 */
struct Unk80242828Holder {
    u8 pad_00[0xC];             // at 0x0
    Unk80242828List* mpList[2]; // at 0xC
};

/**
 * @brief Child object held through the entry's object array
 */
struct UnkChild80242828 {
    u8 pad_00[0x40]; // at 0x0
    u32 flags;       // at 0x40
};

/**
 * @brief Tests whether both child objects have the 0x8 flag clear
 */
extern "C" u32 fn_80242C90(Unk803C4C68* pObj) {
    int i = 1;

    do {
        if (((UnkChild80242828*)pObj->mpObjs[i])->flags & 8) {
            return 0;
        }
    } while (--i >= 0);

    return 1;
}

/**
 * @brief Destructor
 */
Unk803C4C68::~Unk803C4C68() {}

/**
 * @brief Destructor
 */
Unk803C4C44::~Unk803C4C44() {}

/**
 * @brief Destructor
 */
Unk803C4C38::~Unk803C4C38() {}

/**
 * @brief Constructs the object
 */
Unk803C4C68::Unk803C4C68() {
    mFlags = 0;
}

/**
 * @brief Loads the layout of this object
 */
void Unk803C4C68::v0() {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        RPUtlGameResourceMgr::instance()->getArchive(1), lbl_8038BBD8, NULL);

    pAccessor->mountArchive(pFile, NULL);
    mpObjs[0] = RPSysLayout::create(NULL, pAccessor, lbl_8038BBD8 + 9);
    mpObjs[1] = ((RPSysLayout*)mpObjs[0])->findPane(lbl_8038BBD8 + 0x17);
    mpObjs[2] = ((RPSysLayout*)mpObjs[0])->findTextBox(lbl_8038BBD8 + 0x27);
    mpObjs[3] = ((RPSysLayout*)mpObjs[0])->findTextBox(lbl_8038BBD8 + 0x31);
}

/**
 * @brief Initializes this object
 */
void Unk803C4C68::v1() {
    mUnk18.x = lbl_804A4770[0];
    mUnk18.y = lbl_804A4770[1];
    mUnk18.z = lbl_804A4770[2];
    mUnk30 = -1;
    mFlags = 4;
    mpUnk34 = NULL;
}

/**
 * @brief Removes an entry from a selector list
 */
// fabricated: the list node moves shared with the selector entries
static inline bool RemoveEntry80242828(Unk80242828List* pList,
                                       Unk80242828Node* pNode,
                                       Unk803C4C68* pObj) {
    while (pNode != NULL) {
        if ((Unk803C4C68*)*pNode->mpValue == pObj) {
            if (pNode->mpNext != NULL) {
                pNode->mpNext->mpPrev = pNode->mpPrev;
            }
            if (pNode->mpPrev != NULL) {
                pNode->mpPrev->mpNext = pNode->mpNext;
            }
            if (pNode == pList->mpNext) {
                pList->mpNext = pList->mpNext->mpNext;
            }
            pNode->mpNext = pList->mpFreeNode;
            pList->mpFreeNode = pNode;
            return true;
        }
        pNode = pNode->mpNext;
    }

    return false;
}

// TODO(fork): 99.46% registers: only the holder and node registers swap (r7/r5 for r5/r7);
// the inlined removal helper rotates the three list pointers.
/**
 * @brief Advances this entry and moves it to the active list once
 */
extern "C" void fn_80242828(Unk803C4C68* pObj) {
    if (pObj->mUnk30 > 0) {
        pObj->mUnk30--;
        if (pObj->mUnk30 == 0) {
            pObj->mFlags &= ~1;
        }
    }

    if (!(pObj->mFlags & 1)) {
        Unk80242828Node* pNode;
        Unk80242828List* pList;
        Unk80242828Holder* pHolder;

        pHolder = (Unk80242828Holder*)pObj->mpUnk2C;
        pList = pHolder->mpList[0];
        pNode = pList->mHead.mpNext;

        if (RemoveEntry80242828(pList, pNode, pObj)) {
            Unk80242828List* pActiveList = pHolder->mpList[1];
            Unk80242828Node* pFreeNode = pActiveList->mpFreeNode;

            if (pFreeNode != NULL) {
                pActiveList->mpFreeNode = pFreeNode->mpNext;
            }
            if (pFreeNode != NULL) {
                *pFreeNode->mpValue = pObj;
                pFreeNode->mpNext = pActiveList->mHead.mpNext;
                pFreeNode->mpPrev = &pActiveList->mHead;
                if (pActiveList->mHead.mpNext != NULL) {
                    pActiveList->mHead.mpNext->mpPrev = pFreeNode;
                }
                pActiveList->mHead.mpNext = pFreeNode;
            }
        }
    }

    if (pObj->mpUnk34 != NULL) {
        pObj->mUnk18 = *pObj->mpUnk34;
        pObj->mUnk18.y += 2.0f;
    }

    EGG::Vector3f out;
    s32 result = fn_8023198C(
        ((Unk80242828Ctx*)lbl_804BF768)->mpUnk14, pObj->mUnk24,
        (const EGG::Vector3f*)&pObj->mUnk18, &out);

    ((nw4r::lyt::Pane*)pObj->mpObjs[1])->SetVisible(result != 0);

    f32 limit = (f32)-EGG::Screen::GetSizeYMax() * 0.5f + 20.0f;

    if (out.y <= limit) {
        out.x *= limit / out.y;
        out.y = limit;
    }

    fn_8023191C(((Unk80242828Ctx*)lbl_804BF768)->mpUnk14, &out, &out);

    ((nw4r::lyt::Pane*)pObj->mpObjs[1])->SetTranslate(out);
    ((RPSysLayout*)pObj->mpObjs[0])->calc();
}
