// Behaviour-equivalent tier: updates the ball's effect from the given type and
// value; written from the disassembly and certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>

extern "C" {
extern f32 lbl_804C4030;
extern const f32 lbl_804C4034;
extern const f32 lbl_804C4038;
extern const f32 lbl_804C403C;
extern const f32 lbl_804C4040;
extern const f32 lbl_804C4044;

void fn_802B7C0C(void* pSound, u32 type, f32 frame);
f32 fn_8029683C(f32 value, f32 min, f32 max);
}

//! Maps a value from one range to another (fabricated)
static inline f32 RemapFrame(f32 value, f32 inMin, f32 outMin, f32 inMax,
                             f32 outMax) {
    f32 range = inMax - inMin;
    return (outMin == range) ? outMin
                             : outMin + (outMax * (value - inMin)) / range;
}

/**
 * @brief Updates the ball's effect from the given type and value
 *
 * @param pObj Ball object
 * @param type Effect type
 * @param flag Whether to force the update
 * @param value Effect value
 */
extern "C" void fn_80297190(RPGolSimulateManagerObj* pObj, u32 type, s32 flag,
                            f32 value) {
    if (pObj->field_50 != 0 && flag == 0) {
        return;
    }

    if (type == 0xB) {
        if (pObj->field_149 == 0) {
            pObj->field_149 = 1;
            fn_802B7C0C(pObj->field_144, 0xB, lbl_804C4034);
        }
    } else if (type == 0xA) {
        f32 ratio = RemapFrame(value, lbl_804C403C, lbl_804C4030,
                               lbl_804C4038, lbl_804C4034);
        fn_802B7C0C(pObj->field_144, type,
                    fn_8029683C(ratio, lbl_804C4030, lbl_804C4034));
    } else if (value > lbl_804C4040 && pObj->field_58 >= 0xF) {
        f32 ratio = RemapFrame(value, lbl_804C4040, lbl_804C4030,
                               lbl_804C4044, lbl_804C4034);
        f32 clamped = fn_8029683C(ratio, lbl_804C4030, lbl_804C4034);
        if (pObj->field_98 != 1 || ++pObj->field_9C < 0x14) {
            fn_802B7C0C(pObj->field_144, type, clamped);
        }
    }
}
