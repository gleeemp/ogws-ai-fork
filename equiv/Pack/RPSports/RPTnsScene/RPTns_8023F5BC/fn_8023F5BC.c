// Behaviour-equivalent tier: the tennis scene's court table initializer, written from
// the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

extern "C" struct Unk804A6118 lbl_804A6118;

extern "C" f32 lbl_804C2D34;
extern "C" f32 lbl_804C2D50;
extern "C" f32 lbl_804C2D58;
extern "C" f32 lbl_804C2D5C;
extern "C" f32 lbl_804C2D60;
extern "C" f32 lbl_804C2D64;
extern "C" f32 lbl_804C2D68;
extern "C" f32 lbl_804C2D6C;
extern "C" f32 lbl_804C2D70;
extern "C" f32 lbl_804C2D74;
extern "C" f32 lbl_804C2D78;
extern "C" f32 lbl_804C2D7C;

/**
 * @brief Court dimensions of the tennis scene
 */
struct Unk804A6118 {
    f32 x;            // at 0x0
    f32 y;            // at 0x4
    f32 z;            // at 0x8
    f32 unk0C;        // at 0xC
    f32 pairs[4][2];  // at 0x10
    f32 vecs[4][3];   // at 0x30
};

/* Fills the shared court table with its default dimensions: one corner vector, four
 * edge pairs, then four vertex triples. */
extern "C" void fn_8023F5BC(void) {
    lbl_804A6118.x = lbl_804C2D50;
    lbl_804A6118.y = lbl_804C2D34;
    lbl_804A6118.z = lbl_804C2D58;
    lbl_804A6118.pairs[0][0] = lbl_804C2D5C;
    lbl_804A6118.pairs[0][1] = lbl_804C2D60;
    lbl_804A6118.pairs[1][0] = lbl_804C2D64;
    lbl_804A6118.pairs[1][1] = lbl_804C2D68;
    lbl_804A6118.pairs[2][0] = lbl_804C2D6C;
    lbl_804A6118.pairs[2][1] = lbl_804C2D68;
    lbl_804A6118.pairs[3][0] = lbl_804C2D70;
    lbl_804A6118.pairs[3][1] = lbl_804C2D60;
    lbl_804A6118.vecs[0][0] = lbl_804C2D74;
    lbl_804A6118.vecs[0][1] = lbl_804C2D34;
    lbl_804A6118.vecs[0][2] = lbl_804C2D78;
    lbl_804A6118.vecs[1][0] = lbl_804C2D74;
    lbl_804A6118.vecs[1][1] = lbl_804C2D34;
    lbl_804A6118.vecs[1][2] = lbl_804C2D78;
    lbl_804A6118.vecs[2][0] = lbl_804C2D7C;
    lbl_804A6118.vecs[2][1] = lbl_804C2D34;
    lbl_804A6118.vecs[2][2] = lbl_804C2D74;
    lbl_804A6118.vecs[3][0] = lbl_804C2D7C;
    lbl_804A6118.vecs[3][1] = lbl_804C2D34;
    lbl_804A6118.vecs[3][2] = lbl_804C2D74;
}
