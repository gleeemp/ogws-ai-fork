// Behaviour-equivalent tier: tests a point against a lazily registered bounds region
// and, when the point is inside it, against a height limit.
#include <Pack/types_pack.h>

#include <revolution/MTX.h>

extern "C" f32 lbl_804C3360;
extern "C" f32 lbl_804C3380;
extern "C" f32 lbl_804C3384;
extern "C" f32 lbl_804BDEE4;
extern "C" s8 lbl_804BF788;
extern "C" u8 lbl_804A6638[];

extern "C" void fn_801BEA7C();
extern "C" void fn_801BF308(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" void fn_801BF1CC(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pArg);

/**
 * @brief Static region shared by the bounds tests of this unit
 */
struct UnkRegion {
    u8 pad_00[0xC];   // at 0x0
    Vec mpCenter;     // at 0xC
    u8 pad_18[0x2D0]; // at 0x18
    u8 mpArg[0xC];    // at 0x2E8, registered as the destructor argument
    Vec mpBound;      // at 0x2F4
};

/**
 * @brief Tests whether a point lies outside a lazily initialized region, then checks its height
 *
 * @param pVec Point
 * @return Whether the point is outside the region
 */
extern "C" bool fn_80257074(int, Vec* pVec) {
    UnkRegion* pRegion = (UnkRegion*)lbl_804A6638;

    if (!lbl_804BF788) {
        pRegion->mpBound.x = lbl_804C3380;
        pRegion->mpBound.y = lbl_804C3360;
        pRegion->mpBound.z = lbl_804C3380;
        __register_global_object(&pRegion->mpBound, (void*)fn_801BEA7C, pRegion->mpArg);
        lbl_804BF788 = 1;
    }

    Vec offset;
    Vec limit;
    fn_801BF308(&limit, &pRegion->mpCenter, &pRegion->mpBound);
    if (pVec->x < limit.x || pVec->z < limit.z) {
        return false;
    }

    fn_801BF1CC(&offset, pVec, &pRegion->mpCenter);
    offset.y = lbl_804C3360;
    return PSVECMag(&offset) > lbl_804BDEE4;
}
