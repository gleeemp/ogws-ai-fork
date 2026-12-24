#include <Pack/RPUtility.h>
#include <nw4r/math.h>

/**
 * @brief Object with a single word reset by fn_801BD510
 */
struct Unk801BD510 {
    u32 unk0; // at 0x0
};

/**
 * @brief Structure whose words are converted from offsets to pointers
 */
struct Unk801BD4CC_Data {
    u32 unk0; // at 0x0
    u32 unk4; // at 0x4
    u32 unk8; // at 0x8
    u32 unkC; // at 0xC
};

/**
 * @brief Object holding the structure converted by fn_801BD4CC
 */
struct Unk801BD4CC {
    Unk801BD4CC_Data* mpData; // at 0x0
};

/**
 * @brief Three-component vector
 */
struct Unk801BC7C8_Vec {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

/**
 * @brief Collision triangle entry
 */
struct Unk801BC7C8_Entry {
    f32 unk0;  // at 0x0
    u16 unk4;  // at 0x4
    u16 unk6;  // at 0x6
    u16 unk8;  // at 0x8
    u16 unkA;  // at 0xA
    u16 unkC;  // at 0xC
    u16 unkE;  // at 0xE
};

/**
 * @brief Collision octree data
 */
struct Unk801BC7C8_Data {
    Unk801BC7C8_Vec* unk0;   // at 0x0
    Unk801BC7C8_Vec* unk4;   // at 0x4
    Unk801BC7C8_Entry* unk8; // at 0x8
    int* unkC;               // at 0xC
    f32 unk10;               // at 0x10
    f32 unk14;               // at 0x14
    f32 unk18;               // at 0x18
    f32 unk1C;               // at 0x1C
    u32 unk20;               // at 0x20
    u32 unk24;               // at 0x24
    u32 unk28;               // at 0x28
    u32 unk2C;               // at 0x2C
    u32 unk30;               // at 0x30
    u32 unk34;               // at 0x34
};

/**
 * @brief Result of fn_801BD230
 */
struct Unk801BD230_Out {
    f32 unk0;  // at 0x0
    f32 unk4;  // at 0x4
    f32 unk8;  // at 0x8
    f32 unkC;  // at 0xC
    u16 unk10; // at 0x10
    f32 unk14; // at 0x14
    f32 unk18; // at 0x18
    f32 unk1C; // at 0x1C
};

/**
 * @brief Corner point of the collision element's box
 */
struct Unk801BC7C8_Point {
    Unk801BC7C8_Vec unk0; // at 0x0
    u8 unkC[0xC];         // at 0xC
};

/**
 * @brief Collision element prepared by fn_801BC7C8
 */
struct Unk801BC7C8 {
    Unk801BC7C8_Data* unk0; // at 0x00
    u8 pad04[0x18];     // at 0x04
    u16* unk1C;         // at 0x1C
    u32 unk20;          // at 0x20
    f32 unk24;          // at 0x24
    f32 unk28;          // at 0x28
    f32 unk2C;          // at 0x2C
    f32 unk30;          // at 0x30
    f32 unk34;          // at 0x34
    f32 unk38;          // at 0x38
    f32 unk3C;          // at 0x3C
    f32 unk40;          // at 0x40
    u32 unk44;          // at 0x44
    u8 unk48[0x14];     // at 0x48
    Unk801BC7C8_Point unk5C[8]; // at 0x5C
    u8 unk11C[0x60];    // at 0x11C
    int unk17C;         // at 0x17C
};

extern "C" int fn_801BC854(Unk801BC7C8* pSelf, u32* pUnk44, u32 unk);
extern "C" int fn_801BD3C4(Unk801BC7C8* pSelf, const Unk801BC7C8_Vec* pPos);
extern "C" int fn_801BCC84(Unk801BC7C8* pSelf, u32 unk);
extern "C" int fn_801BCC10(Unk801BC7C8* pSelf, u32 unk);
extern "C" int fn_801BD230(Unk801BC7C8* pSelf, f32* pPos, u32 unk);

/**
 * @brief Segment tested by fn_801BC854
 */
struct Unk801BC854_Ray {
    Unk801BC7C8_Vec unk0; // at 0x0
    Unk801BC7C8_Vec unkC; // at 0xC
};

/**
 * @brief Checks the collision element against its neighbour list
 *
 * @param pSelf Collision element
 * @param unk Argument forwarded to the tests
 * @return Whether a neighbour was accepted
 */
extern "C" int fn_801BC418(Unk801BC7C8* pSelf, u32 unk) {
    switch (pSelf->unk20) {
    case 0:
        return fn_801BCC84(pSelf, unk);
    case 1:
        while (*++pSelf->unk1C != 0) {
            if (fn_801BD230(pSelf, &pSelf->unk38, unk)) {
                return 1;
            }
        }
        return 0;
    case 2: {
        int (*const pfn)(Unk801BC7C8*, u32) = &fn_801BCC10;
        return pfn(pSelf, unk);
    }
    case 3:
        while (*pSelf->unk1C != 0) {
            while (pSelf->unk17C >= 0) {
                f32* pEntry = (f32*)((u8*)pSelf + pSelf->unk17C * 0x18);

                pSelf->unk38 = pEntry[0x17];
                pSelf->unk3C = pEntry[0x18];
                pSelf->unk40 = pEntry[0x19];

                int result = fn_801BD230(pSelf, &pSelf->unk38, unk);
                pSelf->unk17C--;

                if (result) {
                    return 1;
                }
            }

            pSelf->unk17C = 7;
            pSelf->unk1C++;
        }
        return 0;
    }

    return 0;
}

/**
 * @brief Tests the collision element against its neighbours
 *
 * @param pSelf Collision element
 * @param unk Output structure
 * @return Whether an entry was hit
 */
// TODO(fork): 78.26% registers: d1 stays in a saved float register instead of its stack slot,
// and a few pair branches and dot products are still laid out differently from retail.
extern "C" int fn_801BCC84(Unk801BC7C8* pSelf, u32 unk) {
    Unk801BD230_Out* pOut = (Unk801BD230_Out*)unk;

    while (*++pSelf->unk1C != 0) {
        Unk801BC7C8_Data* pData = pSelf->unk0;
        Unk801BC7C8_Entry* pEntry = &pData->unk8[*pSelf->unk1C];
        const Unk801BC7C8_Vec* pPoint = &pData->unk0[pEntry->unk4];

        Unk801BC7C8_Vec delta;
        delta.x = pSelf->unk24 - pPoint->x;
        delta.y = pSelf->unk28 - pPoint->y;
        delta.z = pSelf->unk2C - pPoint->z;

        const Unk801BC7C8_Vec* pPlane2 = &pData->unk4[pEntry->unk8];
        f32 d2 = delta.x * pPlane2->x + delta.y * pPlane2->y + delta.z * pPlane2->z;
        if (d2 >= pSelf->unk30) {
            continue;
        }

        const Unk801BC7C8_Vec* pPlane3 = &pData->unk4[pEntry->unkA];
        f32 d3 = delta.x * pPlane3->x + delta.y * pPlane3->y + delta.z * pPlane3->z;
        if (d3 >= pSelf->unk30) {
            continue;
        }

        const Unk801BC7C8_Vec* pPlane4 = &pData->unk4[pEntry->unkC];
        f32 d4 = delta.x * pPlane4->x + delta.y * pPlane4->y + delta.z * pPlane4->z -
                 pEntry->unk0;
        if (d4 >= pSelf->unk30) {
            continue;
        }

        const Unk801BC7C8_Vec* pPlane1 = &pData->unk4[pEntry->unk6];
        f32 d1 = delta.x * pPlane1->x + delta.y * pPlane1->y + delta.z * pPlane1->z;
        f32 t = pSelf->unk30 - d1;
        pOut->unkC = t;
        if (t < 0.0f || t > pData->unk10) {
            continue;
        }

        f32 dot;
        Unk801BC7C8_Vec v;
        if (d2 > d3) {
            if (d2 > d4) {
                if (d2 <= 0.0f) {
                    goto success;
                }
                if (d3 > d4) {
                    dot = pPlane2->x * pPlane3->x + pPlane2->y * pPlane3->y +
                          pPlane2->z * pPlane3->z;
                    if (d2 * dot > d3) {
                        goto single2;
                    } else {
                        goto solve23;
                    }
                } else {
                    dot = pPlane2->x * pPlane4->x + pPlane2->y * pPlane4->y +
                          pPlane2->z * pPlane4->z;
                    if (d2 * dot > d4) {
                        goto single2;
                    } else {
                        goto solve42;
                    }
                }
            } else {
                if (d4 <= 0.0f) {
                    goto success;
                }
                if (d2 > d3) {
                    dot = pPlane4->x * pPlane2->x + pPlane4->y * pPlane2->y +
                          pPlane4->z * pPlane2->z;
                    if (d4 * dot > d2) {
                        goto single4;
                    } else {
                        goto solve42;
                    }
                } else {
                    dot = pPlane3->x * pPlane4->x + pPlane3->y * pPlane4->y +
                          pPlane3->z * pPlane4->z;
                    if (d4 * dot > d3) {
                        goto single4;
                    } else {
                        goto solve34;
                    }
                }
            }
        } else {
            if (d3 > d4) {
                if (d3 <= 0.0f) {
                    goto success;
                }
                if (d4 > d2) {
                    dot = pPlane3->x * pPlane4->x + pPlane3->y * pPlane4->y +
                          pPlane3->z * pPlane4->z;
                    if (d3 * dot > d4) {
                        goto single3;
                    } else {
                        goto solve34;
                    }
                } else {
                    dot = pPlane2->x * pPlane3->x + pPlane2->y * pPlane3->y +
                          pPlane2->z * pPlane3->z;
                    if (d3 * dot > d2) {
                        goto single3;
                    } else {
                        goto solve23;
                    }
                }
            } else {
                if (d4 <= 0.0f) {
                    goto success;
                }
                if (d2 > d3) {
                    dot = pPlane4->x * pPlane2->x + pPlane4->y * pPlane2->y +
                          pPlane4->z * pPlane2->z;
                    if (d4 * dot > d2) {
                        goto single4;
                    } else {
                        goto solve42;
                    }
                } else {
                    dot = pPlane3->x * pPlane4->x + pPlane3->y * pPlane4->y +
                          pPlane3->z * pPlane4->z;
                    if (d4 * dot > d3) {
                        goto single4;
                    } else {
                        goto solve34;
                    }
                }
            }
        }

    single2:
        if (d2 > d1) {
            continue;
        }
        pOut->unkC = pSelf->unk34 - d2 * d2;
        goto finish;

    single3:
        if (d3 > d1) {
            continue;
        }
        pOut->unkC = pSelf->unk34 - d3 * d3;
        goto finish;

    single4:
        if (d4 > d1) {
            continue;
        }
        pOut->unkC = pSelf->unk34 - d4 * d4;
        goto finish;

    solve23:
        {
            f32 lambda = (dot * d3 - d2) / (dot * dot - 1.0f);
            f32 mu = d3 - lambda * dot;
            v.x = lambda * pPlane2->x + mu * pPlane3->x;
            v.y = lambda * pPlane2->y + mu * pPlane3->y;
            v.z = lambda * pPlane2->z + mu * pPlane3->z;
        }
        goto solveResult;

    solve34:
        {
            f32 lambda = (dot * d4 - d3) / (dot * dot - 1.0f);
            f32 mu = d4 - lambda * dot;
            v.x = lambda * pPlane3->x + mu * pPlane4->x;
            v.y = lambda * pPlane3->y + mu * pPlane4->y;
            v.z = lambda * pPlane3->z + mu * pPlane4->z;
        }
        goto solveResult;

    solve42:
        {
            f32 lambda = (dot * d2 - d4) / (dot * dot - 1.0f);
            f32 mu = d2 - lambda * dot;
            v.x = lambda * pPlane4->x + mu * pPlane2->x;
            v.y = lambda * pPlane4->y + mu * pPlane2->y;
            v.z = lambda * pPlane4->z + mu * pPlane2->z;
        }
    solveResult: {
        f32 lenSq = v.x * v.x + v.y * v.y + v.z * v.z;
        f32 len = nw4r::math::FSqrt(lenSq);
        if (len > d1) {
            continue;
        }
        if (len >= pSelf->unk30) {
            continue;
        }
        pOut->unkC = pSelf->unk34 - lenSq;
    }
        goto finish;

    finish:
        pOut->unkC = nw4r::math::FSqrt(pOut->unkC) - d1;
        if (pOut->unkC < 0.0f) {
            continue;
        }

    success:
        pOut->unk0 = pPlane1->x;
        pOut->unk4 = pPlane1->y;
        pOut->unk8 = pPlane1->z;
        pOut->unk10 = pEntry->unkE;
        return 1;
    }

    return 0;
}

/**
 * @brief Tests a segment against the current collision entry
 *
 * @param pSelf Collision element
 * @param pUnk44 Segment
 * @param unk Output structure
 * @return Whether the segment hit the entry
 */
// TODO(fork): 96.01% registers: pData, pEntry, pPlane and the plane base use other registers
// and the plane base is kept instead of reloaded after the swap.
extern "C" int fn_801BC854(Unk801BC7C8* pSelf, u32* pUnk44, u32 unk) {
    const Unk801BC854_Ray* pRay = (const Unk801BC854_Ray*)pUnk44;
    Unk801BD230_Out* pOut = (Unk801BD230_Out*)unk;
    Unk801BC7C8_Data* pData = pSelf->unk0;
    Unk801BC7C8_Entry* pEntry = &pData->unk8[*pSelf->unk1C];
    const Unk801BC7C8_Vec* pPoint = &pData->unk0[pEntry->unk4];
    const Unk801BC7C8_Vec* pPlane = &pData->unk4[pEntry->unk6];

    Unk801BC7C8_Vec v0;
    v0.x = pRay->unk0.x - pPoint->x;
    v0.y = pRay->unk0.y - pPoint->y;
    v0.z = pRay->unk0.z - pPoint->z;

    Unk801BC7C8_Vec v1;
    v1.x = v0.x + pRay->unkC.x;
    v1.y = v0.y + pRay->unkC.y;
    v1.z = v0.z + pRay->unkC.z;

    f32 t0 = v0.x * pPlane->x + v0.y * pPlane->y + v0.z * pPlane->z;
    f32 t1 = v1.x * pPlane->x + v1.y * pPlane->y + v1.z * pPlane->z;
    if (t0 > t1) {
        f32 tmp = t0;
        t0 = t1;
        t1 = tmp;
        Unk801BC7C8_Vec vtmp = v0;
        v0 = v1;
        v1 = vtmp;
    }

    if (t0 >= 0.0f) {
        return 0;
    }
    if (t1 <= 0.0f) {
        return 0;
    }

    f32 t = -t0 / (t1 - t0);
    Unk801BC7C8_Vec hit;
    hit.x = t * (v1.x - v0.x) + v0.x;
    hit.y = t * (v1.y - v0.y) + v0.y;
    hit.z = t * (v1.z - v0.z) + v0.z;

    const Unk801BC7C8_Vec* pPlane2 = &pData->unk4[pEntry->unk8];
    if (hit.x * pPlane2->x + hit.y * pPlane2->y + hit.z * pPlane2->z > 0.0f) {
        return 0;
    }

    const Unk801BC7C8_Vec* pPlane3 = &pData->unk4[pEntry->unkA];
    if (hit.x * pPlane3->x + hit.y * pPlane3->y + hit.z * pPlane3->z > 0.0f) {
        return 0;
    }

    const Unk801BC7C8_Vec* pPlane4 = &pData->unk4[pEntry->unkC];
    if (hit.x * pPlane4->x + hit.y * pPlane4->y + hit.z * pPlane4->z - pEntry->unk0 > 0.0f) {
        return 0;
    }

    f32 dist = -t0;
    f32 d20 = v0.x * pPlane2->x + v0.y * pPlane2->y + v0.z * pPlane2->z;
    if (d20 > 0.0f) {
        f32 d21 = v1.x * pPlane2->x + v1.y * pPlane2->y + v1.z * pPlane2->z;
        dist = -t1 - d21 * (t1 - t0) / (d20 - d21);
    } else {
        f32 d30 = v0.x * pPlane3->x + v0.y * pPlane3->y + v0.z * pPlane3->z;
        if (d30 > 0.0f) {
            f32 d31 = v1.x * pPlane3->x + v1.y * pPlane3->y + v1.z * pPlane3->z;
            dist = -t1 - d31 * (t1 - t0) / (d30 - d31);
        } else {
            f32 d40 = v0.x * pPlane4->x + v0.y * pPlane4->y + v0.z * pPlane4->z - pEntry->unk0;
            if (d40 > 0.0f) {
                f32 d41 = v1.x * pPlane4->x + v1.y * pPlane4->y + v1.z * pPlane4->z - pEntry->unk0;
                dist = -t1 - d41 * (t1 - t0) / (d40 - d41);
            }
        }
    }

    pOut->unkC = dist;
    pOut->unk0 = pPlane->x;
    pOut->unk4 = pPlane->y;
    pOut->unk8 = pPlane->z;
    pOut->unk10 = pEntry->unkE;
    pOut->unk14 = hit.x + pPoint->x;
    pOut->unk18 = hit.y + pPoint->y;
    pOut->unk1C = hit.z + pPoint->z;
    return 1;
}

/**
 * @brief Builds the eight corner points of the element's box
 *
 * @param pSelf Collision element
 * @param pPos Center position
 * @param pBasis Rotation basis (three rows of three floats)
 * @param pExt Box extents
 * @return Whether the center could be located
 */
// TODO(fork): 76.35% registers: the half extents are a VEC3 (its three dead stack slots give
// retail's frame, 0x90), the corner statements are in retail's store order, and the order of
// the six corner-offset declarations is a register lever. What is left is the FPR allocation
// and scheduling: retail keeps the scaled half extents in f12/f9/f0 and assigns f26-f31 to the
// long-lived corner offsets differently.
extern "C" int fn_801BC564(Unk801BC7C8* pSelf, const Unk801BC7C8_Vec* pPos, const f32* pBasis,
                           const f32* pExt) {
    if (!fn_801BD3C4(pSelf, pPos)) {
        return 0;
    }

    nw4r::math::VEC3 half(pExt[0], pExt[1], pExt[2]);
    f32 ax = pBasis[0] * (half.x * 0.5f);
    f32 ay = pBasis[1] * (half.x * 0.5f);
    f32 az = pBasis[2] * (half.x * 0.5f);
    f32 bx = pBasis[3] * (half.y * 0.5f);
    f32 by = pBasis[4] * (half.y * 0.5f);
    f32 bz = pBasis[5] * (half.y * 0.5f);
    f32 cx = pBasis[6] * (half.z * 0.5f);
    f32 cy = pBasis[7] * (half.z * 0.5f);
    f32 cz = pBasis[8] * (half.z * 0.5f);

    f32 x0 = pPos->x - ax;
    f32 y1 = pPos->y + ay;
    f32 x1 = pPos->x + ax;
    f32 y0 = pPos->y - ay;
    f32 z0 = pPos->z - az;
    f32 z1 = pPos->z + az;

    pSelf->unk5C[1].unk0.x = cx + (bx + x1);
    pSelf->unk5C[0].unk0.x = cx + (bx + x0);
    pSelf->unk5C[3].unk0.x = (bx + x0) - cx;
    pSelf->unk5C[2].unk0.x = (bx + x1) - cx;
    pSelf->unk5C[4].unk0.x = cx + (x0 - bx);
    pSelf->unk5C[1].unk0.y = cy + (by + y1);
    pSelf->unk5C[0].unk0.y = cy + (by + y0);
    pSelf->unk5C[1].unk0.z = cz + (bz + z1);
    pSelf->unk5C[0].unk0.z = cz + (bz + z0);
    pSelf->unk5C[2].unk0.y = (by + y1) - cy;
    pSelf->unk5C[2].unk0.z = (bz + z1) - cz;
    pSelf->unk5C[3].unk0.y = (by + y0) - cy;
    pSelf->unk5C[3].unk0.z = (bz + z0) - cz;
    pSelf->unk5C[4].unk0.y = cy + (y0 - by);
    pSelf->unk5C[4].unk0.z = cz + (z0 - bz);
    pSelf->unk5C[5].unk0.x = cx + (x1 - bx);
    pSelf->unk5C[5].unk0.y = cy + (y1 - by);
    pSelf->unk5C[5].unk0.z = cz + (z1 - bz);
    pSelf->unk5C[6].unk0.x = (x1 - bx) - cx;
    pSelf->unk5C[6].unk0.y = (y1 - by) - cy;
    pSelf->unk5C[6].unk0.z = (z1 - bz) - cz;
    pSelf->unk5C[7].unk0.x = (x0 - bx) - cx;
    pSelf->unk5C[7].unk0.y = (y0 - by) - cy;
    pSelf->unk5C[7].unk0.z = (z0 - bz) - cz;

    pSelf->unk20 = 3;
    pSelf->unk1C++;
    pSelf->unk17C = 7;
    return 1;
}

/**
 * @brief Clears the word at 0x0 of the specified object
 *
 * @param pObj Target object
 */
extern "C" void fn_801BD510(Unk801BD510* pObj) {
    pObj->unk0 = 0;
}

/**
 * @brief Converts the four stored offsets of a structure into pointers
 *
 * @param pObj Target object
 * @param pData Structure to convert
 */
extern "C" void fn_801BD4CC(Unk801BD4CC* pObj, Unk801BD4CC_Data* pData) {
    pObj->mpData = pData;
    pObj->mpData->unk0 = (u32)((u8*)pObj->mpData + pObj->mpData->unk0);
    pObj->mpData->unk4 = (u32)((u8*)pObj->mpData + pObj->mpData->unk4);
    pObj->mpData->unk8 = (u32)((u8*)pObj->mpData + pObj->mpData->unk8);
    pObj->mpData->unkC = (u32)((u8*)pObj->mpData + pObj->mpData->unkC);
}

/**
 * @brief Sets up the transform of a collision element
 *
 * @param pSelf Collision element
 * @param pPos Position
 * @param radius Radius
 * @return Whether the element was set up
 */
extern "C" int fn_801BC7C8(Unk801BC7C8* pSelf, const Unk801BC7C8_Vec* pPos, f32 radius) {
    if (!fn_801BD3C4(pSelf, pPos)) {
        return 0;
    }

    pSelf->unk24 = pPos->x;
    pSelf->unk28 = pPos->y;
    pSelf->unk2C = pPos->z;
    pSelf->unk30 = radius;
    pSelf->unk34 = radius * radius;
    pSelf->unk20 = 0;

    return 1;
}

/**
 * @brief Advances through the element list, testing each entry
 *
 * @param pSelf Collision element
 * @param unk Argument forwarded to the test
 * @return Whether an entry was accepted
 */
extern "C" int fn_801BCC10(Unk801BC7C8* pSelf, u32 unk) {
    while (*++pSelf->unk1C != 0) {
        if (fn_801BC854(pSelf, &pSelf->unk44, unk)) {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Tests the position against the planes of the current collision entry
 *
 * @param pSelf Collision element
 * @param pPos Position
 * @param unk Output structure
 * @return Whether every plane test passed
 */
extern "C" int fn_801BD230(Unk801BC7C8* pSelf, f32* pPos, u32 unk) {
    Unk801BC7C8_Data* pData = pSelf->unk0;
    Unk801BD230_Out* pOut = (Unk801BD230_Out*)unk;
    Unk801BC7C8_Entry* pEntry = &pData->unk8[*pSelf->unk1C];
    Unk801BC7C8_Vec* pPoint = &pData->unk0[pEntry->unk4];

    Unk801BC7C8_Vec delta;
    delta.x = pPos[0] - pPoint->x;
    delta.y = pPos[1] - pPoint->y;
    delta.z = pPos[2] - pPoint->z;

    Unk801BC7C8_Vec* pPlane = &pData->unk4[pEntry->unk8];
    if (delta.x * pPlane->x + delta.y * pPlane->y + delta.z * pPlane->z > 0.0f) {
        return 0;
    }

    pPlane = &pData->unk4[pEntry->unkA];
    if (delta.x * pPlane->x + delta.y * pPlane->y + delta.z * pPlane->z > 0.0f) {
        return 0;
    }

    pPlane = &pData->unk4[pEntry->unkC];
    if (delta.x * pPlane->x + delta.y * pPlane->y + delta.z * pPlane->z > pEntry->unk0) {
        return 0;
    }

    pPlane = &pData->unk4[pEntry->unk6];
    f32 dist = -delta.x * pPlane->x - delta.y * pPlane->y - delta.z * pPlane->z;
    pOut->unkC = dist;
    if (dist < 0.0f || dist > pSelf->unk0->unk10) {
        return 0;
    }

    pOut->unk0 = pPlane->x;
    pOut->unk4 = pPlane->y;
    pOut->unk8 = pPlane->z;
    pOut->unk10 = pEntry->unkE;
    pOut->unk14 = pPos[0];
    pOut->unk18 = pPos[1];
    pOut->unk1C = pPos[2];
    return 1;
}

/**
 * @brief Descends the octree to the leaf node containing the specified position
 *
 * @param pSelf Collision element
 * @param pPos Position to look up
 * @return Whether a leaf node was found
 */
// TODO(fork): 99.09% registers: retail enters the loop through a branch to the shared load (while
// form); the while/for forms move index from r0 to r4, the do-while keeps every other instruction identical.
extern "C" int fn_801BD3C4(Unk801BC7C8* pSelf, const Unk801BC7C8_Vec* pPos) {
    Unk801BC7C8_Data* pData = pSelf->unk0;

    u32 x = (s32)(pPos->x - pData->unk14);
    if (x & pData->unk20) {
        return 0;
    }

    u32 y = (s32)(pPos->y - pData->unk18);
    if (y & pData->unk24) {
        return 0;
    }

    u32 z = (s32)(pPos->z - pData->unk1C);
    if (z & pData->unk28) {
        return 0;
    }

    int shift = pData->unk2C;
    int* pNode = pData->unkC;
    int index = ((z >> shift) << pData->unk34) | ((y >> shift) << pData->unk30) | (x >> shift);
    int offset = pNode[index];
    do {
        shift--;
        pNode = (int*)((u8*)pNode + offset);
        index = (((z >> shift) & 1) << 2) | (((y >> shift) & 1) << 1) | ((x >> shift) & 1);
    } while ((offset = pNode[index]) >= 0);
    pSelf->unk1C = (u16*)((u8*)pNode + (offset & 0x7FFFFFFF));
    return 1;
}
