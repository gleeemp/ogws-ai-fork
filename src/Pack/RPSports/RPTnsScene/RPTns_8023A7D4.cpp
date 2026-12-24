#include <Pack/RPSports/RPTnsScene/RPTnsRandom.h>
#include <Pack/RPSports/RPTnsScene.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelMaterial.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023A7D4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023D998.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <cstring>
#include <Pack/RPSports/RPTnsScene/RPTns_8023BD9C.h>

extern "C" {
// Extern Functions
void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pStub, int flags);
void fn_80218998(void* pArg);
void fn_80218AE4(void* pArg);
void fn_80218C28(void* pArg);
void fn_801BE340(void* pArg);
void fn_801BE348(void* pArg);

// Extern Data
extern u8 lbl_803C4990[];      // Virtual function table
f32 lbl_804A60F0[4];
extern Unk8023A7D4Context* lbl_804BF768;

// Extern Functions
void fn_801BC564(void* p1, void* p2, void* p3, f32* p4);
int fn_801BC418(void* p1, void* p2);
int fn_8023A7D4(Unk803C4990* pSelf, f32 a, f32 b, f32 c,
                const nw4r::math::VEC3* pPos, const nw4r::math::VEC3* pDir);
}

class UnkVt8023BBF8 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(int arg);
};

extern "C" void fn_8023BD78(void) {
    lbl_804A60F0[0] = -5.0f;
    lbl_804A60F0[1] = 0.0f;
    lbl_804A60F0[2] = 125.0f;
}

/**
 * @brief Destructor
 *
 * TODO(fork): R13 kept; retail's body inlines the destructors of Unk803C38F8
 * and Unk803C3950 into this one, which leaves three null guards and one call to
 * the RP_DEBUG_STUB_2 destructor. A written-out `~Unk803C49A0()` calls
 * Unk803C38F8's own out-of-line destructor instead (one guard), because
 * RPTns_802178E0 cannot declare that destructor inline without losing the two
 * copies the class emits there: the unit's key function fn_80218C28 has no
 * source yet, so an inline destructor would leave the vtables unemitted.
 */
extern "C" void* fn_8023BD18(Unk803C49A0* pObj, int flags) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
            }
        }
        if (flags > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void fn_80218D2C(void* pArg);
extern u8 lbl_803C49A0[];

/**
 * @brief Constructor
 */
extern "C" void* fn_8023BCD0(Unk803C49A0* pObj) {
    fn_80218D2C(pObj);
    *(void**)pObj = lbl_803C49A0;
    pObj->mpBuffer = (u8*)::operator new[](0xD70);
    return pObj;
}

extern "C" void fn_8023BCCC(void* pArg) {
    fn_80218C28(pArg);
}

/**
 * @brief Resets the trail of the object from its sound object and the shared
 * trail position
 */
extern "C" void fn_8023BC0C(Unk803C49A0* pObj) {
    fn_80218AE4(pObj);
    f32 x = lbl_804A60F0[0];
    pObj->mPos.x = x;
    pObj->mPos.y = lbl_804A60F0[1];
    pObj->mPos.z = lbl_804A60F0[2];

    if (pObj->mpSound->mpUnk38->mUnk14 != 0) {
        pObj->mPos.x = -x;
    }

    pObj->mUnk4C = pObj->mPos;
    TrailEntry* pEntry = &pObj->mTrail[31];
    do {
        pEntry->x = pObj->mPos.x;
        pEntry->y = pObj->mPos.y;
        pEntry->z = pObj->mPos.z;
        pEntry->w = 0.0f;
        pEntry->state = 3;
    } while (--pEntry >= pObj->mTrail);

    pObj->mpTrail = pObj->mTrail;
}

extern "C" void fn_8023BBF8(UnkVt8023BBF8* pObj) {
    pObj->v7(1);
}

/**
 * @brief Saves a copy of the object in its buffer
 */
extern "C" void fn_8023BBE8(Unk803C49A0* pObj) {
    memcpy(pObj->mpBuffer, pObj, 0x35C);
}

/**
 * @brief Reads the saved copy of the object back over itself
 */
extern "C" void fn_8023BBDC(Unk803C49A0* pObj) {
    memcpy(pObj, pObj->mpBuffer, 0x35C);
}

extern "C" void fn_8023BBD8(void* pArg) {
    fn_80218998(pArg);
}

extern "C" void fn_8023BBD4(void* pArg) {
    fn_80218998(pArg);
}

/**
 * @brief Refreshes the trail value of the object from its sound object
 */
extern "C" void fn_8023BB9C(Unk803C49A0* pObj) {
    if (pObj->mUnk2F8 <= 0) {
        pObj->mUnk2E8 = 0.5f;
    } else {
        pObj->mUnk2E8 = 0.0f;
    }
    pObj->mUnk2E8 *= pObj->mpSound->mUnk88;
}

/**
 * @brief Tests the trail value against a limit
 */
extern "C" int fn_8023BB84(Unk803C49A0* pObj, f32* pValue) {
    return pObj->mUnk4C.x > *pValue;
}

/**
 * @brief One entry the model walk of fn_8023B7F0 hands back
 */
struct AnimEntry {
    char unk00[0xC - 0x0];   // at 0x0
    f32 mUnk0C;              // at 0xC
    char unk10[0x14 - 0x10]; // at 0x10
};

extern "C" {
// Extern Functions
void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pStub, int flags);
void fn_80218998(void* pArg);
void fn_80218AE4(void* pArg);
void fn_80218C28(void* pArg);
void fn_801BE340(void* pArg);
void fn_801BE348(void* pArg);

// Extern Data
extern u8 lbl_803C4990[];      // Virtual function table

// Extern Functions
void fn_801BC564(void* p1, void* p2, void* p3, f32* p4);
int fn_801BC418(void* p1, void* p2);
int fn_8023A7D4(Unk803C4990* pSelf, f32 a, f32 b, f32 c,
                const nw4r::math::VEC3* pPos, const nw4r::math::VEC3* pDir);
}

/**
 * @brief Constructs the entry and clears its state block
 */
Unk803C4990::Unk803C4990() {
    f32 zero = 0.0f;
    mUnk5C[0] = zero;
    mUnk5C[1] = zero;
    mUnk5C[2] = zero;
    mUnk5C[3] = zero;
    mUnk5C[4] = zero;
    mUnk5C[5] = zero;
    mUnk5C[6] = zero;
    mUnk5C[7] = zero;
    mUnk5C[8] = zero;
    mUnk5C[9] = zero;
    mUnk5C[10] = zero;
    mUnk5C[11] = zero;
    mUnk5C[12] = zero;
    mUnk5C[13] = zero;
    mUnk5C[14] = zero;
    mUnk5C[15] = zero;
    mUnk5C[16] = zero;
    mUnk5C[17] = zero;
    mpOwner = NULL;
}

/**
 * @brief Destructor
 */
Unk803C4940::~Unk803C4940() {}

/**
 * @brief Destructor
 */
Unk803C494C::~Unk803C494C() {}

/**
 * @brief Destructor
 */
Unk803C4990::~Unk803C4990() {}

extern "C" nw4r::math::VEC3 lbl_804A4770;

/**
 * @brief Accumulates the three trail bounds of the entry from the markers
 *
 * @param pSelf Entry
 * @param scale Scale of the marker direction
 * @param radius Radius of the trail
 * @param spread Spread of the second pass
 * @param pPos Marker position
 * @param pDir Marker direction
 * @return Whether the marker was accepted
 */
// TODO(fork): 98.31% registers: the instruction sequence and the frame match; only the
// float temps of the first block are numbered one register high (the shared zero in f0
// against retail's f8, and the vector pair in f7/f8 against f6/f7).
extern "C" int fn_8023A7D4(Unk803C4990* pSelf, f32 scale, f32 radius,
                           f32 spread, const nw4r::math::VEC3* pPos,
                           const nw4r::math::VEC3* pDir) {
    nw4r::math::VEC3 dirScaled;
    nw4r::math::VEC3 trailAxis;
    nw4r::math::VEC3 delta;
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 q;
    nw4r::math::VEC3 work;
    nw4r::math::VEC3 axis;
    nw4r::math::VEC3 deltaDir;
    nw4r::math::VEC3 cross;

    dirScaled.x = pDir->x * scale;
    dirScaled.y = pDir->y * scale;
    dirScaled.z = pDir->z * scale;

    if (dirScaled.x < pSelf->mUnk5C[0]) {
        pSelf->mUnk5C[0] = dirScaled.x;
    } else if (dirScaled.x > pSelf->mUnk5C[3]) {
        pSelf->mUnk5C[3] = dirScaled.x;
    }
    if (dirScaled.y < pSelf->mUnk5C[1]) {
        pSelf->mUnk5C[1] = dirScaled.y;
    } else if (dirScaled.y > pSelf->mUnk5C[4]) {
        pSelf->mUnk5C[4] = dirScaled.y;
    }
    if (dirScaled.z < pSelf->mUnk5C[2]) {
        pSelf->mUnk5C[2] = dirScaled.z;
    } else if (dirScaled.z > pSelf->mUnk5C[5]) {
        pSelf->mUnk5C[5] = dirScaled.z;
    }

    f32 trailMag = PSVECMag((const Vec*)&pSelf->mUnk50);
    if (trailMag > 0.0f) {
        f32 inv = 1.0f / trailMag;
        trailAxis.x = pSelf->mUnk50.x * inv;
        trailAxis.y = pSelf->mUnk50.y * inv;
        trailAxis.z = pSelf->mUnk50.z * inv;
    } else {
        trailAxis.x = lbl_804A4770.x;
        trailAxis.y = lbl_804A4770.y;
        trailAxis.z = lbl_804A4770.z;
    }

    nw4r::math::VEC3Sub(&delta, pPos,
                        (const nw4r::math::VEC3*)&pSelf->mPos);
    f32 lenSq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    f32 dot = delta.x * trailAxis.x + delta.y * trailAxis.y +
              delta.z * trailAxis.z;
    f32 perpSq = lenSq - dot * dot;
    f32 perp = nw4r::math::FSqrt(perpSq);
    f32 extent = trailMag * perp;

    nw4r::math::VEC3 side = lbl_804A4770;
    PSVECCrossProduct((const Vec*)&trailAxis, (const Vec*)&delta,
                      (Vec*)&side);
    f32 sideMag = PSVECMag((const Vec*)&side);
    if (sideMag == 0.0f) {
        side.x = lbl_804A4770.x;
        side.y = lbl_804A4770.y;
        side.z = lbl_804A4770.z;
    } else {
        f32 inv = extent / sideMag;
        side.x *= inv;
        side.y *= inv;
        side.z *= inv;
    }

    pos.x = pSelf->mVel.x + side.x;
    pos.y = pSelf->mVel.y + side.y;
    pos.z = pSelf->mVel.z + side.z;
    f32 along = -pDir->x * pos.x - pDir->y * pos.y - pDir->z * pos.z;
    if (along <= 0.0f) {
        return 0;
    }

    q.x = pos.x + pDir->x * along;
    q.y = pos.y + pDir->y * along;
    q.z = pos.z + pDir->z * along;
    f32 qMag = PSVECMag((const Vec*)&q);
    f32 qLimit = along * radius;
    if (qMag > qLimit) {
        f32 inv = qLimit / qMag;
        q.x *= inv;
        q.y *= inv;
        q.z *= inv;
    }

    f32 offset = along * (1.0f + spread);
    work.x = pDir->x * offset - q.x;
    work.y = pDir->y * offset - q.y;
    work.z = pDir->z * offset - q.z;
    f32 workMag = PSVECMag((const Vec*)&work);
    if (workMag == 0.0f) {
        return 0;
    }
    f32 invWork = 1.0f / workMag;
    axis.x = work.x * invWork;
    axis.y = work.y * invWork;
    axis.z = work.z * invWork;

    f32 dotAxis = axis.x * delta.x + axis.y * delta.y + axis.z * delta.z;
    f32 axisPerpSq = lenSq - dotAxis * dotAxis;
    f32 axisPerp = nw4r::math::FSqrt(axisPerpSq);
    f32 factor = (50.0f - axisPerp) / 50.0f;
    if (factor < 0.0f) {
        factor = 0.0f;
    }
    dirScaled.x = work.x * factor;
    dirScaled.y = work.y * factor;
    dirScaled.z = work.z * factor;

    if (dirScaled.x < pSelf->mUnk5C[6]) {
        pSelf->mUnk5C[6] = dirScaled.x;
    } else if (dirScaled.x > pSelf->mUnk5C[9]) {
        pSelf->mUnk5C[9] = dirScaled.x;
    }
    if (dirScaled.y < pSelf->mUnk5C[7]) {
        pSelf->mUnk5C[7] = dirScaled.y;
    } else if (dirScaled.y > pSelf->mUnk5C[10]) {
        pSelf->mUnk5C[10] = dirScaled.y;
    }
    if (dirScaled.z < pSelf->mUnk5C[8]) {
        pSelf->mUnk5C[8] = dirScaled.z;
    } else if (dirScaled.z > pSelf->mUnk5C[11]) {
        pSelf->mUnk5C[11] = dirScaled.z;
    }

    work.x -= dirScaled.x;
    work.y -= dirScaled.y;
    work.z -= dirScaled.z;

    f32 deltaMag = nw4r::math::FSqrt(lenSq);
    if (deltaMag == 0.0f) {
        return 1;
    }
    f32 invDelta = 1.0f / deltaMag;
    deltaDir.x = delta.x * invDelta;
    deltaDir.y = delta.y * invDelta;
    deltaDir.z = delta.z * invDelta;

    f32 dotRest = deltaDir.x * work.x + deltaDir.y * work.y +
                  deltaDir.z * work.z;
    work.x = (work.x - deltaDir.x * dotRest) * 2.5f;
    work.y = (work.y - deltaDir.y * dotRest) * 2.5f;
    work.z = (work.z - deltaDir.z * dotRest) * 2.5f;
    f32 workMag2 = PSVECMag((const Vec*)&work);

    PSVECCrossProduct((const Vec*)&delta, (const Vec*)&work, (Vec*)&cross);
    f32 crossMag = PSVECMag((const Vec*)&cross);
    if (crossMag == 0.0f) {
        return 1;
    }
    f32 invCross = workMag2 / crossMag;
    cross.x *= invCross;
    cross.y *= invCross;
    cross.z *= invCross;

    if (cross.x < pSelf->mUnk5C[12]) {
        pSelf->mUnk5C[12] = cross.x;
    } else if (cross.x > pSelf->mUnk5C[15]) {
        pSelf->mUnk5C[15] = cross.x;
    }
    if (cross.y < pSelf->mUnk5C[13]) {
        pSelf->mUnk5C[13] = cross.y;
    } else if (cross.y > pSelf->mUnk5C[16]) {
        pSelf->mUnk5C[16] = cross.y;
    }
    if (cross.z < pSelf->mUnk5C[14]) {
        pSelf->mUnk5C[14] = cross.z;
    } else if (cross.z > pSelf->mUnk5C[17]) {
        pSelf->mUnk5C[17] = cross.z;
    }
    return 1;
}

// Extern Data for fn_8023AE4C
extern "C" nw4r::math::VEC3 lbl_804A4770;
extern "C" f32 lbl_804A477C[3];
extern "C" f32 lbl_804A4788[3];
extern "C" nw4r::math::VEC3 lbl_804A4794;
extern "C" nw4r::math::MTX33 lbl_804A47AC;

/**
 * @brief Resets the trail entry and picks a direction from the shared table
 *
 * @param pSelf Entry
 * @param pPos Position of the entry
 */
// TODO(fork): 97.25% registers: the table switch and row copies match; in the setup block
// retail holds the three position values in f2/f1/f0 and copies the shared vector with f0/f4,
// ours holds them in f2/f3/f4 and copies it with f0/f1.
extern "C" void fn_8023AE4C(Unk803C4990* pSelf, f32* pPos) {
    f32 one = 1.0f;
    f32 x = pPos[0];
    f32 y = pPos[1];
    f32 z = pPos[2];

    pSelf->mPos.x = lbl_804A4770.x;
    pSelf->mPos.y = lbl_804A4770.y;
    pSelf->mPos.z = lbl_804A4770.z;
    pSelf->mVel.x = lbl_804A4770.x;
    pSelf->mVel.y = lbl_804A4770.y;
    pSelf->mVel.z = lbl_804A4770.z;
    *(Unk8023AE4CRow*)&pSelf->mUnk2C._00 =
        *(Unk8023AE4CRow*)&lbl_804A47AC._00;
    *(Unk8023AE4CRow*)&pSelf->mUnk2C._10 =
        *(Unk8023AE4CRow*)&lbl_804A47AC._10;
    *(Unk8023AE4CRow*)&pSelf->mUnk2C._20 =
        *(Unk8023AE4CRow*)&lbl_804A47AC._20;
    pSelf->mUnk50.x = lbl_804A4770.x;
    pSelf->mUnk50.y = lbl_804A4770.y;
    pSelf->mUnk50.z = lbl_804A4770.z;
    pSelf->mUnk0C = one;
    pSelf->mUnk10 = one;
    pSelf->mState = 0;
    pSelf->mPos.x = x;
    pSelf->mPos.y = y;
    pSelf->mPos.z = z;

    switch (RPTnsRandom::getS32(6)) {
    case 0:
        pSelf->mUnk2C._00 = lbl_804A4788[0];
        pSelf->mUnk2C._01 = lbl_804A4788[1];
        pSelf->mUnk2C._02 = lbl_804A4788[2];
        pSelf->mUnk2C._10 = lbl_804A4794.x;
        pSelf->mUnk2C._11 = lbl_804A4794.y;
        pSelf->mUnk2C._12 = lbl_804A4794.z;
        pSelf->mUnk2C._20 = lbl_804A477C[0];
        pSelf->mUnk2C._21 = lbl_804A477C[1];
        pSelf->mUnk2C._22 = lbl_804A477C[2];
        break;
    case 1:
        *(Unk8023AE4CRow*)&pSelf->mUnk2C._00 =
            *(Unk8023AE4CRow*)&lbl_804A47AC._00;
        *(Unk8023AE4CRow*)&pSelf->mUnk2C._10 =
            *(Unk8023AE4CRow*)&lbl_804A47AC._10;
        *(Unk8023AE4CRow*)&pSelf->mUnk2C._20 =
            *(Unk8023AE4CRow*)&lbl_804A47AC._20;
        break;
    case 2:
        pSelf->mUnk2C._00 = lbl_804A4794.x;
        pSelf->mUnk2C._01 = lbl_804A4794.y;
        pSelf->mUnk2C._02 = lbl_804A4794.z;
        pSelf->mUnk2C._10 = lbl_804A477C[0];
        pSelf->mUnk2C._11 = lbl_804A477C[1];
        pSelf->mUnk2C._12 = lbl_804A477C[2];
        pSelf->mUnk2C._20 = lbl_804A4788[0];
        pSelf->mUnk2C._21 = lbl_804A4788[1];
        pSelf->mUnk2C._22 = lbl_804A4788[2];
        break;
    case 3:
        nw4r::math::VEC3Scale((nw4r::math::VEC3*)&pSelf->mUnk2C._00,
                              &lbl_804A4794, -1.0f);
        pSelf->mUnk2C._10 = lbl_804A4788[0];
        pSelf->mUnk2C._11 = lbl_804A4788[1];
        pSelf->mUnk2C._12 = lbl_804A4788[2];
        pSelf->mUnk2C._20 = lbl_804A477C[0];
        pSelf->mUnk2C._21 = lbl_804A477C[1];
        pSelf->mUnk2C._22 = lbl_804A477C[2];
        break;
    case 4:
        nw4r::math::VEC3Scale((nw4r::math::VEC3*)&pSelf->mUnk2C._00,
                              (const nw4r::math::VEC3*)lbl_804A477C, -1.0f);
        pSelf->mUnk2C._10 = lbl_804A4788[0];
        pSelf->mUnk2C._11 = lbl_804A4788[1];
        pSelf->mUnk2C._12 = lbl_804A4788[2];
        nw4r::math::VEC3Scale((nw4r::math::VEC3*)&pSelf->mUnk2C._20,
                              &lbl_804A4794, -1.0f);
        break;
    case 5:
        pSelf->mUnk2C._00 = lbl_804A477C[0];
        pSelf->mUnk2C._01 = lbl_804A477C[1];
        pSelf->mUnk2C._02 = lbl_804A477C[2];
        nw4r::math::VEC3Scale((nw4r::math::VEC3*)&pSelf->mUnk2C._10,
                              &lbl_804A4794, -1.0f);
        pSelf->mUnk2C._20 = lbl_804A4788[0];
        pSelf->mUnk2C._21 = lbl_804A4788[1];
        pSelf->mUnk2C._22 = lbl_804A4788[2];
        break;
    }
}

// Extern Functions
extern "C" void fn_801BE004(void* pMtx, void* pPos, void* pBasis, void* pScale);

// Extern Data
extern u8 lbl_804C2BA0[4];
extern u8 lbl_804C2BA4[4];

/**
 * @brief Draws the blended display list of this unit
 */
extern "C" void fn_8023B1F0(Unk803C4990* pObj, void* pList, u32 size) {
    GXColor color;
    f32 vec[3];
    f32 mtx[12];
    f32 inv;
    f32 alpha;

    if (pObj->mState != 1) {
        return;
    }

    inv = 1.0f - pObj->mUnk0C;

    color.r = lbl_804C2BA0[0] * pObj->mUnk0C + lbl_804C2BA4[0] * inv;
    color.g = lbl_804C2BA0[1] * pObj->mUnk0C + lbl_804C2BA4[1] * inv;
    color.b = lbl_804C2BA0[2] * pObj->mUnk0C + lbl_804C2BA4[2] * inv;
    alpha = lbl_804C2BA0[3] * pObj->mUnk0C + lbl_804C2BA4[3] * inv;
    color.a = pObj->mUnk10 * alpha;

    vec[0] = 4.0f;
    vec[1] = 4.0f;
    vec[2] = 4.0f;

    fn_801BE004(mtx, &pObj->mPos, pObj->mUnk2C.a, vec);
    PSMTXConcat((const f32 (*)[4])fn_801BD5DC(), (f32 (*)[4])mtx,
                (f32 (*)[4])mtx);
    GXLoadPosMtxImm((const f32 (*)[4])mtx, 0);
    GXLoadNrmMtxImm((const f32 (*)[4])mtx, 0);
    GXSetChanMatColor(GX_COLOR0A0, color);
    GXCallDisplayList(pList, size);
}

/**
 * @brief Draws the blended display list of this unit
 */
extern "C" void fn_8023B3A8(Unk803C4990* pObj, void* pList, u32 size) {
    GXColor color;
    f32 vec[3];
    f32 mtx[12];
    f32 scale;
    f32 inv;

    if (pObj->mState != 0) {
        return;
    }

    scale = pObj->mUnk0C;
    inv = 1.0f - scale;

    color.r = lbl_804C2BA0[0] * scale + lbl_804C2BA4[0] * inv;
    color.g = lbl_804C2BA0[1] * scale + lbl_804C2BA4[1] * inv;
    color.b = lbl_804C2BA0[2] * scale + lbl_804C2BA4[2] * inv;
    color.a = 0;

    vec[0] = 4.0f;
    vec[1] = 4.0f;
    vec[2] = 4.0f;

    fn_801BE004(mtx, &pObj->mPos, pObj->mUnk2C.a, vec);
    PSMTXConcat((const f32 (*)[4])fn_801BD5DC(), (f32 (*)[4])mtx,
                (f32 (*)[4])mtx);
    GXLoadPosMtxImm((const f32 (*)[4])mtx, 0);
    GXLoadNrmMtxImm((const f32 (*)[4])mtx, 0);
    GXSetChanMatColor(GX_COLOR0A0, color);
    GXCallDisplayList(pList, size);
}
extern "C" int fn_801BE1A8(void* pDst, void* pSrc);

/**
 * @brief Object whose position the trail test reads
 *
 * TODO(fork): placeholder name and layout; nothing names the class.
 */
struct Unk8023B52CArg {
    //! Gets the value at mUnk1D8
    f32 GetUnk1D8() const {
        return mUnk1D8;
    }

    u8 pad_00[0x8];          // at 0x0
    nw4r::math::VEC3 mPos;   // at 0x8
    u8 pad_14[0x1D8 - 0x14]; // at 0x14
    f32 mUnk1D8;            // at 0x1D8
};

extern u8 lbl_8038B9F0[];
extern "C" nw4r::math::VEC3 lbl_804A4770;
extern "C" nw4r::math::VEC3 lbl_804A4794;

// TODO(fork): 96.21% registers: the capsule and trail math match; the FPR allocation of the t block and the fallback vector store order still differ.
extern "C" s32 fn_8023B52C(Unk803C4990* pSelf, Unk8023B52CArg* pA,
                           s32 arg2) {
    if (pSelf->mState != 0) {
        return 0;
    }

    f32 dx = pSelf->mPos.x - pA->mPos.x;
    f32 dy = pSelf->mPos.y - pA->mPos.y;
    f32 f29 = 20.0f * pA->GetUnk1D8() + 20.0f;
    f32 vec[4];

    f32 len = nw4r::math::FSqrt(dx * dx + dy * dy);
    f32 ratio = len / f29;
    if (ratio >= 1.0f) {
        ratio = 1.0f;
    }

    f32 unk0C = pSelf->GetUnk0C();
    f32 t = 1.0f - ratio;
    t = t * t;
    t = t * t;
    pSelf->mPos.z = -2.0f - 4.0f * (1.0f - unk0C);
    f32 a = 0.7f * pA->GetUnk1D8();
    t = t * a;
    pSelf->mUnk0C = unk0C - t;

    if (arg2 == 0 && !(pSelf->GetUnk0C() < 0.0f)) {
        return 0;
    }

    pSelf->mState = 1;
    pSelf->mUnk0C = 0.0f;

    vec[0] = dx;
    vec[1] = dy;
    vec[2] = -6.0f;

    if (!fn_801BE1A8((nw4r::math::VEC3*)vec, (nw4r::math::VEC3*)vec)) {
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = -1.0f;
    }

    f32 lenXY = vec[1] * vec[1] + vec[0] * vec[0];
    f32 scale;
    f32 scale2;
    if (0.0f == lenXY) {
        scale = 0.5f;
        scale2 = 0.05f;
    } else {
        f32 p = pA->GetUnk1D8();
        f32 t2 = p * p / lenXY;
        scale = 0.2f * t2;
        if (scale > 0.5f) {
            scale = 0.5f;
        }
        scale2 = 0.01f * t2;
        if (scale2 > 0.05f) {
            scale2 = 0.05f;
        }
    }

    pSelf->mVel.x = vec[0] * scale;
    pSelf->mVel.y = vec[1] * scale;
    pSelf->mVel.z = vec[2] * scale;

    PSVECCrossProduct((const Vec*)&pSelf->mVel, (const Vec*)&lbl_804A4794,
                      (Vec*)&pSelf->mUnk50);

    if (!fn_801BE1A8(&pSelf->mUnk50, &pSelf->mUnk50)) {
        pSelf->mUnk50.x = lbl_804A4770.x;
        pSelf->mUnk50.y = lbl_804A4770.y;
        pSelf->mUnk50.z = lbl_804A4770.z;
    } else {
        nw4r::math::VEC3Scale((nw4r::math::VEC3*)&pSelf->mUnk50,
                              (const nw4r::math::VEC3*)&pSelf->mUnk50, scale2);
    }

    RPSysEffect effect((const char*)(lbl_8038B9F0 + 0xE), 0, 0);
    effect.create();
    effect.setPos(*(nw4r::math::VEC3*)&pSelf->mPos);
    effect.update();

    return 1;
}

extern "C" void fn_8023B7F0(Unk803C4990* pObj) {
    if (pObj->mState != 1) {
        return;
    }

    struct {
        f32 vec[3];      // at 0x0
        f32 pad;         // at 0xC
        AnimEntry entry; // at 0x10
        f32 out;         // at 0x24
    } local;
    Unk8023A7D4Context* pCtx = lbl_804BF768;
    void* pModel = pCtx->mpScene->mpRecord->mpModel;

    local.vec[0] = 4.0f;
    local.vec[1] = 4.0f;
    local.vec[2] = 4.0f;

    fn_801BC564(pModel, &pObj->mPos, pObj->mUnk2C.a, local.vec);

    // The call goes through a function pointer because fn_8023A7D4 is still a
    // stub in this unit and MWCC would otherwise inline it away.
    while (fn_801BC418(pModel, &local.entry)) {
        ((void (*)(Unk803C4990*, f32, f32, f32, f32*, void*))fn_8023A7D4)(
            pObj, local.entry.mUnk0C, 0.5f, 0.1f, &local.out,
            &local.entry);
    }
}

// Extern Functions
extern "C" void fn_801BD990(nw4r::math::VEC3* pOut, f32* pA,
                            nw4r::math::_VEC3* pB);
extern "C" void fn_801BDDE0(f32* pOut, f32* pA, nw4r::math::MTX34* pB);

extern "C" void fn_8023B894(Unk803C4990* pObj) {
    if (pObj->mState != 1) {
        return;
    }

    f32 scale = 0.9985f;
    pObj->mVel.x *= scale;
    pObj->mVel.y *= scale;
    pObj->mVel.z *= scale;
    pObj->mUnk50.x *= scale;
    pObj->mUnk50.y *= scale;
    pObj->mUnk50.z *= scale;
    pObj->mVel.y += -0.005f;
    pObj->mPos.x += pObj->mVel.x;
    pObj->mPos.y += pObj->mVel.y;
    pObj->mPos.z += pObj->mVel.z;

    f32 mag = PSVECMag((Vec*)&pObj->mUnk50);
    if (mag > 0.0f) {
        nw4r::math::VEC3 axis;
        nw4r::math::MTX34 mtx;
        fn_801BD990(&axis, pObj->mUnk2C.a, &pObj->mUnk50);
        MTX34RotAxisFIdx(&mtx, &axis, 40.743664f * mag);
        fn_801BDDE0(pObj->mUnk2C.a, pObj->mUnk2C.a, &mtx);
    }

    f32 zero = 0.0f;
    pObj->mUnk5C[2] = zero;
    pObj->mUnk5C[1] = zero;
    pObj->mUnk5C[0] = zero;
    pObj->mUnk5C[5] = zero;
    pObj->mUnk5C[4] = zero;
    pObj->mUnk5C[3] = zero;
    pObj->mUnk5C[8] = zero;
    pObj->mUnk5C[7] = zero;
    pObj->mUnk5C[6] = zero;
    pObj->mUnk5C[11] = zero;
    pObj->mUnk5C[10] = zero;
    pObj->mUnk5C[9] = zero;
    pObj->mUnk5C[14] = zero;
    pObj->mUnk5C[13] = zero;
    pObj->mUnk5C[12] = zero;
    pObj->mUnk5C[17] = zero;
    pObj->mUnk5C[16] = zero;
    pObj->mUnk5C[15] = zero;
}

// Extern Functions
extern "C" int fn_801BE1A8(void* pDst, void* pSrc);

// Extern Data
extern f32 lbl_804A4788[3];
