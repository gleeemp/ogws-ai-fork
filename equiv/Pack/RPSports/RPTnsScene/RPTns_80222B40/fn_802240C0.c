// Behaviour-equivalent tier: resets the object's trail ring around a new position and
// re-arms its sound state; written from the disassembly, certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80222B40.h>
#include <revolution/MTX.h>

// The object RPTns_80222B40.cpp declares, with only the members this body reaches.
struct Unk80222B40 {
    u8 pad_0x00[0x8];            // offset 0x00, size 0x8
    f32 x;                      // offset 0x08, size 0x4
    f32 y;                      // offset 0x0C, size 0x4
    f32 z;                      // offset 0x10, size 0x4
    u8 pad_0x14[0x44 - 0x14];    // offset 0x14, size 0x30
    f32 ring[30][3];            // offset 0x44, size 0x168
    void* p1AC;                 // offset 0x1AC, size 0x4
    u8 pad_0x1B0[0x1B8 - 0x1B0]; // offset 0x1B0, size 0x8
    f32 v1B8[3];                // offset 0x1B8, size 0xC
    s32 state;                  // offset 0x1C4, size 0x4
    u8 pad_0x1C8[0x1CC - 0x1C8]; // offset 0x1C8, size 0x4
    s32 counter;                // offset 0x1CC, size 0x4
    u8 pad_0x1D0[0x20C - 0x1D0]; // offset 0x1D0, size 0x3C
    f32 v20C[3];                // offset 0x20C, size 0xC
};

extern "C" const f32 lbl_804C2614;
extern "C" const f32 lbl_804C26A4;
extern "C" const f32 lbl_804C2638;
extern "C" Vec lbl_804A4770;

/**
 * @brief Resets the object's trail ring around a new position
 *
 * @param pObj Object
 * @param pVec New position
 * @param f1 Velocity scale
 * @return Whether the ring was reset
 */
extern "C" int fn_802240C0(Unk80222B40* pObj, const Vec* pVec, f32 f1) {
    if (pObj->state == 1) {
        return 0;
    }

    pObj->x = pVec->x;
    pObj->y = pVec->y;
    pObj->z = pVec->z;

    for (s32 i = 0x1D; i >= 0; i--) {
        pObj->ring[i][0] = pObj->x;
        pObj->ring[i][1] = pObj->y;
        pObj->ring[i][2] = pObj->z;
    }

    pObj->p1AC = &pObj->ring[0][0];
    pObj->v1B8[0] = lbl_804C2614;
    pObj->v1B8[1] = lbl_804C26A4 * f1 + lbl_804C2638;
    pObj->v1B8[2] = lbl_804C2614;
    pObj->counter = 0;
    pObj->state = 1;
    pObj->v20C[0] = lbl_804A4770.x;
    pObj->v20C[1] = lbl_804A4770.y;
    pObj->v20C[2] = lbl_804A4770.z;
    return 1;
}
