// Behaviour-equivalent tier: the server icon's per-frame update - drives its
// animation flags, moves a finished animation's list entry from the waiting
// list to the active one, and projects the icon through the layout manager -
// written from the disassembly, certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>

#include <egg/math.h>

#include <nw4r/lyt/lyt_pane.h>

// Functions of the scene's layout manager in RPTns_8023198C.cpp.
extern "C" s32 fn_8023198C(void* pMgr, s32 index, const EGG::Vector3f* pSrc,
                           EGG::Vector3f* pDst);
extern "C" void fn_8023191C(void* pMgr, const EGG::Vector3f* pSrc,
                           EGG::Vector3f* pDst);

/**
 * @brief Object the server icon aims at, read through its vector at 0x44
 */
struct Unk802417C8Target {
    u8 pad_00[0x44];
    EGG::Vector3f mVec44; // at 0x44
};

/**
 * @brief Node of the two lists the tennis scene owns
 */
struct Unk8024169C_Node {
    u32* mpValue;             // at 0x0
    Unk8024169C_Node* mpNext; // at 0x4
    Unk8024169C_Node* mpPrev; // at 0x8
};

/**
 * @brief Node pool with a list head and a free list
 */
struct Unk8024169C_List {
    Unk8024169C_Node* mpNodeArray; // at 0x0
    Unk8024169C_Node* mpLastNode;  // at 0x4
    Unk8024169C_Node mHead;        // at 0x8
    u32* mpValue;                 // at 0x14
    Unk8024169C_Node* mpFreeNode; // at 0x18
    u32 mField1C;                 // at 0x1C
    Unk8024169C_Node* mpCurrent;  // at 0x20
    Unk8024169C_Node* mpNext;     // at 0x24
};

struct Unk80242600_Holder;

/**
 * @brief Server icon layout object, as fn_80241B1C fills it
 */
struct Unk80241B1C {
    char unk0[0x8];
    RPSysLayout* mpLayout;        // at 0x8
    RPSysLytAnmObj* mpAnmObj0C;   // at 0xC
    RPSysLytAnmObj* mpAnmObj10;   // at 0x10
    RPSysLytAnmObj* mpAnmObj14;   // at 0x14
    nw4r::lyt::Pane* mpPaneN;     // at 0x18
    nw4r::lyt::Pane* mpPaneW;     // at 0x1C
    nw4r::lyt::Pane* mpPaneP;     // at 0x20
    nw4r::lyt::Pane* mpPaneUnk24; // at 0x24
    RPSysLytTextBox* mpTextBoxT;  // at 0x28
    Unk802417C8Target* mpTarget;  // at 0x2C
    s32 mScreen;                 // at 0x30
    u32 mFlags;                  // at 0x34
    Unk80242600_Holder* mpHolder; // at 0x38
};

/**
 * @brief Object holding the two node lists
 */
struct Unk80242600_Holder {
    void* mpVtable;             // at 0x0
    void** mpObjects;           // at 0x4
    s32 mNumObject;             // at 0x8
    Unk8024169C_List* mpList[2]; // at 0xC
};

/**
 * @brief Updates the server icon animation, aim and screen position
 *
 * @param pObj Object
 */
extern "C" void fn_802417C8(Unk80241B1C* pObj) {
    u32 flags = pObj->mFlags;

    if (flags & 1) {
        if (!(flags & 2)) {
            pObj->mFlags = (flags | 2) & ~4;
            pObj->mpLayout->unbindAllAnmObj();
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPaneW, true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPaneP, true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPaneUnk24,
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj0C, pObj->mpPaneP, true);
            pObj->mpAnmObj0C->restart();
            pObj->mpAnmObj14->restart();
        } else if (pObj->mpAnmObj14->isFinished()) {
            pObj->mFlags |= 4;
        } else {
            pObj->mFlags &= ~4;
        }
    } else if (flags & 2) {
        pObj->mFlags &= ~6;
        pObj->mpLayout->unbindAllAnmObj();
        RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj10, pObj->mpPaneW, true);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj10, pObj->mpPaneP, true);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj10, pObj->mpPaneUnk24,
                                      true);
        RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj0C, pObj->mpPaneP, true);
        pObj->mpAnmObj10->restart();
    } else if (pObj->mpAnmObj10->isFinished()) {
        pObj->mFlags |= 4;

        Unk80242600_Holder* pHolder = pObj->mpHolder;
        Unk8024169C_List* pWaiting = pHolder->mpList[0];
        Unk8024169C_Node* pNode = pWaiting->mHead.mpNext;

        while (pNode != NULL && (Unk80241B1C*)*pNode->mpValue != pObj) {
            pNode = pNode->mpNext;
        }

        if (pNode != NULL) {
            if (pNode->mpNext != NULL) {
                pNode->mpNext->mpPrev = pNode->mpPrev;
            }
            if (pNode->mpPrev != NULL) {
                pNode->mpPrev->mpNext = pNode->mpNext;
            }
            if (pNode == pWaiting->mpNext) {
                pWaiting->mpNext = pNode->mpNext;
            }
            pNode->mpNext = pWaiting->mpFreeNode;
            pWaiting->mpFreeNode = pNode;

            Unk8024169C_List* pActive = pHolder->mpList[1];
            Unk8024169C_Node* pFreeNode = pActive->mpFreeNode;

            if (pFreeNode != NULL) {
                pActive->mpFreeNode = pFreeNode->mpNext;
                *pFreeNode->mpValue = (u32)pObj;
                pFreeNode->mpNext = pActive->mHead.mpNext;
                pFreeNode->mpPrev = &pActive->mHead;
                if (pActive->mHead.mpNext != NULL) {
                    pActive->mHead.mpNext->mpPrev = pFreeNode;
                }
                pActive->mHead.mpNext = pFreeNode;
            }
        }
    } else {
        pObj->mFlags &= ~4;
    }

    EGG::Vector3f vec = pObj->mpTarget->mVec44;
    vec.y += 14.0f;

    EGG::Vector3f out;
    s32 result = fn_8023198C(lbl_804BF768->mpUnk14, pObj->mScreen, &vec, &out);

    pObj->mpPaneN->SetVisible(result != 0);
    fn_8023191C(lbl_804BF768->mpUnk14, &out, &out);
    pObj->mpPaneN->SetTranslate(out);
    pObj->mpLayout->calc();
}
