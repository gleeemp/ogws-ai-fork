#include <Pack/RPGraphics.h>
#include <Pack/types_pack.h>
#include <revolution/GX.h>
#include <revolution/MTX/mtx.h>
#include <types.h>

// Extern Functions
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 size, u32 count);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pStub, int flags);
extern "C" const f32 lbl_804C2A10;
extern "C" const f32 lbl_804C2A14;
extern "C" const f32 lbl_804C2A24;
extern "C" const f32 lbl_804C2A28;
extern "C" const f32 lbl_804C2A38;
extern "C" const f32 lbl_804C2A44;
extern "C" const f32 lbl_804C2A48;
extern "C" const f32 lbl_804C2A4C;
extern "C" const f32 lbl_804C2A50;
extern "C" const f32 lbl_804C2A60;
extern "C" const f32 lbl_804C2A6C;
extern "C" const f32 lbl_804C2A84;
extern "C" void* lbl_804BF768;
extern s32 sTVMode__Q23EGG6Screen;
extern "C" void fn_8022FAE8(void* pObj, int arg);
extern "C" const f32 lbl_804C2A18;
extern "C" const f32 lbl_804C2A1C;
extern "C" const f32 lbl_804C2A20;
extern "C" const f32 lbl_804C2A3C;
extern "C" const f32 lbl_804C2A40;
extern "C" const f32 lbl_804C29E0;
extern "C" const f32 lbl_804C29EC;
extern "C" const f32 lbl_804C29F0;
extern "C" const f32 lbl_804C29F4;
extern "C" const f32 lbl_804C29F8;
extern "C" const f32 lbl_804C29FC;
extern "C" const f32 lbl_804C2A00;
extern "C" u32 lbl_804A60C0[];
extern "C" u8 lbl_804A47AC[];
extern "C" u8 lbl_804A4794[];
extern "C" f32 s_cameraMtx__Q23EGG6DrawGX[3][4];
extern "C" u8 lbl_804C2A08;
extern "C" f32 FrSqrt__Q24nw4r4mathFf(f32 value);
extern "C" int fn_801BE1A8(void* pDst, void* pSrc);
extern "C" void fn_801BE004(void* pDst, void* pSrc1, void* pSrc2, void* pSrc3);
extern "C" void BeginDrawCube__Q23EGG6DrawGXFv(void);
extern "C" void SetZMode__Q23EGG6DrawGXFQ33EGG6DrawGX5ZMode(int mode);
extern "C" void DrawDL__Q23EGG6DrawGXFQ33EGG6DrawGX2DLRCQ34nw4r4math5MTX348_GXColor(int dl, void* pMtx, GXColor color);


/**
 * @brief Object operated on by this unit
 */
struct Unk8022F1EC {
    u8 pad_00[0x4];
    s32 field_04;  // at 0x4
    s32 field_08;  // at 0x8
    s32 field_0C;  // at 0xC
    f32 field_10;  // at 0x10
    f32 field_14;  // at 0x14
    f32 field_18;  // at 0x18
    u8 pad_1C[0x4];
    f32 field_20;  // at 0x20
    s32 field_24;  // at 0x24
    f32 field_28;  // at 0x28
    u8 pad_2C[0x4];
    void* field_30; // at 0x30
    void* field_34; // at 0x34
    void* field_38; // at 0x38
    s32 field_3C;   // at 0x3C
    s32 field_40;   // at 0x40
    s32 field_44;   // at 0x44
    s32 field_48;   // at 0x48
    s32 field_4C;   // at 0x4C
    f32 field_50;   // at 0x50
    s32 field_54;   // at 0x54
};

/**
 * @brief Tests whether a value is below a threshold
 */
extern "C" bool fn_8022F7A4(void*, u8* pValue) {
    f32 value = *(f32*)(pValue + 0x8);

    return !(value >= lbl_804C2A20);
}

/**
 * @brief Counts down and resets the object when it reaches zero
 */
extern "C" void fn_8022FAC8(Unk8022F1EC* pObj) {
    if (--pObj->field_24 <= 0) {
        fn_8022FAE8(pObj, 2);
    }
}

/**
 * @brief Empty function
 */
extern "C" void fn_8022FAE4(void) {}

/**
 * @brief Interpolates a field towards a target and updates the object
 */
extern "C" void fn_802300E8(Unk8022F1EC* pObj) {
    f32 target = lbl_804C2A60;
    f32 value = pObj->field_14;

    pObj->field_18 = lbl_804C2A24 * (target - value) + value;
    fn_8022FAE8(pObj, 4);
}

/**
 * @brief Empty function
 */
extern "C" void fn_80230698(void) {}

/**
 * @brief Initializes the object state
 */
extern "C" void fn_80230E8C(Unk8022F1EC* pObj) {
    pObj->field_08 = 1;
    pObj->field_04 = 2;
    *(s32*)&pObj->field_10 = 0;
}

/**
 * @brief Empty function
 */
extern "C" void fn_80230E88(void) {}

/**
 * @brief Empty function
 */
extern "C" void fn_80230EA8(void) {}

/**
 * @brief Sets the object's mode
 */
extern "C" void fn_80230F74(Unk8022F1EC* pObj) {
    pObj->field_4C = 5;
}

/**
 * @brief Empty function
 */
extern "C" void fn_80231484(void) {}

/**
 * @brief Initializes the object state
 */
extern "C" void fn_80231488(Unk8022F1EC* pObj) {
    pObj->field_08 = 1;
    pObj->field_04 = 2;
    *(s32*)&pObj->field_10 = 0;
}

// Extern Functions
extern "C" void fn_80216EA8(void* pObj);
extern "C" void fn_801BE340(void* pObj);

// Extern Data
extern "C" u8 lbl_803C45E0[];
extern "C" u8 lbl_803C4638[];

/**
 * @brief Node of a list
 */
struct TListNode80230654 {
    u32* mpValue;                  // at 0x0
    TListNode80230654* mpNext;     // at 0x4
    TListNode80230654* mpPrev;     // at 0x8
};

/**
 * @brief Constructs one node
 */
extern "C" TListNode80230654* fn_80230654(TListNode80230654* pNode) {
    pNode->mpValue = new u32;
    pNode->mpNext = NULL;
    pNode->mpPrev = NULL;

    return pNode;
}

/**
 * @brief Destroys the object, optionally freeing it
 */
extern "C" void* fn_80230850(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys the object, optionally freeing it
 */
extern "C" void* fn_802308A8(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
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
 * @brief Destroys the object, optionally freeing it
 */
extern "C" void* fn_80230F18(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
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
 * @brief Destroys the object, optionally freeing it
 */
extern "C" void* fn_80231848(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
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
 * @brief Constructs the object and installs its vtable
 */
extern "C" void* fn_80230EDC(void* pObj) {
    fn_80216EA8(pObj);
    *(u32*)pObj = (u32)lbl_803C45E0;

    return pObj;
}

/**
 * @brief Constructs the object and installs its vtable
 */
extern "C" void* fn_8023180C(void* pObj) {
    fn_80216EA8(pObj);
    *(u32*)pObj = (u32)lbl_803C4638;

    return pObj;
}

/**
 * @brief List of nodes, as seen by this unit
 */
struct TListNodeList80230574 {
    TListNode80230654* mpNodeArray; // at 0x0
    TListNode80230654* mpLastNode;  // at 0x4
    TListNode80230654 mHead;        // at 0x8
    u32* mpValue;                  // at 0x14
    TListNode80230654* mpFreeNode; // at 0x18
    u32 field_0x1C;                 // at 0x1C
    u32 field_0x20;                 // at 0x20
    u32 field_0x24;                 // at 0x24
};

/**
 * @brief Constructs a list of nodes
 *
 * @param pList List
 * @param numNodes Number of nodes to allocate
 */
extern "C" TListNodeList80230574* fn_80230574(TListNodeList80230574* pList, s32 numNodes) {
    pList->mHead.mpValue = new u32;
    pList->mHead.mpNext = NULL;
    pList->mHead.mpPrev = NULL;
    pList->mpValue = new u32;
    pList->mpFreeNode = NULL;
    pList->field_0x1C = 0;

    TListNode80230654* pNodeArray = (TListNode80230654*)__construct_new_array(
        ::operator new[](numNodes * sizeof(TListNode80230654) + 0x10),
        (void*)fn_80230654, NULL, sizeof(TListNode80230654), numNodes);

    pList->mpNodeArray = pNodeArray;
    pList->mHead.mpNext = NULL;
    pList->mHead.mpPrev = NULL;
    pList->mpLastNode = pNodeArray + numNodes - 1;
    pList->field_0x1C = 0;
    pList->mpFreeNode = pNodeArray;

    TListNode80230654* pNode = pNodeArray;
    do {
        pNode->mpNext = pNode + 1;
        pNode++;
    } while (pNode < pList->mpLastNode);

    pNode->mpNext = NULL;
    pList->field_0x20 = 0;
    pList->field_0x24 = 0;

    return pList;
}

/**
 * @brief Initializes the object state
 */
extern "C" void fn_80230EAC(Unk8022F1EC* pObj) {
    pObj->field_38 = 0;
    pObj->field_40 = 50;
    pObj->field_44 = 50;
    pObj->field_3C = 0;
    pObj->field_48 = 0;
    pObj->field_4C = 0;
    pObj->field_50 = lbl_804C2A6C;
    pObj->field_54 = 0;
}

/**
 * @brief Initializes the object state
 */
extern "C" void fn_802317E4(Unk8022F1EC* pObj) {
    pObj->field_38 = 0;
    pObj->field_40 = 30;
    pObj->field_44 = 30;
    pObj->field_3C = 0;
    *(f32*)&pObj->field_48 = lbl_804C2A84;
    pObj->field_4C = 0;
}

/**
 * @brief Releases the two models of the object
 */
extern "C" void fn_8022FBC8(Unk8022F1EC* pObj) {
    fn_801BE340(pObj->field_34);
    fn_801BE340(pObj->field_38);
}

/**
 * @brief Clamps a moving field between two limits
 */
extern "C" void fn_8022F9E4(Unk8022F1EC* pObj) {
    f32 value = pObj->field_10 + pObj->field_20;
    f32 delta = lbl_804C2A24 * pObj->field_14;
    f32 limit = lbl_804C2A44 - delta;

    pObj->field_10 = value;

    if (value > limit) {
        pObj->field_10 = limit;
        fn_8022FAE8(pObj, 1);
    } else {
        limit = lbl_804C2A48 + delta;

        if (value < limit) {
            pObj->field_10 = limit;
            fn_8022FAE8(pObj, 1);
        }
    }
}

/**
 * @brief Draw path, as seen by this unit
 * @details The vptr of the draw path classes sits after their two data members.
 */
class IDrawPathView {
public:
    void* mpRenderer;     // at 0x0
    void* mpDrawPathBase; // at 0x4

    virtual void VF_0x08(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
    virtual void VF_0x10(); // at 0x10
};

/**
 * @brief Draw path manager, as seen by this unit
 */
struct RPGrpDrawPathManagerView {
    u8 pad_00[0x30];              // at 0x0
    IDrawPathView* pDepthOfField; // at 0x30
};

/**
 * @brief Turns the depth of field of the scene on
 */
extern "C" void fn_802318A4(void) {
    IDrawPathView* pDepthOfField =
        ((RPGrpDrawPathManagerView*)RPGrpModelManager::GetCurrent()
             ->GetDrawPathManager(0))
            ->pDepthOfField;

    pDepthOfField->VF_0x10();
}

/**
 * @brief Turns the depth of field of the scene off
 */
extern "C" void fn_802318E0(void) {
    IDrawPathView* pDepthOfField =
        ((RPGrpDrawPathManagerView*)RPGrpModelManager::GetCurrent()
             ->GetDrawPathManager(0))
            ->pDepthOfField;

    pDepthOfField->VF_0x0C();
}

/**
 * @brief Sets a field from the state of the global message holder
 */
extern "C" void fn_8022F2B8(Unk8022F1EC* pObj) {
    fn_8022FAE8(pObj, 3);

    // The message holder chain, as this unit sees it
    if (*(s32*)(*(u8**)(*(u8**)(*(u8**)((u8*)lbl_804BF768 + 0x18) + 0x4) + 0x38) +
                0x14) != 0) {
        pObj->field_20 = lbl_804C2A10;
    } else {
        pObj->field_20 = lbl_804C2A14;
    }
}

/**
 * @brief Advances a field and clamps it between two limits
 */
extern "C" void fn_8022F958(Unk8022F1EC* pObj) {
    pObj->field_14 += lbl_804C2A24;

    if (pObj->field_14 > pObj->field_18) {
        pObj->field_14 = pObj->field_18;
        fn_8022FAE8(pObj, 3);
    }

    f32 delta = lbl_804C2A24 * pObj->field_14;
    f32 limit = lbl_804C2A44 - delta;

    if (pObj->field_10 > limit) {
        pObj->field_10 = limit;
    } else {
        limit = lbl_804C2A48 + delta;

        if (pObj->field_10 < limit) {
            pObj->field_10 = limit;
        }
    }
}

/**
 * @brief Updates a field and the object state each step
 */
extern "C" void fn_8022FA3C(Unk8022F1EC* pObj) {
    pObj->field_14 -= lbl_804C2A4C;

    if (pObj->field_14 < lbl_804C2A50) {
        pObj->field_14 = lbl_804C2A50;
    }

    if (pObj->field_20 >= lbl_804C2A28) {
        pObj->field_10 = lbl_804C2A44 - lbl_804C2A24 * pObj->field_14;
    } else {
        pObj->field_10 = lbl_804C2A48 + lbl_804C2A24 * pObj->field_14;
    }

    if (--pObj->field_24 <= 0) {
        pObj->field_20 *= lbl_804C2A38;
        fn_8022FAE8(pObj, 3);
    }
}

/**
 * @brief Vector of three floats
 */
struct Vec3 {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

/**
 * @brief Copies a vector, scaling X for the widescreen mode
 */
extern "C" void fn_8023191C(void*, const Vec3* pSrc, Vec3* pDst) {
    *pDst = *pSrc;

    if (sTVMode__Q23EGG6Screen == EGG::Screen::TV_MODE_WIDE) {
        pDst->x = pSrc->x *
                  ((f32)EGG::Screen::GetSizeXMax(EGG::Screen::TV_MODE_STD) /
                   (f32)EGG::Screen::GetSizeXMax(EGG::Screen::TV_MODE_WIDE));
    }
}



/**
 * @brief Object with the two node lists, as seen by fn_80230478
 */
struct Unk80230478 {
    u8 pad_00[0x4];
    void** mpObject;                      // at 0x4
    s32 mNumValues;                       // at 0x8
    TListNodeList80230574* mpNodeList[2]; // at 0xC
};


/**
 * @brief Reinterprets a float as its bit pattern
 */
static u32 FloatBits(f32 value) {
    return *(u32*)&value;
}



/**
 * @brief Color of four bytes
 */
struct Color4 {
    u8 r; // at 0x0
    u8 g; // at 0x1
    u8 b; // at 0x2
    u8 a; // at 0x3
};



/**
 * @brief Tests a position against the object bounds
 */
extern "C" int fn_8022F7C8(Unk8022F1EC* pObj, const Vec3* pValue, f32 arg) {
    Vec3 v;
    v.x = pValue->x - pObj->field_10;
    v.y = pValue->y;
    v.z = pValue->z - lbl_804C2A20;

    int result;

    if (v.z >= lbl_804C2A28) {
        result = 0;
    } else if (v.z <= lbl_804C2A38 - arg - lbl_804C2A18) {
        result = 2;
    } else {
        f32 limit = lbl_804C2A24 * pObj->field_14 - lbl_804C2A18;

        if (v.x >= limit) {
            result = 0;
        } else if (v.x <= -limit) {
            result = 0;
        } else {
            result = !(v.y >= lbl_804C2A3C + arg);
        }
    }

    return result;
}

/**
 * @brief Draws the object marker
 */
extern "C" void fn_8022F890(Unk8022F1EC* pObj) {
    Mtx mtx1;
    Mtx mtx0;
    Vec3 v0;
    Vec3 v1;
    GXColor color;

    v0.x = pObj->field_10;
    v0.y = lbl_804C2A1C;
    v0.z = lbl_804C2A20;
    v1.x = pObj->field_14;
    v1.y = lbl_804C2A3C;
    v1.z = lbl_804C2A40;

    fn_801BE004(mtx1, &v0, lbl_804A47AC, &v1);
    BeginDrawCube__Q23EGG6DrawGXFv();
    SetZMode__Q23EGG6DrawGXFQ33EGG6DrawGX5ZMode(2);

    u8* pColor = (u8*)pObj + 0x1C;
    color.r = pColor[0];
    color.g = pColor[1];
    color.b = pColor[2];
    color.a = pColor[3];

    PSMTXConcat(s_cameraMtx__Q23EGG6DrawGX, mtx1, mtx0);
    DrawDL__Q23EGG6DrawGXFQ33EGG6DrawGX2DLRCQ34nw4r4math5MTX348_GXColor(
        1, mtx0, color);
}

// TODO(fork): 96.31% scheduling: f0 is loaded before the colour bytes and the call zero before them (retail after)
/**
 * @brief Initializes the object and refills its queue
 */
extern "C" void fn_80230108(Unk8022F1EC* pObj) {
    u8 r = ((u8*)&lbl_804C2A08)[0];
    u8 g = ((u8*)&lbl_804C2A08)[1];
    u8 b = ((u8*)&lbl_804C2A08)[2];
    u8 a = ((u8*)&lbl_804C2A08)[3];
    pObj->field_10 = lbl_804C2A28;
    pObj->field_14 = lbl_804C2A60;
    *(Color4*)((u8*)pObj + 0x1C) = (Color4){r, g, b, a};
    pObj->field_20 = lbl_804C2A14;
    pObj->field_24 = 0;
    pObj->field_28 = lbl_804C2A28;
    fn_8022FAE8(pObj, 0);

    Unk80230478* pObject = (Unk80230478*)pObj->field_30;

    {
        TListNodeList80230574* pList = pObject->mpNodeList[0];

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->field_0x1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        TListNode80230654* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->field_0x20 = 0;
        pList->field_0x24 = 0;
    }

    {
        TListNodeList80230574* pList = pObject->mpNodeList[1];

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->field_0x1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        TListNode80230654* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->field_0x20 = 0;
        pList->field_0x24 = 0;
    }

    TListNodeList80230574* pList;
    void* pObject2;
    TListNode80230654* pFreeNode;
    s32 offset;
    s32 i = pObject->mNumValues - 1;

    offset = i * 4;
    do {
        pList = pObject->mpNodeList[1];
        pFreeNode = pList->mpFreeNode;
        pObject2 = *(void**)((u8*)pObject->mpObject + offset);

        if (pFreeNode != NULL) {
            pList->mpFreeNode = pFreeNode->mpNext;
        }

        if (pFreeNode != NULL) {
            *pFreeNode->mpValue = (u32)pObject2;
            pFreeNode->mpNext = pList->mHead.mpNext;
            pFreeNode->mpPrev = &pList->mHead;

            if (pList->mHead.mpNext != NULL) {
                pList->mHead.mpNext->mpPrev = pFreeNode;
            }

            pList->mHead.mpNext = pFreeNode;
        }

        i--;
        offset -= 4;
    } while (i >= 0);
}

/**
 * @brief Initializes the queues of the object
 */
extern "C" void fn_80230478(Unk80230478* pObject) {

    {
        TListNodeList80230574* pList = pObject->mpNodeList[0];

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->field_0x1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        TListNode80230654* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->field_0x20 = 0;
        pList->field_0x24 = 0;
    }

    {
        TListNodeList80230574* pList = pObject->mpNodeList[1];

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->field_0x1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        TListNode80230654* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->field_0x20 = 0;
        pList->field_0x24 = 0;
    }

    TListNodeList80230574* pList;
    void* pObject2;
    TListNode80230654* pFreeNode;
    s32 offset;
    s32 i = pObject->mNumValues - 1;

    offset = i * 4;
    do {
        pList = pObject->mpNodeList[1];
        pFreeNode = pList->mpFreeNode;
        pObject2 = *(void**)((u8*)pObject->mpObject + offset);

        if (pFreeNode != NULL) {
            pList->mpFreeNode = pFreeNode->mpNext;
        }

        if (pFreeNode != NULL) {
            *pFreeNode->mpValue = (u32)pObject2;
            pFreeNode->mpNext = pList->mHead.mpNext;
            pFreeNode->mpPrev = &pList->mHead;

            if (pList->mHead.mpNext != NULL) {
                pList->mHead.mpNext->mpPrev = pFreeNode;
            }

            pList->mHead.mpNext = pFreeNode;
        }

        i--;
        offset -= 4;
    } while (i >= 0);
}
