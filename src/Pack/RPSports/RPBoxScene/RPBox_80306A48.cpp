#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBox_802CB9F4.h>

/**
 * @brief Clears a message for the boxing HUD
 *
 * @param pObj Message to clear
 */
extern "C" void fn_80306A48(Unk80306A48* pObj) {
    pObj->m00 = 0;
    pObj->m04 = 0;
    pObj->m08 = -1;
    pObj->m0C = 0.0f;
    pObj->m10 = 0.0f;
    pObj->m20 = 0;
    pObj->m24 = 0.0f;
    pObj->m28 = 0;
    pObj->m30 = 0;
    pObj->m34 = 0;
    pObj->m40 = 0;
    pObj->m44 = 2;
}
