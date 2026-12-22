// Behaviour-equivalent tier: the scene object's swing blend accumulator, written from the
// disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8026C834.h>

/**
 * @brief Advances the swing blend of the object by the amount the input value picks, and folds it
 * with the current blend stored at 0x84
 *
 * @param pObj Object
 * @param value Input magnitude
 * @return New blend value
 */
extern "C" f32 fn_8026CAF0(Unk803C5F58* pObj, f32 value) {
    f32 abs = __fabs(value);
    f32 blend = 0.0f;

    if (abs > 4.5f) {
        f32 t = (abs - 4.5f) / (7.0f - 4.5f);

        if (t > 1.0f) {
            t = 1.0f;
        } else if (t < 0.0f) {
            t = 0.0f;
        }

        blend = (t * (1.5f - 0.6f)) + 0.6f;

        if (pObj->mUnk84 < 0.0f) {
            blend = -blend;
        }
    }

    f32 sum = pObj->mUnk84 + blend;

    if (pObj->mpUnk10->mpUnk50->mUnk1C == 1 && sum < 0.0f) {
        sum = -sum;
    }

    return sum;
}
