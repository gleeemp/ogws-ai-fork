#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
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
void* fn_801BE9BC(void* pMem);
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

extern const f32 lbl_804C1A24;
extern const f32 lbl_804C2780;
extern const f32 lbl_804C2784;
extern const f32 lbl_804C278C;
extern const f32 lbl_804C2790;
extern const f32 lbl_804C2794;
extern const f32 lbl_804C27A0;
extern const f32 lbl_804C27A4;
extern const f64 lbl_804C27A8;
extern const f32 lbl_804C27B0;
extern const f32 lbl_804C27B4;
extern const f32 lbl_804C27B8;
extern const f32 lbl_804C27BC;
extern const f32 lbl_804C27C0;
extern const f32 lbl_804C2788;
extern const f32 lbl_804C2798;
extern const f32 lbl_804C279C;
extern const f32 lbl_804C27D0;
extern const f32 lbl_804C27D8;
extern const f32 lbl_804C27DC;
extern const f32 lbl_804C27E8;
extern const f32 lbl_804C27EC;
extern const f32 lbl_804C27F0;
extern const f32 lbl_804C27F4;
extern const f32 lbl_804C27F8;
extern const f32 lbl_804C27FC;
extern const f32 lbl_804C2800;
extern const f32 lbl_804C2804;
extern u8 lbl_803C42A8[];
extern u8 lbl_803C42D0[];
extern u8 lbl_803C42E0[];
extern char lbl_803980A8[];
extern char lbl_8039808C[];
extern nw4r::math::VEC3 lbl_804A4770;
extern nw4r::math::VEC3 lbl_804A477C;
extern nw4r::math::VEC3 lbl_804A4794;
extern UnkRow lbl_804A47AC[3];
}

// fabricated: retail keeps the asin result in a temp FPR before multiplying,
// which an inline conversion produces and a plain expression does not.
static inline f32 ToDegrees(f32 rad) {
    return rad * 57.295776f;
}

/**
 * @brief Projects a direction onto a basis and returns two angles of it
 *
 * @param pVec Direction to project
 * @param pBasis Orthonormal basis, rows 0..2
 * @param pOut1 Receives the negated pitch angle in degrees
 * @param pOut2 Receives the yaw angle in degrees
 */
// TODO(fork): 87.46% registers: the ToDegrees inline recovers retail's frsp
// temp and multiply order, but the prologue still batches the GPR saves where
// retail interleaves them with the first dot product.
extern "C" void fn_802281FC(void*, nw4r::math::VEC3* pVec,
                           nw4r::math::MTX33* pBasis, f32* pOut1,
                           f32* pOut2) {
    nw4r::math::VEC3 vec;

    f32 dot = pVec->x * pBasis->m[1][0] + pVec->y * pBasis->m[1][1] +
              pVec->z * pBasis->m[1][2];
    if (dot > 1.0f) {
        dot = 1.0f;
    } else if (dot < -1.0f) {
        dot = -1.0f;
    }

    f32 x = pVec->x - pBasis->m[1][0] * dot;
    f32 y = pVec->y - pBasis->m[1][1] * dot;
    f32 z = pVec->z - pBasis->m[1][2] * dot;
    vec.x = x;
    vec.y = y;
    vec.z = z;
    if (fn_801BE1A8(&vec, &vec) == 0) {
        vec.x = lbl_804A4794.x;
        vec.y = lbl_804A4794.y;
        vec.z = lbl_804A4794.z;
    }

    f32 dotZ = vec.x * pBasis->m[2][0] + vec.y * pBasis->m[2][1] +
               vec.z * pBasis->m[2][2];
    f32 dot2 = vec.x * pBasis->m[0][0] + vec.y * pBasis->m[0][1] +
               vec.z * pBasis->m[0][2];
    if (dot2 > 1.0f) {
        dot2 = 1.0f;
    } else if (dot2 < -1.0f) {
        dot2 = -1.0f;
    }

    f32 angle = ToDegrees((f32)asin((f64)dot2));
    if (dotZ < 0.0f) {
        if (angle >= 0.0f) {
            angle = 180.0f - angle;
        } else {
            angle = -180.0f - angle;
        }
    }

    *pOut1 = -ToDegrees((f32)asin((f64)dot));
    *pOut2 = angle;
}

/**
 * @brief Fills the caller's two angles from the third row of this actor's
 * rotation matrix
 *
 * @param pObj Actor
 * @param pOutPitch Receives the negated pitch angle in degrees
 * @param pOutYaw Receives the yaw angle in degrees
 */
extern "C" void fn_802283D4(Unk803C42A8* pObj, f32* pOutPitch, f32* pOutYaw) {
    f32 x = pObj->mRot._20;
    f32 z = pObj->mRot._22;
    f32 len = nw4r::math::FSqrt(x * x + z * z);

    if (lbl_804C2788 == len) {
        *pOutYaw = lbl_804C2788;
        *pOutPitch = lbl_804C2788;
        return;
    }

    z /= len;
    if (z > lbl_804C2780) {
        z = lbl_804C2780;
    } else if (z < lbl_804C2784) {
        z = lbl_804C2784;
    }

    f32 yaw = lbl_804C2794 * (f32)acos(z);
    *pOutYaw = yaw;
    if (x <= lbl_804C2788) {
        *pOutYaw = -yaw;
    }

    f32 pitch = pObj->mRot._21;
    if (pitch > lbl_804C2780) {
        pitch = lbl_804C2780;
    } else if (pitch < lbl_804C2784) {
        pitch = lbl_804C2784;
    }

    *pOutPitch = -(lbl_804C2794 * (f32)asin(pitch));
}

/**
 * @brief Vtable slot of an object of an unidentified class
 *
 * TODO(fork): placeholder; fn_8022A740 forwards its argument to the slot at
 * 0x48 of the object it is given, which is a member of the Sports context, and
 * nothing in this unit says which class that object belongs to.
 */
class Unk8022A740Vt {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
};

/**
 * @brief Forwards to the virtual function at 0x1C
 *
 * @param pObj Object
 */
extern "C" void fn_80228518(Unk803C42A8* pObj) __attribute__((never_inline));
extern "C" void fn_80228518(Unk803C42A8* pObj) {
    pObj->unk1C();
}

/**
 * @brief Forwards to the virtual function at 0xC
 *
 * @param pObj Object
 */
// mwcc inlines this thunk into fn_80228B30 without the attribute, which retail
// does not do.
extern "C" void fn_8022852C(Unk803C42A8* pObj) __attribute__((never_inline));
extern "C" void fn_8022852C(Unk803C42A8* pObj) {
    pObj->unk0C();
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 * @return Object
 */
// TODO(fork): R13 kept, the base constructor is called by its mangled name and
// the vtable is stored by hand: seven sibling units call this function as
// fn_80228540, so giving it the class's own body would rename the symbol.
extern "C" Unk803C42A8* fn_80228540(Unk803C42A8* pObj) {
    __ct__15RP_DEBUG_STUB_2Fv(pObj);

    *(void**)pObj = lbl_803C42A8;

    pObj->mPos.x = lbl_804A4770.x;
    pObj->mPos.y = lbl_804A4770.y;
    pObj->mPos.z = lbl_804A4770.z;

    *(UnkRow*)&pObj->mRot.m[0][0] = lbl_804A47AC[0];
    *(UnkRow*)&pObj->mRot.m[1][0] = lbl_804A47AC[1];
    *(UnkRow*)&pObj->mRot.m[2][0] = lbl_804A47AC[2];

    pObj->mpUnk40 = &lbl_804A4770;
    pObj->mpOwner = NULL;

    pObj->mUnk38 = lbl_804C2798;
    pObj->mUnk3C = lbl_804C279C;
    pObj->mUnk44 = lbl_804A4770;
    pObj->mUnk50 = lbl_804A4770;
    pObj->mUnk5C = lbl_804C2788;

    return pObj;
}

/**
 * @brief Constructor of the actor with a clip test
 *
 * @param pObj Object
 * @return Object
 */
// TODO(fork): R13 kept with the base constructor's mangled name and the stored
// vtable, for the reason fn_80228540 gives.
extern "C" void* fn_8022A0C4(Unk803C42E0* pObj) __attribute__((never_inline));
extern "C" void* fn_8022A0C4(Unk803C42E0* pObj) {
    fn_80228540(pObj);

    pObj->mUnk74 = 0;
    *(void**)pObj = lbl_803C42E0;

    UnkViewClipper* pClipper = (UnkViewClipper*)::operator new(0x4C);
    if (pClipper != NULL) {
        pClipper = (UnkViewClipper*)fn_801BE9BC(pClipper);
    }

    pObj->mpClipper = pClipper;

    return pObj;
}

extern "C" void* fn_8022C248(void* pMem);
extern "C" void* fn_8023EE84(void* pMem);
extern "C" void* fn_80240EE4(void* pMem);
extern "C" void* fn_80243734(void* pMem);
extern "C" void* fn_802483D4(void* pMem);
extern "C" void* fn_8024AFEC(void* pMem);
extern "C" void* fn_8024DF34(void* pMem);

/**
 * @brief Constructor
 *
 * @param pObj Object
 * @param mode Mode stored at 0x4
 * @return Object
 */
// TODO(fork): R13 kept with the base constructor's mangled name and the stored
// vtable, for the reason fn_80228540 gives.
extern "C" Unk803C42D0* fn_80228BA8(Unk803C42D0* pObj, s32 mode) {
    // RULE-EXCEPTION: R13, a free function has no C++ syntax to run the base
    // class constructor; the bytes call it directly.
    __ct__15RP_DEBUG_STUB_2Fv(pObj);

    pObj->mMode = mode;
    *(void**)pObj = lbl_803C42D0;
    pObj->mUnk3C = 0;

    pObj->mpCamera = new RPGrpCamera();
    pObj->mpCamera->mCameraType = RPGrpCamera::ECameraType_Direct;

    void* p;

    p = ::operator new(0x94);
    if (p != NULL) {
        p = fn_8022A0C4((Unk803C42E0*)p);
    }
    pObj->mpActor = (Unk803C42E0*)p;
    pObj->mpActors[0] = (Unk803C42A8*)p;

    p = ::operator new(0x60);
    if (p != NULL) {
        p = fn_8022C248(p);
    }
    pObj->mpUnk54 = p;
    pObj->mpActors[1] = (Unk803C42A8*)p;

    p = ::operator new(0xA4);
    if (p != NULL) {
        p = fn_8023EE84(p);
    }
    pObj->mpUnk58 = (Unk803C4AC0*)p;
    pObj->mpActors[2] = (Unk803C42A8*)p;

    p = ::operator new(0xB8);
    if (p != NULL) {
        p = fn_80240EE4(p);
    }
    pObj->mpUnk5C = p;
    pObj->mpActors[3] = (Unk803C42A8*)p;

    p = ::operator new(0x70);
    if (p != NULL) {
        p = fn_80243734(p);
    }
    pObj->mpUnk60 = p;
    pObj->mpActors[4] = (Unk803C42A8*)p;

    p = ::operator new(0x70);
    if (p != NULL) {
        p = fn_802483D4(p);
    }
    pObj->mpUnk64 = p;
    pObj->mpActors[5] = (Unk803C42A8*)p;

    p = ::operator new(0xBC);
    if (p != NULL) {
        p = fn_8024AFEC(p);
    }
    pObj->mpUnk68 = (Unk8024AB30*)p;
    pObj->mpActors[6] = (Unk803C42A8*)p;

    p = ::operator new(0x68);
    if (p != NULL) {
        p = fn_8024DF34(p);
    }
    pObj->mpUnk6C = p;
    pObj->mpActors[7] = (Unk803C42A8*)p;

    pObj->mCurrentIndex = 0;
    pObj->mpCurrent = pObj->mpActors[pObj->mCurrentIndex];

    Unk803C42A8** pp = &pObj->mpActors[7];
    do {
        (*pp)->mpOwner = pObj;
    } while (--pp >= pObj->mpActors);

    UnkViewClipper* pClipper = (UnkViewClipper*)::operator new(0x4C);
    if (pClipper != NULL) {
        pClipper = (UnkViewClipper*)fn_801BE9BC(pClipper);
    }
    pObj->mpClipper = pClipper;

    return pObj;
}

/**
 * @brief Virtual function thunk
 *
 * @param pObj Object
 * @param arg Argument
 */
extern "C" void fn_8022A740(Unk8022A740Vt* pObj, u32 arg) {
    (void)arg;
    pObj->v16();
}

/**
 * @brief Destroys the object and frees it when asked to
 */
Unk803C42D0::~Unk803C42D0() {}

/**
 * @brief Queues the given index as the next actor to switch to
 *
 * @param index New index
 * @param force Whether to queue it even when unchanged
 * @return Whether the index was queued
 */
extern "C" s32 fn_802287E4(Unk803C42D0* pObj, s32 index, s32 force) {
    if (force != 0 && index == pObj->mCurrentIndex) {
        return 0;
    }

    pObj->mPendingIndex = index;
    return 1;
}

// The unit also calls fn_801BE810 with the four arguments fn_80229564 passes;
// two prototypes of one extern "C" name cannot both sit at file scope.
namespace TnsView {
extern "C" void fn_801BE810(UnkViewClipper* pObj, f32 fov, f32 aspect,
                            f32 angle, f32 halfW, f32 halfH, f32 xScale,
                            f32 yScale, f32 depthScale, f32 zScale);
}

/**
 * @brief Updates the camera and the projection of the view this scene draws
 * through from the current actor
 *
 * @param pThis Scene
 */
extern "C" void fn_8022880C(Unk803C42D0* pThis) {
    nw4r::math::MTX33 rot;
    nw4r::math::MTX34 mtx;
    nw4r::math::VEC3 pos;
    f32 weightX;
    f32 weightY;
    f32 angle;

    fn_80228518(pThis->mpCurrent);
    fn_802283D4(pThis->mpCurrent, &weightX, &weightY);
    pThis->mpCurrent->unk20(&pos, &rot, &angle);

    fn_801BE098(&mtx, &pos, &rot);
    PSMTXCopy(mtx, pThis->mpCamera->mDirectWorldMtx);
    pThis->mpCamera->CalcMatrix();

    // The scene keeps the renderer view it draws through at 0x3C, in a member
    // the sibling unit RPTns_80232118 stores pRenderer->GetView(0) into.
    ((RPGrpView*)pThis->mUnk3C)->GetScreen()->SetFovy(angle);
    ((RPGrpView*)pThis->mUnk3C)->GetScreen()->SetNearZ(pThis->mpCurrent->mUnk3C);

    if (pThis->mUnk44 != 0.0f) {
        pThis->mUnk48 -= 0.5f;
        pThis->mUnk44 += pThis->mUnk48;

        if (pThis->mUnk44 < 0.0f) {
            pThis->mUnk44 = 0.0f;
        }
    }

    pThis->mUnk40 += 0.1f * (pThis->mUnk44 - pThis->mUnk40);

    RPGrpScreen* pScreen = ((RPGrpView*)pThis->mUnk3C)->GetScreen();

    if (pThis->mUnk48 != 0.0f) {
        if (pThis->mMode == 0) {
            pScreen->SetOffsetX(-pThis->mUnk40);
        } else {
            pScreen->SetOffsetX(pThis->mUnk40);
        }
    } else {
        pScreen->SetOffsetX(-pThis->mpCurrent->mUnk5C);
    }

    f32 ratio = pThis->mUnk40 / (0.25f * (f32)RPGrpScreen::GetSizeXMax());

    f32 scaleX;
    f32 scaleY;
    if (pThis->mMode == 0) {
        scaleX = 1.0f + ratio;
        scaleY = 1.0f - ratio;
    } else {
        scaleX = 1.0f - ratio;
        scaleY = 1.0f + ratio;
    }

    TnsView::fn_801BE810(pThis->mpClipper, (f32)pScreen->GetWidth(),
                         (f32)pScreen->GetHeight(), pScreen->GetFovy(),
                         pScreen->GetNearZ(), pScreen->GetFarZ(), scaleX,
                         scaleY, 1.0f, 1.0f);
}

/**
 * @brief Fills the given position, rotation matrix and angle of this actor
 *
 * @param pPos Output position
 * @param pMtx Output rotation matrix
 * @param pAngle Output angle
 */
void Unk803C42A8::unk20(nw4r::math::VEC3* pPos, nw4r::math::MTX33* pMtx,
                        f32* pAngle) {
    pPos->x = mPos.x;
    pPos->y = mPos.y;
    pPos->z = mPos.z;

    *(UnkRow*)&pMtx->m[0][0] = *(UnkRow*)&mRot.m[0][0];
    *(UnkRow*)&pMtx->m[1][0] = *(UnkRow*)&mRot.m[1][0];
    *(UnkRow*)&pMtx->m[2][0] = *(UnkRow*)&mRot.m[2][0];

    *pAngle = mUnk38;
}

/**
 * @brief Unused stub
 */
void Unk803C42A8::unk18() {}

/**
 * @brief Unused stub
 */
void Unk803C42A8::unk14() {}

/**
 * @brief Unused stub
 */
void Unk803C42A8::unk10() {}

/**
 * @brief Destroys the object and frees it when asked to
 */

/**
 * @brief Unused stub
 */
void Unk803C42A8::unk0C() {}

/**
 * @brief Unused stub
 */
void Unk803C42A8::unk1C() {}

/**
 * @brief Destroys the object and frees it when asked to
 */
Unk803C42E0::~Unk803C42E0() {}

/**
 * @brief Unused stub
 */
void Unk803C42E0::unk10() {}

/**
 * @brief Resets the state of this actor to the default pose
 */
void Unk803C42E0::unk14() {
    mPos = lbl_804A4770;
    *(UnkRow*)&mRot.m[0][0] = lbl_804A47AC[0];
    *(UnkRow*)&mRot.m[1][0] = lbl_804A47AC[1];
    *(UnkRow*)&mRot.m[2][0] = lbl_804A47AC[2];

    if (mpOwner->mMode == 1) {
        mRot.m[0][0] = lbl_804C27D8;
        mRot.m[2][2] = lbl_804C27D8;
    }

    mUnk64 = lbl_804C27DC;
    mUnk68 = lbl_804C27DC;
    mUnk6C = lbl_804C27DC;
    mUnk7C = lbl_804A4770;
    mUnk88 = lbl_804C27DC;
    mUnk8C = lbl_804C27DC;

    fn_80229564(this, &mPos, &mRot);

    f32 ratio = lbl_804C27F8;
    f32 len = __fabsf(mRot.m[2][1]);
    if (len > lbl_804C27DC) {
        ratio = mPos.y / len;
    }

    mUnk50.x = mPos.x - mRot.m[2][0] * ratio;
    mUnk50.y = mPos.y - mRot.m[2][1] * ratio;
    mUnk50.z = mPos.z - mRot.m[2][2] * ratio;
}

extern "C" {
extern const f32 lbl_804C27CC;
extern const f32 lbl_804C2808;
void fn_801BDA58(nw4r::math::MTX33* pOut, const nw4r::math::MTX33* pA,
                 const nw4r::math::MTX33* pB, f32 t);
void fn_80228DD8(Unk803C42E0* pThis, nw4r::math::VEC3* pPos,
                 nw4r::math::MTX33* pRot, f32* pAngle);
void fn_80229094(Unk803C42E0* pThis, nw4r::math::VEC3* pPos,
                 nw4r::math::MTX33* pRot, f32* pAngle);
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

        if (mUnk6C < lbl_804C27CC) {
            mUnk6C += lbl_804C2808;
            if (mUnk6C > lbl_804C27CC) {
                mUnk6C = lbl_804C27CC;
            }
        }

        mUnk64 += lbl_804C2804 * (mUnk6C - mUnk64);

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

extern "C" {
extern const f32 lbl_804C27C8;
extern const f32 lbl_804C27D4;
extern const f32 lbl_804C27E0;
extern const f32 lbl_804C27E4;
extern nw4r::math::VEC3 lbl_804A4788;
extern nw4r::math::VEC3 lbl_804A477C;
}

// TODO(fork): 96.43% registers: every instruction is present but the address
// of mPos is materialised later than retail and the paired-single work registers
// are coloured differently.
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

    f32 prevAngle = pPrevious->mUnk38;
    f32 thisAngle = pThis->mUnk38;

    pThis->mUnk68 += lbl_804C27C8;
    if (pThis->mUnk68 > lbl_804C27CC) {
        pThis->mUnk68 = lbl_804C27CC;
    }

    pThis->mUnk6C += pThis->mUnk68;
    if (pThis->mUnk6C > lbl_804C27CC) {
        pThis->mUnk6C = lbl_804C27CC;
    }

    pThis->mUnk64 += lbl_804C27D0 * (pThis->mUnk6C - pThis->mUnk64);
    if (pThis->mUnk64 > lbl_804C27D4) {
        pThis->mUnk70 = 2;
    }

    nw4r::math::VEC3 delta;
    nw4r::math::VEC3Sub(&delta, &pThis->mPos, &pPrevious->mPos);
    f32 dot = nw4r::math::VEC3Dot(&delta,
                                 (nw4r::math::VEC3*)&pPrevious->mRot.m[0][0]);

    f32 row0Scale;
    if (dot >= lbl_804C27DC) {
        row0Scale = lbl_804C27CC;
    } else {
        row0Scale = lbl_804C27D8;
    }
    row0Scale *= lbl_804C27E4;

    nw4r::math::VEC3 posA;
    nw4r::math::VEC3Scale(&posA, (nw4r::math::VEC3*)&pPrevious->mRot.m[1][0],
                          lbl_804C27E0);
    nw4r::math::VEC3 posB;
    nw4r::math::VEC3Scale(&posB, (nw4r::math::VEC3*)&pThis->mRot.m[1][0],
                          row0Scale);
    fn_801BD7E0(pPos, &pPrevious->mPos, &pThis->mPos, &posA, &posB,
                pThis->mUnk64);

    nw4r::math::VEC3 lerp;
    lerp.x = pPrevious->mPos.x + pThis->mUnk64 * (pThis->mPos.x - pPrevious->mPos.x);
    lerp.y = pPrevious->mPos.y + pThis->mUnk64 * (pThis->mPos.y - pPrevious->mPos.y);
    lerp.z = pPrevious->mPos.z + pThis->mUnk64 * (pThis->mPos.z - pPrevious->mPos.z);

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

    f32 angle = lbl_804C27E8 * pThis->mUnk64;
    if (angle > lbl_804C27CC) {
        angle = lbl_804C27CC;
    }

    *pAngle = prevAngle + angle * (thisAngle - prevAngle);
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
        mRot.m[0][0] = lbl_804C27D8;
        mRot.m[2][2] = lbl_804C27D8;
    }

    mUnk78 = lbl_804C27DC;
    mUnk7C = lbl_804A4770;
    mUnk88 = lbl_804C27DC;
    mUnk8C = lbl_804C27DC;
}

/**
 * @brief Switches the actor waiting in the queue to the current one
 */
extern "C" void fn_80228A9C(Unk803C42D0* pObj) {
    s32 index = pObj->mPendingIndex;
    if (index >= 0) {
        Unk803C42A8* pPrevious = pObj->mpCurrent;
        pObj->mCurrentIndex = index;
        pObj->mpPrevious = pPrevious;
        pObj->mpCurrent = pObj->mpActors[index];

        pPrevious->unk18();
        pObj->mpCurrent->unk14();

        pObj->mPendingIndex = -1;
    }

    pObj->mpCurrent->unk10();
}

/**
 * @brief Resets the actor list and the extents of this scene
 */
extern "C" void fn_80228B30(Unk803C42D0* pObj) {
    Unk803C42A8** ppActor = &pObj->mpActors[7];
    do {
        fn_8022852C(*ppActor);
        ppActor--;
    } while (ppActor >= &pObj->mpActors[0]);

    pObj->mCurrentIndex = 0;
    pObj->mpCurrent = pObj->mpActors[pObj->mCurrentIndex];
    pObj->mPendingIndex = 0;
    pObj->mUnk40 = lbl_804C27A4;
    pObj->mUnk48 = lbl_804C27A4;
    pObj->mUnk44 = lbl_804C27A4;
}

/**
 * @brief Sizes the two soft extents of this scene from the current TV mode
 */
extern "C" void fn_80228798(Unk803C42D0* pObj) {
    f32 width = sTVModeWidths__Q23EGG6Screen[sTVMode__Q23EGG6Screen];

    pObj->mUnk44 = lbl_804C27A0 * width;
    pObj->mUnk40 = pObj->mUnk44;
    pObj->mUnk48 = lbl_804C27A4;
}

/**
 * @brief Hands the current actor's transform to the clip test
 *
 * @param pObj Scene
 * @param pVec Reference point of the test
 * @param value Radius of the test
 * @return Whether the test passed
 */
extern "C" bool fn_8022870C(Unk803C42D0* pObj, const nw4r::math::VEC3* pVec,
                            f32 value) {
    Unk803C42A8* pActor = pObj->mpCurrent;

    nw4r::math::MTX34 mtx1;
    nw4r::math::MTX34 mtx2;
    fn_801BE098(&mtx1, &pActor->mPos, &pActor->mRot);
    fn_801BDF7C(&mtx2, &mtx1);

    fn_801BE7C0(pObj->mpClipper, &mtx2, pVec, value);
    return fn_801BE574(pObj->mpClipper, NULL, NULL) == 0;
}

/**
 * @brief Takes the next payload from the list of the given object
 *
 * @param pObj Object
 * @return Next payload, or NULL at the end
 */
static Unk8022A750Data* NextNode(Unk8022A750Obj* pObj) {
    Unk8022A750Node* pNext;
    Unk8022A750List* pList = pObj->mpUnk8->mpList;
    pNext = pList->mpNext;
    if (pNext == NULL) {
        return NULL;
    }

    pList->mpPrev = pNext;
    pList->mpNext = pNext->mpNext;
    return *pNext->ppUnk0;
}

/**
 * @brief Stores a position in every payload of the given object's list
 *
 * @param pObj Object
 * @param pPos Position
 */
extern "C" void fn_8022A750(Unk8022A750Obj* pObj,
                            const nw4r::math::VEC3* pPos) {
    Unk8022A750List* pList = pObj->mpUnk8->mpList;
    pList->mpPrev = NULL;
    pList->mpNext = pList->mpFirst;

    Unk8022A750Data* pData;
    while ((pData = NextNode(pObj)) != NULL) {
        pData->mPos.x = pPos->x;
        pData->mPos.y = pPos->y;
        pData->mPos.z = pPos->z;
    }
}

extern "C" {
extern u32 lbl_804BF678;
extern u32 lbl_804BF67C;
extern const f32 lbl_804C2880;
}

/**
 * @brief Object reached through a payload's 0xC, holding the sound target
 *
 * TODO(fork): placeholder; only the pointer at 0x4 is read.
 */
struct Unk8022A7C0Holder {
    char unk00[0x4]; // at 0x0
    void* mpUnk4;    // at 0x4
};

/**
 * @brief Context reached through Unk8022A7C0Holder, with the target at 0x2C
 *
 * TODO(fork): placeholder; only the pointer at 0x2C is read.
 */
struct Unk8022A7C0Ctx {
    char unk00[0x2C];                 // at 0x0
    class Unk8022A7C0Target* mpTarget; // at 0x2C
};

/**
 * @brief Target whose virtual slots 0x40 and 0x4C fn_8022A7C0 calls
 *
 * TODO(fork): placeholder; the vptr sits at 0x68 after the data, slot 0x40
 * takes a float and slot 0x4C returns a word. Nothing names the class.
 */
class Unk8022A7C0Target {
public:
    char unkData[0x68]; // at 0x0
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38(s32 arg1, s32 arg2, f32 value); // at 0x40
    virtual void unk3C();
    virtual void unk40();
    virtual s32 unk44(s32 arg1, s32 arg2); // at 0x4C
};

/**
 * @brief Starts every sound of the given object's list and then clears them
 *
 * @param pObj Object whose list is walked
 */
extern "C" void fn_8022A7C0(Unk8022A750Obj* pObj) {
    Unk8022A750List* pList = pObj->mpUnk8->mpList;
    pList->mpPrev = NULL;
    pList->mpNext = pList->mpFirst;

    Unk8022A750Data* pData;
    while ((pData = NextNode(pObj)) != NULL) {
        Unk8022A7C0Holder* pHolder = (Unk8022A7C0Holder*)pData->mpUnk0C;
        Unk8022A7C0Ctx* pCtx = (Unk8022A7C0Ctx*)pHolder->mpUnk4;
        Unk8022A7C0Target* pTarget = pCtx->mpTarget;

        s32 value = pTarget->unk44(0, 0);

        lbl_804BF678 = lbl_804BF678 * 0x41C64E6D + 0x3039;
        if (lbl_804BF67C & 1) {
            lbl_804BF67C ^= 0x11020;
        }
        lbl_804BF67C >>= 1;
        u32 bits = lbl_804BF678 ^ lbl_804BF67C;
        s32 rnd = (s32)(bits >> 1) & 0x7FFF;

        f32 frac = (f32)rnd / lbl_804C2880;
        pTarget->unk38(0, 0, (f32)value * frac);
    }

    pList = pObj->mpUnk8->mpList;
    pList->mpPrev = NULL;
    pList->mpNext = pList->mpFirst;

    while ((pData = NextNode(pObj)) != NULL) {
        pData->mUnk1C = 0;
    }
}

// Declarations of data and functions used by fn_80229564
extern "C" {
void fn_801BDDE0(nw4r::math::MTX33* pOut, const nw4r::math::MTX33* pA,
                 const nw4r::math::MTX34* pB);
RPTnsSndEntry* fn_8021BD48(RPTnsSndObject* pObj);
void fn_802233D8(RPTnsSndEntry* pEntry, s32 arg, nw4r::math::VEC3* pVec,
                 s32 arg2);
}

// TODO(fork): 96.31% registers: the body matches retail's 501 instructions,
// but side's initial -1 sits at the top instead of inside the loop, the pInfo
// index branch and a few load/FPR schedules differ.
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

    s32 sideFlag = pOwner->mMode;
    f32 angle = 0.0f;
    s32 side = -1;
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
        if (pSnd0->mUnk30 == 1 || pSnd1->mUnk30 == 1) {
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
    s32 indexA;
    s32 indexB;
    if (sideFlag != 0) {
        indexA = pInfo->mUnk34;
        indexB = pInfo->mUnk2C;
    } else {
        indexA = pInfo->mUnk30;
        indexB = pInfo->mUnk28;
    }

    RPTnsSndObject** ppSnd = lbl_804BF768->mppSndObject;
    if (ppSnd[indexA + 1]->mUnk3C == 0) {
        indexA = indexB;
    }
    if (ppSnd[indexB + 1]->mUnk3C == 0) {
        indexB = indexA;
    }
    pSnd25 = ppSnd[indexB + 1];
    pSnd26 = ppSnd[indexA + 1];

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
        s32 value = (s32)(30.0f * pThis->mUnk8C * pEntry->mUnk1D8);
        fn_802233D8(pEntry, value, &vec, 0);
    }

    if ((pThis->mUnk74 & 4) != 0) {
        f32 rate = pThis->mUnk8C;
        pThis->mUnk7C.x += rate * (vec.x - pThis->mUnk7C.x);
        pThis->mUnk7C.y += rate * (vec.y - pThis->mUnk7C.y);
        pThis->mUnk7C.z += rate * (vec.z - pThis->mUnk7C.z);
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

        pt = pSnd25->mVecs[0];
        pt.y += 6.5f;
        fn_801BE7C0(pThis->mpClipper, &mtxInv, &pt, -6.5f);

        hit56B = false;
        sideB = -1;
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

        pt = pSnd26->mVecs[0];
        pt.y += 6.5f;
        fn_801BE7C0(pThis->mpClipper, &mtxInv, &pt, -6.5f);

        hit56C = false;
        sideC = -1;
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
            if (hit56C && sideC == (sideB ^ 1)) {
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

// TODO(fork): 73.68% registers: the whole statement sequence matches retail
// (frame, spills and PS pairs included), but mwcc numbers the saved registers
// differently from instruction 13 on and does not keep &mPos in saved GPRs
// across the fn_801BD7E0 call the way retail does.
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

    pThis->mUnk68 += lbl_804C27EC;
    if (pThis->mUnk68 > lbl_804C27F0) {
        pThis->mUnk68 = lbl_804C27F0;
    }

    pThis->mUnk6C += pThis->mUnk68;
    if (pThis->mUnk6C > lbl_804C27CC) {
        pThis->mUnk6C = lbl_804C27CC;
    }

    pThis->mUnk64 += lbl_804C27D0 * (pThis->mUnk6C - pThis->mUnk64);


    nw4r::math::VEC3 delta;
    delta.x = pThisPos->x - pPrevPos->x;
    delta.y = pThisPos->y - pPrevPos->y;
    delta.z = pThisPos->z - pPrevPos->z;

    f32 dot = delta.x * pPrevious->mRot.m[0][0] +
              delta.y * pPrevious->mRot.m[0][1] +
              delta.z * pPrevious->mRot.m[0][2];

    f32 row0Scale;
    if (dot >= 0.0f) {
        row0Scale = lbl_804C27CC;
    } else {
        row0Scale = lbl_804C27D8;
    }
    row0Scale *= lbl_804C27F8;

    nw4r::math::VEC3 posA;
    posA.x = pPrevious->mRot.m[1][0] * lbl_804C27F4;
    posA.y = pPrevious->mRot.m[1][1] * lbl_804C27F4;
    posA.z = pPrevious->mRot.m[1][2] * lbl_804C27F4;
    nw4r::math::VEC3 posB;
    posB.x = pThis->mRot.m[0][0] * row0Scale;
    posB.y = pThis->mRot.m[0][1] * row0Scale;
    posB.z = pThis->mRot.m[0][2] * row0Scale;
    fn_801BD7E0(pPos, &pPrevious->mPos, &pThis->mPos, &posA, &posB,
                pThis->mUnk64);

    nw4r::math::VEC3 fromA;
    fromA.x = pPrevious->mPos.x - lbl_804C27FC * pPrevious->mRot.m[2][0];
    fromA.y = pPrevious->mPos.y - lbl_804C27FC * pPrevious->mRot.m[2][1];
    fromA.z = pPrevious->mPos.z - lbl_804C27FC * pPrevious->mRot.m[2][2];
    nw4r::math::VEC3 fromB;
    fromB.x = pThis->mPos.x - lbl_804C27FC * pThis->mRot.m[2][0];
    fromB.y = pThis->mPos.y - lbl_804C27FC * pThis->mRot.m[2][1];
    fromB.z = pThis->mPos.z - lbl_804C27FC * pThis->mRot.m[2][2];

    nw4r::math::VEC3 lerp;
    lerp.x = fromA.x + pThis->mUnk64 * (fromB.x - fromA.x);
    lerp.y = fromA.y + pThis->mUnk64 * (fromB.y - fromA.y);
    lerp.z = fromA.z + pThis->mUnk64 * (fromB.z - fromA.z);

    pRot->m[2][0] = pPos->x - lerp.x;
    pRot->m[2][1] = pPos->y - lerp.y;
    pRot->m[2][2] = pPos->z - lerp.z;

    if (fn_801BE1A8((nw4r::math::VEC3*)&pRot->m[2],
                    (nw4r::math::VEC3*)&pRot->m[2]) == 0) {
        *(UnkRow*)&pRot->m[2][0] = *(UnkRow*)&lbl_804A4794;
    }

    f32 side = pThis->mUnk64 + lbl_804C2800;
    if (side > lbl_804C27CC) {
        side = lbl_804C27CC;
    }

    nw4r::math::VEC3 normal;
    normal.y = lbl_804C27CC;
    normal.z = lbl_804C27DC;
    normal.x = lbl_804C2804 * (side * side - lbl_804C27CC);
    PSVECNormalize((Vec*)&normal, (Vec*)&pRot->m[1]);
    PSVECCrossProduct((Vec*)&pRot->m[1], (Vec*)&pRot->m[2],
                      (Vec*)&pRot->m[0]);
    if (fn_801BE1A8((nw4r::math::VEC3*)&pRot->m[0],
                    (nw4r::math::VEC3*)&pRot->m[0]) == 0) {
        *(UnkRow*)&pRot->m[0][0] = *(UnkRow*)&lbl_804A477C;
    }
    PSVECCrossProduct((Vec*)&pRot->m[2], (Vec*)&pRot->m[0],
                      (Vec*)&pRot->m[1]);

    f32 angle = lbl_804C27E8 * pThis->mUnk64;
    if (angle > lbl_804C27CC) {
        angle = lbl_804C27CC;
    }

    *pAngle = prevAngle + angle * (thisAngle - prevAngle);
}

// ---------------------------------------------------------------------------
// fn_8022A17C: sound selection state for the tennis scene
// ---------------------------------------------------------------------------

extern "C" u32 lbl_804BDDE8;
extern "C" const f32 lbl_804C2870;

/**
 * @brief Manager reached through lbl_804BF768+0x14, as this unit sees it
 *
 * TODO(fork): placeholder; only the mode word at 0x20 is read.
 */
struct Unk8022A17CMgr {
    char unk00[0x20]; // at 0x0
    s32 mMode;        // at 0x20
};

/**
 * @brief Sports context at lbl_804BF768, as this unit sees it
 *
 * TODO(fork): placeholder; only the manager pointer at 0x14 is read.
 */
struct Unk8022A17CCtx {
    char unk00[0x14];       // at 0x0
    Unk8022A17CMgr* mpMgr;  // at 0x14
    char unk18[0x1C - 0x18]; // at 0x18
    void* mpUnk1C;          // at 0x1C
};

/**
 * @brief Sound actor behind fn_8022A17C
 *
 * TODO(fork): placeholder; nothing names the class. Its vptr sits at 0x78
 * after the data, the selection counter at 0x84 and two state words at
 * 0x88/0x8C. Only startSoundById at 0x5C is identified; the slots before it
 * are not recovered.
 */
class Unk8022A17CObj {
public:
    char unk00[0x78]; // at 0x0
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual void unk8C();
    virtual void unk90();
    virtual void unk94();
    virtual void unk98();
    virtual void unk9C();
    virtual void unkA0();
    virtual void unkA4();
    virtual void unkA8();
    virtual void unkAC();
    virtual void unkB0();
    virtual void unkB4();
    virtual void unkB8();
    virtual void unkBC();
    virtual void unkC0();
    virtual void unkC4();
    virtual void unkC8();
    virtual void unkCC();
    virtual void unkD0();
    virtual nw4r::snd::SoundHandle* startSoundById(u32 id, s32 index); // at 0x5C
    char unk7C[0x84 - 0x7C]; // at 0x7C
    s32 mCounter;           // at 0x84
    s32 mState88;           // at 0x88
    s32 mState8C;           // at 0x8C
};

// TODO(fork): 92.32% registers: everything matches but the LCG preamble, where
// the multiplier is built in r0 instead of retail's r6, so the random word lands
// in r6 and the counter in r8 instead of r0.
/**
 * @brief Picks the next sound to play and updates its pan and volume
 *
 * @param pObj Sound selection object
 * @param mode Animation mode (0 to 3)
 * @param kind Which sound group to start (1 = the 0x2C group)
 * @param arg Unused
 * @param value Volume scale
 */
extern "C" void fn_8022A17C(Unk8022A17CObj* pObj, s32 mode, s32 kind,
                            void* arg, f32 value) {
    (void)arg;

    s32 counter = pObj->mCounter;
    s32 sel = 0;

    u32 rnd = lbl_804BDDE8 * 0x19660D + 0x3C6EF35F;
    lbl_804BDDE8 = rnd;
    s32 r = (s32)(rnd >> 16) >> 14;

    if ((counter & 1) == 1) {
        if ((u16)r == 3 && pObj->mState88 == 0 && pObj->mState8C == 0) {
            pObj->mState88 = 1;
            sel = 3;
        } else {
            pObj->mState88 = 0;
            sel = 1;
        }
    } else {
        if ((u16)r == 3 && pObj->mState88 == 0 && pObj->mState8C == 0) {
            pObj->mState8C = 1;
            sel = 2;
        } else {
            pObj->mState8C = 0;
        }
    }
    pObj->mCounter++;

    s32 flag;
    if (((Unk8022A17CCtx*)lbl_804BF768)->mpMgr->mMode == 1) {
        if (mode == 0 || mode == 2) {
            flag = 0;
        } else {
            flag = 1;
        }
    } else {
        flag = 0;
    }

    nw4r::snd::SoundHandle* pHandle;
    if (kind != 1) {
        pHandle = pObj->startSoundById(sel + 0x1C, flag);
        if (pHandle == NULL) {
            return;
        }
    } else {
        pHandle = pObj->startSoundById(sel + 0x2C, flag);
        if (pHandle == NULL) {
            return;
        }
    }

    if (((Unk8022A17CCtx*)lbl_804BF768)->mpMgr->mMode == 1) {
        f32 pan = 0.0f;
        switch (mode) {
        case 0:
            pan = lbl_804C2870;
            break;
        case 1:
            pan = 1.0f;
            break;
        case 2:
            pan = lbl_804C2870;
            break;
        case 3:
            pan = 1.0f;
            break;
        }
        pHandle->SetPan(pan);
    }
    pHandle->SetVolume(value, 0);
}

/**
 * @brief Starts a sound at an index and pans it by the animation mode
 *
 * @param pObj Sound object
 * @param id Sound ID
 * @param mode Animation mode, which also picks the pan
 * @param volume Volume scale
 */
extern "C" void fn_8022A3AC(Unk8022A17CObj* pObj, u32 id, s32 mode,
                            f32 volume) {
    s32 flag;
    if (((Unk8022A17CCtx*)lbl_804BF768)->mpMgr->mMode == 1) {
        if (mode == 0 || mode == 2) {
            flag = 0;
        } else {
            flag = 1;
        }
    } else {
        flag = 0;
    }

    nw4r::snd::SoundHandle* pHandle = pObj->startSoundById(id, flag);
    if (pHandle == NULL) {
        return;
    }

    if (((Unk8022A17CCtx*)lbl_804BF768)->mpMgr->mMode == 1) {
        f32 pan = 0.0f;
        switch (mode) {
        case 0:
            pan = lbl_804C2870;
            break;
        case 1:
            pan = 1.0f;
            break;
        case 2:
            pan = lbl_804C2870;
            break;
        case 3:
            pan = 1.0f;
            break;
        }
        pHandle->SetPan(pan);
    }

    pHandle->SetVolume(volume, 0);
}

/**
 * @brief Starts a sound at an index and pans it by the animation mode
 *
 * @param pObj Sound object
 * @param id Sound ID
 * @param mode Animation mode, which also picks the pan
 * @param volume Volume scale
 */
extern "C" void fn_8022A4E0(Unk8022A17CObj* pObj, u32 id, s32 mode,
                            f32 volume) {
    s32 flag;
    if (((Unk8022A17CCtx*)lbl_804BF768)->mpMgr->mMode == 1) {
        if (mode == 0 || mode == 2) {
            flag = 0;
        } else {
            flag = 1;
        }
    } else {
        flag = 0;
    }

    nw4r::snd::SoundHandle* pHandle = pObj->startSoundById(id, flag);
    if (pHandle == NULL) {
        return;
    }

    if (((Unk8022A17CCtx*)lbl_804BF768)->mpMgr->mMode == 1) {
        f32 pan = 0.0f;
        switch (mode) {
        case 0:
            pan = lbl_804C2870;
            break;
        case 1:
            pan = 1.0f;
            break;
        case 2:
            pan = lbl_804C2870;
            break;
        case 3:
            pan = 1.0f;
            break;
        }
        pHandle->SetPan(pan);
    }

    pHandle->SetVolume(volume, 0);
}

/**
 * @brief Starts a sound at an index, blending its pan around 1.0
 *
 * @param pObj Sound object
 * @param id Sound ID
 * @param mode Animation mode, which also picks the pan
 * @param volume Volume scale
 * @param blend Blend input
 */
extern "C" void fn_8022A614(Unk8022A17CObj* pObj, u32 id, s32 mode, f32 volume,
                            f32 blend) {
    nw4r::snd::SoundHandle* pHandle = pObj->startSoundById(
        id, ((Unk8022A17CCtx*)lbl_804BF768)->mpMgr->mMode == 1 ? mode : 0);
    if (pHandle == NULL) {
        return;
    }

    if (((Unk8022A17CCtx*)lbl_804BF768)->mpMgr->mMode == 1) {
        f32 pan = 0.0f;
        switch (mode) {
        case 0:
            pan = 0.15f * (1.0f + blend) - 1.0f;
            break;
        case 1:
            pan = 0.15f * (1.0f + blend) + 0.7f;
            break;
        }
        pHandle->SetPan(pan);
    }

    pHandle->SetVolume(volume, 0);
}

extern "C" {
extern const f32 lbl_804C2858;
extern const f32 lbl_804C285C;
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
            mUnk8C = lbl_804C27CC;
        } else {
            if (mUnk88 * pEntry->mUnk1C0 <= lbl_804C27DC) {
                mUnk8C = lbl_804C27DC;
            } else {
                mUnk8C += lbl_804C27F0;
                if (mUnk8C > lbl_804C27CC) {
                    mUnk8C = lbl_804C27CC;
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
    fn_801BDA58(&mRot, &mRot, &rot, lbl_804C2804);

    f32 scale;
    if (mUnk74 & 1) {
        f32 blend;
        if (pEntry == NULL) {
            blend = lbl_804C27DC;
            mUnk90 = blend;
        } else {
            blend = mUnk90 + lbl_804C2858 * (pEntry->mUnk1D8 - mUnk90);
            mUnk90 = blend;
        }
        scale = lbl_804C285C * blend + lbl_804C2858;
    } else {
        scale = lbl_804C2858;
    }

    mPos.x += scale * (pos.x - mPos.x);
    mPos.y += scale * (pos.y - mPos.y);
    mPos.z += scale * (pos.z - mPos.z);
}
