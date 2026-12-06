#include <Pack/RPSports/RPSportsCommon/RPSportsBodyManager.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>

// Data left in the retail binary, not yet reproduced from source
extern const char lbl_803841D0[];   // Resource names
extern const char* const lbl_803C1D78[][2][2]; // Clothes texture names
extern const char* const lbl_803C1EF8[][2];     // Body file names
extern const char* lbl_804BDC58;    // Clothes file name
extern u16 lbl_804C1D60;            // Number of clothes types
extern char lbl_803C1F48[];         // Virtual function table

/**
 * @brief Gets the first clothes type reserved for friends
 */
extern "C" u16 fn_801D29B0(RPSportsBodyManager*) {
    return lbl_804C1D60;
}

/**
 * @brief Gets the number of clothes types reserved for friends
 */
extern "C" u16 fn_801D29B8(RPSportsBodyManager*) {
    return 0x18 - lbl_804C1D60;
}

/**
 * @brief Gets the model filename for the specified body type
 * @param bodyType Body model type
 * @param sex Mii's sex
 */
extern "C" const char* fn_801D2944(RPSportsBodyManager*, u16 bodyType, RFLSex sex) {
    return lbl_803C1EF8[bodyType][sex];
}

/**
 * @brief Gets the model index for the specified body type
 * @param bodyType Body model type
 * @param sex Mii's sex
 * @param height Mii's height
 * @param build Mii's build
 */
extern "C" u16 fn_801D29C8(RPSportsBodyManager*, u16, RFLSex, u32, u32) {
    return 0;
}

/**
 * @brief Gets the clothes model filename
 */
extern "C" const char* fn_801D29D0(RPSportsBodyManager*) {
    return lbl_804BDC58;
}

/**
 * @brief Gets the clothes texture names for the specified clothes type
 * @param clothesType Clothes type
 * @param sex Mii's sex
 * @param[out] ppNameA Name of the first clothes texture
 * @param[out] ppNameB Name of the second clothes texture
 */
extern "C" void fn_801D2914(RPSportsBodyManager*, u16 clothesType, RFLSex sex,
                            const char** ppNameA, const char** ppNameB) {
    *ppNameA = lbl_803C1D78[clothesType][sex][0];
    *ppNameB = lbl_803C1D78[clothesType][sex][1];
}

/**
 * @brief Gets the transformation matrix of the Mii's head joint
 * @param bodyType Body model type
 * @param pBodyModel Body model
 * @param[out] pMtx Transformation matrix
 */
extern "C" void fn_801D2880(RPSportsBodyManager*, u16, RPGrpModel* pBodyModel,
                            EGG::Matrix34f* pMtx) {
    RPSysKokeshiManager* pManager = RP_GET_INSTANCE(RPSysKokeshiManager);

    u16 idx = pBodyModel->GetJointIndex(lbl_803841D0 + 0x387);
    pBodyModel->GetWorldMtx(idx, pMtx);
    pManager->GetModelBaseScaleInvalidatedMtx(pMtx, pBodyModel, pMtx);
}

/**
 * @brief Gets the transformation matrix of the Mii's left hand joint
 * @param bodyType Body model type
 * @param pBodyModel Body model
 * @param[out] pMtx Transformation matrix
 */
extern "C" void fn_801D27B0(RPSportsBodyManager*, s16 bodyType,
                            RPGrpModel* pBodyModel, EGG::Matrix34f* pMtx) {
    RPSysKokeshiManager* pManager = RP_GET_INSTANCE(RPSysKokeshiManager);

    u16 idx;

    switch (bodyType) {
    case 0:
    case 1:
        idx = pBodyModel->GetJointIndex(lbl_803841D0 + 0x378);
        break;
    default:
        idx = pBodyModel->GetJointIndex(lbl_803841D0 + 0x37F);
        break;
    }

    pBodyModel->GetWorldMtx(idx, pMtx);
    pManager->GetModelBaseScaleInvalidatedMtx(pMtx, pBodyModel, pMtx);
}

/**
 * @brief Gets the transformation matrix of the Mii's right hand joint
 * @param bodyType Body model type
 * @param pBodyModel Body model
 * @param[out] pMtx Transformation matrix
 */
extern "C" void fn_801D26E0(RPSportsBodyManager*, s16 bodyType,
                            RPGrpModel* pBodyModel, EGG::Matrix34f* pMtx) {
    RPSysKokeshiManager* pManager = RP_GET_INSTANCE(RPSysKokeshiManager);

    u16 idx;

    switch (bodyType) {
    case 0:
    case 1:
        idx = pBodyModel->GetJointIndex(lbl_803841D0 + 0x369);
        break;
    default:
        idx = pBodyModel->GetJointIndex(lbl_803841D0 + 0x370);
        break;
    }

    pBodyModel->GetWorldMtx(idx, pMtx);
    pManager->GetModelBaseScaleInvalidatedMtx(pMtx, pBodyModel, pMtx);
}

/**
 * @brief Destroys this body manager and optionally frees it
 * @param freeFlag Whether the body manager should be freed
 * @return Destroyed body manager
 */
extern "C" RPSportsBodyManager* fn_801D2960(RPSportsBodyManager* pThis,
                                            int freeFlag) {
    if (pThis != NULL && freeFlag > 0) {
        ::operator delete(pThis);
    }

    return pThis;
}

/**
 * @brief Sets the virtual function table of this body manager
 *
 * @param ppVtbl Virtual function table
 */
extern "C" void fn_801D29A0(void** ppVtbl) {
    *ppVtbl = (void*)lbl_803C1F48;
}
