// Behaviour-equivalent tier: copies a pin physics body from one object to another. The base
// record goes through fn_80326D1C, then the body's vectors, matrix and pin vectors are copied,
// then the trailing flags, counters and floats from 0x250 to 0x2B0. Returns the destination.
#include <types.h>
#include <Pack/RPSports/RPBowScene/bowling.h>

extern "C" void fn_80326D1C(u8* pDst, u8* pSrc);

// The tail of the body from 0x250 to 0x2B4, with the widths the copy moves each field at.
// The header types 0x268 as a float, but the copy moves it as three bytes, so the tail is
// named here as the copy sees it.
struct PinTail {
    u8 flag250;
    u8 flag251;
    u8 pad252[2];
    u32 word254;
    u32 word258;
    u32 word25C;
    u32 word260;
    u32 word264;
    u8 byte268;
    u8 byte269;
    u8 byte26A;
    u8 pad26B;
    u32 word26C;
    u32 word270;
    u32 word274;
    u32 word278;
    f32 float27C;
    f32 float280;
    f32 float284;
    f32 float288;
    u32 word28C;
    u8 byte290;
    u8 pad291[3];
    f32 float294;
    u32 word298;
    u8 byte29C;
    u8 pad29D[3];
    u32 word2A0;
    u32 word2A4;
    u8 byte2A8;
    u8 pad2A9[3];
    u32 word2AC;
    u32 word2B0;
};

extern "C" u8* fn_80326AF4(u8* pDst, u8* pSrc) {
    Bowling::PinPhysicsBody* dst = (Bowling::PinPhysicsBody*)pDst;
    Bowling::PinPhysicsBody* src = (Bowling::PinPhysicsBody*)pSrc;
    PinTail* tDst = (PinTail*)(pDst + 0x250);
    PinTail* tSrc = (PinTail*)(pSrc + 0x250);

    fn_80326D1C(pDst, pSrc);

    dst->field_0xFC = src->field_0xFC;
    dst->unkMtx_0x108 = src->unkMtx_0x108;
    dst->unkVec_0x138 = src->unkVec_0x138;
    dst->unkVec_0x144 = src->unkVec_0x144;
    dst->unkVec_0x150 = src->unkVec_0x150;
    dst->unkVec_0x15C = src->unkVec_0x15C;
    dst->field_0x168 = src->field_0x168;
    dst->field_0x16C = src->field_0x16C;
    for (s32 i = 0; i < 8; i++) {
        dst->pinVecs[i] = src->pinVecs[i];
    }

    tDst->flag250 = tSrc->flag250;
    tDst->flag251 = tSrc->flag251;
    tDst->word254 = tSrc->word254;
    tDst->word258 = tSrc->word258;
    tDst->word25C = tSrc->word25C;
    tDst->word260 = tSrc->word260;
    tDst->word264 = tSrc->word264;
    tDst->byte268 = tSrc->byte268;
    tDst->byte269 = tSrc->byte269;
    tDst->byte26A = tSrc->byte26A;
    tDst->word26C = tSrc->word26C;
    tDst->word270 = tSrc->word270;
    tDst->word274 = tSrc->word274;
    tDst->word278 = tSrc->word278;
    tDst->float27C = tSrc->float27C;
    tDst->float280 = tSrc->float280;
    tDst->float284 = tSrc->float284;
    tDst->float288 = tSrc->float288;
    tDst->word28C = tSrc->word28C;
    tDst->byte290 = tSrc->byte290;
    tDst->float294 = tSrc->float294;
    tDst->word298 = tSrc->word298;
    tDst->byte29C = tSrc->byte29C;
    tDst->word2A0 = tSrc->word2A0;
    tDst->word2A4 = tSrc->word2A4;
    tDst->byte2A8 = tSrc->byte2A8;
    tDst->word2AC = tSrc->word2AC;
    tDst->word2B0 = tSrc->word2B0;

    return pDst;
}
