// Behaviour-equivalent tier: the field manager for a pin whose handler waits. While the golf scene is
// paused or finished the frame is skipped; otherwise the selected pin is handed to its per-frame update.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolConfig.h>
#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>

extern "C" {
void fn_802AE07C(void* pObj);

extern RPGolConfig* lbl_804BF8C4;
}

//! The scene is stopped while the configuration holds one of these states
static BOOL IsSceneStopped() {
    s32 state = lbl_804BF8C4->field_94;
    return state == 5 || state == 8;
}

extern "C" void fn_802917A0(RPGolFieldManager* pObj) {
    if (IsSceneStopped()) {
        return;
    }
    fn_802AE07C(pObj->mpSelectedPin);
}
