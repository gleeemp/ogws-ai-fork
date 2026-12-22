#include <Pack/types_pack.h>

/**
 * @brief A three-float vector (position, direction or scale)
 */
struct Unk803037E4Vec {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

/**
 * @brief Object written by this function: two vector slots and a float slot
 *
 * fabricated: the class has no header here; only the fields this function
 * writes are named.
 */
struct Unk80304488 {
    Unk803037E4Vec unk00[2]; // at 0x00
    Unk803037E4Vec unk18[2]; // at 0x18
    f32 unk30[2];            // at 0x30
};

/**
 * @brief Stores a pair of vectors and a value at the slot idx of the object
 *
 * Each component of the second vector is read right after the matching one
 * of the first is written, because a caller may pass memory that overlaps
 * the object.
 */
extern "C" void fn_80304488(Unk80304488* pObj, u8 idx, Unk803037E4Vec* pSrcA,
                            Unk803037E4Vec* pSrcB, f32 value) {
    f32 ax = pSrcA->x;
    f32 ay = pSrcA->y;
    f32 az = pSrcA->z;
    pObj->unk00[idx].x = ax;
    f32 bx = pSrcB->x;
    pObj->unk00[idx].y = ay;
    f32 by = pSrcB->y;
    pObj->unk00[idx].z = az;
    f32 bz = pSrcB->z;
    pObj->unk18[idx].x = bx;
    pObj->unk18[idx].y = by;
    pObj->unk18[idx].z = bz;
    pObj->unk30[idx] = value;
}
