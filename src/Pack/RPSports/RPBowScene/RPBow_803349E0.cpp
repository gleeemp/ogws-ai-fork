#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPAudio.h>
#include <Pack/RPKernel.h>

/**
 * @brief Compound member of the data blob copied by this unit
 */
struct Unk80335CE4Pair {
    u32 field_0x00;  // offset 0x0, size 0x4
    u32 field_0x04;  // offset 0x4, size 0x4
};

/**
 * @brief Data blob copied by this unit
 */
struct Unk80335CE4Data {
    // total size: 0x3C
    u32 field_0x00;  // offset 0x0, size 0x4
    u32 field_0x04;  // offset 0x4, size 0x4
    u32 field_0x08;  // offset 0x8, size 0x4
    u32 field_0x0C;  // offset 0xC, size 0x4
    f32 field_0x10;  // offset 0x10, size 0x4
    Unk80335CE4Pair field_0x14;  // offset 0x14, size 0x8
    u32 field_0x1C;  // offset 0x1C, size 0x4
    u32 field_0x20;  // offset 0x20, size 0x4
    u32 field_0x24;  // offset 0x24, size 0x4
    u32 field_0x28;  // offset 0x28, size 0x4
    u32 field_0x2C;  // offset 0x2C, size 0x4
    u32 field_0x30;  // offset 0x30, size 0x4
    u32 field_0x34;  // offset 0x34, size 0x4
    f32 field_0x38;  // offset 0x38, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk80335CE4 {
    // total size: 0x40
    void* pData;             // offset 0x0, size 0x4
    Unk80335CE4Data data;    // offset 0x4, size 0x3C
};
// TODO(fork): 75.09% registers: frame 0xb0 vs 0xd0 and the loop registers differ; the structure matches.

struct Vec3 {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

/**
 * @brief Registered object entry of the spatial query
 */
struct Unk3554CEntry {
    Vec3 pointA; // at 0x0
    Vec3 pointB; // at 0xC
    f32 distance; // at 0x18
    u16 index; // at 0x1C
    u16 unk1E; // at 0x1E
    void* field_0x20; // at 0x20
};

/**
 * @brief Object stored in the spatial query tree
 */
struct Unk3554CObject {
    u8 unk00[0x2];        // at 0x0
    u16 field_0x02;       // at 0x2
    u8 unk04[0x6 - 0x4];  // at 0x4
    u16 field_0x06;       // at 0x6
    u8 unk08[0xE - 0x8];  // at 0x8
    u16 field_0x0E;       // at 0xE
};

/**
 * @brief Entry of the object lookup array
 */
struct Unk3554CFound {
    f32 field_0x00; // at 0x0
    u16 field_0x04; // at 0x4
    u16 field_0x06; // at 0x6
    u16 field_0x08; // at 0x8
    u16 field_0x0A; // at 0xA
    u16 field_0x0C; // at 0xC
    u16 field_0x0E; // at 0xE
};

/**
 * @brief Spatial query tree of this unit
 */
struct Unk3554CMgr {
    Vec3* field_0x00; // at 0x0
    Vec3* field_0x04; // at 0x4
    Unk3554CFound* field_0x08; // at 0x8
    s32* field_0x0C; // at 0xC
    f32 field_0x10;  // at 0x10
    f32 field_0x14;  // at 0x14
    f32 field_0x18;  // at 0x18
    f32 field_0x1C;  // at 0x1C
    s32 field_0x20;  // at 0x20
    s32 field_0x24;  // at 0x24
    s32 field_0x28;  // at 0x28
    s32 field_0x2C;  // at 0x2C
    s32 field_0x30;  // at 0x30
    s32 field_0x34;  // at 0x34
};

extern "C" s32 fn_80334EFC(Unk3554CMgr** ppMgr, Unk3554CEntry* pArray,
                           s32* pCount, s32 maxCount, Unk3554CFound* pFound,
                           const Vec3* pCenter, f32 radius);

extern "C" f32 lbl_804C6298;

/**
 * @brief Copies a data blob into this object and fixes up its offsets
 *
 * @param pObj Unknown object
 * @param pData Data blob to copy
 */
extern "C" void fn_80335CE4(Unk80335CE4* pObj, const Unk80335CE4Data* pData) {
    if (pData == NULL) {
        return;
    }

    if (pObj->pData != NULL) {
        return;
    }

    Unk80335CE4Data* pData2 = &pObj->data;

    pObj->pData = (void*)pData;
    *pData2 = *pData;

    pObj->pData = pData2;
    pData2->field_0x00 = (u32)((const u8*)pData + pData->field_0x00);
    pData2->field_0x04 = (u32)((const u8*)pData + pData->field_0x04);
    pData2->field_0x08 = (u32)((const u8*)pData + pData->field_0x08);
    pData2->field_0x0C = (u32)((const u8*)pData + pData->field_0x0C);
}

/**
 * @brief Collects the grid objects inside a sphere, skipping the ones facing away
 *
 * @param ppMgr Grid to query
 * @param pArray Contact array to append to
 * @param maxCount Capacity of the contact array
 * @param pCenter Sphere center
 * @param radius Sphere radius
 * @return Number of objects collected
 */
// TODO(fork): 71.18% registers: the bounds clamp and the hash walk match the sibling's shape, but retail spills
// the six clamped cell indices to its frame (0x60..0x6c) where this body keeps them in registers, so the frame is
// 0xb0 against 0xf0 and 228 instructions against 268.
extern "C" s32 fn_803358B4(Unk3554CMgr** ppMgr, Unk3554CEntry* pArray, s32 maxCount,
                           const Vec3* pCenter, f32 radius) {
    Unk3554CMgr* pMgr = *ppMgr;
    Vec3 center;
    f32 minX, minY, minZ;
    f32 maxX, maxY, maxZ;
    s32 iMinX, iMinY, iMinZ;
    s32 iMaxX, iMaxY, iMaxZ;
    s32 count = 0;
    s32 mask;
    s32 step;
    s32 bestY;
    s32 bestZ;
    Unk3554CObject* pObject;
    u16* pId;
    Unk3554CObject* pPrevObject = NULL;
    Unk3554CObject* pBestObject = NULL;
    u32 x, y, z;
    f32 xSplit = lbl_804C6298;
    f32 xLimit = 0.0f;

    center.x = pCenter->x;
    center.y = pCenter->y;
    center.z = pCenter->z;
    minX = center.x - radius;
    minY = center.y - radius;
    minZ = center.z - radius;
    maxX = center.x + radius;
    maxY = center.y + radius;
    maxZ = center.z + radius;
    iMinX = (s32)(minX - pMgr->field_0x14) - 1;
    if (iMinX < 0) {
        iMinX = 0;
    }
    iMinY = (s32)(minY - pMgr->field_0x18) - 1;
    if (iMinY < 0) {
        iMinY = 0;
    }
    iMinZ = (s32)(minZ - pMgr->field_0x1C) - 1;
    if (iMinZ < 0) {
        iMinZ = 0;
    }
    iMaxX = (s32)(maxX - pMgr->field_0x14) + 1;
    if (iMaxX > ~pMgr->field_0x20) {
        iMaxX = ~pMgr->field_0x20;
    }
    iMaxY = (s32)(maxY - pMgr->field_0x18) + 1;
    if (iMaxY > ~pMgr->field_0x24) {
        iMaxY = ~pMgr->field_0x24;
    }
    iMaxZ = (s32)(maxZ - pMgr->field_0x1C) + 1;
    if (iMaxZ > ~pMgr->field_0x28) {
        iMaxZ = ~pMgr->field_0x28;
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
            s32 maxYStep = 0;
            x = iMinX;
            do {
                u32 level = pMgr->field_0x2C;
                u32 offset = (((z >> level) << pMgr->field_0x34) |
                              ((y >> level) << pMgr->field_0x30) |
                              (x >> level)) << 2;
                s32* pNode = pMgr->field_0x0C;
                s32 entry;

                while ((entry = pNode[offset >> 2]) >= 0) {
                    pNode += offset >> 2;
                    level--;
                    offset = ((((z >> level) & 1) << 2) |
                              (((y >> level) & 1) << 1) |
                              ((x >> level) & 1)) << 2;
                }
                pObject = (Unk3554CObject*)((u8*)pNode + (entry & ~1));
                mask = (1 << level) - 1;
                step = (1 << level);
                s32 bestStep = step - (z & mask);
                if (bestStep < bestZ) {
                    bestZ = bestStep;
                }
                bestStep = step - (y & mask);
                if (bestStep < bestY) {
                    bestY = bestStep;
                }
                if (bestStep > maxYStep && pObject->field_0x02 != 0) {
                    maxYStep = bestStep;
                    pBestObject = pObject;
                }
                if (pObject != pPrevObject) {
                    pId = (u16*)pObject;
                    while (*++pId != 0) {
                        Unk3554CFound* pFound;
                        s32 found = 0;
                        s32 i;

                        pFound = pMgr->field_0x08 + *pId;
                        if (pFound->field_0x0E == 8) {
                            f32 value =
                                ((Vec3*)pMgr->field_0x04)[pFound->field_0x06].x;
                            if (center.x < xSplit) {
                                if (value > xLimit) {
                                    continue;
                                }
                            } else if (value < xLimit) {
                                continue;
                            }
                        }
                        for (i = 0; i < count; i++) {
                            if (pArray[i].field_0x20 == pFound) {
                                found = 1;
                                break;
                            }
                        }
                        if (found == 0) {
                            fn_80334EFC(ppMgr, pArray, &count, maxCount, pFound,
                                        &center, radius);
                        }
                    }
                }
                x += step - (x & mask);
            } while (x <= iMaxX);
            y += bestY;
            pPrevObject = pBestObject;
        } while (y <= iMaxY);
        z += bestZ;
    } while (z <= iMaxZ);
    return count;
}

extern "C" s32 fn_8033554C(Unk3554CMgr** ppMgr, Unk3554CEntry* pArray, s32 maxCount,
                           const Vec3* pCenter, f32 radius) {
    Unk3554CMgr* pMgr = *ppMgr;
    Vec3 center;
    f32 minX, minY, minZ;
    f32 maxX, maxY, maxZ;
    s32 iMinX, iMinY, iMinZ;
    s32 iMaxX, iMaxY, iMaxZ;
    s32 count = 0;
    s32 mask;
    s32 step;
    s32 bestY;
    s32 bestZ;
    Unk3554CObject* pObject;
    u16* pId;
    Unk3554CObject* pPrevObject = NULL;
    Unk3554CObject* pBestObject = NULL;
    s32 x, y, z;

    center.x = pCenter->x;
    center.y = pCenter->y;
    center.z = pCenter->z;
    minX = center.x - radius;
    minY = center.y - radius;
    minZ = center.z - radius;
    maxX = center.x + radius;
    maxY = center.y + radius;
    maxZ = center.z + radius;
    iMinX = (s32)(minX - pMgr->field_0x14);
    if (iMinX < 0) {
        iMinX = 0;
    }
    iMinY = (s32)(minY - pMgr->field_0x18);
    if (iMinY < 0) {
        iMinY = 0;
    }
    iMinZ = (s32)(minZ - pMgr->field_0x1C);
    if (iMinZ < 0) {
        iMinZ = 0;
    }
    iMaxX = (s32)(maxX - pMgr->field_0x14);
    if (iMaxX > ~pMgr->field_0x20) {
        iMaxX = ~pMgr->field_0x20;
    }
    iMaxY = (s32)(maxY - pMgr->field_0x18);
    if (iMaxY > ~pMgr->field_0x24) {
        iMaxY = ~pMgr->field_0x24;
    }
    iMaxZ = (s32)(maxZ - pMgr->field_0x1C);
    if (iMaxZ > ~pMgr->field_0x28) {
        iMaxZ = ~pMgr->field_0x28;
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
            s32 maxYStep = 0;
            x = iMinX;
            do {
                s32 level = pMgr->field_0x2C;
                s32 offset = (((z >> level) << pMgr->field_0x34) |
                              ((y >> level) << pMgr->field_0x30) |
                              (x >> level)) << 2;
                s32* pNode = pMgr->field_0x0C;
                s32 entry;

                while ((entry = pNode[offset >> 2]) >= 0) {
                    pNode += offset >> 2;
                    level--;
                    offset = ((((z >> level) & 1) << 2) |
                              (((y >> level) & 1) << 1) |
                              ((x >> level) & 1)) << 2;
                }
                pObject = (Unk3554CObject*)((u8*)pNode + (entry & ~1));
                mask = (1 << level) - 1;
                step = (1 << level);
                s32 bestStep = step - (x & mask);
                if (bestStep < bestZ) {
                    bestZ = bestStep;
                }
                bestStep = step - (y & mask);
                if (bestStep < bestY) {
                    bestY = bestStep;
                }
                if (bestStep > maxYStep && pObject->field_0x02 != 0) {
                    maxYStep = bestStep;
                    pBestObject = pObject;
                }
                if (pObject != pPrevObject) {
                    pId = (u16*)pObject;
                    while (*++pId != 0) {
                        Unk3554CFound* pFound;
                        s32 found = 0;
                        s32 i;

                        pFound = pMgr->field_0x08 + *pId;
                        for (i = 0; i < count; i++) {
                            if (pArray[i].field_0x20 == pFound) {
                                found = 1;
                                break;
                            }
                        }
                        if (found == 0) {
                            fn_80334EFC(ppMgr, pArray, &count, maxCount, pFound,
                                        &center, radius);
                        }
                    }
                }
                x += step - (x & mask);
            } while (x <= iMaxX);
            y += bestY;
            pPrevObject = pBestObject;
        } while (y <= iMaxY);
        z += bestZ;
    } while (z <= iMaxZ);
    return count;
}

/**
 * @brief Contact data produced by fn_803349E0
 */
struct Unk803349E0Out {
    Vec3 pointA;  // at 0x0
    Vec3 pointB;  // at 0xC
    f32 distance; // at 0x18
    u16 index;    // at 0x1C
};

/**
 * @brief Dot product of two vectors
 */
static inline f32 Dot(const Vec3& rA, const Vec3& rB) {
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
static inline void SolveContact(Vec3* pOut, f32 projU, f32 projV, f32 uv,
                                const Vec3& rU, const Vec3& rV) {
    f32 denom = 1.0f - uv * uv;
    f32 coefV = (projV - uv * projU) / denom;
    f32 coefU = projU - coefV * uv;
    pOut->x = rU.x * coefU + rV.x * coefV;
    pOut->y = rU.y * coefU + rV.y * coefV;
    pOut->z = rU.z * coefU + rV.z * coefV;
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
// TODO(fork): 92.83% registers: the control flow and stack slots match retail; the dot and contact blocks
// still pick different FPRs.
extern "C" bool fn_803349E0(Unk803349E0Out* pOut, const Vec3* pA, const Vec3* pB,
                           const Vec3* pC, const Vec3* pD, const Vec3* pE,
                           const Vec3* pF, f32 radius, f32 height) {
    Vec3 delta;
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
            if (proj[1] <= 0.0f) {
                goto output;
            }
            if (proj[2] > proj[3]) {
                uv = Dot(*pD, *pF);
                if (proj[1] * uv > proj[2]) {
                    goto lenD;
                }
                goto solveDF;
            }
            uv = Dot(*pD, *pE);
            if (proj[1] * uv > proj[3]) {
                goto lenD;
            }
            goto solveDE;
        }
    } else if (proj[2] > proj[3]) {
        if (proj[2] <= 0.0f) {
            goto output;
        }
        if (proj[3] > proj[1]) {
            uv = Dot(*pF, *pE);
            if (proj[2] * uv > proj[3]) {
                goto lenF;
            }
            goto solveFE;
        }
        uv = Dot(*pF, *pD);
        if (proj[2] * uv > proj[1]) {
            goto lenF;
        }
        goto solveDF;
    }

    if (proj[3] <= 0.0f) {
        goto output;
    }
    if (proj[1] > proj[2]) {
        uv = Dot(*pE, *pD);
        if (proj[3] * uv > proj[1]) {
            goto lenE;
        }
        goto solveDE;
    }
    uv = Dot(*pE, *pF);
    if (proj[3] * uv > proj[2]) {
        goto lenE;
    }
    goto solveFE;

lenD:
    if (proj[1] > proj[0]) {
        return false;
    }
    lenSq = proj[1] * proj[1];
    goto haveLen;
lenF:
    if (proj[2] > proj[0]) {
        return false;
    }
    lenSq = proj[2] * proj[2];
    goto haveLen;
lenE:
    if (proj[3] > proj[0]) {
        return false;
    }
    lenSq = proj[3] * proj[3];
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
    if (len > proj[0]) {
        return false;
    }
    if (len >= radius) {
        return false;
    }

haveLen:
    len = sqrt(radiusSq - lenSq);
    dist = len - proj[0];
    if (dist < 0.0f) {
        return false;
    }

output:
    pOut->pointA = *pB;
    pOut->pointB = *pC;
    pOut->distance = dist;
    pOut->index = 0;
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
// TODO(fork): 88.76% registers: the control flow and stack layout match retail; the dot and contact
// blocks still pick different FPRs.
extern "C" s32 fn_80334EFC(Unk3554CMgr** ppMgr, Unk3554CEntry* pArray,
                           s32* pCount, s32 maxCount, Unk3554CFound* pFound,
                           const Vec3* pCenter, f32 radius) {
    Unk3554CMgr* pMgr = *ppMgr;
    Vec3* pPointsA = pMgr->field_0x00;
    Vec3* pPointsB = pMgr->field_0x04;
    Vec3* pBase = pPointsA + pFound->field_0x04;
    Vec3* pDirA;
    Vec3* pDirB;
    Vec3* pDirC;
    Vec3* pDirD;
    Vec3 delta;
    f32 proj[4];
    f32 dist;
    f32 lenSq;
    f32 len;
    f32 uv;
    f32 radiusSq = radius * radius;

    delta.x = pCenter->x - pBase->x;
    delta.y = pCenter->y - pBase->y;
    delta.z = pCenter->z - pBase->z;

    pDirA = pPointsB + pFound->field_0x08;
    proj[1] = Dot(delta, *pDirA);
    if (proj[1] >= radius) {
        return 0;
    }

    pDirB = pPointsB + pFound->field_0x0A;
    proj[2] = Dot(delta, *pDirB);
    if (proj[2] >= radius) {
        return 0;
    }

    pDirC = pPointsB + pFound->field_0x0C;
    proj[3] = Dot(delta, *pDirC) - pFound->field_0x00;
    if (proj[3] >= radius) {
        return 0;
    }

    pDirD = pPointsB + pFound->field_0x06;
    proj[0] = Dot(delta, *pDirD);
    dist = radius - proj[0];
    if (pDirD->y > 0.1f) {
        if (dist < 0.0f || dist > 1.8f * pMgr->field_0x10) {
            return 0;
        }
    } else {
        if (dist < 0.0f || dist > pMgr->field_0x10) {
            return 0;
        }
    }

    if (proj[1] > proj[2]) {
        if (proj[1] > proj[3]) {
            if (proj[1] <= 0.0f) {
                goto output;
            }
            if (proj[2] > proj[3]) {
                uv = Dot(*pDirA, *pDirB);
                if (proj[1] * uv > proj[2]) {
                    goto lenA;
                }
                goto solveAB;
            }
            uv = Dot(*pDirA, *pDirC);
            if (proj[1] * uv > proj[3]) {
                goto lenA;
            }
            goto solveAC;
        }
    } else if (proj[2] > proj[3]) {
        if (proj[2] <= 0.0f) {
            goto output;
        }
        if (proj[3] > proj[1]) {
            uv = Dot(*pDirB, *pDirC);
            if (proj[2] * uv > proj[3]) {
                goto lenB;
            }
            goto solveBC;
        }
        uv = Dot(*pDirB, *pDirA);
        if (proj[2] * uv > proj[1]) {
            goto lenB;
        }
        goto solveAB;
    }

    if (proj[3] <= 0.0f) {
        goto output;
    }
    if (proj[1] > proj[2]) {
        uv = Dot(*pDirC, *pDirA);
        if (proj[3] * uv > proj[1]) {
            goto lenC;
        }
        goto solveAC;
    }
    uv = Dot(*pDirC, *pDirB);
    if (proj[3] * uv > proj[2]) {
        goto lenC;
    }
    goto solveBC;

lenA:
    if (proj[1] > proj[0]) {
        return 0;
    }
    lenSq = proj[1] * proj[1];
    goto haveLen;
lenB:
    if (proj[2] > proj[0]) {
        return 0;
    }
    lenSq = proj[2] * proj[2];
    goto haveLen;
lenC:
    if (proj[3] > proj[0]) {
        return 0;
    }
    lenSq = proj[3] * proj[3];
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
    if (len > proj[0]) {
        return 0;
    }
    if (len >= radius) {
        return 0;
    }

haveLen:
    len = sqrt(radiusSq - lenSq);
    dist = len - proj[0];
    if (dist < 0.0f) {
        return 0;
    }

output:
    if (*pCount < maxCount) {
        pArray[*pCount].pointA.x = pBase->x;
        pArray[*pCount].pointA.y = pBase->y;
        pArray[*pCount].pointA.z = pBase->z;
        pArray[*pCount].pointB.x = pDirD->x;
        pArray[*pCount].pointB.y = pDirD->y;
        pArray[*pCount].pointB.z = pDirD->z;
        pArray[*pCount].distance = dist;
        pArray[*pCount].index = pFound->field_0x0E;
        pArray[*pCount].field_0x20 = pFound;
    }
    (*pCount)++;
    return 1;
}

/**
 * @brief Animation state object reached from Unk80335DB0::p10
 */
struct Unk80335DB0State {
    char unk00[0x234];         // at 0x00
    s32 field_234;            // at 0x234
    char unk238[0x328 - 0x238]; // at 0x238
    s32 field_328;            // at 0x328
    s32 field_32C;            // at 0x32C
    char unk330[0x334 - 0x330]; // at 0x330
    u8 field_334;             // at 0x334
};

/**
 * @brief Selection object reached from Unk80335DB0::p14
 */
struct Unk80335DB0Sel {
    virtual void VF_0x08() = 0; // at 0x08
    virtual void VF_0x0C() = 0; // at 0x0C
    virtual void VF_0x10() = 0; // at 0x10
    virtual void VF_0x14() = 0; // at 0x14
    virtual s32 VF_0x18() = 0;  // at 0x18

    u8 pad_04[0x3A0 - 0x04];    // at 0x04
    Bowling::PinStatus pinStatus; // at 0x3A0
    u8 pad_3B4[0x3C8 - 0x3B4];  // at 0x3B4
    u8 field_3C8;              // at 0x3C8
    u8 field_3C9;              // at 0x3C9
};

/**
 * @brief Object fn_80335DB0 updates
 *
 * The same object the scene state machine in RPBow_803433E4.cpp drives; only
 * the members this function touches are modeled here.
 */
struct Unk80335DB0 {
    u8 pad_00[0x4];            // at 0x00
    void* p04;                // at 0x04
    u8 pad_08[0x10 - 0x08];    // at 0x08
    Unk80335DB0State* p10;     // at 0x10
    Unk80335DB0Sel* p14;       // at 0x14
    u8 pad_18[0x1C - 0x18];    // at 0x18
    Bowling::LaneContext* p1C; // at 0x1C
    u8 pad_20[0x24 - 0x20];    // at 0x20
    void* p24;                // at 0x24
    u8 pad_28[0x34 - 0x28];    // at 0x28
    s32 state;                // at 0x34
    s32 timer;                // at 0x38
    u8 field_0x3C;            // at 0x3C
    u8 pad_3D[0x48 - 0x3D];    // at 0x3D
    s32 field_0x48;           // at 0x48
    u8 pad_4C[0x50 - 0x4C];    // at 0x4C
    u8 field_0x50;            // at 0x50
    u8 field_0x51;            // at 0x51
    u8 pad_52[0x60 - 0x52];    // at 0x52
    u8 field_0x60;            // at 0x60
    u8 field_0x61;            // at 0x61
    u8 pad_62[0x68 - 0x62];    // at 0x62
    s32 field_0x68;           // at 0x68
};

// Declarations of functions defined in other units
extern "C" s32 fn_80347AC4(void* pObj);
extern "C" u32 fn_80347B0C(void* pObj);

namespace Bowling {
s32 fn_80324B10(LaneContext* pLane);
void ResetPinSetterState(LaneContext* pLane, u8 arg);
} // namespace Bowling

/**
 * @brief Updates the lane's pin state machine and sound flags
 *
 * @param p Object the scene state machine drives
 */
// TODO(fork): 99.85% registers: the pin-count loop rotates r7-r9; everything
// else is instruction for instruction.
extern "C" void fn_80335DB0(Unk80335DB0* p) {
    u8* q;

    if (p->timer == 0) {
        p->p1C->field_0x29D8 = 0;

        if (p->field_0x61 == 0) {
            Bowling::LaneContext* pLane = p->p1C;
            pLane->throwContext.flag_0xAC = 1;
            pLane->throwContext.flag_0x58 = 0;
            pLane->throwContext.field_0x104 = 0;
        }

        q = (u8*)p->p04;
        q[7] = 1;
        q[0x22] = 0;
        p->field_0x60 = 0;

        if (p->p14->VF_0x18() == 0) {
            q = (u8*)p->p04;
            q[0x20] = 1;
            q[0x22] = 0;
            p->field_0x60 = 1;
        }

        Bowling::LaneContext* pLane = p->p1C;
        pLane->field_0x2951 = 0;
        pLane->field_0x2950 = 0;
        p->field_0x68 = 0;
    }

    Bowling::LaneContext* pLane = p->p1C;
    if ((pLane->throwContext.flag_0xF9 != 0 && p->timer != 0 &&
         p->field_0x60 == 0) ||
        pLane->throwContext.field_0x104 > 0x5A) {
        q = (u8*)p->p04;
        q[0x20] = 1;
        q[0x22] = 0;
        if (p->field_0x51 != 0) {
            q = (u8*)p->p04;
            q[0x1E] = 1;
            q[0x22] = 0;
        }
    }

    Bowling::ResetPinSetterState(p->p1C, 0);
    s32 flag = 0;

    if (p->field_0x61 != 0) {
        if (p->timer == 0) {
            q = (u8*)p->p04;
            q[0x1A] = 1;
            q[0x22] = 0;
            Unk80335DB0State* pState = p->p10;
            if (pState->field_328 != 6) {
                pState->field_328 = 6;
                pState->field_32C = -1;
                pState->field_334 = 0;
            }
        }
        if (p->timer > 0xB4) {
            p->field_0x68 = 0xB4;
        }
    } else if (p->p14->pinStatus.GetStandingPinCount() == 0) {
        if (p->timer == 0) {
            Unk80335DB0State* pState = p->p10;
            if (pState->field_328 != 0xE) {
                pState->field_328 = 0xE;
                pState->field_32C = -1;
                pState->field_334 = 0;
            }
            Bowling::ThrowContext& rThrow = p->p1C->throwContext;
            rThrow.flag_0xAC = 1;
            rThrow.flag_0x58 = 0;
            rThrow.field_0x104 = 0;
            Bowling::LaneContext* pLane = p->p1C;
            pLane->field_0x2951 = 0;
            pLane->field_0x2950 = 0;
            p->p10->field_234 = 0;
        }
        if (p->timer == 0x78) {
            Bowling::ThrowContext& rThrow = p->p1C->throwContext;
            rThrow.flag_0xAC = 1;
            rThrow.flag_0x58 = 0;
            rThrow.field_0x104 = 0;
            Bowling::LaneContext* pLane = p->p1C;
            pLane->field_0x2951 = 0;
            pLane->field_0x2950 = 0;
            Unk80335DB0State* pState = p->p10;
            if (pState->field_328 != 0xF) {
                pState->field_328 = 0xF;
                pState->field_32C = -1;
                pState->field_334 = 0;
            }
            p->p10->field_234 = 0;
        }
        if (p->timer == 0xF0) {
            Bowling::ThrowContext& rThrow = p->p1C->throwContext;
            rThrow.flag_0xAC = 1;
            rThrow.flag_0x58 = 0;
            rThrow.field_0x104 = 0;
            Bowling::LaneContext* pLane = p->p1C;
            pLane->field_0x2951 = 0;
            pLane->field_0x2950 = 0;
            Unk80335DB0State* pState = p->p10;
            if (pState->field_328 != 0xD) {
                pState->field_328 = 0xD;
                pState->field_32C = -1;
                pState->field_334 = 0;
            }
            p->p10->field_234 = 0;
        }
        if (p->timer > 0x168 && Bowling::fn_80324B10(p->p1C) != 0 &&
            p->field_0x68 == 0) {
            p->field_0x68 = 1;
        }
    } else {
        if (p->timer == 0) {
            Unk80335DB0State* pState = p->p10;
            if (pState->field_328 != 0xD) {
                pState->field_328 = 0xD;
                pState->field_32C = -1;
                pState->field_334 = 0;
            }
            Bowling::ThrowContext& rThrow = p->p1C->throwContext;
            rThrow.flag_0xAC = 1;
            rThrow.flag_0x58 = 0;
            rThrow.field_0x104 = 0;
            Bowling::LaneContext* pLane = p->p1C;
            pLane->field_0x2951 = 0;
            pLane->field_0x2950 = 0;
        }
        if (p->timer > 0x78 && Bowling::fn_80324B10(p->p1C) != 0 &&
            p->field_0x68 == 0) {
            p->field_0x68 = 1;
        }
    }

    if (p->field_0x68 != 0) {
        p->field_0x68++;
        if (p->field_0x68 > 0x78) {
            flag = 1;
        }
        p->p1C->throwContext.flag_0xFB = 1;
    }

    if (p->field_0x3C != 0) {
        flag = 0;
    }

    if (p->timer > 5 && fn_80347AC4(p->p24) != 0) {
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            "SET_R_Common_Sports_DemoSpinButton", fn_80347B0C(p->p24));
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            "SET_R_Common_Sports_DemoSpinButtonTVSP", fn_80347B0C(p->p24));
        flag = 1;
    }

    if (flag != 0) {
        if (p->p14->field_3C8 != 0) {
            p->state = 5;
            p->timer = -1;
        } else if (p->p14->field_3C9 != 0) {
            p->state = 1;
            p->timer = -1;
        } else {
            p->state = 2;
            p->timer = -1;
        }
        p->field_0x48++;

        q = (u8*)p->p04;
        q[7] = 0;
        q[0x22] = 0;
        q = (u8*)p->p04;
        q[0x1E] = 0;
        q[0x22] = 0;
        q = (u8*)p->p04;
        q[0x17] = 0;
        q[0x22] = 0;
        q = (u8*)p->p04;
        q[0x20] = 0;
        q[0x22] = 0;
        q = (u8*)p->p04;
        q[0x1A] = 0;
        q[0x22] = 0;
    }

    if (p->p1C->throwContext.field_0x104 != 0 && p->p10->field_234 == 0) {
        p->p10->field_234 = 1;
    }
}
