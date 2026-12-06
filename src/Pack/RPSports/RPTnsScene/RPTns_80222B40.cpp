#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlSimpleShadow.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <nw4r/math.h>
#include <revolution/MTX.h>

extern "C" {
// Extern Functions
void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pObj, s32 freeFlag);
void* memcpy(void* pDst, const void* pSrc, u32 size);
void* memset(void* pDst, int value, u32 size);
void fn_801BE340(void* p);
void fn_801BE348(void* p);
void fn_80231B58(void* pSub, void* pArg, void* pDst, Vec* pValue);
void fn_8022A614(void* pObj, void* pArg, void* pArg2, f32 f1, f32 f2);

// Extern Data
extern u8* lbl_804BF768;
extern const f32 lbl_804C2614;
extern const f32 lbl_804C2618;
extern const f32 lbl_804C26A0;
extern const f32 lbl_804C263C;
extern const f32 lbl_804C2640;
extern const f32 lbl_804C2644;
extern const f32 lbl_804C2648;
extern Vec lbl_804A477C;
extern Vec lbl_804A4788;
extern Vec lbl_804A4794;
}

/**
 * @brief Object with a virtual table pointer at 0x44 (the class is unknown)
 */
// fabricated: only the vptr offset (0x44) and the called slot (0x40) are
// evidence; the class name and the virtual names are made up.
class Unk802231CCVt {
public:
    u8 pad_00[0x44]; // offset 0x0, size 0x44
    virtual void* v0(s32);
    virtual void* v1(s32);
    virtual void* v2(s32);
    virtual void* v3(s32);
    virtual void* v4(s32);
    virtual void* v5(s32);
    virtual void* v6(s32);
    virtual void* v7(s32);
    virtual void* v8(s32);
    virtual void* v9(s32);
    virtual void* v10(s32);
    virtual void* v11(s32);
    virtual void* v12(s32);
    virtual void* v13(s32);
    virtual void* v14(s32);
};

struct Unk80222B40 {
    void* pVtable;         // offset 0x00, size 0x4
    Unk802231CCVt* p04;    // offset 0x04, size 0x4
    union {
        f32 x;          // offset 0x08, size 0x4
        void* p08;
    };
    f32 y;              // offset 0x0C, size 0x4
    union {
        f32 z;          // offset 0x10, size 0x4
        void* p10;
    };
    u8 pad14[0x30];     // offset 0x14, size 0x30
    f32 ring[30][3];    // offset 0x44, size 0x168
    void* p1AC;         // offset 0x1AC, size 0x4
    u8 pad1B0[8];       // offset 0x1B0, size 0x8
    f32 v1B8[3];        // offset 0x1B8, size 0xC
    s32 state;          // offset 0x1C4, size 0x4
    u32 flags;          // offset 0x1C8, size 0x4
    s32 counter;        // offset 0x1CC, size 0x4
    void* p1D0;         // offset 0x1D0, size 0x4
    RPUtlSimpleShadow* p1D4; // offset 0x1D4, size 0x4
    f32 f1D8;           // offset 0x1D8, size 0x4
    void* p1DC;         // offset 0x1DC, size 0x4
    u8 pad1E0[0xC];     // offset 0x1E0, size 0xC
    s32 f1EC;           // offset 0x1EC, size 0x4
    u8 pad1F0[4];       // offset 0x1F0, size 0x4
    u8 bits;            // offset 0x1F4, size 0x1
    u8 pad1F5[0x13];    // offset 0x1F5, size 0x13
    void* p208;         // offset 0x208, size 0x4
    f32 v20C[3];        // offset 0x20C, size 0xC
    f32 f218;           // offset 0x218, size 0x4
    f32 f21C;           // offset 0x21C, size 0x4
    f32 f220;           // offset 0x220, size 0x4
    f32 f224;           // offset 0x224, size 0x4
    f32 f228;           // offset 0x228, size 0x4
    f32 f22C;           // offset 0x22C, size 0x4
    f32 f230;           // offset 0x230, size 0x4
    f32 f234;           // offset 0x234, size 0x4
    f32 f238;           // offset 0x238, size 0x4
    f32 f23C;           // offset 0x23C, size 0x4
    f32 f240;           // offset 0x240, size 0x4
    f32 f244;           // offset 0x244, size 0x4
    f32 f248;           // offset 0x248, size 0x4
    f32 f24C;           // offset 0x24C, size 0x4
    f32 f250;           // offset 0x250, size 0x4
    f32 f254;           // offset 0x254, size 0x4
    f32 f258;           // offset 0x258, size 0x4
    f32 f25C;           // offset 0x25C, size 0x4
    f32 f260;           // offset 0x260, size 0x4
    u8 pad264[8];       // offset 0x264, size 0x8
    void* p26C;         // offset 0x26C, size 0x4
    void* p270;         // offset 0x270, size 0x4
};

/**
 * @brief Resets the tracked bounds
 */
extern "C" void fn_80222E48(Unk80222B40* pObj) {
    pObj->f224 = lbl_804C2614;
    pObj->f220 = lbl_804C2614;
    pObj->f21C = lbl_804C2614;
    pObj->f230 = lbl_804C2614;
    pObj->f22C = lbl_804C2614;
    pObj->f228 = lbl_804C2614;
    pObj->f23C = lbl_804C2614;
    pObj->f238 = lbl_804C2614;
    pObj->f234 = lbl_804C2614;
    pObj->f248 = lbl_804C2614;
    pObj->f244 = lbl_804C2614;
    pObj->f240 = lbl_804C2614;
    pObj->f254 = lbl_804C2614;
    pObj->f250 = lbl_804C2614;
    pObj->f24C = lbl_804C2614;
    pObj->f260 = lbl_804C2614;
    pObj->f25C = lbl_804C2614;
    pObj->f258 = lbl_804C2614;
}

/**
 * @brief Copies a snapshot into this object
 */
extern "C" void* fn_802232BC(Unk80222B40* pObj, const void* pSrc) {
    if (pSrc == NULL) {
        pSrc = pObj->p26C;
    }

    return memcpy(pObj, pSrc, 0x274);
}

/**
 * @brief Copies this object into a snapshot
 */
extern "C" void* fn_802232D0(Unk80222B40* pObj, void* pDst) {
    if (pDst == NULL) {
        pDst = pObj->p26C;
    }

    return memcpy(pDst, pObj, 0x274);
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80223598() {}

/**
 * @brief Sets the object's velocity
 */
extern "C" void fn_80223F88(Unk80222B40* pObj, const Vec* pVec, void* pArg) {
    pObj->v1B8[0] = pVec->x;
    pObj->v1B8[1] = pVec->y;
    pObj->v1B8[2] = pVec->z;
    pObj->counter = 0;
    pObj->p1DC = pArg;
    pObj->p1D0 = NULL;

    f32 mag = PSVECMag((Vec*)pObj->v1B8);
    f32 scale = mag / lbl_804C26A0;
    pObj->f1D8 = scale;

    if (scale > lbl_804C2618) {
        pObj->f1D8 = lbl_804C2618;
    } else if (scale < lbl_804C2614) {
        pObj->f1D8 = lbl_804C2614;
    }

    if (pObj->state != 4) {
        pObj->state = 3;
    }

    pObj->flags &= ~4;
}

/**
 * @brief Tests a bit of the object's flags
 */
extern "C" void fn_80224174(Unk80222B40* pObj) {
    if ((pObj->bits >> 7) & 1) {
        fn_801BE340(pObj);
    }
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80224774() {}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_80224BA4(RP_DEBUG_STUB_2* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }

    return pObj;
}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_80224BE4(RP_DEBUG_STUB_2* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_80224C40(RP_DEBUG_STUB_2* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }

    return pObj;
}

/**
 * @brief Copies one byte
 */
extern "C" void fn_80224CD0(void* pUnused, u8* pDst, const u8* pSrc) {
    (void)pUnused;
    *pDst = *pSrc;
}

/**
 * @brief Copies one byte
 */
extern "C" void fn_80224CDC(void* pUnused, u8* pDst, const u8* pSrc) {
    (void)pUnused;
    *pDst = *pSrc;
}

/**
 * @brief Clears one byte
 */
extern "C" void fn_80224CE8(void* pUnused, void* pDst) {
    (void)pUnused;
    memset(pDst, 0, 1);
}

/**
 * @brief Releases the object's resource
 */
extern "C" void fn_802251E4(Unk80222B40* pObj) {
    fn_801BE348(pObj->p08);
    fn_801BE340(pObj->p08);
}

/**
 * @brief Unused stub
 */
extern "C" void fn_8022521C() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80225220() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80225224() {}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_80225460(RP_DEBUG_STUB_2* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_802254B8(RP_DEBUG_STUB_2* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80225514() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80225518() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_8022551C() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80225520() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80225524() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80225528() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_8022552C() {}

extern "C" void fn_80223A28(Unk80222B40* pObj, Vec* pVec, Vec* pArg, f32 a, f32 b, f32 c);

/**
 * @brief Forwards a scaled vector update to fn_80223A28
 */
extern "C" void fn_80223F7C(Unk80222B40* pObj, Vec* pArg, f32 a, f32 b, f32 c) {
    fn_80223A28(pObj, (Vec*)pObj->v1B8, pArg, a, b, c);
}

extern "C" u32 lbl_803C40F0[];

/**
 * @brief Array container as seen by this unit
 */
struct Unk24C80 {
    u16 count;    // offset 0x0, size 0x2
    u8 pad02[2];  // offset 0x2, size 0x2
    void* data;   // offset 0x4, size 0x4
    void* vtable; // offset 0x8, size 0x4
};

/**
 * @brief Constructor
 */
extern "C" Unk24C80* fn_80224C80(Unk24C80* pObj, u32 count) {
    pObj->vtable = lbl_803C40F0;
    pObj->count = count;
    pObj->data = NULL;
    void* pData = ::operator new[](count);
    pObj->data = pData;
    return pObj;
}

extern "C" void fn_80232A34(void* p);
extern "C" void* fn_801BE444(void* p);
extern "C" void* fn_801BD510(void* p);
extern "C" u32 lbl_803C4108[];

/**
 * @brief Object as seen by fn_802253F4
 */
struct Unk253F4 {
    void* vtable; // offset 0x0, size 0x4
    u8 pad04[4];  // offset 0x4, size 0x4
    void* p08;    // offset 0x8, size 0x4
    void* p0C;    // offset 0xC, size 0x4
};

/**
 * @brief Constructor
 */
extern "C" Unk253F4* fn_802253F4(Unk253F4* pObj) {
    fn_80232A34(pObj);
    pObj->vtable = lbl_803C4108;

    void* p = ::operator new(0x44);
    if (p != NULL) {
        p = fn_801BE444(p);
    }
    pObj->p08 = p;

    void* q = ::operator new(0x180);
    if (q != NULL) {
        q = fn_801BD510(q);
    }
    pObj->p0C = q;

    return pObj;
}

extern "C" const f32 lbl_804C26C0;
extern "C" const f32 lbl_804C26C4;
extern "C" const f32 lbl_804C26C8;
extern "C" const f32 lbl_804C26CC;
extern "C" const f32 lbl_804C26D0;
extern "C" const f32 lbl_804C26D4;
extern "C" const f32 lbl_804C26D8;
extern "C" const f32 lbl_804C26DC;

/**
 * @brief Tests whether a position is inside the play field
 */
extern "C" int fn_80224CF8(Unk80222B40* pObj, const Vec* pVec) {
    if (pObj->p10 != NULL) {
        return 0;
    }

    if (pVec->z >= lbl_804C26C0) {
        return 0;
    }
    if (pVec->z <= lbl_804C26C4) {
        return 0;
    }
    if (pVec->y <= lbl_804C26C8) {
        return 0;
    }
    if (pVec->y >= lbl_804C26CC) {
        return 0;
    }
    if (pVec->x >= lbl_804C26D0) {
        return 0;
    }
    if (pVec->x <= lbl_804C26D4) {
        return 0;
    }
    if (pVec->x >= lbl_804C26D8) {
        if (pVec->x <= lbl_804C26DC) {
            return 0;
        }
    }
    return 1;
}

/**
 * @brief Plays the transition sound for the current state
 *
 * @param pObj Object
 * @param pArg Argument of the sound command
 * @param pArg2 Argument of the sound command
 */
extern "C" void fn_80223114(Unk80222B40* pObj, void* pArg, void* pArg2) {
    u8* pMgr = lbl_804BF768;

    if (*(s32*)(*(u8**)(pMgr + 0x2C) + 0x14) == 1) {
        return;
    }

    u8* pSub = *(u8**)(pMgr + 0x14);

    if (*(s32*)(pSub + 0x20) != 0) {
        Vec v;

        fn_80231B58(pSub, pArg2, (u8*)pObj + 8, &v);
        fn_8022A614(*(void**)((u8*)pObj + 0x1B4), pArg, pArg2, pObj->f1D8,
                    v.x);
    } else {
        Vec v;

        fn_80231B58(pSub, NULL, (u8*)pObj + 8, &v);
        fn_8022A614(*(void**)((u8*)pObj + 0x1B4), pArg, pArg2, pObj->f1D8,
                    v.x);
    }
}

/**
 * @brief Draws the object's simple shadow
 *
 * @param pObj Object
 */
extern "C" void fn_802231CC(Unk80222B40* pObj) {
    if ((pObj->bits >> 7) & 1) {
        void* pTransform = pObj->p04->v14(0);

        nw4r::math::VEC3 pos;
        f32 z = *(f32*)((u8*)pTransform + 0x2C);
        pos.x = *(f32*)((u8*)pTransform + 0xC);
        pos.y = lbl_804C263C;
        pos.z = z;

        nw4r::math::MTX33 mtx;
        mtx._00 = lbl_804A4794.x;
        mtx._01 = lbl_804A4794.y;
        mtx._02 = lbl_804A4794.z;
        mtx._10 = lbl_804A477C.x;
        mtx._11 = lbl_804A477C.y;
        mtx._12 = lbl_804A477C.z;
        mtx._20 = lbl_804A4788.x;
        mtx._21 = lbl_804A4788.y;
        mtx._22 = lbl_804A4788.z;

        f32 scale = lbl_804C2648 * *(f32*)((u8*)pObj->p208 + 0xC) *
                    lbl_804C2644;
        pObj->p1D4->draw(pos, mtx, lbl_804C2640, scale);
    }
}

/**
 * @brief Folds this frame's velocity into the tracked position and bounds
 *
 * @param pObj Object
 */
extern "C" void fn_80222D6C(Unk80222B40* pObj) {
    pObj->x += pObj->f21C + pObj->f228;
    pObj->y += pObj->f220 + pObj->f22C;
    pObj->z += pObj->f224 + pObj->f230;
    pObj->v1B8[0] += pObj->f234 + pObj->f240;
    pObj->v1B8[1] += pObj->f238 + pObj->f244;
    pObj->v1B8[2] += pObj->f23C + pObj->f248;
    pObj->v20C[0] += pObj->f24C + pObj->f258;
    pObj->v20C[1] += pObj->f250 + pObj->f25C;
    pObj->v20C[2] += pObj->f254 + pObj->f260;
}

extern "C" void fn_8022359C(Unk80222B40* pObj, s32 arg);

/**
 * @brief Saves a snapshot, steps the object and restores it
 *
 * @param pObj Object
 * @param count Number of steps
 * @param pPos Output position
 * @param pVec Output velocity
 */
extern "C" void fn_802233D8(Unk80222B40* pObj, s32 count, Vec* pPos, Vec* pVec) {
    void* p = pObj->p270;
    if (p == NULL) {
        p = pObj->p26C;
    }
    memcpy(p, pObj, 0x274);

    while (--count >= 0) {
        fn_8022359C(pObj, 0);
    }

    if (pPos != NULL) {
        pPos->x = pObj->x;
        pPos->y = pObj->y;
        pPos->z = pObj->z;
    }

    if (pVec != NULL) {
        pVec->x = pObj->v1B8[0];
        pVec->y = pObj->v1B8[1];
        pVec->z = pObj->v1B8[2];
    }

    void* q = pObj->p270;
    if (q == NULL) {
        q = pObj->p26C;
    }
    memcpy(pObj, q, 0x274);
}

/**
 * @brief Sets the object's velocity and starts its fall
 *
 * @param pObj Object
 * @param pVec Velocity
 * @param pArg Argument of the fall
 */
extern "C" void fn_80224030(Unk80222B40* pObj, const Vec* pVec, void* pArg) {
    pObj->v1B8[0] = pVec->x;
    pObj->v1B8[1] = pVec->y;
    pObj->v1B8[2] = pVec->z;
    pObj->counter = 0;
    pObj->p1DC = pArg;
    pObj->p1D0 = NULL;

    f32 scale = PSVECMag((Vec*)pObj->v1B8) / lbl_804C26A0;
    pObj->f1D8 = scale;

    if (scale > lbl_804C2618) {
        pObj->f1D8 = lbl_804C2618;
    } else if (scale < lbl_804C2614) {
        pObj->f1D8 = lbl_804C2614;
    }

    pObj->state = 2;
}

