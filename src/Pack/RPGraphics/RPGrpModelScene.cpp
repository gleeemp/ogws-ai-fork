#include <Pack/RPGraphics.h>

#include <egg/core.h>

extern "C" void* fn_801B2424(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_801B23E4(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void fn_801B23E0() {}

RPGrpModelScene::~RPGrpModelScene() {
    delete mpScnRenderer;
}

/**
 * @brief Empties the draw lists and the scene group
 */
extern "C" void fn_801B1DBC(RPGrpModelScene* pScene) {
    for (int i = 0; i < pScene->mNumLists; i++) {
        RPGrpModelScene::ModelList* pList = &pScene->mpLists[i];

        for (RPGrpModel* pModel = pList->mpHead; pModel != NULL;
             pModel = pModel->mpEntryNext) {
            pModel->mFlags &= ~RPGrpModel::EFlag_Entered;
        }

        pList->mpTail = NULL;
        pList->mpHead = NULL;
    }

    pScene->mpScnRoot->Clear();
    pScene->mFlags |= RPGrpModelScene::cFlag_Teardown;
}

/**
 * @brief Warms up the scene's cameras (?)
 */
void RPGrpModelScene::CalcView() {
    mpScnRenderer->UpdateFrame();
    mpScnRenderer->CalcWorld();
}

/**
 * @brief Gives a model its place in the scene's drawing priority list
 */
void RPGrpModelScene::CalcDrawList() {
    for (int i = 0; i < mNumLists; i++) {
        ModelList* pList = &mpLists[i];

        if (pList->mpTail == NULL) {
            continue;
        }

        pList->mpTail->mpEntryNext = NULL;

        for (RPGrpModel* pModel = pList->mpHead; pModel != NULL;
             pModel = pModel->mpEntryNext) {
            mpScnRoot->PushBack(pModel->GetScnObj());
            mFlags |= cFlag_DrawListBuilt;
        }
    }

    mCameraID = 0;

    for (int i = 0; i < MAX_PROJ; i++) {
        if (mpProjObjs[i] != NULL) {
            nw4r::g3d::Camera camera = mpScnRoot->GetCamera(i);
            mpProjObjs[i]->Calc(camera);
        }
    }

    mpScnRenderer->pushBackDrawPath();
    mpDrawPathManager->pushBackToScnGroup(mpScnRoot);
}

/**
 * @brief Resets the camera counter, then calculates the vertex and material
 * stages of the scene
 */
extern "C" void fn_801B1C44(RPGrpModelScene* pScene) {
    pScene->mCameraID = 0;
    pScene->mpScnRenderer->CalcVtx();
    pScene->mpScnRenderer->CalcMaterial();
}

void RPGrpModelScene::DrawPrepare(const RPGrpCamera* pCamera,
                                  const RPGrpScreen* pScreen) {
    mpScnRenderer->SetCurrentCamera(mCameraID++,
                                    pCamera->GetSavedCameraMatrix(), *pScreen);
    mpScnRenderer->CalcView();
}

/**
 * @brief Draws every model of the scene's draw lists
 */
void RPGrpModelScene::Draw() {
    for (int i = 0; i < mNumLists; i++) {
        for (RPGrpModel* pModel = mpLists[i].mpHead; pModel != NULL;
             pModel = pModel->mpEntryNext) {
            pModel->CalcBeforeDraw();

            if (pModel->IsVisible()) {
                SetPriorityDraw(pModel);
            }
        }
    }

    mpScnRenderer->GatherDrawScnObj();
    mpScnRenderer->ZSort();

    if (mFlags & cFlag_RenderDither) {
        mpScnRenderer->mDrawSettings |= EGG::ScnRootEx::cDrawSetting_DitherOpa;
        mpScnRenderer->mDrawSettings |= EGG::ScnRootEx::cDrawSetting_DitherXlu;
    } else {
        mpScnRenderer->mDrawSettings &= ~EGG::ScnRootEx::cDrawSetting_DitherOpa;
        mpScnRenderer->mDrawSettings &= ~EGG::ScnRootEx::cDrawSetting_DitherXlu;
    }

    mpScnRenderer->DrawOpa();
    mpScnRenderer->DrawXlu();
}

/**
 * @brief Ends the drawing of the scene
 */
void RPGrpModelScene::DrawFinish() {
    mpScnRenderer->finishDraw();
}

/**
 * @brief Places a projection object in its camera slot
 */
extern "C" void fn_801B1AAC(RPGrpModelScene* pScene,
                            RPGrpProjectionObject* pObj) {
    pScene->mpProjObjs[pObj->mViewNo] = pObj;
}

/**
 * @brief Removes a projection object from its camera slot
 */
extern "C" void fn_801B1A94(RPGrpModelScene* pScene,
                            RPGrpProjectionObject* pObj) {
    pScene->mpProjObjs[pObj->mViewNo] = NULL;
}

/**
 * @brief Applies a model's draw priority to its scene object
 */
void RPGrpModelScene::SetPriorityDraw(RPGrpModel* pModel) {
    u8 group = pModel->mDrawGroup;
    u8* pTableOpa = mpPriorityOpa;
    nw4r::g3d::ScnObj* pScnObj = pModel->GetScnObj();
    u8 tableOpa = pTableOpa[group];
    u8 prioOpa = tableOpa + pModel->unk3;
    pScnObj->SetPriorityDrawOpa(prioOpa);

    u8* pTableXlu = mpPriorityXlu;
    pScnObj = pModel->GetScnObj();
    u8 tableXlu = pTableXlu[group];
    u8 prioXlu = tableXlu + pModel->unk4;
    pScnObj->SetPriorityDrawXlu(prioXlu);
}

/**
 * @brief Appends a model to the scene's first draw list
 */
extern "C" void fn_801B19F0(RPGrpModelScene* pScene, RPGrpModel* pModel) {
    RPGrpModelScene::ModelList* pList = &pScene->mpLists[0];

    if (pList->mpTail != NULL) {
        pList->mpTail->mpEntryNext = pModel;
    } else {
        pList->mpHead = pModel;
    }

    pList->mpTail = pModel;
}
