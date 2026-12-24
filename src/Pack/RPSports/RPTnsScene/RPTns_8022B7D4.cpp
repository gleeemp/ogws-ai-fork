#include <Pack/RPSports/RPTnsScene/RPTnsRandom.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118_inline.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022B7D4.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023A7D4.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/types_pack.h>
#include <cstring>
#include <math.h>

// Extern Functions
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, s32 flag);
extern "C" void fn_80218F34(void* pObj);
extern "C" void fn_8021BE50(void* pObj, s32 arg, s32 flag);
extern "C" u32 lbl_803C4390[];
f32 lbl_804A6058[4];
f32 lbl_804A6068[4];
extern "C" Unk804A47AC lbl_804A47AC;
extern "C" f32 lbl_804A4788[3];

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
    if (pObj->mpSound->mpUnk38->mUnk14 != 0) {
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
    fn_8021BE50(pObj->mpSound, arg, 1);
}

extern "C" void fn_8022C2E0() {
    lbl_804A6058[0] = 8.0f;
    lbl_804A6058[1] = 380.0f;
    lbl_804A6058[2] = 0.0f;
}

/**
 * @brief Destructor
 */
Unk803C4368::~Unk803C4368() {}

/**
 * @brief Constructor
 */
Unk803C4368::Unk803C4368() {}

void Unk803C4368::unk0C() {
    mPos.x = lbl_804A6058[0];
    mPos.y = lbl_804A6058[1];
    mPos.z = lbl_804A6058[2];
    mRot.m[2][0] = lbl_804A4788[0];
    mRot.m[2][1] = lbl_804A4788[1];
    mRot.m[2][2] = lbl_804A4788[2];
    mRot.m[1][0] = -1.0f;
    mRot.m[1][2] = 0.0f;
    mRot.m[1][1] = 0.0f;
    mRot.m[0][2] = -1.0f;
    mRot.m[0][1] = 0.0f;
    mRot.m[0][0] = 0.0f;
    mUnk38 = 30.0f;
}

void Unk803C4368::unk14() {}

void Unk803C4368::unk10() {}

void Unk803C4368::unk1C() {}

Unk8022C11C::Unk8022C11C() {
    mValue = 0.0f;
    mLimit = 0.0f;
    mRate = 1.0f;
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

extern "C" void fn_8022B7D4(Unk803C4358* pObj) DECOMP_DONT_INLINE;
extern "C" void fn_801BE348(void* pObj);
extern "C" void* fn_801BE444(void* pObj);
extern "C" char lbl_8038B5F8[];
extern "C" const char* lbl_804C2878;
extern "C" const char* lbl_804C287C;

extern "C" bool fn_8022870C(Unk803C42D0* pObj, const nw4r::math::VEC3* pVec,
                            f32 arg);

void Unk803C4668::unk38() {}

void Unk803C4668::unk34(Unk8023C1C8Target*, s32) {}

void Unk803C4668::unk14() {}

Unk803C4358::~Unk803C4358() {}

Unk803C4314::~Unk803C4314() {}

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

// TODO(fork): 99.7881% registers: the reloaded model-anm pointer of the last two statements
// takes r31 where retail keeps the variable's r30. The allocator's own log puts pAnm in r30 and
// gives r31 to the getter-load temporary that copy propagation forwards into those statements, so
// the last five instructions use the temporary's register. Twenty-nine spellings (block scopes,
// separate or rejoined locals, declaration order, const pointer, const handle, no numFrame local)
// either kept r31 or changed the float code instead.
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
    pAnm->Start(RPGrpModelAnm::Anm_Chr, 0, (f32)numFrame * RPTnsRandom::getF32());
}

extern "C" void fn_8022BC38(Unk803C4358* pObj) {
    nw4r::math::VEC3 vec = pObj->mpUnk0C->mVec08;
    vec.y += 9.0f;
    Unk803C4658* pView = lbl_804BF768->mpUnk14;
    Unk803C42D0* pA = pView->mpUnk1C;
    Unk803C42D0* pB = pView->mpUnk18;
    if ((fn_8022870C(pB, &vec, 9.0f) | fn_8022870C(pA, &vec, 9.0f)) != 0) {
        pObj->mUnk18 = 1;
    } else {
        pObj->mUnk18 = 0;
    }
    fn_801BE348(pObj->mpUnk0C);
    fn_8022B7D4(pObj);
    fn_801BE348(pObj->mpUnk08);
}

extern "C" RPTnsSndEntry* fn_8022C5C0(void* pObj);
extern "C" u32 fn_80216D84(RPTnsSndInfoArray* pObj);
extern "C" s32 fn_801BE1A8(nw4r::math::VEC3* pDst,
                           const nw4r::math::VEC3* pSrc);
extern "C" nw4r::math::MTX33* fn_801BDDE0(
    nw4r::math::MTX33* pOut, const nw4r::math::MTX33* pA,
    const nw4r::math::MTX34* pB);
extern "C" f32 lbl_804A4794[3];
extern "C" f32 lbl_804A477C[3];

// fabricated: converts an angle in radians to degrees
static inline f32 fn_ToDeg(f32 rad) {
    f32 deg = rad;
    deg *= 57.295776f;
    return deg;
}

extern "C" void fn_8022B7D4(Unk803C4358* pObj) {
    EGG::Matrix34f headMtx;
    nw4r::math::MTX33 basis;
    //! Working vectors: 0 = side cross, 1 = spare cross, 2 = target
    nw4r::math::VEC3 vecs[3];
    nw4r::math::MTX33 modelMtx;
    nw4r::math::MTX34 rotMtx;
    nw4r::math::VEC3 target;
    nw4r::math::VEC3 vec08;

    pObj->mpKokeshi->GetHeadJointMtx(&headMtx);

    Unk801BE444* pModel = pObj->mpUnk08;
    pModel->mVec08.x = headMtx.m[0][3];
    pModel->mVec08.y = headMtx.m[1][3];
    pModel->mVec08.z = headMtx.m[2][3];
    Unk801BE444* pOutModel = pObj->mpUnk08;
    basis.m[1][0] = headMtx.m[0][0];
    basis.m[1][1] = headMtx.m[1][0];
    basis.m[1][2] = headMtx.m[2][0];
    basis.m[2][0] = headMtx.m[0][1];
    basis.m[2][1] = headMtx.m[1][1];
    basis.m[2][2] = headMtx.m[2][1];
    basis.m[0][0] = headMtx.m[0][2];
    basis.m[0][1] = headMtx.m[1][2];
    basis.m[0][2] = headMtx.m[2][2];

    if ((pObj->mUnk1C & 1) != 0) {
        target.x = pObj->mUnk20.x;
        target.y = pObj->mUnk20.y;
        target.z = pObj->mUnk20.z;
    } else {
        RPTnsSndEntry* pEntry = fn_8022C5C0(lbl_804BF768->mpUnk1C);
        if (pEntry != NULL) {
            target.x = pEntry->mVec1F8.x;
            target.y = pEntry->mVec1F8.y;
            target.z = pEntry->mVec1F8.z;
        } else {
            u32 index = fn_80216D84(lbl_804BF768->mpInfoHolder->mpInfo);
            RPTnsSndObject* pSnd = lbl_804BF768->mppSndObject[index + 1];
            target.x = pSnd->mVecs[0].x;
            target.y = pSnd->mVecs[0].y;
            target.z = pSnd->mVecs[0].z;
        }
    }

    vecs[2].x = target.x - pModel->mVec08.x;
    vecs[2].y = target.y - pModel->mVec08.y;
    vecs[2].z = target.z - pModel->mVec08.z;
    if (fn_801BE1A8(&vecs[2], &vecs[2]) == 0) {
        vecs[2].x = lbl_804A4794[0];
        vecs[2].y = lbl_804A4794[1];
        vecs[2].z = lbl_804A4794[2];
    }

    PSVECCrossProduct((Vec*)&basis.m[1][0], (Vec*)&vecs[2], (Vec*)&vecs[0]);
    if (fn_801BE1A8(&vecs[0], &vecs[0]) == 0) {
        vecs[0].x = lbl_804A477C[0];
        vecs[0].y = lbl_804A477C[1];
        vecs[0].z = lbl_804A477C[2];
    }

    PSVECCrossProduct((Vec*)&vecs[2], (Vec*)&vecs[0], (Vec*)&vecs[1]);

    f32 dotA = vecs[2].x * basis.m[1][0] + vecs[2].y * basis.m[1][1] +
                vecs[2].z * basis.m[1][2];
    if (dotA > 1.0f) {
        dotA = 1.0f;
    } else if (dotA < -1.0f) {
        dotA = -1.0f;
    }

    vec08.x = vecs[2].x - basis.m[1][0] * dotA;
    vec08.y = vecs[2].y - basis.m[1][1] * dotA;
    vec08.z = vecs[2].z - basis.m[1][2] * dotA;
    if (fn_801BE1A8(&vec08, &vec08) == 0) {
        vec08.x = lbl_804A4794[0];
        vec08.y = lbl_804A4794[1];
        vec08.z = lbl_804A4794[2];
    }

    f32 dotB = vec08.x * basis.m[2][0] + vec08.y * basis.m[2][1] +
                vec08.z * basis.m[2][2];
    f32 dotC = vec08.x * basis.m[0][0] + vec08.y * basis.m[0][1] +
                vec08.z * basis.m[0][2];
    if (dotC > 1.0f) {
        dotC = 1.0f;
    } else if (dotC < -1.0f) {
        dotC = -1.0f;
    }

    f32 angleC = fn_ToDeg((f32)asin(dotC));
    if (dotB < 0.0f) {
        if (angleC >= 0.0f) {
            angleC += 90.0f;
        } else {
            angleC -= 90.0f;
        }
    }

    f32 angleA = fn_ToDeg((f32)asin(dotA));
    angleA = -angleA;
    if (angleA > 60.0f) {
        angleA = 60.0f;
    } else if (angleA < -60.0f) {
        angleA = -60.0f;
    }

    if (angleC > 90.0f) {
        angleC = 90.0f;
    } else if (angleC < -90.0f) {
        angleC = -90.0f;
    }

    f32 x = 0.1f * (angleA - pObj->mUnk10) + pObj->mUnk10;
    f32 y = 0.1f * (angleC - pObj->mUnk14) + pObj->mUnk14;
    pObj->mUnk10 = x;
    pObj->mUnk14 = y;

    MTX34RotXYZFIdx(&rotMtx, 0.7111111f * x, 0.7111111f * y, 0.0f);
    fn_801BDDE0(&modelMtx, &basis, &rotMtx);

    pOutModel->mMtx14.m[0][0] = modelMtx.m[1][0];
    pOutModel->mMtx14.m[0][1] = modelMtx.m[1][1];
    pOutModel->mMtx14.m[0][2] = modelMtx.m[1][2];
    pOutModel->mMtx14.m[1][0] = modelMtx.m[2][0];
    pOutModel->mMtx14.m[1][1] = modelMtx.m[2][1];
    pOutModel->mMtx14.m[1][2] = modelMtx.m[2][2];
    pOutModel->mMtx14.m[2][0] = modelMtx.m[0][0];
    pOutModel->mMtx14.m[2][1] = modelMtx.m[0][1];
    pOutModel->mMtx14.m[2][2] = modelMtx.m[0][2];
}
