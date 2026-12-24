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
// TODO(fork): 95.12% registers: the clamps, the facing filter, the frame (0xf0) and the pointer copy in a
// callee-saved register match retail, and the walk scales its byte offset twice as retail does. What is left is
// the colouring of the centre and bounds block (retail holds the centre in f3/f2, this body in f2/f7, which
// interleaves the stores differently) and one rotation in the duplicate scan (pArray in r4 against retail's r3).
extern "C" s32 fn_803358B4(Unk3554CMgr** ppMgr, Unk3554CEntry* pArray, s32 maxCount,
                           const Vec3* pCenter, f32 radius) {
    Unk3554CMgr* pMgr = *ppMgr;
    Vec3 center;
    Vec3 min;
    Vec3* pCenterPtr = &center;
    Vec3 max;
    s32 iMinX, iMinY, iMinZ;
    s32 iMaxX, iMaxY, iMaxZ;
    u32 x, y, z;
    s32 count = 0;
    s32 mask;
    s32 step;
    s32 stepX;
    s32 bestY;
    s32 bestZ;
    s32 maxYStep;
    Unk3554CObject* pObject;
    u16* pId;
    Unk3554CObject* pBestObject = NULL;
    Unk3554CObject* pPrevObject = NULL;

    center.x = pCenter->x;
    center.y = pCenter->y;
    center.z = pCenter->z;
    min.x = center.x - radius;
    min.y = center.y - radius;
    min.z = center.z - radius;
    max.x = center.x + radius;
    max.y = center.y + radius;
    max.z = center.z + radius;
    iMinX = (s32)(min.x - pMgr->field_0x14);
    if (--iMinX < 0) {
        iMinX = 0;
    }
    iMinY = (s32)(min.y - pMgr->field_0x18);
    if (--iMinY < 0) {
        iMinY = 0;
    }
    iMinZ = (s32)(min.z - pMgr->field_0x1C);
    if (--iMinZ < 0) {
        iMinZ = 0;
    }
    iMaxX = (s32)(max.x - pMgr->field_0x14);
    if (++iMaxX > ~pMgr->field_0x20) {
        iMaxX = ~pMgr->field_0x20;
    }
    iMaxY = (s32)(max.y - pMgr->field_0x18);
    if (++iMaxY > ~pMgr->field_0x24) {
        iMaxY = ~pMgr->field_0x24;
    }
    iMaxZ = (s32)(max.z - pMgr->field_0x1C);
    if (++iMaxZ > ~pMgr->field_0x28) {
        iMaxZ = ~pMgr->field_0x28;
    }

    if (iMinX >= iMaxX || iMinY >= iMaxY || iMinZ >= iMaxZ) {
        return 0;
    }

    f32 xLimit = 0.0f;
    f32 xSplit = lbl_804C6298;

    z = iMinZ;
    do {
        bestZ = 0xF4240;
        y = iMinY;
        do {
            bestY = 0xF4240;
            maxYStep = 0;
            x = iMinX;
            do {
                u8* pNode = (u8*)pMgr->field_0x0C;
                s32 level = pMgr->field_0x2C;
                s32 entry;
                s32 offset = (((z >> level) << pMgr->field_0x34) |
                              ((y >> level) << pMgr->field_0x30) |
                              (x >> level)) << 2;

                while ((entry = *(s32*)(pNode + offset)) >= 0) {
                    pNode += offset;
                    level--;
                    offset = ((((z >> level) & 1) << 2) |
                              (((y >> level) & 1) << 1) |
                              ((x >> level) & 1)) << 2;
                }
                pObject = (Unk3554CObject*)(pNode + ((u32)entry & 0x7FFFFFFF));
                mask = (1 << level) - 1;
                step = (1 << level);
                s32 zStep = step - (z & mask);
                stepX = step - (x & mask);
                s32 yStep = step - (y & mask);
                if (zStep < bestZ) {
                    bestZ = zStep;
                }
                if (yStep < bestY) {
                    bestY = yStep;
                }
                if (yStep > maxYStep && pObject->field_0x02 != 0) {
                    maxYStep = yStep;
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
                            if (pCenter->x < xSplit) {
                                if ((*ppMgr)->field_0x04[pFound->field_0x06].x > xLimit) {
                                    continue;
                                }
                            } else if ((*ppMgr)->field_0x04[pFound->field_0x06].x < xLimit) {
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
                                        pCenterPtr, radius);
                        }
                    }
                }
                x += stepX;
            } while (x <= iMaxX);
            y += bestY;
            pPrevObject = pBestObject;
        } while (y <= iMaxY);
        z += bestZ;
    } while (z <= iMaxZ);
    return count;
}

// TODO(fork): 95.17% registers: the frame (0xd0), the centre copy held in a callee-saved register and the walk's
// two scaled byte offsets match retail. What is left is the same centre FPR map as fn_803358B4 and the byte
// offset landing in r5 where retail keeps r0.
extern "C" s32 fn_8033554C(Unk3554CMgr** ppMgr, Unk3554CEntry* pArray, s32 maxCount,
                           const Vec3* pCenter, f32 radius) {
    Unk3554CMgr* pMgr = *ppMgr;
    Vec3 center;
    Vec3 min;
    Vec3* pCenterPtr = &center;
    Vec3 max;
    s32 iMinX, iMinY, iMinZ;
    s32 iMaxX, iMaxY, iMaxZ;
    u32 x, y, z;
    s32 count = 0;
    s32 mask;
    s32 step;
    s32 stepX;
    s32 bestY;
    s32 bestZ;
    s32 maxYStep;
    Unk3554CObject* pObject;
    u16* pId;
    Unk3554CObject* pBestObject = NULL;
    Unk3554CObject* pPrevObject = NULL;

    center.x = pCenter->x;
    center.y = pCenter->y;
    center.z = pCenter->z;
    min.x = center.x - radius;
    min.y = center.y - radius;
    min.z = center.z - radius;
    max.x = center.x + radius;
    max.y = center.y + radius;
    max.z = center.z + radius;
    iMinX = (s32)(min.x - pMgr->field_0x14);
    if (iMinX < 0) {
        iMinX = 0;
    }
    iMinY = (s32)(min.y - pMgr->field_0x18);
    if (iMinY < 0) {
        iMinY = 0;
    }
    iMinZ = (s32)(min.z - pMgr->field_0x1C);
    if (iMinZ < 0) {
        iMinZ = 0;
    }
    iMaxX = (s32)(max.x - pMgr->field_0x14);
    if (iMaxX > ~pMgr->field_0x20) {
        iMaxX = ~pMgr->field_0x20;
    }
    iMaxY = (s32)(max.y - pMgr->field_0x18);
    if (iMaxY > ~pMgr->field_0x24) {
        iMaxY = ~pMgr->field_0x24;
    }
    iMaxZ = (s32)(max.z - pMgr->field_0x1C);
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
            maxYStep = 0;
            x = iMinX;
            do {
                u8* pNode = (u8*)pMgr->field_0x0C;
                s32 level = pMgr->field_0x2C;
                s32 entry;
                s32 offset = (((z >> level) << pMgr->field_0x34) |
                              ((y >> level) << pMgr->field_0x30) |
                              (x >> level)) << 2;

                while ((entry = *(s32*)(pNode + offset)) >= 0) {
                    pNode += offset;
                    level--;
                    offset = ((((z >> level) & 1) << 2) |
                              (((y >> level) & 1) << 1) |
                              ((x >> level) & 1)) << 2;
                }
                pObject = (Unk3554CObject*)(pNode + ((u32)entry & 0x7FFFFFFF));
                mask = (1 << level) - 1;
                step = (1 << level);
                s32 zStep = step - (z & mask);
                stepX = step - (x & mask);
                s32 yStep = step - (y & mask);
                if (zStep < bestZ) {
                    bestZ = zStep;
                }
                if (yStep < bestY) {
                    bestY = yStep;
                }
                if (yStep > maxYStep && pObject->field_0x02 != 0) {
                    maxYStep = yStep;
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
                                        pCenterPtr, radius);
                        }
                    }
                }
                x += stepX;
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
// TODO(fork): 93.06% registers: the axis dispatch, the out-of-line bodies and the shared sqrt tail now read as
// retail does; what is left is the colouring of delta and of the direction pointers (retail holds the array
// base in r3 and the second direction in r30, this body derives both from one callee-saved base).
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
