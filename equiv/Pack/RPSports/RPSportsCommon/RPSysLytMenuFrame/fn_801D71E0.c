// Behaviour-equivalent tier: asks the menu frame's callback whether it accepts state 5 and reports whether it
// refused (returns 1 when the callback does not accept the state, 0 when it does).
#include <types.h>

#include <Pack/RPSports/RPSportsCommon/RPSysLytMenuFrame.h>

extern "C" int fn_801D8C68(RPSysLytMenuFrameCallback* pCb, int value);

extern "C" bool fn_801D71E0(RPSysLytMenuFrame* pObj) {
    return fn_801D8C68(pObj->mpCb2C, 5) == 0;
}
