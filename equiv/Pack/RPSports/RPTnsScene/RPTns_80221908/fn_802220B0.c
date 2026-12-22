// Behaviour-equivalent tier: rejects a trail entry that lies in a box in the
// sound's local frame or is blocked by the scene object, rejects one outside
// the angle limit, and otherwise steps the trail's blend towards the entry
// (fn_802222E8) and returns its result.
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80221908.h>

extern "C" {
extern void* lbl_804BF768;
extern const f32 lbl_804C1A20;
extern const f32 lbl_804C25AC;
extern const f32 lbl_804C25C0;
extern const f32 lbl_804C25CC;
extern const f32 lbl_804C25D4;
extern const f32 lbl_804C25D8;
extern const f32 lbl_804C25DC;
extern const f32 lbl_804C25E0;
extern const f32 lbl_804C25E4;
extern const f32 lbl_804C25E8;
extern const f32 lbl_804C25EC;
extern const f32 lbl_804C25F0;
int fn_80224CF8(void* pObj, const void* pVec);
void fn_8021D26C(void* pUnk, void* pOut, void* pIn);
nw4r::math::VEC3* fn_8021CB54(void* pUnk);
BOOL fn_802222E8(Unk803C40B8* pObj, void* pVec, void* pPos, f32 angle, f32 a, f32 b, f32 c, f32 d);
}

extern "C" BOOL fn_802220B0(Unk803C40B8* pObj, void* pData) {
    nw4r::math::VEC3 local;
    nw4r::math::VEC3 vec2;
    nw4r::math::VEC3 pos;

    fn_8021D26C(pObj->mpSound, &local, pData);

    if (local.z < lbl_804C25AC && local.y < lbl_804C25D8 && local.x < lbl_804C25DC &&
        local.x > lbl_804C25E0 &&
        local.z > lbl_804C25E4 * (local.y - lbl_804C25D8) / lbl_804C25D8) {
        return FALSE;
    }

    void* pBlock = *(void**)((u8*)lbl_804BF768 + 0x28);
    void* pBlocker = *(void**)((u8*)pBlock + 0x34);
    if (pBlocker != NULL && fn_80224CF8(pBlocker, pData) != 0) {
        return FALSE;
    }

    nw4r::math::VEC3* pPos = fn_8021CB54(pObj->mpSound);

    f32 f2;
    switch (pObj->mUnk08) {
    case 0:
        f2 = pObj->mUnk0C - lbl_804C25CC;
        break;
    case 1:
        f2 = lbl_804C25CC + pObj->mUnk0C;
        break;
    case 2:
        if (pObj->mpSound->mpUnk38->mUnk14 != 0) {
            f2 = lbl_804C25CC + pObj->mUnk0C;
        } else {
            f2 = pObj->mUnk0C - lbl_804C25CC;
        }
        break;
    default:
        return FALSE;
    }

    f32 limit = lbl_804C25E8 * lbl_804C1A20;
    if (f2 < -limit || f2 > limit) {
        return FALSE;
    }

    fn_8021D26C(pObj->mpSound, &vec2, pData);

    pos.x = pPos->x;
    pos.y = lbl_804C25C0 + pPos->y;
    pos.z = pPos->z;

    return fn_802222E8(pObj, &vec2, &pos, pObj->mUnk0C, lbl_804C25C0, lbl_804C25D4,
                       lbl_804C25F0 * lbl_804C1A20, lbl_804C25EC * lbl_804C1A20);
}
