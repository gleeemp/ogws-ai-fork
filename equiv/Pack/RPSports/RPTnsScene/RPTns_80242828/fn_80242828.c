// Behaviour-equivalent tier: advances one tennis scene entry - counts down its
// timer, moves it from the waiting list to the active list once, copies its
// position target and projects it through the layout manager - written from the
// disassembly, certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80242828.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023A484.h>

#include <Pack/RPKernel/RPSysLayout.h>

#include <egg/gfxe/eggScreen.h>

#include <nw4r/lyt/lyt_pane.h>

// Functions of the scene's layout manager in RPTns_8023198C.cpp.
extern "C" s32 fn_8023198C(void* pMgr, s32 index, const EGG::Vector3f* pSrc,
                           EGG::Vector3f* pDst);
extern "C" void fn_8023191C(void* pMgr, const EGG::Vector3f* pSrc,
                           EGG::Vector3f* pDst);

// The scene's node-pool list, declared once in RPTns_8023A484.h; the entries
// this unit keeps in it are Unk803C4C68.
typedef Unk8023A484Node Unk80242828Node;
typedef Unk8023A484List Unk80242828List;

/**
 * @brief Advances this entry, moves it to the active list and places its layout
 *
 * @param pObj Entry
 */
extern "C" void fn_80242828(Unk803C4C68* pObj) {
    if (pObj->mUnk30 > 0) {
        pObj->mUnk30--;
        if (pObj->mUnk30 == 0) {
            pObj->mFlags &= ~1;
        }
    }

    if (!(pObj->mFlags & 1)) {
        Unk803C4C38* pHolder = (Unk803C4C38*)pObj->mpUnk2C;
        Unk80242828List* pWaiting = (Unk80242828List*)pHolder->mpList[0];
        Unk80242828Node* pNode = pWaiting->mHead.mpNext;

        while (pNode != NULL && (Unk803C4C68*)*pNode->mpValue != pObj) {
            pNode = pNode->mpNext;
        }

        if (pNode != NULL) {
            if (pNode->mpNext != NULL) {
                pNode->mpNext->mpPrev = pNode->mpPrev;
            }
            if (pNode->mpPrev != NULL) {
                pNode->mpPrev->mpNext = pNode->mpNext;
            }
            if (pNode == pWaiting->field_0x24) {
                pWaiting->field_0x24 = pNode->mpNext;
            }
            pNode->mpNext = pWaiting->mpFreeNode;
            pWaiting->mpFreeNode = pNode;

            Unk80242828List* pActive = (Unk80242828List*)pHolder->mpList[1];
            Unk80242828Node* pFreeNode = pActive->mpFreeNode;

            if (pFreeNode != NULL) {
                pActive->mpFreeNode = pFreeNode->mpNext;
                *pFreeNode->mpValue = (Unk803C4990*)pObj;
                pFreeNode->mpNext = pActive->mHead.mpNext;
                pFreeNode->mpPrev = &pActive->mHead;
                if (pActive->mHead.mpNext != NULL) {
                    pActive->mHead.mpNext->mpPrev = pFreeNode;
                }
                pActive->mHead.mpNext = pFreeNode;
            }
        }
    }

    if (pObj->mpUnk34 != NULL) {
        pObj->mUnk18 = *pObj->mpUnk34;
        pObj->mUnk18.y += 2.0f;
    }

    // EGG::Vector3f adds nothing to nw4r::math::VEC3, so the view is the same
    // three floats.
    EGG::Vector3f out;
    s32 result = fn_8023198C(lbl_804BF768->mpUnk14, pObj->mUnk24,
                             (const EGG::Vector3f*)&pObj->mUnk18, &out);

    ((nw4r::lyt::Pane*)pObj->mpObjs[1])->SetVisible(result != 0);

    f32 limit = (f32)-EGG::Screen::GetSizeYMax() * 0.5f + 20.0f;

    if (out.y <= limit) {
        out.x *= limit / out.y;
        out.y = limit;
    }

    fn_8023191C(lbl_804BF768->mpUnk14, &out, &out);

    ((nw4r::lyt::Pane*)pObj->mpObjs[1])->SetTranslate(out);
    ((RPSysLayout*)pObj->mpObjs[0])->calc();
}
