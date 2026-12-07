#include <Pack/RPSports/RPBowScene/bowling.h>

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
    u8 pad_0x00[0x20]; // at 0x0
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
 * @brief Spatial query tree of this unit
 */
struct Unk3554CMgr {
    u8 pad_0x00[0x4]; // at 0x0
    void* field_0x04; // at 0x4
    Unk3554CObject* field_0x08; // at 0x8
    s32* field_0x0C; // at 0xC
    u8 pad_0x10[0x4]; // at 0x10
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
                           s32* pCount, void* pUnk, Unk3554CObject* pObject,
                           const Vec3* pCenter, f32 radius);

extern "C" s32 fn_8033554C(Unk3554CMgr** ppMgr, Unk3554CEntry* pArray, void* pUnk,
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
                        Unk3554CObject* pFound;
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
                            fn_80334EFC(ppMgr, pArray, &count, pUnk, pFound,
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

extern "C" f32 lbl_804C6288;
extern "C" f32 lbl_804C6298;

/**
 * @brief Collects the grid objects inside a sphere, skipping the ones facing away
 *
 * @param ppMgr Grid to query
 * @param pArray Registered object array
 * @param pUnk Argument passed on to the registration callback
 * @param pCenter Sphere center
 * @param radius Sphere radius
 * @return Number of objects collected
 */
// TODO(fork): 71.18% registers: the bounds clamp and the hash walk match the sibling's shape, but retail spills
// the six clamped cell indices to its frame (0x60..0x6c) where this body keeps them in registers, so the frame is
// 0xb0 against 0xf0 and 228 instructions against 268.
extern "C" s32 fn_803358B4(Unk3554CMgr** ppMgr, Unk3554CEntry* pArray, void* pUnk,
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
    f32 xLimit = lbl_804C6288;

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
                        Unk3554CObject* pFound;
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
                            fn_80334EFC(ppMgr, pArray, &count, pUnk, pFound,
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
