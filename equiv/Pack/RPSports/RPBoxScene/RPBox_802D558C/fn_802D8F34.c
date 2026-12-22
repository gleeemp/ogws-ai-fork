// Behaviour-equivalent tier: the scene box sounds its start, sets its matrix to identity and
// clears its timers, vectors, mode and direction back to their initial values. Clean C for one
// function of RPBox_802D558C; not a match, not linked.
#include <Pack/types_pack.h>
#include <Pack/RPUtility/RPUtlDohMath.h>
#include <nw4r/math.h>
#include <revolution/MTX/mtx.h>

extern "C" void fn_802FCA2C(void* pObj);

extern "C" f32 lbl_804C4E10;
extern "C" f32 lbl_804C4E14;

struct BoxState {
    u8 pad00[0x04];             // at 0x00
    s32 unk04;                  // at 0x04
    s32 unk08;                  // at 0x08
    s32 unk0C;                  // at 0x0C
    s32 unk10;                  // at 0x10
    f32 unk14;                  // at 0x14
    f32 unk18;                  // at 0x18
    s32 unk1C;                  // at 0x1C
    u8 pad20[0x04];             // at 0x20
    s32 unk24;                  // at 0x24
    s32 unk28;                  // at 0x28
    s32 unk2C;                  // at 0x2C
    s32 unk30;                  // at 0x30
    f32 unk34;                  // at 0x34
    f32 unk38;                  // at 0x38
    s32 unk3C;                  // at 0x3C
    u8 pad40[0x04];             // at 0x40
    s32 unk44;                  // at 0x44
    f32 unk48;                  // at 0x48
    f32 unk4C;                  // at 0x4C
    f32 unk50;                  // at 0x50
    f32 unk54;                  // at 0x54
    f32 unk58;                  // at 0x58
    s32 unk5C;                  // at 0x5C
    u8 pad60[0xFC - 0x60];      // at 0x60
    nw4r::math::VEC3 unkFC;     // at 0xFC
    Mtx unk108;                 // at 0x108
    s32 unk138;                 // at 0x138
};

extern "C" void fn_802D8F34(BoxState* pObj) {
    fn_802FCA2C(&pObj->pad60[0]);
    PSMTXIdentity(pObj->unk108);

    f32 one = lbl_804C4E14;
    f32 zero = lbl_804C4E10;

    pObj->unk4C = zero;
    pObj->unk10 = -1;
    pObj->unk0C = -1;
    pObj->unk18 = zero;
    pObj->unk14 = zero;
    pObj->unk1C = 0;
    pObj->unk08 = 0;
    pObj->unk04 = 0;
    pObj->unk30 = -1;
    pObj->unk2C = -1;
    pObj->unk38 = zero;
    pObj->unk34 = zero;
    pObj->unk3C = 0;
    pObj->unk28 = 0;
    pObj->unk24 = 0;
    pObj->unk138 = 0;
    pObj->unk44 = 0;
    pObj->unk58 = zero;
    pObj->unk50 = zero;
    pObj->unk48 = zero;
    pObj->unk54 = one;
    pObj->unkFC = RPUtlDohMath::VEC3_ZERO;
    pObj->unk5C = 8;
}
