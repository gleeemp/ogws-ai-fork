#include <Pack/RPAudio.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsObj.h>
#include <Pack/RPSystem/RPSysNunchukCheckScene.h>

// Extern Functions
extern "C" void* fn_801D13BC(void* pButton, s32 player);
extern "C" void fn_801D0D24(void* pButton);
extern "C" void fn_801D0D44(void* pButton);
extern "C" void fn_801D0D5C(void* pButton, s32 player);
extern "C" s32 fn_801D0DB4(void* pButton, f32* pPos);
extern "C" s32 fn_801D0D90(RPUtlLytBase* pButton);
extern "C" void fn_801E05A8(RPSportsObj* pObj, s32 arg1, s32 arg2);
extern "C" void fn_801E2C8C(RPSysNunchukCheckLyt* pLyt, u16 index,
                            RPSysLytResAccessor* pAccessor,
                            RPSysLayout* pLayout, RPSysMessage* pMessage);
extern "C" void fn_801E333C(RPSysNunchukCheckScene* pObj) DECOMP_DONT_INLINE;
extern "C" void fn_801E3440(RPSysNunchukCheckScene* pObj) DECOMP_DONT_INLINE;
extern "C" void fn_801E34B4() DECOMP_DONT_INLINE;
extern "C" void fn_801E3578(RPSysNunchukCheckScene* pObj);
extern "C" void fn_801E3760(RPSysNunchukCheckScene* pObj);
extern "C" void fn_801E3A5C(RPSysNunchukCheckScene* pObj);
extern "C" void fn_801AF454(RPGrpRenderer* pRenderer);
extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, s32 view,
                            RPGrpScreen* pScreen);
extern "C" void* fn_801DF848(void* pLyt);
extern "C" void fn_801D0D78(RPUtlLytBase* pButton);
extern "C" s32 fn_801D0E44(RPUtlLytBase* pButton);

// Extern Data
extern u8 lbl_804BF615;
extern s32 lbl_804BDC0C;
extern RPSysSystemWinMgr* lbl_804BF5A0;
const char* lbl_804BDC98 = "nunchukCheck.arc";
const char* lbl_804BDC9C = "nunchukCheck_00.brlyt";
const char* lbl_804BDCA0[2] = {
    "N_nunchuk_01",
    "N_nunchuk_00",
};
const char* lbl_804BDCA8[2] = {
    "T_nunchuk_00",
    "T_nunchuk_01",
};
extern u16 lbl_804C1EA0[2];
extern char lbl_80386558[];

/**
 * @brief Name table of the nunchuk check layout (fabricated)
 */
struct Unk803C2150NameTable {
    const char* mPaneNames[4][7];    // at 0x0
    const char* mAnmNames[8];        // at 0x70
    const char* mPictureNames[4][2]; // at 0x90
    const char* mTitleNames[4];      // at 0xB0
    const char* mMessageNames[4];    // at 0xC0
};
extern Unk803C2150NameTable lbl_803C2150;

/**
 * @brief Sports menu state object read by this unit
 * @details Its owning unit is not decompiled, so the fields are named by
 * offset.
 */
struct RPSportsMenuState {
    char unk00[0x4 - 0x0]; // at 0x0
    s32 mUnk04;            // at 0x4
    s32 mUnk08;            // at 0x8
};

extern RPSportsMenuState* lbl_804BF708;

/**
 * @brief Creates the sports object shared by the sport scenes
 *
 * @param pObj Object
 * @param pMenuFrame Menu frame
 * @param pUnk30 Unknown layout object
 * @param pUnk34 Unknown layout object
 * @param pKokeshiMgr Mii manager
 */
extern "C" void* fn_801E2C0C(RPSportsObj* pObj, UnkLytMenuFrame* pMenuFrame,
                             RPUtlLytBase* pUnk30, RPUtlLytBase* pUnk34,
                             RPSysMenuKokeshiMgr* pKokeshiMgr) {
    pObj->mpMessage = NULL;
    pObj->mState = -1;
    pObj->mpKokeshiMgr = pKokeshiMgr;
    pObj->mpMenuFrame = pMenuFrame;
    pObj->mpUnk30 = pUnk30;
    pObj->mpUnk34 = pUnk34;
    pObj->mpEntries = new RPSportsObjEntry[6];

    void* pLyt = ::operator new(0x100);

    if (pLyt != NULL) {
        pLyt = fn_801DF848(pLyt);
    }

    pObj->mpPlayerSelect = (RPUtlLytBase*)pLyt;
    fn_801E05A8(pObj, 0, 0);
    return pObj;
}

// TODO(fork): 89.67% registers: the name-table base and its loop pointers take
// different callee-saved registers than retail (base r27 against r26, the
// offset r26 against r25); the loop bodies, call set and frame already agree.
/**
 * @brief Creates the layout objects of one player's nunchuk check display
 *
 * @param pLyt Per-player layout
 * @param index Player index
 * @param pAccessor Layout resource accessor
 * @param pLayout Scene layout
 * @param pMessage Message shown in the text box
 */
extern "C" void fn_801E2C8C(RPSysNunchukCheckLyt* pLyt, u16 index,
                            RPSysLytResAccessor* pAccessor,
                            RPSysLayout* pLayout, RPSysMessage* pMessage) {
    const char* const* pAnmNames = lbl_803C2150.mAnmNames;

    pLyt->mpLayout = pLayout;
    pLyt->mpMessage = pMessage;

    Unk803C2150NameTable& names = lbl_803C2150;

    for (u16 i = 0; i < 8; i++) {
        pLyt->mpAnmObjs[i] =
            pLayout->createAnmObj(NULL, pAccessor, pAnmNames[i]);
    }

    for (u16 i = 0; i < 7; i++) {
        pLyt->mpPanes[i] = pLayout->findPane(names.mPaneNames[index][i]);
    }

    const char* const* pPictureNames = names.mPictureNames[index];
    for (u16 i = 0; i < 2; i++) {
        pLyt->mpPictures[i] = pLayout->findPicture(pPictureNames[i]);
        pLyt->mpPictures[i]->applyPlayerColor(index);
    }

    RPSysLytTextBox* pTextBox =
        pLyt->mpLayout->findTextBox(names.mMessageNames[index]);
    pTextBox->setMessage(pMessage, 0x367, 0, 0);
    pLyt->mpTextBox = pLayout->findTextBox(names.mTitleNames[index]);
}

/**
 * @brief Fades the active cursor
 */
void RPSysNunchukCheckScene::Exit() {
    RPSysCursorDrawMgr::instance()->fadeActiveCursor();
}

/**
 * @brief Updates the nunchuk check scene
 */
void RPSysNunchukCheckScene::Calculate() {
    switch (mState) {
    case 0:
        fn_801E3A5C(this);
        break;
    case 5:
        fn_801E3440(this);
        break;
    case 3:
        fn_801E34B4();
        break;
    }

    if (isSceneDisplay()) {
        switch (mState) {
        case 1:
            fn_801E3760(this);
            fn_801E333C(this);
            break;
        case 2:
            if (mUnk5C == 0) {
                mState = 3;
            } else if (mUnk5C > 0) {
                mUnk5C--;
            }
            break;
        case 4:
            if (fn_801D0D90(mpButton) != 0) {
                mState = 5;
            }
            break;
        case 6:
            lbl_804BF5A0->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT,
                                          0x1B59, mpNunchukMessage, 0);
            lbl_804BF5A0->setCursors();
            mState = 7;
            break;
        case 7:
            switch (lbl_804BF5A0->getResult()) {
            case RPSysSystemWinMgr::RESULT_YES:
                mState = 8;
                break;
            case RPSysSystemWinMgr::RESULT_NO:
                mState = 1;
                break;
            }
            break;
        case 8:
            lbl_804BF5A0->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT,
                                          0x1B5A, mpNunchukMessage, 0);
            lbl_804BF5A0->setCursors();
            mState = 9;
            break;
        case 9:
            if (lbl_804BF5A0->getResult() != RPSysSystemWinMgr::RESULT_WAIT) {
                RPSysSceneCreator::instance()->changeSceneAfterFade(
                    RPSysSceneCreator::ESceneID_RPSportsMainScene, false);
            }
            break;
        }
    }

    mpButton->calc();

    RPSysNunchukCheckLyt* pLyt;

    for (u8 i = 0; i < 4; i++) {
        pLyt = mpLyts[i];

        if (pLyt->mUnk00 == 0) {
            continue;
        }

        if (pLyt->mUnk04 > 0) {
            pLyt->mUnk04--;
        } else if (pLyt->mUnk04 == 0) {
            if (pLyt->mUnk08 == pLyt->mUnk09) {
                continue;
            }

            pLyt->mUnk09 = pLyt->mUnk08;

            RPSysLytAnmObj* pAnm;
            nw4r::lyt::Pane* pPane;

            if (pLyt->mUnk08 != 0) {
                pAnm = pLyt->mpAnmObjs[0];
                pPane = pLyt->mpPanes[1];

                pLyt->mpLayout->unbindAnmObj(pAnm);
                pAnm->mFrameCtrl.setPlayMode(
                    RPSysFrameCtrl::EPlayMode_OneTime);
                pAnm->mFrameCtrl.restart();
                RPSysLayout::forceBindAnmObjToPane(pAnm, pPane, true);
                pLyt->mUnk04 = pAnm->getFrameCtrl().mEndFrame -
                               pAnm->getFrameCtrl().mStartFrame;

                pAnm = pLyt->mpAnmObjs[1];
                pPane = pLyt->mpPanes[2];

                pLyt->mpLayout->unbindAnmObj(pAnm);
                pAnm->mFrameCtrl.setPlayMode(
                    RPSysFrameCtrl::EPlayMode_OneTime);
                pAnm->mFrameCtrl.restart();
                RPSysLayout::forceBindAnmObjToPane(pAnm, pPane, true);
            } else {
                pAnm = pLyt->mpAnmObjs[2];
                pPane = pLyt->mpPanes[1];

                pLyt->mpLayout->unbindAnmObj(pAnm);
                pAnm->mFrameCtrl.setPlayMode(
                    RPSysFrameCtrl::EPlayMode_OneTime);
                pAnm->mFrameCtrl.restart();
                RPSysLayout::forceBindAnmObjToPane(pAnm, pPane, true);
                pLyt->mUnk04 = pAnm->getFrameCtrl().mEndFrame -
                               pAnm->getFrameCtrl().mStartFrame;

                pAnm = pLyt->mpAnmObjs[3];
                pPane = pLyt->mpPanes[2];

                pLyt->mpLayout->unbindAnmObj(pAnm);
                pAnm->mFrameCtrl.setPlayMode(
                    RPSysFrameCtrl::EPlayMode_OneTime);
                pAnm->mFrameCtrl.restart();
                RPSysLayout::forceBindAnmObjToPane(pAnm, pPane, true);
            }

            {
                pAnm = pLyt->mpAnmObjs[4];
                s32 frame = pLyt->mUnk01;
                pPane = pLyt->mpPanes[3];

                pLyt->mpLayout->unbindAnmObj(pAnm);
                pAnm->init(frame, frame, RPSysFrameCtrl::EPlayMode_OneTime);
                pAnm->stop();
                RPSysLayout::forceBindAnmObjToPane(pAnm, pPane, true);
            }

            {
                nw4r::lyt::Pane* pPane;
                RPSysLytAnmObj* pAnm;
                s32 frame;

                pAnm = pLyt->mpAnmObjs[5];
                frame = pLyt->mUnk01;
                pPane = pLyt->mpPanes[4];

                pLyt->mpLayout->unbindAnmObj(pAnm);
                pAnm->init(frame, frame, RPSysFrameCtrl::EPlayMode_OneTime);
                pAnm->stop();
                RPSysLayout::forceBindAnmObjToPane(pAnm, pPane, true);
            }

            {
                nw4r::lyt::Pane* pPane;
                RPSysLytAnmObj* pAnm;
                s32 frame;

                pAnm = pLyt->mpAnmObjs[6];
                frame = pLyt->mUnk01;
                pPane = pLyt->mpPanes[5];

                pLyt->mpLayout->unbindAnmObj(pAnm);
                pAnm->init(frame, frame, RPSysFrameCtrl::EPlayMode_OneTime);
                pAnm->stop();
                RPSysLayout::forceBindAnmObjToPane(pAnm, pPane, true);
            }

            {
                nw4r::lyt::Pane* pPane;
                RPSysLytAnmObj* pAnm;
                s32 frame;

                pAnm = pLyt->mpAnmObjs[7];
                frame = pLyt->mUnk01;
                pPane = pLyt->mpPanes[6];

                pLyt->mpLayout->unbindAnmObj(pAnm);
                pAnm->init(frame, frame, RPSysFrameCtrl::EPlayMode_OneTime);
                pAnm->stop();
                RPSysLayout::forceBindAnmObjToPane(pAnm, pPane, true);
            }
        }
    }

    mpLayout->calc();
}

/**
 * @brief Gets the sport ID of the specified scene
 *
 * @param sceneID Scene ID
 */
extern "C" s32 fn_801E325C(RPSysNunchukCheckScene*, s32 sceneID) {
    switch (sceneID) {
    case RPSysSceneCreator::ESceneID_RPBsbScene:
        return RPSysSceneCreator::ESportID_Bsb;
    case RPSysSceneCreator::ESceneID_RPTnsScene:
        return RPSysSceneCreator::ESportID_Tns;
    case RPSysSceneCreator::ESceneID_RPGolScene:
    case RPSysSceneCreator::ESceneID_RPGolCourseSelectScene:
        return RPSysSceneCreator::ESportID_Gol;
    case RPSysSceneCreator::ESceneID_RPBoxScene:
        return RPSysSceneCreator::ESportID_Box;
    case RPSysSceneCreator::ESceneID_RPBowScene:
        return RPSysSceneCreator::ESportID_Bow;
    default:
        return -1;
    }
}

/**
 * @brief Tests whether the queued scene is the boxing scene
 */
extern "C" s32 fn_801E32B0() {
    if (lbl_804BF708->mUnk08 == 2) {
        s32 sportID =
            RPSysQueuedScene::instance()->getNextSceneID();

        switch (sportID) {
        case RPSysSceneCreator::ESceneID_RPBsbScene:
            sportID = RPSysSceneCreator::ESportID_Bsb;
            break;
        case RPSysSceneCreator::ESceneID_RPTnsScene:
            sportID = RPSysSceneCreator::ESportID_Tns;
            break;
        case RPSysSceneCreator::ESceneID_RPGolScene:
        case RPSysSceneCreator::ESceneID_RPGolCourseSelectScene:
            sportID = RPSysSceneCreator::ESportID_Gol;
            break;
        case RPSysSceneCreator::ESceneID_RPBoxScene:
            sportID = RPSysSceneCreator::ESportID_Box;
            break;
        case RPSysSceneCreator::ESceneID_RPBowScene:
            sportID = RPSysSceneCreator::ESportID_Bow;
            break;
        default:
            sportID = -1;
            break;
        }

        return sportID == RPSysSceneCreator::ESportID_Box;
    }

    return lbl_804BF708->mUnk04 == 3;
}

/**
 * @brief Handles the nunchuk check's cursor input
 *
 * @param pObj Scene object
 */
extern "C" void fn_801E333C(RPSysNunchukCheckScene* pObj) DECOMP_DONT_INLINE {
    f32 pos[2];
    const EGG::Vector2f& rPos =
        RPSysCursorDrawMgr::instance()->getActiveCursorPos();
    pos[0] = rPos.x;
    pos[1] = rPos.y;
    s32 player = RPSysCursorDrawMgr::instance()->getActiveCursorPlayer();

    if (fn_801D0DB4(pObj->mpButton, pos) != 0) {
        if (pObj->mUnk68 == 0) {
            fn_801D0D5C(pObj->mpButton, player);
            pObj->mUnk68 = 1;
        }

        EGG::CoreController* pController =
            EGG_GET_INSTANCE(EGG::CoreControllerMgr)->getNthController(player);
        if (pController->downTrigger(EGG::cCORE_BUTTON_A)) {
            fn_801D0D24(pObj->mpButton);
            pObj->mState = 4;
        }
    } else if (pObj->mUnk68 != 0) {
        fn_801D0D44(pObj->mpButton);
        pObj->mUnk68 = 0;
    }

    EGG::CoreController* pController =
        EGG_GET_INSTANCE(EGG::CoreControllerMgr)->getNthController(player);
    if (pController->downTrigger(EGG::cCORE_BUTTON_B | EGG::cCORE_BUTTON_MINUS) &&
        pObj->mState == 1) {
        fn_801D0D24(pObj->mpButton);
        pObj->mState = 4;
    }
}

/**
 * @brief Changes the scene after the nunchuk check
 *
 * @param pObj Scene object
 */
extern "C" void fn_801E3440(RPSysNunchukCheckScene* pObj) DECOMP_DONT_INLINE {
    if (RPSysProjectLocal::instance()->getPack() ==
        RPSysSceneCreator::EPackID_SportsPack) {
        s32 state = lbl_804BF708->mUnk08;

        if (state == 2) {
            RPSysSceneCreator::instance()->changeSceneAfterFade(
                RPSysSceneCreator::ESceneID_RPSportsMainScene, false);
        } else if (state == 1) {
            pObj->mState = 6;
        } else if (state == 0) {
            RPSysSceneCreator::instance()->changeSceneAfterFade(
                RPSysSceneCreator::ESceneID_RPSportsTrainingMenuScene, false);
        }
    } else {
        RPSysSceneCreator::instance()->changeSceneAfterFade(
            RPSysQueuedScene::instance()->getNextSceneID(), false);
    }
}

/**
 * @brief Changes the scene after the nunchuk check, with a sport ID
 */
extern "C" void fn_801E34B4() DECOMP_DONT_INLINE {
    if (RPSysProjectLocal::instance()->getPack() ==
        RPSysSceneCreator::EPackID_SportsPack) {
        s32 state = lbl_804BF708->mUnk08;

        if (state == 2) {
            RPSysSceneCreator::instance()->changeSceneAfterFade(
                RPSysQueuedScene::instance()->getNextSceneID(), false);
        } else if (state == 1) {
            RPSysSceneCreator* pCreator = RPSysSceneCreator::instance();
            pCreator->changeSceneAfterFade(
                pCreator->getSceneID(
                    (RPSysSceneCreator::ESportID)lbl_804BF708->mUnk04),
                false);
        } else if (state == 0) {
            s32 sceneID = RPSysSceneCreator::instance()->getSceneID(
                (RPSysSceneCreator::ESportID)lbl_804BF708->mUnk04);

            RPSysSceneCreator::instance()->changeSceneAfterFade(sceneID, false);
        }
    } else {
        RPSysSceneCreator::instance()->changeSceneAfterFade(
            RPSysQueuedScene::instance()->getNextSceneID(), false);
    }
}

/**
 * @brief Draws the scene's layouts
 *
 * @param pObj Scene object
 */
void RPSysNunchukCheckScene::UserDraw() DECOMP_DONT_INLINE;
void RPSysNunchukCheckScene::UserDraw() {
    if (lbl_804BF615 != 0) {
        return;
    }

    switch (lbl_804BDC0C) {
    case 5:
        if (mUnk61 != 0) {
            return;
        }

        mpLayout->draw();
        mpButton->draw();
        break;
    }
}

/**
 * @brief Destructor
 */
RPSysNunchukCheckScene::~RPSysNunchukCheckScene() {}

/**
 * @brief Resets the nunchuk check scene
 *
 * @param pObj Scene object
 */
void RPSysNunchukCheckScene::Reset() {
    mUnk61 = 0;
    RPSndAudioMgr::instance()->configureNoBgm();
    mState = 0;
    mIconIndex = 0;
    mPlayerNum = RPSysPlayerMgr::instance()->getPlayerNum();

    if (RPSysProjectLocal::instance()->getPack() ==
        RPSysSceneCreator::EPackID_SportsPack) {
        s32 state = lbl_804BF708->mUnk08;
        bool result;

        if (state == 2) {
            s32 sportID =
                RPSysQueuedScene::instance()->getNextSceneID();

            switch (sportID) {
            case RPSysSceneCreator::ESceneID_RPBsbScene:
                sportID = RPSysSceneCreator::ESportID_Bsb;
                break;
            case RPSysSceneCreator::ESceneID_RPTnsScene:
                sportID = RPSysSceneCreator::ESportID_Tns;
                break;
            case RPSysSceneCreator::ESceneID_RPGolScene:
            case RPSysSceneCreator::ESceneID_RPGolCourseSelectScene:
                sportID = RPSysSceneCreator::ESportID_Gol;
                break;
            case RPSysSceneCreator::ESceneID_RPBoxScene:
                sportID = RPSysSceneCreator::ESportID_Box;
                break;
            case RPSysSceneCreator::ESceneID_RPBowScene:
                sportID = RPSysSceneCreator::ESportID_Bow;
                break;
            default:
                sportID = -1;
                break;
            }

            result = sportID == RPSysSceneCreator::ESportID_Box;
        } else {
            result = lbl_804BF708->mUnk04 == 3;
        }

        mUnk60 = result;
    } else {
        mUnk60 = 0;
    }

    mpPanes[1]->SetVisible(false);
    mpPanes[0]->SetVisible(false);
    mpButton->reset();

    mUnk68 = 0;

    RPSysNunchukCheckLyt* pLyt = mpLyts[0];
    pLyt->mUnk00 = 0;
    pLyt->mUnk08 = 0;
    pLyt->mUnk09 = 0;
    pLyt->mUnk01 = 0;
    pLyt->mUnk04 = 0;
    pLyt->mpPanes[0]->SetVisible(false);
    mUnk55[0] = 0;

    pLyt = mpLyts[1];
    pLyt->mUnk00 = 0;
    pLyt->mUnk08 = 0;
    pLyt->mUnk09 = 0;
    pLyt->mUnk01 = 0;
    pLyt->mUnk04 = 0;
    pLyt->mpPanes[0]->SetVisible(false);
    mUnk55[1] = 0;

    pLyt = mpLyts[2];
    pLyt->mUnk00 = 0;
    pLyt->mUnk08 = 0;
    pLyt->mUnk09 = 0;
    pLyt->mUnk01 = 0;
    pLyt->mUnk04 = 0;
    pLyt->mpPanes[0]->SetVisible(false);
    mUnk55[2] = 0;

    pLyt = mpLyts[3];
    pLyt->mUnk00 = 0;
    pLyt->mUnk08 = 0;
    pLyt->mUnk09 = 0;
    pLyt->mUnk01 = 0;
    pLyt->mUnk04 = 0;
    pLyt->mpPanes[0]->SetVisible(false);
    mUnk55[3] = 0;

    mpLayout->reset();
}

/**
 * @brief Loads the nunchuk check scene's resources
 */
void RPSysNunchukCheckScene::LoadResource() {
    u16 i;

    EGG::Archive* pArchive = RPSysResourceManager::LoadGameLocalArchive();
    void* pFile =
        RPSysResourceManager::GetFileFromArchive(pArchive, lbl_804BDC98);
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create();

    pAccessor->mountArchive(pFile);

    mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_804BDC9C);

    for (i = 0; i < 2; i++) {
        mpPanes[i] = mpLayout->findPane(lbl_804BDCA0[i]);
    }

    void* pMsgRes = RPSysResourceManager::GetMessageResource(lbl_80386558 + 0x3A8);
    RPSysMessage* pMessage = new RPSysMessage(pMsgRes, NULL);

    for (i = 0; i < 2; i++) {
        RPSysLytTextBox* pTextBox = mpLayout->findTextBox(lbl_804BDCA8[i]);
        pTextBox->setMessage(pMessage, lbl_804C1EA0[i], 0, 0);
    }

    const void* pMessageRes;
    switch (RPSysProjectLocal::instance()->getPack()) {
    case RPSysSceneCreator::EPackID_SportsPack:
        pMessageRes =
            RPSysResourceManager::GetMessageResource(lbl_80386558 + 0x3BB);
        break;
    }

    mpNunchukMessage = new RPSysMessage(pMessageRes, NULL);

    mpButton->create(pArchive);

    for (i = 0; i < 4; i++) {
        fn_801E2C8C(mpLyts[i], i, pAccessor, mpLayout, pMessage);
    }

    mIconIndex = 0;
    while (mIconIndex < mPlayerNum) {
        mpIcons[mIconIndex]->LoadResource();
        mIconIndex = mIconIndex + 1;
    }
}

/**
 * @brief Configures the nunchuk check scene
 *
 * @param pObj Scene object
 */
void RPSysNunchukCheckScene::Configure() {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();

    mpScreen = new RPGrpScreen();
    mpScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    fn_801AF58C(pRenderer, 0, mpScreen);
    fn_801AF454(pRenderer);

    if (RPSysProjectLocal::instance()->getPack() ==
                RPSysSceneCreator::EPackID_SportsPack
            ? lbl_804BF708->mUnk08 == 2
            : 0) {
        void* pButton = ::operator new(0x30);

        if (pButton != NULL) {
            pButton = fn_801D13BC(pButton, 1);
        }

        mpButton = (RPUtlLytBase*)pButton;
    } else {
        void* pButton = ::operator new(0x30);

        if (pButton != NULL) {
            pButton = fn_801D13BC(pButton, 0);
        }

        mpButton = (RPUtlLytBase*)pButton;
    }

    for (u8 i = 0; i < 4; i++) {
        mpLyts[i] = (RPSysNunchukCheckLyt*)::operator new(0x5C);
    }

    RPGrpModelResManager::GetCurrent()->CreateResourceList(0x100);
    RPSndAudioMgr::instance()->configureNoBgm();
    mState = 0;
    mIconIndex = 0;
    mPlayerNum = RPSysPlayerMgr::instance()->getPlayerNum();

    if (RPSysProjectLocal::instance()->getPack() ==
        RPSysSceneCreator::EPackID_SportsPack) {
        s32 state = lbl_804BF708->mUnk08;
        bool result;

        if (state == 2) {
            s32 sportID =
                RPSysQueuedScene::instance()->getNextSceneID();

            switch (sportID) {
            case RPSysSceneCreator::ESceneID_RPBsbScene:
                sportID = RPSysSceneCreator::ESportID_Bsb;
                break;
            case RPSysSceneCreator::ESceneID_RPTnsScene:
                sportID = RPSysSceneCreator::ESportID_Tns;
                break;
            case RPSysSceneCreator::ESceneID_RPGolScene:
            case RPSysSceneCreator::ESceneID_RPGolCourseSelectScene:
                sportID = RPSysSceneCreator::ESportID_Gol;
                break;
            case RPSysSceneCreator::ESceneID_RPBoxScene:
                sportID = RPSysSceneCreator::ESportID_Box;
                break;
            case RPSysSceneCreator::ESceneID_RPBowScene:
                sportID = RPSysSceneCreator::ESportID_Bow;
                break;
            default:
                sportID = -1;
                break;
            }

            result = sportID == RPSysSceneCreator::ESportID_Box;
        } else {
            result = lbl_804BF708->mUnk04 == 3;
        }

        mUnk60 = result;
    } else {
        mUnk60 = 0;
    }

    RPSysKokeshiGenInfo info;

    info.SetIconWidth(0x80);
    info.SetIconHeight(0x80);
    info.SetIconView(RPSysKokeshiManager::IconView_Front);
    info.SetGenType(RPSysKokeshiManager::GenType_Player);
    mIconIndex = 0;

    while (mIconIndex < mPlayerNum) {
        info.SetPlayerNo(mIconIndex);

        mpIcons[mIconIndex] = new RPSysKokeshiIcon(&info);
        mIconIndex = mIconIndex + 1;
    }
}

/**
 * @brief Initializes the nunchuk check state
 *
 * @param pObj Scene object
 */
extern "C" void fn_801E46B4(RPSysNunchukCheckScene* pObj) {
    RPSndAudioMgr::instance()->configureNoBgm();
    pObj->mState = 0;
    pObj->mIconIndex = 0;
    pObj->mPlayerNum = RPSysPlayerMgr::instance()->getPlayerNum();

    if (RPSysProjectLocal::instance()->getPack() ==
        RPSysSceneCreator::EPackID_SportsPack) {
        s32 state = lbl_804BF708->mUnk08;
        bool result;

        if (state == 2) {
            s32 sportID =
                RPSysQueuedScene::instance()->getNextSceneID();

            switch (sportID) {
            case RPSysSceneCreator::ESceneID_RPBsbScene:
                sportID = RPSysSceneCreator::ESportID_Bsb;
                break;
            case RPSysSceneCreator::ESceneID_RPTnsScene:
                sportID = RPSysSceneCreator::ESportID_Tns;
                break;
            case RPSysSceneCreator::ESceneID_RPGolScene:
            case RPSysSceneCreator::ESceneID_RPGolCourseSelectScene:
                sportID = RPSysSceneCreator::ESportID_Gol;
                break;
            case RPSysSceneCreator::ESceneID_RPBoxScene:
                sportID = RPSysSceneCreator::ESportID_Box;
                break;
            case RPSysSceneCreator::ESceneID_RPBowScene:
                sportID = RPSysSceneCreator::ESportID_Bow;
                break;
            default:
                sportID = -1;
                break;
            }

            result = sportID == RPSysSceneCreator::ESportID_Box;
        } else {
            result = lbl_804BF708->mUnk04 == 3;
        }

        pObj->mUnk60 = result;
    } else {
        pObj->mUnk60 = 0;
    }
}

// TODO(fork): 98.98% registers: reordering the channel flags matches the
// loop's callee-saved registers, but the sound blocks' temporaries reuse
// different dead flag registers than retail.
/**
 * @brief Collects the connected remote channels and starts the nunchuk check
 *
 * @param pObj Scene object
 */
extern "C" void fn_801E3578(RPSysNunchukCheckScene* pObj) {
    bool ch1 = true;
    bool ch2 = true;
    bool ch0 = true;
    u32 remote = 0;
    bool ch3 = true;

    pObj->mIconIndex = 0;
    while (pObj->mIconIndex < pObj->mPlayerNum) {
        u8 index = pObj->mIconIndex;
        switch (RPSysPlayerMgr::instance()->getChannel(index)) {
        case 0:
            if (ch0) {
                ch0 = false;
                remote += 1;
            }
            break;
        case 1:
            if (ch1) {
                ch1 = false;
                remote += 2;
            }
            break;
        case 2:
            if (ch2) {
                ch2 = false;
                remote += 4;
            }
            break;
        case 3:
            if (ch3) {
                ch3 = false;
                remote += 8;
            }
            break;
        }
        pObj->mIconIndex++;
    }

    {
        const char* pName = lbl_80386558 + 0x334;
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        u32 id = pMgr->changeNameToIdRP(pName);
        if (pMgr->startSound(pMgr->getSystemSeHandle(), id)) {
            pMgr->setRemote(remote);
        }
    }
    {
        const char* pName = lbl_80386558 + 0x351;
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        u32 id = pMgr->changeNameToIdRP(pName);
        if (pMgr->startSound(pMgr->getSystemSeHandle(), id)) {
            pMgr->setRemote(remote);
        }
    }

    pObj->mState = 2;
    pObj->mUnk5C = 0x30;
}

// TODO(fork): 99.63% registers: the two sound starts swap the pName and id
// registers, and one count update swaps two scratch registers with retail.
/**
 * @brief Re-checks each player's controller and assigns the remote of new ones
 *
 * @param pObj Scene object
 */
extern "C" void fn_801E3760(RPSysNunchukCheckScene* pObj) {
    bool ready;
    u8 count = 0;
    bool ch0 = true;
    bool ch1 = true;
    bool ch2 = true;
    bool ch3 = true;
    u32 remote = 0;
    bool anyReady = false;

    pObj->mIconIndex = 0;
    while (pObj->mIconIndex < pObj->mPlayerNum) {
        u8 index = pObj->mIconIndex;

        if (pObj->mUnk60 != 0) {
            EGG::CoreController* pController =
                EGG::CoreControllerMgr::instance()->getNthController(
                    RPSysPlayerMgr::instance()->getChannel(index));
            ready = (pController->getDevType() == EGG::cDEV_FREESTYLE) ==
                    (s32)pObj->mUnk60;
        } else {
            EGG::CoreController* pController =
                EGG::CoreControllerMgr::instance()->getNthController(
                    RPSysPlayerMgr::instance()->getChannel(index));
            if (pController->getDevType() == EGG::cDEV_CORE) {
                u8* pCounter = &pObj->mUnk55[index];
                *pCounter = (u8)(*pCounter + 1);
                if (*pCounter >= 0x14) {
                    *pCounter = 0x14;
                    ready = true;
                } else {
                    ready = false;
                }
            } else {
                pObj->mUnk55[index] = 0;
                ready = false;
            }
        }

        RPSysNunchukCheckLyt* pLyt = pObj->mpLyts[pObj->mIconIndex];
        if (pLyt->mUnk08 == 0 && ready) {
            anyReady = true;
            u8 channel =
                RPSysPlayerMgr::instance()->getChannel(pObj->mIconIndex);
            switch (channel) {
            case 0:
                if (ch0) {
                    ch0 = false;
                    remote += 1;
                }
                break;
            case 1:
                if (ch1) {
                    ch1 = false;
                    remote += 2;
                }
                break;
            case 2:
                if (ch2) {
                    ch2 = false;
                    remote += 4;
                }
                break;
            case 3:
                if (ch3) {
                    ch3 = false;
                    remote += 8;
                }
                break;
            }
        }

        pLyt = pObj->mpLyts[pObj->mIconIndex];
        count += ready;
        pLyt->mUnk08 = ready;
        pObj->mIconIndex++;
    }

    if (pObj->mIconIndex == (u8)count) {
        fn_801E3578(pObj);
        return;
    }
    if (!anyReady) {
        return;
    }

    {
        const char* pName = lbl_80386558 + 0x36E;
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        u32 id = pMgr->changeNameToIdRP(pName);
        if (pMgr->startSound(pMgr->getSystemSeHandle(), id)) {
            pMgr->setRemote(remote);
        }
    }
    {
        const char* pName = lbl_80386558 + 0x38B;
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        u32 id = pMgr->changeNameToIdRP(pName);
        if (pMgr->startSound(pMgr->getSystemSeHandle(), id)) {
            pMgr->setRemote(remote);
        }
    }
}

/**
 * @brief Checks the controllers and initializes each player's layout
 *
 * @param pObj Scene object
 */
// TODO(fork): 98.17% registers: every instruction, operand, immediate, call and branch matches
// and the frame is retail's 0x70; only the callee-saved colouring differs, and it is a
// permutation - pObj in r24 for r25 and pLyt in r25 for r24, the cached icon index in r27 for
// r22, the controller manager in r25/r27 for r21. Declaration order (count, index, ready, the
// pLyt block, pName's place), pLyt/index/ready moved to function scope, a named controller
// manager local per branch and per loop body, BOOL ready, s32 or u16 count, s32 index, the
// loop-1 form and moving the ready block into an inline helper all leave the same 129
// register-only differences; it is the allocator wall.
extern "C" void fn_801E3A5C(RPSysNunchukCheckScene* pObj) {
    pObj->mState = 1;
    u8 count = 0;
    pObj->mIconIndex = 0;

    for (; pObj->mIconIndex < pObj->mPlayerNum; pObj->mIconIndex++) {
        if (pObj->mUnk60 != 0) {
            EGG::CoreController* pController =
                EGG::CoreControllerMgr::instance()->getNthController(
                    RPSysPlayerMgr::instance()->getChannel(pObj->mIconIndex));
            count += (pController->getDevType() == EGG::cDEV_FREESTYLE) ==
                     pObj->mUnk60;
        } else {
            EGG::CoreController* pController =
                EGG::CoreControllerMgr::instance()->getNthController(
                    RPSysPlayerMgr::instance()->getChannel(pObj->mIconIndex));
            count += pController->getDevType() == EGG::cDEV_CORE;
            pObj->mUnk55[pObj->mIconIndex] = 0x14;
        }
    }

    if (pObj->mIconIndex == count) {
        pObj->mUnk61 = 1;
        pObj->mState = 3;
        return;
    }

    pObj->mState = 1;
    RPSysCursorDrawMgr::instance()->startDpdCheck();
    RPSysCursorDrawMgr::instance()->createActiveCursor();

    pObj->mpPanes[0]->SetVisible(!pObj->mUnk60);
    pObj->mpPanes[1]->SetVisible(pObj->mUnk60);

    fn_801D0D78(pObj->mpButton);
    while (fn_801D0E44(pObj->mpButton) != 0) {
        pObj->mpButton->calc();
    }

    pObj->mIconIndex = 0;

    while (pObj->mIconIndex < pObj->mPlayerNum) {
        u8 index = pObj->mIconIndex;
        bool ready;

        if (pObj->mUnk60 != 0) {
            EGG::CoreController* pController =
                EGG::CoreControllerMgr::instance()->getNthController(
                    RPSysPlayerMgr::instance()->getChannel(index));
            ready = (pController->getDevType() == EGG::cDEV_FREESTYLE) ==
                    pObj->mUnk60;
        } else {
            EGG::CoreController* pController =
                EGG::CoreControllerMgr::instance()->getNthController(
                    RPSysPlayerMgr::instance()->getChannel(index));
            if (pController->getDevType() == EGG::cDEV_CORE) {
                u8* pCounter = &pObj->mUnk55[index];
                *pCounter = (u8)(*pCounter + 1);
                if (*pCounter >= 0x14) {
                    *pCounter = 0x14;
                    ready = true;
                } else {
                    ready = false;
                }
            } else {
                pObj->mUnk55[index] = 0;
                ready = false;
            }
        }

        pObj->mpLyts[pObj->mIconIndex]->mUnk08 = ready;

        u8 channel =
            RPSysPlayerMgr::instance()->getPlayer(pObj->mIconIndex).getChannel();
        u8 connected = pObj->mpLyts[pObj->mIconIndex]->mUnk08;
        RPSysKokeshiIcon* pIcon = pObj->mpIcons[pObj->mIconIndex];
        const wchar_t* pName = pIcon->GetAdditionalInfo()->name;
        EGG::CoreController* pController =
            EGG::CoreControllerMgr::instance()->getNthController(channel);

        u8 channelID = (u8)pController->getChannelID();
        RPSysNunchukCheckLyt* pLyt = pObj->mpLyts[pObj->mIconIndex];
        pLyt->mUnk00 = 1;
        pLyt->mUnk08 = connected;
        pLyt->mUnk09 = connected;
        pLyt->mUnk01 = channelID;

        if (connected != 0) {
            RPSysLytAnmObj* pAnm = pLyt->mpAnmObjs[0];
            nw4r::lyt::Pane* pPane = pLyt->mpPanes[1];

            pLyt->mpLayout->unbindAnmObj(pAnm);
            pAnm->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
            pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
            RPSysLayout::forceBindAnmObjToPane(pAnm, pPane, true);
            pLyt->mUnk04 = 0;

            pAnm = pLyt->mpAnmObjs[1];
            pPane = pLyt->mpPanes[2];

            pLyt->mpLayout->unbindAnmObj(pAnm);
            pAnm->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
            pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
            RPSysLayout::forceBindAnmObjToPane(pAnm, pPane, true);
        } else {
            nw4r::lyt::Pane* pPane = pLyt->mpPanes[1];
            RPSysLytAnmObj* pAnm = pLyt->mpAnmObjs[2];

            pLyt->mpLayout->unbindAnmObj(pAnm);
            pAnm->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
            pAnm->restart();
            RPSysLayout::forceBindAnmObjToPane(pAnm, pPane, true);
            pLyt->mUnk04 = pAnm->getFrameCtrl().mEndFrame -
                           pAnm->getFrameCtrl().mStartFrame;

            pAnm = pLyt->mpAnmObjs[3];
            pPane = pLyt->mpPanes[2];

            pLyt->mpLayout->unbindAnmObj(pAnm);
            pAnm->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
            pAnm->restart();
            RPSysLayout::forceBindAnmObjToPane(pAnm, pPane, true);
        }

        {
            RPSysLytAnmObj* pAnm = pLyt->mpAnmObjs[4];
            s16 frame = pLyt->mUnk01;
            nw4r::lyt::Pane* pPane = pLyt->mpPanes[3];

            pLyt->mpLayout->unbindAnmObj(pAnm);
            pAnm->init(frame, frame, RPSysFrameCtrl::EPlayMode_OneTime);
            pAnm->stop();
            RPSysLayout::forceBindAnmObjToPane(pAnm, pPane, true);
        }

        {
            RPSysLytAnmObj* pAnm = pLyt->mpAnmObjs[5];
            s16 frame = pLyt->mUnk01;
            nw4r::lyt::Pane* pPane = pLyt->mpPanes[4];

            pLyt->mpLayout->unbindAnmObj(pAnm);
            pAnm->init(frame, frame, RPSysFrameCtrl::EPlayMode_OneTime);
            pAnm->stop();
            RPSysLayout::forceBindAnmObjToPane(pAnm, pPane, true);
        }

        {
            RPSysLytAnmObj* pAnm = pLyt->mpAnmObjs[6];
            s16 frame = pLyt->mUnk01;
            nw4r::lyt::Pane* pPane = pLyt->mpPanes[5];

            pLyt->mpLayout->unbindAnmObj(pAnm);
            pAnm->init(frame, frame, RPSysFrameCtrl::EPlayMode_OneTime);
            pAnm->stop();
            RPSysLayout::forceBindAnmObjToPane(pAnm, pPane, true);
        }

        {
            RPSysLytAnmObj* pAnm = pLyt->mpAnmObjs[7];
            s16 frame = pLyt->mUnk01;
            nw4r::lyt::Pane* pPane = pLyt->mpPanes[6];

            pLyt->mpLayout->unbindAnmObj(pAnm);
            pAnm->init(frame, frame, RPSysFrameCtrl::EPlayMode_OneTime);
            pAnm->stop();
            RPSysLayout::forceBindAnmObjToPane(pAnm, pPane, true);
        }

        pLyt->mpTextBox->setMessage(pLyt->mpMessage, 0x366, 0, pName);
        pLyt->mpPanes[0]->SetVisible(true);

        count += pObj->mpLyts[pObj->mIconIndex]->mUnk08;
        pObj->mIconIndex++;
    }
}
