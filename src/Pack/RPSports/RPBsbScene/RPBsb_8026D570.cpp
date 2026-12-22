#include <Pack/RPSports/RPBsbScene.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D570.h>

// Declarations of functions defined in other units
extern "C" f32 fn_80259EF4(void* pMotion);
extern "C" void fn_80259FFC(void* pMotion, const f32* pVec);
extern "C" void fn_8025FF94(f32* pOut, void* pUnk44, BOOL unk);

// Extern Data
extern const f32 lbl_804BE2C0;  // 0.4f
extern const f32 lbl_804BE2C4;  // 0.9f

/**
 * @brief Player state referenced by this unit
 */
struct Unk8026D574 {
    u8 pad_00[0x4];         // at 0x0
    s32 channel;            // at 0x4
    void* pMotion;          // at 0x8
    s32 count;              // at 0xC
};

/**
 * @brief Writes the controller's raw stick vector to the output vector
 *
 * @param pOut Output vector
 * @param pObj Object
 * @param unk Unknown flag
 */
extern "C" void fn_8026D7F8(f32* pOut, Unk8026D570* pObj, BOOL unk) {
    fn_8025FF94(pOut, pObj->pUnk44, unk);
}

/**
 * @brief Clamps an index computed from the count and calls the table entry
 *
 * @param pObj Object passed to the table entry
 * @param pArg Object holding the count and the table
 * @param f Scale applied to the count
 */
extern "C" void fn_8026D774(void* pObj, Unk8026D570* pArg, f32 f) {
    s32 n = pArg->pUnk44->count;
    s32 idx = n - (s32)((f32)n * f) - 1;

    if (idx < 0) {
        idx = 0;
    } else if (idx > n - 1) {
        idx = n - 1;
    }

    // TODO(fork): retail takes the table from pArg (r4) but passes pObj as `this` (r3), so this is a manual
    // dispatch: a virtual call on pArg would move pArg into r3.
    ((void (*)(void*, void*, s32))(*(void***)pArg)[0x2c / 4])(pObj, pArg, idx);
}

/**
 * @brief Finds the motion key that brackets the given value and returns its
 * normalized position
 *
 * @param pObj Object
 * @param value Value to bracket
 * @return Normalized key position, or the maximum when no key brackets it
 */
extern "C" f32 fn_8026D5DC(Unk8026D570* pObj, f32 value) {
    s32 count = pObj->pUnk44->count;

    f32 prev = 0.0f;
    f32 result = 99.9f;

    for (s32 i = 0; i < count; i++) {
        nw4r::math::VEC3 vec = pObj->VF_0x2C(count - 1 - i);
        f32 cur = vec.z;

        if (cur > value) {
            if (pObj->VF_0x54()) {
                if (i == 0) {
                    result = 0.0f;
                    break;
                }

                f32 denom = cur - prev;
                f32 t;
                if (denom == 0.0f) {
                    t = 0.5f;
                } else {
                    t = (value - prev) / denom;
                }

                if (t > 1.0f) {
                    t = 1.0f;
                } else if (t < 0.0f) {
                    t = 0.0f;
                }

                f32 step = 1.0f / (f32)(count - 1);
                result = step * (f32)(i - 1) + t * step;
                break;
            }
        }

        prev = cur;
    }

    return result;
}

/**
 * @brief Stores the specified vector in the object's motion
 *
 * @param pObj Object
 * @param pVec Vector
 */
extern "C" void fn_8026D5D0(Unk8026D570* pObj, const f32* pVec) {
    fn_80259FFC(pObj->pUnk44->pMotion, pVec);
}

/**
 * @brief Returns the object's motion progress, normalized to 0..1
 *
 * @param pObj Object
 */
extern "C" f32 fn_8026D570(Unk8026D570* pObj) {
    f32 progress = (fn_80259EF4(pObj->pUnk44->pMotion) - lbl_804BE2C0) /
                   (lbl_804BE2C4 - lbl_804BE2C0);

    if (progress > 1.0f) {
        progress = 1.0f;
    } else if (progress < 0.0f) {
        progress = 0.0f;
    }

    return progress;
}
