// Behaviour-equivalent tier: setter for the float at 0x58. It is the setter that pairs with
// fn_801C3220, the getter for the same float.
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
    f32 mFloat; // at 0x58
};

extern "C" void fn_801C3228(RPSportsUtlModel* pThis, f32 value) {
    pThis->mFloat = value;
}
