#include <Pack/RPSports/RPBowScene/RPBowLane.h>

/**
 * @brief Finds the lane object of the specified lane and reads its value
 *
 * @param pObj Lane holder
 */
extern "C" int fn_8034F53C(Unk803CAA20* pObj) {
    if (pObj->mUnkF4 == -1) {
        return 1;
    }

    return pObj->mLanes[pObj->mUnkF4].mpObj->VF_0x2C();
}
