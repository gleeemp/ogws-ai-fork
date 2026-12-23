#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8021A5E4.h>

#include <nw4r/math.h>

// Extern Functions
extern "C" void fn_8021AFCC(void* pObj, s32 arg);
extern "C" void fn_8021C9D4(void* pObj, s32 arg);
extern "C" void fn_80219CD8(void* pObj);
extern "C" BOOL fn_8021C4BC(void* pObj, f32 value);

// Extern Data
extern "C" void* lbl_803C3D08[];
extern "C" u8 lbl_803C3CD8[];
extern "C" f32 lbl_804A4770[3];
extern "C" u32 lbl_804BF678;
extern "C" u32 lbl_804BF67C;
extern "C" f32 lbl_804C24D0;
extern "C" f32 lbl_804C24E0;
extern "C" f32 lbl_804C24E8;
extern "C" void fn_80219840(u8* pObj, u8* pOther, void* pData, f32 arg1, f32 arg2);
extern "C" void fn_80219968(u8* pObj, void* pData, u32 arg1, u8* pOther, f32 arg2, f32 arg3);
extern "C" void fn_802232F0(void* pOther, f32 value);
extern "C" void fn_80219AFC(void* pObj);
extern "C" s32 fn_8021CAD4(void* pObj);
extern "C" void fn_8021AB58(void* pObj);

typedef void (Unk803C3D08::*Unk803C3D08Pmf)();

extern "C" f32 lbl_804C2508;
extern "C" f32 lbl_804C250C;

extern "C" void fn_8021B118(Unk803C3D08* pObj) {
    if (--pObj->mUnk10 == 0) {
        fn_8021AFCC(pObj, 0);
    }
}

extern "C" void fn_8021B134(Unk803C3D08* pObj) {
    if (--pObj->mUnk10 == 0) {
        fn_8021C9D4(pObj->mpUnk04, 2);
    }
}

extern "C" void* fn_8021B98C(Unk803C3D08* pObj) {
    fn_80219CD8(pObj);
    *(void**)pObj = lbl_803C3D08;
    return pObj;
}

Unk803C3D08::~Unk803C3D08() {}

extern "C" void fn_8021BA24(RPTnsSndObject* pObj) {
    for (s32 i = 5; i >= 0; i--) {
        pObj->mppEffects[i * 2]->forceKill();
        pObj->mppEffects[i * 2 + 1]->forceKill();
    }
}

extern "C" void fn_8021BA8C(RPTnsSndObject* pObj, s32 arg) {
    s32 index;
    if (arg == 0) {
        index = 5;
    } else {
        RPTnsSndSub* pData = pObj->mpUnk38;
        if (pData->mUnk8 >= 0) {
            index = pData->mUnk04;
        } else {
            index = 4;
        }
    }
    pObj->mppEffects[index * 2]->create();
    pObj->mppEffects[index * 2 + 1]->create();
}

extern "C" void fn_8021B880(Unk803C3D08* pObj) {
    Unk803C3D08Pmf* pPmf =
        (Unk803C3D08Pmf*)(lbl_803C3CD8 + pObj->mUnk0C * 0xC);
    (pObj->**pPmf)();
}

extern "C" void fn_8021B154(Unk803C3D08* pObj) {
    RPTnsSndObject* pOther = pObj->mpUnk04;
    if (pOther->mFlagsC0 & 1) {
        if (--pObj->mUnk10 <= 0) {
            if (fn_8021C4BC(pOther, 1.0f)) {
                fn_8021AFCC(pObj, 2);
            }
        }
    }
}

extern "C" void fn_8021B360(Unk803C3D08* pObj) {
    s32 one = 1;

    pObj->mUnk14 = one;
    if (fn_8021CAD4(pObj->mpUnk04) != 0) {
        fn_8021AB58(pObj);
    } else {
        pObj->mUnk14 = one;
    }
    pObj->mUnk18.x = lbl_804A4770[0];
    pObj->mUnk18.y = lbl_804A4770[1];
    pObj->mUnk18.z = lbl_804A4770[2];
    pObj->mUnk30.x = lbl_804A4770[0];
    pObj->mUnk30.y = lbl_804A4770[1];
    pObj->mUnk30.z = lbl_804A4770[2];
    pObj->mUnk48.x = lbl_804A4770[0];
    pObj->mUnk48.y = lbl_804A4770[1];
    pObj->mUnk48.z = lbl_804A4770[2];
    pObj->mUnk3C.x = lbl_804A4770[0];
    pObj->mUnk3C.y = lbl_804A4770[1];
    pObj->mUnk3C.z = lbl_804A4770[2];
    pObj->mUnk54.x = lbl_804A4770[0];
    pObj->mUnk54.y = lbl_804A4770[1];
    pObj->mUnk54.z = lbl_804A4770[2];
    pObj->mUnk6C = -1;
}

/**
 * @brief Object the function below initialises
 *
 * TODO(fork): placeholder name; the table values come from lbl_804A4770.
 */
struct Unk8021B8B8Obj {
    char unk0[0xC];                 // at 0x0
    u32 mUnkC;                      // at 0xC
    u32 mUnk10;                     // at 0x10
    u32 mUnk14;                     // at 0x14
    nw4r::math::VEC3 mUnk18;        // at 0x18
    nw4r::math::VEC3 mUnk24;        // at 0x24 (z at 0x2C is -1.0f)
    nw4r::math::VEC3 mUnk30;        // at 0x30
    nw4r::math::VEC3 mUnk3C;        // at 0x3C
    nw4r::math::VEC3 mUnk48;        // at 0x48
    nw4r::math::VEC3 mUnk54;        // at 0x54
    nw4r::math::VEC3 mUnk60;        // at 0x60
    s32 mUnk6C;                     // at 0x6C
    u32 mUnk70;                     // at 0x70
    s32 mUnk74;                     // at 0x74
};

extern "C" void fn_8021B8B8(Unk8021B8B8Obj* pObj) {
    pObj->mUnkC = 0;
    pObj->mUnk10 = 0;
    pObj->mUnk14 = 0;
    pObj->mUnk18.x = lbl_804A4770[0];
    pObj->mUnk18.y = lbl_804A4770[1];
    pObj->mUnk18.z = lbl_804A4770[2];
    pObj->mUnk24.x = lbl_804A4770[0];
    pObj->mUnk24.y = lbl_804A4770[1];
    pObj->mUnk24.z = -1.0f;
    pObj->mUnk30.x = lbl_804A4770[0];
    pObj->mUnk30.y = lbl_804A4770[1];
    pObj->mUnk30.z = lbl_804A4770[2];
    pObj->mUnk3C.x = lbl_804A4770[0];
    pObj->mUnk3C.y = lbl_804A4770[1];
    pObj->mUnk3C.z = lbl_804A4770[2];
    pObj->mUnk48.x = lbl_804A4770[0];
    pObj->mUnk48.y = lbl_804A4770[1];
    pObj->mUnk48.z = lbl_804A4770[2];
    pObj->mUnk54.x = lbl_804A4770[0];
    pObj->mUnk54.y = lbl_804A4770[1];
    pObj->mUnk54.z = lbl_804A4770[2];
    pObj->mUnk60.x = lbl_804A4770[0];
    pObj->mUnk60.y = lbl_804A4770[1];
    pObj->mUnk60.z = lbl_804A4770[2];
    pObj->mUnk6C = -1;
    pObj->mUnk70 = 0;
    pObj->mUnk74 = -1;
}

// TODO(fork): 96.17% registers: the instruction count now matches retail slot for slot; left are
// the register homes in the LCG updates, the fcmpu/store order of the first block, and the
// integer-to-float bias double, which retail keeps at lbl_804C24D8 but this TU cannot name.
extern "C" void fn_8021B440(u8* pObj, u8* pOther) {
    {
        u32 seed = lbl_804BF678;
        u32 x = lbl_804BF67C;

        seed = seed * 0x41C64E6D + 0x3039;
        lbl_804BF678 = seed;
        if ((x & 1) != 0) {
            x ^= 0x11020;
        }
        u32 y = x >> 1;
        u32 r = seed ^ y;
        lbl_804BF67C = y;
        s32 value = (r >> 16) & 0x7FFF;
        *(f32*)(pObj + 0x8) = value / 32767.0f;
    }

    if (0.0f == *(f32*)(pObj + 0x68)) {
        u8* pData = *(u8**)(*(u8**)(pObj + 4) + 0x14);

        fn_80219968(pObj, pObj + 0x60, *(u32*)(pData + 0x8), pOther + 8, *(f32*)(pData + 0xC),
                    *(f32*)(pData + 0x14));
    }

    {
        u32 seed1 = lbl_804BF678;
        u32 seed2 = lbl_804BF67C;

        seed1 = seed1 * 1103515245 + 12345;
        if (seed2 & 1) {
            seed2 ^= 0x11020;
        }
        seed2 >>= 1;
        s32 value = ((seed1 ^ seed2) >> 16) & 0x7FFF;

        if (value / 32767.0f >= 0.85f) {
            seed1 = seed1 * 1103515245 + 12345;
            lbl_804BF678 = seed1;
            if (seed2 & 1) {
                seed2 ^= 0x11020;
            }
            seed2 >>= 1;
            value = ((seed1 ^ seed2) >> 16) & 0x7FFF;
            lbl_804BF67C = seed2;
            fn_80219840(pObj, pOther, pObj + 0x60, *(f32*)(pObj + 0x8),
                        0.5f * (value / 32767.0f) + 0.5f);
        } else {
            seed1 = seed1 * 1103515245 + 12345;
            lbl_804BF678 = seed1;
            if (seed2 & 1) {
                seed2 ^= 0x11020;
            }
            seed2 >>= 1;
            value = ((seed1 ^ seed2) >> 16) & 0x7FFF;
            lbl_804BF67C = seed2;
            fn_80219840(pObj, pOther, pObj + 0x60, *(f32*)(pObj + 0x8),
                        0.5f * (value / 32767.0f));
        }
    }

    {
        u32 seed1 = lbl_804BF678;
        u32 seed2 = lbl_804BF67C;
        u8* pData = *(u8**)(pObj + 4);

        seed1 = seed1 * 1103515245 + 12345;
        lbl_804BF678 = seed1;
        if (seed2 & 1) {
            seed2 ^= 0x11020;
        }
        seed2 >>= 1;
        s32 value = ((seed1 ^ seed2) >> 16) & 0x7FFF;

        lbl_804BF67C = seed2;
        if (value / 32767.0f <= 0.3f) {
            seed1 = seed1 * 1103515245 + 12345;
            if (seed2 & 1) {
                seed2 ^= 0x11020;
            }
            seed2 >>= 1;
            value = ((seed1 ^ seed2) >> 16) & 0x7FFF;
            f32 volume;

            if (value / 32767.0f >= 0.5f) {
                seed1 = seed1 * 1103515245 + 12345;
                lbl_804BF678 = seed1;
                if (seed2 & 1) {
                    seed2 ^= 0x11020;
                }
                seed2 >>= 1;
                value = ((seed1 ^ seed2) >> 16) & 0x7FFF;
                lbl_804BF67C = seed2;
                volume = *(f32*)(pData + 0xA0) * (value / 32767.0f);
            } else {
                seed1 = seed1 * 1103515245 + 12345;
                lbl_804BF678 = seed1;
                if (seed2 & 1) {
                    seed2 ^= 0x11020;
                }
                seed2 >>= 1;
                value = ((seed1 ^ seed2) >> 16) & 0x7FFF;
                lbl_804BF67C = seed2;
                volume = -*(f32*)(pData + 0xA4) * (value / 32767.0f);
            }

            fn_802232F0(pOther, volume);
        } else {
            fn_802232F0(pOther, 0.0f);
        }
    }
}

// TODO(fork): 97.50% registers: the 40 instructions are the retail ones and only the registers
// differ. Retail holds the multiplier in r5 and reuses that register for the xorshifted seed, with
// the linear seed in r6; here the multiplier takes r4 and the two seeds sit one register lower.
// Declaration order, `x` first, a separate `y` temporary and the in-place `>>=` all measure the
// same registers, so the band is the compiler's choice and not the source's.
/**
 * @brief Draws the next value from the shared random generator into the object
 * @details The generator keeps two seeds: a linear congruential one and a
 * xorshifted one, and the value is the high bits of their exclusive or.
 */
extern "C" void fn_8021B7E0(u8* pObj) {
    u32 seed = lbl_804BF678;
    u32 x = lbl_804BF67C;

    seed = seed * 1103515245 + 12345;
    lbl_804BF678 = seed;
    if (x & 1) {
        x ^= 0x11020;
    }
    x >>= 1;
    u32 r = seed ^ x;
    lbl_804BF67C = x;
    s32 value = (r >> 1) & 0x7FFF;
    *(f32*)(pObj + 0x8) = value / 32767.0f;

    fn_80219AFC(pObj);
    fn_8021AFCC(pObj, 0);
}

extern "C" void* fn_8021CA94(void* pObj);
extern "C" void* fn_8021CA74(void* pObj);
extern "C" s32 fn_8021CAD4(void* pObj);
extern "C" void* fn_8021CB54(void* pObj);
extern "C" s32 fn_801BE1A8(void* pObj);
extern "C" f32 lbl_804C24D0;
extern "C" f32 lbl_804C24E0;
extern "C" f32 lbl_804C24E8;
extern "C" f32 lbl_804C2508;

/**
 * @brief Updates the tennis sound object's wind values from the shared random generator
 *
 * @param pThis Object
 */
// TODO(fork): 66.86% registers: the LCG draws and the float branches are in place;
// left are the register homes of the draw temporaries and the sign test of the last branch.
extern "C" void fn_8021A804(u8* pThis) {
    f32 value = 0.0f;
    f32 zero = 0.0f;
    f32 angle = -125.0f;
    f32 rnd;

    void* pRes = fn_8021CA94(*(void**)(pThis + 4));
    if (fn_8021CAD4(*(void**)(pThis + 4)) != 0) {
        pRes = fn_8021CA74(*(void**)(pThis + 4));
    }

{
    u32 seed = lbl_804BF678;
    u32 x = lbl_804BF67C;
    seed = seed * 0x41C64E6D + 0x3039;
    lbl_804BF678 = seed;
    if ((x & 1) != 0) {
        x ^= 0x11020;
    }
    u32 y = x >> 1;
    u32 r = seed ^ y;
    lbl_804BF67C = y;
    rnd = (f32)((r >> 16) & 0x7FFF) / 32767.0f;
}

    if (rnd >= 0.5f) {
{
    u32 seed = lbl_804BF678;
    u32 x = lbl_804BF67C;
    seed = seed * 0x41C64E6D + 0x3039;
    lbl_804BF678 = seed;
    if ((x & 1) != 0) {
        x ^= 0x11020;
    }
    u32 y = x >> 1;
    u32 r = seed ^ y;
    lbl_804BF67C = y;
    rnd = (f32)((r >> 16) & 0x7FFF) / 32767.0f;
}

        value = 53.825f * rnd;
    } else {
        f32 limit = *(f32*)fn_8021CB54(pRes);

        if (limit >= 12.5f) {
{
    u32 seed = lbl_804BF678;
    u32 x = lbl_804BF67C;
    seed = seed * 0x41C64E6D + 0x3039;
    lbl_804BF678 = seed;
    if ((x & 1) != 0) {
        x ^= 0x11020;
    }
    u32 y = x >> 1;
    u32 r = seed ^ y;
    lbl_804BF67C = y;
    rnd = (f32)((r >> 16) & 0x7FFF) / 32767.0f;
}

            value = 28.825f * rnd + 25.0f;
        } else if (limit <= -12.5f) {
{
    u32 seed = lbl_804BF678;
    u32 x = lbl_804BF67C;
    seed = seed * 0x41C64E6D + 0x3039;
    lbl_804BF678 = seed;
    if ((x & 1) != 0) {
        x ^= 0x11020;
    }
    u32 y = x >> 1;
    u32 r = seed ^ y;
    lbl_804BF67C = y;
    rnd = (f32)((r >> 16) & 0x7FFF) / 32767.0f;
}

            value = (-25.0f) - 28.825f * rnd;
        } else {
{
    u32 seed = lbl_804BF678;
    u32 x = lbl_804BF67C;
    seed = seed * 0x41C64E6D + 0x3039;
    lbl_804BF678 = seed;
    if ((x & 1) != 0) {
        x ^= 0x11020;
    }
    u32 y = x >> 1;
    u32 r = seed ^ y;
    lbl_804BF67C = y;
    rnd = (f32)((r >> 16) & 0x7FFF) / 32767.0f;
}

            value = 28.825f * rnd + 25.0f;
{
    u32 seed = lbl_804BF678;
    u32 x = lbl_804BF67C;
    seed = seed * 0x41C64E6D + 0x3039;
    lbl_804BF678 = seed;
    if ((x & 1) != 0) {
        x ^= 0x11020;
    }
    u32 y = x >> 1;
    u32 r = seed ^ y;
    lbl_804BF67C = y;
    rnd = (f32)((r >> 16) & 0x7FFF) / 32767.0f;
}

            if ((rnd * 32767.0f) >= 0.0f) {
                value = -value;
            }
        }
    }

    *(f32*)(pThis + 0x18) = value;
    *(f32*)(pThis + 0x1C) = zero;
    *(f32*)(pThis + 0x20) = angle;
    *(f32*)(pThis + 0x24) = value - *(f32*)(pThis + 0x3C);
    *(f32*)(pThis + 0x28) = 0.0f;
    *(f32*)(pThis + 0x2C) = angle - *(f32*)(pThis + 0x44);

    if (fn_801BE1A8(pThis + 0x24) == 0) {
        *(f32*)(pThis + 0x28) = 0.0f;
        *(f32*)(pThis + 0x24) = 0.0f;
        *(f32*)(pThis + 0x2C) = -1.0f;
    }
}

extern "C" s32 fn_8021C480(void* pObj);
extern "C" RPTnsSndEntry* fn_8021BD48(RPTnsSndObject* pObj);
extern "C" void fn_8021D26C(RPTnsSndObject* pObj, nw4r::math::VEC3* pOut,
                            nw4r::math::VEC3* pIn);
extern "C" void fn_802233D8(RPTnsSndEntry* pEntry, s32 arg,
                            nw4r::math::VEC3* pVec, s32 arg2);
extern "C" void fn_8021A6B0(Unk803C3D08* pObj);
extern "C" RPTnsSndMgr* lbl_804BF768;

/**
 * @brief Updates the tennis target vector from the object's axes
 *
 * @param pObj Object
 * @return State, or -1 when it cannot continue
 */
extern "C" s32 fn_8021AD38(Unk803C3D08* pObj) {
    if ((s32)lbl_804BF768->mpInfoHolder->mpInfo->mUnk04 != 2) {
        return -1;
    }
    if (fn_8021C480(pObj->mpUnk04) == 0) {
        return -1;
    }
    RPTnsSndEntry* pEntry = fn_8021BD48(pObj->mpUnk04);
    if (pEntry == NULL) {
        return -1;
    }
    if (fn_8021CAD4(pObj->mpUnk04) != 0 && pEntry->mUnk1C4 == 2) {
        return -1;
    }
    if (pObj->mUnk14 == 0) {
        return -1;
    }

    pObj->mUnk30 = pObj->mUnk48;
    pObj->mUnk3C = pObj->mUnk54;

    fn_8021A804((u8*)pObj);
    fn_8021A6B0(pObj);

    f32 f0 = pObj->mUnk24.x * pObj->mUnk30.x + pObj->mUnk24.y * pObj->mUnk30.y +
             pObj->mUnk24.z * pObj->mUnk30.z;
    f32 f1 = pObj->mUnk24.x * pObj->mUnk48.x + pObj->mUnk24.y * pObj->mUnk48.y +
             pObj->mUnk24.z * pObj->mUnk48.z;

    if (0.0f != f0) {
        if (0.0f == f1 || f0 > f1) {
            if (f0 > 0.99f) {
                pObj->mUnk60 = pObj->mUnk24;
            } else {
                if (fn_8021CAD4(pObj->mpUnk04) != 0) {
                    return -1;
                }
                pObj->mUnk60 = pObj->mUnk30;
            }
            return pObj->mUnk6C;
        }
        return -1;
    }

    pObj->mUnk60.x = lbl_804A4770[0];
    pObj->mUnk60.y = lbl_804A4770[1];
    pObj->mUnk60.z = lbl_804A4770[2];

    nw4r::math::VEC3 vec1;
    fn_8021D26C(pObj->mpUnk04, &vec1, &pEntry->mVec08);
    if (vec1.z - ((nw4r::math::VEC3*)fn_8021CB54(pObj->mpUnk04))->z >=
        0.0f) {
        return -1;
    }

    nw4r::math::VEC3 vec2;
    fn_802233D8(pEntry, 5, &vec2, 0);
    fn_8021D26C(pObj->mpUnk04, &vec2, &vec2);
    if (vec2.z - ((nw4r::math::VEC3*)fn_8021CB54(pObj->mpUnk04))->z <
        0.0f) {
        return -1;
    }
    return !(vec2.x - ((nw4r::math::VEC3*)fn_8021CB54(pObj->mpUnk04))->x >=
             0.0f);
}

extern "C" f32 lbl_804C251C;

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

        if (p != NULL) {
            if (*(s32*)((u8*)p + 0x1CC) != 0) {
                nw4r::math::VEC3 vec;

                fn_8021D26C(pObj->mpUnk04, &vec, &p->mVec08);
                if (vec.z < 40.0f) {
                    pObj->mUnk14 = 1;
                }
            }
        }
    }

    if (pObj->mUnk74 < 0) {
        s32 id = fn_8021AD38(pObj);

        pObj->mUnk74 = id;
        if (id >= 0) {
            if (PSVECMag((const Vec*)((u8*)fn_8021BD48(pObj->mpUnk04) + 0x1B8)) >
                1.1f) {
                u32 seed1 = lbl_804BF678;

                seed1 *= 1103515245;
                lbl_804BF678 = seed1 + 12345;
                u32 seed2 = lbl_804BF67C;

                if (seed2 & 1) {
                    seed2 ^= 0x11020;
                }
                seed2 >>= 1;
                s32 rnd = ((lbl_804BF678 ^ seed2) >> 16) & 0x7FFF;

                lbl_804BF67C = seed2;
                f32 mag = 10.0f * *(f32*)((u8*)pObj->mpUnk04 + 0xB8);

                pObj->mUnk60.z = 0.0f;
                pObj->mUnk70 = mag * (rnd / 32767.0f);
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

extern "C" f32 lbl_804C2510;
extern "C" f32 lbl_804C2514;
extern "C" f32 lbl_804C2518;
extern "C" f32 lbl_804C251C;
extern "C" f32 lbl_804C2520;
extern "C" f32 lbl_804C2524;

// Declarations of functions defined in other units
extern "C" void fn_802190E0(void* pObj, f32 arg, nw4r::math::VEC3* pOut1,
                            f32* pOut2);
extern "C" u32 fn_8021CAB4(u8* pObj);

/**
 * @brief Chooses the aim target's move state from the distance to the sound position
 *
 * @param pObj Object
 */
// TODO(fork): 83.23% registers: the structure follows retail; left are the register
// homes (retail keeps pObj in r31 and pEntry in r30, here reversed) and the LCG's float
// registers, which also leave our frame 0x10 short of retail's 0x50.
extern "C" void fn_8021AB58(void* pArg) {
    Unk803C3D08* pObj = (Unk803C3D08*)pArg;
    RPTnsSndEntry* pEntry = fn_8021BD48(pObj->mpUnk04);
    if (pEntry == NULL) {
        pObj->mUnk14 = 0;
        return;
    }

    nw4r::math::VEC3 vec1;
    f32 w;
    fn_802190E0(pEntry->mpUnk1E0, lbl_804C250C, &vec1, &w);

    u8* pOther = (u8*)fn_8021CAB4((u8*)pObj->mpUnk04);

    f32 dz = vec1.z - *(f32*)(pOther + 0x4C);
    f32 dx = vec1.x - *(f32*)(pOther + 0x44);
    f32 dist2 = dx * dx + dz * dz;
    f32 dist = nw4r::math::FSqrt(dist2);

    f32 ratio = dist / lbl_804C2510;
    if (ratio > lbl_804C250C) {
        ratio = lbl_804C250C;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }

    f32 dy = pEntry->mVec08.z - pObj->mpUnk04->mVecs[0].z;
    f32 scale = (lbl_804C2518 * ratio + lbl_804C2514) * pObj->mpUnk04->mUnkA8;

    f32 frame = (nw4r::math::FAbs(dy) - lbl_804C251C) / lbl_804C2510;
    if (frame > lbl_804C250C) {
        frame = lbl_804C250C;
    } else if (frame < 0.0f) {
        frame = 0.0f;
    }

    u32 seed = lbl_804BF678;
    u32 x = lbl_804BF67C;
    seed = seed * 0x41C64E6D + 0x3039;
    lbl_804BF678 = seed;
    if ((x & 1) != 0) {
        x ^= 0x11020;
    }
    u32 y = x >> 1;
    u32 r = seed ^ y;
    lbl_804BF67C = y;
    f32 limit = scale * (lbl_804C2524 * frame + lbl_804C2520);
    f32 rnd = (f32)((r >> 1) & 0x7FFF) / lbl_804C24D0;

    if (rnd >= limit) {
        pObj->mUnk14 = 0;
    } else {
        pObj->mUnk14 = 1;
    }
}

extern "C" f32 lbl_804C252C;
extern "C" f32 lbl_804C24D4;

extern "C" f32 lbl_804C252C;
extern "C" f32 lbl_804C24D4;

extern "C" f32 lbl_804C252C;
extern "C" f32 lbl_804C24D4;

extern "C" f32 lbl_804C252C;
extern "C" f32 lbl_804C24D4;

extern "C" f32 lbl_804C252C;
extern "C" f32 lbl_804C24D4;

extern "C" f32 lbl_804C252C;
extern "C" f32 lbl_804C24D4;

extern "C" f32 lbl_804C252C;
extern "C" f32 lbl_804C24D4;

extern "C" f32 lbl_804C252C;
extern "C" f32 lbl_804C24D4;

extern "C" f32 lbl_804C252C;
extern "C" f32 lbl_804C24D4;

extern "C" f32 lbl_804C252C;
extern "C" f32 lbl_804C24D4;

extern "C" f32 lbl_804C252C;
extern "C" f32 lbl_804C24D4;

extern "C" f32 lbl_804C252C;
extern "C" f32 lbl_804C24D4;

extern "C" f32 lbl_804C252C;
extern "C" f32 lbl_804C24D4;

extern "C" f32 lbl_804C252C;
extern "C" f32 lbl_804C24D4;

extern "C" f32 lbl_804C252C;
extern "C" f32 lbl_804C24D4;

extern "C" f32 lbl_804C252C;
extern "C" f32 lbl_804C24D4;

extern "C" f32 lbl_804C252C;
extern "C" f32 lbl_804C24D4;

/**
 * @brief Moves the aim target's state machine into state @p arg
 *
 * @param pArg Object
 * @param arg State to move to
 */
// TODO(fork): 98.73% registers: 29 of 83 instructions differ in colouring only (the LCG's
// product takes r5 and seed2 r7 where retail keeps the product in r6 and seed2 in r5).
// Declaration order, statement order, `^=` against a plain assignment, and hoisting both
// seeds to function scope all compile to these same bytes (an earlier attempt).
extern "C" void fn_8021AFCC(void* pArg, s32 arg) {
    Unk803C3D08* pObj = (Unk803C3D08*)pArg;

    switch (arg) {
    case 0:
        pObj->mUnk74 = -1;
        break;
    case 1: {
        u32 seed2 = lbl_804BF67C;

        lbl_804BF678 = lbl_804BF678 * 1103515245 + 12345;
        if (seed2 & 1) {
            seed2 ^= 0x11020;
        }
        seed2 >>= 1;
        lbl_804BF67C = seed2;
        pObj->mUnk10 = 0x78;
        break;
    }
    case 2: {
        f32 f2 = pObj->mpUnk04->mUnk84;
        f32 f3;

        if (f2 > 1.0f) {
            f3 = 0.4f * (f2 - 1.0f) + 0.1f;
        } else {
            f3 = (0.1f * (f2 - 0.2f)) / 0.8f;
        }

        u32 seed2 = lbl_804BF67C;

        lbl_804BF678 = lbl_804BF678 * 1103515245 + 12345;
        if (seed2 & 1) {
            seed2 ^= 0x11020;
        }
        seed2 >>= 1;
        lbl_804BF67C = seed2;
        s32 value = ((lbl_804BF678 ^ seed2) >> 1) & 0x7FFF;
        f32 r = value / 32767.0f;

        if (r < f3) {
            pObj->mUnk10 = 0x24;
        } else {
            pObj->mUnk10 = 0x32;
        }
        break;
    }
    case 3:
        pObj->mUnk10 = 0x14;
        break;
    }
    pObj->mUnk0C = arg;
}
