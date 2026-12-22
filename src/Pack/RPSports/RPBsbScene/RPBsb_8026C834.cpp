#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026C834.h>

// Extern Functions
extern "C" f32 fn_801BEB1C(f32 max);
extern "C" void fn_80253BBC(void* pObj);
extern "C" void fn_80253D34(void* pObj, f32* pMtx);
extern "C" void fn_80253EB4(void* pObj);
extern "C" void fn_80254340(void* pObj);
extern "C" s32 fn_802656BC(s32 handle, s32 index);
extern "C" void fn_802699BC(void* pObj, u8 mode);
extern "C" void fn_8026A7CC(void* pOut, void* pObj, void* pVec);
extern "C" void fn_8025FF4C(void* pObj);
extern "C" void fn_8026AA3C(void* pObj);
extern "C" void fn_8026AD3C(void* pObj);

// Extern Data
extern f32 lbl_804BE288;
extern f32 lbl_804BE28C;
extern f32 lbl_804BE29C;
extern f32 lbl_804BE2A0;
extern f32 lbl_804BE2AC;
extern f32 lbl_804BE2B0;
extern f32 lbl_804BE2B4;
extern u32 lbl_803C5F58;
extern const f32 lbl_804C3724;
extern const f32 lbl_804C3728;
extern const f32 lbl_804C3730;
extern const f32 lbl_804C3734;
extern const f32 lbl_804C3748;
extern const f32 lbl_804C3758;
extern const f32 lbl_804C3768;
extern const f32 lbl_804C3774;
extern const f32 lbl_804C3778;
extern const f32 lbl_804C3788;
extern const f32 lbl_804C37A0;
extern const f32 lbl_804C37A4;
extern const f32 lbl_804C37A8;

struct UnkMtx8026C834 {
    f32 m00; // at 0x0
    f32 m01; // at 0x4
    f32 m02; // at 0x8
    f32 m03; // at 0xC
    f32 m04; // at 0x10
    f32 m05; // at 0x14
    f32 m06; // at 0x18
    f32 m07; // at 0x1C
    f32 m08; // at 0x20
    f32 m09; // at 0x24
    f32 m10; // at 0x28
    f32 m11; // at 0x2C
    f32 m12; // at 0x30
    f32 m13; // at 0x34
    f32 m14; // at 0x38
    f32 m15; // at 0x3C
    u32 mTag; // at 0x40
};

extern "C" void fn_8026CF60(Unk803C5F58* pObj) {
    fn_8025FF4C(pObj->mpUnk44);
}

extern "C" s32 fn_8026CF58(void) {
    return 1;
}

extern "C" void* fn_8026CEA0(void* pObj) {
    u8* pSelf = (u8*)pObj;
    f32 zero = lbl_804C3724;

    *(s32*)(pSelf + 0x4) = 0;
    *(s32*)(pSelf + 0x8) = 0;
    *(s32*)(pSelf + 0xC) = 0;
    *(s32*)(pSelf + 0x10) = 0;
    *(s32*)(pSelf + 0x14) = 0;
    *(f32*)(pSelf + 0x18) = zero;
    *(s32*)(pSelf + 0x1C) = 0;
    *(s32*)(pSelf + 0x20) = 1;
    *(u8*)(pSelf + 0x24) = 0;
    *(u8*)(pSelf + 0x25) = 0;
    *(u8*)(pSelf + 0x26) = 0;
    *(f32*)(pSelf + 0x28) = zero;
    *(s32*)(pSelf + 0x2C) = 0;
    *(s32*)(pSelf + 0x30) = 0;
    *(s32*)(pSelf + 0x34) = 0;
    *(s32*)(pSelf + 0x38) = 0;
    *(u8*)(pSelf + 0x3C) = 0;
    *(u8*)(pSelf + 0x3D) = 0;
    *(f32*)(pSelf + 0x40) = zero;
    *(u32**)pSelf = &lbl_803C5F58;
    *(s32*)(pSelf + 0x44) = 0;
    *(s32*)(pSelf + 0x48) = 0;
    *(f32*)(pSelf + 0x7C) = zero;
    *(f32*)(pSelf + 0x80) = zero;

    u8* pNew = (u8*)::operator new(0x94);
    if (pNew != NULL) {
        fn_80254340(pNew);
    }
    *(u8**)(pSelf + 0x48) = pNew;

    return pSelf;
}

extern "C" s32 fn_8026CE60(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        ::operator delete((void*)arg0);
    }
    return arg0;
}

extern "C" void fn_8026CE4C(Unk803C5F58* pObj) {
    if (pObj->mUnk38 == 0) {
        fn_8026AD3C(pObj);
    } else {
        fn_8026AA3C(pObj);
    }
}

extern "C" void fn_8026CE48(void) {}

extern "C" void fn_8026CDE0(Unk803C5F58* pObj) {
    f32 zero = lbl_804C3724;

    pObj->mUnk1C = 0;
    pObj->mUnk18 = zero;
    pObj->mUnk20 = 1;
    pObj->mUnk40 = zero;
    pObj->mUnk2C = 0;
    pObj->mUnk30 = 0;
    pObj->mUnk38 = 0;
    pObj->mUnk3C = 0;
    pObj->mUnk3D = 0;
    pObj->mUnk74 = 0;
    pObj->mUnk78 = 0;
    pObj->mUnk84 = zero;
    pObj->mUnk4C = 0;
    pObj->mUnk50 = 0;
    pObj->mUnk54 = 0;
    pObj->mUnk58 = 0;
    pObj->mUnk5C = 0;
    pObj->mUnk60 = 0;
    pObj->mUnk64 = 0;
    pObj->mUnk68 = 0;
    pObj->mUnk6C = 0;
    pObj->mUnk70 = 0;
}

extern "C" void fn_8026CDA8(void* pObj) {
    u8* pSelf = (u8*)pObj;
    f32 value = lbl_804C3768;
    f32 zero = lbl_804C3724;

    *(f32*)(pSelf + 0x18) = zero;
    *(s32*)(pSelf + 0x1C) = 0;
    *(s32*)(pSelf + 0x20) = 1;
    *(f32*)(pSelf + 0x40) = zero;
    *(s32*)(pSelf + 0x2C) = 1;
    *(u8*)(pSelf + 0x3C) = 0;
    *(u8*)(pSelf + 0x3D) = 0;
    *(f32*)(pSelf + 0x7C) = value;
    *(f32*)(pSelf + 0x80) = zero;
}

extern "C" void fn_8026CD88(void* pObj) {
    u8* pSelf = (u8*)pObj;
    f32 zero = lbl_804C3724;

    *(u8*)(pSelf + 0x3C) = 0;
    *(f32*)(pSelf + 0x40) = zero;
    *(s32*)(pSelf + 0x30) = 1;
    *(u8*)(pSelf + 0x3D) = 0;
}

extern "C" void fn_8026CD74(void* pObj) {
    // TODO(fork): R4 kept, the same three stores over the object's head as
    // fn_8026CD60 (0x0 is the table pointer), so there is no typed member.
    u8* pSelf = (u8*)pObj;
    f32 zero = lbl_804C3724;

    *(f32*)(pSelf + 0x8) = zero;
    *(f32*)(pSelf + 0x4) = zero;
    *(f32*)(pSelf + 0x0) = zero;
}

extern "C" void fn_8026CD60(void* pObj) {
    // TODO(fork): R4 kept, the three stores land on 0x0/0x4/0x8, where this
    // class keeps its table pointer and the setup-argument pointer, so no
    // typed member covers them: retail zeroes a VEC3 over the object's head.
    u8* pSelf = (u8*)pObj;
    f32 zero = lbl_804C3724;

    *(f32*)(pSelf + 0x8) = zero;
    *(f32*)(pSelf + 0x4) = zero;
    *(f32*)(pSelf + 0x0) = zero;
}

extern "C" f32 fn_8026CD58(Unk803C5F58* pObj) {
    return pObj->mUnk7C;
}

extern "C" void fn_8026CD54(void) {}

/**
 * @brief Gets the blended swing strength of an object
 *
 * @param pObj Object
 * @return Blended strength
 */
extern "C" f32 fn_8026CB98(void* pObj) {
    u8* pSelf = (u8*)pObj;

    f32 max = lbl_804C3734;
    f32 valueA = *(f32*)(*(u8**)(pSelf + 0x4) + 0x18);
    if (valueA > max) {
        valueA = max;
    } else if (valueA < lbl_804C3724) {
        valueA = lbl_804C3724;
    }

    f32 valueB = *(f32*)(*(u8**)(pSelf + 0x4) + 0x18);
    if (valueB > lbl_804C3734) {
        valueB = lbl_804C3734;
    } else if (valueB < lbl_804C3724) {
        valueB = lbl_804C3724;
    }

    f32 ratio = lbl_804C3734 -
                (f32)(*(s32*)(pSelf + 0x78)) /
                    (lbl_804C3778 * valueB + lbl_804C3774);
    if (ratio > lbl_804C3734) {
        ratio = lbl_804C3734;
    } else if (ratio < lbl_804C3724) {
        ratio = lbl_804C3724;
    }

    f32 power = lbl_804C3758 * (lbl_804C37A8 * (ratio * valueA));
    if (power > lbl_804C3728) {
        power = lbl_804C3728;
    } else if (power < lbl_804C3748) {
        power = lbl_804C3748;
    }

    s32 handle = *(s32*)(*(u8**)(pSelf + 0x44) + 0x180);
    s32 index = fn_802656BC(handle, *(s32*)(pSelf + 0x34)) -
                fn_802656BC(handle, *(s32*)(pSelf + 0x34) ^ 1);
    if (index < 0) {
        index = 0;
    } else if (index > 4) {
        index = 4;
    }

    f32 weights[5] = {0.0f, 0.0f, 0.1f, 0.25f, 0.5f};

    if (fn_801BEB1C(lbl_804C3734) < weights[index]) {
        power *= lbl_804BE2B4;
    }

    return power;
}

extern "C" f32 fn_8026CB90(void) {
    return lbl_804C3724;
}

extern "C" f32 fn_8026CAF0(void* pObj, f32 value) {
    u8* pSelf = (u8*)pObj;
    f32 abs = __fabs(value);
    f32 result = lbl_804C3724;

    if (abs > lbl_804BE2A0) {
        f32 t = (abs - lbl_804BE2A0) / (lbl_804BE29C - lbl_804BE2A0);

        if (t > lbl_804C3734) {
            t = lbl_804C3734;
        } else if (t < result) {
            t = result;
        }

        result = t * (lbl_804BE2B0 - lbl_804BE2AC) + lbl_804BE2AC;

        if (*(f32*)(pSelf + 0x84) < lbl_804C3724) {
            result *= lbl_804C3730;
        }
    }

    f32 sum = *(f32*)(pSelf + 0x84) + result;

    if ((*(s32*)(*(u8**)(*(u8**)(pSelf + 0x10) + 0x50) + 0x1C) == 1) && (sum < lbl_804C3724)) {
        return sum * lbl_804C3730;
    }

    return sum;
}

extern "C" f32 fn_8026CAA8(Unk803C5F58* pObj) {
    f32 value = pObj->mpUnk04->mUnk18;

    if (value > lbl_804C3734) {
        value = lbl_804C3734;
    } else if (value < lbl_804C3724) {
        value = lbl_804C3724;
    }

    return lbl_804C3758 * (lbl_804C37A4 * (lbl_804C3734 - value) + lbl_804C3734);
}

extern "C" f32 fn_8026CA6C(Unk803C5F58* pObj) {
    f32 value = pObj->mpUnk04->mUnk18;

    if (value > lbl_804C3734) {
        value = lbl_804C3734;
    } else if (value < lbl_804C3724) {
        value = lbl_804C3724;
    }

    return lbl_804C37A0 * value + lbl_804C3788;
}

extern "C" f32 fn_8026C9BC(void* pObj) {
    f32 value = *(f32*)(*(u8**)((u8*)pObj + 0x4) + 0x18);

    if (value > lbl_804C3734) {
        value = lbl_804C3734;
    } else if (value < lbl_804C3724) {
        value = lbl_804C3724;
    }

    s32 scaled = (s32)(value * lbl_804BE288 + lbl_804BE28C);
    f32 ratio = (f32)(*(s32*)((u8*)pObj + 0x74) - scaled) / (f32)scaled;

    if (ratio > lbl_804C3734) {
        ratio = lbl_804C3734;
    } else if (ratio < lbl_804C3724) {
        ratio = lbl_804C3724;
    }

    return ratio;
}

extern "C" void fn_8026C9B8(void) {}

/**
 * @brief Sets up the camera of the object
 *
 * @param pObj Object
 * @param arg1 Mode byte
 * @param arg2 Field of view
 */
extern "C" void fn_8026C834(void* pObj, u8 arg1, s32 arg2) {
    u8* pSelf = (u8*)pObj;
    UnkMtx8026C834 mtx;
    UnkMtx8026C834 tmp;

    mtx.m15 = lbl_804C3730;
    mtx.m02 = lbl_804C3724;
    mtx.m01 = lbl_804C3724;
    mtx.m00 = lbl_804C3724;
    mtx.m05 = lbl_804C3724;
    mtx.m04 = lbl_804C3724;
    mtx.m03 = lbl_804C3724;
    mtx.m08 = lbl_804C3724;
    mtx.m07 = lbl_804C3724;
    mtx.m06 = lbl_804C3724;
    mtx.m11 = lbl_804C3724;
    mtx.m10 = lbl_804C3724;
    mtx.m09 = lbl_804C3724;
    mtx.m14 = lbl_804C3724;
    mtx.m13 = lbl_804C3724;
    mtx.m12 = lbl_804C3724;

    pSelf[0x24] = arg1;
    *(f32*)(pSelf + 0x18) = (f32)arg2;

    fn_8026A7CC(&tmp, pSelf, pSelf + 0x18);

    mtx = tmp;

    u8* p14 = *(u8**)(pSelf + 0x14);

    fn_80253EB4(p14);
    fn_80253BBC(p14);
    fn_80253D34(p14, (f32*)&mtx);

    u8* p8 = *(u8**)(pSelf + 0x8);
    *(u8**)(p8 + 0x54) = p14;
    fn_802699BC(p8, *(u8*)(pSelf + 0x26));
}
