// Behaviour-equivalent tier: tests whether the draw path is ready.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

extern "C" {
extern RPGolWindMode* lbl_804BF8C4;
extern RPGolCameraManager* lbl_804BF860;

s32 fn_8029CB14(void);
s32 fn_8028ED30(RPGolCameraManager* pMgr);
}

/**
 * @brief Tests whether the draw path is ready
 *
 * @return 1 when ready
 */
extern "C" s32 fn_80294590(void) {
    if (fn_8029CB14() != 0) {
        return 1;
    }
    if (lbl_804BF8C4->m94 == 1 && fn_8028ED30(lbl_804BF860) != 0) {
        return 1;
    }
    return 0;
}
