// Behaviour-equivalent tier: requests a state change on the menu frame's callback. The request is refused
// unless the callback accepts state 2 and then the state the request needs (4 for a non-zero request, 3 for
// zero). An accepted request that differs from the frame's current request is recorded in the frame when it
// is non-zero, and is passed to the callback as state 3 or 4. Returns 1 when the request was accepted.
#include <types.h>

#include <Pack/RPSports/RPSportsCommon/RPSysLytMenuFrame.h>

extern "C" void fn_801D8BC8(RPSysLytMenuFrameCallback* pCb, u32 value);
extern "C" int fn_801D8C9C(RPSysLytMenuFrameCallback* pCb, int value);

extern "C" int fn_801D7220(RPSysLytMenuFrame* pObj, u32 request, u32 value) {
    if (fn_801D8C9C(pObj->mpCb2C, 2) == 0) {
        int neededState = (request != 0) ? 4 : 3;
        if (fn_801D8C9C(pObj->mpCb2C, neededState) == 0) {
            return 0;
        }
    }

    if (request != pObj->mUnk34) {
        if (request != 0) {
            pObj->mUnk30 = value;
            fn_801D8BC8(pObj->mpCb2C, 3);
        } else {
            fn_801D8BC8(pObj->mpCb2C, 4);
        }
    }
    return 1;
}
