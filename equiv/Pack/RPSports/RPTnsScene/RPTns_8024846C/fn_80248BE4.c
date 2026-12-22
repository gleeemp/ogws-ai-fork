#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8024846C.h>

extern "C" f32 lbl_804C30A8;

/**
 * @brief Resets the value at offset 0x34 and scales 0x18
 */
extern "C" void fn_80248BE4(Unk8024846C* pObj) {
    if (pObj->field_0x34 != 0) {
        f32 factor = lbl_804C30A8;
        f32 value = pObj->field_0x18.f;
        pObj->field_0x34 = 0;
        pObj->field_0x18.f = value * factor;
    }
}
