#include <egg/core.h>
#include <types.h>

#include <Pack/RPUtility/RPUtlVec3.h>

// Extern Functions
extern "C" void* fn_8025EB90(void* pObj, int freeFlag);
extern "C" void* fn_8025A4D4(void* pObj, int freeFlag);

/**
 * @brief Thunk to the destructor at a negative offset
 */
extern "C" void* fn_8025FF44(void* pObj, int freeFlag) {
    return fn_8025EB90((u8*)pObj - 0x164, freeFlag);
}

/**
 * @brief Thunk to the destructor at a negative offset
 */
extern "C" void* fn_8025FF3C(void* pObj, int freeFlag) {
    return fn_8025A4D4((u8*)pObj - 0x164, freeFlag);
}

/**
 * @brief Thunk to the destructor at a negative offset
 */
extern "C" void* fn_8025FF34(void* pObj, int freeFlag) {
    return fn_8025EB90((u8*)pObj - 0x2C, freeFlag);
}

// Extern Data
extern f32 lbl_804BDFBC;
extern f32 lbl_804BDFEC;
extern f32 lbl_804BDFF0;

// TODO(fork): 91.09% scheduling: the initializer these globals generate clears the six leading bat poses
// as one ascending 0x120-byte block, where retail clears each 0x30 matrix on its own, descending. A 12-float
// MTX34 list, six separate statics and one initializer with the rest defaulted all merge into that block
// here, and no compiler version does otherwise (flagsweep, 2026-12-23 and 2026-12-24). The .bss holes
// (0x90, 0x60, 0x30) and the first words of the .sdata2 pool belong to the original file's other functions,
// which sit in neighbouring units; reproducing the holes is worth 0.06 points (measured with pads) and the
// frame (0x1c0 against 0x1a0) follows the same pool.
// What has been ruled out: the six zero poses as value-initialized elements drop the block to
// 79.56% because a static that is already zero needs no stores; a shared zero-pose constant the array copies
// makes the whole table fold to static data and the initializer disappears; and compiling the unit without
// instruction scheduling drops the function to 27.22%, so the order comes from the scheduler and not from a
// spelling. Retail's zero block is a reversed per-matrix fill (0x2c down to 0x00, matrices ascending, the
// first element of the first matrix coming last), which neither constructor of this header produces.
// Also ruled out: splitting the table at the 6/9 border, where retail's zero block is exactly six
// whole matrices, into two arrays scores 90.30%. A scan of every unit's listing finds this function's block
// the only run of float stores that descends: 263 other runs of eight or more ascend, the engine's chained
// zero assignments (`_03 = _02 = _01 = _00 = 0.0f`) among them, so no source idiom in the tree writes a
// zero fill downwards.
// Also ruled out: the leading six are not a different element type. Their store
// order (0x2c down to 0x04, then 0x00, per 0x30 block, blocks ascending) is the reverse of the 12-argument
// construction's ascending order, but a probe shows `makeZero` itself also stores ascending (_00 first), so the
// reversal is the scheduler's per-element grouping and not makeZero. A `ZeroPose() { makeZero(); }` element
// constructor, also spelled `inline`, keeps the constructor out of line and drops the function to 77.74%, and
// the six as EGG::Matrix34f with an inlined makeZero drop it to 75.61%. Moving this table's declaration to the
// end of the file costs ten points (81.05%), and to the top of the file objdiff loses the pair, so its place
// among the vectors is the best of the three.
// Also ruled out: the same 180 values as a flat `f32 sPoses[15][12]` list, which needs no element
// constructor, folds the whole table into static data and drops the function to 23.64%; the elements therefore
// have to keep their constructor.
// Explicit descending member assignments in an inline zero-pose helper do reproduce the descending
// per-matrix clear and raise the score to 91.22%, but the nine-pose constant load/spill schedule stays 48
// instructions off (three fewer stack spill pairs, shifted float registers), and writing the members backwards
// is not plausible source, so the table keeps the 12-argument construction at 91.09%.
// Static vectors of the unit
static RPUtlVec3 sVec69B4(0.0f, 0.0f, 0.0f);
static RPUtlVec3 sVec69CC(0.875f, 0.0f, 0.25f);
static RPUtlVec3 sVec69E4(-12.0f, 0.0f, 12.0f);
static RPUtlVec3 sVec69FC(3.0f, 2.0f, 1.0f);
static RPUtlVec3 sVec6AA4(-1.0f, 0.0f, 1.0f);
static RPUtlVec3 sVec6ABC(0.0f, 0.0f, 0.0f);
static RPUtlVec3 sVec6AD4(0.0f, 0.0f, 0.0f);
static RPUtlVec3 sVec6B4C(lbl_804BDFEC, lbl_804BDFBC, lbl_804BDFF0);
static RPUtlVec3 sVec6B64(lbl_804BDFF0, lbl_804BDFBC, lbl_804BDFEC);
//! Middle of the two ends above // fabricated
f32 lbl_804BF7A8 = 0.5f * (lbl_804BDFEC + lbl_804BDFF0);
static RPUtlVec3 sVec6B7C(2.0f, 5.0f, 2.0f);
static RPUtlVec3 sVec6B94(-3.8729f, 9.8281f, -1.576f);
static RPUtlVec3 sVec6BAC(0.0f, 0.0f, 0.0f);
//! Bat poses over a swing
static nw4r::math::MTX34 sPoses[15] = {
    nw4r::math::MTX34(0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f),
    nw4r::math::MTX34(0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f),
    nw4r::math::MTX34(0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f),
    nw4r::math::MTX34(0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f),
    nw4r::math::MTX34(0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f),
    nw4r::math::MTX34(0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f),
    nw4r::math::MTX34(0.187f, -0.981f, 0.059f, 5.9f,
                   0.299f, 0.0f, -0.954f, 7.6f,
                   0.936f, 0.196f, 0.294f, -0.8f),
    nw4r::math::MTX34(0.74f, -0.6f, 0.303f, 6.5f,
                   0.372f, -0.011f, -0.928f, 7.8f,
                   0.56f, 0.8f, 0.215f, -0.3f),
    nw4r::math::MTX34(0.942f, 0.088f, -0.323f, 7.907f,
                   -0.323f, -0.013f, -0.946f, 8.0f,
                   -0.087f, 0.996f, 0.016f, 1.465f),
    nw4r::math::MTX34(0.65f, 0.614f, -0.448f, 10.002f,
                   -0.567f, 0.001f, -0.823f, 8.3f,
                   -0.505f, 0.789f, 0.349f, 2.121f),
    nw4r::math::MTX34(0.41f, 0.835f, -0.368f, 10.885f,
                   -0.717f, 0.045f, -0.695f, 8.4f,
                   -0.564f, 0.549f, 0.617f, 0.679f),
    nw4r::math::MTX34(0.248f, 0.95f, -0.189f, 11.261f,
                   -0.822f, 0.103f, -0.561f, 8.4f,
                   -0.513f, 0.294f, 0.806f, -0.665f),
    nw4r::math::MTX34(0.198f, 0.98f, 0.002f, 11.4f,
                   -0.905f, 0.183f, -0.384f, 8.5f,
                   -0.376f, 0.074f, 0.924f, -1.7f),
    nw4r::math::MTX34(0.246f, 0.948f, 0.202f, 11.5f,
                   -0.902f, 0.3f, -0.311f, 8.4f,
                   -0.355f, -0.106f, 0.929f, -2.4f),
    nw4r::math::MTX34(0.325f, 0.874f, 0.361f, 11.7f,
                   -0.913f, 0.389f, -0.12f, 8.4f,
                   -0.246f, -0.291f, 0.925f, -2.8f),
};
static RPUtlVec3 sVec6E94;
static RPUtlVec3 sVec6EDC(3.0f, 0.5f, 3.0f);
static RPUtlVec3 sVec6EF4(0.3f, 0.84f, 0.1f);
