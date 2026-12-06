#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <Pack/RPGraphics/RPGrpModel.h>

#include <nw4r/g3d.h>
#include <nw4r/math.h>

// Declarations of functions defined in other units
extern "C" void fn_801BE098(nw4r::math::MTX34* pMtx,
                            const nw4r::math::VEC3* pPos,
                            const nw4r::math::MTX33* pRot);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __ct__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pStub);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pStub,
                                           int freeFlag);

// Vtable of the class implemented by this unit
extern void* lbl_803C17E8[];

// Default model parameters, set up by another unit
extern f32 lbl_804A4770[];
extern f32 lbl_804A47A0[];
extern f32 lbl_804A47AC[];

// Default draw group of new models, set by another unit
extern u32 lbl_804BF680;

/**
 * @brief Model, as seen by this unit
 */
struct RPGrpModelLayout {
    u8 mViewNo;    // offset 0x0, size 0x1
    u8 mDrawScene; // offset 0x1, size 0x1
    u8 mDrawGroup; // offset 0x2, size 0x1
};

/**
 * @brief Object operated on by this unit
 */
struct Unk801BE340 {
    u8 pad_00[0x4];                // offset 0x0, size 0x4
    RPGrpModel* field_0x04;        // offset 0x4, size 0x4
    nw4r::math::VEC3 field_0x08;   // offset 0x8, size 0xC
    nw4r::math::MTX33 field_0x14;  // offset 0x14, size 0x24
    nw4r::math::VEC3 field_0x38;   // offset 0x38, size 0xC
};

/**
 * @brief Enters the model of this object into the draw list
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801BE340(Unk801BE340* pObj) {
    pObj->field_0x04->Entry();
}

/**
 * @brief Places the model of this object and updates it
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801BE348(Unk801BE340* pObj) {
    nw4r::math::MTX34 mtx;

    fn_801BE098(&mtx, &pObj->field_0x08, &pObj->field_0x14);

    nw4r::g3d::ScnObj* pScnObj = pObj->field_0x04->GetScnObj();
    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }

    pObj->field_0x04->SetBaseScale(pObj->field_0x38);
    pObj->field_0x04->UpdateFrame();
    pObj->field_0x04->Calc();
}

/**
 * @brief Constructs the model of this object
 *
 * @param pObj Unknown object
 * @param handle Model resource handle
 * @param pName Model resource name
 * @param viewNo Model view index
 * @param drawGroup Model draw group, or -1 for the default one
 * @param drawScene Model draw scene
 * @param bufferOption Model buffer options
 */
extern "C" void fn_801BE3CC(Unk801BE340* pObj, RPGrpHandle handle,
                            const char* pName, int viewNo, int drawGroup,
                            u8 drawScene, u32 bufferOption) {
    if (drawGroup == -1) {
        drawGroup = lbl_804BF680;
    }

    pObj->field_0x04 = RPGrpModel::Construct(handle, pName, viewNo, 0, bufferOption);

    ((RPGrpModelLayout*)pObj->field_0x04)->mDrawGroup = drawGroup;
    ((RPGrpModelLayout*)pObj->field_0x04)->mDrawScene = drawScene;
}

/**
 * @brief Constructor
 *
 * @param pObj Unknown object
 */
extern "C" Unk801BE340* fn_801BE444(Unk801BE340* pObj) {
    __ct__15RP_DEBUG_STUB_2Fv((RP_DEBUG_STUB_2*)pObj);
    *(void***)pObj = lbl_803C17E8;
    pObj->field_0x04 = NULL;

    pObj->field_0x08 = (*(nw4r::math::VEC3*)lbl_804A4770);
    pObj->field_0x14 = (*(nw4r::math::MTX33*)lbl_804A47AC);
    pObj->field_0x38 = (*(nw4r::math::VEC3*)lbl_804A47A0);

    return pObj;
}

/**
 * @brief Sets the default draw group of new models
 *
 * @param drawGroup New default draw group
 */
extern "C" void fn_801BE514(u32 drawGroup) {
    lbl_804BF680 = drawGroup;
}

/**
 * @brief Destructor
 *
 * @param pObj Unknown object
 * @param freeFlag Whether to free the object
 */
extern "C" Unk801BE340* fn_801BE51C(Unk801BE340* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv((RP_DEBUG_STUB_2*)pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
