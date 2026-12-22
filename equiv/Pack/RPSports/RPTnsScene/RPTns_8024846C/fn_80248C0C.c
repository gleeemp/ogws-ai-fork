#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8024846C.h>

extern "C" void* fn_801F9390(void* pMgr, s32 id);
extern "C" void fn_801F7EFC(void* pRes, f32 difficulty);
extern "C" void fn_801F7EC4(void* pRes, f32 success);

extern "C" void* lbl_804BF740;
extern "C" f32 lbl_804C30AC;
extern "C" f32 lbl_804C30B0;
extern "C" f32 lbl_804C30B4;
extern "C" f32 lbl_804C30B8;
extern "C" f32 lbl_804C30BC;

/**
 * @brief Moves the object's timing towards the requested one
 * @details Eases the success factor at 0x20 towards a value it adds 10% of
 * the argument to on each step, and the difficulty at 0x1C towards it by a
 * fifth, then hands both to the player's tennis record.
 */
extern "C" void fn_80248C0C(Unk8024846C* pObj, f32 value) {
    if (pObj->field_0x30 != 0) {
        f32 target;
        f32 current;

        pObj->field_0x30 = 0;

        target = pObj->field_0x20.f + value * lbl_804C30AC;
        pObj->field_0x20.f = target;
        if (target > lbl_804C30B0) {
            pObj->field_0x20.f = lbl_804C30B0;
        } else if (target < lbl_804C30B4) {
            pObj->field_0x20.f = lbl_804C30B4;
        }

        current = pObj->field_0x1C.f;
        current = (pObj->field_0x20.f - current) * lbl_804C30B8 + current;
        pObj->field_0x1C.f = current;
        if (current > lbl_804C30BC) {
            pObj->field_0x1C.f = lbl_804C30BC;
        }

        {
            void* pRes = fn_801F9390(lbl_804BF740, pObj->field_0x04);
            fn_801F7EFC(pRes, pObj->field_0x1C.f);
            fn_801F7EC4(pRes, pObj->field_0x20.f);
        }
    }
}
