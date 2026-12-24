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
        RPUtlGameResourceMgr::instance()->getArchive(1), "miss.arc", NULL);

    pAccessor->mountArchive(pFile, NULL);
    mpObjs[0] = RPSysLayout::create(NULL, pAccessor, "miss_00.brlyt");
    mpObjs[1] = ((RPSysLayout*)mpObjs[0])->findPane("N_arrowPoint_00");
    mpObjs[2] = ((RPSysLayout*)mpObjs[0])->findTextBox("T_miss_00");
    mpObjs[3] = ((RPSysLayout*)mpObjs[0])->findTextBox("T_miss_01");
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
        pObj->mpPool->Release(pObj);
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
