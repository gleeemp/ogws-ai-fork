// Behaviour-equivalent tier: the batting-range target's per-hit reset. It clears
// the flag byte at 0x283, zeroes the value at 0x278, passes the target's 0x29C
// value to the shot-parameter owner at 0x48 and calls fn_8026EA24 with the two
// floats at 0x290 and 0x294. It then takes a vector from fn_8025ABEC, copies
// the old values at 0x4A8, 0x4AC and 0x4B0 into 0x49C, 0x4A0 and 0x4A4, stores
// the vector at 0x4A8..0x4B0, and resets the constants at 0x4B4..0x4CC.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

#include <nw4r/math.h>

// Extern Functions
extern "C" void fn_8026EA24(Unk8026E8ECObj* pObj, int arg1, f32 arg2, f32 arg3);
extern "C" void fn_8025ABEC(nw4r::math::VEC3* pOut, void* pObj);

// Extern Data
extern f32 lbl_804C3430;
extern f32 lbl_804BE058;
extern f32 lbl_804BE05C;
extern f32 lbl_804BDFD0;

/**
 * @brief Resets the target's hit state for the next pass
 *
 * @param pObj Batting-range target
 */
extern "C" void fn_8025C934(Unk803C591C* pObj) {
    nw4r::math::VEC3 v;

    pObj->mUnk283 = 0;
    f32 speed = pObj->mUnk29C;
    pObj->mUnk278 = lbl_804C3430;
    pObj->mpUnk48->mUnk0C = speed;
    fn_8026EA24(pObj->mpUnk48, 2, pObj->mUnk290, pObj->mUnk294);
    fn_8025ABEC(&v, pObj);

    pObj->mUnk49C = pObj->mUnk4A8;
    pObj->mUnk4A4 = pObj->mUnk4B0;
    pObj->mUnk4A0 = pObj->mUnk4AC;

    pObj->mUnk4A8 = v.x;
    pObj->mUnk4AC = v.y;
    pObj->mUnk4B0 = v.z;
    pObj->mUnk4B4 = lbl_804C3430;
    pObj->mUnk4B8 = lbl_804BE058;
    pObj->mUnk4C0 = pObj->mUnk4C4;
    pObj->mUnk4C4 = lbl_804BDFD0;
    pObj->mUnk4C8 = lbl_804C3430;
    pObj->mUnk4CC = lbl_804BE05C;
}
