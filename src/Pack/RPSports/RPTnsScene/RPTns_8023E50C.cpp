#include <Pack/types_pack.h>
#include <revolution/MTX.h>
#include <nw4r/math/math_types.h>

// Extern Functions
extern "C" void fn_8023E094(void* pObj);
extern "C" void fn_8023E0F0(void* pObj);
extern "C" void fn_80228540(void* pObj);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, s32 flag);
extern "C" void* fn_8022C5C0(void* pObj);
extern "C" int fn_801BE1A8(void* pDst, void* pSrc);
extern "C" void fn_802281FC(void* pObj, void* p1, void* p2, void* p3, void* p4);

// Extern Data
struct Unk804A47AC {
    f32 a[3];
    f32 b[3];
    f32 c[3];
};
extern "C" Unk804A47AC lbl_804A47AC;

extern "C" void* lbl_803C4AC0[];
extern "C" f32 lbl_804A6100[3];
extern "C" f32 lbl_804A610C[3];
extern "C" f32 lbl_804A4770[3];
extern "C" f32 lbl_804C2C80;
extern "C" f32 lbl_804C2CAC;
extern "C" f32 lbl_804C2CD0;
extern "C" const f32 lbl_804C2D14;
extern "C" u8* lbl_804BF768;
extern "C" f32 lbl_804A4788[3];
extern "C" f32 lbl_804A477C[3];
extern "C" const f32 lbl_804C2CFC;

extern "C" void fn_8023EC68(void) {}

extern "C" void fn_8023E834(void) {}

extern "C" void fn_8023E924(u8* pObj) {
    fn_8023E0F0(pObj - 0x44);
}

extern "C" void fn_8023E92C(u8* pObj) {
    fn_8023E094(pObj - 0x44);
}

extern "C" void fn_8023EF1C(u8* pObj, u32 value) {
    *(u32*)(pObj + 0xA0) = value;
}

extern "C" void* fn_8023E838(u8* pObj, s32 flag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void* fn_8023E890(u8* pObj, s32 flag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void fn_8023EC6C(u8* pObj) {
    *(u32*)(pObj + 0x60) = 0;
}

extern "C" void fn_8023EC78(u8* pObj) {
    if (*(u32*)(pObj + 0x60) == 0) {
        *(u32*)(pObj + 0x60) = (u32)fn_8022C5C0(*(void**)(lbl_804BF768 + 0x1C));
    }

    u8* p4 = *(u8**)(pObj + 0x4);
    f32* pVec = (f32*)(*(u8**)(p4 + 0x30) + 0x8);
    *(f32*)(pObj + 0x8) = pVec[0];
    *(f32*)(pObj + 0xC) = pVec[1];
    *(f32*)(pObj + 0x10) = pVec[2];

    *(Unk804A47AC*)(pObj + 0x14) = *(Unk804A47AC*)(*(u8**)(p4 + 0x30) + 0x14);
    *(f32*)(pObj + 0x38) = *(f32*)(*(u8**)(p4 + 0x30) + 0x38);

    *(f32*)(pObj + 0xA0) = *(f32*)(pObj + 0x9C) = *(f32*)(pObj + 0x98) = lbl_804C2CFC;

    *(f32*)(pObj + 0x70) = lbl_804A4788[0];
    *(f32*)(pObj + 0x74) = lbl_804A4788[1];
    *(f32*)(pObj + 0x78) = lbl_804A4788[2];

    PSVECCrossProduct((Vec*)(pObj + 0x70), (Vec*)(pObj + 0x2C), (Vec*)(pObj + 0x64));
    if (fn_801BE1A8(pObj + 0x64, pObj + 0x64) == 0) {
        *(f32*)(pObj + 0x64) = lbl_804A477C[0];
        *(f32*)(pObj + 0x68) = lbl_804A477C[1];
        *(f32*)(pObj + 0x6C) = lbl_804A477C[2];
    }
    PSVECCrossProduct((Vec*)(pObj + 0x64), (Vec*)(pObj + 0x70), (Vec*)(pObj + 0x7C));

    fn_802281FC(pObj, (void*)(pObj + 0x2C), (void*)(pObj + 0x64), (void*)(pObj + 0x88), (void*)(pObj + 0x8C));

    *(f32*)(pObj + 0x90) = *(f32*)(pObj + 0x88);
    *(f32*)(pObj + 0x94) = *(f32*)(pObj + 0x8C);
}

extern "C" void fn_8023EDE0(u8* pObj) {
    *(f32*)(pObj + 0x8) = lbl_804A4770[0];
    *(f32*)(pObj + 0xC) = lbl_804A4770[1];
    *(f32*)(pObj + 0x10) = lbl_804A4770[2];

    *(Unk804A47AC*)(pObj + 0x64) = *(Unk804A47AC*)(pObj + 0x14) = lbl_804A47AC;

    *(f32*)(pObj + 0x38) = lbl_804C2D14;
    *(u32*)(pObj + 0x60) = 0;
}

extern "C" void* fn_8023EE84(u8* pObj) {
    fn_80228540(pObj);
    *(void**)pObj = lbl_803C4AC0;
    return pObj;
}

extern "C" void* fn_8023EEC0(u8* pObj, s32 flag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void fn_8023E8EC(void) {
    lbl_804A6100[0] = lbl_804C2CAC;
    lbl_804A6100[1] = lbl_804C2CAC;
    lbl_804A6100[2] = lbl_804C2CD0;
    lbl_804A610C[0] = lbl_804C2C80;
    lbl_804A610C[1] = lbl_804C2C80;
    lbl_804A610C[2] = lbl_804C2CAC;
}

extern "C" void fn_801BD990(nw4r::math::VEC3* pOut, f32* pA, f32* pB);
extern "C" void fn_801BDDE0(f32* pOut, f32* pA, nw4r::math::MTX34* pB);
extern "C" f32 lbl_804C2CE0;
extern "C" f32 lbl_804C2CE4;
extern "C" f32 lbl_804C2CE8;

/**
 * @brief Object with two vectors, a matrix and an axis
 */
struct Unk8023E738 {
    f32 mPos[3];  // at 0x0
    f32 mDir[3];  // at 0xC
    f32 mMtx[9];  // at 0x18
    f32 mAxis[3]; // at 0x3C
};

// TODO(fork): 72.9% scheduling: the 0x10 store is kept twice and the scale constant lands in f3; retail
// keeps the scale in f9 and stores 0x10 once, after 0x44.
extern "C" void fn_8023E738(Unk8023E738* pObj) {
    f32 scale = lbl_804C2CE0;
    pObj->mDir[0] *= scale;
    pObj->mDir[1] *= scale;
    pObj->mDir[2] *= scale;
    pObj->mAxis[0] *= scale;
    pObj->mAxis[1] *= scale;
    pObj->mAxis[2] *= scale;
    pObj->mDir[1] += lbl_804C2CE4;
    pObj->mPos[0] += pObj->mDir[0];
    pObj->mPos[1] += pObj->mDir[1];
    pObj->mPos[2] += pObj->mDir[2];

    f32 mag = PSVECMag((Vec*)pObj->mAxis);
    if (mag > lbl_804C2CAC) {
        nw4r::math::VEC3 axis;
        nw4r::math::MTX34 mtx;
        fn_801BD990(&axis, pObj->mMtx, pObj->mAxis);
        MTX34RotAxisFIdx(&mtx, &axis, lbl_804C2CE8 * mag);
        fn_801BDDE0(pObj->mMtx, pObj->mMtx, &mtx);
    }
}
