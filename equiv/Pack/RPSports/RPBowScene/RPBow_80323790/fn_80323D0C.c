#include <types.h>

// Two 10-entry float tables sit inside the object: one at 0x26C, one at 0x294.
// A positive input and an input below the limit both give zero outputs; an input
// between the limit and zero interpolates both tables at a position scaled from it.
extern "C" f32 lbl_804C5EFC;
extern "C" f32 lbl_804C5F28;
extern "C" f32 lbl_804C5F2C;

extern "C" void fn_80323D0C(void* unused, f32 f, u8* p, f32* pOut0, f32* pOut1) {
    (void)unused;
    f32* tableA = (f32*)(p + 0x26C);
    f32* tableB = (f32*)(p + 0x294);
    f32 limit = lbl_804C5F28;

    if (f > 0.0f) {
        *pOut0 = tableA[0];
        *pOut1 = tableB[0];
    }
    if (f > 0.0f || f < limit) {
        *pOut0 = lbl_804C5EFC;
        *pOut1 = lbl_804C5EFC;
        return;
    }

    f32 pos = lbl_804C5F2C * (f / limit);
    s32 i = (s32)pos;
    f32 frac = pos - (f32)i;
    f32 a = tableA[i];
    f32 b = tableA[i + 1];
    *pOut0 = frac * (b - a) + a;
    f32 c = tableB[i];
    f32 d = tableB[i + 1];
    *pOut1 = frac * (d - c) + c;
}
