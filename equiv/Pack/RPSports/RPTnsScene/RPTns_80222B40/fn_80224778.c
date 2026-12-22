#include <Pack/types_pack.h>

#include <revolution/MTX.h>

//! One 12-byte row of the block at lbl_804A47AC, copied as words
struct Unk36Row {
    u32 words[3];
};

//! Sound object reset by fn_80224778, as this function sees it
//!
//! TODO(fork): placeholder name and layout; the full view lives in the unit
//! RPTns_80222B40. Only the members this function touches are named.
struct Unk80222B40 {
    u8 unk00[0x8];               // at 0x0
    f32 x;                       // at 0x8
    f32 y;                       // at 0xC
    f32 z;                       // at 0x10
    Unk36Row rows14[3];          // at 0x14
    u8 unk38[0x44 - 0x38];        // at 0x38
    f32 ring[30][3];             // at 0x44
    void* p1AC;                  // at 0x1AC
    s32 f1B0;                    // at 0x1B0
    u8 unk1B4[0x1B8 - 0x1B4];     // at 0x1B4
    f32 v1B8[3];                 // at 0x1B8
    s32 state;                   // at 0x1C4
    u32 flags;                   // at 0x1C8
    s32 counter;                 // at 0x1CC
    s32 f1D0;                    // at 0x1D0
    u8 unk1D4[0x1D8 - 0x1D4];     // at 0x1D4
    f32 f1D8;                    // at 0x1D8
    void* p1DC;                  // at 0x1DC
    void* p1E0;                  // at 0x1E0
    s32 f1E4;                    // at 0x1E4
    s32 f1E8;                    // at 0x1E8
    s32 f1EC;                    // at 0x1EC
    u8 unk1F0[0x204 - 0x1F0];     // at 0x1F0
    f32 f204;                    // at 0x204
    u8 unk208[0x20C - 0x208];     // at 0x208
    f32 v20C[3];                 // at 0x20C
    f32 f218;                    // at 0x218
};

extern "C" {
extern Vec lbl_804A4770;
extern Unk36Row lbl_804A47AC[3];
extern const f32 lbl_804C2614;
extern const f32 lbl_804C2618;

void fn_802194E0(void* p);
}

/**
 * @brief Resets the object's tracked state, rows and ring
 *
 * @param pObj Object
 */
extern "C" void fn_80224778(Unk80222B40* pObj) {
    pObj->v1B8[0] = lbl_804A4770.x;
    pObj->v1B8[1] = lbl_804A4770.y;
    pObj->v1B8[2] = lbl_804A4770.z;
    pObj->state = 0;
    pObj->flags = 0;
    pObj->counter = 0;
    pObj->f1D8 = lbl_804C2614;
    pObj->p1DC = NULL;
    pObj->f1D0 = 0;
    pObj->v20C[0] = lbl_804A4770.x;
    pObj->v20C[1] = lbl_804A4770.y;
    pObj->v20C[2] = lbl_804A4770.z;
    pObj->rows14[0] = lbl_804A47AC[0];
    pObj->rows14[1] = lbl_804A47AC[1];
    pObj->rows14[2] = lbl_804A47AC[2];
    pObj->f1E4 = 0;
    pObj->f1E8 = 0;
    pObj->f218 = lbl_804C2614;
    pObj->f1EC = 0;
    pObj->f1B0 = 0;
    pObj->f204 = lbl_804C2618;

    for (s32 i = 29; i >= 0; i--) {
        pObj->ring[i][0] = pObj->x;
        pObj->ring[i][1] = pObj->y;
        pObj->ring[i][2] = pObj->z;
    }

    pObj->p1AC = pObj->ring;
    fn_802194E0(pObj->p1E0);
}
