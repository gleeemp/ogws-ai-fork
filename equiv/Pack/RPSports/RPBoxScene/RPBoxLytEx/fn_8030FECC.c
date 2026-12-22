// Behaviour-equivalent tier: the boxing layout extension's keyframe blend, written from the
// disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_8030C014(u8* pDst, const u8* pA, const u8* pB, f32 t);

// Extern Data
extern f32 lbl_804C5990;
extern f32 lbl_804C59B4;
extern f32 lbl_804C5998;
extern f32 lbl_804C5A04;
extern f32 lbl_804C5A08;
extern u8 lbl_80391F98[];

// One three-byte entry of the animation table
struct Unk3 {
    u8 unk0; // at 0x0
    u8 unk1; // at 0x1
    u8 unk2; // at 0x2
};

extern Unk3 lbl_8039200C[];

// Object operated on by this function (layout of the unit's own struct)
struct Unk8030FECC {
    u8 pad00[0x64];  // at 0x00
    u8 unk64[0x13];  // at 0x64
    Unk3 unk77;      // at 0x77
    u8 pad7A[0xE];   // at 0x7A
    u16 unk88;       // at 0x88
    u8 pad8A[0x2];   // at 0x8A
    f32 unk8C;       // at 0x8C
};

// Blend factor of the segment [lo, hi] for v, clamped to 0 below lo and 1 from hi.
static f32 segmentT(f32 v, f32 lo, f32 hi) {
    if (v <= lo) {
        return lbl_804C59B4;
    }
    if (v >= hi) {
        return lbl_804C5990;
    }
    return (v - lo) / (hi - lo);
}

extern "C" void fn_8030FECC(void* pObjV) {
    Unk8030FECC* pObj = (Unk8030FECC*)pObjV;
    f32 v = pObj->unk8C;
    f32 t1 = lbl_804C5998;
    f32 t2 = lbl_804C5A04;
    f32 t3 = lbl_804C5A08;
    u8* pBase = lbl_80391F98;

    pObj->unk77 = lbl_8039200C[pObj->unk88];

    if (v < t1) {
        fn_8030C014(pObj->unk64, pBase, pBase + 0x13, segmentT(v, lbl_804C59B4, t1));
    } else if (v < t2) {
        fn_8030C014(pObj->unk64, pBase + 0x13, pBase + 0x26, segmentT(v, t1, t2));
    } else if (v < t3) {
        fn_8030C014(pObj->unk64, pBase + 0x26, pBase + 0x39, segmentT(v, t2, t3));
    } else if (v < lbl_804C5990) {
        fn_8030C014(pObj->unk64, pBase + 0x39, pBase + 0x4C, segmentT(v, t3, lbl_804C5990));
    } else {
        fn_8030C014(pObj->unk64, pBase + 0x5F, pBase + 0x5F, lbl_804C59B4);
    }
}
