// Behaviour-equivalent tier: post-move constructor for the four 0x58-byte boxes at lbl_804AA0B8
// (started by fn_80327E70 through __construct_array). It default-constructs the box's three
// corners and the four face normals through nw4r's out of line VEC3 constructor, then returns the
// box. The normal at 0x24 and the trailing float at 0x54 keep varargs-garbage fields and are left
// as retail leaves them.
#include <types.h>

struct VEC3 {
    f32 x, y, z; // at 0x0
};

extern "C" void __ct__Q34nw4r4math4VEC3Fv(VEC3* pVec);

struct BowBox {
    VEC3 v0; // at 0x0
    VEC3 v1; // at 0xC
    VEC3 v2; // at 0x18
    VEC3 n;  // at 0x24
    VEC3 n2; // at 0x30
    VEC3 n3; // at 0x3C
    VEC3 n4; // at 0x48
    f32 d;   // at 0x54
};

extern "C" BowBox* fn_80327E90(BowBox* p) {
    VEC3* v = &p->v0;
    for (s32 i = 0; i < 3; i++) {
        __ct__Q34nw4r4math4VEC3Fv(v++);
    }
    __ct__Q34nw4r4math4VEC3Fv(&p->n);
    v = &p->n2;
    for (s32 i = 0; i < 3; i++) {
        __ct__Q34nw4r4math4VEC3Fv(v++);
    }
    return p;
}
