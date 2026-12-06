#include <Pack/RPUtility.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

// Declarations of data defined in this unit
extern "C" u32 lbl_803C1870[4];

// Declarations of data defined in other units
extern "C" void* lbl_804BF698;

// Declarations of functions defined in other units
extern "C" void* fn_801C15D4(void* pResMgr, const char* pName, u32 archive);

//! Declared by its mangled name: the retail build passes no matrix argument
extern "C" void SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
    nw4r::g3d::ScnObj* pScnObj, nw4r::g3d::ScnObj::ScnObjMtxType type);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pStub);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void* __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pStub,
                                           int freeFlag);

/**
 * @brief Object operated on by this unit
 */
struct UnkModelDebug {
    void** mpVtbl;       // at 0x0
    RPGrpModel* mpModel; // at 0x4
};

/**
 * @brief View of EGG::ModelBoundingInfo's unknown float
 */
struct UnkBoundingInfo {
    u8 pad_00[0x4]; // at 0x0
    f32 unk4;       // at 0x4
};

/**
 * @brief View of RPGrpModel's bounding information pointer
 */
struct UnkRPGrpModel {
    u8 pad_00[0x34];       // at 0x0
    UnkBoundingInfo* mpBV; // at 0x34
};

/**
 * @brief Enters the model into the draw list
 *
 * @param pObj Model debug object
 */
extern "C" void fn_801C177C(UnkModelDebug* pObj) {
    pObj->mpModel->Entry();
}

/**
 * @brief Calculates the model
 *
 * @param pObj Model debug object
 */
extern "C" void fn_801C1784(UnkModelDebug* pObj) {
    pObj->mpModel->Calc();
}

/**
 * @brief Updates the animation of the model
 *
 * @param pObj Model debug object
 */
extern "C" void fn_801C178C(UnkModelDebug* pObj) {
    pObj->mpModel->UpdateFrame();
}

/**
 * @brief Applies the specified scale to the model
 *
 * @param pObj Model debug object
 * @param pScale Model scale
 */
extern "C" void fn_801C1794(UnkModelDebug* pObj,
                            const nw4r::math::VEC3* pScale) {
    RPGrpModel* pModel = pObj->mpModel;
    nw4r::g3d::ScnObj* pScnObj = pModel->GetScnObj();

    if (pScnObj != NULL) {
        SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
            pScnObj, nw4r::g3d::ScnObj::MTX_LOCAL);
    }

    pModel->SetBaseScale(*pScale);
}

/**
 * @brief Creates the bounding information of the model
 *
 * @param pObj Model debug object
 */
extern "C" void fn_801C17F8(UnkModelDebug* pObj) {
    RPGrpModel* pModel = pObj->mpModel;

    pModel->CreateBoundingInfo(RPGrpModel::BoundOption_Sphere);

    //! @bug EGG::ModelBoundingInfo has no accessor for this field
    ((UnkRPGrpModel*)pModel)->mpBV->unk4 = 1.0f;
}

/**
 * @brief Creates the model from the specified archive
 *
 * @param pObj Model debug object
 * @param pName Name of the resource file
 * @param pModelName Name of the model resource
 * @param archive Archive type
 * @param typeOption Model type options
 * @param bufferOption Model buffer options
 * @return Handle of the created resource
 */
extern "C" u16 fn_801C1838(UnkModelDebug* pObj, const char* pName,
                           const char* pModelName, u32 archive, u32 typeOption,
                           u32 bufferOption) {
    void* pData = fn_801C15D4(lbl_804BF698, pName, archive);

    RPGrpHandle handle = RPGrpModelResManager::GetCurrent()->CreateData(
        RPGrpModelResManager::Type_ResFile, pData);

    pObj->mpModel =
        RPGrpModel::Construct(handle, pModelName, 2, typeOption, bufferOption);

    return handle;
}

/**
 * @brief Destroys and optionally frees the specified model debug object
 *
 * @param pObj Model debug object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed model debug object
 */
extern "C" void* fn_801C18B0(UnkModelDebug* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Constructs the model debug object
 *
 * @param pObj Model debug object
 * @return Constructed model debug object
 */
extern "C" void* fn_801C1908(UnkModelDebug* pObj) {
    __ct__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj);

    pObj->mpModel = NULL;
    pObj->mpVtbl = (void**)lbl_803C1870;

    return pObj;
}
