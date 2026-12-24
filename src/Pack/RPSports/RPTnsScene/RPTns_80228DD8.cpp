#include <Pack/RPUtility/RPUtlViewClipper.h>
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpCamera.h>

#include <Pack/RPGraphics/RPGrpScreen.h>

#include <Pack/RPGraphics/RPGrpView.h>

#include <Pack/RPAudio/RPTnsSndObject.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022A17C.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <nw4r/math.h>

#include <nw4r/snd.h>

#include <revolution/MTX.h>

extern "C" {
// Extern Functions
void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pObj, s32 freeFlag);
void fn_802283D4(Unk803C42A8* pObj, f32* pOutA, f32* pOutB);
void system_halt(char* pFile, int line, char* pMsg, ...);

void __ct__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pObj);
f32 FrSqrt__Q24nw4r4mathFf(f32 x);
f64 acos(f64 x);
f64 asin(f64 x);
void fn_801BE098(nw4r::math::MTX34* pMtx, const nw4r::math::VEC3* pPos,
                 const nw4r::math::MTX33* pRot);
void fn_801BDF7C(nw4r::math::MTX34* pDst, const nw4r::math::MTX34* pSrc);
void fn_801BE7C0(UnkViewClipper* pClipper, const nw4r::math::MTX34* pMtx,
                 const nw4r::math::VEC3* pVec, f32 radius);
u32 fn_801BE574(UnkViewClipper* pClipper, nw4r::math::VEC3* pVec, f32* pDist);
int fn_801BE1A8(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pIn);
void fn_801BD7E0(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pA,
                 const nw4r::math::VEC3* pB, const nw4r::math::VEC3* pC,
                 const nw4r::math::VEC3* pD, f32 t);
void fn_80229564(Unk803C42E0* pThis, nw4r::math::VEC3* pPos,
                 nw4r::math::MTX33* pRot);

// Extern Data
extern s32 sTVMode__Q23EGG6Screen;
extern u16 sTVModeWidths__Q23EGG6Screen[4];

extern const f64 lbl_804C27A8;
extern const f32 lbl_804C27DC;
extern char lbl_803980A8[];
extern char lbl_8039808C[];
extern nw4r::math::VEC3 lbl_804A4770;
extern nw4r::math::VEC3 lbl_804A477C;
extern nw4r::math::VEC3 lbl_804A4794;
extern UnkRow lbl_804A47AC[3];
}

/**
 * @brief Forwards to the virtual function at 0x1C
 *
 * @param pObj Object
 */
extern "C" void fn_80228518(Unk803C42A8* pObj) __attribute__((never_inline));

/**
 * @brief Forwards to the virtual function at 0xC
 *
 * @param pObj Object
 */
// mwcc inlines this thunk into fn_80228B30 without the attribute, which retail
// does not do.
extern "C" void fn_8022852C(Unk803C42A8* pObj) __attribute__((never_inline));

/**
 * @brief Destroys the object and frees it when asked to
 */
Unk803C42E0::~Unk803C42E0() {}

/**
 * @brief Constructor
 */
Unk803C42E0::Unk803C42E0() : mUnk74(0) {
    mpClipper = new UnkViewClipper();
}

extern "C" {
void fn_801BDA58(nw4r::math::MTX33* pOut, const nw4r::math::MTX33* pA,
                 const nw4r::math::MTX33* pB, f32 t);
void fn_80228DD8(Unk803C42E0* pThis, nw4r::math::VEC3* pPos,
                 nw4r::math::MTX33* pRot, f32* pAngle);
void fn_80229094(Unk803C42E0* pThis, nw4r::math::VEC3* pPos,
                 nw4r::math::MTX33* pRot, f32* pAngle);
}

extern "C" {
extern nw4r::math::VEC3 lbl_804A4788;
extern nw4r::math::VEC3 lbl_804A477C;
}

/**
 * @brief Unused stub
 */
void Unk803C42E0::unk0C() {
    mUnk74 = 5;

    mPos = lbl_804A4770;
    *(UnkRow*)&mRot.m[0][0] = lbl_804A47AC[0];
    *(UnkRow*)&mRot.m[1][0] = lbl_804A47AC[1];
    *(UnkRow*)&mRot.m[2][0] = lbl_804A47AC[2];

    mUnk70 = 2;

    if (mpOwner->mMode == 1) {
        mRot.m[0][0] = -1.0f;
        mRot.m[2][2] = -1.0f;
    }

    mUnk78 = lbl_804C27DC;
    mUnk7C = lbl_804A4770;
    mUnk88 = lbl_804C27DC;
    mUnk8C = lbl_804C27DC;
}

/**
 * @brief Resets the state of this actor to the default pose
 */
void Unk803C42E0::unk14() {
    mPos = lbl_804A4770;
    *(UnkRow*)&mRot.m[0][0] = lbl_804A47AC[0];
    *(UnkRow*)&mRot.m[1][0] = lbl_804A47AC[1];
    *(UnkRow*)&mRot.m[2][0] = lbl_804A47AC[2];

    if (mpOwner->mMode == 1) {
        mRot.m[0][0] = -1.0f;
        mRot.m[2][2] = -1.0f;
    }

    mUnk64 = lbl_804C27DC;
    mUnk68 = lbl_804C27DC;
    mUnk6C = lbl_804C27DC;
    mUnk7C = lbl_804A4770;
    mUnk88 = lbl_804C27DC;
    mUnk8C = lbl_804C27DC;

    fn_80229564(this, &mPos, &mRot);

    f32 ratio = 100.0f;
    f32 len = __fabsf(mRot.m[2][1]);
    if (len > lbl_804C27DC) {
        ratio = mPos.y / len;
    }

    mUnk50.x = mPos.x - mRot.m[2][0] * ratio;
    mUnk50.y = mPos.y - mRot.m[2][1] * ratio;
    mUnk50.z = mPos.z - mRot.m[2][2] * ratio;
}

/**
 * @brief Unused stub
 */
void Unk803C42E0::unk10() {}

// Declarations of data and functions used by fn_80229564
extern "C" {
void fn_801BDDE0(nw4r::math::MTX33* pOut, const nw4r::math::MTX33* pA,
                 const nw4r::math::MTX34* pB);
RPTnsSndEntry* fn_8021BD48(RPTnsSndObject* pObj);
void fn_802233D8(RPTnsSndEntry* pEntry, s32 arg, nw4r::math::VEC3* pVec,
                 s32 arg2);
}

extern "C" {
RPTnsSndEntry* fn_8022C5C0(void* pObj);
}

/**
 * @brief Blends the actor's transform towards the current sound entry
 *
 * @param pObj Object
 */
void Unk803C42E0::unk1C() {
    RPTnsSndEntry* pEntry =
        fn_8022C5C0(((Unk8022A17CCtx*)lbl_804BF768)->mpUnk1C);

    if (pEntry != NULL) {
        if (lbl_804C27DC == pEntry->mUnk1C0 && lbl_804C27DC == mUnk88) {
            mUnk8C = 1.0f;
        } else {
            if (mUnk88 * pEntry->mUnk1C0 <= lbl_804C27DC) {
                mUnk8C = lbl_804C27DC;
            } else {
                mUnk8C += 0.02f;
                if (mUnk8C > 1.0f) {
                    mUnk8C = 1.0f;
                }
            }
        }
        mUnk88 = pEntry->mUnk1C0;
    } else {
        mUnk8C = lbl_804C27DC;
    }

    nw4r::math::VEC3 pos;
    nw4r::math::MTX33 rot;
    fn_80229564(this, &pos, &rot);
    fn_801BDA58(&mRot, &mRot, &rot, 0.1f);

    f32 scale;
    if (mUnk74 & 1) {
        f32 blend;
        if (pEntry == NULL) {
            blend = lbl_804C27DC;
            mUnk90 = blend;
        } else {
            blend = mUnk90 + 0.05f * (pEntry->mUnk1D8 - mUnk90);
            mUnk90 = blend;
        }
        scale = 0.10000001f * blend + 0.05f;
    } else {
        scale = 0.05f;
    }

    mPos.x += scale * (pos.x - mPos.x);
    mPos.y += scale * (pos.y - mPos.y);
    mPos.z += scale * (pos.z - mPos.z);
}

// fn_80229564 passes four arguments to the same function, hence the namespace
namespace TnsView {
extern "C" void fn_801BE810(UnkViewClipper* pObj, f32 fov, f32 aspect,
                            f32 angle, f32 halfW, f32 halfH, f32 xScale,
                            f32 yScale, f32 depthScale, f32 zScale);
}

/**
 * @brief Projects the current actor onto its basis and advances the camera
 *
 * @param pThis Actor
 * @param pPos Output position
 * @param pRot Output rotation basis
 */
extern "C" void fn_80229564(Unk803C42E0* pThis, nw4r::math::VEC3* pPos,
                            nw4r::math::MTX33* pRot) {
    Unk803C42D0* pOwner = pThis->mpOwner;
    f32 angle = 0.0f;
    s32 sideFlag = pOwner->mMode;
    RPTnsSndObject* pSnd26;
    RPTnsSndObject* pSnd25;
    s32 lastSide;
    s32 frame;
    bool hit56;
    bool hit3;
    bool hit4;
    bool hit56B;
    s32 sideB;
    bool hit56C;
    s32 sideC;

    if (lbl_804BF768->mpUnk14->mUnk20 == 0) {
        RPTnsSndInfoArray* pInfo = lbl_804BF768->mpInfoHolder->mpInfo;
        RPTnsSndObject** ppSnd = lbl_804BF768->mppSndObject;
        RPTnsSndObject* pSnd0 = ppSnd[pInfo->mUnk2C + 1];
        RPTnsSndObject* pSnd1 = ppSnd[pInfo->mUnk34 + 1];
        s32 s0 = pSnd0->mUnk30;
        s32 s1 = pSnd1->mUnk30;
        if (s0 == 1 || s1 == 1) {
            sideFlag = 1;
        }
    }

    f32 scaleA;
    f32 scaleB;
    if (sTVMode__Q23EGG6Screen == 0) {
        scaleA = 0.9f;
        scaleB = 0.8f;
    } else {
        scaleA = 0.95f;
        scaleB = 0.85f;
    }
    f32 scaleX;
    f32 scaleY;
    if (sideFlag == 0) {
        scaleX = scaleB;
        scaleY = scaleA;
    } else {
        scaleX = scaleA;
        scaleY = scaleB;
    }

    RPGrpScreen* pScreen = ((RPGrpView*)pOwner->mUnk3C)->GetScreen();
    TnsView::fn_801BE810(pThis->mpClipper, (f32)pScreen->GetWidth(),
                         (f32)pScreen->GetHeight(), pThis->mUnk38,
                         pScreen->GetNearZ(), pScreen->GetFarZ(), scaleX,
                         scaleY, 0.75f, 0.75f);

    RPTnsSndInfoArray* pInfo = lbl_804BF768->mpInfoHolder->mpInfo;
    RPTnsSndObject** ppSnd;
    s32 indexA;
    s32 indexB;
    if (sideFlag == 0) {
        indexA = pInfo->mUnk30;
        indexB = pInfo->mUnk28;
    } else {
        indexA = pInfo->mUnk34;
        indexB = pInfo->mUnk2C;
    }

    ppSnd = lbl_804BF768->mppSndObject;
    if (ppSnd[indexA + 1]->mUnk3C == 0) {
        indexA = indexB;
    }
    if (ppSnd[indexB + 1]->mUnk3C == 0) {
        indexB = indexA;
    }
    pSnd26 = ppSnd[indexA + 1];
    pSnd25 = ppSnd[indexB + 1];

    nw4r::math::MTX34 mtx;
    nw4r::math::MTX34 mtxWorld;
    nw4r::math::MTX34 mtxInv;
    nw4r::math::MTX34 mtxRot;
    nw4r::math::VEC3 vec;
    nw4r::math::VEC3 unitVec;
    nw4r::math::VEC3 clipVec;
    nw4r::math::VEC3 pt;

    RPTnsSndEntry* pEntry = fn_8021BD48(pSnd25);
    if (pEntry == NULL) {
        vec = lbl_804A4770;
    } else {
        s32 value = (s32)(30.0f * pThis->mUnk8C * pEntry->GetUnk1D8());
        fn_802233D8(pEntry, value, &vec, 0);
    }

    if ((pThis->mUnk74 & 4) != 0) {
        pThis->mUnk7C.x += pThis->mUnk8C * (vec.x - pThis->mUnk7C.x);
        pThis->mUnk7C.y += pThis->mUnk8C * (vec.y - pThis->mUnk7C.y);
        pThis->mUnk7C.z += pThis->mUnk8C * (vec.z - pThis->mUnk7C.z);
    }
    vec = pThis->mUnk7C;

    if (sideFlag == 0) {
        pPos->z = pSnd25->mVecs[0].z + 100.0f;
    } else {
        pPos->z = pSnd25->mVecs[0].z - 100.0f;
    }
    pPos->y = 62.5f;
    pPos->x = pSnd25->mVecs[0].x;

    if (sideFlag == 0) {
        unitVec.y = 0.0f;
        unitVec.x = 0.0f;
        unitVec.z = 1.0f;
        nw4r::math::MTX34RotXYZFIdx(&mtx, -14.222222f, 0.0f, 0.0f);
    } else {
        unitVec.y = 0.0f;
        unitVec.x = 0.0f;
        unitVec.z = -1.0f;
        nw4r::math::MTX34RotXYZFIdx(&mtx, 14.222222f, 0.0f, 0.0f);
    }
    PSMTXMultVec((const f32(*)[4])&mtx, (Vec*)&unitVec,
                 (Vec*)&pRot->m[2][0]);

    pRot->m[1][2] = 0.0f;
    pRot->m[1][0] = 0.0f;
    pRot->m[1][1] = 1.0f;
    PSVECCrossProduct((Vec*)&pRot->m[1][0], (Vec*)&pRot->m[2][0],
                      (Vec*)&pRot->m[0][0]);
    PSVECNormalize((Vec*)&pRot->m[0][0], (Vec*)&pRot->m[0][0]);
    PSVECCrossProduct((Vec*)&pRot->m[2][0], (Vec*)&pRot->m[0][0],
                      (Vec*)&pRot->m[1][0]);

    lastSide = -1;
    frame = 0;
    while (true) {
        frame++;
        if (frame > 700) {
            break;
        }
        fn_801BE098(&mtxWorld, pPos, pRot);
        fn_801BDF7C(&mtxInv, &mtxWorld);
        fn_801BE7C0(pThis->mpClipper, &mtxInv, &vec, -1.25f);

        hit56 = false;
        s32 side = -1;
        hit3 = false;
        hit4 = false;
        s32 plane;
        while ((pThis->mUnk74 & 1) != 0 &&
               (plane = fn_801BE574(pThis->mpClipper, &clipVec, NULL)) != 0) {
            switch (plane) {
            case 3:
                hit3 = true;
                break;
            case 4:
                hit4 = true;
                break;
            case 5:
                hit56 = true;
                side = 1;
                break;
            case 6:
                hit56 = true;
                side = 0;
                break;
            }
        }

        hit56B = false;
        sideB = -1;
        pt = pSnd25->mVecs[0];
        pt.y += 6.5f;
        fn_801BE7C0(pThis->mpClipper, &mtxInv, &pt, -6.5f);

        while ((plane = fn_801BE574(pThis->mpClipper, &clipVec, NULL)) != 0) {
            switch (plane) {
            case 5:
                hit56B = true;
                sideB = 1;
                break;
            case 6:
                hit56B = true;
                sideB = 0;
                break;
            }
        }

        hit56C = false;
        sideC = -1;
        pt = pSnd26->mVecs[0];
        pt.y += 6.5f;
        fn_801BE7C0(pThis->mpClipper, &mtxInv, &pt, -6.5f);

        while ((plane = fn_801BE574(pThis->mpClipper, &clipVec, NULL)) != 0) {
            switch (plane) {
            case 5:
                hit56C = true;
                sideC = 1;
                break;
            case 6:
                hit56C = true;
                sideC = 0;
                break;
            }
        }

        if (hit3) {
            angle += 0.02f;
            nw4r::math::MTX34RotXYZFIdx(&mtx, 0.7111111f * angle, 0.0f,
                                        0.0f);
            fn_801BDDE0(pRot, pRot, &mtx);
            if (!hit4 && !hit56 && !hit56B && !hit56C) {
                continue;
            }
        } else {
            if (!hit4 && !hit56 && !hit56B && !hit56C) {
                break;
            }
        }

        if (hit4) {
            goto apply;
        }
        if (hit56) {
            s32 opposite = side ^ 1;
            if (hit56B && sideB == opposite) {
                goto apply;
            }
            if (hit56C && sideC == opposite) {
                goto apply;
            }
        } else if (hit56B) {
            s32 opposite = sideB ^ 1;
            if (hit56C && sideC == opposite) {
                goto apply;
            }
            side = sideB;
        } else {
            side = sideC;
        }
        if ((side ^ 1) == lastSide) {
            goto apply;
        }
        lastSide = side;
        if ((side ^ sideFlag) == 0) {
            pPos->x -= 0.5f;
        } else {
            pPos->x += 0.5f;
        }
        continue;

    apply:
        pPos->x += 0.15f * pRot->m[2][0];
        pPos->y += 0.15f * pRot->m[2][1];
        pPos->z += 0.15f * pRot->m[2][2];
    }

    if ((pThis->mUnk74 & 2) != 0) {
        RPTnsSndInfoArray* pInfo2 = lbl_804BF768->mpInfoHolder->mpInfo;
        if (pInfo2->mUnk04 == 1) {
            pThis->mUnk78 = 1.0f;
        } else {
            pThis->mUnk78 -= 0.005f;
            if (pThis->mUnk78 < 0.0f) {
                pThis->mUnk78 = 0.0f;
            }
        }

        f32 zOffset;
        f32 angleScale;
        if (sTVMode__Q23EGG6Screen == 0 &&
            lbl_804BF768->mpUnk14->mUnk20 != 0) {
            zOffset = 0.0f;
            angleScale = 3.2f;
        } else {
            zOffset = 21.0f;
            angleScale = 5.0f;
        }
        nw4r::math::MTX34RotXYZFIdx(
            &mtxRot, 0.7111111f * (angleScale * pThis->mUnk78), 0.0f, 0.0f);
        fn_801BDDE0(pRot, pRot, &mtxRot);

        f32 dz = pThis->mUnk78 * zOffset;
        pPos->z += pRot->m[2][2] >= 0.0f ? dz : -dz;
    }
}

/**
 * @brief Fills the given position, rotation matrix and angle of this actor
 *
 * @param pPos Output position
 * @param pMtx Output rotation matrix
 * @param pAngle Output angle
 */
void Unk803C42E0::unk20(nw4r::math::VEC3* pPos, nw4r::math::MTX33* pMtx,
                        f32* pAngle) {
    switch (mUnk70) {
    case 0:
        pPos->x = mPos.x;
        pPos->y = mPos.y;
        pPos->z = mPos.z;

        *(UnkRow*)&pMtx->m[0][0] = *(UnkRow*)&mRot.m[0][0];
        *(UnkRow*)&pMtx->m[1][0] = *(UnkRow*)&mRot.m[1][0];
        *(UnkRow*)&pMtx->m[2][0] = *(UnkRow*)&mRot.m[2][0];

        *pAngle = mUnk38;
        break;

    case 1: {
        Unk803C42A8* pPose = mpOwner->mpPrevious;

        f32 objAngle;
        f32 poseAngle;
        poseAngle = pPose->mUnk38;
        objAngle = mUnk38;
        f32* pPoseRot = &pPose->mRot.m[0][0];
        f32* pObjRot = &mRot.m[0][0];

        if (mUnk6C < 1.0f) {
            mUnk6C += 0.04f;
            if (mUnk6C > 1.0f) {
                mUnk6C = 1.0f;
            }
        }

        mUnk64 += 0.1f * (mUnk6C - mUnk64);

        nw4r::math::VEC3Lerp(pPos, &pPose->mPos, &mPos, mUnk64);

        fn_801BDA58(pMtx, (nw4r::math::MTX33*)pPoseRot,
                    (nw4r::math::MTX33*)pObjRot, mUnk64);

        *pAngle = mUnk64 * (objAngle - poseAngle) + poseAngle;
        break;
    }

    case 2:
        fn_80229094(this, pPos, pMtx, pAngle);
        break;

    case 3:
        fn_80228DD8(this, pPos, pMtx, pAngle);
        break;
    }
}

// TODO(fork): 98.92% registers: the body is retail's, the clamp of the row-1
// vector's x between its two assignments included, but mwcc gives pPrevious r31
// and pPrevPos r30 where retail has them swapped, and colours the sign of
// row0Scale f3 where retail uses f2, which drags the -500 scale to f1.
/**
 * @brief Interpolates this actor's transition from the previous actor into the
 * given position, rotation basis and angle
 *
 * @param pThis Actor
 * @param pPos Output position
 * @param pRot Output rotation basis
 * @param pAngle Output angle
 */
extern "C" void fn_80229094(Unk803C42E0* pThis, nw4r::math::VEC3* pPos,
                            nw4r::math::MTX33* pRot, f32* pAngle) {
    Unk803C42A8* pPrevious = pThis->mpOwner->mpPrevious;
    nw4r::math::VEC3* pPrevPos = &pPrevious->mPos;
    nw4r::math::VEC3* pThisPos = &pThis->mPos;

    f32 prevAngle = pPrevious->mUnk38;
    f32 thisAngle = pThis->mUnk38;

    pThis->mUnk68 += 0.005f;
    if (pThis->mUnk68 > 0.02f) {
        pThis->mUnk68 = 0.02f;
    }

    pThis->mUnk6C += pThis->mUnk68;
    if (pThis->mUnk6C > 1.0f) {
        pThis->mUnk6C = 1.0f;
    }

    pThis->mUnk64 += 0.15f * (pThis->mUnk6C - pThis->mUnk64);

    nw4r::math::VEC3 delta;
    nw4r::math::VEC3Sub(&delta, pThisPos, pPrevPos);
    f32 dot = nw4r::math::VEC3Dot(
        (nw4r::math::VEC3*)&pPrevious->mRot.m[0][0], &delta);

    f32 row0Scale;
    if (dot >= 0.0f) {
        row0Scale = 1.0f;
    } else {
        row0Scale = -1.0f;
    }
    row0Scale *= 100.0f;

    nw4r::math::VEC3 posA;
    nw4r::math::VEC3Scale(&posA, (nw4r::math::VEC3*)&pPrevious->mRot.m[1][0],
                          -500.0f);
    nw4r::math::VEC3 posB;
    nw4r::math::VEC3Scale(&posB, (nw4r::math::VEC3*)&pThis->mRot.m[0][0],
                          row0Scale);
    fn_801BD7E0(pPos, pPrevPos, pThisPos, &posA, &posB, pThis->mUnk64);

    nw4r::math::VEC3 fromA;
    fromA.x = pPrevPos->x - 350.0f * pPrevious->mRot.m[2][0];
    fromA.y = pPrevPos->y - 350.0f * pPrevious->mRot.m[2][1];
    fromA.z = pPrevPos->z - 350.0f * pPrevious->mRot.m[2][2];
    nw4r::math::VEC3 fromB;
    fromB.x = pThisPos->x - 350.0f * pThis->mRot.m[2][0];
    fromB.y = pThisPos->y - 350.0f * pThis->mRot.m[2][1];
    fromB.z = pThisPos->z - 350.0f * pThis->mRot.m[2][2];

    nw4r::math::VEC3 lerp;
    lerp.x = fromA.x + pThis->mUnk64 * (fromB.x - fromA.x);
    lerp.y = fromA.y + pThis->mUnk64 * (fromB.y - fromA.y);
    lerp.z = fromA.z + pThis->mUnk64 * (fromB.z - fromA.z);

    pRot->m[2][0] = pPos->x - lerp.x;
    pRot->m[2][1] = pPos->y - lerp.y;
    pRot->m[2][2] = pPos->z - lerp.z;

    if (fn_801BE1A8((nw4r::math::VEC3*)&pRot->m[2],
                    (nw4r::math::VEC3*)&pRot->m[2]) == 0) {
        *(nw4r::math::VEC3*)&pRot->m[2][0] = lbl_804A4794;
    }

    nw4r::math::VEC3 normal;
    normal.x = pThis->mUnk64 + 0.5f;
    if (normal.x > 1.0f) {
        normal.x = 1.0f;
    }
    normal.y = 1.0f;
    normal.z = 0.0f;
    f32 sqMag = normal.x * normal.x;
    normal.x = 0.1f * (sqMag - 1.0f);
    PSVECNormalize((Vec*)&normal, (Vec*)&pRot->m[1]);
    PSVECCrossProduct((Vec*)&pRot->m[1], (Vec*)&pRot->m[2],
                      (Vec*)&pRot->m[0]);
    if (fn_801BE1A8((nw4r::math::VEC3*)&pRot->m[0],
                    (nw4r::math::VEC3*)&pRot->m[0]) == 0) {
        *(nw4r::math::VEC3*)&pRot->m[0][0] = lbl_804A477C;
    }
    PSVECCrossProduct((Vec*)&pRot->m[2], (Vec*)&pRot->m[0],
                      (Vec*)&pRot->m[1]);

    f32 angle = 2.0f * pThis->mUnk64;
    if (angle > 1.0f) {
        angle = 1.0f;
    }

    *pAngle = prevAngle + angle * (thisAngle - prevAngle);
}

// TODO(fork): 99.51% registers: every instruction is retail's, the row-0 vectors
// and the 0x50 vector included, but the sign of row0Scale takes f3 where retail
// has f2 and the -150 scale lands in f1 instead of f3; fn_80229094 has the same
// wall. Swept and refuted in earlier batches: if/else against ?: and against a variable
// started at 1.0f, three spellings of the 150 multiply, a separate sign local
// feeding the multiply, posA computed before the sign block, posB taking the
// folded product, the plain 0.0f instead of the extern zero, and a named -150
// local. The last leaves 6 instructions instead of 12 but scores 97.62%: its
// load hoists above the branch. What is left is the order in which the compiler
// numbers the -150 temporary against row0Scale.
/**
 * @brief Interpolates this actor's transition into the given position,
 * rotation basis and angle and advances its timers
 *
 * @param pThis Actor
 * @param pPos Output position
 * @param pRot Output rotation basis
 * @param pAngle Output angle
 */
extern "C" void fn_80228DD8(Unk803C42E0* pThis, nw4r::math::VEC3* pPos,
                            nw4r::math::MTX33* pRot, f32* pAngle) {
    Unk803C42A8* pPrevious = pThis->mpOwner->mpPrevious;
    nw4r::math::VEC3* pPrevPos = &pPrevious->mPos;
    nw4r::math::VEC3* pThisPos = &pThis->mPos;

    f32 prevAngle = pPrevious->mUnk38;
    f32 thisAngle = pThis->mUnk38;

    pThis->mUnk68 += 0.0005f;
    if (pThis->mUnk68 > 1.0f) {
        pThis->mUnk68 = 1.0f;
    }

    pThis->mUnk6C += pThis->mUnk68;
    if (pThis->mUnk6C > 1.0f) {
        pThis->mUnk6C = 1.0f;
    }

    pThis->mUnk64 += 0.15f * (pThis->mUnk6C - pThis->mUnk64);
    if (pThis->mUnk64 > 0.999f) {
        pThis->mUnk70 = 2;
    }

    nw4r::math::VEC3 delta;
    nw4r::math::VEC3Sub(&delta, pThisPos, pPrevPos);
    f32 dot = nw4r::math::VEC3Dot((nw4r::math::VEC3*)&pPrevious->mRot.m[0][0],
                                 &delta);

    f32 row0Scale;
    if (dot >= lbl_804C27DC) {
        row0Scale = 1.0f;
    } else {
        row0Scale = -1.0f;
    }
    row0Scale = 150.0f * row0Scale;

    nw4r::math::VEC3 posA;
    nw4r::math::VEC3Scale(&posA, (nw4r::math::VEC3*)&pPrevious->mRot.m[0][0],
                          -150.0f);
    nw4r::math::VEC3 posB;
    nw4r::math::VEC3Scale(&posB, (nw4r::math::VEC3*)&pThis->mRot.m[0][0],
                          row0Scale);
    fn_801BD7E0(pPos, pPrevPos, pThisPos, &posA, &posB, pThis->mUnk64);

    nw4r::math::VEC3 lerp;
    lerp.x = pPrevious->mUnk50.x + pThis->mUnk64 * (pThis->mUnk50.x - pPrevious->mUnk50.x);
    lerp.y = pPrevious->mUnk50.y + pThis->mUnk64 * (pThis->mUnk50.y - pPrevious->mUnk50.y);
    lerp.z = pPrevious->mUnk50.z + pThis->mUnk64 * (pThis->mUnk50.z - pPrevious->mUnk50.z);

    pRot->m[2][0] = pPos->x - lerp.x;
    pRot->m[2][1] = pPos->y - lerp.y;
    pRot->m[2][2] = pPos->z - lerp.z;

    if (fn_801BE1A8((nw4r::math::VEC3*)&pRot->m[2],
                    (nw4r::math::VEC3*)&pRot->m[2]) == 0) {
        pRot->m[2][0] = lbl_804A4794.x;
        pRot->m[2][1] = lbl_804A4794.y;
        pRot->m[2][2] = lbl_804A4794.z;
    }

    pRot->m[1][0] = lbl_804A4788.x;
    pRot->m[1][1] = lbl_804A4788.y;
    pRot->m[1][2] = lbl_804A4788.z;
    PSVECCrossProduct((Vec*)&pRot->m[1], (Vec*)&pRot->m[2],
                      (Vec*)&pRot->m[0]);
    if (fn_801BE1A8((nw4r::math::VEC3*)&pRot->m[0],
                    (nw4r::math::VEC3*)&pRot->m[0]) == 0) {
        pRot->m[0][0] = lbl_804A477C.x;
        pRot->m[0][1] = lbl_804A477C.y;
        pRot->m[0][2] = lbl_804A477C.z;
    }
    PSVECCrossProduct((Vec*)&pRot->m[2], (Vec*)pRot, (Vec*)&pRot->m[1]);

    f32 angle = 2.0f * pThis->mUnk64;
    if (angle > 1.0f) {
        angle = 1.0f;
    }

    *pAngle = prevAngle + angle * (thisAngle - prevAngle);
}
