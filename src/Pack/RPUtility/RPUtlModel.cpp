#include <Pack/RPUtility/RPUtlModel.h>

#include <Pack/RPGraphics/RPGrpModel.h>

#include <nw4r/g3d.h>
#include <nw4r/math.h>

// Declarations of functions defined in other units
extern "C" void fn_801BE098(nw4r::math::MTX34* pMtx,
                            const nw4r::math::VEC3* pPos,
                            const nw4r::math::MTX33* pRot);

// Default model parameters, set up by another unit
extern nw4r::math::VEC3 lbl_804A4770;
extern nw4r::math::VEC3 lbl_804A47A0;
extern nw4r::math::MTX33 lbl_804A47AC;

// Default draw group of new models, set by another unit
extern u32 lbl_804BF680;

/**
 * @brief Enters the model of this object into the draw list
 *
 * @param pObj Object whose model is entered
 */
extern "C" void fn_801BE340(Unk803C17E8* pObj) {
    pObj->mpModel->Entry();
}

/**
 * @brief Places the model of this object and updates it
 *
 * @param pObj Object whose model is placed
 */
extern "C" void fn_801BE348(Unk803C17E8* pObj) {
    nw4r::math::MTX34 mtx;

    fn_801BE098(&mtx, &pObj->mPos, &pObj->mRot);

    nw4r::g3d::ScnObj* pScnObj = pObj->mpModel->GetScnObj();
    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }

    pObj->mpModel->SetBaseScale(pObj->mScale);
    pObj->mpModel->UpdateFrame();
    pObj->mpModel->Calc();
}

/**
 * @brief Constructs the model of this object
 *
 * @param pObj Object whose model is constructed
 * @param handle Model resource handle
 * @param pName Model resource name
 * @param viewNo Model view index
 * @param drawGroup Model draw group, or -1 for the default one
 * @param drawScene Model draw scene
 * @param bufferOption Model buffer options
 */
extern "C" void fn_801BE3CC(Unk803C17E8* pObj, RPGrpHandle handle,
                            const char* pName, int viewNo, int drawGroup,
                            u8 drawScene, u32 bufferOption) {
    if (drawGroup == -1) {
        drawGroup = lbl_804BF680;
    }

    pObj->mpModel = RPGrpModel::Construct(handle, pName, viewNo, 0, bufferOption);

    pObj->mpModel->mDrawGroup = drawGroup;
    pObj->mpModel->SetDrawScene(drawScene);
}

/**
 * @brief Row view of a 3x3 matrix (0x24 bytes)
 *
 * The target copies the matrix one 12-byte row at a time (a pair of words and
 * a single), which is what an array of three 12-byte elements compiles to.
 * nw4r::math::MTX33 is one 9-word union and copies flat.
 */
struct RPUtlModelMtx {
    f32 row0[3]; // at 0x0
    f32 row1[3]; // at 0xC
    f32 row2[3]; // at 0x18
};

/**
 * @brief Constructor
 */
Unk803C17E8::Unk803C17E8() {
    mpModel = NULL;

    mPos = lbl_804A4770;
    *(RPUtlModelMtx*)&mRot = *(RPUtlModelMtx*)&lbl_804A47AC;
    mScale = lbl_804A47A0;
}

/**
 * @brief Sets the default draw group of new models
 *
 * @param drawGroup New default draw group
 */
extern "C" void fn_801BE514(u32 drawGroup) {
    lbl_804BF680 = drawGroup;
}
