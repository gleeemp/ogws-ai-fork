#include <Pack/types_pack.h>
#include <egg/math/eggVector.h>

//! fabricated: retail copies three floats (a vector) from the argument to
//! offset 0x40 of the model; the owning class is not decompiled yet.
struct RPSportsUtlModel {
    char unk00[0x40 - 0x00];  // at 0x00
    EGG::Vector3f unk40;      // at 0x40
};

/**
 * @brief Stores a vector into the model
 *
 * @param pThis Model to update
 * @param pVec Vector to store
 */
extern "C" void fn_801C31E0(RPSportsUtlModel* pThis, const EGG::Vector3f* pVec) {
    pThis->unk40 = *pVec;
}
