#include <Pack/types_pack.h>

#include <math.h>
#include <string.h>

#include <revolution/MTX.h>
#include <Pack/RPUtility/RPUtlFrameArray.h>

//! Frame state of one manager (vtable at 0x0)
struct UnkFrameState {
    virtual void ApplyEntry(u16 id, Mtx mtx, u32 payload); // at 0x0, name fabricated (slot is fn_801C73B0)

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

extern void* lbl_803C1B00[];

extern "C" void fn_801C76D0(UnkFrameState* p, f32 value);
extern "C" UnkArray* fn_801C82E0(UnkArray* p, u16 count) DECOMP_DONT_INLINE;

typedef void (*ConstructorDestructor)(void*, int);

extern "C" void* __construct_new_array(void* block,
                                      ConstructorDestructor ctor,
                                      ConstructorDestructor dtor, size_t size,
                                      size_t n);

extern void* lbl_803C1AD8[];
extern void* lbl_803C1AE8[];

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

// TODO(fork): 97.30% registers: GPR/FPR colouring and scheduling (loop-setup load
// order, unpack store order); the scale reads as a division, not a literal
extern "C" void fn_801C76D0(UnkFrameState* p, f32 amount) {
    if (amount >= 0.0f) {
        s32 frame = p->m8 - 1;
        if (frame < 0) {
            frame += p->m4;
        }
        u16 frame16 = frame;
        if ((u16)(s32)p->mC == frame16) {
            p->mC = (f32)frame16;
            return;
        }

        do {
            f32 step = amount > 1.0f ? 1.0f : amount;
            s32 prev = (s32)p->mC;

            p->mC += step;
            if (p->mC >= (f32)p->m4) {
                p->mC -= (f32)p->m4;
            }

            if ((u16)(s32)p->mC != (u16)prev) {
                UnkArray* pArr = (UnkArray*)p->m1C;
                s32 i = p->m24 - 1;
                UnkFrameEntry** ppData = pArr->mpData;
                do {
                    UnkFrameEntry* e = ppData[(u16)prev] + i;
                    if (e->m0 != 0xFFFF) {
                        Quaternion quat;
                        f32 vec[3];
                        Mtx mtx;

                        vec[0] = (f32)(s16)e->m6 / 64.0f;
                        vec[1] = (f32)(s16)e->m8 / 64.0f;
                        vec[2] = (f32)(s16)e->mA / 64.0f;

                        quat.x = (f32)(s8)e->m2 / 64.0f;
                        quat.y = (f32)(s8)e->m3 / 64.0f;
                        quat.z = (f32)(s8)e->m4 / 64.0f;
                        quat.w = (f32)(s8)e->m5 / 64.0f;

                        PSMTXQuat(mtx, &quat);

                        mtx[0][3] = vec[0];
                        mtx[1][3] = vec[1];
                        mtx[2][3] = vec[2];

                        p->ApplyEntry(e->m0, mtx, e->mC);
                    }
                } while (--i >= 0);
            }

            if ((u16)(s32)p->mC == frame16) {
                p->mC = (f32)frame16;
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
                s32 prev = (s32)p->mC;

                p->mC += step;
                if (p->mC < 0.0f) {
                    p->mC += (f32)p->m4;
                }

                if ((u16)(s32)p->mC != (u16)prev) {
                    UnkArray* pArr = (UnkArray*)p->m1C;
                    s32 i = p->m24 - 1;
                    UnkFrameEntry** ppData = pArr->mpData;
                    do {
                        UnkFrameEntry* e = ppData[(u16)prev] + i;
                        if (e->m0 != 0xFFFF) {
                            Quaternion quat;
                            f32 vec[3];
                            Mtx mtx;

                            vec[0] = (f32)(s16)e->m6 / 64.0f;
                            vec[1] = (f32)(s16)e->m8 / 64.0f;
                            vec[2] = (f32)(s16)e->mA / 64.0f;

                            quat.x = (f32)(s8)e->m2 / 64.0f;
                            quat.y = (f32)(s8)e->m3 / 64.0f;
                            quat.z = (f32)(s8)e->m4 / 64.0f;
                            quat.w = (f32)(s8)e->m5 / 64.0f;

                            PSMTXQuat(mtx, &quat);

                            mtx[0][3] = vec[0];
                            mtx[1][3] = vec[1];
                            mtx[2][3] = vec[2];

                            p->ApplyEntry(e->m0, mtx, e->mC);
                        }
                    } while (--i >= 0);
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
