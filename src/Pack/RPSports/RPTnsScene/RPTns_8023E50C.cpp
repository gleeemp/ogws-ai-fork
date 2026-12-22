#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023E50C.h>

#include <revolution/MTX.h>
#include <nw4r/math/math_types.h>

// Extern Functions
extern "C" void fn_8023E094(void* pObj);
extern "C" void fn_8023E0F0(void* pObj);
extern "C" void fn_80228540(void* pObj);
extern "C" void* fn_8022C5C0(void* pObj);
extern "C" int fn_801BE1A8(void* pDst, void* pSrc);
extern "C" void fn_802281FC(void* pObj, void* p1, void* p2, void* p3, void* p4);

// Extern Data
extern "C" nw4r::math::MTX33 lbl_804A47AC;

extern "C" void* lbl_803C4AC0[];
f32 lbl_804A6100[3];
f32 lbl_804A610C[3];
extern "C" f32 lbl_804A4770[3];
extern "C" Unk804BF768* lbl_804BF768;
extern "C" f32 lbl_804A4788[3];
extern "C" f32 lbl_804A477C[3];

extern "C" void fn_801BDA58(nw4r::math::MTX33* pOut,
                            const nw4r::math::MTX33* pA,
                            const nw4r::math::MTX33* pB, f32 t);

/**
 * @brief Object written by fn_8023EF1C, as this unit sees it
 *
 * TODO(fork): placeholder; the sound units hand fn_8023EF1C the object at
 * 0x1E8 of the sound context, and nothing in the binary names its class. It is
 * not Unk803C4AC0: every access to its 0xA0 in this unit is a float.
 */
struct Unk8023EF1CObj {
    char unk00[0xA0 - 0x0]; // at 0x0
    u32 mValue;            // at 0xA0
};

extern "C" void fn_801BD990(nw4r::math::VEC3* pOut, f32* pA, f32* pB);
extern "C" void fn_801BDDE0(f32* pOut, f32* pA, nw4r::math::MTX34* pB);
extern "C" f32 lbl_804C2CE8;

/**
 * @brief Object with two vectors, a matrix and an axis
 */
struct Unk8023E738 {
    f32 mPos[3];  // at 0x0
    f32 mDir[3];  // at 0xC
    f32 mMtx[9];  // at 0x18
    f32 mAxis[3]; // at 0x3C
};

extern "C" f32 lbl_804A4794[3];

/**
 * @brief Entry of the animation array fn_8023D998 walks, as this unit sees it
 *
 * TODO(fork): placeholder; RPTns_8023D998 models the same 0x4C-byte entry with
 * its position at 0x0 and an id at 0x48. This unit writes the two vectors at
 * 0xC and 0x3C of it.
 */
struct Unk8023E50CEntry {
    nw4r::math::VEC3 mPos;    // at 0x0
    f32 mUnk0C;              // at 0xC
    f32 mUnk10;              // at 0x10
    f32 mUnk14;              // at 0x14
    char unk18[0x3C - 0x18];  // at 0x18
    f32 mUnk3C;              // at 0x3C
    f32 mUnk40;              // at 0x40
    f32 mUnk44;              // at 0x44
    char unk48[0x4C - 0x48];  // at 0x48
};

extern "C" f32 lbl_804A4794[3];

extern "C" void fn_8023EF1C(Unk8023EF1CObj* pObj, u32 value) {
    pObj->mValue = value;
}

Unk803C4AC0::~Unk803C4AC0() {}

extern "C" void* fn_8023EE84(u8* pObj) {
    fn_80228540(pObj);
    *(void**)pObj = lbl_803C4AC0;
    return pObj;
}

void Unk803C4AC0::unk0C() {
    mPos.x = lbl_804A4770[0];
    mPos.y = lbl_804A4770[1];
    mPos.z = lbl_804A4770[2];

    *(Unk8023E50CMtx*)&mBasis = *(Unk8023E50CMtx*)&mRot =
        *(Unk8023E50CMtx*)&lbl_804A47AC;

    mUnk38 = 30.0f;
    mpTarget = NULL;
}

void Unk803C4AC0::unk14() {
    if (mpTarget == NULL) {
        mpTarget = (Unk8023E50CTarget*)fn_8022C5C0(lbl_804BF768->mpUnk1C);
    }

    Unk803C42A8* pPrev = mpOwner->mpPrevious;
    mPos.x = pPrev->mPos.x;
    mPos.y = pPrev->mPos.y;
    mPos.z = pPrev->mPos.z;

    // The binary copies the 0x24-byte matrix one 12-byte row at a time; a
    // MTX33 is a single 9-word union and copies flat, so the copy goes
    // through the row view (Unk8023E50CMtx).
    *(Unk8023E50CMtx*)&mRot = *(Unk8023E50CMtx*)&mpOwner->mpPrevious->mRot;
    mUnk38 = mpOwner->mpPrevious->mUnk38;

    mUnkA0 = mUnk9C = mUnk98 = 0.0f;

    mBasis.m[1][0] = lbl_804A4788[0];
    mBasis.m[1][1] = lbl_804A4788[1];
    mBasis.m[1][2] = lbl_804A4788[2];

    PSVECCrossProduct((Vec*)&mBasis.m[1], (Vec*)&mRot.m[2], (Vec*)&mBasis.m[0]);
    if (fn_801BE1A8(&mBasis.m[0], &mBasis.m[0]) == 0) {
        mBasis.m[0][0] = lbl_804A477C[0];
        mBasis.m[0][1] = lbl_804A477C[1];
        mBasis.m[0][2] = lbl_804A477C[2];
    }
    PSVECCrossProduct((Vec*)&mBasis.m[0], (Vec*)&mBasis.m[1], (Vec*)&mBasis.m[2]);

    fn_802281FC(this, &mRot.m[2], &mBasis.m[0], &mUnk88, &mUnk8C);

    mUnk90 = mUnk88;
    mUnk94 = mUnk8C;
}

void Unk803C4AC0::unk18() {
    mpTarget = NULL;
}

void Unk803C4AC0::unk10() {}

// TODO(fork): 99.27% registers: the instruction stream is retail's, but the allocator cycles four FPRs one
// place off (retail y=f7, k=f4, x-x0=f5, y0=f2; ours y=f4, k=f5, x-x0=f2, y0=f7).
extern "C" void fn_8023EA2C(Unk803C4AC0* pObj) {
    nw4r::math::VEC3 dir;
    f32 angle1;
    f32 angle2;
    Unk8023E50CTarget* pTarget = pObj->mpTarget;

    dir.x = pObj->mPos.x - pTarget->mPos.x;
    dir.y = pObj->mPos.y - pTarget->mPos.y;
    dir.z = pObj->mPos.z - pTarget->mPos.z;

    f32 mag = PSVECMag((Vec*)&dir);
    if (0.0f == mag) {
        dir.x = lbl_804A4794[0];
        dir.y = lbl_804A4794[1];
        dir.z = lbl_804A4794[2];
    } else {
        f32 scale = 1.0f / mag;
        dir.x *= scale;
        dir.y *= scale;
        dir.z *= scale;
    }

    fn_802281FC(pObj, &dir, &pObj->mBasis, &angle1, &angle2);

    f32 x = pObj->mUnk90;
    f32 y = pObj->mUnk94;
    if (x > 2.0f + angle1) {
        x = 2.0f + angle1;
    } else if (x < angle1 - 2.0f) {
        x = angle1 - 2.0f;
    }
    if (y > 2.0f + angle2) {
        y = 2.0f + angle2;
    } else if (y < angle2 - 2.0f) {
        y = angle2 - 2.0f;
    }
    if (x > 8.0f + pObj->mUnk88) {
        x = 8.0f + pObj->mUnk88;
    } else if (x < pObj->mUnk88 - 8.0f) {
        x = pObj->mUnk88 - 8.0f;
    }
    if (y > 10.0f + pObj->mUnk8C) {
        y = 10.0f + pObj->mUnk8C;
    } else if (y < pObj->mUnk8C - 10.0f) {
        y = pObj->mUnk8C - 10.0f;
    }

    f32 k = 0.1f;
    f32 x0 = pObj->mUnk90;
    f32 y0 = pObj->mUnk94;
    f32 nx = k * (x - x0) + x0;
    f32 ny = k * (y - y0) + y0;
    f32 angX = 0.7111111f * nx;
    f32 angY = 0.7111111f * ny;
    pObj->mUnk90 = nx;
    pObj->mUnk94 = ny;

    nw4r::math::MTX34 mtx;
    MTX34RotXYZFIdx(&mtx, angX, angY, 0.0f);
    fn_801BDDE0(pObj->mRot.a, pObj->mBasis.a, &mtx);

    if (0.0f == mag) {
        pObj->mUnk38 = 30.0f;
    } else {
        pObj->mUnk38 = 4500.0f / mag;
    }
    if (pObj->mUnk38 < 15.0f) {
        pObj->mUnk38 = 15.0f;
    } else if (pObj->mUnk38 > 30.0f) {
        pObj->mUnk38 = 30.0f;
    }
}

/**
 * @brief Fills the given position, rotation matrix and angle with this actor's,
 * blended from the previously shown actor by the blend weight
 *
 * @param pPos Position to fill
 * @param pMtx Rotation matrix to fill
 * @param pAngle Angle to fill
 */
void Unk803C4AC0::unk20(nw4r::math::VEC3* pPos, nw4r::math::MTX33* pMtx,
                        f32* pAngle) {
    nw4r::math::MTX33* pSelfRot = &mRot;
    Unk803C42A8* pPrev = mpOwner->mpPrevious;
    const nw4r::math::MTX33* pPrevRot = &pPrev->mRot;
    f32 prevAngle = pPrev->mUnk38;
    f32 angle = mUnk38;

    // The blend weight climbs a step per frame while it is below its cap and stops there
    if (mUnkA0 < 1.0f) {
        mUnkA0 += 0.075f;
        if (mUnkA0 > 1.0f) {
            mUnkA0 = 1.0f;
        }
    }

    mUnk98 = 0.15f * (mUnkA0 - mUnk98) + mUnk98;

    nw4r::math::VEC3Lerp(pPos, &pPrev->mPos, &mPos, mUnk98);
    fn_801BDA58(pMtx, pPrevRot, pSelfRot, mUnk98);
    *pAngle = mUnk98 * (angle - prevAngle) + prevAngle;
}

extern "C" void fn_8023E92C(u8* pObj) {
    fn_8023E094(pObj - 0x44);
}

extern "C" void fn_8023E924(u8* pObj) {
    fn_8023E0F0(pObj - 0x44);
}

extern "C" void fn_8023E8EC(void) {
    lbl_804A6100[0] = 0.0f;
    lbl_804A6100[1] = 0.0f;
    lbl_804A6100[2] = 0.05f;
    lbl_804A610C[0] = 0.5f;
    lbl_804A610C[1] = 0.5f;
    lbl_804A610C[2] = 0.0f;
}

Unk803C4A4C::~Unk803C4A4C() {}

Unk803C4A40::~Unk803C4A40() {}

extern "C" void fn_8023E834(void) {}

extern "C" void fn_8023E738(Unk8023E738* pObj) {
    f32 scale = 0.9985f;
    pObj->mDir[0] *= scale;
    pObj->mDir[1] *= scale;
    pObj->mDir[2] *= scale;
    pObj->mAxis[0] *= scale;
    pObj->mAxis[1] *= scale;
    pObj->mAxis[2] *= scale;
    pObj->mDir[1] += -0.006f;
    pObj->mPos[0] += pObj->mDir[0];
    pObj->mPos[1] += pObj->mDir[1];
    pObj->mPos[2] += pObj->mDir[2];

    f32 mag = PSVECMag((Vec*)pObj->mAxis);
    if (mag > 0.0f) {
        nw4r::math::VEC3 axis;
        nw4r::math::MTX34 mtx;
        fn_801BD990(&axis, pObj->mMtx, pObj->mAxis);
        MTX34RotAxisFIdx(&mtx, &axis, lbl_804C2CE8 * mag);
        fn_801BDDE0(pObj->mMtx, pObj->mMtx, &mtx);
    }
}

// TODO(fork): 97.63% registers: the zero constant is reloaded per store, the dx/dy temporaries land in
// different FPRs than retail, and the fmadds/stores order around the cross product differs.
extern "C" void fn_8023E50C(Unk8023E50CEntry* pEntry, RPTnsSndEntry* pSndEntry) {
    f32 f31;
    f32 f30;
    nw4r::math::VEC3 dir;
    nw4r::math::VEC3 cross;

    dir.x = pEntry->mPos.x - pSndEntry->mVec08.x;
    dir.y = pEntry->mPos.y - pSndEntry->mVec08.y;
    dir.z = 0.0f;

    f32 len = nw4r::math::FSqrt(dir.x * dir.x + dir.y * dir.y);
    if (0.0f == len) {
        pEntry->mUnk14 = 0.0f;
        f31 = 0.05f;
        pEntry->mUnk10 = 0.4f;
        f30 = 0.02f;
        pEntry->mUnk0C = 0.0f;
    } else {
        f32 ratio = pSndEntry->mUnk1D8 * pSndEntry->mUnk1D8 / len;
        f32 limit = 23.0f * ratio;
        if (limit > 0.4f) {
            limit = 0.4f;
        }

        f32 scale = limit / len;
        f31 = 0.5f * ratio;
        pEntry->mUnk0C = dir.x * scale;
        pEntry->mUnk14 = 0.0f;
        pEntry->mUnk10 = dir.y * scale;
        if (f31 > 0.05f) {
            f31 = 0.05f;
        }
        f30 = 0.7f * ratio;
        if (f30 > 0.02f) {
            f30 = 0.02f;
        }
    }

    pEntry->mUnk0C = lbl_804A6100[0] * pSndEntry->mUnk1D8 + pEntry->mUnk0C;
    pEntry->mUnk10 = lbl_804A6100[1] * pSndEntry->mUnk1D8 + pEntry->mUnk10;
    pEntry->mUnk14 = lbl_804A6100[2] * pSndEntry->mUnk1D8 + pEntry->mUnk14;

    PSVECCrossProduct((Vec*)&dir, (Vec*)lbl_804A4794, (Vec*)&cross);
    f32 crossMag = PSVECMag((Vec*)&cross);
    if (0.0f == crossMag) {
        nw4r::math::VEC3Scale((nw4r::math::VEC3*)&pEntry->mUnk3C,
                              (nw4r::math::VEC3*)lbl_804A477C, 0.05f);
    } else {
        f32 scale = f31 / crossMag;
        pEntry->mUnk3C = cross.x * scale;
        pEntry->mUnk40 = cross.y * scale;
        pEntry->mUnk44 = cross.z * scale;
    }

    if (dir.x >= 0.0f) {
        pEntry->mUnk44 -= f30;
    } else {
        pEntry->mUnk44 += f30;
    }
}
