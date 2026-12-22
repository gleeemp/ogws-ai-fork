// Behaviour-equivalent tier: the bowling scene's table interpolation, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

struct Unk804BF9A8 {
    u8 pad_00[0x4];  // offset 0x0
    f32* pTable;     // offset 0x4
};

extern Unk804BF9A8* lbl_804BF9A8;
extern s32 lbl_804C5DC8;
extern f32 lbl_804C5E00;
extern f32 lbl_804C5E08;

//! @brief Interpolates the rows of the table at the given row selector and position
extern "C" f32 fn_80321FB0(f32 a, f32 b) {
    f32 t = a - lbl_804C5E08;
    s32 row = (s32)t;

    if (row >= 14) {
        row = 14;
    }

    f32 frac = t - (f32)row;

    if (row < 0) {
        row = 0;
        frac = lbl_804C5E00;
    }

    s32 n = lbl_804C5DC8;
    f32 values[32];

    if (n > 0) {
        f32* pBase = lbl_804BF9A8->pTable;

        for (s32 i = 0; i < n; i++) {
            s32 c0 = row < 6 ? row : 6;
            s32 c1 = row + 1 < 6 ? row + 1 : 6;

            f32 lo = pBase[c0 + 0x5ED];
            f32 hi = pBase[c1 + 0x5ED];

            if (!(lo >= lbl_804C5E00)) {
                lo = lbl_804C5E00;
            }

            if (!(hi >= lbl_804C5E00)) {
                hi = lbl_804C5E00;
            }

            values[i] = frac * (hi - lo) + lo;
            pBase += 16;
        }
    }

    s32 j = (s32)b;
    f32 frac2 = b - (f32)j;

    if (j < 0) {
        j = 0;
    }

    if (j >= n - 1) {
        return values[n - 1];
    }

    return frac2 * (values[j + 1] - values[j]) + values[j];
}
