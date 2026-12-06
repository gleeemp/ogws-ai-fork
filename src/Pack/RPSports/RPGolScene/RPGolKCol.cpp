#include <Pack/types_pack.h>

#include <decomp/decomp.h>
#include <nw4r/math/math_types.h>

/**
 * @brief 2D vector
 */
struct RPGolKColVec2 {
    f32 x; // at 0x0
    f32 y; // at 0x4
};

/**
 * @brief Empty function
 */
extern "C" void fn_802A740C(void) {
}

/**
 * @brief Clears a field
 *
 * @param pObj Object
 */
extern "C" void fn_802A5E2C(u8* pObj) {
    *(u32*)(pObj + 0x64) = 0;
}

/**
 * @brief Scales a 2D vector
 *
 * @param pDst Destination
 * @param pSrc Source
 * @param scale Scale
 */
extern "C" void fn_802A4744(RPGolKColVec2* pDst, const RPGolKColVec2* pSrc, f32 scale) {
    pDst->y = pSrc->y * scale;
    pDst->x = pSrc->x * scale;
}

/**
 * @brief Adds two 2D vectors
 *
 * @param pDst Destination
 * @param pA First vector
 * @param pB Second vector
 */
extern "C" void fn_802A4720(RPGolKColVec2* pDst, const RPGolKColVec2* pA, const RPGolKColVec2* pB) {
    pDst->y = pA->y + pB->y;
    pDst->x = pA->x + pB->x;
}

/**
 * @brief Gets a halfword from an indexed entry
 *
 * @param pObj Object
 */
extern "C" u16 fn_802A3F78(u8* pObj) {
    u16 index = *(u16*)(*(u8**)(pObj + 0x58));
    return *(u16*)(*(u8**)(pObj + 0xC) + (index << 4) + 0xE);
}

/**
 * @brief Advances a pointer and tests the next halfword
 *
 * @param pObj Object
 */
extern "C" s32 fn_802A431C(u8* pObj) {
    u16* p = (u16*)(*(u8**)(pObj + 0x58) + 2);
    *(u8**)(pObj + 0x58) = (u8*)p;
    return *p != 0;
}

/**
 * @brief Gets a pointer to an indexed entry
 *
 * @param pObj Object
 */
extern "C" u8* fn_802A3F94(u8* pObj) {
    u16 index = *(u16*)(*(u8**)(pObj + 0x58));
    u16 offset = *(u16*)(*(u8**)(pObj + 0xC) + (index << 4) + 6);
    return *(u8**)(pObj + 8) + offset * 0xC;
}

/**
 * @brief Sets a position, a float and a pointer
 *
 * @param pObj Object
 * @param pPos Position
 * @param value Value
 */
extern "C" void fn_802A58CC(u8* pObj, const f32* pPos, f32 value) {
    *(f32*)(pObj + 0x40) = pPos[0];
    *(f32*)(pObj + 0x44) = pPos[1];
    *(f32*)(pObj + 0x48) = pPos[2];
    *(f32*)(pObj + 0x54) = value;
    *(u32*)(pObj + 0x58) = *(u32*)(pObj + 0x280);
}

/**
 * @brief Sets an entry pointer, a position and two floats
 *
 * @param pObj Object
 * @param pPos Position
 * @param value0 First value
 * @param value1 Second value
 */
extern "C" void fn_802A5E38(u8* pObj, const f32* pPos, f32 value0, f32 value1) {
    u16 index = *(u16*)(*(u8**)(pObj + 0x58));
    *(u8**)(pObj + 0x64) = *(u8**)(pObj + 0xC) + (index << 4);
    *(f32*)(pObj + 0x68) = pPos[0];
    *(f32*)(pObj + 0x6C) = pPos[1];
    *(f32*)(pObj + 0x70) = pPos[2];
    *(f32*)(pObj + 0x74) = value0;
    *(f32*)(pObj + 0x78) = value1;
}

extern "C" s32 fn_802A5E74(u8* pObj, u8* pPos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, f32 arg8);

/**
 * @brief Calls the setup function with this object's parameters
 *
 * @param pObj Object
 */
extern "C" void fn_802A58A8(u8* pObj, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    f32 value = *(f32*)(pObj + 0x54);
    fn_802A5E74(pObj, pObj + 0x40, 0, -1, arg1, arg2, arg3, arg4, value);
}

/**
 * @brief Frees a memory block
 *
 * @param pMem Memory block
 * @param count Element count
 */
extern "C" void* fn_802A73CC(void* pMem, s32 count) {
    if (pMem != 0 && count > 0) {
        ::operator delete(pMem);
    }
    return pMem;
}

/**
 * @brief Advances to the next entry and gets a halfword
 *
 * @param pObj Object
 */
extern "C" u16 fn_802A6528(u8* pObj) {
    u16* pEntry = *(u16**)(pObj + 0x58);
    if (pEntry == 0) {
        return 0;
    }
    u16* pNext = pEntry + 1;
    *(u16**)(pObj + 0x58) = pNext;
    u16 index = *pNext;
    if (index == 0) {
        *(u16**)(pObj + 0x58) = 0;
        return 0;
    }
    return *(u16*)(*(u8**)(pObj + 0xC) + index * 16 + 0xE);
}

/**
 * @brief Adds two 3D vectors
 *
 * @param pDst Destination
 * @param pA First vector
 * @param pB Second vector
 */
extern "C" void fn_802A6504(nw4r::math::VEC3* pDst, const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB) {
    nw4r::math::VEC3Add(pDst, pA, pB);
}

extern "C" void fn_802A3FBC(f32* pDst, u8* pUnk, const f32* pA, const f32* pB, const f32* pDir) DECOMP_DONT_INLINE;

/**
 * @brief Calls the update function with this object's entry data
 *
 * @param pUnk Unknown argument passed through
 * @param pObj Object
 */
extern "C" void fn_802A402C(u8* pUnk, u8* pObj) {
    u16 index = *(u16*)(*(u8**)(pObj + 0x58));
    u8* pEntry = *(u8**)(pObj + 0xC) + (index << 4);
    fn_802A3FBC((f32*)pUnk, pObj, (const f32*)(pObj + 0x4C),
                (const f32*)(*(s32*)(pObj + 4) + *(u16*)(pEntry + 4) * 0xC),
                (const f32*)(*(s32*)(pObj + 8) + *(u16*)(pEntry + 6) * 0xC));
}

extern "C" void __register_global_object(void* pObj, void* pDtor, void* pNode);
extern "C" void __dt__Q23EGG5ColorFv(void* pObj, s32 flag);
extern "C" u8 lbl_804BF8F0[8];
extern "C" u8 lbl_804A8CD0[0x10];

/**
 * @brief Initializes and registers the global color object
 */
extern "C" void fn_802A7410(void) {
    lbl_804BF8F0[0] = 0xFF;
    lbl_804BF8F0[1] = 0xFF;
    lbl_804BF8F0[2] = 0xFF;
    lbl_804BF8F0[3] = 0xEE;
    __register_global_object(lbl_804BF8F0, (void*)__dt__Q23EGG5ColorFv, lbl_804A8CD0);
}

extern "C" u8* fn_802A6FD4(u8* pObj, const f32* pPos);

/**
 * @brief Sets a position, a value and an entry pointer
 *
 * @param pObj Object
 * @param pPos Position
 * @param value Value
 */
extern "C" void fn_802A599C(u8* pObj, const f32* pPos, f32 value) {
    *(u8**)(pObj + 0x58) = fn_802A6FD4(pObj, pPos);
    *(f32*)(pObj + 0x40) = pPos[0];
    *(f32*)(pObj + 0x44) = pPos[1];
    *(f32*)(pObj + 0x48) = pPos[2];
    *(f32*)(pObj + 0x54) = value;
}

extern "C" f32 lbl_804C4318;

/**
 * @brief Computes a point on a plane along a direction
 *
 * @param pDst Destination
 * @param pUnk Unused argument
 * @param pA First point
 * @param pB Second point
 * @param pDir Direction
 */
// TODO(fork): 96.93% registers: retail computes dy (f2) before dx (f6) and folds pDir[0]*dx into
// fnmadds, this body folds the other way; the then-branch FPRs (f1 = pA[1], f0 = pA[0], f2 = pB[1])
// are one slot off.
extern "C" void fn_802A3FBC(f32* pDst, u8*, const f32* pA, const f32* pB, const f32* pDir) {
    if (lbl_804C4318 == pDir[1]) {
        f32 z = pB[1];
        pDst[1] = pA[1];
        pDst[0] = pA[0];
        pDst[2] = z;
        return;
    }
    f32 dy = pA[1] - pB[2];
    f32 dx = pA[0] - pB[0];
    f32 t = pDir[2] * dy - pDir[0] * dx;
    t /= pDir[1];
    pDst[0] = pA[0];
    pDst[2] = pA[1];
    pDst[1] = pB[1] + t;
}

extern "C" void fn_802A5248(u8* pObj, const f32* pPos, f32 value);

/**
 * @brief Initializes the collision state from a position
 *
 * @param pObj Object
 * @param pPos Position
 * @param value Value
 */
extern "C" void fn_802A5324(u8* pObj, const f32* pPos, f32 value) {
    *(u32*)(pObj + 0x284) = 1;
    *(u8**)(pObj + 0x27C) = pObj + 0x7C;
    *(f32*)(pObj + 0x294) = pPos[0];
    *(f32*)(pObj + 0x298) = pPos[1];
    *(f32*)(pObj + 0x29C) = value;
    fn_802A5248(pObj, pPos, value);
    *(u16*)(*(u8**)(pObj + 0x27C)) = 0;
    *(f32*)(pObj + 0x4C) = pPos[0];
    *(f32*)(pObj + 0x50) = pPos[1];
    *(f32*)(pObj + 0x54) = value;
    *(u32*)(pObj + 0x58) = *(u32*)(pObj + 0x280);
}

/**
 * @brief Fills the collision buffer from an entry list
 *
 * @param pObj Object
 * @param pEntry First entry
 */
extern "C" void fn_802A5810(u8* pObj, u8* pEntry) DECOMP_DONT_INLINE;
extern "C" void fn_802A5810(u8* pObj, u8* pEntry) {
    *(u8**)(pObj + 0x58) = pEntry;
    while (fn_802A5E74(pObj, pObj + 0x288, 1, *(s32*)(pObj + 0x2A0), 0, 0, 0, 0, *(f32*)(pObj + 0x29C)) != 0) {
        u16* pDst = *(u16**)(pObj + 0x27C);
        *pDst = *(u16*)(*(u8**)(pObj + 0x58));
        pDst++;
        *(u16**)(pObj + 0x27C) = pDst;
        if (pDst >= (u16*)(pObj + 0x27C)) {
            pDst--;
            *(u16**)(pObj + 0x27C) = pDst;
            return;
        }
    }
}

extern "C" u32 lbl_803C7DE0[4];
extern "C" void fn_802A6D3C(u8* pObj, const f32* pPos, const u32* pVec);

/**
 * @brief Sets up the collision state and fills the buffer
 *
 * @param pObj Object
 * @param pPos Position
 * @param arg2 Entry data
 * @param value Value
 */
extern "C" void fn_802A58F4(u8* pObj, const f32* pPos, s32 arg2, f32 value) {
    *(u32*)(pObj + 0x284) = 0;
    *(u8**)(pObj + 0x27C) = pObj + 0x7C;
    *(f32*)(pObj + 0x288) = pPos[0];
    *(f32*)(pObj + 0x28C) = pPos[1];
    *(f32*)(pObj + 0x290) = pPos[2];
    *(f32*)(pObj + 0x29C) = value;
    *(s32*)(pObj + 0x2A0) = arg2;
    if (value > *(f32*)(pObj + 0x3C)) {
        u32 vec[3];
        const u32* pSrc = lbl_803C7DE0;
        vec[0] = *pSrc++;
        vec[1] = *pSrc++;
        vec[2] = *pSrc++;
        fn_802A6D3C(pObj, pPos, vec);
    } else {
        fn_802A5810(pObj, fn_802A6FD4(pObj, pPos));
    }
    *(u16*)(*(u8**)(pObj + 0x27C)) = 0;
}

extern "C" void fn_802A4760(u8* pObj, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

/**
 * @brief Visits every grid cell overlapping a position
 *
 * @param pObj Object
 * @param pPos Position
 * @param value Value
 */
extern "C" void fn_802A5248(u8* pObj, const f32* pPos, f32) {
    s32 dx = (s32)(pPos[0] - *(f32*)(pObj + 0x18));
    if (!(dx & *(u32*)(pObj + 0x24))) {
        s32 dy = (s32)(pPos[1] - *(f32*)(pObj + 0x20));
        if (!(dy & *(u32*)(pObj + 0x2C))) {
            u32 mask = *(u32*)(pObj + 0x28);
            s32 base = *(s32*)(pObj + 0x10);
            u32 shift = *(u32*)(pObj + 0x30);
            u32 x = (u32)dx >> shift;
            u32 y = (u32)dy >> shift;
            u32 count = ~mask >> shift;
            for (u32 i = 0; i <= count; i++) {
                s32 offset = x | (y << *(u32*)(pObj + 0x38));
                offset = offset | (i << *(u32*)(pObj + 0x34));
                fn_802A4760(pObj, base, (s32)(offset * 4), shift, dx, dy);
            }
        }
    }
}

/**
 * @brief Finds the entry with the largest value
 *
 * @param pObj Object
 * @param pOut Best value
 * @param pVec Best vector
 * @param pIndex Best index
 */
extern "C" s32 fn_802A5720(u8* pObj, f32* pOut, f32* pVec, u16* pIndex) {
    f32 best = lbl_804C4318;
    f32 value;
    f32 vec[3];
    u16 index;
    f32 bestVec[3];
    u16 bestIndex;

    while (((s32(*)(u8*, void*, void*, void*, s32))fn_802A58A8)(pObj, &value, vec, &index, 0) != 0) {
        if (value > best) {
            best = value;
            bestVec[0] = vec[0];
            bestIndex = index;
            bestVec[1] = vec[1];
            bestVec[2] = vec[2];
        }
    }
    if (best > lbl_804C4318) {
        if (pOut != 0) {
            *pOut = best;
        }
        if (pVec != 0) {
            pVec[0] = bestVec[0];
            pVec[1] = bestVec[1];
            pVec[2] = bestVec[2];
        }
        if (pIndex != 0) {
            *pIndex = bestIndex;
        }
        return 1;
    }
    return 0;
}

/**
 * @brief Finds the leaf entry at a position in the collision grid
 *
 * @param pObj Object
 * @param pPos Position
 * @return Entry, or NULL when the position is outside the grid
 */
extern "C" u8* fn_802A6FD4(u8* pObj, const f32* pPos) {
    s32 dx = (s32)(pPos[0] - *(f32*)(pObj + 0x18));
    if (dx & *(u32*)(pObj + 0x24)) {
        return 0;
    }
    s32 dy = (s32)(pPos[1] - *(f32*)(pObj + 0x1C));
    if (dy & *(u32*)(pObj + 0x28)) {
        return 0;
    }
    s32 dz = (s32)(pPos[2] - *(f32*)(pObj + 0x20));
    if (dz & *(u32*)(pObj + 0x2C)) {
        return 0;
    }
    u32 shift = *(u32*)(pObj + 0x30);
    u8* node = *(u8**)(pObj + 0x10);
    u32 offset = (((u32)dz >> shift) << *(u32*)(pObj + 0x38) |
                  ((u32)dy >> shift) << *(u32*)(pObj + 0x34) |
                  (u32)dx >> shift) * 4;
    u32 value;
    while (true) {
        value = *(u32*)(node + offset);
        if (value & 0x80000000) {
            break;
        }
        shift--;
        node += value;
        offset = ((((u32)dz >> shift) & 1) << 2 | (((u32)dy >> shift) & 1) << 1 |
                  ((u32)dx >> shift) & 1) * 4;
    }
    return node + (value & 0x7FFFFFFF);
}

/**
 * @brief Intersects a ray with a plane and writes the point
 *
 * @param pOut Destination
 * @param pA Ray origin
 * @param pB First plane point
 * @param pC Plane normal
 * @param pD Second plane point
 * @param scale Scale
 */
extern "C" void fn_802A424C(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pA,
                            const nw4r::math::VEC3* pB, const nw4r::math::VEC3* pC,
                            const nw4r::math::VEC3* pD, f32 scale) DECOMP_DONT_INLINE;
extern "C" void fn_802A424C(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB, const nw4r::math::VEC3* pC,
                           const nw4r::math::VEC3* pD, f32 scale) {
    nw4r::math::VEC3 cross;

    nw4r::math::VEC3Cross(&cross, pB, pD);
    nw4r::math::VEC3Scale(&cross, &cross, scale / nw4r::math::VEC3Dot(&cross, pC));
    nw4r::math::VEC3Add(&cross, &cross, pA);
    u32 x = *(u32*)&cross.x;
    u32 y = *(u32*)&cross.y;
    *(u32*)&pOut->x = x;
    *(u32*)&pOut->y = y;
    *(u32*)&pOut->z = *(u32*)&cross.z;
}

/**
 * @brief Intersects a segment against two planes of an entry
 *
 * @param pObj Object
 */
extern "C" void fn_802A4194(u8* pObj) {
    u16 index = *(u16*)(*(u8**)(pObj + 0x58));
    u8* pEntry = *(u8**)(pObj + 0xC) + (index << 4);
    u8* pBase8 = *(u8**)(pObj + 8);
    u8* pBase4 = *(u8**)(pObj + 4);
    u8* p6;
    u8* pA;
    u8* pC;
    u8* p4;
    u8* p8;

    p6 = pBase8 + *(u16*)(pEntry + 6) * 0xC;
    pC = pBase8 + *(u16*)(pEntry + 0xC) * 0xC;
    p4 = pBase4 + *(u16*)(pEntry + 4) * 0xC;
    p8 = pBase8 + *(u16*)(pEntry + 8) * 0xC;
    pA = pBase8 + *(u16*)(pEntry + 0xA) * 0xC;
    f32 v0[3];
    f32 v1[3];

    fn_802A424C((nw4r::math::VEC3*)v0, (const nw4r::math::VEC3*)p4, (const nw4r::math::VEC3*)p6,
                (const nw4r::math::VEC3*)pC, (const nw4r::math::VEC3*)p8, *(f32*)pEntry);
    fn_802A424C((nw4r::math::VEC3*)v1, (const nw4r::math::VEC3*)p4, (const nw4r::math::VEC3*)p6,
                (const nw4r::math::VEC3*)pC, (const nw4r::math::VEC3*)pA, *(f32*)pEntry);
}

struct RPGolKColPlanes {
    f32 a; // at 0x0
    f32 b; // at 0x4
    f32 c; // at 0x8
    f32 d; // at 0xC
    f32 e; // at 0x10
    f32 f; // at 0x14
};

extern "C" void fn_802A3998(nw4r::math::VEC2* pOut, const void* pA, const void* pB,
                            s32 offset, const u8* pData, const u8* pEntry,
                            RPGolKColPlanes planes);

/**
 * @brief Tests a segment against three plane entries
 *
 * @param pObj Object
 * @param value Value
 */
extern "C" s32 fn_802A4068(u8* pObj, f32 value) {
    u16 index = *(u16*)(*(u8**)(pObj + 0x58));
    u8* pEntry = *(u8**)(pObj + 0xC) + (index << 4);
    u8* pData = *(u8**)(pObj + 0x60) + index * 0x1C;
    u8* pA = *(u8**)(pObj + 4) + *(u16*)(pEntry + 4) * 0xC;
    RPGolKColPlanes planes;

    planes.a = *(f32*)(pData + 0x14);
    planes.b = *(f32*)(pData + 0x18);
    planes.c = *(f32*)(pData + 0x0C);
    planes.d = *(f32*)(pData + 0x10);
    planes.e = *(f32*)(pData + 0x04);
    planes.f = *(f32*)(pData + 0x08);

    nw4r::math::VEC2 out;
    fn_802A3998(&out, pA, pObj + 0x4C, index * 0x1C, pData, pEntry, planes);
    if (out.x * planes.e + out.y * planes.f >= -value) {
        return 0;
    }
    if (out.x * planes.c + out.y * planes.d >= -value) {
        return 0;
    }
    if (out.x * planes.a + out.y * planes.b - *(f32*)pData >= -value) {
        return 0;
    }
    return 1;
}
