#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80221664.h>
#include <Pack/RPSports/RPTnsScene/RPTnsRandom.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024846C.h>
#include <Pack/RPSports/RPTnsScene/RPTnsScene.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>
#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPKernel/RPSysLytPicture.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpDrawPathDOF.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <egg/math.h>
#include <nw4r/math.h>
#include <revolution/MTX.h>
#include <math.h>

//! Name table copied by fn_8024A384 (fabricated)
struct RPNameTable4 {
    const char* names[4]; // at 0x0
};

//! Name table copied by fn_8024A384 (fabricated)
struct RPNameTable11 {
    const char* names[11]; // at 0x0
};

extern "C" RPNameTable4 lbl_8038C670;
extern "C" RPNameTable11 lbl_8038C680;
extern "C" const char* lbl_804C30E8;
extern "C" const char* lbl_804C30EC;
extern "C" char lbl_8038C6AC[];

extern "C" void fn_8024A384(Unk803C4E7C* pObj) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    pAccessor->mountArchive(
        RPSysResourceManager::GetFileFromArchive(
            RPUtlGameResourceMgr::instance()->getArchive(1),
            lbl_8038C6AC + 0x113, NULL),
        NULL);
    pObj->mpLayout =
        RPSysLayout::create(NULL, pAccessor, lbl_8038C6AC + 0x11E);

    RPNameTable4 anmNames = lbl_8038C670;
    s32 i = 3;
    do {
        pObj->mpAnm[i] =
            pObj->mpLayout->createAnmObj(NULL, pAccessor, anmNames.names[i]);
    } while (--i >= 0);

    RPNameTable11 paneNames = lbl_8038C680;
    i = 0xA;
    do {
        pObj->mpPane[i] = pObj->mpLayout->findPane(paneNames.names[i]);
    } while (--i >= 0);

    const char* textNames[2] = {lbl_804C30E8, lbl_804C30EC};
    i = 1;
    do {
        pObj->mpText[i] = pObj->mpLayout->findTextBox(textNames[i]);
    } while (--i >= 0);
}

extern "C" {
class RPTnsSndObject;

/**
 * @brief Child object held in the pointer array
 */
struct UnkChild8024846C {
    u32 field_0x00;              // offset 0x0, size 0x4
    u8 pad_04[0x4C];             // offset 0x4, size 0x4C
    s32 field_0x50;              // offset 0x50, size 0x4
    RPTnsSndObject* field_0x54;  // offset 0x54, size 0x4
    u32 field_0x58;              // offset 0x58, size 0x4
    u8* field_0x5C;              // offset 0x5C, size 0x4
};
extern "C" void fn_8024002C(Unk803C4E7C* pChild);
extern "C" void fn_80240074(Unk803C4E7C* pChild);
extern "C" void fn_80240090(Unk803C4E7C* pChild);

/**
 * @brief Clears the low bit of four child flags
 */
void fn_802499F8(Unk803C4E58* pObj) {
    Unk803C4E7C** ppEntry = &pObj->mppChildren[1];
    s32 i = 3;

    pObj->mUnk18 = 0;
    do {
        ppEntry[2]->mFlags &= ~1;
        ppEntry--;
    } while ((i -= 1) >= 0);
}

/**
 * @brief Releases four children
 */
void fn_80249CD4(Unk803C4E58* pObj) {
    Unk803C4E7C** ppEntry = &pObj->mppChildren[1];
    s32 i = 3;

    pObj->mUnk18 = 0;
    do {
        fn_80240074(ppEntry[2]);
        i--;
        ppEntry--;
    } while (i >= 0);
}

/**
 * @brief Releases four children
 */
void fn_80249D24(Unk803C4E58* pObj) {
    Unk803C4E7C** ppEntry = &pObj->mppChildren[1];
    s32 i = 3;

    do {
        fn_80240090(ppEntry[2]);
        i--;
        ppEntry--;
    } while (i >= 0);
}

extern "C" void fn_802400A4(void* pObj);
extern "C" u32 lbl_803C4E58[];
extern "C" u32 lbl_803C4E7C[];

struct UnkChildren8024846C {
    u8 pad_00[0x8];
    UnkChild8024846C* mpChildren[4];
};

/**
 * @brief Allocates one child of 0x60 bytes
 */
static inline UnkChild8024846C* createChild() {
    UnkChild8024846C* pChild = (UnkChild8024846C*)::operator new(0x60);
    if (pChild != NULL) {
        fn_802400A4(pChild);
        pChild->field_0x00 = (u32)lbl_803C4E7C;
        pChild->field_0x58 = 0;
    }
    return pChild;
}

/**
 * @brief Constructor: four children of 0x60 bytes, stored back to front
 */
// TODO(fork): 93.72% unpairable name: retail's bytes are a member constructor's
// (base-ctor call, vptr store, child loop) and that spelling is byte-identical
// (36/36 instructions), but a constructor emits its own mangled symbol
// and cannot pair under this placeholder name; the rename also needs the caller
// in RPTns_8023F968.cpp updated, which is outside this batch's Files. Every
// free-function spelling tried folds the child store into a walking pointer
// where retail recomputes base + offset in r3 (batches 367, 462).
void* fn_80249D6C(Unk8024846C* pObj) {
    fn_802400A4(pObj);
    pObj->field_0x00 = (u32)lbl_803C4E58;

    for (s32 i = 3; i >= 0; i--) {
        UnkChild8024846C* pChild = createChild();
        ((UnkChildren8024846C*)pObj)->mpChildren[i] = pChild;
        pChild->field_0x5C = (u8*)pObj;
    }

    pObj->field_0x1C.s = 1;
    return pObj;
}

/**
 * @brief Counts down the value at 0x18 and releases four children
 */
void fn_80249C74(Unk803C4E58* pObj) {
    s32 count = --pObj->mUnk18;
    if (count < 0) {
        pObj->mUnk18 = 0;
    }

    Unk803C4E7C** ppEntry = &pObj->mppChildren[1];
    s32 i = 3;
    do {
        fn_8024002C(ppEntry[2]);
        i--;
        ppEntry--;
    } while (i >= 0);
}

/**
 * @brief Destroys and optionally frees an object
 */
void* fn_8024A514(Unk803C4E58* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The head destructor checks the pointer again before the base one
        pObj->UnkDebugHead::~UnkDebugHead();

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys and optionally frees an object
 */
void* fn_8024A570(Unk803C4E7C* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The head destructor checks the pointer again before the base one
        pObj->UnkDebugHead::~UnkDebugHead();

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

extern s32 sTVMode__Q23EGG6Screen;

extern "C" s32 fn_8023198C(void* pMgr, s32 index, const EGG::Vector3f* pSrc,
                           EGG::Vector3f* pDst);
extern "C" void fn_8023191C(void* pMgr, const EGG::Vector3f* pSrc,
                            EGG::Vector3f* pDst);


extern "C" u32 fn_8021CB1C(RPTnsSndObject* pObj);

// Declarations of functions defined in other units, used by fn_80249DFC
extern "C" void* fn_80220994(void* pObj, s32 index);
extern "C" void fn_801AF40C(void);

// Declarations of data defined in other units, used by fn_80249DFC
extern "C" u8 lbl_804C30F0;
extern "C" u8 lbl_804C30F1;
extern "C" u8 lbl_804C30F2;
extern "C" u8 lbl_804C30F3;

/**
 * @brief Draws the player's layout and Mii icon
 *
 * @param pObj Player widget
 */
extern "C" void fn_80249DFC(Unk803C4E7C* pObj) {
    int flag = 0;
    u32 flags = pObj->mFlags;

    if (!(flags & 2)) {
        if (flags & 4) {
            flag = 1;
        }
    }

    if (flag) {
        return;
    }

    pObj->mpLayout->draw();

    if (pObj->mpPane[0]->IsVisible()) {
        GXColor color = {lbl_804C30F0, lbl_804C30F1, lbl_804C30F2,
                         lbl_804C30F3};
        color.a = pObj->mpPane[1]->GetGlbAlpha();

        nw4r::lyt::Pane* pPane = pObj->mpPane[10];
        RPSysKokeshiIcon* pIcon = (RPSysKokeshiIcon*)fn_80220994(
            lbl_804BF768->GetPlayerObjects(), pObj->mUnk54->mUnk40);
        RPSysLayout::drawKokeshiIcon(RPGrpRenderer::GetCurrentScreen(),
                                     pPane, pIcon, color);
    }

    fn_801AF40C();
}

/**
 * @brief Copies the reference sound objects' ids into this object's children
 *
 * @param pObj Training player record
 */
extern "C" void fn_80249A28(Unk803C4E58* pObj) {
    if (pObj->mUnk18 > 0) {
        return;
    }

    Unk803C40A8* pSounds = lbl_804BF768->GetPlayerObjects();
    RPTnsSndObject* pSound;

    if (lbl_804BF768->mpUnk14->mUnk20 != 0) {
        RPTnsSndObject** ppSound = &pSounds->mpSndObjects[2];
        Unk803C4E7C** ppChild = &pObj->mppChildren[1];
        s32 i = 3;
        do {
            pSound = ppSound[1];
            ppChild[2]->Bind(fn_8021CB1C(pSound), pSound);
            ppSound--;
            ppChild--;
        } while (--i >= 0);
    } else {
        s32 i = 3;
        do {
            pObj->mppChildren[i]->Bind(0, pSounds->mpSndObjects[i]);
        } while (--i >= 0);
    }
}

// TODO(fork): 99.99% registers: only the pane walk's address differs. Retail
// anchors it at 0xc of the object (the animation array) and reads the pane at
// displacement 0x24, this body anchors it at the pane array itself and reads it
// at 0.0; the pointer, index, entry walk, message pointer and the frame match.
/**
 * @brief Binds the player animation to its pane and syncs the player UI
 */
void fn_80249EC4(Unk803C4E7C* pObj) {
    pObj->mpLayout->unbindAllAnmObj();

    if (pObj->mFlags & 1) {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[2], pObj->mpPane[1], true);
        if (!(pObj->mFlags & 2)) {
            pObj->mFlags = (pObj->mFlags | 2) & ~4;
            pObj->mpAnm[2]->restart();
        } else if (pObj->mpAnm[2]->isFinished()) {
            pObj->mFlags |= 4;
        } else {
            pObj->mFlags &= ~4;
        }
    } else {
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[3], pObj->mpPane[1], true);

        bool skip = !(pObj->mFlags & 2) && (pObj->mFlags & 4);
        if (skip) {
            return;
        }
        if (pObj->mFlags & 2) {
            pObj->mFlags &= ~6;
            pObj->mpAnm[3]->restart();
        } else if (pObj->mpAnm[3]->isFinished()) {
            pObj->mFlags |= 4;
        } else {
            pObj->mFlags &= ~4;
        }
    }

    EGG::Vector3f vec = pObj->mUnk54->mVec44;
    vec.y += 6.5f;

    EGG::Vector3f out;
    s32 player;
    RPSysMessage* pMsg;
    s32 result = fn_8023198C(lbl_804BF768->mpUnk14,
                             pObj->mUnk50, &vec, &out);
    fn_8023191C(lbl_804BF768->mpUnk14, &out, &out);

    out.y += -35.0f;

    if (pObj->mpUnk5C->mUnk1C != 0) {
        f32 limit = (sTVMode__Q23EGG6Screen == 1) ? 217.0f
                                                  : 195.0f;
        if (out.x > limit) {
            out.x = limit;
        } else if (out.x < -limit) {
            out.x = -limit;
        }

        if (lbl_804BF768->mpUnk14->mUnk20 != 0) {
            f32 limit2 = (sTVMode__Q23EGG6Screen == 1) ? 64.0f
                                                       : 87.0f;
            if (pObj->mUnk50 == 0) {
                if (out.x > -limit2) {
                    out.x = -limit2;
                }
            } else if (out.x < limit2) {
                out.x = limit2;
            }
        }
        pObj->mpPane[0]->SetVisible(true);
    } else {
        pObj->mpPane[0]->SetVisible(result != 0);
    }
    pObj->mpPane[0]->SetTranslate(out);

    player = pObj->mUnk54->mpEntry38->mPlayerIndex;
    if (player < 0) {
        pObj->mpPane[6]->SetVisible(false);
    } else {
        pObj->mpPane[6]->SetVisible(true);
        nw4r::lyt::Pane** ppPane = pObj->mpPane + 5;
        for (s32 i = 3; i >= 0; i--) {
            if (EGG::CoreControllerMgr::instance()
                    ->getNthController(player)
                    ->getChannelID() == i) {
                RPSysLayout::bindAnmObjToPane(pObj->mpAnm[1], *ppPane, true);
            } else {
                RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], *ppPane, true);
            }
            ppPane--;
        }
    }

    if (player >= 0) {
        RPSysLayout::castToPicture(pObj->mpPane[7])->applyPlayerColor(player);
        RPSysLayout::castToPicture(pObj->mpPane[8])->applyPlayerColor(player);
        RPSysLayout::castToPicture(pObj->mpPane[9])->applyPlayerColor(player);
    } else {
        RPSysLayout::castToPicture(pObj->mpPane[7])->applyCpuColor();
        RPSysLayout::castToPicture(pObj->mpPane[8])->applyCpuColor();
        RPSysLayout::castToPicture(pObj->mpPane[9])->applyCpuColor();
    }

    pMsg = lbl_804BF768->mpMessage;
    pObj->mpText[0]->setMessage(pMsg, 0x529E, 0, 1,
                               pObj->mUnk54->mpEntry38->mMessageArg);
    pObj->mpText[1]->setMessage(pMsg, 0x529E, 0, 1,
                               pObj->mUnk54->mpEntry38->mMessageArg);

    pObj->mpLayout->calc();
}

/**
 * @brief Plays the animation at its last frame
 */
void fn_8024A304(Unk803C4E7C* pObj) {
    pObj->mUnk50 = 0;
    pObj->mUnk54 = 0;
    pObj->mFlags = 4;
    pObj->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pObj->mpAnm[3], pObj->mpPane[1], true);

    RPSysLytAnmObj* pAnmObj = pObj->mpAnm[3];
    pAnmObj->play((s16)(pAnmObj->getFrameMax() - 1.0f));
}

} // extern "C"

// Declarations of data used by fn_80249B08
extern "C" void fn_80240008(Unk803C4E7C* pChild);

/**
 * @brief One entry of fn_80249B08's distance table
 *
 * fabricated: name and body; the record is a stack local in the binary.
 */
struct Unk80249B08Entry {
    s32 mId;   // at 0x0
    f32 mDist; // at 0x4
};

/**
 * @brief Sorts the four children by distance and updates them
 *
 * The distance is measured along the third row of the current scene actor's
 * rotation to the player's position in the player-select state.
 *
 * @param pObj Training player record
 */
// TODO(fork): 99.43% registers: retail keeps the child walk in r7 and the
// player-select state in r5, this body has them swapped, and retail steps the
// child walk before the table walk in the loop tail. Declaring the state, the
// child walk or the table walk as a named local scores lower, as do the pointer
// and index loop forms, both branch directions and a named distance.
extern "C" void fn_80249B08(Unk803C4E58* pObj) {
    Unk80249B08Entry entries[4];
    f32 noDist = 0.0f;

    s32 i = 3;
    do {
        Unk803C4E7C* pChild = pObj->mppChildren[i];
        entries[i].mId = i;
        if (pChild->mUnk54 == NULL) {
            entries[i].mDist = noDist;
        } else {
            Unk803C42A8* pActor = lbl_804BF768->mpUnk14->mpUnk18->mpCurrent;

            nw4r::math::VEC3 diff;
            nw4r::math::VEC3Sub(&diff, &pActor->mPos,
                                &pChild->mUnk54->mVec44);
            entries[i].mDist = pActor->mRot.m[2][0] * diff.x +
                               pActor->mRot.m[2][1] * diff.y +
                               pActor->mRot.m[2][2] * diff.z;
        }
    } while (--i >= 0);

    i = 3;
    do {
        s32 j = i - 1;
        do {
            if (entries[i].mDist < entries[j].mDist) {
                Unk80249B08Entry tmp = entries[i];
                entries[i] = entries[j];
                entries[j] = tmp;
            }
        } while (--j >= 0);
    } while (--i >= 1);

    i = 3;
    do {
        fn_80240008(pObj->mppChildren[entries[i].mId]);
    } while (--i >= 0);
}
