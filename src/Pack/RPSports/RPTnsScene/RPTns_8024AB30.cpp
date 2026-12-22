#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8024AB30.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <nw4r/math.h>
#include <revolution/MTX/vec.h>

// Extern Functions
extern "C" void fn_80228540(void* pObj);
extern "C" void fn_8024AB30(Unk8024AB30* pObj);
extern "C" void* fn_8022C5C0(void* pObj);
extern "C" u32 fn_80216D84(void* pObj);
extern "C" void fn_802233D8(void* pObj, s32 arg1, f32* pVec, void* pVec2);
extern "C" void fn_802281FC(void* pObj, void* p1, void* p2, void* p3, void* p4);
extern "C" int fn_801BE1A8(f32* pDst, const f32* pSrc);
extern "C" void PSVECCrossProduct(const Vec* pA, const Vec* pB, Vec* pDst);

extern "C" void fn_8024AD18(Unk8024AB30* pObj);

// Extern Data
extern Unk80244BF768* lbl_804BF768;
extern void* lbl_803C4EA0[];
extern const f32 lbl_804C3120;
extern const f32 lbl_804C3128;
extern const f32 lbl_804C319C;
extern const f32 lbl_804C31A0;
extern u32 lbl_804A47AC[];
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
 *
 * @param pObj Object
 */
extern "C" void* fn_8024AFEC(void* pObj) {
    fn_80228540(pObj);

    *(void**)pObj = lbl_803C4EA0;

    return pObj;
}

/**
 * @brief Resets the object to its initial vectors and values
 *
 * @param pObj Object
 */
extern "C" void fn_8024AEDC(Unk8024AB30* pObj) {
    pObj->mPos.x = lbl_804A4770[0];
    pObj->mPos.y = lbl_804A4770[1];
    pObj->mPos.z = lbl_804A4770[2];

    *(U12*)&pObj->mRot.m[0] = *(U12*)&lbl_804A47AC[0];
    *(U12*)&pObj->mRot.m[1] = *(U12*)&lbl_804A47AC[3];
    *(U12*)&pObj->mRot.m[2] = *(U12*)&lbl_804A47AC[6];

    *(U12*)&pObj->block68.m[0] = *(U12*)&pObj->mRot.m[0];
    *(U12*)&pObj->block68.m[1] = *(U12*)&pObj->mRot.m[1];
    *(U12*)&pObj->block68.m[2] = *(U12*)&pObj->mRot.m[2];

    pObj->mUnk38 = lbl_804C3128;

    pObj->field_0x9C = 1;

    pObj->field_0x60 = lbl_804C3120;
    pObj->field_0x64 = lbl_804C3120;

    pObj->vecA0.x = lbl_804A4770[0];
    pObj->vecA0.y = lbl_804A4770[1];
    pObj->vecA0.z = lbl_804A4770[2];
    pObj->vecAC.x = lbl_804A4770[0];
    pObj->vecAC.y = lbl_804A4770[1];
    pObj->vecAC.z = lbl_804A4770[2];

    pObj->field_0xB8 = lbl_804C319C;
    pObj->mUnk3C = lbl_804C31A0;

    pObj->field_0x94 = lbl_804C3120;
    pObj->field_0x98 = lbl_804C3120;
}

/**
 * @brief Resets the object and clears its two angles
 *
 * @param pObj Object
 */
extern "C" void fn_8024AEA4(Unk8024AB30* pObj) {
    fn_8024AD18(pObj);

    pObj->field_0x94 = 0.0f;
    pObj->field_0x98 = 0.0f;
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

// Extern Data

// TODO(fork): 96.31% registers: the math is instruction-identical; the temporaries
// around the sin/cos results are allocated to different FPRs.
/**
 * @brief Builds the object's rotation basis from its two angles
 *
 * @param pObj Object
 */
extern "C" void fn_8024AB30(Unk8024AB30* pObj) {
    f32 basis[3];

    f32 cosB = nw4r::math::CosFIdx(0.7111111f * pObj->field_0x64);
    f32 sinA = nw4r::math::SinFIdx(0.7111111f * pObj->field_0x60);
    basis[0] = 118.0f * (cosB * sinA);

    f32 sinB = nw4r::math::SinFIdx(0.7111111f * pObj->field_0x64);
    basis[1] = 130.0f * sinB + 17.0f;

    f32 cosA = nw4r::math::CosFIdx(0.7111111f * pObj->field_0x60);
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
