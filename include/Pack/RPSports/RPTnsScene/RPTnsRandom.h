#ifndef RP_SPORTS_TNS_SCENE_RANDOM_H
#define RP_SPORTS_TNS_SCENE_RANDOM_H
#include <Pack/types_pack.h>

//! @addtogroup rp_sports
//! @{

extern "C" u32 lbl_804BF678;
extern "C" u32 lbl_804BF67C;

/**
 * @brief Random number generator of the tennis scene
 *
 * A linear congruential generator, whose result is mixed with a shift register.
 *
 * TODO(fork): placeholder name; no symbol names the class.
 */
class RPTnsRandom {
public:
    /**
     * @brief Steps the generator
     */
    static void step() {
        lbl_804BF678 = lbl_804BF678 * 1103515245 + 12345;
        if (lbl_804BF67C & 1) {
            lbl_804BF67C ^= 0x11020;
        }
        lbl_804BF67C >>= 1;
    }

    /**
     * @brief Generates a random integer in the range [0, 0x7FFF]
     */
    static s32 getS32() {
        step();
        return ((lbl_804BF678 ^ lbl_804BF67C) >> 1) & 0x7FFF;
    }

    /**
     * @brief Generates a random integer in the range [0, max)
     *
     * @param max Maximum value (exclusive)
     */
    static s32 getS32(s32 max) {
        step();
        return (s32)((lbl_804BF678 ^ lbl_804BF67C) >> 1) % max;
    }

    /**
     * @brief Generates a random floating point value in the range [0, 1]
     */
    static f32 getF32() {
        return getS32() / 32767.0f;
    }

    /**
     * @brief Generates a random floating point value in the range [-1, 1]
     */
    static f32 getSignedF32() {
        return (getS32() - 0x4000) / 16383.0f;
    }
};

//! @}

#endif
