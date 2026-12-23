#include <Pack/RPUtility.h>

/**
 * @brief Three-component vector
 */
struct Unk801BB9B8_Vec {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

/**
 * @brief Plane test entry of fn_801BB9B8
 */
struct Unk801BB9B8_Entry {
    f32 unk0;  // at 0x0
    u16 unk4;  // at 0x4
    u16 unk6;  // at 0x6
    u16 unk8;  // at 0x8
    u16 unkA;  // at 0xA
    u16 unkC;  // at 0xC
    u16 unkE;  // at 0xE
};

/**
 * @brief Octree data used by fn_801BB9B8 and fn_801BBF8C
 */
struct Unk801BB9B8_Data {
    Unk801BB9B8_Vec* unk0;     // at 0x0
    Unk801BB9B8_Vec* unk4;     // at 0x4
    Unk801BB9B8_Entry* unk8;   // at 0x8
    s32* unkC;                 // at 0xC
    f32 unk10;                 // at 0x10
    f32 unk14;                 // at 0x14
    f32 unk18;                 // at 0x18
    f32 unk1C;                 // at 0x1C
    s32 unk20;                 // at 0x20
    s32 unk24;                 // at 0x24
    s32 unk28;                 // at 0x28
    s32 unk2C;                 // at 0x2C
    s32 unk30;                 // at 0x30
    s32 unk34;                 // at 0x34
    f32 unk38;                 // at 0x38
};

/**
 * @brief Output written by fn_801BB9B8
 */
struct Unk801BB9B8_Out {
    Unk801BB9B8_Vec unk0; // at 0x0
    Unk801BB9B8_Vec unkC; // at 0xC
    f32 unk18;            // at 0x18
    u16 unk1C;            // at 0x1C
    u16 pad1E;            // at 0x1E
};

/**
 * @brief Leaf entry of the octree
 */
struct Unk801BB9B8_Leaf {
    u16 unk0; // at 0x0
    u16 unk2; // at 0x2
};

/**
 * @brief Collision model
 */
struct Unk801BB9B8_Model {
    Unk801BB9B8_Data* unk0; // at 0x0
};

/**
 * @brief Data copied into the collision model
 */
struct Unk801BC2B8_Data {
    u32 unk00; // at 0x00
    u32 unk04; // at 0x04
    u32 unk08; // at 0x08
    u32 unk0C; // at 0x0C
    f32 unk10; // at 0x10
    struct {
        u32 unk00; // at 0x14
        u32 unk04; // at 0x18
    } unk14;       // at 0x14
    u32 unk1C; // at 0x1C
    u32 unk20; // at 0x20
    u32 unk24; // at 0x24
    u32 unk28; // at 0x28
    u32 unk2C; // at 0x2C
    u32 unk30; // at 0x30
    u32 unk34; // at 0x34
    f32 unk38; // at 0x38
};

/**
 * @brief Collision model copied by fn_801BC2B8
 */
struct Unk801BC2B8 {
    Unk801BC2B8_Data* mpData; // at 0x0
    Unk801BC2B8_Data mData;   // at 0x4
};

/**
 * @brief Copies the data into the collision model and rebases its offsets
 *
 * @param pSelf Collision model
 * @param pData Data to copy
 */
// TODO(fork): 99.61% registers: retail keeps &mData in r5 across the copy, mine uses r6; the permuter found no better form
extern "C" void fn_801BC2B8(Unk801BC2B8* pSelf, Unk801BC2B8_Data* pData) {
    if (pData == NULL) {
        return;
    }

    if (pSelf->mpData != NULL) {
        return;
    }

    pSelf->mpData = pData;

    Unk801BC2B8_Data* pDst = &pSelf->mData;
    *pDst = *pData;
    pSelf->mpData = pDst;

    pDst->unk00 = (u32)pData + pData->unk00;
    pDst->unk04 = (u32)pData + pData->unk04;
    pDst->unk08 = (u32)pData + pData->unk08;
    pDst->unk0C = (u32)pData + pData->unk0C;
}

/**
 * @brief Solves the closest point on the plane spanned by two unit vectors
 */
static inline void SolveContact(Unk801BB9B8_Vec* pOut, f32 projV, f32 projU,
                                f32 uv, const Unk801BB9B8_Vec& rU,
                                const Unk801BB9B8_Vec& rV) {
    f32 coefV = (uv * projU - projV) / (uv * uv - 1.0f);
    f32 coefU = projU - coefV * uv;
    pOut->x = coefV * rV.x + coefU * rU.x;
    pOut->y = coefV * rV.y + coefU * rU.y;
    pOut->z = coefV * rV.z + coefU * rU.z;
}

/**
 * @brief Tests a sphere against the planes of one octree entry
 *
 * @param pModel Collision model
 * @param pArray Output array
 * @param pCount Number of results written
 * @param maxCount Output array capacity
 * @param pEntry Entry to test
 * @param pPos Sphere centre
 * @param radius Sphere radius
 * @return Whether a contact was produced
 */
// TODO(fork): 99.83% registers: only the f7/f8 assignment of the two AB-pair dot results and solveAB differs
extern "C" s32 fn_801BB9B8(Unk801BB9B8_Model* pModel, Unk801BB9B8_Out* pArray,
                           s32* pCount, s32 maxCount, Unk801BB9B8_Entry* pEntry,
                           const Unk801BB9B8_Vec* pPos, f32 radius) {
    Unk801BB9B8_Data* pData = pModel->unk0;
    Unk801BB9B8_Vec* pBase = pData->unk0 + pEntry->unk4;
    Unk801BB9B8_Vec* pDirA;
    Unk801BB9B8_Vec* pDirB;
    Unk801BB9B8_Vec* pDirC;
    Unk801BB9B8_Vec* pDirD;
    Unk801BB9B8_Vec delta;
    f32 proj[4];
    f32 dist;
    f32 lenSq;
    f32 len;
    f32 uv;
    f32 radiusSq = radius * radius;

    delta.x = pPos->x - pBase->x;
    delta.y = pPos->y - pBase->y;
    delta.z = pPos->z - pBase->z;

    pDirA = pData->unk4 + pEntry->unk8;
    proj[1] = delta.x * pDirA->x + delta.y * pDirA->y + delta.z * pDirA->z;
    if (proj[1] >= radius) {
        return 0;
    }

    pDirB = pData->unk4 + pEntry->unkA;
    proj[2] = delta.x * pDirB->x + delta.y * pDirB->y + delta.z * pDirB->z;
    if (proj[2] >= radius) {
        return 0;
    }

    pDirC = pData->unk4 + pEntry->unkC;
    proj[3] = delta.x * pDirC->x + delta.y * pDirC->y + delta.z * pDirC->z - pEntry->unk0;
    if (proj[3] >= radius) {
        return 0;
    }

    pDirD = pData->unk4 + pEntry->unk6;
    proj[0] = delta.x * pDirD->x + delta.y * pDirD->y + delta.z * pDirD->z;
    dist = radius - proj[0];
    if (dist < 0.0f || dist > pData->unk10) {
        return 0;
    }

    if (proj[1] > proj[2]) {
        if (proj[1] > proj[3]) {
            goto d1max;
        } else {
            goto d3max;
        }
    } else if (proj[2] > proj[3]) {
        goto d2max;
    } else {
        goto d3max;
    }

d1max:
    if (proj[1] <= 0.0f) {
        goto output;
    }
    if (proj[2] > proj[3]) {
        uv = pDirA->x * pDirB->x + pDirA->y * pDirB->y + pDirA->z * pDirB->z;
        if (uv * proj[1] > proj[2]) {
            goto lenA;
        } else {
            goto solveAB;
        }
    } else {
        uv = pDirA->x * pDirC->x + pDirA->y * pDirC->y + pDirA->z * pDirC->z;
        if (uv * proj[1] > proj[3]) {
            goto lenA;
        } else {
            goto solveAC;
        }
    }

d2max:
    if (proj[2] <= 0.0f) {
        goto output;
    }
    if (proj[3] > proj[1]) {
        uv = pDirB->x * pDirC->x + pDirB->y * pDirC->y + pDirB->z * pDirC->z;
        if (uv * proj[2] > proj[3]) {
            goto lenB;
        } else {
            goto solveBC;
        }
    } else {
        uv = pDirB->x * pDirA->x + pDirB->y * pDirA->y + pDirB->z * pDirA->z;
        if (uv * proj[2] > proj[1]) {
            goto lenB;
        } else {
            goto solveAB;
        }
    }

d3max:
    if (proj[3] <= 0.0f) {
        goto output;
    }
    if (proj[1] > proj[2]) {
        uv = pDirC->x * pDirA->x + pDirC->y * pDirA->y + pDirC->z * pDirA->z;
        if (uv * proj[3] > proj[1]) {
            goto lenC;
        } else {
            goto solveAC;
        }
    } else {
        uv = pDirC->x * pDirB->x + pDirC->y * pDirB->y + pDirC->z * pDirB->z;
        if (uv * proj[3] > proj[2]) {
            goto lenC;
        } else {
            goto solveBC;
        }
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
    SolveContact(&delta, proj[1], proj[2], uv, *pDirB, *pDirA);
    goto contactDone;
solveBC:
    SolveContact(&delta, proj[2], proj[3], uv, *pDirC, *pDirB);
    goto contactDone;
solveAC:
    SolveContact(&delta, proj[3], proj[1], uv, *pDirA, *pDirC);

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
        pArray[*pCount].unk0.x = pBase->x;
        pArray[*pCount].unk0.y = pBase->y;
        pArray[*pCount].unk0.z = pBase->z;
        pArray[*pCount].unkC.x = pDirD->x;
        pArray[*pCount].unkC.y = pDirD->y;
        pArray[*pCount].unkC.z = pDirD->z;
        pArray[*pCount].unk18 = dist;
        pArray[*pCount].unk1C = pEntry->unkE;
    }
    (*pCount)++;
    return 1;
}

/**
 * @brief Collects the octree entries whose planes touch a sphere
 *
 * @param pModel Collision model
 * @param pArray Output array
 * @param maxCount Output array capacity
 * @param pCenter Sphere centre
 * @param radius Sphere radius
 * @return Number of results written
 */
// TODO(fork): 96.10% scheduling: the octree walk and output match, only the centre/bounds setup at the start is ordered and assigned differently
extern "C" s32 fn_801BBF8C(Unk801BB9B8_Model* pModel, Unk801BB9B8_Out* pArray,
                           s32 maxCount, const Unk801BB9B8_Vec* pCenter,
                           f32 radius) {
    Unk801BB9B8_Data* pData;
    Unk801BB9B8_Vec center;
    Unk801BB9B8_Vec min;
    Unk801BB9B8_Vec* pCenterPtr = &center;
    Unk801BB9B8_Vec max;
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
    Unk801BB9B8_Leaf* pLeaf;
    u16* pId;
    Unk801BB9B8_Leaf* pBestLeaf = NULL;
    Unk801BB9B8_Leaf* pPrevLeaf = NULL;
    center.x = pCenter->x;
    center.y = pCenter->y;
    center.z = pCenter->z;
    pData = pModel->unk0;
    min.x = center.x - radius;
    min.y = center.y - radius;
    min.z = center.z - radius;
    max.x = center.x + radius;
    max.y = center.y + radius;
    max.z = center.z + radius;
    iMinX = (s32)(min.x - pData->unk14);
    if (iMinX < 0) {
        iMinX = 0;
    }
    iMinY = (s32)(min.y - pData->unk18);
    if (iMinY < 0) {
        iMinY = 0;
    }
    iMinZ = (s32)(min.z - pData->unk1C);
    if (iMinZ < 0) {
        iMinZ = 0;
    }
    iMaxX = (s32)(max.x - pData->unk14);
    if (iMaxX > ~pData->unk20) {
        iMaxX = ~pData->unk20;
    }
    iMaxY = (s32)(max.y - pData->unk18);
    if (iMaxY > ~pData->unk24) {
        iMaxY = ~pData->unk24;
    }
    iMaxZ = (s32)(max.z - pData->unk1C);
    if (iMaxZ > ~pData->unk28) {
        iMaxZ = ~pData->unk28;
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
                u8* pNode = (u8*)pData->unkC;
                s32 level = pData->unk2C;
                s32 offset = (((z >> level) << pData->unk34) |
                              ((y >> level) << pData->unk30) |
                              (x >> level)) << 2;
                s32 entry;

                while ((entry = *(s32*)(pNode + offset)) >= 0) {
                    pNode += entry;
                    level--;
                    offset = ((((z >> level) & 1) << 2) |
                              (((y >> level) & 1) << 1) |
                              ((x >> level) & 1)) << 2;
                }
                pLeaf = (Unk801BB9B8_Leaf*)(pNode + (entry & 0x7FFFFFFF));
                mask = (1 << level) - 1;
                step = (1 << level);
                s32 dz = step - (z & mask);
                stepX = step - (x & mask);
                s32 dy = step - (y & mask);
                if (dz < bestZ) {
                    bestZ = dz;
                }
                if (dy < bestY) {
                    bestY = dy;
                }
                if (dy > maxYStep && pLeaf->unk2 != 0) {
                    maxYStep = dy;
                    pBestLeaf = pLeaf;
                }
                if (pLeaf != pPrevLeaf) {
                    pId = (u16*)pLeaf;
                    while (*++pId != 0) {
                        fn_801BB9B8(pModel, pArray, &count, maxCount,
                                    pData->unk8 + *pId, pCenterPtr, radius);
                    }
                }
                x += stepX;
            } while (x <= iMaxX);
            y += bestY;
            pPrevLeaf = pBestLeaf;
        } while (y <= iMaxY);
        z += bestZ;
    } while (z <= iMaxZ);
    return count;
}
