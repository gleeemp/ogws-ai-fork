// Behaviour-equivalent tier: intersects a segment against two planes of the current
// collision entry, written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolClub.h>

#include <nw4r/math/math_types.h>

extern "C" void fn_802A424C(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pA,
                            const nw4r::math::VEC3* pB, const nw4r::math::VEC3* pC,
                            const nw4r::math::VEC3* pD, f32 scale);

/**
 * @brief Intersects a segment against two planes of an entry
 *
 * @param pObj Object
 */
extern "C" void fn_802A4194(RPGolClub7E88* pObj) {
    u16 index = *pObj->mp58;
    RPGolKColEntry* pEntry = &pObj->mpEntries[index];
    const nw4r::math::VEC3* p4 = (const nw4r::math::VEC3*)(pObj->mp4 + pEntry->m4 * 0xC);
    const nw4r::math::VEC3* p6 = (const nw4r::math::VEC3*)(pObj->mp8 + pEntry->m6 * 0xC);
    const nw4r::math::VEC3* p8 = (const nw4r::math::VEC3*)(pObj->mp8 + pEntry->m8 * 0xC);
    const nw4r::math::VEC3* pA = (const nw4r::math::VEC3*)(pObj->mp8 + pEntry->mA * 0xC);
    const nw4r::math::VEC3* pC = (const nw4r::math::VEC3*)(pObj->mp8 + pEntry->mC * 0xC);
    nw4r::math::VEC3 v0;
    nw4r::math::VEC3 v1;

    fn_802A424C(&v0, p4, p6, pC, p8, pEntry->m0);
    fn_802A424C(&v1, p4, p6, pC, pA, pEntry->m0);
}
