#include <types.h>
#include <nw4r/math/math_types.h>
#include <Pack/RPUtility/RPUtlDohMath.h>
#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>
#include <Pack/RPSports/RPBoxScene/RPBoxBody.h>

// Extern Functions

// Extern Data

/**
 * @brief Object referenced by the fields at 0x64 and 0x68
 */
struct UnkPtrlF7320 {
    u8 pad_00[0x8];   // at 0x0
    u8 mUnk08;        // at 0x8
};

/**
 * @brief Object created by fn_802F7320
 */
struct UnkF7320 {
    s32 mUnk00;             // at 0x0
    u16 mUnk04;             // at 0x4
    u8 pad_06[0x2];         // at 0x6
    u16 mUnk08;             // at 0x8
    u8 pad_0A[0x2];         // at 0xA
    UnkPtrlF7320* mUnk0C;   // at 0xC
};

// Forward declarations
struct UnkF7378;

/**
 * @brief Object operated on by this unit
 */
struct UnkF71B0 {
    u8 pad_00[0x40];        // at 0x0
    UnkF7320* mUnk40;       // at 0x40
    u8 pad_44[0x20];        // at 0x44
    UnkPtrlF7320* mUnk64;   // at 0x64
    u8 mUnk68;              // at 0x68
    u8 pad_69[0x1F];        // at 0x69
    UnkF7378* mUnk88;       // at 0x88
};

/**
 * @brief Point referenced by the entries at 0xEC
 */
struct UnkF7378Point {
    u8 pad_00[0x8];            // at 0x0
    nw4r::math::VEC3 mVec;     // at 0x8
};

/**
 * @brief Table entry of UnkF7378
 */
struct UnkF7378Entry {
    UnkF7378Point* mpPoint;   // at 0x0
    u8 pad_04[0x38];          // at 0x4
};

struct UnkF7378 {
    u8 pad_00[0xEC];          // at 0x0
    UnkF7378Entry* mpEntries; // at 0xEC
};

// Extern Data
extern const RPBoxBallThrowTable lbl_80390E14;

// Extern Data
extern "C" const f32 lbl_80390DFC[];
extern "C" const f32 lbl_80390E08[];
extern f32 lbl_804BDC2C;
extern f32 lbl_804BDC30;
extern f32 lbl_804BE8D0;

// Extern Functions
extern "C" void fn_801BA6B0(RPBoxRope* pRope, f32 a, f32 b, f32 c, f32 d);
extern "C" void fn_801C1220(RPBoxRope* pRope, u8 idx, nw4r::math::VEC3* pVec,
                            f32 a);
extern "C" void fn_802FD1A4(RPBoxBallUnk64* pJoint);
extern "C" void fn_802FCE9C(RPBoxBallUnk64* pJoint, f32 stretchK,
                            f32 stretchDamp, f32 shrinkK, f32 shrinkDamp,
                            f32 linRate, f32 rotRate);
extern "C" void fn_801C116C(RPBoxRope* pRope,
                            const nw4r::math::MTX34* pMtx);
extern "C" void fn_801C1084(RPBoxRope* pRope);

// Extern Data
extern const RPBoxBallThrowPattern lbl_80390E60;
extern RPBoxBallScene* lbl_804BF958;

// Extern Functions
extern "C" void fn_801B9EC0(RPBoxBallBody* pBody,
                            const nw4r::math::VEC3& rForce,
                            const nw4r::math::VEC3& rPos, f32 a, f32 b, f32 c,
                            f32 d, f32 e);
extern "C" void fn_801BA41C(RPBoxBallBody* pBody,
                            const nw4r::math::VEC3& rPos,
                            const nw4r::math::VEC3& rForce, f32 a, f32 b);
extern "C" void fn_802ED6C0(void* pSound, s32 id, s32 index);

/**
 * @brief Judges a thrower hit against another hit's contact
 */
extern "C" void fn_802F71B0(RPBoxBallThrowerHit* pObj, RPBoxBallHitBase* pOther,
                            const RPBoxBallContact* pContact, f32 scale) {
    RPBoxBallHitData* pData = pOther->mpData;
    nw4r::math::VEC3 pos = pObj->mPos + *pContact->mpOffset;
    nw4r::math::VEC3 force = pContact->mForce * scale;

    if (pData->mKind != 0 && pData->mKind >= 0 && pData->mKind < 3 &&
        pObj->mIndex != 0) {
        fn_801B9EC0(pObj->mpOwner->mpBody, force, pos,
                    lbl_80390E60.mUnk0[0], lbl_80390E60.mUnk0[1],
                    lbl_80390E60.mUnk0[2], lbl_80390E60.mUnk0[3],
                    lbl_80390E60.mUnk0[4]);

        RPBoxBallBody* pBody = pObj->mpOwner->mpBody;
        nw4r::math::VEC3 diff(pos.x - pBody->mPos.x, pos.y - pBody->mPos.y,
                              pos.z - pBody->mPos.z);
        fn_801BA41C(pBody, diff, force, 0.0f, 5.0f);

        if (PSVECMag((const Vec*)&force) >= 0.1f) {
            if (pData->mUnk6 == 0) {
                fn_802ED6C0(lbl_804BF958->mpSound, 0xC, -1);
            } else {
                fn_802ED6C0(lbl_804BF958->mpSound, 0xD, -1);
            }
        }
    }
}

extern "C" void fn_802F7378(UnkF71B0* pObj, Vec* pOut, const Vec* pPos,
                            const Vec* pRef) {
    f32 best = 0.0f;
    f32 limit = best;
    nw4r::math::VEC3 result;
    s32 i;

    for (i = 1; i < 4; i++) {
        UnkF7378Point* pPoint = pObj->mUnk88->mpEntries[(u8)i].mpPoint;

        nw4r::math::VEC3 diff;
        nw4r::math::VEC3Sub(&diff, &pPoint->mVec, (const nw4r::math::VEC3*)pPos);

        f32 dot =
            nw4r::math::VEC3Dot((const nw4r::math::VEC3*)pRef, &diff) - limit;

        Vec tmp;
        tmp.x = diff.x - dot * pRef->x;
        tmp.y = diff.y - dot * pRef->y;
        tmp.z = diff.z - dot * pRef->z;

        f32 mag = PSVECMag(&tmp);

        if (mag < best) {
            best = mag;
            result = diff;
        }
    }

    pOut->x = result.x;
    pOut->y = result.y;
    pOut->z = result.z;
}

/**
 * @brief Creates the object held at 0x40 and fills it from the fields at 0x64
 *
 * @param pObj Object
 */
extern "C" void fn_802F7320(UnkF71B0* pObj) {
    UnkF7320* p = (UnkF7320*)::operator new(0x10);

    p->mUnk00 = 2;
    p->mUnk04 = pObj->mUnk64->mUnk08;
    p->mUnk08 = pObj->mUnk68;
    p->mUnk0C = pObj->mUnk64;
    pObj->mUnk40 = p;
}

// TODO(fork): 95.70% registers: the timer block's a/t values now land in
// retail's f6/f5, but the scratch FPRs of its constants and products differ
// (retail 0.0/1.0/12.0/16.0/6.0 in f1/f3/f2/f1/f3), and the vector/position
// blocks inherit that permutation; the vec copy's load/store order also differs.
/**
 * @brief Updates a thrower from a punch
 */
extern "C" bool fn_802F74B4(RPBoxBallThrower* pObj, RPBoxBallPunch* pArg, f32 f1, f32 f2) {
    if (pObj->mpOwner->unkGame14() != 0) {
        return false;
    }

    f32 angularScale = 1.0f;
    f32 forceScale = 1.0f;
    f32 t = 0.0f;

    if (pObj->mUnk9C > 0.0f) {
        f32 product = pArg->mUnk28 * pArg->mUnkF0;
        f32 decrement = pObj->mUnkA4 * (pArg->mUnkD0 * product + pArg->mUnkE0);
        pObj->mUnk9C -= decrement;
        if (pObj->mUnk9C <= 0.0f) {
            if (decrement > 2.0f) {
                if (pObj->mState.mTimer <= 60.0f) {
                    t = 0.0f;
                } else if (pObj->mState.mTimer >= 300.0f) {
                    t = 1.0f;
                } else {
                    t = (pObj->mState.mTimer - 60.0f) / 240.0f;
                }
                pObj->mState.mNextState = ERPBoxState_4;
                pObj->mUnk9C = 0.0f;
                f32 a = 1.0f - t;
                pObj->mpOwner->mServeCount++;
                pObj->mpOwner->mUnk7C++;
                forceScale = angularScale * (6.0f * (1.0f - a) + 12.0f * a);
                angularScale = angularScale * (6.0f * (1.0f - a) + 16.0f * a);
                Unk803C98D0* pOwner = pObj->mpOwner;
                u16 count = pOwner->mServeCount;
                pOwner->mMissCount = count;
                pOwner->mScore = (f32)count;
                pObj->mState.mNextState = ERPBoxState_4;
            } else {
                pObj->mUnk9C = 0.01f;
            }
        }
    }

    pObj->mUnkA4 += 0.1f * (pArg->mUnkD0 * (pArg->mUnk28 * pArg->mUnkF0) +
                            pArg->mUnkE0);
    if (pObj->mUnkA4 >= 1.0f) {
        pObj->mUnkA4 = 1.0f;
    }

    nw4r::math::VEC3 vec = pArg->mUnk124;
    if (pObj->mUnk9C > 0.0f) {
        f32 one = 1.0f;
        f32 t = pArg->mUnkF0;
        f32 t2 = t * t;
        f32 t3 = t * t2;
        f32 t4 = t * t3;
        f32 a = one - t4;
        vec.x = vec.x * a * lbl_80390E14.mUnk0[pObj->mKind];
        vec.z = vec.z * (0.5f * (one - a) + one * a);
    }

    RPBoxBallBody* pBody = pObj->mpBody;
    nw4r::math::VEC3 pos(pArg->mUnk118.x - pBody->mPos.x,
                         pArg->mUnk118.y - pBody->mPos.y,
                         pArg->mUnk118.z - pBody->mPos.z);
    fn_801BA41C(pBody, pos, vec, 0.0f, angularScale * f2);

    f32 forceStep = forceScale * f1;
    pObj->mpBody->mForce.x += vec.x * forceStep;
    pObj->mpBody->mForce.y += vec.y * forceStep;
    pObj->mpBody->mForce.z += vec.z * forceStep;
    return pObj->mUnk9C == 0.0f;
}

// TODO(fork): 99.80% registers: the rope loop's `axis` order and the prologue now compile to
// retail's bytes; what is left is one rotation of three scratch FPRs in the tail, where retail
// keeps the step in f6, entries[0].mPos.z in f7 and axis.z in f8 and this body gets f8, f6, f7.
/**
 * @brief Initializes a thrower from the throw parameters
 */
extern "C" void fn_802F77C8(RPBoxBallThrower* pObj,
                            const RPBoxBallThrow* pArg) {
    pObj->mUnk8C = pArg->mUnk0;
    pObj->mUnk8E = pArg->mUnk2;
    pObj->mUnk90 = pArg->mUnk4;
    pObj->mKind = pArg->mKind;
    pObj->mUnk98 = 0;
    pObj->mState.mNextState = ERPBoxState_1;
    pObj->mUnkA4 = 1.0f;
    pObj->mUnkA8 = 0.05f;
    pObj->mUnkA0 = lbl_80390E08[pArg->mKind];
    pObj->mUnk9C = lbl_80390E08[pArg->mKind];
    pObj->mUnkB8 = 1.0f;

    pObj->mpBody->unk0C();
    pObj->mpBody->SetMass(4.0f);
    fn_801BA6B0(pObj->mpBody, lbl_80390DFC[0], lbl_80390DFC[1],
                lbl_80390DFC[2], 1.0f);

    pObj->mUnk54->unk0C();
    pObj->mUnk54->SetMass(0.05f);

    for (s32 i = 0; i < 3; i++) {
        pObj->mEntries[i].mPos = RPUtlDohMath::VEC3_ZERO;
        pObj->mEntries[i].mUnk0C = RPUtlDohMath::VEC3_ZERO;
        pObj->mEntries[i].mUnk18 = 0.0f;
    }

    f32 y = 5.0f;
    for (s32 i = 0; i < 4; i++) {
        nw4r::math::VEC3 v(0.0f, 0.0f, 0.0f);
        if (i != 0) {
            v.y = y;
            y -= 5.0f;
        } else {
            v.y = 10.0f;
        }
        fn_801C1220(pObj->mpBody, (u8)i, &v,
                    (i == 0) ? 0.0001f : 4.2f);
    }

    pObj->mpBody->mpPoints[0].mUnk38 = 0.0f;

    for (s32 i = 0; i < 2; i++) {
        nw4r::math::VEC3 offset(0.0f, 7.5f, 0.0f);
        offset.z = 4.2f * ((i == 0) ? 1.0f : -1.0f);
        nw4r::math::VEC3 axis(0.0f, 0.0f, 0.0f);
        axis.z = (i == 0) ? 1.0f : -1.0f;

        fn_802FD1A4(pObj->mUnk4C[i]);
        pObj->mUnk4C[i]->mScale[0] = 1.0f;
        pObj->mUnk4C[i]->mScale[1] = 1.0f;
        pObj->mUnk4C[i]->mOffset[0] = offset;
        pObj->mUnk4C[i]->mOffset[1] = axis;
        fn_802FCE9C(pObj->mUnk4C[i], 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        pObj->mUnk4C[i]->mRestLength = 10.5f;
    }

    pObj->mUnk54->mPos.x = pObj->mUnk90;
    pObj->mUnk54->mPos.y = 28.5f;
    pObj->mUnk54->mPos.z = -20.0f;

    Mtx rot;
    PSMTXRotRad(rot, 'x', 0.31415927f);
    C_QUATMtx(&pObj->mpBody->mRot, rot);

    nw4r::math::MTX34 mtx2;
    nw4r::math::MTX34 mtx;
    pObj->mpBody->unk18(&mtx);

    nw4r::math::VEC3 axis;
    Vec offset;
    nw4r::math::VEC3 out;
    offset.x = 0.0f;
    offset.y = 18.75f;
    offset.z = 0.0f;
    PSMTXMultVec(mtx.mtx, &offset, (Vec*)&out);

    nw4r::math::VEC3Sub(&out, &pObj->mUnk54->mPos, &out);
    nw4r::math::VEC3Add(&pObj->mpBody->mPos, &pObj->mpBody->mPos, &out);

    pObj->mpBody->unk18(&mtx2);
    fn_801C116C(pObj->mpBody, &mtx2);

    f32 step = 3.75f;
    f32 negStep = -step;
    axis.x = mtx2.m[0][1];
    axis.y = mtx2.m[1][1];
    axis.z = mtx2.m[2][1];
    pObj->mEntries[0].mPos = pObj->mUnk54->mPos;
    pObj->mEntries[0].mUnk18 = step;
    pObj->mEntries[1].mUnk18 = step;
    pObj->mEntries[2].mUnk18 = step;
    pObj->mEntries[1].mPos.x = pObj->mEntries[0].mPos.x + axis.x * negStep;
    pObj->mEntries[1].mPos.y = pObj->mEntries[0].mPos.y + axis.y * negStep;
    pObj->mEntries[1].mPos.z = pObj->mEntries[0].mPos.z + axis.z * negStep;
    pObj->mEntries[2].mPos.x = pObj->mEntries[1].mPos.x + axis.x * negStep;
    pObj->mEntries[2].mPos.y = pObj->mEntries[1].mPos.y + axis.y * negStep;
    pObj->mEntries[2].mPos.z = pObj->mEntries[1].mPos.z + axis.z * negStep;
}

// TODO(fork): 89.46% registers: retail's frame is 0x20 larger and it saves r21 as well
// (r21-r31 against r22-r31 here), so this body's locals sit 0xc lower in the frame; the
// difference left is register names and stack slots, and one 12-byte local at the top of
// retail's frame that nothing names.
/**
 * @brief Updates a thrower's rope and chain points
 */
extern "C" void fn_802F7C84(RPBoxBallThrower* pObj) {
    pObj->mpBody->mForce.y += 0.1f * (-lbl_804BE8D0 * pObj->mpBody->mMass);

    if (pObj->IsActive()) {
        pObj->mUnk54->mPos.y = 45.0f * pObj->mUnkA8 + 28.5f;
    }

    for (s32 i = 0; i < 2; i++) {
        if (pObj->IsActive()) {
            fn_802FCE9C(pObj->mUnk4C[i], 1.0f, 4.0f, 1.0f, 4.0f, 1.0f, 0.2f);
        }
    }

    pObj->mpBody->mVelocity *= 0.992f;
    pObj->mpBody->mRotSpeed *= 0.94f;
    pObj->mpBody->unk10(lbl_804BDC2C * lbl_804BDC30);

    nw4r::math::MTX34 mtx;
    pObj->mpBody->unk18(&mtx);
    fn_801C116C(pObj->mpBody, &mtx);
    fn_801C1084(pObj->mpBody);

    if (pObj->IsActive()) {
        pObj->mEntries[0].mPos = pObj->mUnk54->mPos;
        pObj->mEntries[2].mPos = pObj->mpBody->mpPoints[0].mpHit->mPos;
        nw4r::math::VEC3 mid;
        nw4r::math::VEC3Add(&mid, &pObj->mEntries[0].mPos,
                            &pObj->mEntries[2].mPos);
        nw4r::math::VEC3Scale(&pObj->mEntries[1].mPos, &mid, 0.5f);
        return;
    }

    nw4r::math::VEC3 local[3];
    f32 scale = 1.0f;

    for (s32 n = 0; n < 20; n++) {
        RPBoxBallThrowerEntry* pPoint = pObj->mEntries;
        for (s32 i = 0; i < 3; i++, pPoint++) {
            pPoint->mUnk0C *= 0.99f;
            local[i].x = 0.0f;
            local[i].y = -0.001f;
            local[i].z = 0.0f;
            if (i == 2) {
                pPoint->mPos = pObj->mpBody->mpPoints[0].mpHit->mPos;
                pPoint->mUnk0C = RPUtlDohMath::VEC3_ZERO;
            }
        }

        RPBoxBallThrowerEntry* pEntry = pObj->mEntries;
        RPBoxBallThrowerEntry* pNext = pEntry + 1;
        for (s32 i = 0; i < 2; i++, pEntry++, pNext++) {
            nw4r::math::VEC3 next;
            if (i == 2) {
                next = pObj->mpBody->mpPoints[1].mpHit->mPos;
            } else {
                next = pNext->mPos;
            }

            nw4r::math::VEC3 diff = pEntry->mPos - next;
            f32 mag = PSVECMag((const Vec*)&diff);
            if (mag > 0.0f) {
                f32 inv = 1.0f / mag;
                f32 pull = -0.01f * (mag - 3.75f);
                diff.x *= inv;
                diff.y *= inv;
                diff.z *= inv;

                nw4r::math::VEC3* pLocal = &local[i];
                for (s32 j = 0; j < 2; j++) {
                    s32 k = i + j;
                    if (k >= 3) {
                        continue;
                    }
                    pLocal[j].x +=
                        diff.x * (pull * ((j == 0) ? 1.0f : -1.0f));
                    pLocal[j].y +=
                        diff.y * (pull * ((j == 0) ? 1.0f : -1.0f));
                    pLocal[j].z +=
                        diff.z * (pull * ((j == 0) ? 1.0f : -1.0f));

                    f32 dot = nw4r::math::VEC3Dot(
                        &diff, &pObj->mEntries[k].mUnk0C);
                    nw4r::math::VEC3 push;
                    push.x = diff.x * dot;
                    push.y = diff.y * dot;
                    push.z = diff.z * dot;
                    pLocal[j].x += push.x * -0.01f;
                    pLocal[j].y += push.y * -0.01f;
                    pLocal[j].z += push.z * -0.01f;
                }
            }
        }

        for (s32 k = 0; k < 2; k++) {
            pObj->mEntries[k].mUnk0C.x += local[k].x * scale;
            pObj->mEntries[k].mUnk0C.y += local[k].y * scale;
            pObj->mEntries[k].mUnk0C.z += local[k].z * scale;
            pObj->mEntries[k].mPos.x += pObj->mEntries[k].mUnk0C.x * scale;
            pObj->mEntries[k].mPos.y += pObj->mEntries[k].mUnk0C.y * scale;
            pObj->mEntries[k].mPos.z += pObj->mEntries[k].mUnk0C.z * scale;
            if (pObj->mEntries[k].mPos.y <= 1.0f) {
                pObj->mEntries[k].mPos.y = 1.0f;
                pObj->mEntries[k].mUnk0C.y *= 0.0f;
                pObj->mEntries[k].mUnk0C.x *= 0.999f;
                pObj->mEntries[k].mUnk0C.z *= 0.999f;
            }
        }
    }
}
