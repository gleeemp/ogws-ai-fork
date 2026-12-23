#include <types.h>

/**
 * @brief 3x3 matrix of floats
 */
struct RPGolMtx33 {
    f32 m[3][3];
};

/**
 * @brief Static data initialized by this unit
 */
struct RPGolData {
    f32 pos[3];      // at 0x00
    RPGolMtx33 basis; // at 0x0C
    f32 scale[3];    // at 0x30
    RPGolMtx33 mtx;  // at 0x3C
    f32 m34[12];     // at 0x60
};

RPGolData lbl_804A8BB8;
f32 lbl_804BF8E8[2];

// TODO(fork): 69.26% registers: retail keeps five callee-saved base pointers (0x20 frame); ours folds them
// into one base (0x10 frame) and the store/load schedule differs.
/**
 * @brief Initializes the static data of this unit
 */
extern "C" void fn_802A3A6C() {
    f32 one = 1.0f;
    f32 zero = 0.0f;

    f32* pBasis = &lbl_804A8BB8.basis.m[0][0];

    pBasis[0] = one;
    pBasis[1] = zero;
    pBasis[2] = zero;
    pBasis[3] = zero;
    pBasis[4] = one;
    pBasis[5] = zero;
    pBasis[6] = zero;
    pBasis[7] = zero;
    pBasis[8] = one;

    f32* pPos = lbl_804A8BB8.pos;

    pPos[0] = zero;
    pPos[1] = zero;
    pPos[2] = zero;

    f32* pScale = lbl_804A8BB8.scale;

    pScale[0] = one;
    pScale[1] = one;
    pScale[2] = one;

    f32* pSmall = lbl_804BF8E8;

    pSmall[0] = zero;
    pSmall[1] = zero;

    lbl_804A8BB8.mtx = lbl_804A8BB8.basis;

    lbl_804A8BB8.m34[0] = one;
    lbl_804A8BB8.m34[1] = zero;
    lbl_804A8BB8.m34[2] = zero;
    lbl_804A8BB8.m34[3] = zero;
    lbl_804A8BB8.m34[4] = zero;
    lbl_804A8BB8.m34[5] = one;
    lbl_804A8BB8.m34[6] = zero;
    lbl_804A8BB8.m34[7] = zero;
    lbl_804A8BB8.m34[8] = zero;
    lbl_804A8BB8.m34[9] = zero;
    lbl_804A8BB8.m34[10] = one;
    lbl_804A8BB8.m34[11] = zero;
}
