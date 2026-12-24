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
 * @brief Constructor
 * @return Object
 */
Unk803C42A8::Unk803C42A8() {
    mPos.x = lbl_804A4770.x;
    mPos.y = lbl_804A4770.y;
    mPos.z = lbl_804A4770.z;

    *(UnkRow*)&mRot.m[0][0] = lbl_804A47AC[0];
    *(UnkRow*)&mRot.m[1][0] = lbl_804A47AC[1];
    *(UnkRow*)&mRot.m[2][0] = lbl_804A47AC[2];

    mpUnk40 = &lbl_804A4770;
    mpOwner = NULL;

    mUnk38 = 30.0f;
    mUnk3C = 10.0f;
    mUnk44 = lbl_804A4770;
    mUnk50 = lbl_804A4770;
    mUnk5C = 0.0f;
}

/**
 * @brief Unused stub
 */
void Unk803C42A8::unk0C() {}
extern "C" void fn_8022852C(Unk803C42A8* pObj) {
    pObj->unk0C();
}

/**
 * @brief Unused stub
 */
void Unk803C42A8::unk1C() {}
extern "C" void fn_80228518(Unk803C42A8* pObj) {
    pObj->unk1C();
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

    if (0.0f == len) {
        *pOutYaw = 0.0f;
        *pOutPitch = 0.0f;
        return;
    }

    z /= len;
    if (z > 1.0f) {
        z = 1.0f;
    } else if (z < -1.0f) {
        z = -1.0f;
    }

    f32 yaw = 57.29578f * (f32)acos(z);
    *pOutYaw = yaw;
    if (x <= 0.0f) {
        *pOutYaw = -yaw;
    }

    f32 pitch = pObj->mRot._21;
    if (pitch > 1.0f) {
        pitch = 1.0f;
    } else if (pitch < -1.0f) {
        pitch = -1.0f;
    }

    *pOutPitch = -(57.29578f * (f32)asin(pitch));
}

// fabricated: retail keeps the asin result in a temp FPR before multiplying,
// which an inline conversion produces and a plain expression does not.
static inline f32 ToDegrees(f32 rad) {
    return rad * lbl_804C1A24;
}

/**
 * @brief Projects a direction onto a basis and returns two angles of it
 *
 * @param pVec Direction to project
 * @param pBasis Orthonormal basis, rows 0..2
 * @param pOut1 Receives the negated pitch angle in degrees
 * @param pOut2 Receives the yaw angle in degrees
 */
extern "C" void fn_802281FC(void*, const nw4r::math::VEC3* pVec,
                           const nw4r::math::MTX33* pBasis, f32* pOut1,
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

extern "C" {
extern nw4r::math::VEC3 lbl_804A4788;
extern nw4r::math::VEC3 lbl_804A477C;
}
