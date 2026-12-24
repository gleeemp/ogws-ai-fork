#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPSystem/RPPartySystemData.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSystem/RPSysSaveDataMgr.h>
#include <Pack/RPUtility/Unk803C1910.h>

#include <egg/gfxe.h>

// Declarations of functions defined in other units
extern "C" s32 fn_801E7118(s32 index);
extern "C" s32 fn_801E718C(s32 idx);

/**
 * @brief Object operated on by this unit
 *
 * The vtable groups stored at 0x0, 0x4 and 0xC belong to three polymorphic
 * bases: RP_DEBUG_STUB_1, IRPSysHostIOSocket and IRPGrpDrawObject (whose
 * mpNext sits at 0x8, before its vptr at 0xC). The adjustor thunks
 * fn_801E51A4 and fn_801E51AC subtract 0x4 and 0x8, confirming the offsets.
 */
class Unk801E4F60 : public Unk803C1910 {
public:
    Unk801E4F60(u8 a, u8 b, u8 c);
    virtual ~Unk801E4F60() {} // at 0x8

    // total size: 0x7C
    u8 field_0x60;                 // offset 0x60, size 0x1
    u8 field_0x61;                 // offset 0x61, size 0x1
    u8 field_0x62;                 // offset 0x62, size 0x1
    u8 pad_63[0x64 - 0x63];        // offset 0x63, size 0x1
    s32 field_0x64;               // offset 0x64, size 0x4
    f32 field_0x68;               // offset 0x68, size 0x4
    f32 field_0x6C;               // offset 0x6C, size 0x4
    RPGrpModel* pModel;            // offset 0x70, size 0x4
    RPGrpModel* pModel2;           // offset 0x74, size 0x4
    RPGrpCamera* pCamera;          // offset 0x78, size 0x4
};

// Declarations of data defined in this unit
extern "C" Unk801E4F60* lbl_804BF6F8;

f32 lbl_804BDCB0 = 0.3f;
f32 lbl_804BDCB4 = 0.3f;

// Declarations of functions defined in this unit
extern "C" void fn_801E4828(Unk801E4F60* pObj);

extern "C" void fn_801AF628(RPGrpRenderer* pRenderer, u8 viewNo,
                            RPGrpCamera* pCamera, RPGrpScreen* pScreen);

/**
 * @brief Creates the object of this unit
 *
 * @param a Unknown
 * @param b Unknown
 * @param c Unknown
 */
extern "C" void fn_801E5140(u8 a, u8 b, u8 c) {
    lbl_804BF6F8 = new Unk801E4F60(a, b, c);
}

// TODO(fork): 99.91% registers: retail keeps field_0x64 in r3 before the 9 compare

/**
 * @brief Destroys the object of this unit
 */
extern "C" void fn_801E5090() {
    delete lbl_804BF6F8;
    lbl_804BF6F8 = NULL;
}

Unk801E4F60::Unk801E4F60(u8 a, u8 b, u8 c) : field_0x60(a) {
    field_0x61 = b;
    field_0x62 = c;
    mpModel = NULL;

    RPGrpCamera* pCamera = new RPGrpCamera;
    this->pCamera = pCamera;
    pCamera->mCameraType = RPGrpCamera::ECameraType_LookAt;

    RPGrpScreen* pScreen = new RPGrpScreen;
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    pScreen->SetNearZ(20.0f);

    fn_801AF628(RPGrpRenderer::GetCurrent(), field_0x60,
                this->pCamera, pScreen);
    RPGrpRenderer::GetCurrent()
        ->GetView(field_0x60)
        ->SetDrawScene(field_0x61);
}

/**
 * @brief Creates the models of this object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801E4CFC(Unk801E4F60* pObj) {
    EGG::Archive* pArchive =
        RPSysResourceManager::instance()->GetStaticCommonArchive();
    RPGrpModelResManager* pResMgr = RPGrpModelResManager::GetCurrent();

    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, "G3D/PT_menu_BG_model.brres");
    RPGrpHandle handle =
        pResMgr->CreateData(RPGrpModelResManager::Type_ResFile, pFile);

    pObj->pModel =
        RPGrpModel::Construct(handle, "PT_menu_BG_model", 1, 0, 0);
    pObj->pModel->SetDrawScene(pObj->field_0x61);
    pObj->pModel->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Chr, 1);
    pObj->pModel->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Clr, 1);
    pObj->pModel->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_TexSrt, 1);

    if (EGG::Screen::GetTVMode() == EGG::Screen::TV_MODE_STD) {
        pObj->pModel->GetModelAnm()->RegistFromResFile(
            RPGrpModelAnm::Anm_Chr, 0, handle, "PT_menu_BG_4_3");
    } else {
        pObj->pModel->GetModelAnm()->RegistFromResFile(
            RPGrpModelAnm::Anm_Chr, 0, handle, "PT_menu_BG_16_9");
    }
    pObj->pModel->GetModelAnm()->RegistFromResFile(
        RPGrpModelAnm::Anm_Clr, 0, handle, "PT_menu_BG_model");
    pObj->pModel->GetModelAnm()->RegistFromResFile(
        RPGrpModelAnm::Anm_TexSrt, 0, handle, "PT_menu_BG_model");

    if (pObj->field_0x62 != 0) {
        pFile = RPSysResourceManager::GetFileFromArchive(
            pArchive, "G3D/PT_menu_TV_model.brres");
        RPGrpHandle tvHandle =
            pResMgr->CreateData(RPGrpModelResManager::Type_ResFile, pFile);

        pObj->pModel2 =
            RPGrpModel::Construct(tvHandle, "PT_menu_TV_model", 1, 0, 0);
        pObj->pModel2->SetDrawScene(pObj->field_0x61);
        pObj->pModel2->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Chr, 1);
        pObj->pModel2->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Clr, 1);
        pObj->pModel2->GetModelAnm()->RegistFromResFile(
            RPGrpModelAnm::Anm_Chr, 0, tvHandle, "PT_menu_TV_model");
        pObj->pModel2->GetModelAnm()->RegistFromResFile(
            RPGrpModelAnm::Anm_Clr, 0, tvHandle, "PT_menu_TV_model");
    }
}

/**
 * @brief Configures the models and the camera of this object
 *
 * @param pObj Unknown object
 * @param index Unknown index
 */
extern "C" void fn_801E4A88(Unk801E4F60* pObj, s32 index) {
    pObj->pCamera->mPosition = EGG::Vector3f(0.0f, 0.0f,
                                            65.0f);
    pObj->pCamera->mTarget =
        EGG::Vector3f(0.0f, 0.0f, 0.0f);
    pObj->pCamera->mUp = EGG::Vector3f(0.0f, 1.0f, 0.0f);

    pObj->mPos = EGG::Vector3f::zero;

    pObj->pModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_Chr, 0,
                                      0.0f);
    pObj->pModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_Clr, 0,
                                      0.0f);
    pObj->pModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_TexSrt, 0,
                                      0.0f);

    if (pObj->field_0x62 != 0) {
        pObj->field_0x64 = index;

        RPPartySystemData data =
            RPSysSaveDataMgr::instance()->getPartySystemData();

        f32 frame = 8.0f;

        for (s32 i = 0; i < 9; i++) {
            if (!data.isGameOpen(fn_801E718C(i))) {
                frame = (f32)i - 1.0f;
                break;
            }
        }

        pObj->pModel2->GetModelAnm()->Start(RPGrpModelAnm::Anm_Clr, 0, frame);
        pObj->pModel2->GetModelAnm()->SetUpdateRate(RPGrpModelAnm::Anm_Clr, 0,
                                                   0.0f);

        pObj->field_0x68 = 0.0f;

        if (pObj->field_0x64 != 9) {
            pObj->field_0x68 = (f32)fn_801E7118(pObj->field_0x64) * 40.0f;
        }

        pObj->pModel2->GetModelAnm()->Start(RPGrpModelAnm::Anm_Chr, 0,
                                           pObj->field_0x68);
        f32 rate = lbl_804BDCB0;
        pObj->field_0x6C = rate;
        pObj->pModel2->GetModelAnm()->SetUpdateRate(RPGrpModelAnm::Anm_Chr, 0,
                                                   rate);
    }
}

/**
 * @brief Draws the background model on the camera of this object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801E49D8(Unk801E4F60* pObj) {
    pObj->pCamera->CalcMatrix();

    EGG::Matrix34f mtx;
    mtx.makeIdentity();
    mtx._03 = pObj->mPos.x;
    mtx._13 = pObj->mPos.y;
    mtx._23 = pObj->mPos.z;

    nw4r::g3d::ScnObj* pScnObj = pObj->pModel->GetScnObj();

    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }

    nw4r::math::VEC3& rScale =
        const_cast<nw4r::math::VEC3&>(pObj->pModel->GetBaseScale());
    f32 one = 1.0f;

    rScale.z = one;
    rScale.y = one;
    rScale.x = one;

    pObj->pModel->UpdateFrame();
    pObj->pModel->Calc();
    pObj->pModel->Entry();

    if (pObj->field_0x62 != 0) {
        fn_801E4828(pObj);
    }
}

/**
 * @brief Updates the animation frame of the secondary model and draws it
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801E4828(Unk801E4F60* pObj) {
    f32 frame =
        pObj->pModel2->GetModelAnm()->GetFrame(RPGrpModelAnm::Anm_Chr, 0);

    if (pObj->field_0x64 != 9) {
        f32 max = (f32)fn_801E7118(pObj->field_0x64) * 40.0f;

        if ((frame <= max &&
             frame >= max - 1.01f * pObj->field_0x6C) ||
            (frame <= 360.0f + max &&
             frame >= (360.0f + max) - 1.01f * pObj->field_0x6C)) {
            pObj->field_0x6C = 0.0f;
            pObj->pModel2->GetModelAnm()->SetFrame(RPGrpModelAnm::Anm_Chr, 0,
                                                  max);
        } else {
            pObj->field_0x6C = lbl_804BDCB4;
        }
    } else {
        pObj->field_0x6C = lbl_804BDCB0;
    }

    pObj->pModel2->GetModelAnm()->SetUpdateRate(RPGrpModelAnm::Anm_Chr, 0,
                                                pObj->field_0x6C);

    EGG::Matrix34f mtx;
    mtx.makeIdentity();
    mtx._03 = pObj->mPos.x;
    mtx._13 = pObj->mPos.y;
    mtx._23 = pObj->mPos.z;

    nw4r::g3d::ScnObj* pScnObj = pObj->pModel2->GetScnObj();

    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }

    nw4r::math::VEC3& rScale =
        const_cast<nw4r::math::VEC3&>(pObj->pModel2->GetBaseScale());
    f32 one = 1.0f;

    rScale.z = one;
    rScale.y = one;
    rScale.x = one;

    pObj->pModel2->UpdateFrame();
    pObj->pModel2->Calc();
    pObj->pModel2->Entry();
}

// TODO(fork): 99.94% registers: retail keeps field_0x64 in r3 before the 9 compare
