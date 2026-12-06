#include <Pack/types_pack.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <nw4r/math.h>
#include <revolution/MTX.h>

extern "C" {
// Extern Functions
void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pObj, s32 freeFlag);

void __ct__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pObj);
f32 FrSqrt__Q24nw4r4mathFf(f32 x);
f64 acos(f64 x);
f64 asin(f64 x);
void* fn_801BE9BC(void* pMem);

// Extern Data
extern s32 sTVMode__Q23EGG6Screen;
extern u16 sTVModeWidths__Q23EGG6Screen[4];

extern const f32 lbl_804C2780;
extern const f32 lbl_804C2784;
extern const f32 lbl_804C2794;
extern const f32 lbl_804C27A0;
extern const f32 lbl_804C27A4;
extern const f32 lbl_804C2788;
extern const f32 lbl_804C2798;
extern const f32 lbl_804C279C;
extern const f32 lbl_804C27D8;
extern const f32 lbl_804C27DC;
extern const f32 lbl_804C27F8;
extern void* lbl_803C42A8[];
extern void* lbl_803C42E0[];
extern Vec lbl_804A4770;
extern u32 lbl_804A47AC[];
}

/**
 * @brief 12-byte union that forces struct copies to use lwz/stw
 */
union U12 {
    struct {
        f32 x, y, z;
    };
    f32 m[3];
    u32 w[3];
};

/**
 * @brief Object operated on by this unit
 */
struct Unk802281FC {
    void* pVtable;         // offset 0x0, size 0x4
    void* pOwner;          // offset 0x4, size 0x4
    nw4r::math::VEC3 vec08; // offset 0x8, size 0xC
    u32 field_0x14;         // offset 0x14, size 0x4
    u32 field_0x18;         // offset 0x18, size 0x4
    u32 field_0x1C;         // offset 0x1C, size 0x4
    u32 field_0x20;         // offset 0x20, size 0x4
    u32 field_0x24;         // offset 0x24, size 0x4
    u32 field_0x28;         // offset 0x28, size 0x4
    u32 field_0x2C;         // offset 0x2C, size 0x4
    u32 field_0x30;         // offset 0x30, size 0x4
    s32 field_0x34;         // offset 0x34, size 0x4
    union {
        s32 i; // offset 0x38, size 0x4
        f32 f;
    } field_0x38;
    f32 field_0x3C; // offset 0x3C, size 0x4
    f32 field_0x40; // offset 0x40, size 0x4
    f32 field_0x44; // offset 0x44, size 0x4
    f32 field_0x48; // offset 0x48, size 0x4
    f32 field_0x4C; // offset 0x4C, size 0x4
    f32 field_0x50; // offset 0x50, size 0x4
    f32 field_0x54; // offset 0x54, size 0x4
    f32 field_0x58; // offset 0x58, size 0x4
    f32 field_0x5C; // offset 0x5C, size 0x4
    void* field_0x60; // offset 0x60, size 0x4
    void* field_0x64; // offset 0x64, size 0x4
    void* field_0x68; // offset 0x68, size 0x4
    void* field_0x6C; // offset 0x6C, size 0x4
    s32 field_0x70;   // offset 0x70, size 0x4
    s32 field_0x74;   // offset 0x74, size 0x4
    f32 field_0x78;   // offset 0x78, size 0x4
    f32 field_0x7C;   // offset 0x7C, size 0x4
    f32 field_0x80;   // offset 0x80, size 0x4
    f32 field_0x84;   // offset 0x84, size 0x4
    f32 field_0x88;   // offset 0x88, size 0x4
    f32 field_0x8C;   // offset 0x8C, size 0x4
};

/**
 * @brief Object with a virtual function table
 */
class Unk802281FCVt {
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
};

// Forward declarations

/**
 * @brief Float view of the direction fields of the object
 */
struct Unk802283D4View {
    u8 pad_00[0x2C];   // offset 0x0, size 0x2C
    f32 field_0x2C;    // offset 0x2C, size 0x4
    f32 field_0x30;    // offset 0x30, size 0x4
    f32 field_0x34;    // offset 0x34, size 0x4
};

/**
 * @brief Virtual function thunk
 *
 * @param pObj Object
 */
extern "C" void fn_80228518(Unk802281FCVt* pObj) {
    pObj->v5();
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80228528() {}

/**
 * @brief Virtual function thunk
 *
 * @param pObj Object
 */
extern "C" void fn_8022852C(Unk802281FCVt* pObj) {
    pObj->v1();
}

/**
 * @brief Unused stub
 */
extern "C" void fn_8022853C() {}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_8022863C(RP_DEBUG_STUB_2* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80228694() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80228698() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_8022869C() {}

/**
 * @brief Copies the object's vectors into the given outputs
 *
 * @param pObj Object
 * @param pOutPos Output position
 * @param pOutVec Output vector
 * @param pOutAngle Output angle
 */
extern "C" void fn_802286A0(Unk802281FC* pObj, Vec* pOutPos,
                            nw4r::math::MTX33* pOutMtx, f32* pOutAngle) {
    pOutPos->x = pObj->vec08.x;
    pOutPos->y = pObj->vec08.y;
    pOutPos->z = pObj->vec08.z;

    U12* pSrc = (U12*)((u8*)pObj + 0x14);
    U12* pDst = (U12*)pOutMtx;
    pDst[0] = pSrc[0];
    pDst[1] = pSrc[1];
    pDst[2] = pSrc[2];

    *pOutAngle = pObj->field_0x38.f;
}

/**
 * @brief Updates the selected index
 *
 * @param pObj Object
 * @param index New index
 * @param force Whether to apply it even when unchanged
 * @return Whether the index changed
 */
extern "C" s32 fn_802287E4(Unk802281FC* pObj, s32 index, s32 force) {
    if (force != 0 && index == pObj->field_0x34) {
        return 0;
    }

    pObj->field_0x38.i = index;
    return 1;
}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_80228D80(RP_DEBUG_STUB_2* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80229EAC() {}

/**
 * @brief Virtual function thunk
 *
 * @param pObj Object
 * @param arg Argument
 */
extern "C" void fn_8022A740(Unk802281FCVt* pObj, u32 arg) {
    (void)arg;
    pObj->v16();
}

/**
 * @brief Constructs the object and initialises its transform
 *
 * @param pObj Object
 * @return Object
 */
extern "C" Unk802281FC* fn_80228540(Unk802281FC* pObj) {
    __ct__15RP_DEBUG_STUB_2Fv((RP_DEBUG_STUB_2*)pObj);

    pObj->pVtable = (void*)lbl_803C42A8;

    pObj->vec08.x = lbl_804A4770.x;
    pObj->vec08.y = lbl_804A4770.y;
    pObj->vec08.z = lbl_804A4770.z;

    *(U12*)((u8*)pObj + 0x14) = *(U12*)&lbl_804A47AC[0];
    *(U12*)((u8*)pObj + 0x20) = *(U12*)&lbl_804A47AC[3];
    *(U12*)((u8*)pObj + 0x2C) = *(U12*)&lbl_804A47AC[6];

    *(void**)((u8*)pObj + 0x40) = &lbl_804A4770;
    pObj->pOwner = NULL;

    pObj->field_0x38.f = lbl_804C2798;
    pObj->field_0x3C = lbl_804C279C;
    pObj->field_0x44 = lbl_804A4770.x;
    pObj->field_0x48 = lbl_804A4770.y;
    pObj->field_0x4C = lbl_804A4770.z;
    pObj->field_0x50 = lbl_804A4770.x;
    pObj->field_0x54 = lbl_804A4770.y;
    pObj->field_0x58 = lbl_804A4770.z;
    pObj->field_0x5C = lbl_804C2788;

    return pObj;
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 * @return Object
 */
extern "C" void* fn_8022A0C4(Unk802281FC* pObj) {
    fn_80228540(pObj);

    pObj->field_0x74 = 0;
    pObj->pVtable = (void*)lbl_803C42E0;

    void* pMem = ::operator new(0x4C);
    if (pMem != NULL) {
        pMem = fn_801BE9BC(pMem);
    }

    pObj->field_0x60 = pMem;

    return pObj;
}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_8022A120(RP_DEBUG_STUB_2* pObj, s32 freeFlag) {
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
 * @brief Resets the state and every owned sub-object
 *
 * @param pObj Object
 */

/**
 * @brief Resets the object to its initial state
 *
 * @param pObj Object
 */
extern "C" void fn_80229FF8(Unk802281FC* pObj) {
    pObj->field_0x74 = 5;

    pObj->vec08.x = lbl_804A4770.x;
    pObj->vec08.y = lbl_804A4770.y;
    pObj->vec08.z = lbl_804A4770.z;

    U12* pDst = (U12*)((u8*)pObj + 0x14);
    U12* pSrc = (U12*)lbl_804A47AC;
    pDst[0] = pSrc[0];
    pDst[1] = pSrc[1];
    pDst[2] = pSrc[2];

    pObj->field_0x70 = 2;

    if (*(s32*)((u8*)pObj->pOwner + 0x4) == 1) {
        *(f32*)((u8*)pObj + 0x14) = lbl_804C27D8;
        *(f32*)((u8*)pObj + 0x34) = lbl_804C27D8;
    }

    pObj->field_0x78 = lbl_804C27DC;
    pObj->field_0x7C = lbl_804A4770.x;
    pObj->field_0x80 = lbl_804A4770.y;
    pObj->field_0x84 = lbl_804A4770.z;
    pObj->field_0x88 = lbl_804C27DC;
    pObj->field_0x8C = lbl_804C27DC;
}

/**
 * @brief Switches the current sub-object and notifies it
 *
 * @param pObj Object
 */
extern "C" void fn_80228A9C(Unk802281FC* pObj) {
    s32 index = pObj->field_0x38.i;
    if (index >= 0) {
        void* pCur = (void*)pObj->field_0x2C;
        pObj->field_0x34 = index;
        pObj->field_0x30 = (u32)pCur;
        pObj->field_0x2C = *(u32*)((u8*)pObj + 0xC + index * 4);

        ((Unk802281FCVt*)pCur)->v4();
        ((Unk802281FCVt*)pObj->field_0x2C)->v3();

        pObj->field_0x38.i = -1;
    }

    ((Unk802281FCVt*)pObj->field_0x2C)->v2();
}

/**
 * @brief Node of a linked list of objects with a position
 */
struct UnkA750Node {
    void** field_0x0;      // offset 0x0, size 0x4
    UnkA750Node* field_0x4; // offset 0x4, size 0x4
    u8 pad_8[0x18];
    f32 x; // offset 0x20, size 0x4
    f32 y; // offset 0x24, size 0x4
    f32 z; // offset 0x28, size 0x4
};

/**
 * @brief List holding a current node
 */
struct UnkA750List {
    u8 pad_0[0xC];
    UnkA750Node* field_0xC; // offset 0xC, size 0x4
    u8 pad_10[0x10];
    UnkA750Node* field_0x20; // offset 0x20, size 0x4
    UnkA750Node* field_0x24; // offset 0x24, size 0x4
};

/**
 * @brief Owner of the list
 */
struct UnkA750Owner {
    u8 pad_0[0xC];
    UnkA750List* field_0xC; // offset 0xC, size 0x4
};



extern "C" void fn_80228798(Unk802281FC* pObj) {
    f32 width = sTVModeWidths__Q23EGG6Screen[sTVMode__Q23EGG6Screen];

    pObj->field_0x44 = lbl_804C27A0 * width;
    pObj->field_0x40 = pObj->field_0x44;
    pObj->field_0x48 = lbl_804C27A4;
}


extern "C" void fn_801BE098(nw4r::math::MTX34* pDst, f32* pPos, f32* pRot);
extern "C" void fn_801BDF7C(nw4r::math::MTX34* pDst, nw4r::math::MTX34* pSrc);
extern "C" void fn_801BE7C0(void* pObj, nw4r::math::MTX34* pMtx, void* pArg, f32 value);
extern "C" u32 fn_801BE574(void* pObj, s32 arg1, s32 arg2);

extern "C" bool fn_8022870C(Unk802281FC* pObj, void* pArg, f32 value) {
    u8* pUnk = (u8*)pObj->field_0x2C;

    nw4r::math::MTX34 mtx1;
    nw4r::math::MTX34 mtx2;
    fn_801BE098(&mtx1, (f32*)(pUnk + 0x8), (f32*)(pUnk + 0x14));
    fn_801BDF7C(&mtx2, &mtx1);

    fn_801BE7C0(*(void**)((u8*)pObj + 0x4C), &mtx2, pArg, value);
    return fn_801BE574(*(void**)((u8*)pObj + 0x4C), 0, 0) == 0;
}

/**
 * @brief Takes the next node from the list
 *
 * @param pObj Object
 * @return Next node, or NULL at the end
 */
static UnkA750Node* NextNode(Unk802281FC* pObj) {
    UnkA750Node* pNext;
    UnkA750List* pList = ((UnkA750Owner*)*(void**)((u8*)pObj + 0x8))->field_0xC;
    pNext = pList->field_0x24;
    if (pNext == NULL) {
        return NULL;
    }

    pList->field_0x20 = pNext;
    pList->field_0x24 = pNext->field_0x4;
    return (UnkA750Node*)*pNext->field_0x0;
}

/**
 * @brief Stores a position in the given node of the list
 *
 * @param pObj Object
 * @param pPos Position
 */
extern "C" void fn_8022A750(Unk802281FC* pObj, const nw4r::math::VEC3* pPos) {
    UnkA750List* pList = ((UnkA750Owner*)*(void**)((u8*)pObj + 0x8))->field_0xC;
    pList->field_0x20 = NULL;
    pList->field_0x24 = pList->field_0xC;

    UnkA750Node* pNode;
    while ((pNode = NextNode(pObj)) != NULL) {
        pNode->x = pPos->x;
        pNode->y = pPos->y;
        pNode->z = pPos->z;
    }
}

extern "C" void fn_80229564(Unk802281FC* pObj, f32* pVec, f32* pRot);

/**
 * @brief Float view of the transform fields of the object
 */
struct Unk80229EB0View {
    u8 pad_00[0x8];    // offset 0x0, size 0x8
    f32 field_0x8;     // offset 0x8, size 0x4
    f32 field_0xC;     // offset 0xC, size 0x4
    f32 field_0x10;    // offset 0x10, size 0x4
    f32 field_0x14;    // offset 0x14, size 0x4
    f32 field_0x18;    // offset 0x18, size 0x4
    f32 field_0x1C;    // offset 0x1C, size 0x4
    f32 field_0x20;    // offset 0x20, size 0x4
    f32 field_0x24;    // offset 0x24, size 0x4
    f32 field_0x28;    // offset 0x28, size 0x4
    f32 field_0x2C;    // offset 0x2C, size 0x4
    f32 field_0x30;    // offset 0x30, size 0x4
    f32 field_0x34;    // offset 0x34, size 0x4
    u8 pad_38[0x2C];   // offset 0x38, size 0x2C
    f32 field_0x64;    // offset 0x64, size 0x4
    f32 field_0x68;    // offset 0x68, size 0x4
    f32 field_0x6C;    // offset 0x6C, size 0x4
    u8 pad_70[0xC];    // offset 0x70, size 0xC
    f32 field_0x7C;    // offset 0x7C, size 0x4
    f32 field_0x80;    // offset 0x80, size 0x4
    f32 field_0x84;    // offset 0x84, size 0x4
    f32 field_0x88;    // offset 0x88, size 0x4
    f32 field_0x8C;    // offset 0x8C, size 0x4
};

/**
 * @brief Resets the object's transform to the default pose
 *
 * @param pObj Object
 */
extern "C" void fn_80229EB0(Unk802281FC* pObj) {
    Unk80229EB0View* pView = (Unk80229EB0View*)pObj;

    pView->field_0x8 = lbl_804A4770.x;
    pView->field_0xC = lbl_804A4770.y;
    pView->field_0x10 = lbl_804A4770.z;

    *(U12*)((u8*)pObj + 0x14) = *(U12*)&lbl_804A47AC[0];
    *(U12*)((u8*)pObj + 0x20) = *(U12*)&lbl_804A47AC[3];
    *(U12*)((u8*)pObj + 0x2C) = *(U12*)&lbl_804A47AC[6];

    if (*(s32*)((u8*)pObj->pOwner + 0x4) == 1) {
        pView->field_0x14 = lbl_804C27D8;
        pView->field_0x34 = lbl_804C27D8;
    }

    pView->field_0x64 = lbl_804C27DC;
    pView->field_0x68 = lbl_804C27DC;
    pView->field_0x6C = lbl_804C27DC;
    pView->field_0x7C = lbl_804A4770.x;
    pView->field_0x80 = lbl_804A4770.y;
    pView->field_0x84 = lbl_804A4770.z;
    pView->field_0x88 = lbl_804C27DC;
    pView->field_0x8C = lbl_804C27DC;

    fn_80229564(pObj, &pView->field_0x8, &pView->field_0x14);

    f32 ratio = lbl_804C27F8;
    f32 len = __fabsf(pView->field_0x30);
    if (len > lbl_804C27DC) {
        ratio = pView->field_0xC / len;
    }

    pObj->field_0x50 = pView->field_0x8 - pView->field_0x2C * ratio;
    pObj->field_0x54 = pView->field_0xC - pView->field_0x30 * ratio;
    pObj->field_0x58 = pView->field_0x10 - pView->field_0x34 * ratio;
}
