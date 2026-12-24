#include <Pack/RPUtility/RPUtlViewClipper.h>
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpCamera.h>

#include <Pack/RPGraphics/RPGrpScreen.h>

#include <Pack/RPGraphics/RPGrpView.h>

#include <Pack/RPAudio/RPTnsSndObject.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022B7D4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023E50C.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80240138.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802434B0.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80248050.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024AB30.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024B734.h>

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
Unk803C42D0::~Unk803C42D0() {}

/**
 * @brief Constructor
 *
 * @param mode Mode stored at 0x4
 */
Unk803C42D0::Unk803C42D0(s32 mode) : mMode(mode), mUnk3C(0) {
    mpCamera = new RPGrpCamera();
    mpCamera->mCameraType = RPGrpCamera::ECameraType_Direct;

    mpActors[0] = mpActor = new Unk803C42E0();
    mpActors[1] = mpUnk54 = new Unk803C4368();
    mpActors[2] = mpUnk58 = new Unk803C4AC0();
    mpActors[3] = mpUnk5C = new Unk803C4B78();
    mpActors[4] = mpUnk60 = new Unk803C4CD8();
    mpActors[5] = mpUnk64 = new Unk80248050();
    mpActors[6] = mpUnk68 = new Unk8024AB30();
    mpActors[7] = mpUnk6C = new Unk803C4F58();

    mCurrentIndex = 0;
    mpCurrent = mpActors[mCurrentIndex];

    Unk803C42A8** pp = &mpActors[7];
    do {
        (*pp)->mpOwner = this;
    } while (--pp >= mpActors);

    mpClipper = new UnkViewClipper();
}

extern "C" {
extern nw4r::math::VEC3 lbl_804A4788;
extern nw4r::math::VEC3 lbl_804A477C;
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
    pObj->mUnk40 = 0.0f;
    pObj->mUnk48 = 0.0f;
    pObj->mUnk44 = 0.0f;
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

// fn_80229564 passes four arguments to the same function, hence the namespace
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

/**
 * @brief Sizes the two soft extents of this scene from the current TV mode
 */
extern "C" void fn_80228798(Unk803C42D0* pObj) {
    f32 width = sTVModeWidths__Q23EGG6Screen[sTVMode__Q23EGG6Screen];

    pObj->mUnk44 = 0.25f * width;
    pObj->mUnk40 = pObj->mUnk44;
    pObj->mUnk48 = 0.0f;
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
