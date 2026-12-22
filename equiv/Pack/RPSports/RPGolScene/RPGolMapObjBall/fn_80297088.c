// Behaviour-equivalent tier: tests whether the ball's shot state is one of the
// three strokes the contact update supports; written from the disassembly and
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>

/**
 * @brief Tests whether the object's state is 6, 10 or 11
 *
 * @param pObj Object
 */
extern "C" BOOL fn_80297088(RPGolSimulateManagerObj* pObj) {
    return pObj->field_90 == 6 || pObj->field_90 == 10 || pObj->field_90 == 11;
}
