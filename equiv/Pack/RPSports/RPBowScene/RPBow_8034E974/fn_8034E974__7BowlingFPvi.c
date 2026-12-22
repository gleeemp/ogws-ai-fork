#include <Pack/RPSports/RPBowScene/RPBowLane.h>

// Extern Data
extern f32 lbl_804C68F8;
extern f32 lbl_804C68FC;

namespace Bowling {

/**
 * @brief Resets the two matrices of the lane entries from idx to 9
 *
 * Every matrix takes lbl_804C68F8 except _03 and _23: _03 is lbl_804C68F8
 * when initializing from entry 0, otherwise the X translation of the object's
 * first matrix; _23 is lbl_804C68FC.
 *
 * @param pObj Object
 * @param idx First entry to initialize
 */
void fn_8034E974(void* pObj, int idx) {
    Unk803CA9D8* pLanes = (Unk803CA9D8*)pObj;
    f32 f2 = idx == 0 ? lbl_804C68F8 : pLanes->mMtx[0][0]._03;
    f32 f1 = lbl_804C68F8;
    f32 f0 = lbl_804C68FC;

    for (int i = idx; i < 10; i++) {
        pLanes->mMtx[i][0] = nw4r::math::MTX34(f1, f1, f1, f2, f1, f1, f1, f1, f1, f1, f1, f0);
        pLanes->mMtx[i][1] = nw4r::math::MTX34(f1, f1, f1, f2, f1, f1, f1, f1, f1, f1, f1, f0);
    }
}

} // namespace Bowling
