#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8021A5E4.h>

#include <nw4r/math.h>

// Extern Functions
extern "C" void fn_8021AFCC(void* pObj, s32 arg);
extern "C" void fn_8021C9D4(RPTnsSndObject* pObj, s32 arg);
extern "C" RPTnsSndEntry* fn_8021BD48(RPTnsSndObject* pObj);
extern "C" void fn_8021D26C(RPTnsSndObject* pObj, nw4r::math::VEC3* pOut,
                            nw4r::math::VEC3* pIn);
extern "C" s32 fn_8021AD38(Unk803C3D08* pObj);

// Extern Data
extern "C" u32 lbl_804BF678;
extern "C" u32 lbl_804BF67C;
extern "C" f32 lbl_804C24D0;
extern "C" f32 lbl_804C24E0;
extern "C" f32 lbl_804C2530;
extern "C" f32 lbl_804C2534;
extern "C" f32 lbl_804C251C;

/**
 * @brief Advances the shared generator one step and returns its next 15-bit value
 */
static s32 NextRandomBits(u32& seed, u32& mix) {
    seed = seed * 0x41C64E6D + 0x3039;
    if ((mix & 1) != 0) {
        mix ^= 0x11020;
    }
    mix >>= 1;
    return ((seed ^ mix) >> 1) & 0x7FFF;
}

/**
 * @brief Updates the shot's aim from the player position
 */
extern "C" void fn_8021B1BC(Unk803C3D08* pObj) {
    if (pObj->mpUnk04->mUnkBC == 1) {
        fn_8021AFCC(pObj, 1);
        return;
    }

    if (pObj->mUnk14 == 0) {
        RPTnsSndEntry* p = fn_8021BD48(pObj->mpUnk04);

        // The entry's word at 0x1CC has no name in the header yet
        if (p != NULL && *(s32*)((u8*)p + 0x1CC) != 0) {
            nw4r::math::VEC3 vec;

            fn_8021D26C(pObj->mpUnk04, &vec, &p->mVec08);
            if (vec.z < lbl_804C251C) {
                pObj->mUnk14 = 1;
            }
        }
    }

    if (pObj->mUnk74 < 0) {
        s32 id = fn_8021AD38(pObj);

        pObj->mUnk74 = id;
        if (id >= 0) {
            if (PSVECMag((const Vec*)((u8*)fn_8021BD48(pObj->mpUnk04) + 0x1B8)) >
                lbl_804C2530) {
                u32 seed = lbl_804BF678;
                u32 mix = lbl_804BF67C;
                s32 rnd = NextRandomBits(seed, mix);

                lbl_804BF678 = seed;
                lbl_804BF67C = mix;

                // The header types 0xB8 as s32, but retail loads it as a float
                f32 mag = lbl_804C2534 * *(f32*)((u8*)pObj->mpUnk04 + 0xB8);

                pObj->mUnk60.z = lbl_804C24E0;
                pObj->mUnk70 = mag * (rnd / lbl_804C24D0);
            } else {
                pObj->mUnk70 = 0;
            }
        }
    }

    if (pObj->mUnk74 >= 0) {
        if (--pObj->mUnk70 < 0) {
            pObj->mUnk70 = 0;
            fn_8021C9D4(pObj->mpUnk04, pObj->mUnk74);
            fn_8021AFCC(pObj, 3);
        }
    }
}
