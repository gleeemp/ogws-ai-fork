#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>

#include <nw4r/math.h>

#include <string.h>

/**
 * @brief Object cleared by fn_80329184
 */
struct Unk80329184 {
    u8 pad_00[0x4];
    nw4r::math::VEC3 field_0x04;  // offset 0x04
    nw4r::math::VEC3 field_0x10;  // offset 0x10
    nw4r::math::VEC3 field_0x1C;  // offset 0x1C
    nw4r::math::VEC3 field_0x28;  // offset 0x28
    nw4r::math::VEC3 field_0x34;  // offset 0x34
    nw4r::math::VEC3 field_0x40;  // offset 0x40
    nw4r::math::VEC3 field_0x4C;  // offset 0x4C
    u8 pad_58[0x4];
    nw4r::math::VEC3 field_0x5C;  // offset 0x5C
    nw4r::math::VEC3 field_0x68;  // offset 0x68
    nw4r::math::VEC3 field_0x74;  // offset 0x74
    nw4r::math::VEC3 field_0x80;  // offset 0x80
    nw4r::math::VEC3 field_0x8C;  // offset 0x8C
    nw4r::math::VEC3 field_0x98;  // offset 0x98
    nw4r::math::VEC3 field_0xA4;  // offset 0xA4
    nw4r::math::VEC3 field_0xB0;  // offset 0xB0
    nw4r::math::VEC3 field_0xBC;  // offset 0xBC
    nw4r::math::VEC3 field_0xC8;  // offset 0xC8
    nw4r::math::VEC3 field_0xD4;  // offset 0xD4
    nw4r::math::VEC3 field_0xE0;  // offset 0xE0
};

/**
 * @brief Clears the vector fields of the object
 *
 * @param pObj Object to clear
 */
/**
 * @brief Builds the rows of a rotation matrix from two vectors
 *
 * @param pRow0 First output row
 * @param pRow1 Second output row
 * @param pRow2 Third output row
 * @param pVecB Second input vector
 * @param pVecA First input vector
 */
// TODO(fork): 84% registers: the body follows retail's instruction order, but MWCC
// does not share the symmetric entries and the l*c products, so the FPRs differ
extern "C" void fn_80327F0C(void* pUnused, nw4r::math::VEC3* pRow0,
                           nw4r::math::VEC3* pRow1, nw4r::math::VEC3* pRow2,
                           const nw4r::math::VEC3* pVecB,
                           const nw4r::math::VEC3* pVecA) {
    (void)pUnused;

    nw4r::math::VEC3 b;
    b.x = pVecB->x;
    b.y = pVecB->y;
    b.z = pVecB->z;
    nw4r::math::VEC3 n;
    n.x = pVecA->x;
    n.y = pVecA->y;
    n.z = pVecA->z;

    f32 lenA = sqrt(n.x * n.x + n.y * n.y + n.z * n.z);

    if (lenA == 0.0f) {
        *pRow0 = nw4r::math::VEC3(1.0f, 0.0f, 0.0f);
        *pRow1 = nw4r::math::VEC3(0.0f, 1.0f, 0.0f);
        *pRow2 = nw4r::math::VEC3(0.0f, 0.0f, 1.0f);
        return;
    }

    f32 invA = 1.0f / lenA;
    n.x *= invA;
    n.y *= invA;
    n.z *= invA;
    nw4r::math::VEC3 c(b.y * n.z - b.z * n.y, b.z * n.x - b.x * n.z,
                       b.x * n.y - b.y * n.x);

    f32 sx = b.x + pVecA->x;
    f32 sy = b.y + pVecA->y;
    f32 sz = b.z + pVecA->z;

    f32 lenS = sqrt(sx * sx + sy * sy + sz * sz);
    f32 invS = 1.0f / lenS;
    f32 k = invS * (sx * b.x + sy * b.y + sz * b.z);
    f32 l = invS * (sx * n.x + sy * n.y + sz * n.z);

    pRow0->x = k * (b.x * b.x + n.x * n.x) + c.x * c.x;
    pRow1->y = k * (b.y * b.y + n.y * n.y) + c.y * c.y;
    pRow2->z = k * (b.z * b.z + n.z * n.z) + c.z * c.z;
    pRow0->y = k * (b.x * b.y + n.x * n.y) + c.x * c.y - c.z * l;
    pRow1->x = k * (b.x * b.y + n.x * n.y) + c.x * c.y + c.z * l;
    pRow1->z = k * (b.y * b.z + n.y * n.z) + c.y * c.z - c.x * l;
    pRow2->y = k * (b.y * b.z + n.y * n.z) + c.y * c.z + c.x * l;
    pRow2->x = k * (b.x * b.z + n.x * n.z) + c.x * c.z - c.y * l;
    pRow0->z = k * (b.x * b.z + n.x * n.z) + c.x * c.z + c.y * l;
}

struct RPBowBounds;
extern "C" void fn_8032889C(RPBowBounds* pBounds,
                            const nw4r::math::VEC3* pPoint);
extern "C" void fn_803284C4(Unk80329184* pObj, nw4r::math::VEC3* pVecB,
                            nw4r::math::VEC3* pVecA);

// TODO(fork): 72% registers: the frame size now matches retail (0xE0), but the
// saved-register area and the paired-single registers after it are still shifted
/**
 * @brief Pushes a point out of a physics body and grows its deltas
 *
 * @param pBody Body to test
 * @param pA Previous point
 * @param pB Current point
 * @param r6 Whether to grow the position and velocity deltas
 * @param r7 Whether to update the basis
 * @param f1 Interaction radius override
 */
extern "C" void fn_803281C4(Bowling::PhysicsBody* pBody,
                            nw4r::math::VEC3* pA, nw4r::math::VEC3* pB,
                            s32 r6, s32 r7, f32 f1) {
    f32 scale = 1.0f / pBody->interactionRadius;
    f32 radius = pBody->angularResponseScale;
    nw4r::math::VEC3 origin = pBody->position;

    if (f1 >= 0.0f) {
        radius = f1;
    }

    f32 lenB = sqrt(nw4r::math::VEC3Dot(pB, pB));

    if (lenB <= 0.00001f) {
        return;
    }

    f32 invB = 1.0f / lenB;
    nw4r::math::VEC3 delta;
    nw4r::math::VEC3Sub(&delta, pA, &origin);

    nw4r::math::VEC3 normB;
    nw4r::math::VEC3Scale(&normB, pB, invB);

    nw4r::math::VEC3 d = delta;
    nw4r::math::VEC3 nb = normB;
    f32 deltaLenSq = nw4r::math::VEC3Dot(&d, &d);
    f32 dot = nw4r::math::VEC3Dot(&d, &nb);
    f32 distSq = deltaLenSq - dot * dot;
    f32 dist = 0.0f;

    if (distSq >= 0.000001f) {
        dist = sqrt(distSq);
    }

    if (dist == 0.0f) {
        if (r6 != 0) {
            fn_8032889C((RPBowBounds*)pBody, pB);
        }
        return;
    }

    f32 t = 1.0f - dist * scale;

    if (t > 0.0f) {
        if (t > 1.0f) {
            t = 1.0f;
        }
        nw4r::math::VEC3 vec;
        nw4r::math::VEC3Scale(&vec, pB, t);
        if (r6 != 0) {
            fn_8032889C((RPBowBounds*)pBody, &vec);
        }
    }

    if (r7 == 0) {
        return;
    }

    f32 deltaLen = sqrt(deltaLenSq);
    f32 invDeltaLen = 1.0f / deltaLen;
    nw4r::math::VEC3 normDelta;
    nw4r::math::VEC3Scale(&normDelta, &delta, invDeltaLen);

    f32 dot2 = nw4r::math::VEC3Dot(&normDelta, pB);
    nw4r::math::VEC3 proj;
    nw4r::math::VEC3Scale(&proj, &normDelta, dot2);
    nw4r::math::VEC3 perp;
    nw4r::math::VEC3Sub(&perp, pB, &proj);

    nw4r::math::VEC3 scaled;
    nw4r::math::VEC3Scale(&scaled, &perp, scale * radius);
    nw4r::math::VEC3 pushed;
    nw4r::math::VEC3Scale(&pushed, &scaled, 3.17f);

    fn_803284C4((Unk80329184*)pBody, &normDelta, &pushed);
}

extern "C" void fn_80329184(Unk80329184* pObj) {
    pObj->field_0x04 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x10 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x5C = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x68 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x74 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x80 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x8C = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x98 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x28 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x34 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x40 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x4C = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0xA4 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0xB0 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0xBC = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0xC8 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0xD4 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0xE0 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x1C = pObj->field_0x04;
}

/**
 * @brief Axis-aligned bounding box of a bowling scene object
 */
struct RPBowBounds {
    u8 pad_0x00[0x28];             // at 0x0
    nw4r::math::VEC3 mMin_0x28;    // at 0x28
    nw4r::math::VEC3 mMax_0x34;    // at 0x34
    nw4r::math::VEC3 mMin_0x40;    // at 0x40
    nw4r::math::VEC3 mMax_0x4C;    // at 0x4C
};

/**
 * @brief Grows the second bounding box of an object by a point
 *
 * @param pBounds Bounds to grow
 * @param pPoint Point to include
 */
extern "C" void fn_8032889C(RPBowBounds* pBounds,
                            const nw4r::math::VEC3* pPoint) {
    if (pPoint->x < pBounds->mMin_0x40.x) {
        pBounds->mMin_0x40.x = pPoint->x;
    } else if (pPoint->x > pBounds->mMax_0x4C.x) {
        pBounds->mMax_0x4C.x = pPoint->x;
    }

    if (pPoint->y < pBounds->mMin_0x40.y) {
        pBounds->mMin_0x40.y = pPoint->y;
    } else if (pPoint->y > pBounds->mMax_0x4C.y) {
        pBounds->mMax_0x4C.y = pPoint->y;
    }

    if (pPoint->z < pBounds->mMin_0x40.z) {
        pBounds->mMin_0x40.z = pPoint->z;
        return;
    }

    if (pPoint->z > pBounds->mMax_0x4C.z) {
        pBounds->mMax_0x4C.z = pPoint->z;
    }
}

/**
 * @brief Grows the first bounding box of an object by a point
 *
 * @param pBounds Bounds to grow
 * @param pPoint Point to include
 */
extern "C" void fn_80328918(RPBowBounds* pBounds,
                            const nw4r::math::VEC3* pPoint) {
    if (pPoint->x < pBounds->mMin_0x28.x) {
        pBounds->mMin_0x28.x = pPoint->x;
    } else if (pPoint->x > pBounds->mMax_0x34.x) {
        pBounds->mMax_0x34.x = pPoint->x;
    }

    if (pPoint->y < pBounds->mMin_0x28.y) {
        pBounds->mMin_0x28.y = pPoint->y;
    } else if (pPoint->y > pBounds->mMax_0x34.y) {
        pBounds->mMax_0x34.y = pPoint->y;
    }

    if (pPoint->z < pBounds->mMin_0x28.z) {
        pBounds->mMin_0x28.z = pPoint->z;
        return;
    }

    if (pPoint->z > pBounds->mMax_0x34.z) {
        pBounds->mMax_0x34.z = pPoint->z;
    }
}

/**
 * @brief Orthogonalizes the basis of an object until it converges
 *
 * @param pObj Object operated on
 */
extern "C" void fn_80328994(Unk80329184* pObj) {
    f32 len;
    f32 limit = 2.8f;

    do {
        PSVECNormalize((Vec*)&pObj->field_0x5C, (Vec*)&pObj->field_0x5C);
        PSVECNormalize((Vec*)&pObj->field_0x68, (Vec*)&pObj->field_0x68);
        PSVECNormalize((Vec*)&pObj->field_0x74, (Vec*)&pObj->field_0x74);

        nw4r::math::VEC3 a;
        a.x = pObj->field_0x68.y * pObj->field_0x74.z - pObj->field_0x68.z * pObj->field_0x74.y;
        a.y = pObj->field_0x68.z * pObj->field_0x74.x - pObj->field_0x68.x * pObj->field_0x74.z;
        a.z = pObj->field_0x68.x * pObj->field_0x74.y - pObj->field_0x68.y * pObj->field_0x74.x;

        nw4r::math::VEC3 b;
        b.x = pObj->field_0x74.y * pObj->field_0x5C.z - pObj->field_0x74.z * pObj->field_0x5C.y;
        b.y = pObj->field_0x74.z * pObj->field_0x5C.x - pObj->field_0x74.x * pObj->field_0x5C.z;
        b.z = pObj->field_0x74.x * pObj->field_0x5C.y - pObj->field_0x74.y * pObj->field_0x5C.x;

        nw4r::math::VEC3 c;
        c.x = pObj->field_0x5C.y * pObj->field_0x68.z - pObj->field_0x5C.z * pObj->field_0x68.y;
        c.y = pObj->field_0x5C.z * pObj->field_0x68.x - pObj->field_0x5C.x * pObj->field_0x68.z;
        c.z = pObj->field_0x5C.x * pObj->field_0x68.y - pObj->field_0x5C.y * pObj->field_0x68.x;

        len = sqrt(a.LenSq());
        f32 invA = 1.0f / len;
        pObj->field_0x5C.x = (pObj->field_0x5C.x + invA * a.x) * 0.5f;
        pObj->field_0x5C.y = (pObj->field_0x5C.y + invA * a.y) * 0.5f;
        pObj->field_0x5C.z = (pObj->field_0x5C.z + invA * a.z) * 0.5f;

        f32 lenB = sqrt(b.LenSq());
        f32 invB = 1.0f / lenB;
        pObj->field_0x68.x = (pObj->field_0x68.x + invB * b.x) * 0.5f;
        pObj->field_0x68.y = (pObj->field_0x68.y + invB * b.y) * 0.5f;
        pObj->field_0x68.z = (pObj->field_0x68.z + invB * b.z) * 0.5f;
        len += lenB;

        f32 lenC = sqrt(c.LenSq());
        f32 invC = 1.0f / lenC;
        pObj->field_0x74.x = (pObj->field_0x74.x + invC * c.x) * 0.5f;
        pObj->field_0x74.y = (pObj->field_0x74.y + invC * c.y) * 0.5f;
        pObj->field_0x74.z = (pObj->field_0x74.z + invC * c.z) * 0.5f;
        len += lenC;
    } while (len < limit);
}

/**
 * @brief The part of a bowling physics body cleared by fn_80329088
 */
struct Unk80329088Motion {
    nw4r::math::VEC3 position;           // at 0x00
    nw4r::math::VEC3 linearVelocity;     // at 0x0C
    nw4r::math::VEC3 previousPosition;   // at 0x18
    nw4r::math::VEC3 minPositionDelta;   // at 0x24
    nw4r::math::VEC3 maxPositionDelta;   // at 0x30
    nw4r::math::VEC3 minVelocityDelta;   // at 0x3C
    nw4r::math::VEC3 maxVelocityDelta;   // at 0x48
    f32 linearDamping;                   // at 0x54
    nw4r::math::VEC3 basisX;             // at 0x58
    nw4r::math::VEC3 basisY;             // at 0x64
    nw4r::math::VEC3 basisZ;             // at 0x70
    nw4r::math::VEC3 angularVelXY;       // at 0x7C
    nw4r::math::VEC3 angularVelYZ;       // at 0x88
    nw4r::math::VEC3 angularVelZX;       // at 0x94
    nw4r::math::VEC3 minAngularDeltaXY;  // at 0xA0
    nw4r::math::VEC3 maxAngularDeltaXY;  // at 0xAC
    nw4r::math::VEC3 minAngularDeltaYZ;  // at 0xB8
    nw4r::math::VEC3 maxAngularDeltaYZ;  // at 0xC4
    nw4r::math::VEC3 minAngularDeltaZX;  // at 0xD0
    nw4r::math::VEC3 maxAngularDeltaZX;  // at 0xDC
    f32 angularDamping;                  // at 0xE8
    f32 angularResponseScale;            // at 0xEC
    f32 interactionRadius;               // at 0xF0
};

/**
 * @brief A bowling physics body
 */
struct Unk80329088 {
    void* vtable;                 // at 0x00
    Unk80329088Motion motion;     // at 0x04
    u8 flags;                     // at 0xF8
};

/**
 * @brief Resets a bowling physics body
 *
 * @param pBody Body to reset
 * @param interactionRadius Interaction radius
 * @param angularResponseScale Angular response scale
 * @param linearDamping Linear damping
 * @param angularDamping Angular damping
 */
extern "C" void fn_80329088(Unk80329088* pBody, f32 interactionRadius, f32 angularResponseScale,
                            f32 linearDamping, f32 angularDamping) {
    Unk80329088Motion* pMotion = &pBody->motion;

    memset(pMotion, 0, sizeof(Unk80329088Motion));

    pMotion->linearDamping = linearDamping;
    pMotion->angularDamping = angularDamping;
    pMotion->interactionRadius = interactionRadius;
    pMotion->angularResponseScale = angularResponseScale;

    pMotion->basisX = nw4r::math::VEC3(1.0f, 0.0f, 0.0f);
    pMotion->basisY = nw4r::math::VEC3(0.0f, 1.0f, 0.0f);
    pMotion->basisZ = nw4r::math::VEC3(0.0f, 0.0f, 1.0f);

    pBody->flags = 0;
}

/**
 * @brief Projects the basis of a physics body onto a rotation matrix and
 * clamps the result
 *
 * @param pObj Object operated on
 * @param pVecB Second input vector
 * @param pVecA First input vector
 */
extern "C" void fn_803284C4(Unk80329184* pObj, nw4r::math::VEC3* pVecB,
                            nw4r::math::VEC3* pVecA) {
    nw4r::math::VEC3* p0 = &pObj->field_0x5C;
    nw4r::math::VEC3* p1 = &pObj->field_0x68;
    nw4r::math::VEC3* p2 = &pObj->field_0x74;

    nw4r::math::VEC3 row0(1.0f, 0.0f, 0.0f);
    nw4r::math::VEC3 row1(0.0f, 1.0f, 0.0f);
    nw4r::math::VEC3 row2(0.0f, 0.0f, 1.0f);
    fn_80327F0C(pObj, &row0, &row1, &row2, pVecB, pVecA);

    nw4r::math::VEC3 delta;
    f32 inv;
    f32 value;

    delta.x = row0.x * p0->x + row1.x * p0->y +
              row2.x * p0->z - p0->x;
    delta.y = row0.y * p0->x + row1.y * p0->y +
              row2.y * p0->z - p0->y;
    delta.z = row0.z * p0->x + row1.z * p0->y +
              row2.z * p0->z - p0->z;
    inv = 1.0f / (delta.x * p0->x + delta.y * p0->y +
                  delta.z * p0->z + 1.0f);
    value = (delta.x * p1->x + delta.y * p1->y +
             delta.z * p1->z) * inv;
    if (value < pObj->field_0xA4.x) {
        pObj->field_0xA4.x = value;
    } else if (value > pObj->field_0xB0.x) {
        pObj->field_0xB0.x = value;
    }

    delta.x = row0.x * p1->x + row1.x * p1->y +
              row2.x * p1->z - p1->x;
    delta.y = row0.y * p1->x + row1.y * p1->y +
              row2.y * p1->z - p1->y;
    delta.z = row0.z * p1->x + row1.z * p1->y +
              row2.z * p1->z - p1->z;
    inv = 1.0f / (delta.x * p1->x + delta.y * p1->y +
                  delta.z * p1->z + 1.0f);
    value = (delta.x * p2->x + delta.y * p2->y +
             delta.z * p2->z) * inv;
    if (value < pObj->field_0xA4.y) {
        pObj->field_0xA4.y = value;
    } else if (value > pObj->field_0xB0.y) {
        pObj->field_0xB0.y = value;
    }

    value = (delta.x * p0->x + delta.y * p0->y +
             delta.z * p0->z) * inv;
    if (value < pObj->field_0xBC.x) {
        pObj->field_0xBC.x = value;
    } else if (value > pObj->field_0xC8.x) {
        pObj->field_0xC8.x = value;
    }

    value = (delta.x * p1->x + delta.y * p1->y +
             delta.z * p1->z) * inv;
    if (value < pObj->field_0xBC.y) {
        pObj->field_0xBC.y = value;
    } else if (value > pObj->field_0xC8.y) {
        pObj->field_0xC8.y = value;
    }

    delta.x = row0.x * p2->x + row1.x * p2->y +
              row2.x * p2->z - p2->x;
    delta.y = row0.y * p2->x + row1.y * p2->y +
              row2.y * p2->z - p2->y;
    delta.z = row0.z * p2->x + row1.z * p2->y +
              row2.z * p2->z - p2->z;
    inv = 1.0f / (delta.x * p2->x + delta.y * p2->y +
                  delta.z * p2->z + 1.0f);
    value = (delta.x * p0->x + delta.y * p0->y +
             delta.z * p0->z) * inv;
    if (value < pObj->field_0xD4.x) {
        pObj->field_0xD4.x = value;
    } else if (value > pObj->field_0xE0.x) {
        pObj->field_0xE0.x = value;
    }

    value = (delta.x * p1->x + delta.y * p1->y +
             delta.z * p1->z) * inv;
    if (value < pObj->field_0xD4.y) {
        pObj->field_0xD4.y = value;
    } else if (value > pObj->field_0xE0.y) {
        pObj->field_0xE0.y = value;
    }
}

/**
 * @brief Integrates the deltas of a physics body into its motion state
 *
 * @param pBody Body to integrate
 */
extern "C" void fn_80328C00(Bowling::PhysicsBody* pBody) {
    pBody->position += pBody->minPositionDelta + pBody->maxPositionDelta;
    pBody->linearVelocity *= pBody->linearDamping;
    pBody->linearVelocity += pBody->minVelocityDelta + pBody->maxVelocityDelta;
    pBody->angularVelXY *= pBody->angularDamping;
    pBody->angularVelYZ *= pBody->angularDamping;
    pBody->angularVelZX *= pBody->angularDamping;

    pBody->angularVelXY.x +=
        pBody->minAngularDeltaXY.x + pBody->maxAngularDeltaXY.x;
    pBody->angularVelXY.y +=
        pBody->minAngularDeltaXY.y + pBody->maxAngularDeltaXY.y;
    pBody->angularVelYZ.x +=
        pBody->minAngularDeltaYZ.x + pBody->maxAngularDeltaYZ.x;
    pBody->angularVelYZ.y +=
        pBody->minAngularDeltaYZ.y + pBody->maxAngularDeltaYZ.y;
    pBody->angularVelZX.x +=
        pBody->minAngularDeltaZX.x + pBody->maxAngularDeltaZX.x;
    pBody->angularVelZX.y +=
        pBody->minAngularDeltaZX.y + pBody->maxAngularDeltaZX.y;
}

/**
 * @brief Integrates the motion of a physics body and resets its deltas
 *
 * @param pBody Body to integrate
 */
// TODO(fork): 98% registers: the basis update materializes one address fewer than the retail code
extern "C" void fn_80328D98(Bowling::PhysicsBody* pBody) {
    nw4r::math::VEC3* pBasis = &pBody->basisX;

    pBody->previousPosition = pBody->position;
    pBody->position += pBody->linearVelocity;

    pBasis[0] += pBasis[1] * pBody->angularVelXY.x +
                 pBasis[2] * pBody->angularVelXY.y;
    pBasis[1] += pBasis[2] * pBody->angularVelYZ.x +
                 pBasis[0] * pBody->angularVelYZ.y;
    pBasis[2] += pBasis[0] * pBody->angularVelZX.x +
                 pBasis[1] * pBody->angularVelZX.y;

    fn_80328994((Unk80329184*)pBody);

    pBody->minPositionDelta = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pBody->maxPositionDelta = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pBody->minVelocityDelta = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pBody->maxVelocityDelta = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pBody->minAngularDeltaXY = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pBody->maxAngularDeltaXY = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pBody->minAngularDeltaYZ = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pBody->maxAngularDeltaYZ = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pBody->minAngularDeltaZX = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pBody->maxAngularDeltaZX = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
}
