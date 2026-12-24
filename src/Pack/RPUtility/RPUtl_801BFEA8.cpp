#include <Pack/types_pack.h>

#include <nw4r/math.h>

#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>

// Definitions of data in this unit
RPBoxBallContact lbl_804A4848;
nw4r::math::VEC3 lbl_804A4868[2];

// Declarations of functions in this unit
extern "C" void fn_801BFEA8(RPBoxBallHitBase* pObj, nw4r::math::VEC3* pPoint,
                           f32* pRadius, RPBoxBallHitBase* pOther);

// The collision grid and its triangle records have no header yet: the fields
// below are the ones this unit reads. // fabricated
struct RPUtlCollisionGrid {
    nw4r::math::VEC3* mpVertices; // at 0x0
    nw4r::math::VEC3* mpNormals;  // at 0x4
    RPUtlCollisionTri* mpTris;    // at 0x8
    int* mpCells;                // at 0xC
    f32 mMaxDist;                // at 0x10
    nw4r::math::VEC3 mOrigin;     // at 0x14
    u32 mMask[3];                // at 0x20
    u32 mShift;                  // at 0x2C
    u32 mShiftY;                 // at 0x30
    u32 mShiftZ;                 // at 0x34
};

struct RPUtlCollisionTri {
    f32 mOffset; // at 0x0
    u16 mVertex; // at 0x4
    u16 mPlane3; // at 0x6
    u16 mPlane0; // at 0x8
    u16 mPlane1; // at 0xA
    u16 mPlane2; // at 0xC
};

extern "C" s32 fn_801C0834(RPUtlCollisionGrid* pGrid, RPUtlCollisionTri* pTri,
                           const nw4r::math::VEC3* pPoint, f32 radius,
                           f32* pOutDist, void** ppOutFace);

// TODO(fork): 98.17% layout/types: the frame (0x70) and the saved registers now
// match; retail has one 4-byte local between point and the extents, so both
// extents sit 4 bytes lower here and every extent access, plus the closing
// paired-single register choice, still differs.
/**
 * @brief Tests a sphere against the collision grid of another shape
 *
 * @param pObj Shape that owns the test
 * @param pPoint Sphere center
 * @param pRadius Sphere radius
 * @param pOther Other shape; a grid-walking shape holds its grid at 0x44
 */
extern "C" void fn_801BFEA8(RPBoxBallHitBase* pObj, nw4r::math::VEC3* pPoint,
                           f32* pRadius, RPBoxBallHitBase* pOther) {
    nw4r::math::VEC3 extentMax;
    nw4r::math::VEC3 extentMin;
    extentMax.x = extentMax.y = extentMax.z = 0.0f;
    extentMin.x = extentMin.y = extentMin.z = 0.0f;
    RPUtlCollisionGrid* pData = pOther->mpGrid;
    nw4r::math::VEC3 point = -(*pPoint);
    nw4r::math::VEC3* pPoint2 = &point;

    u32 x = (s32)(point.x - pData->mOrigin.x);
    if (x & pData->mMask[0]) {
        return;
    }

    u32 y = (s32)(point.y - pData->mOrigin.y);
    if (y & pData->mMask[1]) {
        return;
    }

    u32 z = (s32)(point.z - pData->mOrigin.z);
    if (z & pData->mMask[2]) {
        return;
    }

    int shift = pData->mShift;
    int* pNode = pData->mpCells;
    int index = ((z >> shift) << pData->mShiftZ) |
                ((y >> shift) << pData->mShiftY) | (x >> shift);
    int offset = pNode[index];
    do {
        shift--;
        pNode = (int*)((u8*)pNode + offset);
        index = (((z >> shift) & 1) << 2) | (((y >> shift) & 1) << 1) |
                ((x >> shift) & 1);
    } while ((offset = pNode[index]) >= 0);

    u16* pTri = (u16*)((u8*)pNode + (offset & 0x7FFFFFFF));
    while (*++pTri != 0) {
        RPUtlCollisionTri* pEntry = &pData->mpTris[*pTri];
        nw4r::math::VEC3* pFace;
        f32 dist;

        if (!fn_801C0834(pData, pEntry, pPoint2, *pRadius, &dist,
                         (void**)&pFace)) {
            continue;
        }

        s32 result = pObj->unk18(pOther, pEntry, dist, pFace);
        if (result == 0 || result == 2) {
            f32 fx = dist * pFace->x;
            f32 fy = dist * pFace->y;
            f32 fz = dist * pFace->z;

            if (fx < extentMin.x) {
                extentMin.x = fx;
            } else if (fx > extentMax.x) {
                extentMax.x = fx;
            }

            if (fy < extentMin.y) {
                extentMin.y = fy;
            } else if (fy > extentMax.y) {
                extentMax.y = fy;
            }

            if (fz < extentMin.z) {
                extentMin.z = fz;
            } else if (fz > extentMax.z) {
                extentMax.z = fz;
            }

            lbl_804A4848.mHit = 1;
        }

        if (result == 2 || result == 3) {
            break;
        }
    }

    if (lbl_804A4848.mHit != 1) {
        return;
    }

    lbl_804A4848.mForce.x = extentMin.x + extentMax.x;
    lbl_804A4848.mForce.y = extentMin.y + extentMax.y;
    lbl_804A4848.mForce.z = extentMin.z + extentMax.z;

    f32 mag = nw4r::math::VEC3Len(&lbl_804A4848.mForce);
    if (mag > 0.0f) {
        f32 scale = -*pRadius / mag;

        nw4r::math::VEC3Scale(&lbl_804A4868[0], &lbl_804A4848.mForce, scale);
        lbl_804A4868[1] = lbl_804A4868[0];
    }
}

/**
 * @brief Global constructor, unused
 */
extern "C" void fn_801C0D8C() {}

/**
 * @brief Unused
 */
extern "C" void fn_801C0830() {}

/**
 * @brief Unused
 */
extern "C" void fn_801C01C4() {}

/**
 * @brief Returns zero
 */
extern "C" u32 fn_801C01BC() {
    return 0;
}

// TODO(fork): 66% layout/types: retail keeps the shape vtable at 0x5C and reads
// the plane vector at 0x44 in place; the class model puts the vtable at 0x0 and
// copies the plane through a local.
/**
 * @brief Tests two collision shapes against each other
 *
 * Kinds: 1 is a sphere with its extent at 0x44, 2 walks a collision grid
 * through the shape at 0x44, 3 is a plane whose vector sits at 0x44.
 *
 * @param pObj Shape
 * @param pOther Other shape
 * @param scale Scale of the contact
 * @return 1 if the shapes touch, 0 if not, 3 if their bounds are apart
 */
extern "C" s32 fn_801C01C8(RPBoxBallHitBase* pObj, RPBoxBallHitBase* pOther,
                           f32 scale) {
    nw4r::math::VEC3 sep;

    lbl_804A4848.mNormal.x = pOther->mPos.x - pObj->mPos.x;
    lbl_804A4848.mNormal.y = pOther->mPos.y - pObj->mPos.y;
    lbl_804A4848.mNormal.z = pOther->mPos.z - pObj->mPos.z;

    sep.x = nw4r::math::FAbs(lbl_804A4848.mNormal.x) - (pOther->mUnk14.x + pObj->mUnk14.x);
    sep.y = nw4r::math::FAbs(lbl_804A4848.mNormal.y) - (pOther->mUnk14.y + pObj->mUnk14.y);
    sep.z = nw4r::math::FAbs(lbl_804A4848.mNormal.z) - (pOther->mUnk14.z + pObj->mUnk14.z);

    if (sep.x > 0.0f || sep.y > 0.0f || sep.z > 0.0f) {
        pObj->unk14(lbl_804A4848.mNormal, sep);
        pOther->unk14(lbl_804A4848.mNormal, sep);
        return 3;
    }

    lbl_804A4848.mHit = 0;
    lbl_804A4868[0].x = lbl_804A4868[0].y = lbl_804A4868[0].z = 0.0f;
    lbl_804A4868[1].x = lbl_804A4868[1].y = lbl_804A4868[1].z = 0.0f;

    switch (pOther->mUnk4) {
    case 1: {
        switch (pObj->mUnk4) {
        case 1: {
            // Sphere against sphere
            f32 radius = pObj->mUnk44 + pOther->mUnk44;
            f32 distSq = lbl_804A4848.mNormal.LenSq();

            if (distSq > 0.0f && distSq < radius * radius) {
                f32 dist = nw4r::math::FSqrt(distSq);
                f32 inv = 1.0f / dist;

                lbl_804A4848.mForce = lbl_804A4848.mNormal * (1.0f - radius * inv);
                lbl_804A4868[0] = lbl_804A4848.mNormal * (pObj->mUnk44 * inv);
                lbl_804A4868[1] = lbl_804A4848.mNormal * (-pOther->mUnk44 * inv);
                lbl_804A4848.mHit = 1;
            }
            break;
        }
        case 2: {
            fn_801BFEA8(pOther, &lbl_804A4848.mNormal, &pOther->mUnk44, pObj);

            nw4r::math::VEC3 tmp = lbl_804A4868[0];
            lbl_804A4868[0] = lbl_804A4868[1];
            lbl_804A4868[1] = tmp;
            break;
        }
        case 3: {
            nw4r::math::VEC3 plane(pObj->mUnk44, pObj->mUnk48, pObj->mUnk4C);
            f32 dot = nw4r::math::VEC3Dot(&lbl_804A4848.mNormal, &plane);
            f32 dist = -dot - pOther->mUnk44;

            if (dist < 0.0f) {
                dist = -dist;
                lbl_804A4868[1] = plane * dist;
                lbl_804A4848.mHit = 1;
            }

            nw4r::math::VEC3 tmp = lbl_804A4868[0];
            lbl_804A4868[0] = lbl_804A4868[1];
            lbl_804A4868[1] = tmp;
            break;
        }
        }
        break;
    }
    case 2: {
        if (pObj->mUnk4 == 1) {
            fn_801BFEA8(pObj, &lbl_804A4848.mNormal, &pObj->mUnk44, pOther);
        }
        break;
    }
    case 3: {
        if (pObj->mUnk4 == 1) {
            nw4r::math::VEC3 plane(pOther->mUnk44, pOther->mUnk48,
                                   pOther->mUnk4C);
            f32 dot = nw4r::math::VEC3Dot(&lbl_804A4848.mNormal, &plane);
            f32 dist = -dot - pObj->mUnk44;

            if (dist < 0.0f) {
                dist = -dist;
                lbl_804A4868[1] = plane * dist;
                lbl_804A4848.mHit = 1;
            }

            nw4r::math::VEC3 tmp = lbl_804A4868[0];
            lbl_804A4868[0] = lbl_804A4868[1];
            lbl_804A4868[1] = tmp;
        }
        break;
    }
    }

    if (lbl_804A4848.mHit == 1) {
        lbl_804A4848.mpOffset = &lbl_804A4868[0];
        pObj->unk1C(pOther, &lbl_804A4848, scale);

        if (scale != 0.0f) {
            pObj->mUnk20 = 1;

            f32 fx = lbl_804A4848.mForce.x * scale;
            f32 fy = lbl_804A4848.mForce.y * scale;
            f32 fz = lbl_804A4848.mForce.z * scale;

            if (fx < pObj->mUnk24.x) {
                pObj->mUnk24.x = fx;
            } else if (fx > pObj->mUnk30.x) {
                pObj->mUnk30.x = fx;
            }

            if (fy < pObj->mUnk24.y) {
                pObj->mUnk24.y = fy;
            } else if (fy > pObj->mUnk30.y) {
                pObj->mUnk30.y = fy;
            }

            if (fz < pObj->mUnk24.z) {
                pObj->mUnk24.z = fz;
            } else if (fz > pObj->mUnk30.z) {
                pObj->mUnk30.z = fz;
            }
        }

        lbl_804A4848.mNormal *= -1.0f;
        lbl_804A4848.mpOffset = &lbl_804A4868[1];
        pOther->unk1C(pObj, &lbl_804A4848, scale - 1.0f);

        if (scale - 1.0f != 0.0f) {
            pOther->mUnk20 = 1;

            f32 fx = lbl_804A4848.mForce.x * (scale - 1.0f);
            f32 fy = lbl_804A4848.mForce.y * (scale - 1.0f);
            f32 fz = lbl_804A4848.mForce.z * (scale - 1.0f);

            if (fx < pOther->mUnk24.x) {
                pOther->mUnk24.x = fx;
            } else if (fx > pOther->mUnk30.x) {
                pOther->mUnk30.x = fx;
            }

            if (fy < pOther->mUnk24.y) {
                pOther->mUnk24.y = fy;
            } else if (fy > pOther->mUnk30.y) {
                pOther->mUnk30.y = fy;
            }

            if (fz < pOther->mUnk24.z) {
                pOther->mUnk24.z = fz;
            } else if (fz > pOther->mUnk30.z) {
                pOther->mUnk30.z = fz;
            }
        }

        return 1;
    }

    return 0;
}

// TODO(fork): 39% registers: the logic follows retail but the frame and the
// floating-point register allocation differ (fewer saved FPRs here).
/**
 * @brief Tests a sphere against one collision triangle
 *
 * @param pGrid Collision grid
 * @param pTri Triangle record
 * @param pPoint Sphere center
 * @param radius Sphere radius
 * @param pOutDist[out] Penetration depth
 * @param ppOutFace[out] Face that was hit
 * @return Whether the sphere touches the triangle
 */
extern "C" s32 fn_801C0834(RPUtlCollisionGrid* pGrid, RPUtlCollisionTri* pTri,
                           const nw4r::math::VEC3* pPoint, f32 radius,
                           f32* pOutDist, void** ppOutFace) {
    nw4r::math::VEC3 closest;
    f32 dx, dy, dz;
    f32 d0, d1, d2, d3;
    f32 e, t, s;
    f32 sq;
    f32 magSq, mag;
    f32 dist;

    const nw4r::math::VEC3* pVtx = &pGrid->mpVertices[pTri->mVertex];
    const nw4r::math::VEC3* pN0 = &pGrid->mpNormals[pTri->mPlane0];
    const nw4r::math::VEC3* pN1 = &pGrid->mpNormals[pTri->mPlane1];
    const nw4r::math::VEC3* pN2 = &pGrid->mpNormals[pTri->mPlane2];
    const nw4r::math::VEC3* pN3 = &pGrid->mpNormals[pTri->mPlane3];

    dx = pPoint->x - pVtx->x;
    dy = pPoint->y - pVtx->y;
    dz = pPoint->z - pVtx->z;

    closest.x = dx;
    closest.y = dy;
    closest.z = dz;

    d0 = dx * pN0->x + dy * pN0->y + dz * pN0->z;
    if (d0 >= radius) {
        return 0;
    }

    d1 = dx * pN1->x + dy * pN1->y + dz * pN1->z;
    if (d1 >= radius) {
        return 0;
    }

    d2 = dx * pN2->x + dy * pN2->y + dz * pN2->z - pTri->mOffset;
    if (d2 >= radius) {
        return 0;
    }

    d3 = dx * pN3->x + dy * pN3->y + dz * pN3->z;
    dist = radius - d3;
    if (dist < 0.0f || dist > pGrid->mMaxDist) {
        return 0;
    }

    if (d0 > d1) {
        if (d0 > d2) {
            if (d0 != 0.0f) {
                if (d1 > d2) {
                    e = pN0->x * pN1->x + pN0->y * pN1->y + pN0->z * pN1->z;
                    if (e * d0 > d1) {
                        if (d0 > d3) {
                            return 0;
                        }
                        sq = radius * radius - d0 * d0;
                        goto finish;
                    }
                    t = (e * d1 - d0) / (e * e - 1.0f);
                    s = -(t * e - d1);
                    closest.x = t * pN0->x + s * pN1->x;
                    closest.y = t * pN0->y + s * pN1->y;
                    closest.z = t * pN0->z + s * pN1->z;
                } else {
                    e = pN0->x * pN2->x + pN0->y * pN2->y + pN0->z * pN2->z;
                    if (e * d0 > d2) {
                        if (d0 > d3) {
                            return 0;
                        }
                        sq = radius * radius - d0 * d0;
                        goto finish;
                    }
                    t = (e * d2 - d0) / (e * e - 1.0f);
                    s = -(t * e - d2);
                    closest.x = t * pN0->x + s * pN2->x;
                    closest.y = t * pN0->y + s * pN2->y;
                    closest.z = t * pN0->z + s * pN2->z;
                }
            } else {
                goto finish;
            }
        } else {
            goto block26;
        }
    } else {
        if (d1 > d2) {
            if (d1 != 0.0f) {
                if (d2 > d0) {
                    e = pN1->x * pN2->x + pN1->y * pN2->y + pN1->z * pN2->z;
                    if (e * d1 > d2) {
                        if (d1 > d3) {
                            return 0;
                        }
                        sq = radius * radius - d1 * d1;
                        goto finish;
                    }
                    t = (e * d2 - d1) / (e * e - 1.0f);
                    s = -(t * e - d2);
                    closest.x = t * pN1->x + s * pN2->x;
                    closest.y = t * pN1->y + s * pN2->y;
                    closest.z = t * pN1->z + s * pN2->z;
                } else {
                    e = pN1->x * pN0->x + pN1->y * pN0->y + pN1->z * pN0->z;
                    if (e * d1 > d0) {
                        if (d1 > d3) {
                            return 0;
                        }
                        sq = radius * radius - d1 * d1;
                        goto finish;
                    }
                    t = (e * d0 - d1) / (e * e - 1.0f);
                    s = -(t * e - d0);
                    closest.x = t * pN1->x + s * pN0->x;
                    closest.y = t * pN1->y + s * pN0->y;
                    closest.z = t * pN1->z + s * pN0->z;
                }
            } else {
                goto finish;
            }
        } else {
            goto block26;
        }
    }

block26:
    if (d2 != 0.0f) {
        if (d0 > d1) {
            e = pN2->x * pN0->x + pN2->y * pN0->y + pN2->z * pN0->z;
            if (e * d2 > d0) {
                if (d2 > d3) {
                    return 0;
                }
                sq = radius * radius - d2 * d2;
                goto finish;
            }
            t = (e * d0 - d2) / (e * e - 1.0f);
            s = -(t * e - d0);
            closest.x = t * pN2->x + s * pN0->x;
            closest.y = t * pN2->y + s * pN0->y;
            closest.z = t * pN2->z + s * pN0->z;
        } else {
            e = pN2->x * pN1->x + pN2->y * pN1->y + pN2->z * pN1->z;
            if (e * d2 > d1) {
                if (d2 > d3) {
                    return 0;
                }
                sq = radius * radius - d2 * d2;
                goto finish;
            }
            t = (e * d1 - d2) / (e * e - 1.0f);
            s = -(t * e - d1);
            closest.x = t * pN2->x + s * pN1->x;
            closest.y = t * pN2->y + s * pN1->y;
            closest.z = t * pN2->z + s * pN1->z;
        }
    } else {
        goto finish;
    }

    magSq = closest.x * closest.x + closest.y * closest.y + closest.z * closest.z;
    mag = nw4r::math::FSqrt(magSq);
    if (mag > d3 || mag >= radius) {
        return 0;
    }
    sq = radius * radius - magSq;

finish:
    dist = nw4r::math::FSqrt(sq) - d3;
    if (dist < 0.0f) {
        return 0;
    }

    *pOutDist = dist;
    *ppOutFace = (void*)pN3;
    return 1;
}
