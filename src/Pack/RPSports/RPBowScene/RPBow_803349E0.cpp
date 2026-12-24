#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPAudio.h>
#include <Pack/RPKernel.h>

using nw4r::math::VEC3;
using Bowling::BvhContact;
using Bowling::BvhData;
using Bowling::BvhEntryHeader;
using Bowling::BvhPrism;

extern "C" s32 fn_80334EFC(const BvhEntryHeader* pKCol, BvhContact* pArray,
                           s32* pCount, s32 maxCount, BvhPrism* pPrism,
                           const VEC3& rCenter, f32 radius);

/**
 * @brief Takes a copy of the data header and turns its offsets into pointers
 *
 * @param pKCol Collision object
 * @param pData Data to copy
 */
extern "C" void fn_80335CE4(BvhEntryHeader* pKCol, const BvhData* pData) {
    if (pData == NULL) {
        return;
    }

    if (pKCol->pEntry != NULL) {
        return;
    }

    pKCol->pEntry = const_cast<BvhData*>(pData);
    pKCol->data = *pData;
    pKCol->pEntry = &pKCol->data;

    u32 base = reinterpret_cast<u32>(pData);
    BvhData* pCopy = pKCol->pEntry;
    pCopy->pPositions = reinterpret_cast<VEC3*>(base + reinterpret_cast<u32>(pData->pPositions));
    pCopy->pNormals = reinterpret_cast<VEC3*>(base + reinterpret_cast<u32>(pData->pNormals));
    pCopy->pPrisms = reinterpret_cast<BvhPrism*>(base + reinterpret_cast<u32>(pData->pPrisms));
    pCopy->pBlocks = reinterpret_cast<s32*>(base + reinterpret_cast<u32>(pData->pBlocks));
}

static inline s32 IsCollected(const BvhContact* pArray, s32 count, const BvhPrism* pPrism) {
    s32 found = 0;
    for (s32 i = 0; i < count; i++, pArray++) {
        if (pArray->pPrism == pPrism) {
            found = 1;
            break;
        }
    }
    return found;
}

/**
 * @brief Collects the prisms inside a sphere, skipping the ones facing away
 *
 * @param pKCol Collision object
 * @param pArray Contact array to append to
 * @param maxCount Capacity of the contact array
 * @param pCenter Sphere center
 * @param radius Sphere radius
 * @return Number of contacts collected
 */
extern "C" s32 fn_803358B4(const BvhEntryHeader* pKCol, BvhContact* pArray, s32 maxCount,
                           const Vec* pCenter, f32 radius) {
    VEC3 center(*pCenter);
    const BvhData* pData = pKCol->pEntry;
    VEC3 min;
    VEC3 max;
    VEC3* pCenterPtr = &center;
    s32 iMinX, iMinY, iMinZ;
    s32 iMaxX, iMaxY, iMaxZ;
    u32 x, y, z;
    s32 count = 0;
    s32 step;
    s32 stepX;
    s32 bestY;
    s32 bestZ;
    s32 maxYStep;
    u16* pList;
    u16* pBestList = NULL;
    u16* pPrevList = NULL;

    min.x = center.x - radius;
    min.y = center.y - radius;
    min.z = center.z - radius;
    max.x = center.x + radius;
    max.y = center.y + radius;
    max.z = center.z + radius;
    iMinX = static_cast<s32>(min.x - pData->areaMin.x);
    if (--iMinX < 0) {
        iMinX = 0;
    }
    iMinY = static_cast<s32>(min.y - pData->areaMin.y);
    if (--iMinY < 0) {
        iMinY = 0;
    }
    iMinZ = static_cast<s32>(min.z - pData->areaMin.z);
    if (--iMinZ < 0) {
        iMinZ = 0;
    }
    iMaxX = static_cast<s32>(max.x - pData->areaMin.x);
    if (++iMaxX > ~pData->areaMaskX) {
        iMaxX = ~pData->areaMaskX;
    }
    iMaxY = static_cast<s32>(max.y - pData->areaMin.y);
    if (++iMaxY > ~pData->areaMaskY) {
        iMaxY = ~pData->areaMaskY;
    }
    iMaxZ = static_cast<s32>(max.z - pData->areaMin.z);
    if (++iMaxZ > ~pData->areaMaskZ) {
        iMaxZ = ~pData->areaMaskZ;
    }

    if (iMinX >= iMaxX || iMinY >= iMaxY || iMinZ >= iMaxZ) {
        return 0;
    }

    z = iMinZ;
    do {
        bestZ = 0xF4240;
        y = iMinY;
        do {
            bestY = 0xF4240;
            maxYStep = 0;
            x = iMinX;
            do {
                u8* pNode = reinterpret_cast<u8*>(pData->pBlocks);
                u32 shift = pData->blockShift;
                u32 offset = (((z >> shift) << pData->xyShift) |
                              ((y >> shift) << pData->xShift) | (x >> shift)) *
                             4;
                s32 value;
                while ((value = *reinterpret_cast<s32*>(pNode + offset)) >= 0) {
                    pNode += value;
                    --shift;
                    offset = ((((z >> shift) & 1) << 2) | (((y >> shift) & 1) << 1) |
                              ((x >> shift) & 1)) *
                             4;
                }
                pList = reinterpret_cast<u16*>(pNode + (static_cast<u32>(value) & 0x7FFFFFFF));
                s32 mask = (1 << shift) - 1;
                step = 1 << shift;
                s32 zStep = step - (z & mask);
                stepX = step - (x & mask);
                s32 yStep = step - (y & mask);
                if (zStep < bestZ) {
                    bestZ = zStep;
                }
                if (yStep < bestY) {
                    bestY = yStep;
                }
                if (yStep > maxYStep && pList[1] != 0) {
                    maxYStep = yStep;
                    pBestList = pList;
                }
                if (pList != pPrevList) {
                    while (*++pList != 0) {
                        BvhPrism* pPrism = pData->pPrisms + *pList;
                        if (pPrism->attribute == 8) {
                            if (pCenter->x < 8.75682f) {
                                if (pKCol->pEntry->pNormals[pPrism->faceIndex].x > 0.0f) {
                                    continue;
                                }
                            } else if (pKCol->pEntry->pNormals[pPrism->faceIndex].x < 0.0f) {
                                continue;
                            }
                        }
                        if (!IsCollected(pArray, count, pPrism)) {
                            fn_80334EFC(pKCol, pArray, &count, maxCount, pPrism,
                                        *pCenterPtr, radius);
                        }
                    }
                }
                x += stepX;
            } while (x <= iMaxX);
            y += bestY;
            pPrevList = pBestList;
        } while (y <= iMaxY);
        z += bestZ;
    } while (z <= iMaxZ);
    return count;
}

/**
 * @brief Collects the prisms inside a sphere
 */
extern "C" s32 fn_8033554C(const BvhEntryHeader* pKCol, BvhContact* pArray, s32 maxCount,
                           const Vec* pCenter, f32 radius) {
    VEC3 center(*pCenter);
    const BvhData* pData = pKCol->pEntry;
    VEC3 min;
    VEC3 max;
    VEC3* pCenterPtr = &center;
    s32 iMinX, iMinY, iMinZ;
    s32 iMaxX, iMaxY, iMaxZ;
    u32 x, y, z;
    s32 count = 0;
    s32 step;
    s32 stepX;
    s32 bestY;
    s32 bestZ;
    s32 maxYStep;
    u16* pList;
    u16* pBestList = NULL;
    u16* pPrevList = NULL;

    min.x = center.x - radius;
    min.y = center.y - radius;
    min.z = center.z - radius;
    max.x = center.x + radius;
    max.y = center.y + radius;
    max.z = center.z + radius;
    iMinX = static_cast<s32>(min.x - pData->areaMin.x);
    if (iMinX < 0) {
        iMinX = 0;
    }
    iMinY = static_cast<s32>(min.y - pData->areaMin.y);
    if (iMinY < 0) {
        iMinY = 0;
    }
    iMinZ = static_cast<s32>(min.z - pData->areaMin.z);
    if (iMinZ < 0) {
        iMinZ = 0;
    }
    iMaxX = static_cast<s32>(max.x - pData->areaMin.x);
    if (iMaxX > ~pData->areaMaskX) {
        iMaxX = ~pData->areaMaskX;
    }
    iMaxY = static_cast<s32>(max.y - pData->areaMin.y);
    if (iMaxY > ~pData->areaMaskY) {
        iMaxY = ~pData->areaMaskY;
    }
    iMaxZ = static_cast<s32>(max.z - pData->areaMin.z);
    if (iMaxZ > ~pData->areaMaskZ) {
        iMaxZ = ~pData->areaMaskZ;
    }

    if (iMinX >= iMaxX || iMinY >= iMaxY || iMinZ >= iMaxZ) {
        return 0;
    }

    z = iMinZ;
    do {
        bestZ = 0xF4240;
        y = iMinY;
        do {
            bestY = 0xF4240;
            maxYStep = 0;
            x = iMinX;
            do {
                u8* pNode = reinterpret_cast<u8*>(pData->pBlocks);
                u32 shift = pData->blockShift;
                u32 offset = (((z >> shift) << pData->xyShift) |
                              ((y >> shift) << pData->xShift) | (x >> shift)) *
                             4;
                s32 value;
                while ((value = *reinterpret_cast<s32*>(pNode + offset)) >= 0) {
                    pNode += value;
                    --shift;
                    offset = ((((z >> shift) & 1) << 2) | (((y >> shift) & 1) << 1) |
                              ((x >> shift) & 1)) *
                             4;
                }
                pList = reinterpret_cast<u16*>(pNode + (static_cast<u32>(value) & 0x7FFFFFFF));
                s32 mask = (1 << shift) - 1;
                step = 1 << shift;
                s32 zStep = step - (z & mask);
                stepX = step - (x & mask);
                s32 yStep = step - (y & mask);
                if (zStep < bestZ) {
                    bestZ = zStep;
                }
                if (yStep < bestY) {
                    bestY = yStep;
                }
                if (yStep > maxYStep && pList[1] != 0) {
                    maxYStep = yStep;
                    pBestList = pList;
                }
                if (pList != pPrevList) {
                    while (*++pList != 0) {
                        BvhPrism* pPrism = pData->pPrisms + *pList;
                        if (!IsCollected(pArray, count, pPrism)) {
                            fn_80334EFC(pKCol, pArray, &count, maxCount, pPrism,
                                        *pCenterPtr, radius);
                        }
                    }
                }
                x += stepX;
            } while (x <= iMaxX);
            y += bestY;
            pPrevList = pBestList;
        } while (y <= iMaxY);
        z += bestZ;
    } while (z <= iMaxZ);
    return count;
}

/**
 * @brief Dot product of two vectors
 */
static inline f32 Dot(const VEC3& rA, const VEC3& rB) {
    return rA.x * rB.x + rA.y * rB.y + rA.z * rB.z;
}

/**
 * @brief Solves the closest point on the plane spanned by two unit vectors
 *
 * @param pOut Closest point
 * @param projU Projection of the point on the first vector
 * @param projV Projection of the point on the second vector
 * @param uv Dot product of the two vectors
 * @param rU First spanning vector
 * @param rV Second spanning vector
 */
static inline void SolveContact(VEC3* pOut, f32 projU, f32 projV, f32 uv,
                                const VEC3& rU, const VEC3& rV) {
    f32 denom = uv * uv - 1.0f;
    f32 coefV = (uv * projU - projV) / denom;
    f32 coefU = projU - coefV * uv;
    pOut->x = coefU * rU.x + coefV * rV.x;
    pOut->y = coefU * rU.y + coefV * rV.y;
    pOut->z = coefU * rU.z + coefV * rV.z;
}

/**
 * @brief Tests a sphere against the pin's three side directions
 *
 * The sphere center is given relative to a point of the pin. Each side
 * direction is a plane the sphere must stay behind; the axis picks the plane
 * whose projection is the largest and then solves the circle intersection on
 * the plane spanned by the two other directions.
 *
 * @param pOut Contact points, distance and index
 * @param pA Sphere center
 * @param pB Point copied to the output
 * @param pC Axis from the sphere center to the pin
 * @param pD First side direction
 * @param pE Second side direction
 * @param pF Third side direction
 * @param radius Sphere radius
 * @param height Offset of the second side direction
 * @return Whether the sphere touches the pin
 */
// TODO(fork): 97.48% registers: the axis dispatch, the out-of-line bodies and the shared sqrt tail now read as
// retail does; what is left is the colouring of delta (retail's x/y/z in f5/f8/f25, this body's in f25/f6/f26)
// and the load order of the three SolveContact blocks that follows it.
extern "C" bool fn_803349E0(BvhContact* pOut, const VEC3* pA, const VEC3* pB,
                           const VEC3* pC, const VEC3* pD, const VEC3* pE,
                           const VEC3* pF, f32 radius, f32 height) {
    VEC3 delta;
    f32 proj[4];
    f32 lenSq;
    f32 len;
    f32 dist;
    f32 uv;
    f32 radiusSq = radius * radius;

    delta.x = pA->x - pB->x;
    delta.y = pA->y - pB->y;
    delta.z = pA->z - pB->z;

    proj[1] = Dot(delta, *pD);
    if (proj[1] >= radius) {
        return false;
    }

    proj[2] = Dot(delta, *pF);
    if (proj[2] >= radius) {
        return false;
    }

    proj[3] = Dot(delta, *pE) - height;
    if (proj[3] >= radius) {
        return false;
    }

    proj[0] = Dot(delta, *pC);
    dist = radius - proj[0];
    if (dist < 0.0f || dist > 1.8f) {
        return false;
    }

    if (proj[1] > proj[2]) {
        if (proj[1] > proj[3]) {
            goto axisD;
        } else {
            goto axisE;
        }
    } else if (proj[2] > proj[3]) {
        goto axisF;
    } else {
        goto axisE;
    }

axisD:
    if (proj[1] <= 0.0f) {
        goto output;
    }
    if (proj[2] > proj[3]) {
        uv = Dot(*pD, *pF);
        if (uv * proj[1] > proj[2]) {
            goto lenD;
        } else {
            goto solveDF;
        }
    }
    uv = Dot(*pD, *pE);
    if (uv * proj[1] > proj[3]) {
        goto lenD;
    } else {
        goto solveDE;
    }

axisF:
    if (proj[2] <= 0.0f) {
        goto output;
    }
    if (proj[3] > proj[1]) {
        uv = Dot(*pF, *pE);
        if (uv * proj[2] > proj[3]) {
            goto lenF;
        } else {
            goto solveFE;
        }
    }
    uv = Dot(*pF, *pD);
    if (uv * proj[2] > proj[1]) {
        goto lenF;
    } else {
        goto solveDF;
    }

axisE:
    if (proj[3] <= 0.0f) {
        goto output;
    }
    if (proj[1] > proj[2]) {
        uv = Dot(*pE, *pD);
        if (uv * proj[3] > proj[1]) {
            goto lenE;
        } else {
            goto solveDE;
        }
    }
    uv = Dot(*pE, *pF);
    if (uv * proj[3] > proj[2]) {
        goto lenE;
    } else {
        goto solveFE;
    }

lenD:
    if (proj[1] > proj[0]) {
        return false;
    }
    lenSq = radiusSq - proj[1] * proj[1];
    goto haveLen;
lenF:
    if (proj[2] > proj[0]) {
        return false;
    }
    lenSq = radiusSq - proj[2] * proj[2];
    goto haveLen;
lenE:
    if (proj[3] > proj[0]) {
        return false;
    }
    lenSq = radiusSq - proj[3] * proj[3];
    goto haveLen;

solveDF:
    SolveContact(&delta, proj[2], proj[1], uv, *pF, *pD);
    goto contactDone;
solveDE:
    SolveContact(&delta, proj[1], proj[3], uv, *pD, *pE);
    goto contactDone;
solveFE:
    SolveContact(&delta, proj[3], proj[2], uv, *pE, *pF);

contactDone:
    lenSq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    len = sqrt(lenSq);
    if (len > proj[0] || len >= radius) {
        return false;
    }
    lenSq = radiusSq - lenSq;

haveLen:
    len = sqrt(lenSq);
    dist = len - proj[0];
    if (dist < 0.0f) {
        return false;
    }

output:
    pOut->point = *pB;
    pOut->normal = *pC;
    pOut->distance = dist;
    pOut->attribute = 0;
    return true;
}

/**
 * @brief Collects the closest contact of a sphere against an object's directions
 *
 * @param ppMgr Grid to query
 * @param pArray Contact array to append to
 * @param pCount Number of contacts in the array
 * @param maxCount Capacity of the array
 * @param pFound Object with the direction indices and height
 * @param pCenter Sphere center
 * @param radius Sphere radius
 * @return Whether a contact was produced
 */
// TODO(fork): 98.07% registers: the colouring of delta (retail's x/y/z in f0/f8/f7) and the load order
// of the dot products that follows it; one extra instruction where the face normal's y is tested.
extern "C" s32 fn_80334EFC(const BvhEntryHeader* pKCol, BvhContact* pArray,
                           s32* pCount, s32 maxCount, BvhPrism* pPrism,
                           const VEC3& rCenter, f32 radius) {
    const BvhData* pData = pKCol->pEntry;
    VEC3* pBase = pData->pPositions + pPrism->positionIndex;
    VEC3* pDirA;
    VEC3* pDirB;
    VEC3* pDirC;
    VEC3* pDirD;
    VEC3 delta;
    f32 proj[4];
    f32 dist;
    f32 lenSq;
    f32 len;
    f32 uv;
    f32 radiusSq = radius * radius;

    delta.x = rCenter.x - pBase->x;
    delta.y = rCenter.y - pBase->y;
    delta.z = rCenter.z - pBase->z;

    pDirA = pData->pNormals + pPrism->edgeIndex1;
    proj[1] = Dot(delta, *pDirA);
    if (proj[1] >= radius) {
        return 0;
    }

    pDirB = pData->pNormals + pPrism->edgeIndex2;
    proj[2] = Dot(delta, *pDirB);
    if (proj[2] >= radius) {
        return 0;
    }

    pDirC = pData->pNormals + pPrism->edgeIndex3;
    proj[3] = Dot(delta, *pDirC) - pPrism->height;
    if (proj[3] >= radius) {
        return 0;
    }

    pDirD = pData->pNormals + pPrism->faceIndex;
    proj[0] = Dot(delta, *pDirD);
    dist = radius - proj[0];
    if (pDirD->y > 0.1f) {
        if (dist < 0.0f || dist > 1.8f * pData->field_0x10) {
            return 0;
        }
    } else {
        if (dist < 0.0f || dist > pData->field_0x10) {
            return 0;
        }
    }

    if (proj[1] > proj[2]) {
        if (proj[1] > proj[3]) {
            goto axisA;
        } else {
            goto axisC;
        }
    } else if (proj[2] > proj[3]) {
        goto axisB;
    } else {
        goto axisC;
    }

axisA:
    if (proj[1] <= 0.0f) {
        goto output;
    }
    if (proj[2] > proj[3]) {
        uv = Dot(*pDirA, *pDirB);
        if (uv * proj[1] > proj[2]) {
            goto lenA;
        } else {
            goto solveAB;
        }
    }
    uv = Dot(*pDirA, *pDirC);
    if (uv * proj[1] > proj[3]) {
        goto lenA;
    } else {
        goto solveAC;
    }

axisB:
    if (proj[2] <= 0.0f) {
        goto output;
    }
    if (proj[3] > proj[1]) {
        uv = Dot(*pDirB, *pDirC);
        if (uv * proj[2] > proj[3]) {
            goto lenB;
        } else {
            goto solveBC;
        }
    }
    uv = Dot(*pDirB, *pDirA);
    if (uv * proj[2] > proj[1]) {
        goto lenB;
    } else {
        goto solveAB;
    }

axisC:
    if (proj[3] <= 0.0f) {
        goto output;
    }
    if (proj[1] > proj[2]) {
        uv = Dot(*pDirC, *pDirA);
        if (uv * proj[3] > proj[1]) {
            goto lenC;
        } else {
            goto solveAC;
        }
    }
    uv = Dot(*pDirC, *pDirB);
    if (uv * proj[3] > proj[2]) {
        goto lenC;
    } else {
        goto solveBC;
    }

lenA:
    if (proj[1] > proj[0]) {
        return 0;
    }
    lenSq = radiusSq - proj[1] * proj[1];
    goto haveLen;
lenB:
    if (proj[2] > proj[0]) {
        return 0;
    }
    lenSq = radiusSq - proj[2] * proj[2];
    goto haveLen;
lenC:
    if (proj[3] > proj[0]) {
        return 0;
    }
    lenSq = radiusSq - proj[3] * proj[3];
    goto haveLen;

solveAB:
    SolveContact(&delta, proj[2], proj[1], uv, *pDirB, *pDirA);
    goto contactDone;
solveAC:
    SolveContact(&delta, proj[1], proj[3], uv, *pDirA, *pDirC);
    goto contactDone;
solveBC:
    SolveContact(&delta, proj[3], proj[2], uv, *pDirC, *pDirB);

contactDone:
    lenSq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    len = sqrt(lenSq);
    if (len > proj[0] || len >= radius) {
        return 0;
    }
    lenSq = radiusSq - lenSq;

haveLen:
    len = sqrt(lenSq);
    dist = len - proj[0];
    if (dist < 0.0f) {
        return 0;
    }

output:
    if (*pCount < maxCount) {
        pArray[*pCount].point.x = pBase->x;
        pArray[*pCount].point.y = pBase->y;
        pArray[*pCount].point.z = pBase->z;
        pArray[*pCount].normal.x = pDirD->x;
        pArray[*pCount].normal.y = pDirD->y;
        pArray[*pCount].normal.z = pDirD->z;
        pArray[*pCount].distance = dist;
        pArray[*pCount].attribute = pPrism->attribute;
        pArray[*pCount].pPrism = pPrism;
    }
    (*pCount)++;
    return 1;
}
