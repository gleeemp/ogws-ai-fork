#include <Pack/RPSports/RPBowScene/bowling.h>

// Declarations of data defined in other units
extern f32 lbl_80393168[]; // 6 floats

/**
 * @brief Object operated on by this unit
 */
struct Unk8034656C {
    // total size: 0x1C
    u32 field_0x0;             // offset 0x0, size 0x4
    u32 field_0x4;             // offset 0x4, size 0x4
    u32 field_0x8;             // offset 0x8, size 0x4
    u8 field_0xC;              // offset 0xC, size 0x1
    u8 pad_0D[0x3];            // offset 0xD, size 0x3
    nw4r::math::VEC3 vec_0x10; // offset 0x10, size 0xC
};

extern "C" void fn_803466B0(Unk8034656C* pObj, const nw4r::math::VEC3* pPos) {
    f32 y = pPos->y;
    f32 z = pPos->z;
    f32 x = pPos->x - lbl_80393168[pObj->field_0x4];

    pObj->vec_0x10.y = y;
    pObj->vec_0x10.z = z;
    pObj->vec_0x10.x = x;
}
