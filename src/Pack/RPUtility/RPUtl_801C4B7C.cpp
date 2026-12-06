#include <Pack/RPUtility.h>

/**
 * @brief Three-component vector
 */
struct Unk801C4FB0_Vec {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

/**
 * @brief Object whose accumulated positions fn_801C4FE0 updates
 */
struct Unk801C4FE0 {
    u8 pad00[0x1C]; // at 0x00
    f32 unk1C;      // at 0x1C
    f32 unk20;      // at 0x20
    f32 unk24;      // at 0x24
    u8 pad28[0xB8]; // at 0x28
    f32 unkE0;      // at 0xE0
    f32 unkE4;      // at 0xE4
    f32 unkE8;      // at 0xE8
};

extern "C" void fn_801C4C38(Unk801C4FE0* pSelf, Unk801C4FB0_Vec* pA, Unk801C4FB0_Vec* pB,
                            u32 arg4, u32 arg5);

/**
 * @brief Scales a vector by the reciprocal of the specified value
 *
 * @param pOut Output vector
 * @param pIn Input vector
 * @param value Value to divide by
 */
extern "C" void fn_801C4FB0(Unk801C4FB0_Vec* pOut, const Unk801C4FB0_Vec* pIn, f32 value) {
    f32 scale = 1.0f / value;

    f32 z = pIn->z * scale;
    f32 y = pIn->y * scale;
    f32 x = pIn->x * scale;

    pOut->z = z;
    pOut->x = x;
    pOut->y = y;
}

/**
 * @brief Accumulates the two offsets computed by fn_801C4C38
 *
 * @param pSelf Target object
 */
extern "C" void fn_801C4FE0(Unk801C4FE0* pSelf, u32 arg1, u32 arg2) {
    Unk801C4FB0_Vec vecB;
    Unk801C4FB0_Vec vecA;

    fn_801C4C38(pSelf, &vecB, &vecA, arg1, arg2);

    pSelf->unk1C += vecB.x;
    pSelf->unk20 += vecB.y;
    pSelf->unk24 += vecB.z;
    pSelf->unkE0 += vecA.x;
    pSelf->unkE4 += vecA.y;
    pSelf->unkE8 += vecA.z;
}
