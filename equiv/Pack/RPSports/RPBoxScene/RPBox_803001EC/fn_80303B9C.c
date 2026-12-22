#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBox_803001EC.h>

// Extern Data
extern f32 lbl_804C5718;
extern f32 lbl_804C5730;
extern f32 lbl_804C5734;
extern f32 lbl_804C5738;
extern f32 lbl_804C573C;
extern f32 lbl_804C5740;
extern f32 lbl_804C5744;
extern u32 lbl_803C9BD0[];
extern f32 lbl_803C9BDC[];
extern u32 lbl_803C9BE8[];
extern u32 lbl_803C1720[];

/**
 * @brief Object allocated at 0x16C (size 0x48)
 *
 * fabricated: only the vtable at 0x44 and the floats this function fills in
 * are named; the class has no header in the unit.
 */
struct Unk80303B9CSub {
    u8 pad00[0x14]; // at 0x00
    f32 unk14;      // at 0x14
    f32 unk18;      // at 0x18
    f32 unk1C;      // at 0x1C
    f32 unk20;      // at 0x20
    f32 unk24;      // at 0x24
    f32 unk28;      // at 0x28
    f32 unk2C;      // at 0x2C
    f32 unk30;      // at 0x30
    f32 unk34;      // at 0x34
    f32 unk38;      // at 0x38
    f32 unk3C;      // at 0x3C
    u8 pad40[0x4];  // at 0x40
    u32 unk44;      // at 0x44
};

/**
 * @brief Object allocated at 0x1C0 (size 0xE8)
 *
 * fabricated: only the vtable at 0xE4 is named.
 */
struct Unk80303B9CCam {
    u8 pad00[0xE4]; // at 0x00
    u32 unkE4;      // at 0xE4
};

/**
 * @brief Object handled by this function
 *
 * fabricated from Unk803002A4 in include/: only the members this constructor
 * writes are named.
 */
struct Unk80303B9CObj {
    u32 unk00;              // at 0x00
    u8 pad04[0x164];        // at 0x04
    u32 unk168;             // at 0x168 (written last in retail)
    Unk80303B9CSub* unk16C; // at 0x16C
    u32 unk170;             // at 0x170
    u32 unk174;             // at 0x174
    u32 unk178;             // at 0x178
    u32 unk17C;             // at 0x17C
    f32 unk180;             // at 0x180
    f32 unk184;             // at 0x184
    u32 unk188;             // at 0x188
    u8 pad18C[0x34];        // at 0x18C
    Unk80303B9CCam* unk1C0; // at 0x1C0
    u8 pad1C4[0xB0];        // at 0x1C4
    u32 unk274;             // at 0x274
};

extern "C" Unk80303B9CObj* fn_80303B9C(Unk80303B9CObj* pObj, u32 arg) {
    // TODO(fork): this function's opening store is `stw r4, 0(r3)` even though
    // nothing tests r3 (trial 0 enters it NULL); the harness reports that store
    // as a difference that no spelling of the source can remove.
    pObj->unk00 = arg;
    pObj->unk274 = (u32)lbl_803C9BD0;
    pObj->unk168 = (u32)lbl_803C9BD0;
    pObj->unk16C = NULL;
    pObj->unk188 = (u32)lbl_803C9BE8;
    pObj->unk174 = -1;
    pObj->unk17C = -1;
    pObj->unk178 = -1;
    pObj->unk170 = -1;
    pObj->unk184 = lbl_804C5730;
    pObj->unk180 = lbl_804C5730;
    pObj->unk188 = 0;
    pObj->unk1C0 = NULL;

    Unk80303B9CSub* pSub = (Unk80303B9CSub*)::operator new(0x48);
    if (pSub != NULL) {
        pSub->unk44 = (u32)lbl_803C9BDC;
        pSub->unk14 = lbl_804C5734;
        pSub->unk18 = lbl_804C5738;
        pSub->unk1C = lbl_804C573C;
        pSub->unk20 = lbl_804C5718;
        pSub->unk24 = lbl_804C5718;
        pSub->unk28 = lbl_804C5718;
        pSub->unk2C = lbl_804C5718;
        pSub->unk30 = lbl_804C5718;
        pSub->unk34 = lbl_804C5740;
        pSub->unk38 = lbl_804C5744;
        pSub->unk3C = lbl_804C5740;
    }
    pObj->unk16C = pSub;

    Unk80303B9CCam* pCam = (Unk80303B9CCam*)::operator new(0xE8);
    if (pCam != NULL) {
        pCam->unkE4 = (u32)lbl_803C1720;
    }
    pObj->unk1C0 = pCam;
    return pObj;
}
