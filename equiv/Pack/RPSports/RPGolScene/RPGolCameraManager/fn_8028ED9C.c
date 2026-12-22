// Behaviour-equivalent tier: the camera manager's validity test. It answers whether the object in use
// (+0xC) is in one of the states that count as live: 1, 2 and 5 are valid, every other state (and an
// object in none of them) is not.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>

// Extern Data
extern "C" RPGolCameraManager* lbl_804BF860;

/**
 * @brief Tests whether the current object is in a valid state
 */
extern "C" s32 fn_8028ED9C() {
    s32 state = lbl_804BF860->mp0C->mState;

    if (state == 1 || state == 2 || state == 5) {
        return 1;
    }
    return 0;
}
