// Behaviour-equivalent tier: the scene box's offset forwarder (sums a pair of offsets and hands the
// result to the child's setter when the sub-state is active). Clean C for one function of
// RPBox_802D558C; not a match, not linked.
#include <Pack/types_pack.h>
#include <revolution/MTX/vec.h>

extern "C" void fn_801BA284(void* pObj, void* pIn, f32 a, f32 b, f32 c);

extern "C" f32 lbl_804C4E00[2];
extern "C" f32 lbl_804C4E14;

struct BoxOffsetSource {
    u8 pad00[0x20];  // at 0x00
    s32 active;      // at 0x20  1 when the offset is forwarded
    f32 posX;        // at 0x24
    f32 posY;        // at 0x28
    f32 posZ;        // at 0x2C
    f32 offsetX;     // at 0x30
    f32 offsetY;     // at 0x34
    f32 offsetZ;     // at 0x38
};

struct BoxOffsetHolder {
    u8 pad00[0x140];                // at 0x00
    void* child;                    // at 0x140
    u8 pad144[0x270 - 0x144];       // at 0x144
    BoxOffsetSource* source;        // at 0x270
};

extern "C" void fn_802D78A8(BoxOffsetHolder* pObj) {
    BoxOffsetSource* src = pObj->source;
    if (src->active == 1) {
        Vec vec;
        vec.x = src->posX + src->offsetX;
        vec.y = src->posY + src->offsetY;
        vec.z = src->posZ + src->offsetZ;
        fn_801BA284(pObj->child, &vec, lbl_804C4E00[0], lbl_804C4E00[1], lbl_804C4E14);
    }
}
