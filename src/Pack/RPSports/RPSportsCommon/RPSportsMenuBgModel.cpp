#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsMenuBgModel.h>

#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpScreen.h>

#include <egg/gfxe.h>

// Declarations of functions defined in other units
extern "C" void fn_801AF628(RPGrpRenderer* pRenderer, u8 viewNo,
                            RPGrpCamera* pCamera, RPGrpScreen* pScreen);
extern "C" void* fn_801ADE90(RPGrpModelManager* pManager, u8 index);

// Declarations of data defined in this unit

/**
 * @brief Destroys the background model of a sport's menu
 */
RPSportsMenuBgModel::~RPSportsMenuBgModel() {}

/**
 * @brief Constructs the background model of a sport's menu
 *
 * @param viewNo Render view the background draws to
 * @param scene Model scene of the view, the camera and the model
 * @param unk6 Frame from which the model's color animation starts
 */
RPSportsMenuBgModel::RPSportsMenuBgModel(u8 viewNo, u8 scene, u8 unk6) {
    mViewNo = viewNo;
    mScene = scene;
    mUnk6 = unk6;
    mpModel = NULL;

    RPGrpCamera* pCamera = new RPGrpCamera();
    mpCamera = pCamera;
    pCamera->mCameraType = RPGrpCamera::ECameraType_LookAt;

    RPGrpScreen* pScreen = new RPGrpScreen();
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    pScreen->SetFovy(30.0f);

    fn_801AF628(RPGrpRenderer::GetCurrent(), viewNo, mpCamera, pScreen);
    RPGrpRenderer::GetCurrent()->GetView(viewNo)->SetDrawScene(scene);

    GXColor color = {0x96, 0x96, 0x96, 0xFF};

    EGG::LightManager* pLightMgr =
        (EGG::LightManager*)fn_801ADE90(RPGrpModelManager::GetCurrent(), scene);

    pLightMgr->GetAmbientSet(0).color = color;
}

static inline RPGrpHandle CreateResource(RPGrpModelResManager* pManager,
                                         RPGrpModelResManager::Type type,
                                         void* pData) {
    return pManager->CreateData(type, pData, 0);
}

static inline void* GetResource(RPGrpModelResManager* pManager,
                                RPGrpModelResManager::Type type,
                                RPGrpHandle file, const char* pName) {
    return pManager->GetPtr(type, file, pName);
}

/**
 * @brief Creates the model of this object from the given archive
 *
 * @param pObj Unknown object
 * @param pArchive Archive holding the model resources, or NULL for the common one
 */
extern "C" void fn_801D59B8(RPSportsMenuBgModel* pObj, EGG::Archive* pArchive) {
    if (pArchive == NULL) {
        pArchive = RPSysResourceManager::LoadGameCommonArchive(-1, NULL);
    }

    RPGrpModelResManager* pMgr = RPGrpModelResManager::GetCurrent();
    void* pFile = RPSysResourceManager::GetFileFromArchive(pArchive, "G3D/menu_BG_model.brres",
                                                           NULL);

    RPGrpHandle resFile =
        CreateResource(pMgr, RPGrpModelResManager::Type_ResFile, pFile);

    void* pData = GetResource(pMgr, RPGrpModelResManager::Type_ResMdl, resFile,
                              "menu_BG_model");
    RPGrpHandle resMdl =
        CreateResource(pMgr, RPGrpModelResManager::Type_ResMdl, pData);

    pData = GetResource(pMgr, RPGrpModelResManager::Type_ResAnmChr, resFile,
                        "menu_BG_model");
    RPGrpHandle resAnmChr =
        CreateResource(pMgr, RPGrpModelResManager::Type_ResAnmChr, pData);

    pData = GetResource(pMgr, RPGrpModelResManager::Type_ResAnmTexSrt, resFile,
                        "menu_BG_model");
    RPGrpHandle resAnmTexSrt =
        CreateResource(pMgr, RPGrpModelResManager::Type_ResAnmTexSrt, pData);

    pData = GetResource(pMgr, RPGrpModelResManager::Type_ResAnmClr, resFile,
                        "menu_BG_model");
    RPGrpHandle resAnmClr =
        CreateResource(pMgr, RPGrpModelResManager::Type_ResAnmClr, pData);

    pObj->mpModel = RPGrpModel::Construct(resMdl, 1, 0, 0);

    pObj->mpModel->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Chr, 1);
    pObj->mpModel->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_TexSrt, 1);
    pObj->mpModel->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Clr, 1);

    pObj->mpModel->GetModelAnm()->Regist(RPGrpModelAnm::Anm_Chr, 0, resAnmChr);
    pObj->mpModel->GetModelAnm()->Regist(RPGrpModelAnm::Anm_TexSrt, 0,
                                        resAnmTexSrt);
    pObj->mpModel->GetModelAnm()->Regist(RPGrpModelAnm::Anm_Clr, 0, resAnmClr);

    pObj->mpModel->SetDrawScene(pObj->mScene);
}

/**
 * @brief Places the camera and the model of this object at the origin
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801D5888(RPSportsMenuBgModel* pObj) {
    pObj->mpCamera->mPosition = EGG::Vector3f(0.0f, 0.0f, 65.0f);

    pObj->mOffset.x = 0.0f;
    pObj->mOffset.y = 0.0f;
    pObj->mOffset.z = 0.0f;
    pObj->mScale.x = 1.0f;
    pObj->mScale.y = 1.0f;
    pObj->mScale.z = 1.0f;

    pObj->mpModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_Chr, 0, 0.0f);
    pObj->mpModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_TexSrt, 0, 0.0f);
    pObj->mpModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_Clr, 0, 0.0f);

    pObj->mpModel->GetModelAnm()->SetFrame(RPGrpModelAnm::Anm_Clr, 0,
                                          (f32)pObj->mUnk6);
    pObj->mpModel->GetModelAnm()->SetUpdateRate(RPGrpModelAnm::Anm_Clr, 0, 0.0f);
}

/**
 * @brief Draws the background model on the camera of this object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801D57E4(RPSportsMenuBgModel* pObj) {
    pObj->mpCamera->CalcMatrix();

    EGG::Matrix34f mtx;
    mtx.makeIdentity();
    mtx._03 = pObj->mOffset.x;
    mtx._13 = pObj->mOffset.y;
    mtx._23 = pObj->mOffset.z;

    nw4r::g3d::ScnObj* pScnObj = pObj->mpModel->GetScnObj();

    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }

    nw4r::math::VEC3& rScale =
        const_cast<nw4r::math::VEC3&>(pObj->mpModel->GetBaseScale());
    rScale.x = pObj->mScale.x;
    rScale.y = pObj->mScale.y;
    rScale.z = pObj->mScale.z;

    pObj->mpModel->UpdateFrame();
    pObj->mpModel->Calc();
    pObj->mpModel->Entry();
}
