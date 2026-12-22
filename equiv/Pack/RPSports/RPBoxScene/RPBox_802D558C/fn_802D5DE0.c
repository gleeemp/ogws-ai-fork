// Behaviour-equivalent tier: the scene box's per-frame transform update. Clean C for one
// function of RPBox_802D558C; not a match, not linked.
#include <Pack/types_pack.h>
#include <nw4r/math.h>
#include <revolution/MTX/mtx.h>
#include <revolution/MTX/vec.h>

extern "C" void fn_802FC7F8(void* pObj);
extern "C" void fn_802D5B3C(void* pObj);
extern "C" void fn_802D558C(void* pObj);

extern "C" f32 lbl_804C4E10;
extern "C" f32 lbl_804C4E14;

struct BoxTransformSource {
    u8 pad00[0x68];                 // at 0x00
    f32 offsetX;                    // at 0x68
    f32 offsetY;                    // at 0x6C
    f32 offsetZ;                    // at 0x70
    u8 pad74[0xB4 - 0x74];          // at 0x74
    nw4r::math::VEC3 localNormal;   // at 0xB4
};

struct BoxScene {
    u8 pad00[0x44];                 // at 0x00
    u32 flags;                      // at 0x44
    u8 pad48[0x4C - 0x48];          // at 0x48
    f32 blend;                      // at 0x4C
    u8 pad50[0xC4 - 0x50];          // at 0x50
    f32 scale;                      // at 0xC4
    u8 padC8[0x108 - 0xC8];         // at 0xC8
    nw4r::math::MTX34 worldMtx;     // at 0x108
    u32 unk138;                     // at 0x138
    u32 unk13C;                     // at 0x13C
    BoxTransformSource* source;     // at 0x140
    u8 pad144[0x1A8 - 0x144];       // at 0x144
    nw4r::math::MTX34 parentMtx;    // at 0x1A8
    u8 pad1D8[0x208 - 0x1D8];       // at 0x1D8
    u8 unk208[0x34];                // at 0x208
    nw4r::math::MTX34 combinedMtx;  // at 0x23C
    f32 unk26C;                     // at 0x26C
    u8 pad270[0x3D4 - 0x270];       // at 0x270
    nw4r::math::MTX34 savedMtx;     // at 0x3D4
};

extern "C" void fn_802D5DE0(BoxScene* pObj) {
    nw4r::math::VEC3 pos;
    BoxTransformSource* src = pObj->source;

    VEC3TransformNormal(&pos, &pObj->worldMtx, &src->localNormal);
    pObj->worldMtx._03 = pos.x + src->offsetX;
    pObj->worldMtx._13 = pos.y + src->offsetY;
    pObj->worldMtx._23 = pos.z + src->offsetZ;

    if ((pObj->flags & 0x40) == 0) {
        PSMTXCopy(pObj->worldMtx, pObj->savedMtx);
    }
    PSMTXConcat(pObj->worldMtx, pObj->parentMtx, pObj->combinedMtx);

    f32 t = pObj->blend;
    pObj->unk26C = pObj->scale * (lbl_804C4E14 - t) + lbl_804C4E10 * t;

    fn_802FC7F8(pObj->unk208);
    fn_802D5B3C(pObj);
    fn_802D558C(pObj);
}
