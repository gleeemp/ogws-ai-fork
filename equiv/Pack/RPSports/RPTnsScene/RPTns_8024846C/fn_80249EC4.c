#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8024846C.h>
#include <Pack/RPKernel/RPSysLytPicture.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>

//! Sub-object at +0x14 of the manager, as fn_80249EC4 sees it
//!
//! fabricated: name and body; the fields are the ones the function reads.
struct Unk8023198CMgr {
    u8 pad00[0x20]; // at 0x0
    s32 mUnk20;     // at 0x20
};

//! Manager at lbl_804BF768, as fn_80249EC4 sees it
//!
//! fabricated: name and body; the fields are the ones the function reads.
struct Unk804BF768Mgr {
    u8 pad00[0x14];              // at 0x0
    Unk8023198CMgr* mpUnk14;     // at 0x14
    u8 pad18[0x34 - 0x18];       // at 0x18
    RPSysMessage* mpUnk34;       // at 0x34
};

extern void* lbl_804BF768;
extern "C" s32 sTVMode__Q23EGG6Screen;

extern "C" const f32 lbl_804C30F8;
extern "C" const f32 lbl_804C30FC;
extern "C" const f32 lbl_804C3100;
extern "C" const f32 lbl_804C3104;
extern "C" const f32 lbl_804C3108;
extern "C" const f32 lbl_804C310C;

extern "C" s32 fn_8023198C(void* pMgr, s32 index, const EGG::Vector3f* pSrc,
                           EGG::Vector3f* pDst);
extern "C" void fn_8023191C(void* pMgr, const EGG::Vector3f* pSrc,
                            EGG::Vector3f* pDst);

/**
 * @brief Binds the player animation to its pane and syncs the player UI
 */
extern "C" void fn_80249EC4(Unk803C4E7C* pObj) {
    pObj->mpLayout->unbindAllAnmObj();

    if (pObj->mFlags & 1) {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm14, pObj->mpPane, true);

        if (!(pObj->mFlags & 2)) {
            pObj->mFlags = (pObj->mFlags | 2) & ~4;
            pObj->mpAnm14->restart();
        } else if (pObj->mpAnm14->isFinished()) {
            pObj->mFlags |= 4;
        } else {
            pObj->mFlags &= ~4;
        }
    } else {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj, pObj->mpPane, true);

        if (!(pObj->mFlags & 2) && (pObj->mFlags & 4)) {
            return;
        }

        if (pObj->mFlags & 2) {
            pObj->mFlags &= ~6;
            pObj->mpAnmObj->restart();
        } else if (pObj->mpAnmObj->isFinished()) {
            pObj->mFlags |= 4;
        } else {
            pObj->mFlags &= ~4;
        }
    }

    Unk804BF768Mgr* pMgr = (Unk804BF768Mgr*)lbl_804BF768;
    Unk8023198CMgr* pCtlMgr = pMgr->mpUnk14;

    EGG::Vector3f pos = pObj->mUnk54->mVec44;
    pos.y += lbl_804C30F8;

    EGG::Vector3f out;
    s32 result = fn_8023198C(pCtlMgr, pObj->mUnk50, &pos, &out);
    fn_8023191C(pCtlMgr, &out, &out);

    out.y += lbl_804C30FC;

    if (pObj->mpUnk5C->mUnk1C != 0) {
        f32 limit = (sTVMode__Q23EGG6Screen == 1) ? lbl_804C3100
                                                  : lbl_804C3104;
        if (out.x > limit) {
            out.x = limit;
        } else if (out.x < -limit) {
            out.x = -limit;
        }

        if (pCtlMgr->mUnk20 != 0) {
            f32 limit2 = (sTVMode__Q23EGG6Screen == 1) ? lbl_804C3108
                                                       : lbl_804C310C;
            if (pObj->mUnk50 == 0) {
                if (out.x > -limit2) {
                    out.x = -limit2;
                }
            } else if (out.x < limit2) {
                out.x = limit2;
            }
        }

        pObj->mpPane1C->SetVisible(true);
    } else {
        pObj->mpPane1C->SetVisible(result != 0);
    }
    pObj->mpPane1C->SetTranslate(out);

    s32 player = pObj->mUnk54->mpEntry38->mPlayerIndex;
    if (player < 0) {
        pObj->mpPane34->SetVisible(false);
    } else {
        pObj->mpPane34->SetVisible(true);
        for (s32 i = 3; i >= 0; i--) {
            if (EGG::CoreControllerMgr::instance()
                    ->getNthController(player)
                    ->getChannelID() == i) {
                RPSysLayout::bindAnmObjToPane(pObj->mpAnm10, pObj->mpPane24[i],
                                              true);
            } else {
                RPSysLayout::bindAnmObjToPane(pObj->mpAnm0C, pObj->mpPane24[i],
                                              true);
            }
        }
    }

    if (player >= 0) {
        RPSysLayout::castToPicture(pObj->mpPane38)->applyPlayerColor(player);
        RPSysLayout::castToPicture(pObj->mpPane3C)->applyPlayerColor(player);
        RPSysLayout::castToPicture(pObj->mpPane40)->applyPlayerColor(player);
    } else {
        RPSysLayout::castToPicture(pObj->mpPane38)->applyCpuColor();
        RPSysLayout::castToPicture(pObj->mpPane3C)->applyCpuColor();
        RPSysLayout::castToPicture(pObj->mpPane40)->applyCpuColor();
    }

    RPSysMessage* pMsg = pMgr->mpUnk34;
    pObj->mpText48->setMessage(pMsg, 0x529E, 0, 1,
                               pObj->mUnk54->mpEntry38->mMessageArg);
    pObj->mpText4C->setMessage(pMsg, 0x529E, 0, 1,
                               pObj->mUnk54->mpEntry38->mMessageArg);

    pObj->mpLayout->calc();
}
