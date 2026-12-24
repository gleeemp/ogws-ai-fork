#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpDrawPathDOF.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024AB30.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <math.h>
#include <nw4r/math.h>
#include <revolution/MTX/vec.h>

// Extern Functions
extern "C" void fn_8024AB30(Unk8024AB30* pObj);
extern "C" void* fn_8022C5C0(void* pObj);
extern "C" u32 fn_80216D84(void* pObj);
extern "C" void fn_802233D8(void* pObj, s32 arg1, f32* pVec, void* pVec2);
extern "C" void fn_802281FC(void* pObj, void* p1, void* p2, void* p3, void* p4);
extern "C" int fn_801BE1A8(f32* pDst, const f32* pSrc);
extern "C" void fn_801BDDE0(f32* pOut, f32* pBasis, nw4r::math::MTX34* pMtx);
extern "C" void PSVECCrossProduct(const Vec* pA, const Vec* pB, Vec* pDst);

extern "C" void fn_8024AD18(Unk8024AB30* pObj);

// Extern Data
extern Unk80244BF768* lbl_804BF768;
extern const f32 lbl_804C3120;
extern u32 lbl_804A47AC[];
extern s32 sTVMode__Q23EGG6Screen;
extern f32 lbl_804A4770[];
extern "C" nw4r::math::VEC3 lbl_804A477C;
extern "C" nw4r::math::VEC3 lbl_804A4788;
extern "C" nw4r::math::VEC3 lbl_804A4794;

/**
 * @brief Destructor
 */
Unk8024AB30::~Unk8024AB30() {}

/**
 * @brief Constructor
 */
Unk8024AB30::Unk8024AB30() {}

/**
 * @brief Resets the object to its initial vectors and values
 */
void Unk8024AB30::unk0C() {
    mPos.x = lbl_804A4770[0];
    mPos.y = lbl_804A4770[1];
    mPos.z = lbl_804A4770[2];

    *(U12*)&mRot.m[0] = *(U12*)&lbl_804A47AC[0];
    *(U12*)&mRot.m[1] = *(U12*)&lbl_804A47AC[3];
    *(U12*)&mRot.m[2] = *(U12*)&lbl_804A47AC[6];

    *(U12*)&block68.m[0] = *(U12*)&mRot.m[0];
    *(U12*)&block68.m[1] = *(U12*)&mRot.m[1];
    *(U12*)&block68.m[2] = *(U12*)&mRot.m[2];

    mUnk38 = 45.0f;

    field_0x9C = 1;

    field_0x60 = lbl_804C3120;
    field_0x64 = lbl_804C3120;

    vecA0.x = lbl_804A4770[0];
    vecA0.y = lbl_804A4770[1];
    vecA0.z = lbl_804A4770[2];
    vecAC.x = lbl_804A4770[0];
    vecAC.y = lbl_804A4770[1];
    vecAC.z = lbl_804A4770[2];

    field_0xB8 = 10.0f;
    mUnk3C = 0.3f;

    field_0x94 = lbl_804C3120;
    field_0x98 = lbl_804C3120;
}

/**
 * @brief Resets the object and clears its two angles
 */
void Unk8024AB30::unk14() {
    fn_8024AD18(this);

    field_0x94 = 0.0f;
    field_0x98 = 0.0f;
}

/**
 * @brief Rebuilds the object's orientation from the current target position
 *
 * @param pObj Object
 */
extern "C" void fn_8024AD18(Unk8024AB30* p) {
    Vec pos;

    fn_8024AB30(p);

    void* pTarget = fn_8022C5C0(lbl_804BF768->mpUnk1C);
    if (pTarget == NULL) {
        s32 index = fn_80216D84(lbl_804BF768->mpMgr->mpUnk1A0);
        Unk80244D94Player* pPlayer = lbl_804BF768->mppPlayer[index + 1];

        pos.x = pPlayer->mUnk74.x;
        pos.y = pPlayer->mUnk74.y;
        pos.z = pPlayer->mUnk74.z;
    } else {
        fn_802233D8(pTarget, (s32)lbl_804C3120, (f32*)&pos, NULL);
    }

    p->mRot.m[2][0] = p->mPos.x - pos.x;
    p->mRot.m[2][1] = p->mPos.y - pos.y;
    p->mRot.m[2][2] = p->mPos.z - pos.z;

    if (fn_801BE1A8(&p->mRot.m[2][0], &p->mRot.m[2][0]) == 0) {
        *(nw4r::math::VEC3*)&p->mRot.m[2] = *(nw4r::math::VEC3*)&lbl_804A4794;
    }

    *(nw4r::math::VEC3*)&p->mRot.m[1] = *(nw4r::math::VEC3*)&lbl_804A4788;

    PSVECCrossProduct((Vec*)&p->mRot.m[1], (Vec*)&p->mRot.m[2],
                      (Vec*)&p->mRot.m[0]);
    if (fn_801BE1A8(&p->mRot.m[0][0], &p->mRot.m[0][0]) == 0) {
        *(nw4r::math::VEC3*)&p->mRot.m[0] = *(nw4r::math::VEC3*)&lbl_804A477C;
    }
    PSVECCrossProduct((Vec*)&p->mRot.m[2], (Vec*)&p->mRot.m[0],
                      (Vec*)&p->mRot.m[1]);

    fn_802281FC(p, &p->mRot.m[2], &p->block68.m[0][0], &p->field_0x8C,
                &p->field_0x90);
}

// TODO(fork): 96.31% registers: the math is instruction-identical; the temporaries
// around the sin/cos results are allocated to different FPRs.
/**
 * @brief Builds the object's rotation basis from its two angles
 *
 * @param pObj Object
 */
extern "C" void fn_8024AB30(Unk8024AB30* pObj) {
    f32 basis[3];

    f32 cosB = nw4r::math::CosFIdx(0.7111111f * pObj->GetField64());
    f32 sinA = nw4r::math::SinFIdx(0.7111111f * pObj->GetField60());
    basis[0] = 118.0f * (cosB * sinA);

    f32 sinB = nw4r::math::SinFIdx(0.7111111f * pObj->GetField64());
    basis[1] = 130.0f * sinB + 17.0f;

    f32 cosA = nw4r::math::CosFIdx(0.7111111f * pObj->GetField60());
    basis[2] = 200.0f * (cosB * cosA);

    if (pObj->field_0x64 >= 23.0f) {
        f32 d = 0.025f * (pObj->field_0x64 - 23.0f);
        basis[0] *= 1.0f + d * d;
    }
    if (pObj->field_0x64 >= lbl_804C3120) {
        f32 s = 0.017f * pObj->field_0x64;
        basis[2] *= 1.0f + s * s;
    }

    pObj->block68.m[2][0] = basis[0];
    pObj->block68.m[2][1] = basis[1];
    pObj->block68.m[2][2] = basis[2];
    if (fn_801BE1A8(&pObj->block68.m[2][0], &pObj->block68.m[2][0]) == 0) {
        *(nw4r::math::VEC3*)&pObj->block68.m[2] =
            *(nw4r::math::VEC3*)&lbl_804A4794;
    }

    *(nw4r::math::VEC3*)&pObj->block68.m[1] = *(nw4r::math::VEC3*)&lbl_804A4788;
    PSVECCrossProduct((Vec*)&pObj->block68.m[1], (Vec*)&pObj->block68.m[2],
                      (Vec*)&pObj->block68.m[0]);
    if (fn_801BE1A8(&pObj->block68.m[0][0], &pObj->block68.m[0][0]) == 0) {
        *(nw4r::math::VEC3*)&pObj->block68.m[0] =
            *(nw4r::math::VEC3*)&lbl_804A477C;
    }
    PSVECCrossProduct((Vec*)&pObj->block68.m[0], (Vec*)&pObj->block68.m[1],
                      (Vec*)&pObj->block68.m[2]);

    pObj->mPos.x = basis[0];
    pObj->mPos.y = basis[1];
    pObj->mPos.z = basis[2];
}

/**
 * @brief Updates the camera orientation and draw path parameters
 */
void Unk8024AB30::unk1C() {
    fn_8024AB30(this);

    void* pTarget = fn_8022C5C0(lbl_804BF768->mpUnk1C);
    Vec target;
    if (pTarget == NULL) {
        s32 idx = fn_80216D84(lbl_804BF768->mpMgr->mpUnk1A0);
        target = *(Vec*)&lbl_804BF768->mppPlayer[idx + 1]->mUnk74;
        field_0x98 = 0.0f;
    } else if (*(s32*)((u8*)lbl_804BF768->mpMgr->mpUnk1A0 + 0x4) == 2) {
        if (*(f32*)((u8*)pTarget + 0x1C0) > 0.0f) {
            if (field_0x98 <= 0.0f) {
                field_0x94 = 0.0f;
            }
            s32 idx = *(s32*)((u8*)lbl_804BF768->mpMgr->mpUnk1A0 + 0x28);
            target = *(Vec*)&lbl_804BF768->mppPlayer[idx + 1]->mUnk74;
            target.y = *(f32*)((u8*)pTarget + 0xC);
        } else {
            if (field_0x98 >= 0.0f) {
                field_0x94 = 0.0f;
            }
            s32 idx = *(s32*)((u8*)lbl_804BF768->mpMgr->mpUnk1A0 + 0x2C);
            target = *(Vec*)&lbl_804BF768->mppPlayer[idx + 1]->mUnk74;
            target.y = *(f32*)((u8*)pTarget + 0xC);
        }
        field_0x98 = *(f32*)((u8*)pTarget + 0x1C0);
    } else {
        if (field_0x98 != 0.0f) {
            field_0x94 = 0.0f;
            field_0x98 = 0.0f;
        }
        target = *(Vec*)((u8*)pTarget + 0x8);
    }

    Vec diff;
    diff.x = mPos.x - target.x;
    diff.y = mPos.y - target.y;
    diff.z = mPos.z - target.z;
    f32 mag = PSVECMag(&diff);

    Vec norm;
    if (mag == 0.0f) {
        norm = *(Vec*)&lbl_804A4794;
    } else {
        f32 scale = 1.0f / mag;
        norm.x = diff.x * scale;
        norm.y = diff.y * scale;
        norm.z = diff.z * scale;
    }

    if (mag == 0.0f) {
        mUnk38 = 45.0f;
    } else {
        mUnk38 = 45.0f * (f32)pow(150.0, 2.0) /
                         (f32)pow((f64)mag, 2.0);
    }
    if (mUnk38 < 45.0f) {
        mUnk38 = 45.0f;
    } else if (mUnk38 > 45.0f) {
        mUnk38 = 45.0f;
    }

    f32 outX;
    f32 outY;
    fn_802281FC(this, &norm, &block68, &outX, &outY);

    bool clamped = false;
    f32 angleX = field_0x8C;
    f32 angleY = field_0x90;
    f32 limitX = (15.0f * mUnk38) / 45.0f;
    if (angleX > outX + limitX) {
        angleX = outX + limitX;
        clamped = true;
    } else if (angleX < outX - limitX) {
        angleX = outX - limitX;
        clamped = true;
    }
    f32 rangeY = sTVMode__Q23EGG6Screen == 1 ? 28.0f : 18.0f;
    f32 limitY = (rangeY * mUnk38) / 45.0f;
    if (angleY > outY + limitY) {
        angleY = outY + limitY;
        clamped = true;
    } else if (angleY < outY - limitY) {
        angleY = outY - limitY;
        clamped = true;
    }
    if (angleX > 180.0f) {
        angleX = 180.0f;
    } else if (angleX < (-180.0f)) {
        angleX = -180.0f;
    }
    if (angleY > 90.0f) {
        angleY = 90.0f;
    } else if (angleY < (-90.0f)) {
        angleY = -90.0f;
    }

    Vec dir;
    if (fn_801BE1A8(&dir.x, &mPos.x) == 0) {
        dir = *(Vec*)&lbl_804A4794;
    }
    f32 out2X;
    f32 out2Y;
    fn_802281FC(this, &dir, &block68, &out2X, &out2Y);

    field_0x8C = (0.995f * (field_0x8C - out2X)) + out2X;
    field_0x90 = (0.995f * (field_0x90 - out2Y)) + out2Y;

    if (clamped) {
        field_0x94 += 0.0007f;
        if (field_0x94 > 0.075f) {
            field_0x94 = 0.075f;
        }
    } else {
        field_0x94 = 0.0f;
    }

    f32 topGap = 0.8f * field_0x64;
    field_0x8C = (field_0x94 * (angleX - field_0x8C)) + field_0x8C;
    field_0x90 = (field_0x90 + (field_0x94 * (angleY - field_0x90)));
    f32 top = 5.0f - topGap;
    if (field_0x8C >= top) {
        field_0x8C = top;
    }

    nw4r::math::MTX34 mtx;
    nw4r::math::MTX34RotXYZDeg(&mtx, field_0x8C, field_0x90, 0.0f);
    fn_801BDDE0(mRot.a, block68.a, &mtx);

    RPGrpDrawPathDOF* pDrawPath =
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathDOF();
    f32 posMag = PSVECMag((Vec*)&mPos);
    if (posMag < 0.0001f) {
        posMag = 0.0001f;
    }
    pDrawPath->mpDOF->SetFocusDepth(posMag);
    pDrawPath->mpDOF->SetFocusRange(1.85f * posMag);
    pDrawPath->mpDOF->SetBlurRadius(1.8f);
}

/**
 * @brief Unused vector whose initialiser ends this file
 */
static nw4r::math::VEC3 lbl_804A63A8(0.0f, 0.0f, 200.0f);
