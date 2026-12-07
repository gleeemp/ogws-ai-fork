#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolClub.h>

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

extern "C" s32 fn_802A5E74(RPGolClub7E88* pObj, f32* pPos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, f32 arg8);

/**
 * @brief Calls the setup function with this object's parameters
 *
 * @param pObj Object
 */
extern "C" void fn_802A58A8(RPGolClub7E88* pObj, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    f32 value = pObj->mUnk54;
    fn_802A5E74(pObj, pObj->mUnk40, 0, -1, arg1, arg2, arg3, arg4, value);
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
// TODO(fork): 44.47% scheduling: retail puts the table-return block before the advance block and
// reuses r4 for the incremented pointer; ours keeps the advance block inline
extern "C" u16 fn_802A6528(RPGolClub7E88* pObj) {
    u16* pEntry = pObj->mp58;
    if (pEntry != 0) {
        pEntry++;
        pObj->mp58 = pEntry;
        if (*pEntry != 0) {
            return pObj->mpEntries[*pEntry].mE;
        }
        pObj->mp58 = 0;
    }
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
extern "C" void fn_802A3FBC(f32* pDst, RPGolClub7E88*, const f32* pA, const f32* pB, const f32* pDir) {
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

extern "C" f32 lbl_804C44B0;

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
// TODO(fork): 95.54% other: retail materializes the advance test as neg/or/srwi.; ours folds it to cmpwi on the loaded halfword
extern "C" s32 fn_802A3DE4(RPGolClub7E88* pObj, const f32* pPos, f32* pOutPos, f32* pOutPos2,
                           u16* pOutIndex, s32* pOutMask) {
    fn_802A5324(pObj, pPos, lbl_804C44B0);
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
    u16* p = pObj->mp58 + 1;
    pObj->mp58 = p;
    return *p != 0;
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
    while (fn_802A5E74(pObj, pObj->mUnk288, 1, pObj->mUnk2A0, 0, 0, 0, 0, pObj->mUnk29C) != 0) {
        u16* pDst = pObj->mp27C;
        *pDst = *pObj->mp58;
        pDst++;
        pObj->mp27C = pDst;
        if (pDst >= &pObj->mUnk7C[0x100]) {
            pDst--;
            pObj->mp27C = pDst;
            return;
        }
    }
}

extern "C" u32 lbl_803C7DE0[4];
extern "C" void fn_802A6D3C(RPGolClub7E88* pObj, const f32* pPos, const u32* pVec);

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
        fn_802A6D3C(pObj, pPos, vec);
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
extern "C" s32 fn_802A5720(RPGolClub7E88* pObj, f32* pOut, f32* pVec, u16* pIndex) {
    f32 best = lbl_804C4318;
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

extern "C" void fn_80295EA8(const f32* pA, const f32* pB, f32 scale, f32 angle, f32* pOut);
extern "C" f32 lbl_804C4320;
extern "C" f32 lbl_804C4324;
extern "C" f32 lbl_804C4328;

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
// TODO(fork): 87.83% scheduling: frame and register allocation differ from retail
extern "C" s32 fn_802A53BC(RPGolClub7E88* pObj, const f32* pA, const f32* pB, s32 arg6,
                           f32* pOutPos, f32* pOutVec, u16* pOutIndex, f32* pOutAngle,
                           f32 value0, f32 angle, f32 endAngle, f32 value3) {
    f32 maxValue = lbl_804C4324;
    if (value0 >= maxValue) {
        maxValue = value0;
    }
    f32 limit = maxValue + value3;
    if (limit >= lbl_804C4328) {
        limit = lbl_804C4328;
    }
    f32 step = lbl_804C4328 * (limit - value3) / maxValue;
    if (step > lbl_804C4320) {
        step = lbl_804C4320;
    }
    s32 found = 0;
    fn_802A58F4(pObj, pA, arg6, 1, lbl_804C4324 + (maxValue + limit));
    f32 c4318 = lbl_804C4318;
    s32 iter = 0;
    f32 vec[3];
    f32 vec2[3];
    f32 value;
    u16 index;
    while (angle >= endAngle) {
        fn_80295EA8(pA, pB, maxValue, angle, vec);
        iter++;
        pObj->mUnk40[0] = vec[0];
        pObj->mUnk40[1] = vec[1];
        pObj->mUnk40[2] = vec[2];
        pObj->mUnk54 = limit;
        pObj->mp58 = pObj->mp280;
        if (iter > 0x40) {
            break;
        }
        if (fn_802A5720(pObj, &value, vec2, &index) != 0 && c4318 != vec2[1]) {
            f32 s = value / maxValue;
            if (step > s) {
                step = s;
            }
            angle += step;
            break;
        }
        angle -= step;
    }
    if (angle >= endAngle) {
        f32 step2 = lbl_804C4320;
        f32 s = value3 / maxValue;
        if (step2 > s) {
            step2 = s;
        }
        c4318 = lbl_804C4318;
        while (angle >= endAngle) {
            fn_80295EA8(pA, pB, maxValue, angle, vec);
            iter++;
            pObj->mUnk40[0] = vec[0];
            pObj->mUnk40[1] = vec[1];
            pObj->mUnk40[2] = vec[2];
            pObj->mUnk54 = value3;
            pObj->mp58 = pObj->mp280;
            if (iter > 0x40) {
                break;
            }
            if (fn_802A5720(pObj, &value, vec2, &index) != 0 && c4318 != vec2[1]) {
                f32 s2 = value / maxValue;
                if (step2 > s2) {
                    step2 = s2;
                }
                angle += step2;
                found = 1;
                break;
            }
            angle -= step2;
        }
        if (found != 0) {
            if (pOutPos != 0) {
                fn_80295EA8(pA, pB, maxValue, angle, pOutPos);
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
    }
    if (pOutPos != 0) {
        fn_80295EA8(pA, pB, maxValue, endAngle, pOutPos);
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
extern "C" void fn_802A4194(RPGolClub7E88* pObj) {
    u16 index = *pObj->mp58;
    RPGolKColEntry* pEntry = &pObj->mpEntries[index];
    u8* pBase8 = pObj->mp8;
    u8* pBase4 = pObj->mp4;
    u8* p6;
    u8* pA;
    u8* pC;
    u8* p4;
    u8* p8;

    p6 = pBase8 + pEntry->m6 * 0xC;
    pC = pBase8 + pEntry->mC * 0xC;
    p4 = pBase4 + pEntry->m4 * 0xC;
    p8 = pBase8 + pEntry->m8 * 0xC;
    pA = pBase8 + pEntry->mA * 0xC;
    f32 v0[3];
    f32 v1[3];

    fn_802A424C((nw4r::math::VEC3*)v0, (const nw4r::math::VEC3*)p4, (const nw4r::math::VEC3*)p6,
                (const nw4r::math::VEC3*)pC, (const nw4r::math::VEC3*)p8, pEntry->m0);
    fn_802A424C((nw4r::math::VEC3*)v1, (const nw4r::math::VEC3*)p4, (const nw4r::math::VEC3*)p6,
                (const nw4r::math::VEC3*)pC, (const nw4r::math::VEC3*)pA, pEntry->m0);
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

extern "C" f32 lbl_804C431C;

/**
 * @brief Tests a list of entries against a circle and collects the hits
 *
 * @param pObj Object
 * @param pList Entry list
 */
// TODO(fork): 76.79% scheduling: block layout and register allocation differ from retail
extern "C" void fn_802A433C(RPGolClub7E88* pObj, u16* pList) {
    f32 c431C = lbl_804C431C;
    f32 c4318 = lbl_804C4318;
    f32 radius = pObj->mUnk29C;
    f32 radiusSq = radius * radius;
    const f32* pCenter = pObj->mUnk294;
    while (*++pList != 0) {
        u16 index = *pList;
        u8* pData = pObj->mp60 + index * 0x1C;
        f32 planes[6];
        planes[4] = *(f32*)(pData + 4);
        planes[5] = *(f32*)(pData + 8);
        planes[2] = *(f32*)(pData + 0xC);
        planes[3] = *(f32*)(pData + 0x10);
        planes[0] = *(f32*)(pData + 0x14);
        planes[1] = *(f32*)(pData + 0x18);
        RPGolKColEntry* pEntry = &pObj->mpEntries[index];
        const f32* pA = (const f32*)(pObj->mp4 + pEntry->m4 * 0xC);
        nw4r::math::VEC2 out;
        RPGolKColVec2 v0;
        RPGolKColVec2 v1;
        RPGolKColVec2 mid;
        RPGolKColVec2 v0b;
        RPGolKColVec2 v1b;
        RPGolKColVec2 midb;
        fn_802A3998(&out, pA, pCenter);
        f32 d0 = out.x * planes[4] + out.y * planes[5];
        if (d0 >= radius) {
            continue;
        }
        f32 d1 = out.x * planes[2] + out.y * planes[3];
        if (d1 >= radius) {
            continue;
        }
        f32 d2 = out.x * planes[0] + out.y * planes[1] - *(f32*)pData;
        if (d2 >= radius) {
            continue;
        }
        f32 dot;
        if (d0 > d1) {
            if (d0 > d2) {
                if (d0 > c4318) {
                    if (d1 > d2) {
                        dot = planes[4] * planes[2] + planes[5] * planes[3];
                        if (dot * d0 <= d1) {
                            goto Vertex;
                        }
                    } else {
                        dot = planes[4] * planes[0] + planes[5] * planes[1];
                        if (dot * d0 <= d2) {
                            goto Edge02;
                        }
                    }
                }
            } else {
                if (d2 > c4318) {
                    if (d0 > d1) {
                        dot = planes[0] * planes[4] + planes[1] * planes[5];
                        if (dot * d2 <= d0) {
                            goto Edge02;
                        }
                    } else {
                        dot = planes[0] * planes[2] + planes[1] * planes[3];
                        if (dot * d2 <= d1) {
                            goto Edge12;
                        }
                    }
                }
            }
        } else if (d1 > d2) {
            if (d1 > c4318) {
                if (d2 > d0) {
                    dot = planes[2] * planes[0] + planes[3] * planes[1];
                    if (dot * d1 <= d2) {
                        goto Edge12;
                    }
                } else {
                    dot = planes[2] * planes[4] + planes[3] * planes[5];
                    if (dot * d1 <= d0) {
                        goto Vertex;
                    }
                }
            }
        } else {
            if (d2 > c4318) {
                if (d0 > d1) {
                    dot = planes[0] * planes[4] + planes[1] * planes[5];
                    if (dot * d2 <= d0) {
                        goto Edge02;
                    }
                } else {
                    dot = planes[0] * planes[2] + planes[1] * planes[3];
                    if (dot * d2 <= d1) {
                        goto Edge12;
                    }
                }
            }
        }
        goto Add;
    Vertex:
        if (radiusSq <= out.x * out.x + out.y * out.y) {
            continue;
        }
        goto Add;
    Edge02:
        {
            f32 t = (dot * d0 - d2) / (dot * dot - c431C);
            fn_802A4744(&v0, (const RPGolKColVec2*)&planes[0], t);
            fn_802A4744(&v1, (const RPGolKColVec2*)&planes[4], d0 - t * dot);
            fn_802A4720(&mid, &v0, &v1);
            if (radiusSq <= mid.x * mid.x + mid.y * mid.y) {
                continue;
            }
        }
        goto Add;
    Edge12:
        {
            f32 t = (dot * d1 - d2) / (dot * dot - c431C);
            fn_802A4744(&v0b, (const RPGolKColVec2*)&planes[2], t);
            fn_802A4744(&v1b, (const RPGolKColVec2*)&planes[0], d2 - t * dot);
            fn_802A4720(&midb, &v0b, &v1b);
            if (radiusSq <= midb.x * midb.x + midb.y * midb.y) {
                continue;
            }
        }
    Add:
        u16* p = pObj->mp27C;
        do {
            p--;
        } while (p >= pObj->mUnk7C && *p != *pList);
        if (p < pObj->mUnk7C) {
            u16* pDst = pObj->mp27C;
            *pDst = *pList;
            pDst++;
            pObj->mp27C = pDst;
            if (pDst >= &pObj->mUnk7C[0x100]) {
                pObj->mp27C = pDst - 1;
                return;
            }
        }
    }
}

// TODO(fork): 10.65% big: retail unrolls this recursion four levels (2792 bytes); marking it
// inline unrolls it here (87%) but also inlines it into fn_802A5248, which retail calls
extern "C" void fn_802A4760(RPGolClub7E88* pObj, u8* pNode, s32 offset, s32 depth, u32 dx, u32 dy) {
    u32 value = *(u32*)(pNode + offset);
    if ((value & 0x80000000) != 0) {
        fn_802A433C(pObj, (u16*)(pNode + (value & 0x7FFFFFFF)));
        return;
    }
    s32 d = depth - 1;
    u8* pChild = pNode + value;
    u32 index = (((dx >> d) & 1) | (((dy >> d) & 1) << 2)) * 4;
    fn_802A4760(pObj, pChild, index, d, dx, dy);
    fn_802A4760(pObj, pChild, index + 8, d, dx, dy);
}

/**
 * @brief Tests a segment against three plane entries
 *
 * @param pObj Object
 * @param value Value
 */
extern "C" s32 fn_802A4068(RPGolClub7E88* pObj, f32 value) {
    u16 index = *pObj->mp58;
    RPGolKColEntry* pEntry = &pObj->mpEntries[index];
    u8* pData = pObj->mp60 + index * 0x1C;
    u8* pA = pObj->mp4 + pEntry->m4 * 0xC;
    RPGolKColPlanes planes;

    planes.a = *(f32*)(pData + 0x14);
    planes.b = *(f32*)(pData + 0x18);
    planes.c = *(f32*)(pData + 0x0C);
    planes.d = *(f32*)(pData + 0x10);
    planes.e = *(f32*)(pData + 0x04);
    planes.f = *(f32*)(pData + 0x08);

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
