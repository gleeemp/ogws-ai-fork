// Behaviour-equivalent tier: blends the entry's height and side position into
// a direction vector and places it on the sound object, written from the
// disassembly; certified by equiv_test, not by bytes.
#include <types.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802178E0.h>

#include <nw4r/math.h>

// Data left in the retail binary
extern "C" const f32 lbl_804C2438;
extern "C" const f32 lbl_804C243C;
extern "C" const f32 lbl_804C2440;
extern "C" const f32 lbl_804C2444;
extern "C" const f32 lbl_804C2448;
extern "C" const f32 lbl_804C244C;

// Functions defined in other units (fn_8021958C is this unit's own)
extern "C" Vec2 fn_8021958C(Unk803C38F8* pObj, f32 t0, f32 t1, f32 t2, f32 t3);
extern "C" void fn_8021D26C(RPTnsSndObject* pObj, nw4r::math::VEC3* pOut,
                           const nw4r::math::VEC3* pIn);
extern "C" void fn_80223F88(void* pObj, nw4r::math::VEC3* pVec, void* pArg);

/**
 * @brief Blends the entry's height and position into a direction vector and
 * places it on the sound object
 *
 * @param pObj Object holding the sound object
 * @param pEntry Sound entry whose position is blended
 * @param pIn Direction vector scaled by the interpolation
 * @param a Height weight
 * @param b Side weight
 */
extern "C" void fn_80219840(Unk803C38F8* pObj, RPTnsSndEntry* pEntry,
                           nw4r::math::VEC3* pIn, f32 a, f32 b) {
    RPTnsSndObject* pSound = pObj->mpSound;
    f32 blend1 = a * (pSound->mUnk90 - pSound->mUnk94) + pSound->mUnk94;
    f32 blend2 = b * (pSound->mUnk98 - pSound->mUnk9C) + pSound->mUnk9C;

    f32 t0 =
        (nw4r::math::FAbs(pEntry->mVec08.z) - lbl_804C2438) / lbl_804C243C;
    if (t0 < lbl_804C2440) {
        t0 = lbl_804C2440;
    } else if (t0 > lbl_804C2444) {
        t0 = lbl_804C2444;
    }

    f32 t3 = pEntry->mVec08.y / lbl_804C2448;
    if (t3 < lbl_804C2440) {
        t3 = lbl_804C2440;
    } else if (t3 > lbl_804C244C) {
        t3 = lbl_804C244C;
    }

    Vec2 v = fn_8021958C(pObj, t0, blend2, blend1, t3);

    nw4r::math::VEC3 out;
    out.x = pIn->x * v.x;
    out.y = v.y;
    out.z = pIn->z * v.x;

    fn_8021D26C(pSound, &out, &out);
    fn_80223F88(pEntry, &out, pSound);
}
