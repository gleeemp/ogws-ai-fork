// Behaviour-equivalent tier: steps the four-point route animation of the streaming runners
// by one frame at speed 1.0.
#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8027DC80.h>

extern "C" void fn_8027D400(Unk803C6BE8* pObj, f32 value);

extern "C" void fn_8027D9BC(Unk803C6BE8* pObj) {
    fn_8027D400(pObj, 1.0f);
}
