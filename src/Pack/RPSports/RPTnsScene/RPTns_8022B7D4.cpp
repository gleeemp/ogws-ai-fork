#include <Pack/RPSports/RPTnsScene/RPTns_8022B7D4.h>
#include <Pack/types_pack.h>

#include <cstring>

// Extern Functions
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

Unk803C4358::Unk803C4358() {
    mUnk1C = 0;
    mpOwner = NULL;
}

Unk803C4358::~Unk803C4358() {}

Unk803C4308::~Unk803C4308() {}

// TODO(fork): R13 kept, the destructor of the pool this unit destroys first (RPTns_8022B438
// declares it) derives straight from RP_DEBUG_STUB_2, whose destructor is an out-of-line
// declaration, so retail's two null checks around it cannot be inlined from this unit.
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

extern "C" void fn_8022C110() {}

extern "C" void fn_8022C114() {}

extern "C" void fn_8022C118() {}

bool Unk8022C11C::IsArrived() const {
    bool arrived = false;
    if (mMode == 0 && mValue == mLimit) {
        arrived = true;
    }
    return arrived;
}

void Unk8022C11C::Update() {
    f32 val = mValue + mRate;
    mValue = val;
    switch (mMode) {
    case 0:
        if (val > mLimit) {
            mValue = mLimit;
        }
        break;
    case 1:
        if (val > mLimit) {
            mValue = val - mLimit;
        }
        break;
    }
}

void Unk8022C11C::Set(f32 value, f32 limit, f32 rate, s32 mode) {
    mValue = value;
    mLimit = limit;
    mRate = rate;
    mMode = mode;
}

Unk8022C11C::Unk8022C11C() {
    mValue = lbl_804C28E0;
    mLimit = lbl_804C28E0;
    mRate = lbl_804C28E4;
    mMode = 0;
}

extern "C" void fn_8022C1D0() {}

extern "C" void fn_8022C1D4() {}

extern "C" void fn_8022C1D8() {}

extern "C" void fn_8022C1DC(Unk803C4368* pObj) {
    pObj->mPos.x = lbl_804A6058[0];
    pObj->mPos.y = lbl_804A6058[1];
    pObj->mPos.z = lbl_804A6058[2];
    pObj->mRot.m[2][0] = lbl_804A4788[0];
    pObj->mRot.m[2][1] = lbl_804A4788[1];
    pObj->mRot.m[2][2] = lbl_804A4788[2];
    pObj->mRot.m[1][0] = lbl_804C28E8;
    pObj->mRot.m[1][2] = lbl_804C28EC;
    pObj->mRot.m[1][1] = lbl_804C28EC;
    pObj->mRot.m[0][2] = lbl_804C28E8;
    pObj->mRot.m[0][1] = lbl_804C28EC;
    pObj->mRot.m[0][0] = lbl_804C28EC;
    pObj->mUnk38 = lbl_804C28F0;
}

// TODO(fork): R13 kept, the constructor of the base class is still the C function
// fn_80228540 (seven other units call it by that name), so the vtable store stays written
// out; the members are typed.
extern "C" Unk803C4368* fn_8022C248(Unk803C4368* pObj) {
    fn_80228540(pObj);
    *(void**)pObj = lbl_803C4368;
    return pObj;
}

// TODO(fork): R13 kept, RPTns_802281FC defines Unk803C42A8's destructor out of line, so its
// subclass's body cannot inline the two null checks retail has around the base one.
extern "C" Unk803C4368* fn_8022C284(Unk803C4368* pObj, s32 flag) {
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

extern "C" void fn_8022C304(Unk803C4390* pObj, s32 arg) {
    fn_8021BE50(pObj->mpUnk04, arg, 1);
}

extern "C" void* fn_8022C310(Unk803C4390* pObj) {
    return std::memcpy(pObj, pObj->mpBuffer, 0x50);
}

extern "C" void* fn_8022C31C(Unk803C4390* pObj) {
    return std::memcpy(pObj->mpBuffer, pObj, 0x50);
}

extern "C" void fn_8022C32C(Unk803C4390* pObj) {
    pObj->unk0C();
    if (pObj->mpUnk04->mpUnk38->mUnk14 != 0) {
        pObj->mPos.x = -pObj->mPos.x;
    }
}

extern "C" void fn_8022C384(Unk803C4390* pObj) {
    f32* pf = lbl_804A6068;
    *(f32*)((u8*)pObj + 0x8) = pf[0];
    *(f32*)((u8*)pObj + 0xC) = pf[1];
    *(f32*)((u8*)pObj + 0x10) = pf[2];
    *(Unk804A47AC*)((u8*)pObj + 0x20) = lbl_804A47AC;
    *(f32*)((u8*)pObj + 0x20) = lbl_804C2900;
    *(f32*)((u8*)pObj + 0x40) = lbl_804C2900;
}

extern "C" void* fn_8022C400(Unk803C4390* pObj) {
    fn_80218F34(pObj);
    *(void**)pObj = lbl_803C4390;
    pObj->mpBuffer = new u8[0x140];
    return pObj;
}

// TODO(fork): R13 kept, as fn_8022C284: retail inlines the base destructor's null check and
// this unit cannot inline an Unk803C3950 destructor that RPTns_802178E0 defines out of line.
extern "C" Unk803C4390* fn_8022C448(Unk803C4390* pObj, s32 flag) {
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

extern "C" void fn_8022BED4(Unk803C4358* pObj) {
    RPSysKokeshiLocation location;
    location.SetDataSource(RFLDataSource_Middle);
    location.SetMiddleDB(pObj->mpOwner->mpMiddleDB);

    RPSysKokeshiGenInfo genInfo;
    genInfo.SetLocation(location);
    genInfo.SetGenType(RPSysKokeshiManager::GenType_Friend);
    genInfo.SetBodyType(0);
    genInfo.SetResolution(RFLResolution_64);
    genInfo.SetViewNo(RPSysKokeshiManager::IconView_CloseUp);

    pObj->mpKokeshi = new RPSysKokeshi(&genInfo);

    Unk801BE444* p1 = (Unk801BE444*)::operator new(0x44);
    if (p1 != NULL) {
        p1 = (Unk801BE444*)fn_801BE444(p1);
    }
    pObj->mpUnk08 = p1;

    Unk801BE444* p2 = (Unk801BE444*)::operator new(0x44);
    if (p2 != NULL) {
        p2 = (Unk801BE444*)fn_801BE444(p2);
    }
    pObj->mpUnk0C = p2;
}
