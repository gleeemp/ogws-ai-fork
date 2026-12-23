#include <Pack/types_pack.h>

#include <math.h>
#include <string.h>

#include <revolution/MTX.h>

// Forward declarations
struct UnkMgr;

//! 16-byte entry shared by several helpers: one packed transform
struct UnkFrameEntry {
    u16 m0;  // at 0x0: id, 0xFFFF when empty
    u8 m2;   // at 0x2: quaternion x * 64
    u8 m3;   // at 0x3: quaternion y * 64
    u8 m4;   // at 0x4: quaternion z * 64
    u8 m5;   // at 0x5: quaternion w * 64
    u16 m6;  // at 0x6: position x * 64
    u16 m8;  // at 0x8: position y * 64
    u16 mA;  // at 0xA: position z * 64
    u32 mC;  // at 0xC: per-entry payload
};

//! Float/counter pair
struct UnkFloatState {
    f32 mValue; // at 0x0
    u16 mCount; // at 0x4
};

//! Frame state
struct UnkFrameState {
    u16 m0;   // at 0x0
    u16 pad2; // at 0x2
    u16 m4;   // at 0x4
    u16 m6;   // at 0x6
    u16 m8;   // at 0x8
    u16 padA; // at 0xA
    f32 mC;   // at 0xC
    f32 m10;  // at 0x10
    s32 m14;  // at 0x14
    s32 m18;  // at 0x18
    void* m1C; // at 0x1C
    s32 m20;  // at 0x20
    s32 m24;  // at 0x24
};

//! Inner object with an array and a vtable pointer at offset 8
struct UnkInnerBase {
    void* m0; // at 0x0
    void* m4; // at 0x4
};

class UnkInnerObj : public UnkInnerBase {
public:
    virtual void v0();
    virtual void v1(void* pSrc, void* pDst);
};

//! Spline point, 0x30 bytes, built as an array by fn_801C71F4
struct UnkSplinePoint {
    UnkSplinePoint();
    f32 unk[12]; // at 0x0
};

//! Large state object owned by UnkMgr
struct UnkBig {
    u8 pad[0x18C];                 // at 0x0
    s32 m18C;                      // at 0x18C
    s32 m190;                      // at 0x190
    UnkSplinePoint* m194;          // at 0x194
    s32 m198;                      // at 0x198
    s32 m19C;                      // at 0x19C
    s32 m1A0;                      // at 0x1A0
    f32 m1A4;      // at 0x1A4
    f32 m1A8;      // at 0x1A8
    f32 m1AC;      // at 0x1AC
    f32 m1B0;      // at 0x1B0
    f32 m1B4;      // at 0x1B4
};

//! Manager owning the frame cursor and the big animated object
struct UnkMgr {
    u8 pad0[0x30]; // at 0x0
    void* m30;     // at 0x30
    UnkBig* m34;   // at 0x34
};

//! Array of entry blocks, with its vtable at 0x8 (lbl_803C1AE8)
struct UnkArray {
    u16 mCount;              // at 0x0: number of blocks
    UnkFrameEntry** mpData;  // at 0x4: block pointer array
    void* mpVTable;          // at 0x8
    s32 mEntryCount;         // at 0xC: entries per block
};

//! Frame manager owning an array of entry blocks (vtable lbl_803C1AD8 at 0x0)
struct UnkFrameMgr {
    void* mpVTable;     // at 0x0
    u16 m4;             // at 0x4: number of frames
    u16 m6;             // at 0x6
    u16 m8;             // at 0x8
    u8 padA[0x2];       // at 0xA
    f32 mC;             // at 0xC
    f32 m10;            // at 0x10
    s32 m14;            // at 0x14
    s32 m18;            // at 0x18
    UnkArray* m1C;      // at 0x1C: frame blocks
    UnkFrameEntry* m20; // at 0x20: current frame's entries
    s32 m24;            // at 0x24: entries per frame
    s32 m28;            // at 0x28
};

//! Function-pointer table
struct UnkTable {
    void (*e0)();
    void (*e4)();
    void (*e8)();
    void (*eC)();
};

//! Outer object pointing at a function table from 0x8
struct UnkVirtualHolder {
    u8 pad[0x8];
    UnkTable* mpTable; // at 0x8
};


extern "C" UnkBig* fn_801C71F4(UnkBig* p, int arg);
extern const f32 lbl_804C1BC0;
extern const f32 lbl_804C1BC4;
extern const f32 lbl_804C1BC8;
extern const f32 lbl_804C1BA0;
extern const f32 lbl_804C1BA4;
extern const f32 lbl_804C1BA8;
extern const f32 lbl_804C1BAC;
extern const f32 lbl_804C1BB0;

extern void* lbl_803C1B00[];
extern const f32 lbl_804C1BDC;

extern "C" void fn_801C76D0(UnkFrameState* p, f32 value);
extern "C" UnkArray* fn_801C82E0(UnkArray* p, u16 count) DECOMP_DONT_INLINE;

typedef void (*ConstructorDestructor)(void*, int);

extern "C" void* __construct_new_array(void* block,
                                      ConstructorDestructor ctor,
                                      ConstructorDestructor dtor, size_t size,
                                      size_t n);

extern void* lbl_803C1AD8[];
extern void* lbl_803C1AE8[];

//! Virtual interface whose vtable pointer sits at offset 8
struct UnkOuterVirtBase {
    u8 pad[0x8];
};

struct UnkOuterVirt : UnkOuterVirtBase {
    virtual void e0();
    virtual void e4();
};

static bool FindEntry(UnkFrameEntry* e, s32 i, u32 id);
extern "C" void fn_801C74C4(UnkFrameEntry* p);

extern "C" UnkArray* fn_801C82E0(UnkArray* p, u16 count) {
    p->mCount = count;
    p->mpVTable = lbl_803C1B00;
    p->mpData = NULL;
    p->mpData = (UnkFrameEntry**)::operator new[](count * 4);
    return p;
}

extern "C" UnkArray* fn_801C82A0(UnkArray* p, int mode) {
    if (p != NULL && mode > 0) {
        ::operator delete(p);
    }
    return p;
}

// TODO(fork): 98.90% registers: everything matches except one callee-saved register shift (pInner lands in r29, retail r30)
extern "C" UnkFrameMgr* fn_801C81B4(UnkFrameMgr* p, u16 count, s32 n) {
    p->m4 = count;
    p->mpVTable = lbl_803C1AD8;
    p->m24 = n;

    UnkArray* pInner = (UnkArray*)::operator new(0x10);
    if (pInner != NULL) {
        fn_801C82E0(pInner, count);
        pInner->mpVTable = lbl_803C1AE8;
        pInner->mEntryCount = n;

        u16 i = 0;
        do {
            pInner->mpData[i] = (UnkFrameEntry*)__construct_new_array(
                ::operator new[](n * 0x10 + 0x10),
                (ConstructorDestructor)fn_801C74C4, NULL, 0x10, n);
            i++;
        } while (i < pInner->mCount);
    }

    p->m1C = pInner;
    p->m20 = (UnkFrameEntry*)__construct_new_array(
        ::operator new[](n * 0x10 + 0x10), (ConstructorDestructor)fn_801C74C4,
        NULL, 0x10, n);
    return p;
}

extern "C" void fn_801C8138(UnkFrameMgr* p) {
    p->mC = 0.0f;
    p->m10 = 1.0f;
    p->m6 = 0;
    p->m8 = 0;
    p->m14 = 2;
    p->m18 = 0;

    s32 i = p->m24 - 1;
    do {
        UnkFrameEntry* e = &p->m20[i];
        e->m0 = 0xFFFF;
        e->m5 = 0;
        e->m4 = 0;
        e->m3 = 0;
        e->m2 = 0;
        e->mA = 0;
        e->m8 = 0;
        e->m6 = 0;
        e->mC = 0;
    } while (--i >= 0);

    p->m28 = 0;
}

extern "C" void fn_801C7FC0(UnkFrameMgr* p) {
    UnkInnerObj* pInner;
    s32 i;

    switch (p->m14) {
    case 1:
        if (p->m6 == p->m8) {
            p->mC = (f32)p->m6;
        } else {
            fn_801C76D0((UnkFrameState*)p, p->m10);
        }
        break;
    case 0:
        pInner = (UnkInnerObj*)p->m1C;
        pInner->v1((void*)((char*)pInner->m4 + p->m8 * 4), (char*)p + 0x20);

        i = p->m8 + 1;
        if (i > p->m4 - 1) {
            i -= p->m4;
        }
        p->m8 = i;
        if ((u16)i == p->m6) {
            if (p->m18 != 0) {
                i = p->m6 + 1;
                if (i > p->m4 - 1) {
                    i -= p->m4;
                }
                p->m6 = i;
            } else {
                i = (u16)i - 1;
                if (i < 0) {
                    i += p->m4;
                }
                p->m8 = i;
                p->m14 = 2;
            }
        }
        break;
    case 2:
        break;
    }

    i = p->m24 - 1;
    do {
        UnkFrameEntry* e = &p->m20[i];
        e->m0 = 0xFFFF;
        e->m5 = 0;
        e->m4 = 0;
        e->m3 = 0;
        e->m2 = 0;
        e->mA = 0;
        e->m8 = 0;
        e->m6 = 0;
        e->mC = 0;
    } while (--i >= 0);

    p->m28 = 0;
}

extern "C" void fn_801C7E80(UnkFrameMgr* p, s16 value, Mtx* pMtx, s32 arg) {
    if (p->m14 == 0) {
        s32 idx = p->m28;
        if (idx < p->m24) {
            p->m28 = idx + 1;

            UnkFrameEntry* e = &p->m20[idx];
            e->m0 = value;

            if (pMtx != NULL) {
                Quaternion quat;
                f32 vec[3];

                C_QUATMtx(&quat, *pMtx);

                vec[0] = (*pMtx)[0][3];
                vec[1] = (*pMtx)[1][3];
                vec[2] = (*pMtx)[2][3];

                e->m6 = (s16)(vec[0] * 64.0f);
                e->m8 = (s16)(vec[1] * 64.0f);
                e->mA = (s16)(vec[2] * 64.0f);
                e->m2 = (s8)(quat.x * 64.0f);
                e->m3 = (s8)(quat.y * 64.0f);
                e->m4 = (s8)(quat.z * 64.0f);
                e->m5 = (s8)(quat.w * 64.0f);
            }

            e->mC = arg;
        }
    }
}

extern "C" void fn_801C7E14(UnkFrameState* p) {
    if (p->m6 == p->m8) {
        p->mC = (f32)p->m6;
    } else {
        s32 frame = p->m8;
        frame--;
        if (frame < 0) {
            frame += p->m4;
        }
        p->mC = (f32)(u16)frame;
    }
}

extern "C" bool fn_801C7D34(UnkFrameState* p, u32 id) {
    if (p->m6 == p->m8) {
        return false;
    }

    s32 t = (s32)p->mC;
    u32 start = p->m6 - 1;
    if ((s32)start < 0) {
        start += p->m4;
    }
    start = (u16)start;

    while (t = (u16)t - 1, t < 0 && (t += p->m4), t = (u16)t, start != t) {
        UnkArray* pArr = (UnkArray*)p->m1C;
        s32 i = p->m24 - 1;
        UnkFrameEntry* e = ((UnkFrameEntry**)pArr->mpData)[(u16)t] + i;

        if (FindEntry(e, i, id)) {
            p->mC = (f32)(u16)t;
            return true;
        }
    }

    return false;
}

extern "C" void fn_801C7D28(UnkFrameState* p) {
    p->m14 = 1;
}

//! Scans one frame's entry block downwards for a matching entry
static bool FindEntry(UnkFrameEntry* e, s32 i, u32 id) {
    do {
        if (id == e->m0) {
            return true;
        }
        e--;
    } while (--i >= 0);

    return false;
}

extern "C" void fn_801C7CA0(UnkFrameMgr* p) {
    p->mC = 0.0f;
    p->m10 = 1.0f;
    p->m6 = 0;
    p->m8 = 0;
    p->m14 = 2;
    p->m18 = 0;

    s32 i = p->m24 - 1;
    do {
        UnkFrameEntry* e = &p->m20[i];
        e->m0 = 0xFFFF;
        e->m5 = 0;
        e->m4 = 0;
        e->m3 = 0;
        e->m2 = 0;
        e->mA = 0;
        e->m8 = 0;
        e->m6 = 0;
        e->mC = 0;
    } while (--i >= 0);

    p->m28 = 0;
    p->m14 = 0;
    p->m18 = 1;
}

extern "C" void fn_801C7C94(UnkFrameState* p) {
    p->m14 = 2;
}

extern "C" bool fn_801C7C50(UnkFrameState* p) {
    s32 frame = p->m8;
    frame--;
    if (frame < 0) {
        frame += p->m4;
    }
    return (u16)(s32)p->mC == (u16)frame;
}

extern "C" void fn_801C7C48(UnkFrameState* p, f32 value) {
    p->m10 = value;
}

extern "C" void fn_801C74F8(UnkFrameState* p, f32 amount) {
    if (amount >= 0.0f) {
        s32 frame = p->m8 - 1;
        if (frame < 0) {
            frame += p->m4;
        }
        if ((u16)(s32)p->mC == (u16)frame) {
            p->mC = (f32)(u16)frame;
            return;
        }

        do {
            f32 step = amount > 1.0f ? 1.0f : amount;
            p->mC += step;
            if (p->mC >= (f32)p->m4) {
                p->mC -= (f32)p->m4;
            }
            if ((u16)(s32)p->mC == (u16)frame) {
                p->mC = (f32)(u16)frame;
                return;
            }
            amount -= step;
        } while (amount > 0.0f);
    } else {
        u16 temp = p->m6;
        if (p->mC != (f32)temp) {
            s32 frame = temp - 1;
            if (frame < 0) {
                frame += p->m4;
            }
            u16 frame16 = frame;

            do {
                f32 step = amount < -1.0f ? -1.0f : amount;
                p->mC += step;
                if (p->mC < 0.0f) {
                    p->mC += (f32)p->m4;
                }
                if ((u16)(s32)p->mC == frame16) {
                    p->mC = (f32)p->m6;
                    return;
                }
                amount -= step;
            } while (amount < 0.0f);
        }
    }
}

extern "C" void fn_801C74C4(UnkFrameEntry* p) {
    p->m0 = 0xFFFF;
    p->m5 = 0;
    p->m4 = 0;
    p->m3 = 0;
    p->m2 = 0;
    p->mA = 0;
    p->m8 = 0;
    p->m6 = 0;
    p->mC = 0;
}

extern "C" UnkArray* fn_801C7484(UnkArray* p, int mode) {
    if (p != NULL && mode > 0) {
        ::operator delete(p);
    }
    return p;
}

extern "C" void fn_801C7414(UnkArray* p, UnkFrameEntry** ppDst, UnkFrameEntry** ppSrc) {
    s32 i = p->mEntryCount - 1;
    do {
        (*ppDst)[i] = (*ppSrc)[i];
    } while (--i >= 0);
}

extern "C" void fn_801C7404(UnkVirtualHolder* p) {
    ((UnkOuterVirt*)p)->e4();
}

extern "C" void fn_801C73B4(UnkArray* p, UnkFrameEntry** ppEntries) {
    s32 i = p->mEntryCount - 1;

    do {
        UnkFrameEntry* pCur = &(*ppEntries)[i];
        pCur->m0 = 0xFFFF;
        pCur->m5 = 0;
        pCur->m4 = 0;
        pCur->m3 = 0;
        pCur->m2 = 0;
        pCur->mA = 0;
        pCur->m8 = 0;
        pCur->m6 = 0;
        pCur->mC = 0;
    } while (--i >= 0);
}

extern "C" void fn_801C73B0() {}

extern "C" void fn_801C739C(UnkFloatState* p) {
    p->mCount = 0;
    p->mValue = 0.0f;
}

extern "C" void fn_801C734C(UnkFloatState* p, f32* pTarget, f32 threshold,
                            f32 rateUp, f32 rateDown) {
    f32 delta = *pTarget - p->mValue;
    f32 c = lbl_804C1BDC;

    if (fabs(delta) < threshold) {
        p->mCount++;
        p->mValue += delta * (rateUp * c);
    } else {
        p->mCount = 0;
        p->mValue += delta * (rateDown * c);
    }
}

extern "C" void fn_801C72E8(UnkMgr* p, void* pArg) {
    p->m30 = pArg;
    UnkBig* pBig = (UnkBig*)::operator new(0x1B8);
    if (pBig != NULL) {
        pBig = fn_801C71F4(pBig, 0x100);
    }
    p->m34 = pBig;
    pBig->m1A4 = 0.8f;
    pBig->m1A8 = 0.8f;
    UnkBig* pGear = p->m34;
    pGear->m1AC = 1.0f;
    pGear->m1B0 = 1.0f;
}

extern "C" void fn_801C72A0(u8* p) {
    memset(p + 0x10, 0, 0x20);
    memset(p + 0x4, 0, 0xC);
}

// fabricated: index wrap helper shared by the spline fills in this unit
static s32 WrapSplineIndex(UnkBig* p, s32 index) {
    while (index < 0) {
        index += p->m190;
    }
    while (index >= p->m190) {
        index -= p->m190;
    }
    return index;
}

// fabricated: Hermite value and companion term at t
static inline void EvalHermite(f32 t, f32 v0, f32 v1, f32 s0, f32 s1,
                               f32* pOut) {
    f32 t2 = t * t;
    f32 h00 = lbl_804C1BA0 + (2.0f * t * t * t - 3.0f * t * t);
    f32 h01 = -2.0f * t * t * t + 3.0f * t * t;
    f32 h10 = t + (t * t * t - 2.0f * t * t);
    f32 h11 = t * t * t - t2;

    pOut[0] = v0 * h00 + v1 * h01 + s0 * h10 + s1 * h11;
    pOut[1] = lbl_804C1BA4 * h00 + v1 * h01 + lbl_804C1BA0 * h10 +
              lbl_804C1BA0 * h11;
}

// TODO(fork): 59.44% big: Hermite spline fill; the frame is 0xA0 against retail's
// 0x110, so the original kept more intermediates live across the loop
extern "C" void fn_801C67B8(UnkBig* p, s32 arg, f32 f1, f32 f2) {
    f32 scale = p->m1B4;
    s32* pKey = &p->m198;
    for (s32 comp = 0; comp < 3; comp++, pKey++) {
        s32 key = *pKey;
        if (key >= 0) {
            s32 end = p->m18C;
            if (end < key) {
                end += p->m190;
            }
            s32 span = end - key;
            UnkSplinePoint* pPts = p->m194;

            f32 diff = pPts[WrapSplineIndex(p, key - 1)].unk[3 + comp] -
                       pPts[WrapSplineIndex(p, key - 2)].unk[3 + comp];
            f32 tanA = diff * (f1 * (f32)(arg + span) + p->m1AC);
            f32 tanB = -diff * (f2 * (f32)(arg + span) + p->m1B0);
            f32 base = pPts[WrapSplineIndex(p, key - 1)].unk[3 + comp];
            f32 nextF = (f32)(arg + span + 1);

            s32 idx = key;
            s32 count = span;
            if (key < end) {
                do {
                    f32 t = (f32)(idx + 1 - key) / (f32)(span + 1);
                    f32 out[2];
                    EvalHermite(t, base, nextF, tanA, tanB, out);

                    f32 v = out[0];
                    if (!(v > lbl_804C1BA4)) {
                        v = -v;
                    }
                    if (v > scale) {
                        pPts[WrapSplineIndex(p, idx)].unk[3 + comp] = out[0];
                    }
                    idx++;
                } while (--count != 0);
            }
            *pKey = -1;
        }
    }
}

/**
 * @brief Sets up the big state object with n spline points
 *
 * @param p Big state object
 * @param n Number of spline points
 * @return Big state object
 */
extern "C" UnkBig* fn_801C71F4(UnkBig* p, int n) {
    p->m190 = n;
    p->m194 = new UnkSplinePoint[n];
    memset(p->m194, 0, n * 0x30);

    f32 c;
    f32 b;
    f32 a;
    a = lbl_804C1BC0;
    b = lbl_804C1BC4;
    c = lbl_804C1BC8;
    p->m18C = 0;
    p->m1A0 = -1;
    p->m19C = -1;
    p->m198 = -1;
    p->m1A4 = a;
    p->m1A8 = a;
    p->m1AC = b;
    p->m1B0 = b;
    p->m1B4 = c;
    return p;
}

UnkSplinePoint::UnkSplinePoint() {}
