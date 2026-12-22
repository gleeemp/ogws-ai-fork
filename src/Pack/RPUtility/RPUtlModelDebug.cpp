#include <Pack/RPUtility.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPUtility/RPUtlModelDebugObj.h>

// Declarations of data defined in other units
extern "C" void* lbl_804BF698;

// Declarations of functions defined in other units
extern "C" void* fn_801C15D4(void* pResMgr, const char* pName, u32 archive);

/**
 * @brief Constructs the model debug object
 */
Unk803C1870::Unk803C1870() : mpModel(NULL) {}

/**
 * @brief Destroys the model debug object
 */
Unk803C1870::~Unk803C1870() {}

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
extern "C" u16 fn_801C1838(Unk803C1870* pObj, const char* pName,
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
 * @brief Creates the bounding information of the model
 *
 * @param pObj Model debug object
 */
extern "C" void fn_801C17F8(Unk803C1870* pObj) {
    RPGrpModel* pModel = pObj->mpModel;

    pModel->CreateBoundingInfo(RPGrpModel::BoundOption_Sphere);

    // @bug The bound's own constructor already sets this scale to 1.0
    pModel->GetBoundingInfo()->unk4 = 1.0f;
}

/**
 * @brief Applies the specified scale and local matrix to the model
 *
 * @param pObj Model debug object
 * @param pScale Model scale
 * @param pMtx Model matrix, passed on to the model's scene object
 */
extern "C" void fn_801C1794(Unk803C1870* pObj,
                            const nw4r::math::VEC3* pScale,
                            const nw4r::math::MTX34* pMtx) {
    RPGrpModel* pModel = pObj->mpModel;
    nw4r::g3d::ScnObj* pScnObj = pModel->GetScnObj();

    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, pMtx);
    }

    pModel->SetBaseScale(*pScale);
}

/**
 * @brief Updates the animation of the model
 *
 * @param pObj Model debug object
 */
extern "C" void fn_801C178C(Unk803C1870* pObj) {
    pObj->mpModel->UpdateFrame();
}

/**
 * @brief Calculates the model
 *
 * @param pObj Model debug object
 */
extern "C" void fn_801C1784(Unk803C1870* pObj) {
    pObj->mpModel->Calc();
}

/**
 * @brief Enters the model into the draw list
 *
 * @param pObj Model debug object
 */
extern "C" void fn_801C177C(Unk803C1870* pObj) {
    pObj->mpModel->Entry();
}
