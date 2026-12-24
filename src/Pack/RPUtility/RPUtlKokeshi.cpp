#include <Pack/RPKernel/RPSysKokeshi.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelBoundingInfo.h>
#include <Pack/RPUtility/RPUtlKokeshi.h>

/**
 * @brief Constructor
 *
 * @param pGenInfo Mii generation parameters
 */
Unk803C1848::Unk803C1848(const RPSysKokeshiGenInfo* pGenInfo)
    : RPSysKokeshi(pGenInfo) {}

/**
 * @brief Destructor
 */
Unk803C1848::~Unk803C1848() {}

/**
 * @brief Loads the resources of this avatar and applies its light textures
 *
 * @param pKokeshi Mii avatar
 * @param pOverloadInfo Overload parameters
 */
extern "C" void fn_801C14EC(RPSysKokeshi* pKokeshi,
                            const RPSysKokeshiOverloadInfo* pOverloadInfo) {
    pKokeshi->RPSysKokeshi::LoadResource(pOverloadInfo);
    pKokeshi->ApplyLightTexture(0);
}

/**
 * @brief Creates the bounding information of all four models
 *
 * @param pKokeshi Mii avatar
 */
extern "C" void fn_801C144C(RPSysKokeshi* pKokeshi) {
    static f32 lbl_804BDC20 = 1.0f;

    RPGrpModel* pModel;

    pModel = pKokeshi->GetBodyModel();
    pModel->CreateBoundingInfo(RPGrpModel::BoundOption_Sphere);
    pModel->GetBoundingInfo()->unk4 = lbl_804BDC20;

    pModel = pKokeshi->GetNigaoeModel();
    pModel->CreateBoundingInfo(RPGrpModel::BoundOption_Sphere);
    pModel->GetBoundingInfo()->unk4 = lbl_804BDC20;

    pModel = pKokeshi->GetLeftHandModel();
    pModel->CreateBoundingInfo(RPGrpModel::BoundOption_Sphere);
    pModel->GetBoundingInfo()->unk4 = lbl_804BDC20;

    pModel = pKokeshi->GetRightHandModel();
    pModel->CreateBoundingInfo(RPGrpModel::BoundOption_Sphere);
    pModel->GetBoundingInfo()->unk4 = lbl_804BDC20;
}

/**
 * @brief Gets the left-hand model
 *
 * @param pKokeshi Mii avatar
 */
extern "C" RPGrpModel* fn_801C1444(RPSysKokeshi* pKokeshi) {
    return pKokeshi->GetLeftHandModel();
}

/**
 * @brief Gets the right-hand model
 *
 * @param pKokeshi Mii avatar
 */
extern "C" RPGrpModel* fn_801C143C(RPSysKokeshi* pKokeshi) {
    return pKokeshi->GetRightHandModel();
}

/**
 * @brief Sets the reverse culling of the body model
 *
 * @param pKokeshi Mii avatar
 * @param reverse Reverse culling value
 */
extern "C" void fn_801C141C(RPSysKokeshi* pKokeshi, int reverse) {
    pKokeshi->GetBodyModel()->SetReverseCulling(reverse != 0);
}
