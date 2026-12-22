#include <Pack/RPGraphics/IRPGrpModelCallback.h>
#include <Pack/RPGraphics/RPGrpModel.h>

/**
 * @brief Registers two models and builds the bounding info of the first
 *
 * The models report their matrices to the caller's object, from its second
 * word on.
 *
 * @param pObj Caller's object
 * @param pModel First model
 * @param pModel2 Second model
 */
extern "C" void fn_8034F444(void* pObj, RPGrpModel* pModel,
                            RPGrpModel* pModel2) {
    // The caller's object keeps both models at words 2 and 3
    RPGrpModel** ppModels = (RPGrpModel**)pObj;
    ppModels[2] = pModel;
    ppModels[3] = pModel2;

    // Both models report to the caller, or to no one when it has no object
    IRPGrpModelCallback* pCallback =
        pObj != NULL ? (IRPGrpModelCallback*)(ppModels + 1) : NULL;

    pModel->SetCallback(pCallback);

    if (pModel2 != NULL) {
        pModel2->SetCallback(pCallback);
    }

    pModel->CreateBoundingInfo(RPGrpModel::BoundOption_Sphere);
}
