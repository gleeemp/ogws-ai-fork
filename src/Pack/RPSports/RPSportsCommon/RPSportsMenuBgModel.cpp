#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpScreen.h>

#include <egg/gfxe.h>

// Declarations of functions defined in other units
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);

extern "C" void fn_801AF628(RPGrpRenderer* pRenderer, u8 viewNo,
                            RPGrpCamera* pCamera, RPGrpScreen* pScreen);
extern "C" void* fn_801ADE90(RPGrpModelManager* pManager, u8 index);

// Declarations of data defined in this unit
extern "C" u8 lbl_803C2038[];
extern "C" char lbl_803847A0[];

/**
 * @brief Object operated on by this unit
 */
struct Unk801D57E4 {
    // total size: 0x28
    u8 pad_00[0x4];        // offset 0x0, size 0x4
    u8 field_0x4;          // offset 0x4, size 0x1
    u8 field_0x5;          // offset 0x5, size 0x1
    u8 field_0x6;          // offset 0x6, size 0x1
    u8 pad_07[0x1];        // offset 0x7, size 0x1
    RPGrpModel* pModel;    // offset 0x8, size 0x4
    RPGrpCamera* pCamera;  // offset 0xC, size 0x4
    f32 field_0x10;        // offset 0x10, size 0x4
    f32 field_0x14;        // offset 0x14, size 0x4
    f32 field_0x18;        // offset 0x18, size 0x4
    f32 field_0x1C;        // offset 0x1C, size 0x4
    f32 field_0x20;        // offset 0x20, size 0x4
    f32 field_0x24;        // offset 0x24, size 0x4
};

/**
 * @brief Constructs the object of this unit
 *
 * @param pObj Object to construct
 * @param a Unknown
 * @param b Unknown model scene index
 * @param c Unknown
 * @return Constructed object
 */
// TODO(fork): 100% bytes, MATCH-PENDING: the explicit RP_DEBUG_STUB_1
// constructor call below needs the object class to derive from RP_DEBUG_STUB_1.
extern "C" Unk801D57E4* fn_801D5BB0(Unk801D57E4* pObj, u8 a, u8 b, u8 c) {
    __ct__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj);

    *(void**)pObj = lbl_803C2038;

    pObj->field_0x4 = a;
    pObj->field_0x5 = b;
    pObj->field_0x6 = c;
    pObj->pModel = NULL;

    RPGrpCamera* pCamera = new RPGrpCamera();
    pObj->pCamera = pCamera;
    pCamera->mCameraType = RPGrpCamera::ECameraType_LookAt;

    RPGrpScreen* pScreen = new RPGrpScreen();
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    pScreen->SetFovy(30.0f);

    fn_801AF628(RPGrpRenderer::GetCurrent(), a, pObj->pCamera, pScreen);
    RPGrpRenderer::GetCurrent()->GetView(a)->SetDrawScene(b);

    GXColor color = {0x96, 0x96, 0x96, 0xFF};

    EGG::LightManager* pLightMgr =
        (EGG::LightManager*)fn_801ADE90(RPGrpModelManager::GetCurrent(), b);

    pLightMgr->GetAmbientSet(0).color = color;

    return pObj;
}

/**
 * @brief Places the camera and the model of this object at the origin
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801D5888(Unk801D57E4* pObj) {
    pObj->pCamera->mPosition = EGG::Vector3f(0.0f, 0.0f, 65.0f);

    pObj->field_0x10 = 0.0f;
    pObj->field_0x14 = 0.0f;
    pObj->field_0x18 = 0.0f;
    pObj->field_0x1C = 1.0f;
    pObj->field_0x20 = 1.0f;
    pObj->field_0x24 = 1.0f;

    pObj->pModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_Chr, 0, 0.0f);
    pObj->pModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_TexSrt, 0, 0.0f);
    pObj->pModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_Clr, 0, 0.0f);

    pObj->pModel->GetModelAnm()->SetFrame(RPGrpModelAnm::Anm_Clr, 0,
                                         (f32)pObj->field_0x6);
    pObj->pModel->GetModelAnm()->SetUpdateRate(RPGrpModelAnm::Anm_Clr, 0, 0.0f);
}

/**
 * @brief Creates the model of this object from the given archive
 *
 * @param pObj Unknown object
 * @param pArchive Archive holding the model resources, or NULL for the common one
 */
// TODO(fork): 90.79% layout/types: retail's three Regist calls pass a fourth
// argument (r7 = 0) that RPGrpModelAnm::Regist does not declare, and the argument
// pairs of the GetPtr calls are scheduled in the other order. Adding the parameter
// needs the definition in RPGrpModelAnmImplement.cpp, which this ticket may not edit.
extern "C" void fn_801D59B8(Unk801D57E4* pObj, EGG::Archive* pArchive) {
    if (pArchive == NULL) {
        pArchive = RPSysResourceManager::LoadGameCommonArchive(-1, NULL);
    }

    RPGrpModelResManager* pMgr = RPGrpModelResManager::GetCurrent();
    void* pFile = RPSysResourceManager::GetFileFromArchive(pArchive, lbl_803847A0,
                                                           NULL);

    RPGrpHandle resFile =
        pMgr->CreateData(RPGrpModelResManager::Type_ResFile, pFile, 0);

    void* pData = pMgr->GetPtr(RPGrpModelResManager::Type_ResMdl, resFile,
                               lbl_803847A0 + 0x18);
    RPGrpHandle resMdl =
        pMgr->CreateData(RPGrpModelResManager::Type_ResMdl, pData, 0);

    pData = pMgr->GetPtr(RPGrpModelResManager::Type_ResAnmChr, resFile,
                         lbl_803847A0 + 0x18);
    RPGrpHandle resAnmChr =
        pMgr->CreateData(RPGrpModelResManager::Type_ResAnmChr, pData, 0);

    pData = pMgr->GetPtr(RPGrpModelResManager::Type_ResAnmTexSrt, resFile,
                         lbl_803847A0 + 0x18);
    RPGrpHandle resAnmTexSrt =
        pMgr->CreateData(RPGrpModelResManager::Type_ResAnmTexSrt, pData, 0);

    pData = pMgr->GetPtr(RPGrpModelResManager::Type_ResAnmClr, resFile,
                         lbl_803847A0 + 0x18);
    RPGrpHandle resAnmClr =
        pMgr->CreateData(RPGrpModelResManager::Type_ResAnmClr, pData, 0);

    pObj->pModel = RPGrpModel::Construct(resMdl, 1, 0, 0);

    pObj->pModel->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Chr, 1);
    pObj->pModel->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_TexSrt, 1);
    pObj->pModel->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Clr, 1);

    pObj->pModel->GetModelAnm()->Regist(RPGrpModelAnm::Anm_Chr, 0, resAnmChr);
    pObj->pModel->GetModelAnm()->Regist(RPGrpModelAnm::Anm_TexSrt, 0,
                                       resAnmTexSrt);
    pObj->pModel->GetModelAnm()->Regist(RPGrpModelAnm::Anm_Clr, 0, resAnmClr);

    pObj->pModel->SetDrawScene(pObj->field_0x5);
}

/**
 * @brief Draws the background model on the camera of this object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801D57E4(Unk801D57E4* pObj) {
    pObj->pCamera->CalcMatrix();

    EGG::Matrix34f mtx;
    mtx.makeIdentity();
    mtx._03 = pObj->field_0x10;
    mtx._13 = pObj->field_0x14;
    mtx._23 = pObj->field_0x18;

    nw4r::g3d::ScnObj* pScnObj = pObj->pModel->GetScnObj();

    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }

    nw4r::math::VEC3& rScale =
        const_cast<nw4r::math::VEC3&>(pObj->pModel->GetBaseScale());
    rScale.x = pObj->field_0x1C;
    rScale.y = pObj->field_0x20;
    rScale.z = pObj->field_0x24;

    pObj->pModel->UpdateFrame();
    pObj->pModel->Calc();
    pObj->pModel->Entry();
}




/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" Unk801D57E4* fn_801D5D7C(Unk801D57E4* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
