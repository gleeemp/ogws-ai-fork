#include <Pack/RPGraphics.h>

#include <egg/core.h>

extern MEMAllocator* lbl_804BF630;

//! Timing entry the Opa priority of each draw group is read from
static const u32 cTimingOpa[3] = {
    EGG::ScnRenderer::cTiming_Opa4th,
    EGG::ScnRenderer::cTiming_Opa1st,
    EGG::ScnRenderer::cTiming_Opa2nd,
};

//! Timing entry the Xlu priority of each draw group is read from
static const u32 cTimingXlu[3] = {
    EGG::ScnRenderer::cTiming_Xlu1st,
    EGG::ScnRenderer::cTiming_Xlu1st,
    EGG::ScnRenderer::cTiming_Xlu1st,
};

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

namespace {

/**
 * @brief Empties the draw lists a scene has just allocated
 */
inline void ClearModelLists(const u8& count,
                            RPGrpModelScene::ModelList*& rpLists) {
    for (int i = 0; i < count; i++) {
        RPGrpModelScene::ModelList& rList = rpLists[i];
        rList.mpHead = rList.mpTail = NULL;
    }
}

} // namespace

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

extern "C" void fn_8009047C(void* pArg);

/**
 * @brief Sets the GX state the scene's drawing needs
 */
void RPGrpModelScene::PreConditionForRenderingGX() const {
    mpScnRenderer->getScreen().SetProjectionGX();
    fn_8009047C(mpLightManager);
    mpLightManager->LoadObjIndxGX();
    mpFogManager->GetFog(0)->SetGX();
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

/**
 * @brief Constructs a model scene
 */
RPGrpModelScene::RPGrpModelScene(u32 createFlags, u8 viewNum,
                                 RPGrpLightManager* pLightManager,
                                 RPGrpFogManager* pFogManager)
    : mpLightManager(pLightManager), unk1(viewNum), mpFogManager(pFogManager) {
    mNumLists = 0;
    mFlags = 0x1C;
    mpPriorityOpa = NULL;
    mpPriorityXlu = NULL;
    mpDrawPathManager = NULL;
    mpScnRoot = NULL;
    mpLists = NULL;

    u32 size;
    mpScnRoot = nw4r::g3d::ScnRoot::Construct(lbl_804BF630, &size, 0x400,
                                             0x400, 0x10, 8);

    nw4r::math::MTX34 mtx;
    PSMTXIdentity(mtx);
    for (int i = 0; i < MAX_PROJ; i++) {
        nw4r::g3d::Camera camera = mpScnRoot->GetCamera((u8)i);
        camera.SetCameraMtxDirectly(mtx);
    }

    if (mpLightManager == NULL) {
        mpLightManager = new RPGrpLightManager(0x10, 8, viewNum);
        mpLightManager->Reset();
    }

    for (int i = 0; i < 8; i++) {
        nw4r::g3d::LightSet l = mpScnRoot->GetLightSet(i);
#line 90
        EGG_ASSERT(l.IsValid());

        bool success = l.SelectAmbLightObj(0);
#line 92
        EGG_ASSERT(success);

        for (int j = 0; j < mpLightManager->GetNum(); j++) {
            if (j < 8) {
                success = l.SelectLightObj(j, j);
#line 98
                EGG_ASSERT(success);
#line 99
            }
        }
    }

    if (mpFogManager == NULL) {
        mpFogManager = new RPGrpFogManager();
        mpFogManager->Reset();
    }

    u32 pathFlags = 0;
    if (createFlags & RPGrpDrawPathManager::EFlag_DrawPathXluSnap) {
        pathFlags |= EGG::ScnRenderer::cCreateFlag_XluSnap;
    }
    if (createFlags & RPGrpDrawPathManager::EFlag_DrawPathSV) {
        pathFlags |= EGG::ScnRenderer::cCreateFlag_SV;
    }
    if (createFlags & RPGrpDrawPathManager::EFlag_DrawPathHDR) {
        pathFlags |= EGG::ScnRenderer::cCreateFlag_HDR;
    }
    if (createFlags & RPGrpDrawPathManager::EFlag_DrawPathBloom) {
        pathFlags |= EGG::ScnRenderer::cCreateFlag_Bloom;
    }
    if (createFlags & RPGrpDrawPathManager::EFlag_DrawPathDOF) {
        pathFlags |= EGG::ScnRenderer::cCreateFlag_DOF;
    }

    mpScnRenderer = new EGG::ScnRenderer(mpScnRoot);
    mpScnRenderer->configure();
    mpScnRenderer->setLightManager(mpLightManager);
    mpScnRenderer->setFogManager(mpFogManager);
    mpScnRenderer->createPath(pathFlags, lbl_804BF630);

    mpPriorityOpa = new u8[3];
    mpPriorityXlu = new u8[3];
    for (int i = 0; i < 3; i++) {
        mpScnRenderer->getTimingPriorityRange(cTimingOpa[i], &mpPriorityOpa[i],
                                             NULL);
        mpScnRenderer->getTimingPriorityRange(cTimingXlu[i], &mpPriorityXlu[i],
                                             NULL);
    }

    mpDrawPathManager = RPGrpDrawPathManager::Construct(createFlags, this);
    mNumLists = 1;
    mpLists = new ModelList[mNumLists];
    ClearModelLists(mNumLists, mpLists);

    for (int i = 0; i < MAX_PROJ; i++) {
        mpProjObjs[i] = NULL;
    }
}
