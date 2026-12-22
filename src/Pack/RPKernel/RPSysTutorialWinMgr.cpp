#include <Pack/RPKernel.h>

#include <Pack/RPKernel/RPSysTutorialWinMgr.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

#include <egg/core.h>

extern "C" void* fn_801CFE90(void* pObj);
extern "C" void fn_801CFFE8(void* pObj);
extern "C" void fn_801CFD64(void* pObj, nw4r::lyt::Pane* pPane, f32 x,
                           f32 y);
extern "C" void fn_801D0044(void* pObj, EGG::Archive* pArchive,
                           EGG::Heap* pHeap);
extern "C" void fn_8019A158(RPSysTutorialWinMgr* pMgr);
extern "C" void fn_8019A268(RPSysTutorialWinMgr* pMgr);
extern "C" int fn_8019A458(RPSysTutorialWinMgr* pMgr, u8 showButton,
                          u16 autoCloseFrames);

extern "C" RPSysTutorialWinMgr* lbl_804BF560;

/**
 * @brief Resets the tutorial window state
 *
 * @param pMgr Tutorial window manager
 */
extern "C" void fn_8019A158(RPSysTutorialWinMgr* pMgr) {
    pMgr->mFlags = 0;
    pMgr->mUnk50 = 0;
    pMgr->mUnk54 = 1;
    pMgr->mUnk58 = 0;
    pMgr->mUnk5A = 0;
    pMgr->mUnk5C = 120;
    pMgr->mUnk5E = 0;
    pMgr->mUnk60 = 0;
    pMgr->mUnk62 = 0;
    pMgr->mUnk162 = 0;
    pMgr->mUnk264 = 0;
    pMgr->mUnk268 = 0;
    pMgr->mUnk26C = 0;
    pMgr->mUnk270 = 0;
    pMgr->mUnk274 = 0;
    pMgr->mUnk278 = 0;
    pMgr->mUnk27E = 1;

    if (pMgr->mpResAccessor != NULL) {
        for (int i = 0; i < 2; i++) {
            pMgr->mpLayout[i]->unbindAllAnmObj();
            pMgr->mpLayout[i]->bindAnmObj(pMgr->mpAnmObj[i][0]);
            pMgr->mpAnmObj[i][0]->restart();
            pMgr->mpAnmObj[i][0]->stop();
        }
        fn_801CFFE8(pMgr->mpUnk280);
    }
}

/**
 * @brief Loads the tutorial window resources
 *
 * @param pMgr Tutorial window manager
 */
extern "C" void fn_8019A268(RPSysTutorialWinMgr* pMgr) {
    if (pMgr->mpResAccessor != NULL) {
        return;
    }

    EGG::Heap* pHeap = RPSysSystem::instance()->getResourceHeap();
    pMgr->mpResAccessor = RPSysLytResAccessor::create(pHeap);
    EGG::Archive* pArchive =
        RPSysResourceManager::instance()->GetStaticLocalArchive();
    pMgr->mpResAccessor->mountArchive(
        RPSysResourceManager::GetFileFromArchive(pArchive, "messageWindow.arc"));

    pMgr->mpLayout[0] =
        RPSysLayout::create(pHeap, pMgr->mpResAccessor, "messageWindowB_00.brlyt");
    pMgr->mpLayout[1] =
        RPSysLayout::create(pHeap, pMgr->mpResAccessor, "messageWindowW_00.brlyt");
    pMgr->mpAnmObj[0][0] = pMgr->mpLayout[0]->createAnmObj(
        pHeap, pMgr->mpResAccessor, "messageWindowB_00_in_00.brlan");
    pMgr->mpAnmObj[0][1] = pMgr->mpLayout[0]->createAnmObj(
        pHeap, pMgr->mpResAccessor, "messageWindowB_00_out_00.brlan");
    pMgr->mpAnmObj[1][0] = pMgr->mpLayout[1]->createAnmObj(
        pHeap, pMgr->mpResAccessor, "messageWindowW_00_in_00.brlan");
    pMgr->mpAnmObj[1][1] = pMgr->mpLayout[1]->createAnmObj(
        pHeap, pMgr->mpResAccessor, "messageWindowW_00_out_00.brlan");
    pMgr->mpLayout[0]->bindAnmObj(pMgr->mpAnmObj[0][0]);
    pMgr->mpLayout[1]->bindAnmObj(pMgr->mpAnmObj[1][0]);

    for (int i = 0; i < 2; i++) {
        pMgr->mpPaneTexWind[i] =
            pMgr->mpLayout[i]->findPane("N_texWind_00");
        pMgr->mpPaneTwPosition[i][0] =
            pMgr->mpLayout[i]->findPane("N_twPosition_00");
        pMgr->mpPaneTwPosition[i][1] =
            pMgr->mpLayout[i]->findPane("N_twPosition_01");
        pMgr->mpPaneTwPosition[i][2] =
            pMgr->mpLayout[i]->findPane("N_twPosition_02");
        pMgr->mpTextBox[i] = pMgr->mpLayout[i]->findTextBox("T_message_00");
        pMgr->mUnk27C[i] = pMgr->mpTextBox[i]->getTextAlpha();
    }

    fn_801D0044(pMgr->mpUnk280, pArchive, pHeap);
}

/**
 * @brief Opens the tutorial window
 *
 * @param pMgr Tutorial window manager
 * @param showButton Whether to show the A button prompt
 * @param autoCloseFrames Frames to wait before closing automatically
 */
extern "C" int fn_8019A458(RPSysTutorialWinMgr* pMgr, u8 showButton,
                           u16 autoCloseFrames) {
    if (pMgr->mFlags == 0) {
        pMgr->mFlags |= 3;
        pMgr->mUnk27E = showButton;
        pMgr->mpLayout[pMgr->mUnk50]->unbindAllAnmObj();
        pMgr->mpLayout[pMgr->mUnk50]->bindAnmObj(
            pMgr->mpAnmObj[pMgr->mUnk50][0]);
        pMgr->mpAnmObj[pMgr->mUnk50][0]->restart();

        pMgr->mUnk58 = autoCloseFrames;
        pMgr->mUnk5A = 0;
        nw4r::math::VEC3 trans =
            pMgr->mpPaneTwPosition[pMgr->mUnk50][pMgr->mUnk54]->GetTranslate();
        pMgr->mpPaneTexWind[pMgr->mUnk50]->SetTranslate(trans);

        if (pMgr->mUnk27E) {
            fn_801CFD64(
                pMgr->mpUnk280,
                pMgr->mpLayout[pMgr->mUnk50]->findPane("N_ABuPosition_00"),
                0.0f, 0.0f);
        }

        pMgr->mUnk5E = 0;
        return 1;
    }

    return 0;
}

/**
 * @brief Constructor
 *
 * @param pHeap Heap the window resources are allocated from
 */
RPSysTutorialWinMgr::RPSysTutorialWinMgr(EGG::Heap* pHeap) : mpHeap(pHeap) {
    mFlags = 0;
    fn_8019A158(this);

    mpResAccessor = NULL;
    mpLayout[0] = NULL;
    mpAnmObj[0][0] = NULL;
    mpAnmObj[0][1] = NULL;
    mpPaneTexWind[0] = NULL;
    mpPaneTwPosition[0][0] = NULL;
    mpPaneTwPosition[0][1] = NULL;
    mpPaneTwPosition[0][2] = NULL;
    mpTextBox[0] = NULL;
    mUnk27C[0] = 0;

    mpLayout[1] = NULL;
    mpAnmObj[1][0] = NULL;
    mpAnmObj[1][1] = NULL;
    mpPaneTexWind[1] = NULL;
    mpPaneTwPosition[1][0] = NULL;
    mpPaneTwPosition[1][1] = NULL;
    mpPaneTwPosition[1][2] = NULL;
    mpTextBox[1] = NULL;
    mUnk27C[1] = 0;

    // TODO(fork): the 0x24-byte object this allocates has no type yet
    mpUnk280 = operator new(0x24, pHeap, 4);
}

/**
 * @brief Draws the windows of the tutorial
 *
 * @param pMgr Tutorial window manager
 */
extern "C" void fn_80199B48(RPSysTutorialWinMgr* pMgr) {
    if ((pMgr->mFlags & 1) && pMgr->mpResAccessor != NULL) {
        RPSysLayout* pLayout = pMgr->mpLayout[pMgr->mUnk50];
        pLayout->draw();

        fn_801CFE90(pMgr->mpUnk280);
    }
}

/**
 * @brief Advances the tutorial window state
 *
 * @param pMgr Tutorial window manager
 */
extern "C" int fn_8019A40C(RPSysTutorialWinMgr* pMgr) {
    if (pMgr->mFlags & 1) {
        if (pMgr->mFlags & 0x8) {
            pMgr->mFlags = 0;
            pMgr->mFlags |= 0x81;
            return 1;
        }
        if (pMgr->mUnk27E == 0) {
            pMgr->mUnk58 = 1;
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Resets the tutorial window to the specified window
 *
 * @param pMgr Tutorial window manager
 * @param window Window index
 * @param param Parameter of the window
 */
extern "C" void fn_8019A644(RPSysTutorialWinMgr* pMgr, u32 window, u32 param) {
    pMgr->mUnk50 = window;
    pMgr->mFlags = 0;
    pMgr->mUnk54 = param;
}

/**
 * @brief Opens or moves the tutorial window
 *
 * @param pMgr Tutorial window manager
 * @param x X position
 * @param y Y position
 * @param z Z position
 */
// TODO(fork): 98.50% registers: mFlags reload lands in r0 instead of r7
extern "C" int fn_8019A5CC(RPSysTutorialWinMgr* pMgr, u32 x, u32 y, u32 z) {
    if (!(pMgr->mFlags & 1)) {
        pMgr->mUnk264 = x;
        pMgr->mUnk58 = 0;
        pMgr->mUnk60 = 0;
        pMgr->mUnk268 = y;
        pMgr->mUnk26C = z;
        pMgr->mUnk270 = 0;
        pMgr->mUnk274 = 0;
        pMgr->mUnk278 = 0;
        return 1;
    }
    if (pMgr->mFlags & 0x8) {
        pMgr->mUnk58 = 0;
        pMgr->mFlags = (pMgr->getFlags() & ~0x8) | 0x40;
        pMgr->mUnk60 = 0;
        pMgr->mUnk270 = x;
        pMgr->mUnk274 = y;
        pMgr->mUnk278 = z;
        return 1;
    }
    return 0;
}

/**
 * @brief Creates the tutorial window manager
 *
 * @param pHeap Heap the manager and its resources are allocated from
 */
extern "C" void* fn_8019A658(EGG::Heap* pHeap) {
    if (lbl_804BF560 == NULL) {
        RPSysTutorialWinMgr* pMgr = new (pHeap) RPSysTutorialWinMgr(pHeap);
        lbl_804BF560 = pMgr;
        return pMgr;
    }
    return NULL;
}
