// Behaviour-equivalent tier: getter for the pointer stored at 0x5C. Like fn_801C3220 and
// fn_801C3228 for the float at 0x58, it has no setter in this unit: the member is written by the
// unit's constructor and read here only.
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
    void* mObject; // at 0x5C
};

extern "C" void* fn_801C3230(RPSportsUtlModel* pThis) {
    return pThis->mObject;
}
