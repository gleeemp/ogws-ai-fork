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
