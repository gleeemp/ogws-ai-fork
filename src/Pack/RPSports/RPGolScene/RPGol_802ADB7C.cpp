#include <Pack/types_pack.h>

/**
 * @brief Adds to this object's value, saturating it at 1.0
 *
 * @param pObj Object
 * @param value Value to add
 */
extern "C" void fn_802ADB7C(u8* pObj, f32 value) {
    f32 result = *(f32*)(pObj + 0xB8) + value;
    *(f32*)(pObj + 0xB8) = (result > 1.0f) ? 1.0f : result;
}
