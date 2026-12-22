// Behaviour-equivalent tier: the batting swing's stop - it cancels the
// sub-object's scale and blend, clears its finished flag and rewinds the
// batting object's own time to the base value.
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80287E04.h>

extern "C" void fn_80262334(void* pObj);
extern "C" void fn_802631C8(void* pObj, f32 arg1, f32 arg2);

extern f32 lbl_804C3DA8;
extern const f32 lbl_804C3DAC;

extern "C" void fn_80288600(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;

    fn_802631C8(pInner, lbl_804C3DA8, lbl_804C3DA8);
    fn_80262334(pInner);
    pInner->mUnk124 = 0;
    pObj->mUnk254 = lbl_804C3DAC;
}
