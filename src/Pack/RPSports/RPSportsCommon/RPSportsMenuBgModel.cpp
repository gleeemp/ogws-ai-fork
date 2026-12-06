#include <Pack/RPSports/RPSportsCommon.h>

// Declarations of functions defined in other units
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);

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
