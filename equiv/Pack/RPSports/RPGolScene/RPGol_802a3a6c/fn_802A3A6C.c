/**
 * Behaviour-equivalent body of fn_802A3A6C (unit RPGol_802a3a6c).
 *
 * Resets the unit's static transform data: the basis is set to the identity,
 * position to the origin and scale to one, the 3x4 matrix takes the basis as
 * its upper-left block and the remaining row completes that block, and the
 * two spare floats are zeroed.
 */

typedef float f32;

/** 3x3 basis, row-major. */
typedef struct {
    f32 m[3][3];
} RPGolMtx33;

/** Static data reset by fn_802A3A6C. */
typedef struct {
    f32 pos[3];       /* at 0x00 */
    RPGolMtx33 basis; /* at 0x0C */
    f32 scale[3];     /* at 0x30 */
    RPGolMtx33 mtx;   /* at 0x3C */
    f32 m34[12];      /* at 0x60 */
} RPGolData;

extern RPGolData lbl_804A8BB8;
extern f32 lbl_804BF8E8[2];

extern f32 lbl_804C42F8;
extern f32 lbl_804C42FC;

extern "C" void fn_802A3A6C(void)
{
    const f32 zero = lbl_804C42FC;
    const f32 one = lbl_804C42F8;
    RPGolData& d = lbl_804A8BB8;

    d.basis.m[1][0] = zero;
    d.basis.m[0][0] = one;
    d.basis.m[0][1] = zero;
    d.basis.m[0][2] = zero;
    d.basis.m[1][1] = one;
    d.basis.m[1][2] = zero;
    d.basis.m[2][0] = zero;
    d.basis.m[2][1] = zero;
    d.basis.m[2][2] = one;

    /* The matrix keeps the basis as its upper-left block. */
    d.mtx.m[0][1] = d.basis.m[0][1];

    d.pos[0] = zero;
    d.pos[1] = zero;
    d.pos[2] = zero;

    d.scale[0] = one;
    d.scale[1] = one;
    d.scale[2] = one;

    lbl_804BF8E8[0] = zero;
    lbl_804BF8E8[1] = zero;

    d.mtx.m[0][0] = d.basis.m[0][0];
    d.mtx.m[0][2] = d.basis.m[0][2];
    d.mtx.m[1][0] = d.basis.m[1][0];
    d.mtx.m[1][1] = d.basis.m[1][1];
    d.mtx.m[1][2] = d.basis.m[1][2];
    d.mtx.m[2][0] = d.basis.m[2][0];
    d.mtx.m[2][1] = d.basis.m[2][1];
    d.mtx.m[2][2] = d.basis.m[2][2];

    d.m34[0] = one;
    d.m34[1] = zero;
    d.m34[2] = zero;
    d.m34[3] = zero;
    d.m34[4] = zero;
    d.m34[5] = one;
    d.m34[6] = zero;
    d.m34[7] = zero;
    d.m34[8] = zero;
    d.m34[9] = zero;
    d.m34[10] = one;
    d.m34[11] = zero;
}
