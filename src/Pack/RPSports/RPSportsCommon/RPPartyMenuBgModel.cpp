#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPSystem/RPPartySystemData.h>
#include <Pack/RPSystem/RPSysSaveDataMgr.h>

// Declarations of functions defined in other units
extern "C" void __dt__18IRPSysHostIOSocketFv(IRPSysHostIOSocket* pSocket,
                                             int freeFlag);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pStub, int freeFlag);
extern "C" s32 fn_801E7118();
extern "C" s32 fn_801E718C(s32 idx);

/**
 * @brief Object operated on by this unit
 */
class Unk801E4F60 : public RP_DEBUG_STUB_1 {
public:
    // total size: 0x7C
    void* field_0x4;               // offset 0x4, size 0x4
    u8 pad_08[0x4];                // offset 0x8, size 0x4
    void* field_0xC;               // offset 0xC, size 0x4
    f32 field_0x10;                // offset 0x10, size 0x4
    f32 field_0x14;                // offset 0x14, size 0x4
    f32 field_0x18;                // offset 0x18, size 0x4
    u8 pad_1C[0x5C - 0x1C];        // offset 0x1C, size 0x40
    void* field_0x5C;              // offset 0x5C, size 0x4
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
extern "C" f32 lbl_804C1EC8;

// Declarations of data defined in other units
extern "C" f32 lbl_804C1EB8;
extern "C" f32 lbl_804C1EBC;
extern "C" f32 lbl_804C1EC0;
extern "C" f32 lbl_804C1EC4;
extern "C" f32 lbl_804C1ED8;
extern "C" f32 lbl_804C1EDC;
extern "C" f32 lbl_804BDCB0;
extern "C" f32 lbl_804BDCB4;

// Declarations of functions defined in this unit
extern "C" void fn_801E4828(Unk801E4F60* pObj);

extern "C" void fn_801C2FDC(void* pObj);
extern "C" void fn_801AF628(RPGrpRenderer* pRenderer, u8 viewNo,
                            RPGrpCamera* pCamera, RPGrpScreen* pScreen);
extern "C" u8 lbl_803C2418[];
extern "C" f32 lbl_804C1EE4;

extern "C" Unk801E4F60* fn_801E4F60(Unk801E4F60* pObj, u8 a, u8 b, u8 c) {
    fn_801C2FDC(pObj);
    pObj->field_0x60 = a;
    *(void**)pObj = lbl_803C2418;
    pObj->field_0x4 = lbl_803C2418 + 0xC;
    pObj->field_0xC = lbl_803C2418 + 0x20;
    pObj->field_0x61 = b;
    pObj->field_0x62 = c;
    pObj->field_0x5C = NULL;

    RPGrpCamera* pCamera = new RPGrpCamera;
    pObj->pCamera = pCamera;
    pCamera->mCameraType = RPGrpCamera::ECameraType_LookAt;

    RPGrpScreen* pScreen = new RPGrpScreen;
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    pScreen->SetNearZ(lbl_804C1EE4);

    fn_801AF628(RPGrpRenderer::GetCurrent(), pObj->field_0x60,
                pObj->pCamera, pScreen);
    RPGrpRenderer::GetCurrent()
        ->GetView(pObj->field_0x60)
        ->SetDrawScene(pObj->field_0x61);

    return pObj;
}

/**
 * @brief Creates the object of this unit
 *
 * @param a Unknown
 * @param b Unknown
 * @param c Unknown
 */
extern "C" void fn_801E5140(u8 a, u8 b, u8 c) {
    Unk801E4F60* pObj = (Unk801E4F60*)::operator new(0x7C);

    if (pObj != NULL) {
        pObj = fn_801E4F60(pObj, a, b, c);
    }

    lbl_804BF6F8 = pObj;
}

/**
 * @brief Configures the models and the camera of this object
 *
 * @param pObj Unknown object
 * @param index Unknown index
 */
extern "C" void fn_801E4A88(Unk801E4F60* pObj, s32 index) {
    pObj->pCamera->mPosition = EGG::Vector3f(lbl_804C1EC4, lbl_804C1EC4,
                                            lbl_804C1ED8);
    pObj->pCamera->mTarget =
        EGG::Vector3f(lbl_804C1EC4, lbl_804C1EC4, lbl_804C1EC4);
    pObj->pCamera->mUp = EGG::Vector3f(lbl_804C1EC4, lbl_804C1EC8, lbl_804C1EC4);

    EGG::Vector3f zero = EGG::Vector3f::zero;

    pObj->field_0x10 = zero.x;
    pObj->field_0x14 = zero.y;
    pObj->field_0x18 = zero.z;

    pObj->pModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_Chr, 0,
                                      lbl_804C1EC4);
    pObj->pModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_Clr, 0,
                                      lbl_804C1EC4);
    pObj->pModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_TexPat, 0,
                                      lbl_804C1EC4);

    if (pObj->field_0x62 != 0) {
        pObj->field_0x64 = index;

        RPPartySystemData data =
            RPSysSaveDataMgr::instance()->getPartySystemData();

        f32 frame = lbl_804C1EDC;

        for (s32 i = 0; i < 9; i++) {
            if (!data.isGameOpen(fn_801E718C(i))) {
                frame = (f32)i - lbl_804C1EC8;
                break;
            }
        }

        pObj->pModel2->GetModelAnm()->Start(RPGrpModelAnm::Anm_Clr, 0, frame);
        pObj->pModel2->GetModelAnm()->SetUpdateRate(RPGrpModelAnm::Anm_Clr, 0,
                                                   lbl_804C1EC4);

        pObj->field_0x68 = lbl_804C1EC4;

        if (pObj->field_0x64 != 9) {
            pObj->field_0x68 = (f32)fn_801E7118() * lbl_804C1EB8;
        }

        pObj->pModel2->GetModelAnm()->Start(RPGrpModelAnm::Anm_Chr, 0,
                                           pObj->field_0x68);
        pObj->field_0x6C = lbl_804BDCB0;
        pObj->pModel2->GetModelAnm()->SetUpdateRate(RPGrpModelAnm::Anm_Chr, 0,
                                                   lbl_804BDCB0);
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
    mtx._03 = pObj->field_0x10;
    mtx._13 = pObj->field_0x14;
    mtx._23 = pObj->field_0x18;

    nw4r::g3d::ScnObj* pScnObj = pObj->pModel->GetScnObj();

    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }

    nw4r::math::VEC3& rScale =
        const_cast<nw4r::math::VEC3&>(pObj->pModel->GetBaseScale());
    f32 one = lbl_804C1EC8;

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
 * @brief Destroys the object of this unit
 */
extern "C" void fn_801E5090() {
    delete lbl_804BF6F8;
    lbl_804BF6F8 = NULL;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" Unk801E4F60* fn_801E50D4(Unk801E4F60* pObj,
                                    int freeFlag) DECOMP_DONT_INLINE;
extern "C" Unk801E4F60* fn_801E50D4(Unk801E4F60* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__18IRPSysHostIOSocketFv((IRPSysHostIOSocket*)((u8*)pObj + 0x4),
                                         0);
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys the object owning the specified socket
 *
 * @param pSocket Socket held by the owning object
 * @param freeFlag Whether the object should be freed
 */
extern "C" Unk801E4F60* fn_801E51A4(IRPSysHostIOSocket* pSocket,
                                    int freeFlag) DECOMP_DONT_INLINE;
extern "C" Unk801E4F60* fn_801E51A4(IRPSysHostIOSocket* pSocket, int freeFlag) {
    return fn_801E50D4((Unk801E4F60*)((u8*)pSocket - 0x4), freeFlag);
}

/**
 * @brief Destroys the object at the second base of the specified object
 *
 * @param pObj Second base of the owning object
 * @param freeFlag Whether the object should be freed
 */
extern "C" Unk801E4F60* fn_801E51AC(void* pObj, int freeFlag) DECOMP_DONT_INLINE;
extern "C" Unk801E4F60* fn_801E51AC(void* pObj, int freeFlag) {
    return fn_801E50D4((Unk801E4F60*)((u8*)pObj - 0x8), freeFlag);
}
