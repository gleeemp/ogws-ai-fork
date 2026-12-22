// Behaviour-equivalent tier: copies the matrix and removes the model's base scale from the
// three basis rows, leaving the translation column as it was.
#include <types.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <nw4r/math.h>

extern "C" void GetModelBaseScaleInvalidatedMtx__19RPSysKokeshiManagerFPQ34nw4r4math5MTX34P10RPGrpModelPCQ34nw4r4math5MTX34(
    void* /* pThis */, nw4r::math::MTX34* pOut, RPGrpModel* pModel,
    const nw4r::math::MTX34* pIn) {

    const nw4r::math::VEC3& rScale = pModel->GetBaseScale();
    nw4r::math::VEC3 scaleInv(1.0f / rScale.x, 1.0f / rScale.y, 1.0f / rScale.z);

    nw4r::math::MTX34Copy(pOut, pIn);

    pOut->_00 *= scaleInv.x;
    pOut->_01 *= scaleInv.y;
    pOut->_02 *= scaleInv.z;

    pOut->_10 *= scaleInv.x;
    pOut->_11 *= scaleInv.y;
    pOut->_12 *= scaleInv.z;

    pOut->_20 *= scaleInv.x;
    pOut->_21 *= scaleInv.y;
    pOut->_22 *= scaleInv.z;
}
