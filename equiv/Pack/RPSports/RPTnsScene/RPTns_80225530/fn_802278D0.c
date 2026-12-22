// Behaviour-equivalent tier: initialises the trial's three skill vectors.
// The first one leans (0.875, 0, 0.25), the other two are zero.
#include <types.h>

/**
 * @brief Vector of three floats
 */
struct TnsVec3 {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

// Extern Data
extern "C" struct TnsVec3 lbl_804A6030[3]; // the three skill vectors
extern "C" f32 lbl_804C2774;                // 0.875
extern "C" f32 lbl_804C26F8;                // 0.0
extern "C" f32 lbl_804C2778[2];             // { 0.25, 0.0 }

/**
 * @brief Initialises the three skill vectors
 */
extern "C" void fn_802278D0(void) {
    lbl_804A6030[0].x = lbl_804C2774;
    lbl_804A6030[0].y = lbl_804C26F8;
    lbl_804A6030[0].z = lbl_804C2778[0];

    lbl_804A6030[1].x = lbl_804C26F8;
    lbl_804A6030[1].y = lbl_804C26F8;
    lbl_804A6030[1].z = lbl_804C26F8;

    lbl_804A6030[2].x = lbl_804C26F8;
    lbl_804A6030[2].y = lbl_804C26F8;
    lbl_804A6030[2].z = lbl_804C26F8;
}
