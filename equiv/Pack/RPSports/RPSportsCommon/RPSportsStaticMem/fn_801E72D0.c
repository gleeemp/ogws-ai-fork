// Behaviour-equivalent tier: initializes the static memory manager to its
// default state, clearing the tables and setting the first training game.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsStaticMem.h>

/**
 * @brief Initializes the static memory manager
 *
 * @param pObj Object
 */
extern "C" void fn_801E72D0(Unk801E7290* pObj) {
    pObj->field_0x4 = 0;
    pObj->field_0x8 = 2;
    pObj->mGame = RPSportsPlayerData::EGame_1st;
    pObj->field_0x10 = 0;

    for (int i = 0; i < 0x23; i++) {
        pObj->arr_0x14[i] = 0;
    }

    pObj->field_0xA0 = 0;
    pObj->field_0xAC = 0;
    pObj->field_0xB0 = 0;

    pObj->arr_0xA4[0] = 0;
    pObj->arr_0xB4[0] = 0;
    pObj->arr_0xC0[0] = 0;

    pObj->arr_0xA4[1] = 0;
    pObj->arr_0xB4[1] = 1;
    pObj->arr_0xC0[1] = 0;

    pObj->field_0xA8 = 0;
    pObj->arr_0xB4[2] = 2;
    pObj->arr_0xC0[2] = 0;

    pObj->field_0xCC = 0;
}
