#include <Pack/types_pack.h>

#include <egg/core/eggController.h>

/**
 * @brief Starts this object's rumble pattern on the given controller
 *
 * @param pObj Object holding the pattern and its frame count
 * @param pController Controller to rumble
 */
extern "C" void fn_802C7660(u8* pObj, EGG::CoreController* pController) {
    pController->startPatternRumble((const char*)(pObj + 0x8), *(s32*)(pObj + 0x28), false);
}

/**
 * @brief Builds a rumble pattern from its layout text
 *
 * @param pObj Object holding the pattern and its frame count
 * @param pSrc Layout text: 16 cells, then 4 more cells
 * @param value Frame count
 */
extern "C" void fn_802C7678(u8* pObj, const char* pSrc, s32 value) {
    *(u16*)(pObj + 0x4) = 0;
    *(u16*)(pObj + 0x6) = 0;

    for (int i = 0; i < 16; i++) {
        if (pSrc[i] == '*') {
            *(u16*)(pObj + 0x4) |= 1 << i;
        }
    }

    for (int i = 0; i < 16; i++) {
        if (pSrc[i + 0x10] == '*') {
            *(u16*)(pObj + 0x6) |= 1 << i;
        }
    }

    for (int i = 0; i < 16; i++) {
        pObj[0x8 + i] = (*(u16*)(pObj + 0x4) & (1 << i)) ? '*' : '-';
    }

    int j;
    for (int i = 0; i < 16; i++) {
        j = i + 0x10;
        pObj[0x8 + j] = (*(u16*)(pObj + 0x6) & (1 << i)) ? '*' : '-';
    }

    *(s32*)(pObj + 0x28) = value;
}
