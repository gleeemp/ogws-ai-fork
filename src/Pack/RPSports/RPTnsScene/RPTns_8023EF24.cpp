#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023EF24.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023F5BC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>

#include <math.h>
#include <nw4r/math.h>
#include <revolution/MTX.h>

extern "C" {
// Extern Functions
// TODO(fork): R13 kept: the base destructor is modelled out of line, so only a
// hand-written call reproduces retail's inlined deleting destructor (flag 0).
void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int freeFlag);
void fn_80218F34(void* pObj);

// Data left in the retail binary, not yet reproduced from source
extern char lbl_803C4AE8[]; // Virtual function table
}

/**
 * @brief Vector of three floats
 */
struct Vec3f {
    f32 x; // offset 0x0, size 0x4
    f32 y; // offset 0x4, size 0x4
    f32 z; // offset 0x8, size 0x4
};

/**
 * @brief Constructs the object
 *
 * @param pObj Object to construct
 */
extern "C" Unk8023EF24* fn_8023F524(Unk8023EF24* pObj) {
    fn_80218F34(pObj);

    *(void**)pObj = lbl_803C4AE8;

    return pObj;
}

/**
 * @brief Destroys the object and optionally frees it
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_8023F560(Unk8023EF24* pObj, int freeFlag) {
    if (pObj != NULL) {
        // Base destructor, guarded the way the base class guards it
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

extern "C" {
int fn_801BE1A8(f32* pDst, const f32* pSrc);
}

/**
 * @brief One 12-byte row of the matrix block, copied as words
 */
struct Unk36Row {
    u32 words[3];
};

extern f32 lbl_804A4770[];
extern u32 lbl_804A47AC[];
extern u8 lbl_804A6118[];
extern u8 lbl_804A477C[];
extern const f32 lbl_804C2D34;
extern const f32 lbl_804C2D4C;
extern const f32 lbl_804C2D54;

/**
 * @brief Initialises the effect and falls back to a default direction
 */
void Unk8023EF24::unk0C() {
    mPos.x = lbl_804A4770[0];
    mPos.y = lbl_804A4770[1];
    mPos.z = lbl_804A4770[2];

    mVec58.x = lbl_804A4770[0];
    mVec58.y = lbl_804A4770[1];
    mVec58.z = lbl_804A4770[2];

    *(Unk36Row*)&mMtx20._00 = *(Unk36Row*)&lbl_804A47AC[0];
    *(Unk36Row*)&mMtx20._10 = *(Unk36Row*)&lbl_804A47AC[3];
    *(Unk36Row*)&mMtx20._20 = *(Unk36Row*)&lbl_804A47AC[6];
    mMtx20._00 = lbl_804C2D54;
    mMtx20._22 = lbl_804C2D54;

    mMtx68 = mMtx20;

    mState = 0;
    mVec4C = mPos;
    mUnk98 = lbl_804C2D34;
    mVec8C = *(nw4r::math::VEC3*)lbl_804A6118;

    if (fn_801BE1A8(&mVec8C.x, &mVec8C.x) == 0) {
        mVec8C = *(nw4r::math::VEC3*)lbl_804A477C;
    }

    mUnk9C = lbl_804C2D4C;
    mUnkA0 = 0;
}

// Declarations of data defined in other units
extern "C" u32 sTVMode__Q23EGG6Screen;
extern "C" u16 sTVModeHeights__Q23EGG6Screen;
extern Unk80244BF768* lbl_804BF768;

extern "C" const f32 lbl_804C2D20;
extern "C" const f32 lbl_804C2D24;
extern "C" const f32 lbl_804C2D28;
extern "C" const f32 lbl_804C2D2C;
extern "C" const f32 lbl_804C2D30;
extern "C" const f32 lbl_804C2D38;

// Declarations of functions defined in other units
extern "C" void fn_801BD9F4(nw4r::math::VEC3* pOut, const nw4r::math::MTX33* pMtx,
                           const nw4r::math::VEC3* pVec);
extern "C" void fn_801BDC44(nw4r::math::MTX33* pOut, const nw4r::math::MTX33* pA,
                           const nw4r::math::MTX34* pB);
extern "C" s32 fn_8021CAF8(RPTnsSndObject* p);
extern "C" void fn_8021D26C(RPTnsSndObject* p, f32* pOut, const f32* pIn);

// TODO(fork): 99.90% registers: the instruction stream matches except for the FPR
// numbers of the tan result and of the second scale factor.
/**
 * @brief Updates the object's orientation from the current camera
 *
 * @param pObj Object to update
 * @param f1 Horizontal scale
 * @param f2 Vertical scale
 */
extern "C" void fn_8023EF24(Unk8023EF24* pObj, f32 f1, f32 f2) {
    Unk803C4658* pView = lbl_804BF768->mpUnk14;
    Unk803C42D0* pMgr = pView->mpUnk18;
    Unk803C42A8* pCam = pMgr->mpCurrent;
    u16 height = (&sTVModeHeights__Q23EGG6Screen)[sTVMode__Q23EGG6Screen];
    f32 angle = pCam->mUnk38 * lbl_804C2D24;
    f32 t = tan(lbl_804C2D20 * angle);

    f32 scale = t * pCam->mUnk3C / (f32)height;

    Vec3f v;
    v.x = f1 * scale;
    v.y = f2 * scale;
    v.z = -pCam->mUnk3C;
    Vec3f v2 = v;
    fn_801BD9F4((nw4r::math::VEC3*)&v, &pCam->mRot, (nw4r::math::VEC3*)&v2);

    pObj->mPos.x = v.x * pObj->mUnk9C + pCam->mPos.x;
    pObj->mPos.y = v.y * pObj->mUnk9C + pCam->mPos.y;
    pObj->mPos.z = v.z * pObj->mUnk9C + pCam->mPos.z;

    pObj->mPos.x -= lbl_804C2D28 * pCam->mRot._10;
    pObj->mPos.y -= lbl_804C2D28 * pCam->mRot._11;
    pObj->mPos.z -= lbl_804C2D28 * pCam->mRot._12;

    pObj->mMtx20._20 = -v.x;
    pObj->mMtx20._21 = -v.y;
    pObj->mMtx20._22 = -v.z;

    if (fn_801BE1A8(&pObj->mMtx20.a[6], &pObj->mMtx20.a[6]) == 0) {
        pObj->mMtx20._20 = pCam->mRot._20;
        pObj->mMtx20._21 = pCam->mRot._21;
        pObj->mMtx20._22 = pCam->mRot._22;
    }

    pObj->mMtx20._10 = pCam->mRot._10;
    pObj->mMtx20._11 = pCam->mRot._11;
    pObj->mMtx20._12 = pCam->mRot._12;

    PSVECCrossProduct((Vec*)&pObj->mMtx20._10, (Vec*)&pObj->mMtx20._20,
                      (Vec*)&pObj->mMtx20._00);

    if (fn_801BE1A8(&pObj->mMtx20.a[0], &pObj->mMtx20.a[0]) == 0) {
        pObj->mMtx20._00 = pCam->mRot._00;
        pObj->mMtx20._01 = pCam->mRot._01;
        pObj->mMtx20._02 = pCam->mRot._02;
    }

    PSVECCrossProduct((Vec*)&pObj->mMtx20._20, (Vec*)&pObj->mMtx20._00,
                      (Vec*)&pObj->mMtx20._10);

    bool zero = fn_8021CAF8(pObj->mpSound) == 0;
    f32 rot = zero ? lbl_804C2D2C : lbl_804C2D30;
    nw4r::math::MTX34 mtx;
    nw4r::math::MTX34RotXYZFIdx(&mtx, lbl_804C2D24 * rot, lbl_804C2D34,
                               lbl_804C2D38);

    fn_801BDC44(&pObj->mMtx20, &pObj->mMtx20, &mtx);

    fn_8021D26C(pObj->mpSound, &pObj->mPos.x, &pObj->mPos.x);
    fn_8021D26C(pObj->mpSound, &pObj->mMtx20._00, &pObj->mMtx20._00);
    fn_8021D26C(pObj->mpSound, &pObj->mMtx20._10, &pObj->mMtx20._10);
    fn_8021D26C(pObj->mpSound, &pObj->mMtx20._20, &pObj->mMtx20._20);

    pObj->mVec4C = pObj->mPos;
    pObj->mMtx68 = pObj->mMtx20;
}


// TODO(fork): 93.30% registers: retail materialises the indexed table base as
// a temporary in r0 and loads the element with lfsux; the explicit base
// pointers here compile to add plus lfsx (r5/r6 base, r0 index). The 9-word
// block copy pairs as retail does.
/**
 * @brief Runs one frame of the effect in the state it is in
 */
void Unk8023EF24::unk18() {
    Unk804A6118* pTable = (Unk804A6118*)lbl_804A6118;

    switch (mState) {
    case 0: {
        f32 target = (mUnkA0 != 0) ? 7.5f : lbl_804C2D4C;

        mUnk9C = 0.5f * (target - mUnk9C) + mUnk9C;

        f32 (*pScale)[2] = pTable->pairs;
        s32 index = mpSound->mUnk40;
        fn_8023EF24(this, pScale[index][0], pScale[index][1]);

        mVec8C = *(nw4r::math::VEC3*)pTable;

        if (fn_801BE1A8(&mVec8C.x, &mVec8C.x) == 0) {
            mVec8C = *(nw4r::math::VEC3*)lbl_804A477C;
        }

        if (fn_8021CAF8(mpSound) != 0) {
            mVec8C.z = -mVec8C.z;
        }

        break;
    }

    case 1: {
        s32 index = mpSound->mUnk40;
        nw4r::math::VEC3* pVec = (nw4r::math::VEC3*)pTable->vecs;
        mPos = pVec[index];

        *(Unk36Row*)&mMtx20._00 = *(Unk36Row*)&lbl_804A47AC[0];
        *(Unk36Row*)&mMtx20._10 = *(Unk36Row*)&lbl_804A47AC[3];
        *(Unk36Row*)&mMtx20._20 = *(Unk36Row*)&lbl_804A47AC[6];

        mMtx20._00 = lbl_804C2D54;
        mMtx20._22 = lbl_804C2D54;

        break;
    }

    default:
        break;
    }
}
