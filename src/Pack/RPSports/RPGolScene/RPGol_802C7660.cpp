#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <egg/core/eggController.h>

/**
 * @brief Builds a rumble pattern from its layout text
 *
 * @param pObj Object holding the pattern and its frame count
 * @param pSrc Layout text: 16 cells, then 16 more
 * @param value Frame count
 */
extern "C" void fn_802C7678(RPGolClub795C* pObj, const char* pSrc, s32 value) {
    pObj->m4 = 0;
    pObj->m6 = 0;

    for (int i = 0; i < 16; i++) {
        if (pSrc[i] == '*') {
            pObj->m4 |= 1 << i;
        }
    }

    for (int i = 0; i < 16; i++) {
        if (pSrc[i + 0x10] == '*') {
            pObj->m6 |= 1 << i;
        }
    }

    for (int i = 0; i < 16; i++) {
        pObj->m8[i] = (pObj->m4 & (1 << i)) ? '*' : '-';
    }

    int j;
    for (int i = 0; i < 16; i++) {
        j = i + 0x10;
        pObj->m8[j] = (pObj->m6 & (1 << i)) ? '*' : '-';
    }

    pObj->m28 = value;
}

/**
 * @brief Starts this object's rumble pattern on the given controller
 *
 * @param pObj Object holding the pattern and its frame count
 * @param pController Controller to rumble
 */
extern "C" void fn_802C7660(RPGolClub795C* pObj,
                           EGG::CoreController* pController) {
    pController->startPatternRumble(pObj->m8, pObj->m28, false);
}
