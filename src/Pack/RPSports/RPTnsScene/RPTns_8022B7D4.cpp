#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/types_pack.h>

#include <cstring>

// Extern Functions
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __ct__15RP_DEBUG_STUB_2Fv(void* pObj);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, s32 flag);
extern "C" void fn_80228540(void* pObj);
extern "C" void fn_80218F34(void* pObj);
extern "C" void fn_8021BE50(void* pObj, s32 arg, s32 flag);
extern "C" void fn_8022B7D4(void* pObj);
extern "C" void fn_801BE348(void* pObj);
extern "C" void* fn_801BE444(void* pObj);

// Extern Data
extern "C" u32 lbl_803C4358[];
extern "C" u32 lbl_803C4368[];
extern "C" u32 lbl_803C4390[];
extern "C" f32 lbl_804A6058[3];
extern "C" f32 lbl_804A6068[3];
struct Unk804A47AC { u32 w[9]; };
extern "C" Unk804A47AC lbl_804A47AC;
extern "C" f32 lbl_804A4788[3];
extern "C" const f32 lbl_804C28E0;
extern "C" const f32 lbl_804C28E4;
extern "C" const f32 lbl_804C28E8;
extern "C" const f32 lbl_804C28EC;
extern "C" const f32 lbl_804C28F0;
extern "C" const f32 lbl_804C28F4;
extern "C" const f32 lbl_804C28F8;
extern "C" const f32 lbl_804C2900;

extern "C" void* fn_8022BFBC(u8* pObj) {
    __ct__15RP_DEBUG_STUB_2Fv(pObj);
    *(u32*)(pObj + 0x1C) = 0;
    *(u32*)(pObj + 0x0) = (u32)lbl_803C4358;
    *(u32*)(pObj + 0x2C) = 0;
    return pObj;
}

extern "C" void* fn_8022C004(u8* pObj, s32 flag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void* fn_8022C05C(u8* pObj, s32 flag) {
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

extern "C" void* fn_8022C0B8(u8* pObj, s32 flag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void fn_8022C110() {}

extern "C" void fn_8022C114() {}

extern "C" void fn_8022C118() {}

extern "C" s32 fn_8022C11C(u8* pObj) {
    s32 result = 0;
    if (*(s32*)(pObj + 0xC) == 0 && *(f32*)(pObj + 0x0) == *(f32*)(pObj + 0x4)) {
        result = 1;
    }
    return result;
}

extern "C" void fn_8022C148(u8* pObj) {
    f32 val = *(f32*)(pObj + 0x0) + *(f32*)(pObj + 0x8);
    *(f32*)(pObj + 0x0) = val;
    switch (*(s32*)(pObj + 0xC)) {
    case 0:
        if (val > *(f32*)(pObj + 0x4)) {
            *(f32*)(pObj + 0x0) = *(f32*)(pObj + 0x4);
        }
        break;
    case 1:
        if (val > *(f32*)(pObj + 0x4)) {
            *(f32*)(pObj + 0x0) = val - *(f32*)(pObj + 0x4);
        }
        break;
    }
}

extern "C" void fn_8022C19C(u8* pObj, f32 a, f32 b, f32 c, s32 d) {
    *(f32*)(pObj + 0x0) = a;
    *(f32*)(pObj + 0x4) = b;
    *(f32*)(pObj + 0x8) = c;
    *(s32*)(pObj + 0xC) = d;
}

extern "C" void fn_8022C1B0(u8* pObj) {
    *(f32*)(pObj + 0x0) = lbl_804C28E0;
    *(f32*)(pObj + 0x4) = lbl_804C28E0;
    *(f32*)(pObj + 0x8) = lbl_804C28E4;
    *(s32*)(pObj + 0xC) = 0;
}

extern "C" void fn_8022C1D0() {}

extern "C" void fn_8022C1D4() {}

extern "C" void fn_8022C1D8() {}

extern "C" void fn_8022C1DC(u8* pObj) {
    *(f32*)(pObj + 0x8) = lbl_804A6058[0];
    *(f32*)(pObj + 0xC) = lbl_804A6058[1];
    *(f32*)(pObj + 0x10) = lbl_804A6058[2];
    *(f32*)(pObj + 0x2C) = lbl_804A4788[0];
    *(f32*)(pObj + 0x30) = lbl_804A4788[1];
    *(f32*)(pObj + 0x34) = lbl_804A4788[2];
    *(f32*)(pObj + 0x20) = lbl_804C28E8;
    *(f32*)(pObj + 0x28) = lbl_804C28EC;
    *(f32*)(pObj + 0x24) = lbl_804C28EC;
    *(f32*)(pObj + 0x1C) = lbl_804C28E8;
    *(f32*)(pObj + 0x18) = lbl_804C28EC;
    *(f32*)(pObj + 0x14) = lbl_804C28EC;
    *(f32*)(pObj + 0x38) = lbl_804C28F0;
}

extern "C" void* fn_8022C248(u8* pObj) {
    fn_80228540(pObj);
    *(u32*)(pObj + 0x0) = (u32)lbl_803C4368;
    return pObj;
}

extern "C" void* fn_8022C284(u8* pObj, s32 flag) {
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

extern "C" void fn_8022C2E0() {
    lbl_804A6058[0] = lbl_804C28F4;
    lbl_804A6058[1] = lbl_804C28F8;
    lbl_804A6058[2] = lbl_804C28EC;
}

extern "C" void fn_8022C304(u8* pObj, s32 arg) {
    fn_8021BE50(*(void**)(pObj + 0x4), arg, 1);
}

extern "C" void* fn_8022C310(u8* pObj) {
    return std::memcpy(pObj, *(void**)(pObj + 0x4C), 0x50);
}

extern "C" void* fn_8022C31C(u8* pObj) {
    return std::memcpy(*(void**)(pObj + 0x4C), pObj, 0x50);
}

class Unk8022C32C {
public:
    virtual void v08();
    virtual void v0C();
};

extern "C" void fn_8022C32C(u8* pObj) {
    ((Unk8022C32C*)pObj)->v0C();
    if (*(s32*)(*(u8**)(*(u8**)(pObj + 0x4) + 0x38) + 0x14) != 0) {
        *(f32*)(pObj + 0x8) = -*(f32*)(pObj + 0x8);
    }
}

extern "C" void fn_8022C384(u8* pObj) {
    f32* pf = lbl_804A6068;
    *(f32*)(pObj + 0x8) = pf[0];
    *(f32*)(pObj + 0xC) = pf[1];
    *(f32*)(pObj + 0x10) = pf[2];
    *(Unk804A47AC*)(pObj + 0x20) = lbl_804A47AC;
    *(f32*)(pObj + 0x20) = lbl_804C2900;
    *(f32*)(pObj + 0x40) = lbl_804C2900;
}

extern "C" void* fn_8022C400(u8* pObj) {
    fn_80218F34(pObj);
    *(u32*)(pObj + 0x0) = (u32)lbl_803C4390;
    *(u32*)(pObj + 0x4C) = (u32)::operator new[](0x140);
    return pObj;
}

extern "C" void* fn_8022C448(u8* pObj, s32 flag) {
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

struct Vec3B {
    f32 x, y, z;
};

extern "C" s32 fn_8022870C(void* pObj, Vec3B* pVec, f32 arg);
extern "C" void fn_801BE348(void* pObj);
extern "C" void* lbl_804BF768;
extern "C" f32 lbl_804C28D8;

struct Vec3Arr {
    f32 v[3];
};

extern "C" void fn_8022BC38(u8* pObj) {
    f32 f = lbl_804C28D8;
    Vec3Arr vec;
    u8* pAnm = *(u8**)(pObj + 0xC);
    vec = *(Vec3Arr*)(pAnm + 0x8);
    vec.v[1] += f;
    u8* pMgr = *(u8**)((u8*)lbl_804BF768 + 0x14);
    void* pA = *(void**)(pMgr + 0x1C);
    void* pB = *(void**)(pMgr + 0x18);
    s32 r1 = fn_8022870C(pA, (Vec3B*)&vec, lbl_804C28D8);
    s32 r2 = fn_8022870C(pB, (Vec3B*)&vec, lbl_804C28D8);
    if ((r2 | r1) != 0) {
        *(u32*)(pObj + 0x18) = 1;
    } else {
        *(u32*)(pObj + 0x18) = 0;
    }
    fn_801BE348(*(void**)(pObj + 0xC));
    fn_8022B7D4(pObj);
    fn_801BE348(*(void**)(pObj + 0x8));
}

// Not reached before the batch's hard stop: signature stubs only.
extern "C" void fn_8022B7D4(void* pObj) { (void)pObj; }

extern "C" void fn_8022BCFC(u8* pObj) { (void)pObj; }

extern "C" void fn_8022BED4(u8* pObj) {
    RPSysKokeshiLocation location;
    location.SetDataSource(RFLDataSource_Middle);
    location.SetMiddleDB(*(RPSysMiddleDB**)(*(u8**)(pObj + 0x2C) + 0xC));

    RPSysKokeshiGenInfo genInfo;
    genInfo.SetLocation(location);
    genInfo.SetGenType(RPSysKokeshiManager::GenType_Friend);
    genInfo.SetBodyType(0);
    genInfo.SetResolution(RFLResolution_64);
    genInfo.SetViewNo(RPSysKokeshiManager::IconView_CloseUp);

    *(RPSysKokeshi**)(pObj + 4) = new RPSysKokeshi(&genInfo);

    void* p1 = ::operator new(0x44);
    if (p1 != NULL) {
        p1 = fn_801BE444(p1);
    }
    *(void**)(pObj + 8) = p1;

    void* p2 = ::operator new(0x44);
    if (p2 != NULL) {
        p2 = fn_801BE444(p2);
    }
    *(void**)(pObj + 0xC) = p2;
}
