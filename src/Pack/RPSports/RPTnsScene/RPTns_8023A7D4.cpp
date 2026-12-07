#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <cstring>

struct Unk8023A7D4;

extern "C" {
// Extern Functions
void __ct__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pStub);
void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pStub, int flags);
void fn_80218998(void* pArg);
void fn_80218AE4(void* pArg);
void fn_80218C28(void* pArg);
void fn_801BE340(void* pArg);
void fn_801BE348(void* pArg);

// Extern Data
extern u8 lbl_803C4990[];      // Virtual function table
extern f32 lbl_804A60F0[3];     // Vector used by this unit
extern const f32 lbl_804C2BB8;  // 0.0
extern const f32 lbl_804C2C30;
extern const f32 lbl_804C2C34;
extern const f32 lbl_804C2C38;
extern const f32 lbl_804C2C3C;
extern const f32 lbl_804C2C80;
extern const f32 lbl_804C2BFC;
extern const f32 lbl_804C2BC4;
extern const f32 lbl_804C2BE8;
extern void* lbl_804BF768;

// Extern Functions
void fn_801BC564(void* p1, void* p2, void* p3, f32* p4);
int fn_801BC418(void* p1, void* p2);
void fn_8023A7D4(Unk8023A7D4* pSelf, f32 a, f32 b, f32 c, f32* p4, void* p5);
}

/**
 * @brief Tennis scene effect, as seen by this unit
 */
struct Unk8023A7D4 {
    void** vtable;    // at 0x0
    u8* p04;          // at 0x4
    f32 unk08;        // at 0x8
    f32 unk0C;        // at 0xC
    f32 unk10;        // at 0x10
    f32 vec14[3];     // at 0x14
    f32 vec20[3];     // at 0x20
    f32 mtx2C[8];     // at 0x2C
    f32 unk4C;        // at 0x4C
    f32 vec50[3];     // at 0x50
    f32 unk5C;        // at 0x5C
    f32 unk60;        // at 0x60
    f32 unk64;        // at 0x64
    f32 unk68;        // at 0x68
    f32 unk6C;        // at 0x6C
    f32 unk70;        // at 0x70
    f32 unk74;        // at 0x74
    f32 unk78;        // at 0x78
    f32 unk7C;        // at 0x7C
    f32 unk80;        // at 0x80
    f32 unk84;        // at 0x84
    f32 unk88;        // at 0x88
    f32 unk8C;        // at 0x8C
    f32 unk90;        // at 0x90
    f32 unk94;        // at 0x94
    f32 unk98;        // at 0x98
    f32 unk9C;        // at 0x9C
    f32 unkA0;        // at 0xA0
    u8 pad_A4[0x230];  // at 0xA4
    void* p2D4;       // at 0x2D4
    void* p2D8;       // at 0x2D8
    u8 pad_2DC[0xC];  // at 0x2DC
    f32 unk2E8;       // at 0x2E8
    u8 pad_2EC[0xC];  // at 0x2EC
    s32 unk2F8;       // at 0x2F8
    u8 pad_2FC[0x5C]; // at 0x2FC
    u8* p358;         // at 0x358
};

extern "C" Unk8023A7D4* fn_8023B9E8(Unk8023A7D4* pSelf) {
    __ct__15RP_DEBUG_STUB_2Fv((RP_DEBUG_STUB_2*)pSelf);
    pSelf->vtable = (void**)lbl_803C4990;
    f32 zero = lbl_804C2BB8;
    pSelf->unk5C = zero;
    pSelf->unk60 = zero;
    pSelf->unk64 = zero;
    pSelf->unk68 = zero;
    pSelf->unk6C = zero;
    pSelf->unk70 = zero;
    pSelf->unk74 = zero;
    pSelf->unk78 = zero;
    pSelf->unk7C = zero;
    pSelf->unk80 = zero;
    pSelf->unk84 = zero;
    pSelf->unk88 = zero;
    pSelf->unk8C = zero;
    pSelf->unk90 = zero;
    pSelf->unk94 = zero;
    pSelf->unk98 = zero;
    pSelf->unk9C = zero;
    pSelf->unkA0 = zero;
    pSelf->p04 = NULL;

    return pSelf;
}

extern "C" Unk8023A7D4* fn_8023BA78(Unk8023A7D4* pSelf, int flags) {
    if (pSelf != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv((RP_DEBUG_STUB_2*)pSelf, 0);
        if (flags > 0) {
            ::operator delete(pSelf);
        }
    }
    return pSelf;
}

extern "C" Unk8023A7D4* fn_8023BAD0(Unk8023A7D4* pSelf, int flags) {
    if (pSelf != NULL) {
        if (pSelf != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv((RP_DEBUG_STUB_2*)pSelf, 0);
        }
        if (flags > 0) {
            ::operator delete(pSelf);
        }
    }
    return pSelf;
}

extern "C" Unk8023A7D4* fn_8023BB2C(Unk8023A7D4* pSelf, int flags) {
    if (pSelf != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv((RP_DEBUG_STUB_2*)pSelf, 0);
        if (flags > 0) {
            ::operator delete(pSelf);
        }
    }
    return pSelf;
}

extern "C" int fn_8023BB84(Unk8023A7D4* pSelf, f32* pValue) {
    return pSelf->unk4C > *pValue;
}

extern "C" void fn_8023BB9C(Unk8023A7D4* pSelf) {
    if (pSelf->unk2F8 <= 0) {
        pSelf->unk2E8 = lbl_804C2C30;
    } else {
        pSelf->unk2E8 = lbl_804C2C34;
    }
    pSelf->unk2E8 *= *(f32*)(pSelf->p04 + 0x88);
}

extern "C" void fn_8023BBD4(void* pArg) {
    fn_80218998(pArg);
}

extern "C" void fn_8023BBD8(void* pArg) {
    fn_80218998(pArg);
}

extern "C" void fn_8023BBDC(Unk8023A7D4* pSelf) {
    memcpy(pSelf, pSelf->p358, 0x35C);
}

extern "C" void fn_8023BBE8(Unk8023A7D4* pSelf) {
    memcpy(pSelf->p358, pSelf, 0x35C);
}

class UnkVt8023BBF8 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(int arg);
};

extern "C" void fn_8023BBF8(UnkVt8023BBF8* pObj) {
    pObj->v7(1);
}

/**
 * @brief One entry of the trail array reset by fn_8023BC0C
 */
struct Unk8023BC0C_Entry {
    f32 x;    // at 0x0
    f32 y;    // at 0x4
    f32 z;    // at 0x8
    f32 w;    // at 0xC
    s32 type; // at 0x10
};

/**
 * @brief Trail array view of the object, as seen by fn_8023BC0C
 */
struct Unk8023BC0C_View {
    u8 pad_00[0x58];              // at 0x0
    Unk8023BC0C_Entry entries[32]; // at 0x58
    void* p2D8;                  // at 0x2D8
};

extern "C" void fn_8023BC0C(Unk8023A7D4* pSelf) {
    fn_80218AE4(pSelf);
    f32 x = lbl_804A60F0[0];
    pSelf->unk08 = x;
    pSelf->unk0C = lbl_804A60F0[1];
    pSelf->unk10 = lbl_804A60F0[2];
    if (*(s32*)(*(u8**)(pSelf->p04 + 0x38) + 0x14) != 0) {
        pSelf->unk08 = -x;
    }
    pSelf->unk4C = pSelf->unk08;
    pSelf->vec50[0] = pSelf->unk0C;
    pSelf->vec50[1] = pSelf->unk10;
    Unk8023BC0C_View* pView = (Unk8023BC0C_View*)pSelf;
    Unk8023BC0C_Entry* pEntry = &pView->entries[31];
    do {
        pEntry->x = pSelf->unk08;
        pEntry->y = pSelf->unk0C;
        pEntry->z = pSelf->unk10;
        pEntry->w = lbl_804C2C34;
        pEntry->type = 3;
    } while (--pEntry >= pView->entries);
    pView->p2D8 = pView->entries;
}

extern "C" void fn_8023BCCC(void* pArg) {
    fn_80218C28(pArg);
}

extern "C" Unk8023A7D4* fn_8023BD18(Unk8023A7D4* pSelf, int flags) {
    if (pSelf != NULL) {
        if (pSelf != NULL) {
            if (pSelf != NULL) {
                __dt__15RP_DEBUG_STUB_2Fv((RP_DEBUG_STUB_2*)pSelf, 0);
            }
        }
        if (flags > 0) {
            ::operator delete(pSelf);
        }
    }
    return pSelf;
}

extern "C" void fn_8023BD78(void) {
    lbl_804A60F0[0] = lbl_804C2C38;
    lbl_804A60F0[1] = lbl_804C2C34;
    lbl_804A60F0[2] = lbl_804C2C3C;
}

extern "C" void fn_8023C4B8(Unk8023A7D4* pSelf) {
    fn_801BE340(*(void**)((u8*)pSelf + 0x8));
}

extern "C" void fn_8023C4C0(Unk8023A7D4* pSelf) {
    fn_801BE348(*(void**)((u8*)pSelf + 0x8));
}

extern "C" void fn_8023C74C(Unk8023A7D4* pSelf) {
    *(f32*)((u8*)pSelf + 0x18) = lbl_804C2C80 * *(f32*)((u8*)pSelf + 0x18);
}

extern "C" void* fn_8023C6F0(void* pSelf, int flags) {
    if (pSelf != NULL) {
        if (pSelf != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv((RP_DEBUG_STUB_2*)pSelf, 0);
        }
        if (flags > 0) {
            ::operator delete(pSelf);
        }
    }
    return pSelf;
}

/**
 * @brief Object with a vtable and a type-dependent value, as seen by this unit
 */
struct Unk8023C65C {
    void** vtable; // at 0x0
    u8 pad_04[0x4]; // at 0x4
    s32 unk08;     // at 0x8
    f32 unk0C;     // at 0xC
};

extern "C" void fn_80232A34(void* pArg);
extern u8 lbl_803C49F8[];
extern const f32 lbl_804C2C44;
extern const f32 lbl_804C2C74;
extern const f32 lbl_804C2C78;

extern "C" Unk8023C65C* fn_8023C65C(Unk8023C65C* pSelf, int type) {
    fn_80232A34(pSelf);
    pSelf->vtable = (void**)lbl_803C49F8;
    pSelf->unk08 = 0;
    switch (type) {
    case 0:
        pSelf->unk0C = lbl_804C2C44;
        break;
    case 1:
        pSelf->unk0C = lbl_804C2C74;
        break;
    case 2:
        pSelf->unk0C = lbl_804C2C78;
        break;
    }
    return pSelf;
}

extern "C" void fn_80218D2C(void* pArg);
extern u8 lbl_803C49A0[];

extern "C" Unk8023A7D4* fn_8023BCD0(Unk8023A7D4* pSelf) {
    fn_80218D2C(pSelf);
    pSelf->vtable = (void**)lbl_803C49A0;
    pSelf->p358 = (u8*)::operator new[](0xD70);
    return pSelf;
}

// Released functions: stubs kept so the unit builds; see the attempts directory.

struct Unk8023A7D4Node;

/**
 * @brief List walked by this unit, including its cursor
 */
struct Unk8023A7D4List {
    u8 pad_00[0xC];     // at 0x0
    void* pHead;        // at 0xC
    u8 pad_10[0x10];    // at 0x10
    void* pCursor_0x20; // at 0x20
    void* pCursor_0x24; // at 0x24
};

/**
 * @brief Node of the list walked by this unit
 */
struct Unk8023A7D4Node {
    u8 pad_00[0x20]; // at 0x0
    void* pObj_0x20; // at 0x20
};

/**
 * @brief Object holding the list
 */
struct Unk8023A7D4Holder {
    u8 pad_00[0xC];           // at 0x0
    Unk8023A7D4List* pList;   // at 0xC
};

/**
 * @brief Object operated on by the list walkers below
 */
struct Unk8023A7D4Walker {
    u8 pad_00[0x8];               // at 0x0
    Unk8023A7D4Holder* pHolder;   // at 0x8
};

/**
 * @brief Advances the cursor of the list and returns the next node
 *
 * @param pList List
 */
static inline Unk8023A7D4Node* cursorNext(Unk8023A7D4List* pList) {
    void* pLink = pList->pCursor_0x24;

    if (pLink == NULL) {
        return NULL;
    }

    pList->pCursor_0x20 = pLink;
    pList->pCursor_0x24 = *(void**)((u8*)pLink + 0x4);

    return *(Unk8023A7D4Node**)*(void**)pLink;
}

extern "C" void fn_8023CCDC(Unk8023A7D4Walker* pObj) {
    Unk8023A7D4List* pList = pObj->pHolder->pList;
    Unk8023A7D4Node* pNode;

    pList->pCursor_0x20 = NULL;
    pList->pCursor_0x24 = pList->pHead;

    while ((pNode = cursorNext(pObj->pHolder->pList)) != NULL) {
        fn_801BE340(pNode->pObj_0x20);
    }
}

extern "C" void fn_8023DE04(void* pNode, void* p4, void* p5);

extern "C" void fn_8023CC3C(Unk8023A7D4Walker* pObj, void* p4, void* p5) {
    Unk8023A7D4List* pList = pObj->pHolder->pList;
    Unk8023A7D4Node* pNode;

    pList->pCursor_0x20 = NULL;
    pList->pCursor_0x24 = pList->pHead;

    while ((pNode = cursorNext(pObj->pHolder->pList)) != NULL) {
        fn_8023DE04(pNode, p4, p5);
    }
}

extern "C" void fn_8023A7D4(Unk8023A7D4*, f32, f32, f32, f32*, void*) {
}

extern "C" void fn_8023AE4C() {
}

// Extern Functions
extern "C" void fn_801BE004(void* pMtx, void* pPos, void* pBasis, void* pScale);

// Extern Data
extern u8 lbl_804C2BA0[4];
extern u8 lbl_804C2BA4[4];
extern const f32 lbl_804C2BEC;
extern const f64 lbl_804C2BD0;

/**
 * @brief Draws the blended display list of this unit
 */
extern "C" void fn_8023B1F0(u8* pSelf, void* pList, u32 size) {
    struct {
        GXColor color; // at 0x0
        f32 vec[3];    // at 0x4
        f32 mtx[12]; // at 0x14
    } local;
    f32 scale;
    f32 inv;
    f32 alpha;

    if (*(s32*)(pSelf + 8) != 1) {
        return;
    }

    scale = *(f32*)(pSelf + 0xC);
    inv = lbl_804C2BEC - scale;

    local.color.r = lbl_804C2BA0[0] * scale + lbl_804C2BA4[0] * inv;
    local.color.g = lbl_804C2BA0[1] * scale + lbl_804C2BA4[1] * inv;
    local.color.b = lbl_804C2BA0[2] * scale + lbl_804C2BA4[2] * inv;
    alpha = lbl_804C2BA0[3] * scale + lbl_804C2BA4[3] * inv;
    local.color.a = alpha * *(f32*)(pSelf + 0x10);

    local.vec[0] = lbl_804C2BFC;
    local.vec[1] = lbl_804C2BFC;
    local.vec[2] = lbl_804C2BFC;

    fn_801BE004(local.mtx, pSelf + 0x14, pSelf + 0x2C, local.vec);
    PSMTXConcat((const f32 (*)[4])fn_801BD5DC(), (f32 (*)[4])local.mtx,
                (f32 (*)[4])local.mtx);
    GXLoadPosMtxImm((const f32 (*)[4])local.mtx, 0);
    GXLoadNrmMtxImm((const f32 (*)[4])local.mtx, 0);
    GXSetChanMatColor(GX_COLOR0A0, local.color);
    GXCallDisplayList(pList, size);
}

/**
 * @brief Draws the blended display list of this unit
 */
extern "C" void fn_8023B3A8(Unk8023A7D4* pSelf, void* pList, u32 size) {
    GXColor color;
    f32 vec[3];
    f32 mtx[12];
    f32 scale;
    f32 inv;

    if (*(s32*)&pSelf->unk08 != 0) {
        return;
    }

    scale = pSelf->unk0C;
    inv = lbl_804C2BEC - scale;

    color.r = lbl_804C2BA0[0] * scale + lbl_804C2BA4[0] * inv;
    color.g = lbl_804C2BA0[1] * scale + lbl_804C2BA4[1] * inv;
    color.b = lbl_804C2BA0[2] * scale + lbl_804C2BA4[2] * inv;
    color.a = 0;

    vec[0] = lbl_804C2BFC;
    vec[1] = lbl_804C2BFC;
    vec[2] = lbl_804C2BFC;

    fn_801BE004(mtx, pSelf->vec14, pSelf->mtx2C, vec);
    PSMTXConcat((const f32 (*)[4])fn_801BD5DC(), (f32 (*)[4])mtx,
                (f32 (*)[4])mtx);
    GXLoadPosMtxImm((const f32 (*)[4])mtx, 0);
    GXLoadNrmMtxImm((const f32 (*)[4])mtx, 0);
    GXSetChanMatColor(GX_COLOR0A0, color);
    GXCallDisplayList(pList, size);
}

//! Three-component float vector
struct UnkVec3 {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

// Extern Functions
extern "C" f32 FrSqrt__Q24nw4r4mathFf(f32 x);
extern "C" int fn_801BE1A8(UnkVec3* pDst, UnkVec3* pSrc);

extern "C" void fn_8023B52C() {
}

extern "C" void fn_8023B7F0(Unk8023A7D4* pSelf) {
    if (*(s32*)&pSelf->unk08 != 1) {
        return;
    }

    struct {
        f32 vec[3];   // at 0x0
        f32 pad;      // at 0xC
        u8 buf[0x14]; // at 0x10
        f32 out;      // at 0x24
    } local;
    u8* pObj = (u8*)lbl_804BF768;
    void* pModel = *(void**)(*(u8**)(*(u8**)(pObj + 0x28) + 0x34) + 0xC);

    local.vec[0] = lbl_804C2BFC;
    local.vec[1] = lbl_804C2BFC;
    local.vec[2] = lbl_804C2BFC;

    fn_801BC564(pModel, pSelf->vec14, pSelf->mtx2C, local.vec);

    while (fn_801BC418(pModel, local.buf)) {
        ((void (*)(Unk8023A7D4*, f32, f32, f32, f32*, void*))fn_8023A7D4)(
            pSelf, *(f32*)(local.buf + 0xC), lbl_804C2BC4, lbl_804C2BE8,
            &local.out, local.buf);
    }
}

// Extern Functions
extern "C" void fn_801BD990(nw4r::math::VEC3* pOut, f32* pA, f32* pB);
extern "C" void fn_801BDDE0(f32* pOut, f32* pA, nw4r::math::MTX34* pB);

// Extern Data
extern const f32 lbl_804C2C20;
extern const f32 lbl_804C2C24;
extern const f32 lbl_804C2C28;

extern "C" void fn_8023B894(Unk8023A7D4* pSelf) {
    if (*(s32*)&pSelf->unk08 != 1) {
        return;
    }

    f32 scale = lbl_804C2C20;
    pSelf->vec20[0] *= scale;
    pSelf->vec20[1] *= scale;
    pSelf->vec20[2] *= scale;
    pSelf->vec50[0] *= scale;
    pSelf->vec50[1] *= scale;
    pSelf->vec50[2] *= scale;
    pSelf->vec20[1] += lbl_804C2C24;
    pSelf->vec14[0] += pSelf->vec20[0];
    pSelf->vec14[1] += pSelf->vec20[1];
    pSelf->vec14[2] += pSelf->vec20[2];

    f32 mag = PSVECMag((Vec*)pSelf->vec50);
    if (mag > lbl_804C2BB8) {
        nw4r::math::VEC3 axis;
        nw4r::math::MTX34 mtx;
        fn_801BD990(&axis, pSelf->mtx2C, pSelf->vec50);
        MTX34RotAxisFIdx(&mtx, &axis, lbl_804C2C28 * mag);
        fn_801BDDE0(pSelf->mtx2C, pSelf->mtx2C, &mtx);
    }

    f32 zero = lbl_804C2BB8;
    pSelf->unk64 = zero;
    pSelf->unk60 = zero;
    pSelf->unk5C = zero;
    pSelf->unk70 = zero;
    pSelf->unk6C = zero;
    pSelf->unk68 = zero;
    pSelf->unk7C = zero;
    pSelf->unk78 = zero;
    pSelf->unk74 = zero;
    pSelf->unk88 = zero;
    pSelf->unk84 = zero;
    pSelf->unk80 = zero;
    pSelf->unk94 = zero;
    pSelf->unk90 = zero;
    pSelf->unk8C = zero;
    pSelf->unkA0 = zero;
    pSelf->unk9C = zero;
    pSelf->unk98 = zero;
}

// Extern Functions
extern "C" f32 FrSqrt__Q24nw4r4mathFf(f32 x);
extern "C" int fn_801BE1A8(UnkVec3* pDst, UnkVec3* pSrc);

// Extern Data
extern const f32 lbl_804C2C40;
extern const f32 lbl_804C2C48;
extern f32 lbl_804A4794[3];

/**
 * @brief Tests two positions and builds the horizontal vector between them
 */
extern "C" bool fn_8023BD9C(void* pUnused, UnkVec3* pA, UnkVec3* pB, f32 range,
                            UnkVec3* pOut, f32* pDist) {
    (void)pUnused;
    UnkVec3 delta;
    f32 len2;
    f32 dist;

    delta.y = pB->y - pA->y;
    delta.x = pB->x - pA->x;
    delta.z = pB->z - pA->z;

    if (delta.y >= lbl_804C2C40 + range) {
        return false;
    }

    dist = lbl_804C2C44;
    len2 = delta.x * delta.x + delta.z * delta.z;
    if (len2 > dist) {
        dist = len2 * FrSqrt__Q24nw4r4mathFf(len2);
    }

    if (dist >= lbl_804C2C48 + range) {
        return false;
    }

    pOut->x = delta.x;
    pOut->y = lbl_804C2C44;
    pOut->z = delta.z;

    if (fn_801BE1A8(pOut, pOut) == 0) {
        pOut->x = lbl_804A4794[0];
        pOut->y = lbl_804A4794[1];
        pOut->z = lbl_804A4794[2];
    }

    *pDist = lbl_804C2C48 + range - dist;
    return true;
}

// Extern Data
extern const f32 lbl_804C2C4C;
extern const f32 lbl_804C2C50;
extern const f32 lbl_804C2C54;
extern const f32 lbl_804C2C58;
extern const f32 lbl_804C2C5C;
extern f32 lbl_804A4788[3];

/**
 * @brief Tests a position against a capsule and builds the contact vector
 */
extern "C" void fn_8023BEF4() {
}

extern "C" void fn_8023C0F8() {
}

extern "C" void fn_8023C1C8() {
}

//! Animation manager with the virtual interface used below
struct Unk8023C4C8Anm {
    u8 pad_00[0x68]; // at 0x0

    virtual void v08();
    virtual void v0C();
    virtual void v10(s32 arg0, s32 arg1, u16 id, const char* pName, s32 arg4);
};

// Extern Functions
extern "C" void* fn_801BE444(void* pObj);
extern "C" void fn_801BE3CC(void* pObj, u16 id, const char* pName, s32 arg3,
                            s32 arg4, s32 arg5, s32 arg6);
extern "C" void CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(
    void* pAnm, s32 arg1, u16 arg2);
extern "C" void* getFile__20RPUtlGameResourceMgrFPCcUl(void* pMgr,
                                                       const char* pName,
                                                       u32 size);
extern "C" void* CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(
    void* pMgr, s32 type, void* pData, u32 arg3);

// Extern Data
extern void* lbl_804BF770;
extern u8 lbl_8038BA10[];
extern void* spInstance__20RPUtlGameResourceMgr;
extern void* spCurrent__20RPGrpModelResManager;

/**
 * @brief Creates the resources of this unit's animated object
 */
extern "C" void fn_8023C4C8(void* pSelf) {
    u8* p = (u8*)pSelf;
    u8* pName;
    u8* pObj;
    Unk8023C4C8Anm* pAnm;
    s32 handle;
    void* pMgr;
    void* pRes;

    switch (*(s32*)((u8*)lbl_804BF770 + 0x20)) {
    case 1:
        *(s32*)(p + 0x10) = 1;
        pName = lbl_8038BA10;
        break;
    case 0:
        *(s32*)(p + 0x10) = 0;
        pName = lbl_8038BA10 + 0x16;
        break;
    }

    pMgr = spCurrent__20RPGrpModelResManager;
    pRes = spInstance__20RPUtlGameResourceMgr;

    void* pFile = getFile__20RPUtlGameResourceMgrFPCcUl(pRes, (const char*)pName, 2);
    CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(pMgr, 0xC,
                                                                        pFile, 0);

    handle = (s32)CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(
        pMgr, 0xC,
        getFile__20RPUtlGameResourceMgrFPCcUl(pRes, (const char*)(lbl_8038BA10 + 0x2C),
                                              2),
        0);
    pObj = (u8*)::operator new(0x44);
    if (pObj != NULL) {
        pObj = (u8*)fn_801BE444(pObj);
    }
    *(u8**)(p + 8) = pObj;

    fn_801BE3CC(pObj, (u16)handle, (const char*)(lbl_8038BA10 + 0x40), 2, -1, 0,
                0);

    *(f32*)(*(u8**)(p + 8) + 8) = *(f32*)(p + 0xC);
    pAnm = (Unk8023C4C8Anm*)*(u8**)(*(u8**)(*(u8**)(p + 8) + 4) + 0x2C);

    CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(pAnm, 0, 2);
    pAnm->v10(0, 0, (u16)handle, (const char*)(lbl_8038BA10 + 0x4A), 0);
    pAnm->v10(0, 1, (u16)handle, (const char*)(lbl_8038BA10 + 0x59), 0);
}

extern "C" void fn_8023C760() {
}

extern "C" void fn_8023CD60() {
}
