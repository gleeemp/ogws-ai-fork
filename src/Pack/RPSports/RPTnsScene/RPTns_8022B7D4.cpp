#include <Pack/RPSports/RPTnsScene/RPTns_8022B7D4.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023A7D4.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/types_pack.h>

#include <cstring>

// Extern Functions
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, s32 flag);
extern "C" void fn_80228540(void* pObj);
extern "C" void fn_80218F34(void* pObj);
extern "C" void fn_8021BE50(void* pObj, s32 arg, s32 flag);
extern "C" void fn_8022B7D4(Unk803C4358* pObj) DECOMP_DONT_INLINE;
extern "C" void fn_801BE348(void* pObj);
extern "C" void* fn_801BE444(void* pObj);

// Extern Data
extern "C" u32 lbl_803C4358[];
extern "C" u32 lbl_803C4368[];
extern "C" u32 lbl_803C4390[];
f32 lbl_804A6058[4];
f32 lbl_804A6068[4];
extern "C" Unk804A47AC lbl_804A47AC;
extern "C" f32 lbl_804A4788[3];
extern "C" const f32 lbl_804C28E0;
extern "C" const f32 lbl_804C28E4;
extern "C" const f32 lbl_804C28F8;
extern "C" char lbl_8038B5F8[];
extern "C" const char* lbl_804C2878;
extern "C" const char* lbl_804C287C;
extern "C" u32 lbl_804BF678;
extern "C" u32 lbl_804BF67C;

extern "C" bool fn_8022870C(Unk803C42D0* pObj, const nw4r::math::VEC3* pVec,
                            f32 arg);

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

extern "C" void* fn_8022C400(Unk803C4390* pObj) {
    fn_80218F34(pObj);
    *(void**)pObj = lbl_803C4390;
    pObj->mpBuffer = new u8[0x140];
    return pObj;
}

extern "C" void fn_8022C384(Unk803C4390* pObj) {
    pObj->mPos.x = lbl_804A6068[0];
    pObj->mPos.y = lbl_804A6068[1];
    pObj->mPos.z = lbl_804A6068[2];
    pObj->mRows[0] = lbl_804A47AC.rows[0];
    pObj->mRows[1] = lbl_804A47AC.rows[1];
    pObj->mRows[2] = lbl_804A47AC.rows[2];
    pObj->mRows[0].values[0] = -1.0f;
    pObj->mRows[2].values[2] = -1.0f;
}

extern "C" void fn_8022C32C(Unk803C4390* pObj) {
    pObj->unk0C();
    if (pObj->mpUnk04->mpUnk38->mUnk14 != 0) {
        pObj->mPos.x = -pObj->mPos.x;
    }
}

extern "C" void* fn_8022C31C(Unk803C4390* pObj) {
    return std::memcpy(pObj->mpBuffer, pObj, 0x50);
}

extern "C" void* fn_8022C310(Unk803C4390* pObj) {
    return std::memcpy(pObj, pObj->mpBuffer, 0x50);
}

extern "C" void fn_8022C304(Unk803C4390* pObj, s32 arg) {
    fn_8021BE50(pObj->mpUnk04, arg, 1);
}

extern "C" void fn_8022C2E0() {
    lbl_804A6058[0] = 8.0f;
    lbl_804A6058[1] = lbl_804C28F8;
    lbl_804A6058[2] = 0.0f;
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

// TODO(fork): R13 kept, the constructor of the base class is still the C function
// fn_80228540 (seven other units call it by that name), so the vtable store stays written
// out; the members are typed.
extern "C" Unk803C4368* fn_8022C248(Unk803C4368* pObj) {
    fn_80228540(pObj);
    *(void**)pObj = lbl_803C4368;
    return pObj;
}

extern "C" void fn_8022C1DC(Unk803C4368* pObj) {
    pObj->mPos.x = lbl_804A6058[0];
    pObj->mPos.y = lbl_804A6058[1];
    pObj->mPos.z = lbl_804A6058[2];
    pObj->mRot.m[2][0] = lbl_804A4788[0];
    pObj->mRot.m[2][1] = lbl_804A4788[1];
    pObj->mRot.m[2][2] = lbl_804A4788[2];
    pObj->mRot.m[1][0] = -1.0f;
    pObj->mRot.m[1][2] = 0.0f;
    pObj->mRot.m[1][1] = 0.0f;
    pObj->mRot.m[0][2] = -1.0f;
    pObj->mRot.m[0][1] = 0.0f;
    pObj->mRot.m[0][0] = 0.0f;
    pObj->mUnk38 = 30.0f;
}

extern "C" void fn_8022C1D8() {}

extern "C" void fn_8022C1D4() {}

extern "C" void fn_8022C1D0() {}

Unk8022C11C::Unk8022C11C() {
    mValue = lbl_804C28E0;
    mLimit = lbl_804C28E0;
    mRate = lbl_804C28E4;
    mMode = 0;
}

void Unk8022C11C::Set(f32 value, f32 limit, f32 rate, s32 mode) {
    mValue = value;
    mLimit = limit;
    mRate = rate;
    mMode = mode;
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

bool Unk8022C11C::IsArrived() const {
    bool arrived = false;
    if (mMode == 0 && mValue == mLimit) {
        arrived = true;
    }
    return arrived;
}

extern "C" void fn_8022C118() {}

extern "C" void fn_8022C114() {}

extern "C" void fn_8022C110() {}

Unk803C4358::~Unk803C4358() {}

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

Unk803C4308::~Unk803C4308() {}

Unk803C4358::Unk803C4358() {
    mUnk1C = 0;
    mpOwner = NULL;
}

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

// TODO(fork): 99.7881% registers: the reloaded model-anm pointer takes r31
// where retail uses r30.
extern "C" void fn_8022BCFC(Unk803C4358* pObj) {
    pObj->mpKokeshi->LoadResource();
    pObj->mpUnk08->mpModel = pObj->mpKokeshi->GetNigaoeModel();
    pObj->mpUnk0C->mpModel = pObj->mpKokeshi->GetBodyModel();
    pObj->mpKokeshi->ApplyLightTexture(0);

    const char* names[2] = {lbl_804C2878, lbl_804C287C};

    RPGrpModelResManager* pModelResMgr = RPGrpModelResManager::GetCurrent();
    void* pFile = RPUtlGameResourceMgr::instance()->getFile(
        (const char*)(lbl_8038B5F8 + 0x1A), 0);
    RPGrpHandle handle = pModelResMgr->CreateData(
        RPGrpModelResManager::Type_ResFile, pFile, 0);

    RPGrpModelAnm* pAnm = pObj->mpUnk0C->mpModel->GetModelAnm();
    pAnm->CreateBuffer(RPGrpModelAnm::Anm_Chr, 2);
    const char** pName = &names[1];
    for (s32 i = 1; i >= 0; i--, pName--) {
        pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Chr, i, handle, *pName);
    }

    pAnm = pObj->mpUnk0C->mpModel->GetModelAnm();
    s32 numFrame = pAnm->GetNumFrame(RPGrpModelAnm::Anm_Chr, 0);
    lbl_804BF678 = lbl_804BF678 * 0x41C64E6D + 0x3039;
    if (lbl_804BF67C & 1) {
        lbl_804BF67C ^= 0x11020;
    }
    lbl_804BF67C >>= 1;
    u32 bits = lbl_804BF678 ^ lbl_804BF67C;
    s32 v = (s32)(bits >> 1) & 0x7FFF;
    f32 t = (f32)v / 32767.0f;
    pAnm->Start(RPGrpModelAnm::Anm_Chr, 0, (f32)numFrame * t);
}

// TODO(fork): 99.4490% registers: the second view pointer loads in r3 before
// the first one where retail loads it last through r5.
extern "C" void fn_8022BC38(Unk803C4358* pObj) {
    nw4r::math::VEC3 vec = pObj->mpUnk0C->mVec08;
    vec.y += 9.0f;
    Unk803C4658* pView = lbl_804BF768->mpUnk14;
    Unk803C42D0* pA = pView->mpUnk1C;
    Unk803C42D0* pB = pView->mpUnk18;
    s32 r1 = fn_8022870C(pA, &vec, 9.0f);
    s32 r2 = fn_8022870C(pB, &vec, 9.0f);
    if ((r2 | r1) != 0) {
        pObj->mUnk18 = 1;
    } else {
        pObj->mUnk18 = 0;
    }
    fn_801BE348(pObj->mpUnk0C);
    fn_8022B7D4(pObj);
    fn_801BE348(pObj->mpUnk08);
}

// Not reached before the batch's hard stop: signature stubs only.
extern "C" void fn_8022B7D4(Unk803C4358* pObj) { (void)pObj; }
