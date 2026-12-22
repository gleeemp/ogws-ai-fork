// Behaviour-equivalent tier: looks up the two clothes texture names for a clothes type and sex in the
// clothes name table and writes them out.
#include <Pack/RPSports/RPSportsCommon/RPSportsBodyManager.h>

// Extern Data
extern "C" const char* const lbl_803C1D78[][2][2]; // Clothes texture names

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
