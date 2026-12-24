#include <Pack/RPUtility.h>
#include <Pack/RPUtility/RPUtlLytBase.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelMaterial.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysTextWriter.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

#include <egg/gfxe.h>
#include <egg/math.h>

#include <nw4r/math.h>

#include <revolution/GX.h>

// Declarations of data defined in this unit
extern "C" const f32 lbl_804C1B3C;

/**
 * @brief Applies the specified easing function to a normalized value
 */
extern "C" f32 fn_801C32BC(int type, f32 value) {
    if (value < 0.0f) {
        value = 0.0f;
    }
    if (value > 1.0f) {
        value = 1.0f;
    }

    switch (type) {
    case 0:
        return value;
    case 1:
        value = EGG::Math<f32>::sin(value * lbl_804C1B3C * 0.5f);
        break;
    case 2:
        value = value * value;
        break;
    case 3:
        value = EGG::Math<f32>::sqrt(value);
        break;
    case 4:
        value = 0.5f *
                (1.0f - EGG::Math<f32>::cos(value * lbl_804C1B3C));
        break;
    default:
        value = 0.0f;
        break;
    }

    return value;
}

/**
 * @brief Adds the second vector to the first
 */
extern "C" EGG::Vector3f fn_801C32B4(const EGG::Vector3f* pVec) {
    return pVec[0] + pVec[1];
}

/**
 * @brief Multiplies the specified vector by the specified matrix
 */
extern "C" void fn_801C3250(nw4r::math::VEC3* pOut, const nw4r::math::MTX34* pMtx,
                           const nw4r::math::VEC3* pVec) {
    f32 x = pMtx->_00 * pVec->x + pMtx->_01 * pVec->y + pMtx->_02 * pVec->z;
    f32 y = pMtx->_10 * pVec->x + pMtx->_11 * pVec->y + pMtx->_12 * pVec->z;
    f32 z = pMtx->_20 * pVec->x + pMtx->_21 * pVec->y + pMtx->_22 * pVec->z;

    pOut->x = x;
    pOut->y = y;
    pOut->z = z;
}
