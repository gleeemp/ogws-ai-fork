#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolRemap.h>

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
 * @brief Clears a field
 *
 * @param pObj Object
 */
extern "C" void fn_802A5E2C(RPGolClub7E88* pObj) {
    pObj->mp64 = NULL;
}

/**
 * @brief Scales a 2D vector
 *
 * @param pDst Destination
 * @param pSrc Source
 * @param scale Scale
 */
extern "C" void fn_802A4744(RPGolKColVec2* pDst, const RPGolKColVec2* pSrc, f32 scale) DECOMP_DONT_INLINE;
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
extern "C" void fn_802A4720(RPGolKColVec2* pDst, const RPGolKColVec2* pA, const RPGolKColVec2* pB) DECOMP_DONT_INLINE;
extern "C" void fn_802A4720(RPGolKColVec2* pDst, const RPGolKColVec2* pA, const RPGolKColVec2* pB) {
    pDst->y = pA->y + pB->y;
    pDst->x = pA->x + pB->x;
}

/**
 * @brief Gets a halfword from an indexed entry
 *
 * @param pObj Object
 */
extern "C" u16 fn_802A3F78(RPGolClub7E88* pObj) {
    u16 index = *pObj->mp58;
    return pObj->mpEntries[index].mE;
}

extern "C" bool fn_802A431C(RPGolClub7E88* pObj);

/**
 * @brief Gets a pointer to an indexed entry
 *
 * @param pObj Object
 */
extern "C" u8* fn_802A3F94(RPGolClub7E88* pObj) {
    u16 index = *pObj->mp58;
    u16 offset = pObj->mpEntries[index].m6;
    return pObj->mp8 + offset * 0xC;
}

/**
 * @brief Sets a position, a float and a pointer
 *
 * @param pObj Object
 * @param pPos Position
 * @param value Value
 */
extern "C" void fn_802A58CC(RPGolClub7E88* pObj, const f32* pPos, f32 value) {
    pObj->mUnk40[0] = pPos[0];
    pObj->mUnk40[1] = pPos[1];
    pObj->mUnk40[2] = pPos[2];
    pObj->mUnk54 = value;
    pObj->mp58 = pObj->mp280;
}

/**
 * @brief Sets an entry pointer, a position and two floats
 *
 * @param pObj Object
 * @param pPos Position
 * @param value0 First value
 * @param value1 Second value
 */
extern "C" void fn_802A5E38(RPGolClub7E88* pObj, const f32* pPos, f32 value0, f32 value1) {
    u16 index = *pObj->mp58;
    pObj->mp64 = &pObj->mpEntries[index];
    pObj->mUnk68[0] = pPos[0];
    pObj->mUnk68[1] = pPos[1];
    pObj->mUnk68[2] = pPos[2];
    pObj->mUnk74 = value0;
    pObj->mUnk78 = value1;
}

extern "C" s32 fn_802A5E74(RPGolClub7E88* pObj, f32* pPos, s32 arg2, u32 arg3,
                          f32* pOutDist, f32* pOutVec, u16* pOutIndex, s32 arg7,
                          f32 radius);

/**
 * @brief Calls the setup function with this object's parameters
 *
 * @param pObj Object
 */
extern "C" void fn_802A58A8(RPGolClub7E88* pObj, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    f32 value = pObj->mUnk54;
    fn_802A5E74(pObj, pObj->mUnk40, 0, -1, (f32*)arg1, (f32*)arg2, (u16*)arg3, arg4,
                value);
}

/**
 * @brief One collision plane built from an entry by fn_802A70D0
 */
struct RPGolKColPlane {
    RPGolKColPlane() {}
    ~RPGolKColPlane() {}

    f32 m0;               // at 0x0
    nw4r::math::VEC2 m4;  // at 0x4
    nw4r::math::VEC2 mC;  // at 0xC
    nw4r::math::VEC2 m14; // at 0x14
};

/**
 * @brief Header of a collision file, as fn_802A7248 reads it
 *
 * The four words at 0x0 are offsets from the start of the file; the rest are
 * copied into the object.
 */
struct RPGolKColFile {
    s32 m4;       // at 0x0 (offset of the first vertex array)
    s32 m8;       // at 0x4 (offset of the second vertex array)
    s32 mEntries; // at 0x8 (offset of the entry table)
    s32 m10;      // at 0xC (offset of the end of the entry table)
    f32 m14;      // at 0x10
    f32 m18;      // at 0x14
    f32 m1C;      // at 0x18
    f32 m20;      // at 0x1C
    u32 m24;      // at 0x20
    u32 m28;      // at 0x24
    u32 m2C;      // at 0x28
    u32 m30;      // at 0x2C
    u32 m34;      // at 0x30
    u32 m38;      // at 0x34
    f32 m3C;      // at 0x38
};

extern "C" void fn_802A70D0(RPGolClub7E88* pObj, RPGolKColEntry* pEntry,
                           RPGolKColPlane* pPlane);

/**
 * @brief Builds the collision grid of the object from a file
 *
 * @param pObj Object
 * @param pFile Collision file
 */
extern "C" void fn_802A7248(RPGolClub7E88* pObj, RPGolKColFile* pFile) {
    pObj->mp4 = (u8*)pFile->m4;
    pObj->mp8 = (u8*)pFile->m8;
    pObj->mpEntries = (RPGolKColEntry*)pFile->mEntries;
    pObj->mp10 = (u8*)pFile->m10;

    pObj->mUnk14 = pFile->m14;
    pObj->mUnk18 = pFile->m18;
    pObj->mUnk1C = pFile->m1C;
    pObj->mUnk20 = pFile->m20;
    pObj->mUnk24 = pFile->m24;
    pObj->mUnk28 = pFile->m28;
    pObj->mUnk2C = pFile->m2C;
    pObj->mUnk30 = pFile->m30;
    pObj->mUnk34 = pFile->m34;
    pObj->mUnk38 = pFile->m38;
    pObj->mUnk3C = pFile->m3C;

    pObj->mp4 = (u8*)pFile + (u32)pObj->mp4;
    pObj->mp8 = (u8*)pFile + (u32)pObj->mp8;
    pObj->mpEntries = (RPGolKColEntry*)((u8*)pFile + (u32)pObj->mpEntries);
    pObj->mp10 = (u8*)pFile + (u32)pObj->mp10;

    pObj->mUnk40[0] = 0.0f;
    pObj->mUnk40[1] = 0.0f;
    pObj->mUnk40[2] = 0.0f;
    pObj->mUnk54 = 0.0f;

    pObj->mp58 = NULL;
    pObj->mp280 = pObj->mUnk7C - 1;

    pObj->mUnk5C = ((u32)pObj->mp10 - (u32)pObj->mpEntries) / 0x10 - 1;
    pObj->mp60 = (u8*)new RPGolKColPlane[pObj->mUnk5C + 1];

    for (s32 i = 1; i <= pObj->mUnk5C; i++) {
        fn_802A70D0(pObj, (RPGolKColEntry*)((u8*)pObj->mpEntries + i * 0x10),
                    (RPGolKColPlane*)((u8*)pObj->mp60 + i * 0x1C));
    }

    pObj->mp64 = NULL;
}

/**
 * @brief Advances to the next entry and gets a halfword
 *
 * @param pObj Object
 */
extern "C" u32 fn_802A6528(RPGolClub7E88* pObj) {
    if (pObj->mp58 == NULL) {
        return 0;
    }
    while (*++pObj->mp58 != 0) {
        return pObj->mpEntries[*pObj->mp58].mE;
    }
    pObj->mp58 = NULL;
    return 0;
}

/**
 * @brief Adds two 3D vectors
 *
 * @param pDst Destination
 * @param pA First vector
 * @param pB Second vector
 */
extern "C" void fn_802A6504(nw4r::math::VEC3* pDst, const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB) DECOMP_DONT_INLINE;
extern "C" void fn_802A6504(nw4r::math::VEC3* pDst, const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB) {
    nw4r::math::VEC3Add(pDst, pA, pB);
}

extern "C" void fn_802A3FBC(f32* pDst, RPGolClub7E88* pObj, const f32* pA, const f32* pB,
                            const f32* pDir) DECOMP_DONT_INLINE;

/**
 * @brief Calls the update function with this object's entry data
 *
 * @param pUnk Unknown argument passed through
 * @param pObj Object
 */
extern "C" void fn_802A402C(u8* pUnk, RPGolClub7E88* pObj) DECOMP_DONT_INLINE;
extern "C" void fn_802A402C(u8* pUnk, RPGolClub7E88* pObj) {
    u16 index = *pObj->mp58;
    RPGolKColEntry* pEntry = &pObj->mpEntries[index];
    fn_802A3FBC((f32*)pUnk, pObj, pObj->mUnk4C, (const f32*)(pObj->mp4 + pEntry->m4 * 0xC),
                (const f32*)(pObj->mp8 + pEntry->m6 * 0xC));
}

extern "C" void __register_global_object(void* pObj, void* pDtor, void* pNode);
// TODO(fork): mangled ctor/dtor kept: this unit passes its address to __construct_array/
// __destroy_arr/__register_global_object, and a constructor's address has no C++ spelling.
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

extern "C" u16* fn_802A6FD4(RPGolClub7E88* pObj, const f32* pPos);

/**
 * @brief Sets a position, a value and an entry pointer
 *
 * @param pObj Object
 * @param pPos Position
 * @param value Value
 */
extern "C" void fn_802A599C(RPGolClub7E88* pObj, const f32* pPos, f32 value) {
    pObj->mp58 = fn_802A6FD4(pObj, pPos);
    pObj->mUnk40[0] = pPos[0];
    pObj->mUnk40[1] = pPos[1];
    pObj->mUnk40[2] = pPos[2];
    pObj->mUnk54 = value;
}

/**
 * @brief Projects a ground position straight down or up onto a plane
 *
 * @param pDst Destination
 * @param pUnk Unused argument
 * @param pA Ground position, x and z
 * @param pB Point of the plane
 * @param pDir Normal of the plane
 */
extern "C" void fn_802A3FBC(f32* pDst, RPGolClub7E88*, const f32* pA, const f32* pB, const f32* pDir) {
    if (0.0f == pDir[1]) {
        f32 y = pA[1];
        pDst[1] = pB[1];
        pDst[0] = pA[0];
        pDst[2] = y;
        return;
    }
    f32 dx = pA[0] - pB[0];
    f32 dy = pA[1] - pB[2];
    f32 t = (-(pDir[0] * dx + pDir[2] * dy)) / pDir[1];
    pDst[0] = pA[0];
    pDst[2] = pA[1];
    pDst[1] = pB[1] + t;
}

extern "C" void fn_802A5248(RPGolClub7E88* pObj, const f32* pPos, f32 value);

/**
 * @brief Initializes the collision state from a position
 *
 * @param pObj Object
 * @param pPos Position
 * @param value Value
 */
extern "C" void fn_802A5324(RPGolClub7E88* pObj, const f32* pPos, f32 value) DECOMP_DONT_INLINE;
extern "C" void fn_802A5324(RPGolClub7E88* pObj, const f32* pPos, f32 value) {
    pObj->mUnk284 = 1;
    pObj->mp27C = pObj->mUnk7C;
    pObj->mUnk294[0] = pPos[0];
    pObj->mUnk294[1] = pPos[1];
    pObj->mUnk29C = value;
    fn_802A5248(pObj, pPos, value);
    *pObj->mp27C = 0;
    pObj->mUnk4C[0] = pPos[0];
    pObj->mUnk4C[1] = pPos[1];
    pObj->mUnk54 = value;
    pObj->mp58 = pObj->mp280;
}

/**
 * @brief Finds the entry with the largest value
 *
 * @param pObj Object
 * @param pPos Position
 * @param pOutPos Best position
 * @param pOut2 Best entry position
 * @param pOutIndex Best index
 * @param pOutMask Mask of visited indices
 * @return Whether a better entry was found
 */
extern "C" s32 fn_802A3DE4(RPGolClub7E88* pObj, const f32* pPos, f32* pOutPos, f32* pOutPos2,
                           u16* pOutIndex, s32* pOutMask) {
    fn_802A5324(pObj, pPos, 0.01f);
    f32 best = pObj->mUnk1C;
    s32 found = 0;
    if (pOutMask != 0) {
        *pOutMask = 0;
    }
    while (fn_802A431C(pObj)) {
        f32 vec[3];
        fn_802A402C((u8*)vec, pObj);
        s32 updated;
        if (vec[1] > best) {
            best = vec[1];
            updated = 1;
        } else {
            updated = 0;
        }
        if (updated != 0) {
            found = 1;
            if (pOutPos != 0) {
                f32 vec2[3];
                fn_802A402C((u8*)vec2, pObj);
                pOutPos[0] = vec2[0];
                pOutPos[1] = vec2[1];
                pOutPos[2] = vec2[2];
            }
            if (pOutPos2 != 0) {
                u16 index = *pObj->mp58;
                RPGolKColEntry* pEntry = &pObj->mpEntries[index];
                const f32* pSrc = (const f32*)(pObj->mp8 + pEntry->m6 * 0xC);
                pOutPos2[0] = pSrc[0];
                pOutPos2[1] = pSrc[1];
                pOutPos2[2] = pSrc[2];
            }
            if (pOutIndex != 0) {
                u16 index = *pObj->mp58;
                RPGolKColEntry* pEntry = &pObj->mpEntries[index];
                *pOutIndex = pEntry->mE;
            }
        }
        if (pOutMask != 0) {
            u16 index = *pObj->mp58;
            RPGolKColEntry* pEntry = &pObj->mpEntries[index];
            *pOutMask |= 1 << pEntry->mE;
        }
    }
    return found;
}

/**
 * @brief Advances a pointer and tests the next halfword
 *
 * @param pObj Object
 */
extern "C" bool fn_802A431C(RPGolClub7E88* pObj) {
    return *++pObj->mp58 != 0;
}

/**
 * @brief Fills the collision buffer from an entry list
 *
 * @param pObj Object
 * @param pEntry First entry
 */
extern "C" void fn_802A5810(RPGolClub7E88* pObj, u16* pEntry) DECOMP_DONT_INLINE;
extern "C" void fn_802A5810(RPGolClub7E88* pObj, u16* pEntry) {
    pObj->mp58 = pEntry;
    while (fn_802A5E74(pObj, pObj->mUnk288, 1, pObj->mUnk2A0, 0, 0, 0, 0, pObj->GetRadius()) != 0) {
        u16* pDst = pObj->mp27C;
        *pDst = *pObj->mp58;
        pDst++;
        pObj->mp27C = pDst;
        if (pDst >= &pObj->mUnk7C[0x100]) {
            pObj->mp27C--;
            return;
        }
    }
}

typedef void (RPGolClub7E88::*RPGolKColFunc)(u8*);

extern "C" void fn_802A696C(RPGolClub7E88* pObj, u8* pNode, u32 offset, RPGolKColFunc pFunc,
                            u32 a0, u32 a1, u32 a2, u32 b0, u32 b1, u32 b2);

/**
 * @brief Visits every grid cell overlapping a sphere and interpolates its entry
 *
 * @param pObj Object
 * @param pPos Position
 * @param pVec Entry data
 * @param radius Radius
 */
extern "C" void fn_802A6D3C(RPGolClub7E88* pObj, const f32* pPos, const u32* pVec, f32 radius) {
    s32 x0 = (s32)(pPos[0] - radius - pObj->mUnk18);
    s32 y0 = (s32)(pPos[1] - radius - pObj->mUnk1C);
    s32 z0 = (s32)(pPos[2] - radius - pObj->mUnk20);
    if (x0 < 0) {
        x0 = 0;
    }
    if (y0 < 0) {
        y0 = 0;
    }
    if (z0 < 0) {
        z0 = 0;
    }

    s32 x1 = (s32)(pPos[0] + radius - pObj->mUnk18);
    s32 y1 = (s32)(pPos[1] + radius - pObj->mUnk1C);
    s32 z1 = (s32)(pPos[2] + radius - pObj->mUnk20);
    if (x1 > (s32)~pObj->mUnk24) {
        x1 = (s32)~pObj->mUnk24;
    }
    if (y1 > (s32)~pObj->mUnk28) {
        y1 = (s32)~pObj->mUnk28;
    }
    if (z1 > (s32)~pObj->mUnk2C) {
        z1 = (s32)~pObj->mUnk2C;
    }

    if (x0 >= x1 || y0 >= y1 || z0 >= z1) {
        return;
    }
    {
        u8* pNode = pObj->mp10;
        u32 xStart = (u32)x0 >> pObj->mUnk30;
        u32 xEnd = (u32)x1 >> pObj->mUnk30;
        u32 yStart = (u32)y0 >> pObj->mUnk30;
        u32 yEnd = (u32)y1 >> pObj->mUnk30;
        u32 zStart = (u32)z0 >> pObj->mUnk30;
        u32 zEnd = (u32)z1 >> pObj->mUnk30;
        u32 back = 31 - pObj->mUnk30;
        x0 <<= back;
        y0 <<= back;
        z0 <<= back;
        x1 <<= back;
        y1 <<= back;
        z1 <<= back;

        for (u32 x = xStart; x <= xEnd; x++) {
            for (u32 y = yStart; y <= yEnd; y++) {
                for (u32 z = zStart; z <= zEnd; z++) {
                    u32 offset = ((z << pObj->mUnk38) | (y << pObj->mUnk34) | x) << 2;
                    fn_802A696C(pObj, pNode, offset, *(RPGolKColFunc*)pVec,
                                x == xStart ? x0 : 0, y == yStart ? y0 : 0,
                                z == zStart ? z0 : 0, x == xEnd ? x1 : -1,
                                y == yEnd ? y1 : -1, z == zEnd ? z1 : -1);
                }
            }
        }
    }
}

extern "C" u32 lbl_803C7DE0[4];
extern "C" void fn_802A6D3C(RPGolClub7E88* pObj, const f32* pPos, const u32* pVec, f32 radius);

/**
 * @brief Sets up the collision state and fills the buffer
 *
 * @param pObj Object
 * @param pPos Position
 * @param arg2 Entry data
 * @param value Value
 */
extern "C" void fn_802A58F4(RPGolClub7E88* pObj, const f32* pPos, s32 arg2, s32, f32 value) {
    pObj->mUnk284 = 0;
    pObj->mp27C = pObj->mUnk7C;
    pObj->mUnk288[0] = pPos[0];
    pObj->mUnk288[1] = pPos[1];
    pObj->mUnk288[2] = pPos[2];
    pObj->mUnk29C = value;
    pObj->mUnk2A0 = arg2;
    if (value > pObj->mUnk3C) {
        u32 vec[3];
        const u32* pSrc = lbl_803C7DE0;
        vec[0] = *pSrc++;
        vec[1] = *pSrc++;
        vec[2] = *pSrc++;
        fn_802A6D3C(pObj, pPos, vec, value);
    } else {
        fn_802A5810(pObj, fn_802A6FD4(pObj, pPos));
    }
    *pObj->mp27C = 0;
}

extern "C" void fn_802A4760(RPGolClub7E88* pObj, u8* pNode, s32 offset, s32 depth, u32 dx, u32 dy);

/**
 * @brief Visits every grid cell overlapping a position
 *
 * @param pObj Object
 * @param pPos Position
 * @param value Value
 */
extern "C" void fn_802A5248(RPGolClub7E88* pObj, const f32* pPos, f32) {
    s32 dx = (s32)(pPos[0] - pObj->mUnk18);
    if (!(dx & pObj->mUnk24)) {
        s32 dy = (s32)(pPos[1] - pObj->mUnk20);
        if (!(dy & pObj->mUnk2C)) {
            u32 mask = pObj->mUnk28;
            u8* base = pObj->mp10;
            u32 shift = pObj->mUnk30;
            u32 x = (u32)dx >> shift;
            u32 y = (u32)dy >> shift;
            u32 count = ~mask >> shift;
            for (u32 i = 0; i <= count; i++) {
                s32 offset = x | (y << pObj->mUnk38);
                offset = offset | (i << pObj->mUnk34);
                ((void (*)(RPGolClub7E88*, u8*, s32, s32, u32, u32))fn_802A4760)(pObj, base, (s32)(offset * 4), shift, dx, dy);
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
extern "C" s32 fn_802A5720(RPGolClub7E88* pObj, f32* pOut, f32* pVec, u16* pIndex) {
    f32 best = 0.0f;
    f32 value;
    f32 vec[3];
    u16 index;
    f32 bestVec[3];
    u16 bestIndex;

    while (((s32(*)(RPGolClub7E88*, void*, void*, void*, s32))fn_802A58A8)(pObj, &value, vec, &index, 0) != 0) {
        if (value > best) {
            best = value;
            bestVec[0] = vec[0];
            bestIndex = index;
            bestVec[1] = vec[1];
            bestVec[2] = vec[2];
        }
    }
    if (best > 0.0f) {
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

extern "C" void fn_80295EA8(const f32* pA, const f32* pB, f32 scale, f32 angle, f32* pOut);

/**
 * @brief Searches along an arc for a point on the collision surface
 *
 * @param pObj Object
 * @param pA First vector
 * @param pB Second vector
 * @param arg6 Value passed to the setup function
 * @param pOutPos Output position
 * @param pOutVec Output vector
 * @param pOutIndex Output index
 * @param pOutAngle Output angle
 * @param value0 First value
 * @param value1 Start angle
 * @param value2 End angle
 * @param value3 Last value
 * @return Whether a point was found
 */
extern "C" s32 fn_802A53BC(RPGolClub7E88* pObj, const f32* pA, const f32* pB, s32 arg6,
                           f32* pOutPos, f32* pOutVec, u16* pOutIndex, f32* pOutAngle,
                           f32 value0, f32 angle, f32 endAngle, f32 value3) {
    s32 found = 0;
    f32 maxValue = 0.01f;
    f32 stepMax = 0.5235988f;
    f32 zero;
    maxValue = value0 < maxValue ? maxValue : value0;
    value0 = maxValue;
    f32 limit = maxValue + value3;
    limit = 2.0f > limit ? limit : 2.0f;
    f32 step = 2.0f * (limit - value3) / maxValue;
    if (step > stepMax) {
        step = stepMax;
    }
    s32 iter = 0;
    fn_802A58F4(pObj, pA, arg6, 1, 0.01f + (maxValue + limit));
    zero = 0.0f;
    f32 vec[3];
    f32 vec2[3];
    f32 value;
    u16 index;
    while (angle >= endAngle) {
        fn_80295EA8(pA, pB, value0, angle, vec);
        iter++;
        pObj->mUnk40[0] = vec[0];
        pObj->mUnk40[1] = vec[1];
        pObj->mUnk40[2] = vec[2];
        pObj->mUnk54 = limit;
        pObj->mp58 = pObj->mp280;
        if (iter > 0x40) {
            break;
        }
        if (fn_802A5720(pObj, &value, vec2, &index) != 0 && zero != vec2[1]) {
            f32 s = value / maxValue;
            step = s > step ? step : s;
            angle += step;
            break;
        }
        angle -= step;
    }
    if (angle >= endAngle) {
        f32 step2 = stepMax;
        f32 s = value3 / maxValue;
        step2 = s > step2 ? step2 : s;
        zero = 0.0f;
        while (angle >= endAngle) {
            fn_80295EA8(pA, pB, value0, angle, vec);
            iter++;
            pObj->mUnk40[0] = vec[0];
            pObj->mUnk40[1] = vec[1];
            pObj->mUnk40[2] = vec[2];
            pObj->mUnk54 = value3;
            pObj->mp58 = pObj->mp280;
            if (iter > 0x40) {
                break;
            }
            if (fn_802A5720(pObj, &value, vec2, &index) != 0 && zero != vec2[1]) {
                f32 s2 = value / maxValue;
                step2 = s2 > step2 ? step2 : s2;
                angle += step2;
                found = 1;
                break;
            }
            angle -= step2;
        }
    }
    if (found != 0) {
        if (pOutPos != 0) {
            fn_80295EA8(pA, pB, value0, angle, pOutPos);
        }
        if (pOutVec != 0) {
            pOutVec[0] = vec2[0];
            pOutVec[1] = vec2[1];
            pOutVec[2] = vec2[2];
        }
        if (pOutIndex != 0) {
            *pOutIndex = index;
        }
        if (pOutAngle != 0) {
            *pOutAngle = angle;
        }
        return 1;
    }
    if (pOutPos != 0) {
        fn_80295EA8(pA, pB, value0, endAngle, pOutPos);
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
extern "C" u16* fn_802A6FD4(RPGolClub7E88* pObj, const f32* pPos) {
    s32 dx = (s32)(pPos[0] - pObj->mUnk18);
    if (dx & pObj->mUnk24) {
        return 0;
    }
    s32 dy = (s32)(pPos[1] - pObj->mUnk1C);
    if (dy & pObj->mUnk28) {
        return 0;
    }
    s32 dz = (s32)(pPos[2] - pObj->mUnk20);
    if (dz & pObj->mUnk2C) {
        return 0;
    }
    u32 shift = pObj->mUnk30;
    u8* node = pObj->mp10;
    u32 offset = (((u32)dz >> shift) << pObj->mUnk38 | ((u32)dy >> shift) << pObj->mUnk34 |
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
    return (u16*)(node + (value & 0x7FFFFFFF));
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
extern "C" nw4r::math::VEC3 fn_802A424C(const nw4r::math::VEC3* pA,
                            const nw4r::math::VEC3* pB, const nw4r::math::VEC3* pC,
                            const nw4r::math::VEC3* pD, f32 scale) DECOMP_DONT_INLINE;
extern "C" nw4r::math::VEC3 fn_802A424C(const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB, const nw4r::math::VEC3* pC,
                           const nw4r::math::VEC3* pD, f32 scale) {
    nw4r::math::VEC3 cross;

    nw4r::math::VEC3Cross(&cross, pB, pD);
    nw4r::math::VEC3Scale(&cross, &cross, scale / nw4r::math::VEC3Dot(&cross, pC));
    nw4r::math::VEC3Add(&cross, &cross, pA);
    nw4r::math::VEC3 result = cross;
    return result;
}

/**
 * @brief Intersects a segment against two planes of an entry
 *
 * @param pObj Object
 */
extern "C" void fn_802A4194(RPGolClub7E88* pObj) {
    u16 index = *pObj->mp58;
    RPGolKColEntry* pEntry = &pObj->mpEntries[index];
    u8* pBase8 = pObj->mp8;
    u8* pBase4 = pObj->mp4;
    u8* p6;
    u8* pA;
    p6 = pBase8 + pEntry->m6 * 0xC;
    u8* pC;
    u8* p4;
    pA = pBase8 + pEntry->mA * 0xC;
    u8* p8;

    pC = pBase8 + pEntry->mC * 0xC;
    p4 = pBase4 + pEntry->m4 * 0xC;
    p8 = pBase8 + pEntry->m8 * 0xC;

    nw4r::math::VEC3 v0 = fn_802A424C((const nw4r::math::VEC3*)p4, (const nw4r::math::VEC3*)p6,
                (const nw4r::math::VEC3*)pC, (const nw4r::math::VEC3*)p8, pEntry->m0);
    nw4r::math::VEC3 v1 = fn_802A424C((const nw4r::math::VEC3*)p4, (const nw4r::math::VEC3*)p6,
                (const nw4r::math::VEC3*)pC, (const nw4r::math::VEC3*)pA, pEntry->m0);
}

extern "C" f32 fn_802A38E0(nw4r::math::VEC2* pVec);

//! Sets both components of a 2D vector
static inline void SetVec2(nw4r::math::VEC2* pVec, f32 x, f32 y) {
    pVec->x = x;
    pVec->y = y;
}

//! Gets the ground-plane difference of two positions
static inline void SubXZ(nw4r::math::VEC2* pOut, const nw4r::math::VEC3* pA,
                         const nw4r::math::VEC3* pB) {
    SetVec2(pOut, pA->x - pB->x, pA->z - pB->z);
}

//! Turns a 2D vector by 90 degrees to the left
static inline void RotateLeft(nw4r::math::VEC2* pVec) {
    f32 x = pVec->x;
    f32 y = pVec->y;
    pVec->x = -y;
    pVec->y = x;
}

//! Turns a 2D vector by 90 degrees to the right
static inline void RotateRight(nw4r::math::VEC2* pVec) {
    f32 x = pVec->x;
    f32 y = pVec->y;
    pVec->x = y;
    pVec->y = -x;
}

/**
 * @brief Builds one collision plane from an entry
 *
 * @param pObj Object
 * @param pEntry Collision entry
 * @param pPlane Plane to fill
 */
extern "C" f32 fn_802A38E0(nw4r::math::VEC2* pVec);

extern "C" void fn_802A70D0(RPGolClub7E88* pObj, RPGolKColEntry* pEntry, RPGolKColPlane* pPlane) {
    nw4r::math::VEC3* p6 = (nw4r::math::VEC3*)(pObj->mp8 + pEntry->m6 * 0xC);
    nw4r::math::VEC3* p8 = (nw4r::math::VEC3*)(pObj->mp8 + pEntry->m8 * 0xC);
    nw4r::math::VEC3* pA = (nw4r::math::VEC3*)(pObj->mp8 + pEntry->mA * 0xC);
    nw4r::math::VEC3* pC = (nw4r::math::VEC3*)(pObj->mp8 + pEntry->mC * 0xC);
    nw4r::math::VEC3* p4 = (nw4r::math::VEC3*)(pObj->mp4 + pEntry->m4 * 0xC);
    nw4r::math::VEC3 v0 = fn_802A424C(p4, p6, pC, p8, pEntry->m0);
    nw4r::math::VEC3 v1 = fn_802A424C(p4, p6, pC, pA, pEntry->m0);

    v1.y = v0.y = p4->y;

    SubXZ(&pPlane->m4, &v0, p4);
    SubXZ(&pPlane->mC, &v1, p4);
    SubXZ(&pPlane->m14, &v1, &v0);
    RotateRight(&pPlane->m4);
    RotateLeft(&pPlane->mC);
    RotateRight(&pPlane->m14);

    fn_802A38E0(&pPlane->m4);
    fn_802A38E0(&pPlane->mC);
    fn_802A38E0(&pPlane->m14);

    pPlane->m0 = pPlane->m14.x * (v0.x - p4->x) + pPlane->m14.y * (v0.z - p4->z);
}

struct RPGolKColPlanes {
    f32 a; // at 0x0
    f32 b; // at 0x4
    f32 c; // at 0x8
    f32 d; // at 0xC
    f32 e; // at 0x10
    f32 f; // at 0x14
};

extern "C" void fn_802A3998(nw4r::math::VEC2* pOut, const f32* pA, const f32* pB);

//! Squared distance from the circle centre to the point where two edges of a
//! triangle meet: dist0 and dist1 are the centre's distances past the edges
//! with normals n0 and n1, and dot is the product of the two normals
static inline f32 EdgeDistSq(const RPGolKColVec2& n0, const RPGolKColVec2& n1, f32 d0,
                             f32 d1, f32 dot) {
    f32 t = (dot * d1 - d0) / (dot * dot - 1.0f);
    RPGolKColVec2 c;
    RPGolKColVec2 a;
    RPGolKColVec2 b;
    fn_802A4744(&a, &n0, t);
    fn_802A4744(&b, &n1, d1 - t * dot);
    fn_802A4720(&c, &a, &b);
    return c.x * c.x + c.y * c.y;
}

/**
 * @brief Tests a list of entries against a circle and collects the hits
 *
 * @param pObj Object
 * @param pList Entry list
 */
extern "C" void fn_802A433C(RPGolClub7E88* pObj, u16* pList) {
    f32 radiusSq;
    f32 d0;
    f32 radius;
    f32 d1;
    f32 d2;
    radius = pObj->mUnk29C;
    radiusSq = radius * radius;
    const f32* pCenter = pObj->mUnk294;
    while (*++pList != 0) {
        u16 index = *pList;
        RPGolKColEntry* pEntry = &pObj->mpEntries[index];
        RPGolKColPlane* pPlane = (RPGolKColPlane*)pObj->mp60 + index;
        RPGolKColVec2 n0;
        RPGolKColVec2 n1;
        RPGolKColVec2 n2;
        n0.x = pPlane->m4.x;
        n0.y = pPlane->m4.y;
        n1.x = pPlane->mC.x;
        n1.y = pPlane->mC.y;
        n2.x = pPlane->m14.x;
        n2.y = pPlane->m14.y;
        const f32* pA = (const f32*)(pObj->mp4 + pEntry->m4 * 0xC);
        nw4r::math::VEC2 out;
        fn_802A3998(&out, pA, pCenter);
        d0 = out.x * n0.x + out.y * n0.y;
        if (d0 >= radius) {
            continue;
        }
        d1 = out.x * n1.x + out.y * n1.y;
        if (d1 >= radius) {
            continue;
        }
        f32 proj = out.x * n2.x + out.y * n2.y;
        d2 = proj - pPlane->m0;
        if (d2 >= radius) {
            continue;
        }
        f32 dot;
        if (d0 > d1) {
            if (d0 > d2) {
                goto MaxD0;
            } else {
                goto MaxD2;
            }
        } else {
            if (d1 > d2) {
                goto MaxD1;
            } else {
                goto MaxD2;
            }
        }

    MaxD0:
        if (d0 <= 0.0f) {
            goto Add;
        }
        if (d1 > d2) {
            dot = n0.x * n1.x + n0.y * n1.y;
            if (dot * d0 > d1) {
                goto Add;
            } else {
                goto Vertex;
            }
        }
        dot = n0.x * n2.x + n0.y * n2.y;
        if (dot * d0 > d2) {
            goto Add;
        } else {
            goto Edge20;
        }

    MaxD1:
        if (d1 <= 0.0f) {
            goto Add;
        }
        if (d2 > d0) {
            dot = n1.x * n2.x + n1.y * n2.y;
            if (dot * d1 > d2) {
                goto Add;
            } else {
                goto Edge12;
            }
        }
        dot = n1.x * n0.x + n1.y * n0.y;
        if (dot * d1 > d0) {
            goto Add;
        } else {
            goto Vertex;
        }

    MaxD2:
        if (d2 <= 0.0f) {
            goto Add;
        }
        if (d0 > d1) {
            dot = n2.x * n0.x + n2.y * n0.y;
            if (dot * d2 > d0) {
                goto Add;
            } else {
                goto Edge20;
            }
        }
        dot = n2.x * n1.x + n2.y * n1.y;
        if (dot * d2 > d1) {
            goto Add;
        } else {
            goto Edge12;
        }

    Vertex:
        if (radiusSq <= out.x * out.x + out.y * out.y) {
            continue;
        } else {
            goto Add;
        }

    Edge12:
        if (radiusSq <= EdgeDistSq(n1, n2, d1, d2, dot)) {
            continue;
        } else {
            goto Add;
        }

    Edge20:
        if (radiusSq <= EdgeDistSq(n2, n0, d2, d0, dot)) {
            continue;
        }

    Add:
        u16* p = pObj->mp27C;
        while (--p >= pObj->mUnk7C) {
            if (*pList == *p) {
                break;
            }
        }
        if (p < pObj->mUnk7C) {
            *pObj->mp27C++ = *pList;
            if (pObj->mp27C >= &pObj->mUnk7C[0x100]) {
                pObj->mp27C--;
                return;
            }
        }
    }
}

// TODO(fork): 99.72% registers: retail unrolls the recursion five levels via inline and every
// instruction matches but a few operand orders and one register. Reusing `value` for the child
// index is what gives retail's assignment. The cast function pointer at the fn_802A5248 call site
// keeps that caller from inlining the body.
extern "C" DECOMP_INLINE void fn_802A4760(RPGolClub7E88* pObj, u8* pNode, s32 offset, s32 depth, u32 dx, u32 dy) {
    u32 value = *(u32*)(pNode + offset);
    if ((value & 0x80000000) != 0) {
        fn_802A433C(pObj, (u16*)(pNode + (value & 0x7FFFFFFF)));
        return;
    }
    pNode += value;
    depth--;
    value = ((((dy >> depth) & 1) << 2) | ((dx >> depth) & 1)) * 4;
    fn_802A4760(pObj, pNode, value, depth, dx, dy);
    fn_802A4760(pObj, pNode, value + 8, depth, dx, dy);
}

/**
 * @brief Tests a segment against three plane entries
 *
 * @param pObj Object
 * @param value Value
 */
// TODO(fork): 88.72% registers: the setup keeps pObj in r6 and reads mp60
// before the entry table; retail keeps pObj in r9 and reads the table first.
extern "C" s32 fn_802A4068(RPGolClub7E88* pObj, f32 value) {
    u16 index = *pObj->mp58;
    RPGolKColEntry* pEntry = &pObj->mpEntries[index];
    u8* pData = pObj->mp60 + index * 0x1C;
    u8* pA = pObj->mp4 + pEntry->m4 * 0xC;
    RPGolKColPlanes planes;

    planes.e = *(f32*)(pData + 0x04);
    planes.f = *(f32*)(pData + 0x08);
    planes.c = *(f32*)(pData + 0x0C);
    planes.d = *(f32*)(pData + 0x10);
    planes.a = *(f32*)(pData + 0x14);
    planes.b = *(f32*)(pData + 0x18);

    nw4r::math::VEC2 out;
    fn_802A3998(&out, (const f32*)pA, pObj->mUnk4C);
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

/**
 * @brief Walks an octree of offsets and calls the callback on each leaf
 *
 * @param pObj Object
 * @param pNode Node base
 * @param offset Offset of the entry in the node
 * @param pFunc Callback
 */
extern "C" void fn_802A6574(RPGolClub7E88* pObj, u8* pNode, s32 offset,
                            void (RPGolClub7E88::*pFunc)(u8*)) {
    u32 entry = *(u32*)(pNode + offset);
    if ((entry & 0x80000000) != 0) {
        (pObj->*pFunc)(pNode + (entry & 0x7FFFFFFF));
        return;
    }
    pNode += entry;
    for (u32 i = 0; i < 0x20; i += 4) {
        fn_802A6574(pObj, pNode, i, pFunc);
    }
}

// TODO(fork): 98.40% registers: retail keeps the two stack arguments in volatile registers, ours in
// callee-saved ones, which shifts the whole callee-saved band. Doubling the bounds in place and the
// reverse declaration order of the halves come closest.
/**
 * @brief Walks an octree node over a range and calls the callback on each leaf
 *
 * @param pObj Object
 * @param pNode Node base
 * @param offset Offset of the entry in the node
 * @param pFunc Callback
 * @param a0 Lower bound of the first axis
 * @param a1 Lower bound of the second axis
 * @param a2 Lower bound of the third axis
 * @param b0 Upper bound of the first axis
 * @param b1 Upper bound of the second axis
 * @param b2 Upper bound of the third axis
 */
extern "C" void fn_802A696C(RPGolClub7E88* pObj, u8* pNode, u32 offset,
                            void (RPGolClub7E88::*pFunc)(u8*),
                            u32 a0, u32 a1, u32 a2,
                            u32 b0, u32 b1, u32 b2) {
    if ((a0 | a1 | a2) == 0 && (b0 & b1 & b2) == 0xFFFFFFFFu) {
        fn_802A6574(pObj, pNode, offset, pFunc);
        return;
    }
    if (a0 == 0xFFFFFFFFu || a1 == 0xFFFFFFFFu || a2 == 0xFFFFFFFFu || b0 == 0 ||
        b1 == 0 || b2 == 0) {
        return;
    }

    u32 entry = *(u32*)(pNode + offset);
    if ((entry & 0x80000000) != 0) {
        (pObj->*pFunc)(pNode + (entry & 0x7FFFFFFF));
        return;
    }
    u8* pChild = pNode + entry;

    a0 <<= 1;
    a1 <<= 1;
    a2 <<= 1;
    b0 <<= 1;
    b1 <<= 1;
    b2 <<= 1;
    u32 p0, q0;
    u32 p1, q1;
    u32 p2, q2;
    u32 p3, q3;
    u32 p4, q4;
    u32 p5, q5;
    p0 = (a0 & 0x80000000) != 0 ? 0xFFFFFFFFu : a0;
    q0 = (a0 & 0x80000000) != 0 ? a0 : 0;
    p1 = (a1 & 0x80000000) != 0 ? 0xFFFFFFFFu : a1;
    q1 = (a1 & 0x80000000) != 0 ? a1 : 0;
    p2 = (a2 & 0x80000000) != 0 ? 0xFFFFFFFFu : a2;
    q2 = (a2 & 0x80000000) != 0 ? a2 : 0;
    q3 = b0 & -(b0 >> 31);
    p3 = (b0 & 0x80000000) != 0 ? 0xFFFFFFFFu : b0;
    q4 = b1 & -(b1 >> 31);
    p4 = (b1 & 0x80000000) != 0 ? 0xFFFFFFFFu : b1;
    q5 = b2 & -(b2 >> 31);
    p5 = (b2 & 0x80000000) != 0 ? 0xFFFFFFFFu : b2;

    fn_802A696C(pObj, pChild, 0x00, pFunc, p0, p1, p2, p3, p4, p5);
    fn_802A696C(pObj, pChild, 0x04, pFunc, q0, p1, p2, q3, p4, p5);
    fn_802A696C(pObj, pChild, 0x08, pFunc, p0, q1, p2, p3, q4, p5);
    fn_802A696C(pObj, pChild, 0x0C, pFunc, q0, q1, p2, q3, q4, p5);
    fn_802A696C(pObj, pChild, 0x10, pFunc, p0, p1, q2, p3, p4, q5);
    fn_802A696C(pObj, pChild, 0x14, pFunc, q0, p1, q2, q3, p4, q5);
    fn_802A696C(pObj, pChild, 0x18, pFunc, p0, q1, q2, p3, q4, q5);
    fn_802A696C(pObj, pChild, 0x1C, pFunc, q0, q1, q2, q3, q4, q5);
}

extern "C" f32 fn_8029605C(const nw4r::math::VEC3* pIn, nw4r::math::VEC3* pOut);
extern "C" void fn_802A39E0(nw4r::math::VEC2* pOut, const Vec* pIn);
extern "C" void fn_8029859C(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pIn,
                           f32 scale);
extern "C" f32 fn_802A3CF4(f32 base, f32 value);
extern "C" f32 fn_8029683C(f32 value, f32 min, f32 max);

/**
 * @brief Tests a point against the planes of an entry and computes the hit
 *
 * @param pObj Object
 * @param pPos Position
 * @param pOutDist Distance of the hit
 * @param pOutVec Direction, then the hit vector
 * @param pOutIndex Index of the hit kind
 * @param radius Radius
 * @return Whether the point hits the entry
 */
extern "C" s32 fn_802A5A08(RPGolClub7E88* pObj, const f32* pPos, f32* pOutDist,
                          f32* pOutVec, u16* pOutIndex, f32 radius) {
    f32 t;
    f32 d2;
    nw4r::math::VEC3 dir(pPos[0] - pObj->mUnk68[0], 0.0f,
                         pPos[2] - pObj->mUnk68[2]);

    f32 len = fn_8029605C(&dir, &dir);
    if (len != 0.0f) {
        nw4r::math::VEC3 center;
        nw4r::math::VEC3 delta;
        nw4r::math::VEC3 hit;
        f32 dst[3];
        nw4r::math::VEC2 center2D;

        f32 scale = pObj->mUnk74;
        center.x = pObj->mUnk68[0];
        center.y = pObj->mUnk68[1];
        center.z = pObj->mUnk68[2];
        center.x += dir.x * scale;
        center.y += dir.y * scale;
        center.z += dir.z * scale;
        fn_802A39E0(&center2D, (const Vec*)&center);

        fn_802A3FBC(dst, pObj, (const f32*)&center2D, pObj->mUnk68, pOutVec);

        center.x = dst[0];
        center.y = dst[1];
        center.z = dst[2];
        dir.x = -dir.x;
        dir.y = -dir.y;
        dir.z = -dir.z;
        delta.x = pPos[0];
        delta.y = pPos[1];
        delta.z = pPos[2];
        delta -= center;

        f32 d1 = nw4r::math::VEC3Dot(&delta, (const nw4r::math::VEC3*)pOutVec);
        if (d1 >= radius) {
            return 0;
        }

        d2 = nw4r::math::VEC3Dot(&delta, &dir);
        if (d2 >= radius) {
            goto Outside;
        }
        if (d1 > d2) {
            if (d1 <= 0.0f) {
                goto Blend;
            }
            t = nw4r::math::VEC3Dot((const nw4r::math::VEC3*)pOutVec, &dir);
            t *= d1;
            if (t > d2) {
                goto Blend;
            } else {
                goto Sphere;
            }
        }
        if (d2 <= 0.0f) {
            goto Blend;
        }
        t = nw4r::math::VEC3Dot(&dir, (const nw4r::math::VEC3*)pOutVec);
            t *= d2;
        if (t > d1) {
            goto Plane;
        }
    Sphere:
        BOOL outside = nw4r::math::VEC3LenSq(&delta) > radius * radius;
        if (outside) {
            return 0;
        }
        *pOutIndex = 10;
        len = fn_8029605C(&delta, (nw4r::math::VEC3*)pOutVec);
        *pOutDist = radius - len;
        if (*pOutDist == radius) {
            pOutVec[0] = 0.0f;
            pOutVec[1] = 1.0f;
            pOutVec[2] = 0.0f;
        }
        return 1;
    Plane: {
        f32 dist = radius + (pObj->mUnk68[1] - pPos[1] - pObj->mUnk78);
        if (dist >= 0.0f) {
            fn_8029859C(&hit, &dir, radius - d2);
            hit.y += dist;
            *pOutIndex = 11;
            len = fn_8029605C(&hit, (nw4r::math::VEC3*)pOutVec);
            *pOutDist = len;
            if (*pOutDist == 0.0f) {
                pOutVec[0] = 0.0f;
                pOutVec[1] = 1.0f;
                pOutVec[2] = 0.0f;
            }
        } else {
            pOutVec[0] = dir.x;
            pOutVec[1] = dir.y;
            pOutVec[2] = dir.z;
            *pOutIndex = 10;
            *pOutDist = radius - d2;
        }
        return 1;
    }
    }

Outside: {
        f32 dist = radius + (pObj->mUnk68[1] - pPos[1] - pObj->mUnk78);
        if (dist >= 0.0f) {
            pOutVec[0] = 0.0f;
            pOutVec[1] = 1.0f;
            pOutVec[2] = 0.0f;
            *pOutIndex = 11;
            *pOutDist = dist;
            return 1;
        }
        return 0;
    }

Blend:
    t = Curve(d2, -radius, 0.0f, 0.0f, 0.5f, 0.01f);
    t = fn_8029683C(t, 0.0f, 0.5f);
    if (t > 0.1f) {
        *pOutIndex = 10;
    }
    pOutVec[0] += dir.x * t;
    pOutVec[1] += dir.y * t;
    pOutVec[2] += dir.z * t;
    fn_8029605C((nw4r::math::VEC3*)pOutVec, (nw4r::math::VEC3*)pOutVec);
    return 1;
}

extern "C" void fn_80296E30(nw4r::math::VEC3* pOut, const f32* pPos, const f32* pVec);

//! The same for two faces of a prism
static inline f32 EdgeDistSq(const nw4r::math::VEC3* n0,
                             const nw4r::math::VEC3* n1, f32 d0, f32 d1,
                             f32 dot) {
    f32 t = (dot * d1 - d0) / (dot * dot - 1.0f);
    nw4r::math::VEC3 c;
    nw4r::math::VEC3 a;
    nw4r::math::VEC3 b;
    fn_8029859C(&a, n0, t);
    fn_8029859C(&b, n1, d1 - t * dot);
    fn_802A6504(&c, &a, &b);
    return nw4r::math::VEC3LenSq(&c);
}

/**
 * @brief Tests a moving sphere against the entries of the current list
 *
 * @param pObj Object
 * @param pPos Position
 * @param arg2 Whether the outputs are written and the list is deduplicated
 * @param arg3 Mask of the entry indices to test
 * @param pOutDist Distance of the hit
 * @param pOutVec Hit vector
 * @param pOutIndex Index of the hit kind
 * @param arg7 Whether to refine the hit with fn_802A5A08
 * @param radius Radius
 * @return Whether an entry was hit
 */
extern "C" s32 fn_802A5E74(RPGolClub7E88* pObj, f32* pPos, s32 arg2, u32 arg3,
                          f32* pOutDist, f32* pOutVec, u16* pOutIndex, s32 arg7,
                          f32 radius) {
    BOOL bOut = arg2 == 0;
    BOOL inList = FALSE;
    if (arg2 != 0 && pObj->mp27C != pObj->mUnk7C) {
        inList = TRUE;
    }
    u8* pBase8 = pObj->mp8;
    if (pObj->mp58 == NULL) {
        return 0;
    }

    f32 dot;
    f32 disc;
    f32 lenSq;
    f32 t;
    u16 index;

    while (*++pObj->mp58 != 0) {
        if (inList) {
            u16* p = pObj->mp27C;
            while (--p >= pObj->mUnk7C) {
                if (*pObj->mp58 == *p) {
                    break;
                }
            }
            if (p >= pObj->mUnk7C) {
                continue;
            }
        }

        RPGolKColEntry* pEntry = &pObj->mpEntries[*pObj->mp58];
        nw4r::math::VEC3 out;
        fn_80296E30(&out, pPos, (const f32*)(pObj->mp4 + pEntry->m4 * 0xC));

        const nw4r::math::VEC3* pV8 =
            (const nw4r::math::VEC3*)(pBase8 + pEntry->m8 * 0xC);
        f32 d8 = nw4r::math::VEC3Dot(&out, pV8);
        if (d8 >= radius) {
            continue;
        }
        const nw4r::math::VEC3* pVA =
            (const nw4r::math::VEC3*)(pBase8 + pEntry->mA * 0xC);
        f32 dA = nw4r::math::VEC3Dot(&out, pVA);
        if (dA >= radius) {
            continue;
        }
        const nw4r::math::VEC3* pC =
            (const nw4r::math::VEC3*)(pBase8 + pEntry->mC * 0xC);
        f32 dC = nw4r::math::VEC3Dot(&out, pC) - pEntry->m0;
        if (dC >= radius) {
            continue;
        }

        nw4r::math::VEC3 v6 = *(const nw4r::math::VEC3*)(pBase8 + pEntry->m6 * 0xC);
        f32 d6 = nw4r::math::VEC3Dot(&out, &v6);

        t = radius - d6;
        if (t <= 0.0f) {
            continue;
        }
        if (pObj->mUnk14 <= t) {
            if (bOut) {
                continue;
            }
            if (pObj->mUnk14 + 2.0f * radius <= t) {
                continue;
            }
        }

        index = pEntry->mE;
        if (((1 << index) & arg3) == 0) {
            continue;
        }

        f32 radiusSq = radius * radius;

        if (d8 > dA) {
            if (d8 > dC) {
                goto Lab6108;
            } else {
                goto Lab61E0;
            }
        } else {
            if (dA > dC) {
                goto Lab6174;
            } else {
                goto Lab61E0;
            }
        }

    Lab6108:
        if (d8 <= 0.0f) {
            goto Lab63F0;
        }
        if (dA > dC) {
            dot = nw4r::math::VEC3Dot(pV8, pVA);
            if (dot * d8 > dA) {
                goto Lab624C;
            } else {
                goto Lab6294;
            }
        }
        dot = nw4r::math::VEC3Dot(pV8, pC);
        if (dot * d8 > dC) {
            goto Lab624C;
        } else {
            goto Lab633C;
        }

    Lab6174:
        if (dA <= 0.0f) {
            goto Lab63F0;
        }
        if (dC > d8) {
            dot = nw4r::math::VEC3Dot(pVA, pC);
            if (dot * dA > dC) {
                goto Lab6264;
            } else {
                goto Lab62E8;
            }
        }
        dot = nw4r::math::VEC3Dot(pVA, pV8);
        if (dot * dA > d8) {
            goto Lab6264;
        } else {
            goto Lab6294;
        }

    Lab61E0:
        if (dC <= 0.0f) {
            goto Lab63F0;
        }
        if (d8 > dA) {
            dot = nw4r::math::VEC3Dot(pC, pV8);
            if (dot * dC > d8) {
                goto Lab627C;
            } else {
                goto Lab633C;
            }
        }
        dot = nw4r::math::VEC3Dot(pC, pVA);
        if (dot * dC > dA) {
            goto Lab627C;
        } else {
            goto Lab62E8;
        }

    Lab624C:
        if (d8 > d6 && bOut) {
            continue;
        }
        disc = radiusSq - d8 * d8;
        goto Lab63B8;

    Lab6264:
        if (dA > d6 && bOut) {
            continue;
        }
        disc = radiusSq - dA * dA;
        goto Lab63B8;

    Lab627C:
        if (dC > d6 && bOut) {
            continue;
        }
        disc = radiusSq - dC * dC;
        goto Lab63B8;

    Lab6294:
        lenSq = EdgeDistSq(pV8, pVA, d8, dA, dot);
        goto Lab638C;

    Lab62E8:
        lenSq = EdgeDistSq(pVA, pC, dA, dC, dot);
        goto Lab638C;

    Lab633C:
        lenSq = EdgeDistSq(pC, pV8, dC, d8, dot);
        goto Lab638C;

    Lab638C:
        if (lenSq < 0.0f) {
            continue;
        }
        if (lenSq > d6 * d6 && bOut) {
            continue;
        }
        disc = radiusSq - lenSq;
        if (disc <= 0.0f) {
            continue;
        }

    Lab63B8:
        if (disc < d6 * d6) {
            continue;
        }
        t = nw4r::math::FSqrt(disc) - d6;
        goto Lab6428;

    Lab63F0:
        if (arg7 != 0 && pObj->mp64 == pEntry) {
            if (fn_802A5A08(pObj, pPos, &t, (f32*)&v6, &index, radius) == 0) {
                continue;
            }
        }

    Lab6428:
        if (bOut) {
            if (pOutDist != NULL) {
                *pOutDist = t;
            }
            if (pOutVec != NULL) {
                pOutVec[0] = v6.x;
                pOutVec[1] = v6.y;
                pOutVec[2] = v6.z;
            }
            if (pOutIndex != NULL) {
                *pOutIndex = index;
            }
        }
        return 1;
    }

    pObj->mp58 = NULL;
    return 0;
}
