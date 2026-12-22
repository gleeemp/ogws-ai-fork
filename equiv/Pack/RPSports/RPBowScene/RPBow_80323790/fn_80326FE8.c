// Behaviour-equivalent tier: copies a 0x20-byte record - a header word, two floats, a vector copied
// out of line through fn_803250BC, and a trailing pair of floats. Returns the destination.
#include <types.h>

struct F32x3 {
    f32 x, y, z;
};

// Functions defined in other units
extern "C" void fn_803250BC(F32x3* pDst, F32x3* pSrc);

// The record's first word is a header of unknown meaning; whatever it is, the copy moves it whole.
struct Record {
    u32 header;
    f32 f04;
    f32 f08;
    F32x3 vec; // at 0xC
    f32 f18;
    f32 f1C;
};

extern "C" Record* fn_80326FE8(Record* pDst, Record* pSrc) {
    pDst->header = pSrc->header;
    pDst->f04 = pSrc->f04;
    pDst->f08 = pSrc->f08;
    fn_803250BC(&pDst->vec, &pSrc->vec);
    pDst->f18 = pSrc->f18;
    pDst->f1C = pSrc->f1C;
    return pDst;
}
