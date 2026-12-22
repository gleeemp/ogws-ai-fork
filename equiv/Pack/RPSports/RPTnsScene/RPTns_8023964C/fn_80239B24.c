// Behaviour-equivalent tier: advances the marker timer of the list nodes that are waiting.
#include <Pack/types_pack.h>

#include <nw4r/math/math_arithmetic.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8023A7D4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023A484.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

/**
 * @brief List reached through the pool at 0x8, as fn_80239B24 walks it
 *
 * fabricated: the name and the pointer fields at 0x20 and 0x24; the layout
 * follows the node list of RPTns_8023A484.h, whose cursor words are untyped.
 */
struct Unk80239B24List {
    u8 pad_00[0xC];              // at 0x0
    Unk8023A484Node* mpHead;     // at 0xC
    u8 pad_10[0x10];             // at 0x10
    Unk8023A484Node* mpCurrent;  // at 0x20
    Unk8023A484Node* mpNext;     // at 0x24
};

extern "C" f32 lbl_804C2BB8;
extern "C" f32 lbl_804C2BD8;

static inline Unk803C4990* nextNode(Unk80239B24List* pList) {
    Unk8023A484Node* pLink = pList->mpNext;

    if (pLink == NULL) {
        return NULL;
    }

    pList->mpCurrent = pLink;
    pList->mpNext = pLink->mpNext;

    return *pLink->mpValue;
}

/**
 * @brief Advances the marker timer of the list nodes that are waiting
 *
 * @param pObj Object
 */
extern "C" void fn_80239B24(Unk803C494C* pObj) {
    f32 limit = lbl_804C2BB8;
    Unk803C4990* pNode;
    Unk80239B24List* pList = (Unk80239B24List*)pObj->mpMgr->mpNodeList[0];

    pList->mpCurrent = NULL;
    pList->mpNext = pList->mpHead;

    while ((pNode = nextNode(pList)) != NULL) {
        if (pNode->mState == 1) {
            pNode->mUnk10 -= lbl_804C2BD8;

            if (pNode->mUnk10 < limit) {
                pNode->mUnk10 = limit;
                pNode->mState = 2;
            }
        }
    }
}
