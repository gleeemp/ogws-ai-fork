// Behaviour-equivalent tier: copies one utility object's state (a position,
// two word fields and two bytes) into the object's own util object at 0x64.
#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>

struct Unk80259124 {
    f32 field_0x00; // at 0x0
    f32 field_0x04; // at 0x4
    f32 field_0x08; // at 0x8
    u32 field_0x0C; // at 0xC
    u32 field_0x10; // at 0x10
    u8 field_0x14;  // at 0x14
    u8 field_0x15;  // at 0x15
};

extern "C" void fn_80259124(Unk80260314Obj* pObj, Unk80259124* pSrc) {
    *(Unk80259124*)pObj->mpUnk64 = *pSrc;
}
