#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80221908.h>

/**
 * @brief One 12-byte row of the block at lbl_804A47AC, copied as words
 *
 * The target moves the block one row at a time with lwz/stw, so it is an array
 * of three 12-byte word elements rather than a 9-word matrix (a constant of
 * this shape is copied the same way in RPTns_802178E0).
 */
struct Unk36Row {
    u32 words[3];
};

// Extern Functions
extern "C" s32 fn_80248BB8(void* pObj);
extern "C" void fn_8022A4E0(void* pObj, s32 arg, void* pOther, f32 value);
extern "C" RPTnsSndEntry* fn_8021BD48(void* pObj);
extern "C" s32 fn_8021CB1C(void* pObj);
extern "C" BOOL fn_802220B0(Unk803C40B8* pObj, void* pData);
extern "C" void fn_8021C1D4(void* pObj, void* pOther);
extern "C" BOOL fn_8021CAD4(void* pObj);

// Extern Data
extern "C" const f32 lbl_804C1A20;
extern "C" const f32 lbl_804C25AC;
extern "C" const f32 lbl_804C25B4;
extern "C" const f32 lbl_804C25C0;
extern "C" const f32 lbl_804C25D8;
extern "C" const f32 lbl_804C25FC;
extern "C" const f32 lbl_804C2600;
extern "C" const f32 lbl_804C2604;

// Extern Data
extern "C" f32 lbl_804A4770[3];
extern "C" u32 lbl_804A47AC[9];

// Extern Functions
extern "C" int fn_801BE1A8(f32* pDst, f32* pSrc);
extern "C" nw4r::math::VEC3* fn_8021CB54(void* pUnk);
extern "C" void fn_8021D26C(void* pUnk, void* pOut, void* pIn);

/**
 * @brief Ramps the object's angle towards its target and sets its speed
 *
 * @param pObj Object
 */
extern "C" void fn_802228D4(Unk803C40B8* pObj) {
    f32 f2 = lbl_804C25FC * lbl_804C1A20;
    f32 f0 = lbl_804C25D8 * lbl_804C1A20;
    f32 tgt;
    f32 cur;
    f32 next;

    pObj->mUnk68 = f2;
    pObj->mUnk6C = f0;
    if (pObj->mUnk08 == 3) {
        if (pObj->mUnk0C >= lbl_804C25AC) {
            pObj->mUnk20 = pObj->mUnk54;
        } else {
            pObj->mUnk20 = -pObj->mUnk54;
        }
    }
    cur = pObj->mUnk1C;
    tgt = pObj->mUnk20;
    if (cur >= tgt) {
        next = cur - lbl_804C2600;
        pObj->mUnk1C = next;
        if (next < tgt) {
            pObj->mUnk1C = tgt;
        }
    } else {
        next = cur + lbl_804C2600;
        pObj->mUnk1C = next;
        if (next > tgt) {
            pObj->mUnk1C = tgt;
        }
    }
    pObj->mUnk60 = fn_8021CAD4(pObj->mpSound) ? lbl_804C2604 : lbl_804C25B4;
}

// TODO(fork): 90.80% registers: retail spills sin and -cos to the stack while
// all four callee-saved FPRs hold other values; ours keeps sin in one of them.
// Declaration and store order did not move the allocator.
extern "C" void fn_80221908(Unk803C40B8* pObj) {
    f32* pVec = &pObj->mVec24.x;
    f32* pMtx = &pObj->mRow30.x;
    f32 f30;
    f32 f31;
    f32 f2;

    if (pObj->mUnk08 == 3) {
        f30 = pObj->mUnk1C;
        f31 = 12.5f;
    } else {
        if (pObj->mUnk08 == 1 ||
            (pObj->mUnk08 == 2 && pObj->mpSound->mpUnk38->mUnk14 != 0)) {
            if (pObj->mUnk0C > pObj->mUnk10) {
                f2 = -pObj->mUnk6C;
            } else {
                f2 = -pObj->mUnk68;
            }
        } else {
            if (pObj->mUnk0C > pObj->mUnk10) {
                f2 = pObj->mUnk68;
            } else {
                f2 = pObj->mUnk6C;
            }
        }

        f32 f5 = f2 - pObj->mUnk10;
        if (0.0f == f5) {
            f30 = pObj->mUnk14;
            f31 = pObj->mUnk18;
        } else {
            f32 f4 = (pObj->mUnk0C - pObj->mUnk10) / f5;
            f30 = f4 * (pObj->mUnk1C - pObj->mUnk14) + pObj->mUnk14;
            f31 = f4 * (12.5f - pObj->mUnk18) + pObj->mUnk18;
        }
    }

    f32 sin = nw4r::math::SinFIdx(40.743664f * pObj->mUnk0C);
    f32 cos = nw4r::math::CosFIdx(40.743664f * pObj->mUnk0C);
    pMtx[5] = -cos;
    pMtx[3] = sin * nw4r::math::CosFIdx(40.743664f * f30);
    pMtx[4] = sin * nw4r::math::SinFIdx(40.743664f * f30);
    pMtx[6] = 0.0f;
    pMtx[7] = 0.0f;
    pMtx[8] = pObj->mUnk0C >= 0.0f ? 1.0f : (-1.0f);

    PSVECCrossProduct((Vec*)(pMtx + 3), (Vec*)(pMtx + 6), (Vec*)pMtx);
    if (fn_801BE1A8(pMtx, pMtx) == 0) {
        pMtx[2] = 0.0f;
        pMtx[0] = 0.0f;
        pMtx[1] = 1.0f;
    }
    PSVECCrossProduct((Vec*)pMtx, (Vec*)(pMtx + 3), (Vec*)(pMtx + 6));

    f31 += -7.5f;
    nw4r::math::VEC3* pPos = fn_8021CB54(pObj->mpSound);
    pVec[0] = pMtx[3] * f31 + pPos->x;
    pVec[1] = pMtx[4] * f31 + (pPos->y + 5.0f);
    pVec[2] = pMtx[5] * f31 + pPos->z;
    fn_8021D26C(pObj->mpSound, pVec, pVec);
    fn_8021D26C(pObj->mpSound, pMtx, pMtx);
    fn_8021D26C(pObj->mpSound, pMtx + 3, pMtx + 3);
    fn_8021D26C(pObj->mpSound, pMtx + 6, pMtx + 6);
}

extern "C" s32 fn_8021C480(void* pObj);
extern "C" s32 fn_8021BDA0(void* pObj);
extern "C" BOOL fn_8022256C(void* pObj);
extern "C" const f32 lbl_804C25C4;

/**
 * @brief Computes the direction angle and distance from the trail position to pIn
 *
 * @param pObj Trail object
 * @param pIn Position to look at
 * @param pAngle Receives the direction angle
 * @param pLength Receives the distance
 */
extern "C" void fn_80221B94(Unk803C40B8* pObj, nw4r::math::VEC3* pIn,
                           f32* pAngle, f32* pLength) {
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 delta;

    nw4r::math::VEC3* pPos = fn_8021CB54(pObj->mpSound);
    pos.x = pPos->x;
    pos.y = 5.0f + pPos->y;
    pos.z = pPos->z;

    delta.x = pIn->x - pos.x;
    delta.y = pIn->y - pos.y;
    delta.z = pIn->z - pos.z;

    f32 distXY = nw4r::math::FSqrt(delta.x * delta.x + delta.y * delta.y);

    f32 sine = (0.0f == distXY) ? 0.0f : delta.y / distXY;

    if (sine > 1.0f) {
        sine = 1.0f;
    } else if (sine < (-1.0f)) {
        sine = -1.0f;
    }

    f32 angle = asin(sine);

    if (pObj->mUnk08 == 0 ||
        (pObj->mUnk08 == 2 && pObj->mpSound->mpUnk38->mUnk14 == 0)) {
        if (pObj->mUnk0C * delta.x >= 0.0f) {
            *pAngle = angle;
        } else {
            *pAngle = 3.1415927f - angle;
        }
    } else {
        if (pObj->mUnk0C * delta.x >= 0.0f) {
            *pAngle = -angle;
        } else {
            *pAngle = (-3.1415927f) + angle;
        }
    }

    *pLength =
        nw4r::math::FSqrt(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
}

/**
 * @brief Advances the trail state and its angle
 *
 * @param pObj Trail object
 * @return Whether the state machine changed state
 */
extern "C" BOOL fn_8022256C(void* pObj) {
    Unk803C40B8* p = (Unk803C40B8*)pObj;

    switch (p->mUnk08) {
    case 0:
        p->mUnk0C -= 0.07f;
        if (p->mUnk0C < p->mUnk6C) {
            p->mUnk0C = p->mUnk6C;
            p->mUnk08 = 3;
            return TRUE;
        }
        break;

    case 1:
        p->mUnk0C += 0.07f;
        if (p->mUnk0C > -p->mUnk6C) {
            p->mUnk0C = -p->mUnk6C;
            p->mUnk08 = 3;
            return TRUE;
        }
        break;

    case 2:
        if (p->mpSound->mpUnk38->mUnk14 != 0) {
            p->mUnk0C += 0.07f;
            if (p->mUnk0C > -p->mUnk6C) {
                p->mUnk0C = -p->mUnk6C;
                p->mUnk08 = 3;
                return TRUE;
            }
        } else {
            p->mUnk0C -= 0.07f;
            if (p->mUnk0C < p->mUnk6C) {
                p->mUnk0C = p->mUnk6C;
                p->mUnk08 = 3;
                return TRUE;
            }
        }
        break;

    case 3:
        if (p->mpSound->mUnkBC != 1 && fn_8021C480(p->mpSound) != 0) {
            if (fn_8021BDA0(p->mpSound) == 0) {
                p->mUnk0C += 0.02f;
                if (p->mUnk0C > p->mUnk68) {
                    p->mUnk0C = p->mUnk68;
                }
            } else {
                p->mUnk0C -= 0.02f;
                if (p->mUnk0C < -p->mUnk68) {
                    p->mUnk0C = -p->mUnk68;
                }
            }
        } else {
            if (p->mUnk0C > 0.0f) {
                p->mUnk0C -= 0.02f;
                if (p->mUnk0C < 0.0f) {
                    p->mUnk0C = 0.0f;
                }
            } else {
                p->mUnk0C += 0.02f;
                if (p->mUnk0C > 0.0f) {
                    p->mUnk0C = 0.0f;
                }
            }
        }
        p->mUnk58 = 1;
        break;
    }

    return FALSE;
}

extern "C" {
extern struct Unk80221D74Ctx* lbl_804BF770;
extern const f32 lbl_804C25CC;
extern const f32 lbl_804C25D0;
extern const f32 lbl_804C25D4;
void fn_8021BE0C(void* pObj);
void fn_8021BDB4(void* pObj, s32 arg);
void fn_8021BDC8(void* pObj);
void fn_802232D0(void* pObj, s32 arg);
void fn_802232BC(void* pObj, s32 arg);
void fn_8022359C(void* pObj, s32 arg);
}

/**
 * @brief Context at lbl_804BF770, as fn_80221D74 sees it
 *
 * TODO(fork): placeholder; only the mode word at 0x8 is read.
 */
struct Unk80221D74Ctx {
    char unk00[0x8]; // at 0x0
    s32 mUnk08;      // at 0x8
};

/**
 * @brief Advances the trail state and blends its transform towards an entry
 *
 * @param pObj Trail object
 * @return The entry it blended towards, or NULL
 */
extern "C" s32 fn_80221D74(Unk803C40B8* pObj) {
    s32 result;
    RPTnsSndEntry* pEntry = fn_8021BD48(pObj->mpSound);
    if (pEntry == NULL) {
        return 0;
    }

    if (lbl_804BF770->mUnk08 == 0 && fn_8021CAD4(pObj->mpSound) != 0) {
        if (fn_8021BD48(pObj->mpSound)->mUnk1C4 == 2) {
            return 0;
        }
    }

    fn_8021BE0C(pObj->mpSound);
    fn_802232D0(pEntry, 0);

    f32 f31;
    if (pObj->mUnk08 == 2) {
        f31 = 1.5707964f;
    } else {
        f31 = 0.0f;
    }

    for (;;) {
        fn_8022359C(pEntry, 0);
        fn_8021BDB4(pObj->mpSound, 0);

        if (fn_8022256C(pObj)) {
            f32 f = lbl_804C25D0 * (pObj->mUnk68 + pObj->mUnk6C);
            pObj->mUnk10 = f;
            if (pObj->mUnk08 == 1) {
                pObj->mUnk10 = -f;
            }
            pObj->mUnk14 = f31;
            pObj->mUnk18 = 25.0f;
            result = 0;
            break;
        }

        if (fn_802220B0(pObj, &pEntry->mVec08)) {
            nw4r::math::VEC3 vec;
            fn_8021D26C(pObj->mpSound, &vec, &pEntry->mVec08);
            pObj->mUnk10 = pObj->mUnk0C;
            fn_80221B94(pObj, &vec, &pObj->mUnk14, &pObj->mUnk18);
            result = (s32)pEntry;
            break;
        }
    }

    fn_8021BDC8(pObj->mpSound);
    fn_802232BC(pEntry, 0);

    f32 f = pObj->mUnk14;
    pObj->mUnk1C = f;
    pObj->mUnk20 = f;
    if (result != 0) {
        pObj->mUnk58 = 0;
    }
    return result;
}

extern "C" void fn_80222088(Unk803C40B8* pObj) {
    f32 f = pObj->mUnk74;
    s32 i = pObj->mUnk70;
    pObj->mUnk0C = f;
    pObj->mUnk08 = i;
}

extern "C" void fn_8022209C(Unk803C40B8* pObj) {
    f32 f = pObj->mUnk0C;
    s32 i = pObj->mUnk08;
    pObj->mUnk74 = f;
    pObj->mUnk70 = i;
}

// Extern Functions
extern "C" s32 fn_80224CF8(void* pObj, void* pData);
extern "C" BOOL fn_802222E8(Unk803C40B8* pObj, nw4r::math::VEC3* pVecA,
                            nw4r::math::VEC3* pVecB, f32 f1, f32 f2, f32 f3,
                            f32 f4, f32 f5);

// Extern Data
extern "C" const f32 lbl_804C25CC;
extern "C" const f32 lbl_804C25C4;
extern "C" const f32 lbl_804C25DC;
extern "C" const f32 lbl_804C25D4;
extern "C" const f32 lbl_804C25E0;
extern "C" const f32 lbl_804C25E4;
extern "C" const f32 lbl_804C25E8;
extern "C" const f32 lbl_804C25EC;
extern "C" const f32 lbl_804C25F0;

/**
 * @brief Context at lbl_804BF768, as this function sees it
 *
 * TODO(fork): placeholder; the widget at 0x28 is asked for its pointer at 0x34.
 */
struct Unk802220B0Ctx {
    char unk00[0x28 - 0x0]; // at 0x0
    void* mpUnk28;         // at 0x28
};

extern "C" Unk802220B0Ctx* lbl_804BF768;

// TODO(fork): 91.27% registers: retail gives each && term its own li r0,0
// early-out and normalizes the last one (z <= the plane) through mfcr/cntlzw;
// our compiler folds the BOOL chain into one shared zero. No spelling of the
// chain (bool, direct if, grouping) changed the shape.
extern "C" BOOL fn_802220B0(Unk803C40B8* pObj, void* pData) {
    nw4r::math::VEC3 vec2;
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 vec;

    fn_8021D26C(pObj->mpSound, &vec, pData);

    BOOL inRange = vec.z >= lbl_804C25AC && vec.y >= lbl_804C25D8 &&
                   vec.x >= lbl_804C25DC && vec.x <= lbl_804C25E0 &&
                   vec.z <= lbl_804C25E4 * (vec.y - lbl_804C25D8) / lbl_804C25D8;
    if (inRange) {
        return FALSE;
    }

    if (*(void**)((u8*)lbl_804BF768->mpUnk28 + 0x34) != NULL &&
        fn_80224CF8(*(void**)((u8*)lbl_804BF768->mpUnk28 + 0x34), pData) != 0) {
        return FALSE;
    }

    nw4r::math::VEC3* pPos = fn_8021CB54(pObj->mpSound);

    f32 f2;
    switch (pObj->mUnk08) {
    case 0:
        f2 = pObj->mUnk0C - lbl_804C25CC;
        break;
    case 1:
        f2 = lbl_804C25CC + pObj->mUnk0C;
        break;
    case 2:
        if (pObj->mpSound->mpUnk38->mUnk14 != 0) {
            f2 = lbl_804C25CC + pObj->mUnk0C;
        } else {
            f2 = pObj->mUnk0C - lbl_804C25CC;
        }
        break;
    default:
        return FALSE;
    }

    f32 limit = lbl_804C25E8 * lbl_804C1A20;
    if (f2 < -limit) {
        return FALSE;
    }
    if (f2 > limit) {
        return FALSE;
    }

    fn_8021D26C(pObj->mpSound, &vec2, pData);

    pos.x = pPos->x;
    pos.y = lbl_804C25C0 + pPos->y;
    pos.z = pPos->z;

    f32 f5 = lbl_804C25EC * lbl_804C1A20;
    f32 f4 = lbl_804C25F0 * lbl_804C1A20;
    return fn_802222E8(pObj, &vec2, &pos, pObj->mUnk0C, lbl_804C25C0,
                       lbl_804C25D4, f4, f5);
}

// TODO(fork): 87.94% registers: retail spills sin and -cos to the stack while
// all four callee-saved FPRs hold other values, and rounds cos with frsp at
// one use. Negation and operand-order spellings did not move the allocator.
/**
 * @brief Tests whether the trail direction lies inside an angular window
 *
 * @param pObj Trail object
 * @param pVecA First position
 * @param pVecB Second position
 * @param f1 Angle to test against
 * @param f2 Minimum distance
 * @param f3 Maximum distance
 * @param f4 Direction angle
 * @param f5 Half width of the window
 * @return Whether the direction is inside the window
 */
extern "C" BOOL fn_802222E8(Unk803C40B8* pObj, nw4r::math::VEC3* pVecA,
                            nw4r::math::VEC3* pVecB, f32 f1, f32 f2, f32 f3,
                            f32 f4, f32 f5) {
    nw4r::math::VEC3 delta;

    delta.x = pVecA->x - pVecB->x;
    delta.y = (pVecA->y - pVecB->y) / pObj->mUnk60;
    delta.z = pVecA->z - pVecB->z;

    f32 dist2 = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;

    if (dist2 > f3 * f3) {
        return FALSE;
    }
    if (dist2 < f2 * f2) {
        return FALSE;
    }

    f32 angle;
    if (f1 < 0.0f) {
        delta.x = -delta.x;
        angle = -f1;
    } else {
        angle = f1;
    }

    f32 sin = nw4r::math::SinFIdx(40.743664f * f4);
    f32 cos = nw4r::math::CosFIdx(40.743664f * f4);

    if (-sin * delta.x + cos * delta.y > 0.0f) {
        if (-sin * delta.x + -cos * delta.y > 0.0f) {
            return FALSE;
        }
    }

    f32 dist = dist2 <= 0.0f ? 0.0f : dist2 * nw4r::math::FrSqrt(dist2);

    f32 ratio = delta.z / dist;

    f32 lo = angle - f5;
    if (lo < 0.0f) {
        lo = 0.0f;
    }
    if (ratio < -nw4r::math::CosFIdx(40.743664f * lo)) {
        return FALSE;
    }

    f32 hi = angle + f5;
    if (hi > 3.1415927f) {
        hi = 3.1415927f;
    }
    if (ratio > -nw4r::math::CosFIdx(40.743664f * hi)) {
        return FALSE;
    }

    return TRUE;
}

Unk803C40B8::Unk803C40B8() {}

Unk803C40B8::~Unk803C40B8() {}

// TODO(fork): R4 kept, the object with the vectors at 0x1B8/0x20C is not
// identified: it is larger than the unit's trail object and no header has it.
extern "C" void fn_80222B04(u8* pObj) {
    *(f32*)(pObj + 0x20C) = lbl_804A4770[0];
    *(f32*)(pObj + 0x210) = lbl_804A4770[1];
    *(f32*)(pObj + 0x214) = lbl_804A4770[2];
    *(f32*)(pObj + 0x1B8) = lbl_804A4770[0];
    *(f32*)(pObj + 0x1BC) = lbl_804A4770[1];
    *(f32*)(pObj + 0x1C0) = lbl_804A4770[2];
}

// TODO(fork): R4/R13 kept, the object at mpSound->mpUnk04 and the object behind
// mpSound->mpUnk10 are not identified; the reads at +0x80/+0x8 have no type yet.
extern "C" void fn_80222764(u8* pObj) {
    fn_80221908((Unk803C40B8*)pObj);
    if (--*(s32*)(pObj + 0x5C) == 0) {
        u8* pOther = *(u8**)(*(u8**)(pObj + 0x4) + 0x4);
        if (*(s32*)(*(u8**)(pObj + 0x4) + 0x30) == 1) {
            *(s32*)(pOther + 0x80) = fn_80248BB8(*(void**)(*(u8**)(pObj + 0x4) + 0x38));
            fn_8022A4E0(pOther, 0xB, *(void**)(*(u8**)(pObj + 0x4) + 0x40), *(f32*)(*(u8**)(*(u8**)(pObj + 0x4) + 0x10) + 0x8));
            fn_8022A4E0(pOther, 0xC, *(void**)(*(u8**)(pObj + 0x4) + 0x40), *(f32*)(*(u8**)(*(u8**)(pObj + 0x4) + 0x10) + 0x8));
        } else {
            fn_8022A4E0(pOther, 0xD, *(void**)(*(u8**)(pObj + 0x4) + 0x40), *(f32*)(*(u8**)(*(u8**)(pObj + 0x4) + 0x10) + 0x8));
        }
    }
}

// TODO(fork): R4 kept, the entry fn_8021BD48 returns is not identified (its
// pointer at 0x1DC and the vector at 0x8 are all this unit knows of it).
extern "C" void fn_8022281C(u8* pObj) {
    fn_8022256C(pObj);
    if (*(s32*)(pObj + 0x64) != 0) {
        u8* q;
        u8* p = (u8*)fn_8021BD48(*(void**)(pObj + 0x4));
        if (p != NULL) {
            q = *(u8**)(p + 0x1DC);
            if (q == NULL || fn_8021CB1C(q) != fn_8021CB1C(*(void**)(pObj + 0x4))) {
                if (*(s32*)(pObj + 0x58) == 0 && fn_802220B0((Unk803C40B8*)pObj, p + 8)) {
                    fn_8021C1D4(*(void**)(pObj + 0x4), p);
                }
            }
        }
    }
}

extern "C" void fn_802224DC(Unk803C40B8* pObj, s32 arg) {
    switch (arg) {
    case 0:
        pObj->mUnk0C = pObj->mUnk68;
        break;
    case 1:
        pObj->mUnk0C = -pObj->mUnk68;
        break;
    case 2: {
        if (pObj->mpSound->mpUnk38->mUnk14 != 0) {
            pObj->mUnk0C = -pObj->mUnk68;
        } else {
            pObj->mUnk0C = pObj->mUnk68;
        }
        break;
    }
    default:
        return;
    }
    pObj->mUnk08 = arg;
    pObj->mUnk58 = 1;
    pObj->mUnk5C = 2;
    pObj->mUnk64 = 1;
}

extern "C" const f32 lbl_804C1A24;

/**
 * @brief Virtual view of the position source at mpSound->mpUnk0C
 *
 * TODO(fork): R13 kept, the class is not identified; its vtable is called at
 * slot 0x34 only in this unit, which is v11 of this view.
 */
class UnkTnsSndPosVirt {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
};

/**
 * @brief Steps the trail object through a number of frames and blends it
 *
 * @param pObj Trail object
 * @param state Trail state to switch to
 * @param pValue Receives the scaled trail angle, or NULL
 * @param pVec Receives the entry position, or NULL
 * @param pAngle Receives the entry angle, or NULL
 * @param count Number of frames to advance first
 * @return The entry it blended towards, or NULL
 */
extern "C" RPTnsSndEntry* fn_80221F20(Unk803C40B8* pObj, s32 state, f32* pValue,
                                      nw4r::math::VEC3* pVec, f32* pAngle,
                                      s32 count) {
    RPTnsSndEntry* pResult;
    RPTnsSndEntry* pEntry = fn_8021BD48(pObj->mpSound);
    if (pEntry == NULL) {
        return NULL;
    }

    fn_8021BE0C(pObj->mpSound);
    fn_802232D0(pEntry, 0);

    while (--count >= 0) {
        fn_8022359C(pEntry, 0);
        fn_8021BDB4(pObj->mpSound, 0);
    }

    fn_802224DC(pObj, state);
    ((UnkTnsSndPosVirt*)pObj->mpSound->mpUnk0C)->v11();

    pResult = NULL;
    for (;;) {
        fn_8022359C(pEntry, 0);
        fn_8021BDB4(pObj->mpSound, 0);

        if (fn_8022256C(pObj)) {
            pResult = NULL;
            break;
        }

        if (fn_802220B0(pObj, &pEntry->mVec08)) {
            if (pValue != NULL) {
                *pValue = pObj->mUnk0C * lbl_804C1A24;
            }
            if (pVec != NULL) {
                fn_8021D26C(pObj->mpSound, pVec, &pEntry->mVec08);
                if (pAngle != NULL) {
                    f32 length;
                    fn_80221B94(pObj, pVec, pAngle, &length);
                }
            }
            pResult = pEntry;
            break;
        }
    }

    fn_8021BDC8(pObj->mpSound);
    fn_802232BC(pEntry, 0);
    return pResult;
}

/**
 * @brief Resets the trail object: state, the two float rows and the rotation
 *
 * @param pObj Object
 */
extern "C" void fn_802229B8(Unk803C40B8* pObj) {
    f32 f2 = 0.0f;
    f32 f1 = 12.5f;
    pObj->mUnk08 = 3;
    pObj->mUnk0C = f2;
    pObj->mUnk10 = f2;
    pObj->mUnk14 = f2;
    pObj->mUnk18 = f1;
    pObj->mVec24.x = lbl_804A4770[0];
    pObj->mVec24.y = lbl_804A4770[1];
    pObj->mVec24.z = lbl_804A4770[2];
    *(Unk36Row*)&pObj->mRow30 = *(Unk36Row*)&lbl_804A47AC[0];
    *(Unk36Row*)&pObj->mRow3C = *(Unk36Row*)&lbl_804A47AC[3];
    *(Unk36Row*)&pObj->mRow48 = *(Unk36Row*)&lbl_804A47AC[6];
    pObj->mUnk1C = f2;
    pObj->mUnk20 = f2;
    pObj->mUnk54 = f2;
    pObj->mUnk58 = 0;
    pObj->mUnk5C = 0;
    pObj->mUnk60 = 1.0f;
    pObj->mUnk64 = 1;
}
