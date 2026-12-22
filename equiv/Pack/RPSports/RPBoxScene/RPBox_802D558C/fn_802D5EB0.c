// Behaviour-equivalent tier: the scene box's position forwarder (asks the source for a position and,
// when it is available, hands it to the child's setter with the box's two scale constants and a
// third constant). Clean C for one function of RPBox_802D558C; not a match, not linked.
#include <Pack/types_pack.h>
#include <revolution/MTX/vec.h>

extern "C" void fn_801BA284(void* pObj, void* pIn, f32 a, f32 b, f32 c);
extern "C" s32 fn_801C0D90(void* pObj, void* pOut);

extern "C" f32 lbl_804C4E00[2];
extern "C" f32 lbl_804C4E14;

struct BoxForwarder {
    u8 pad00[0x140];                // at 0x00
    void* child;                    // at 0x140
    u8 pad144[0x4F4 - 0x144];       // at 0x144
    void* source;                   // at 0x4F4
};

extern "C" void fn_802D5EB0(BoxForwarder* pObj) {
    Vec pos;
    if (fn_801C0D90(pObj->source, &pos) != 0) {
        fn_801BA284(pObj->child, &pos, lbl_804C4E00[0], lbl_804C4E00[1], lbl_804C4E14);
    }
}
