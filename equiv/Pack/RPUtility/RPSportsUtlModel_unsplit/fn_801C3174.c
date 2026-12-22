// Behaviour-equivalent tier: setter storing a caller's vector into the object's second vector, at
// 0x1C. It pairs with fn_801C316C, the getter for the same VEC3.
#include <Pack/types_pack.h>

#include <nw4r/math.h>

/**
 * @brief Sports utility model
 *
 * Vectors at 0x10, 0x1C, 0x28, 0x34, 0x40 and 0x4C, each with a getter and a setter, then a float
 * and an object at 0x58 and 0x5C.
 */
class RPSportsUtlModel {
public:
    char unk00[0x10 - 0x0]; // at 0x0
    nw4r::math::VEC3 mVectors[6]; // at 0x10
};

extern "C" void fn_801C3174(RPSportsUtlModel* pThis, const nw4r::math::VEC3* pVec) {
    pThis->mVectors[1] = *pVec;
}
