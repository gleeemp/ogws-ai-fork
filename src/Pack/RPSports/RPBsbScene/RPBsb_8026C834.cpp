#include <Pack/types_pack.h>

// Extern Functions
extern "C" void* __nw__FUl(u32 size);
extern "C" void fn_80254340(void* pObj);
extern "C" void fn_8025FF4C(void* pObj);
extern "C" void fn_8026AA3C(void* pObj);
extern "C" void fn_8026AD3C(void* pObj);
extern "C" void __dl__FPv(void* pMem);

// Extern Data
extern f32 lbl_804BE288;
extern f32 lbl_804BE28C;
extern f32 lbl_804BE29C;
extern f32 lbl_804BE2A0;
extern f32 lbl_804BE2AC;
extern f32 lbl_804BE2B0;
extern u32 lbl_803C5F58;
extern f32 lbl_804C3724;
extern f32 lbl_804C3730;
extern f32 lbl_804C3734;
extern f32 lbl_804C3758;
extern f32 lbl_804C3768;
extern f32 lbl_804C3788;
extern f32 lbl_804C37A0;
extern f32 lbl_804C37A4;

extern "C" void fn_8026C9B8(void) {}

extern "C" f32 fn_8026CB90(void) {
    return lbl_804C3724;
}

extern "C" void fn_8026CD54(void) {}

extern "C" f32 fn_8026CD58(void* pObj) {
    return *(f32*)((u8*)pObj + 0x7C);
}

extern "C" void fn_8026CD60(void* pObj) {
    u8* pSelf = (u8*)pObj;
    f32 zero = lbl_804C3724;

    *(f32*)(pSelf + 0x8) = zero;
    *(f32*)(pSelf + 0x4) = zero;
    *(f32*)(pSelf + 0x0) = zero;
}

extern "C" void fn_8026CD74(void* pObj) {
    u8* pSelf = (u8*)pObj;
    f32 zero = lbl_804C3724;

    *(f32*)(pSelf + 0x8) = zero;
    *(f32*)(pSelf + 0x4) = zero;
    *(f32*)(pSelf + 0x0) = zero;
}

extern "C" void fn_8026CD88(void* pObj) {
    u8* pSelf = (u8*)pObj;
    f32 zero = lbl_804C3724;

    *(u8*)(pSelf + 0x3C) = 0;
    *(f32*)(pSelf + 0x40) = zero;
    *(s32*)(pSelf + 0x30) = 1;
    *(u8*)(pSelf + 0x3D) = 0;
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

extern "C" void fn_8026CDE0(void* pObj) {
    u8* pSelf = (u8*)pObj;
    f32 zero = lbl_804C3724;

    *(s32*)(pSelf + 0x1C) = 0;
    *(f32*)(pSelf + 0x18) = zero;
    *(s32*)(pSelf + 0x20) = 1;
    *(f32*)(pSelf + 0x40) = zero;
    *(s32*)(pSelf + 0x2C) = 0;
    *(s32*)(pSelf + 0x30) = 0;
    *(s32*)(pSelf + 0x38) = 0;
    *(u8*)(pSelf + 0x3C) = 0;
    *(u8*)(pSelf + 0x3D) = 0;
    *(s32*)(pSelf + 0x74) = 0;
    *(s32*)(pSelf + 0x78) = 0;
    *(f32*)(pSelf + 0x84) = zero;
    *(s32*)(pSelf + 0x4C) = 0;
    *(s32*)(pSelf + 0x50) = 0;
    *(s32*)(pSelf + 0x54) = 0;
    *(s32*)(pSelf + 0x58) = 0;
    *(s32*)(pSelf + 0x5C) = 0;
    *(s32*)(pSelf + 0x60) = 0;
    *(s32*)(pSelf + 0x64) = 0;
    *(s32*)(pSelf + 0x68) = 0;
    *(s32*)(pSelf + 0x6C) = 0;
    *(s32*)(pSelf + 0x70) = 0;
}

extern "C" void fn_8026CE48(void) {}

extern "C" void fn_8026CE4C(void* pObj) {
    if (*(s32*)((u8*)pObj + 0x38) == 0) {
        fn_8026AD3C(pObj);
    } else {
        fn_8026AA3C(pObj);
    }
}

extern "C" s32 fn_8026CE60(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv((void*)arg0);
    }
    return arg0;
}

extern "C" s32 fn_8026CF58(void) {
    return 1;
}

extern "C" void fn_8026CF60(void* pObj) {
    fn_8025FF4C(*(void**)((u8*)pObj + 0x44));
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

extern "C" f32 fn_8026CA6C(void* pObj) {
    f32 value = *(f32*)(*(u8**)((u8*)pObj + 0x4) + 0x18);

    if (value > lbl_804C3734) {
        value = lbl_804C3734;
    } else if (value < lbl_804C3724) {
        value = lbl_804C3724;
    }

    return lbl_804C37A0 * value + lbl_804C3788;
}

extern "C" f32 fn_8026CAA8(void* pObj) {
    f32 value = *(f32*)(*(u8**)((u8*)pObj + 0x4) + 0x18);

    if (value > lbl_804C3734) {
        value = lbl_804C3734;
    } else if (value < lbl_804C3724) {
        value = lbl_804C3724;
    }

    return lbl_804C3758 * (lbl_804C37A4 * (lbl_804C3734 - value) + lbl_804C3734);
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

    u8* pNew = (u8*)__nw__FUl(0x94);
    if (pNew != NULL) {
        fn_80254340(pNew);
    }
    *(u8**)(pSelf + 0x48) = pNew;

    return pSelf;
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
