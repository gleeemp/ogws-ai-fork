#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>
#include <Pack/RPUtility/RPUtlVec3.h>
#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_801BEB18(void* pObj);
extern "C" void fn_801C177C(void* pObj);
extern "C" void fn_801C17F8(void* pObj);
extern "C" void fn_801C1838(void* pObj, u32 arg1, u32 arg2, s32 arg3, s32 arg4,
                            s32 arg5);
extern "C" void fn_801C1908(void* pObj);
extern "C" void fn_80259A50(void* pObj, int arg);
extern "C" void fn_80259AAC(void* pObj, int arg);

// Extern Data
extern "C" u8 lbl_803C5548[];
extern "C" u8 lbl_803C591C[];
extern "C" u8 lbl_803C59C0[];
extern "C" u8 lbl_803C59CC[];
extern "C" u8 lbl_803C59D8[];
extern "C" u8 lbl_803C59F0[];
extern u32 lbl_804BDF20;
extern u32 lbl_804BDF24;
extern f32 lbl_804BDFD4;
extern f32 lbl_804BDFD8;
extern f32 lbl_804BDFDC;
extern f32 lbl_804BF7A4;
extern Unk803C591CPmf __ptmf_null;

/**
 * @brief Object whose virtual functions are called by the functions below
 */
class Unk8025F254Obj {
public:
    virtual void vfn_0x08();
    virtual void vfn_0x0C();
    virtual void vfn_0x10();
    virtual void vfn_0x14();
    virtual void vfn_0x18();
    virtual void vfn_0x1C();
    virtual void vfn_0x20();
    virtual void vfn_0x24();
    virtual void vfn_0x28();
    virtual void vfn_0x2C();
    virtual void vfn_0x30();
    virtual void vfn_0x34();
    virtual void vfn_0x38();
    virtual void vfn_0x3C();
    virtual void vfn_0x40();
    virtual void vfn_0x44();
    virtual void vfn_0x48();
    virtual void vfn_0x4C();
    virtual void vfn_0x50();
    virtual void vfn_0x54();
    virtual void vfn_0x58();
    virtual void vfn_0x5C();
    virtual void vfn_0x60();
    virtual void vfn_0x64();
    virtual void vfn_0x68();
    virtual void vfn_0x6C();
    virtual void vfn_0x70();
    virtual void vfn_0x74();
    virtual void vfn_0x78();
    virtual void vfn_0x7C();
    virtual void vfn_0x80(f32* pFloats);
    virtual void vfn_0x84();
    virtual void vfn_0x88();
};

/**
 * @brief Object reaching its interface through the pointer at 0x3C
 */
struct Unk8025F254 {
    u8 pad_00[0x3C];         // at 0x0
    Unk8025F254Obj* mpInner; // at 0x3C
    f32 mFloats[0x0E];       // at 0x40
};

/**
 * @brief Object holding the values copied by fn_8025F3D4
 */
struct Unk8025F3D4 {
    u8 pad_00[0x4];      // at 0x0
    u8* mpData;          // at 0x4
    f32 mFloats[0x0E];   // at 0x8
    f32 mFloats40[0x0E]; // at 0x40
};

extern const f32 lbl_804C344C;
extern "C" void fn_801C1794(void* pObj, void* pVec, void* pFloats);
extern "C" void fn_801C1784(void* pObj);

/**
 * @brief Resets the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8025F420(void* pObj) {
    fn_801C1838(pObj, lbl_804BDF20, lbl_804BDF24, 0, 0, 0);
    fn_801C17F8(pObj);
}

/**
 * @brief Clears the two float blocks of the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8025F3D4(Unk8025F3D4* pObj) {
    fn_801BEB18(pObj->mFloats);
    fn_801BEB18(pObj->mFloats40);

    pObj->mpData[3] = 12;
    pObj->mpData[4] = 12;
}

/**
 * @brief Shows or hides the interface of the specified object
 *
 * @param pObj Unknown object
 * @param visible Whether the interface is shown
 */
extern "C" void fn_8025F390(Unk8025F254* pObj, int visible) {
    if (visible != 0) {
        if (pObj->mpInner != NULL) {
            pObj->mpInner->vfn_0x0C();
        }
    } else {
        if (pObj->mpInner != NULL) {
            pObj->mpInner->vfn_0x18();
        }
    }
}

/**
 * @brief Initializes the object's float blocks
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8025F2AC(Unk8025F3D4* pObj) {
    static RPUtlVec3 sVec6F0C(lbl_804C344C, lbl_804C344C, lbl_804C344C);

    fn_801C1794(pObj, (f32*)&sVec6F0C, pObj->mFloats);
    fn_801C1784(pObj);

    for (int i = 0; i < 12; i++) {
        pObj->mFloats40[i] = pObj->mFloats[i];
    }
}

/**
 * @brief Refreshes the interface of the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8025F254(Unk8025F254* pObj) {
    fn_801C177C(pObj);

    pObj->mpInner->vfn_0x80(pObj->mFloats);
    pObj->mpInner->vfn_0x88();
}

/**
 * @brief Optionally frees the specified object
 *
 * @param pObj Object to free
 * @param freeFlag Whether to free the object
 * @return Freed object
 */
extern "C" void* fn_8025F214(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

// TODO(fork): 87.39% registers: retail keeps the table base in r31 and computes
// a base address per callback entry; our register allocation and schedule differ.
/**
 * @brief Constructs a range target
 *
 * @param pObj Target object
 * @return Constructed target
 */
extern "C" Unk803C591C* fn_8025EBE8(Unk803C591C* pObj) {
    fn_80259AAC(pObj, 6);

    *(void**)((u8*)pObj + 0x28) = lbl_803C591C;
    pObj->mpVtbl2C = lbl_803C591C + 0x18;
    pObj->mpCallbackVtbl = lbl_803C591C + 0x44;

    for (int i = 0; i < 8; i++) {
        pObj->mStates[i].mpVtbl = lbl_803C59D8;
        pObj->mStates[i].mpOwner = NULL;
        pObj->mStates[i].mpCallback = __ptmf_null;
        pObj->mStates[i].mpUpdate = __ptmf_null;
    }

    pObj->mUnk280 = 0;
    pObj->mUnk268 = 0.0f;
    pObj->mUnk26C = 0.0f;
    pObj->mUnk270 = 0.0f;
    pObj->mUnk274 = 0.0f;
    pObj->mUnk278 = 0.0f;
    pObj->mUnk27C = 0.0f;
    pObj->mUnk281 = 0;
    pObj->mUnk282 = 0;
    pObj->mUnk283 = 0;
    pObj->mUnk284 = 0;
    pObj->mUnk285 = 0;
    pObj->mUnk286 = 0;
    pObj->mUnk28C = lbl_804BDFD8;
    pObj->mUnk290 = lbl_804BDFDC;
    pObj->mUnk294 = lbl_804BF7A4;
    pObj->mUnk298 = lbl_804BDFD4;
    pObj->mUnk29C = 1.25f;
    pObj->mUnk2A0 = 0.0f;
    pObj->mUnk2A4 = 0.0f;
    pObj->mpDraw2A8 = NULL;
    pObj->mpUnk2AC = NULL;
    pObj->mUnk2B0 = 0;
    pObj->mpUnk2B4 = NULL;
    pObj->mUnk460 = 0.0f;
    pObj->mUnk464 = 0.0f;
    *(void**)&pObj->mVecSrc474 = lbl_803C59CC;
    pObj->mUnk490 = 0.0f;
    pObj->mUnk494 = 0.0f;
    *(void**)&pObj->mVecSrc498 = lbl_803C59CC;
    pObj->mUnk4B4 = 0.0f;
    pObj->mUnk4B8 = 0.0f;
    *(void**)&pObj->mFloatSrc4BC = lbl_803C59C0;
    pObj->mUnk4C8 = 0.0f;
    pObj->mUnk4CC = 0.0f;
    pObj->mUnk4DC = 0;

    Unk8025C2A8* pDraw = (Unk8025C2A8*)::operator new(0x78);
    if (pDraw != NULL) {
        fn_801C1908(pDraw);
        *(void**)pDraw = lbl_803C59F0;
        pDraw->mpUnk38 = NULL;
        pDraw->mpColor = NULL;
        pDraw->mUnk70 = 8.2f;
        pDraw->mUnk74 = 67.24f;
    }

    pObj->mpDraw2A8 = pDraw;
    pObj->mVec2B8.x = 0.0f;
    pObj->mVec2B8.y = -1.0f;
    pObj->mVec2B8.z = 0.0f;

    fn_801BEB18(&pObj->mMtx7C);
    fn_801BEB18(&pObj->mMtx310);
    fn_801BEB18(&pObj->mMtx340);
    fn_801BEB18(&pObj->mMtx3A0);
    fn_801BEB18(&pObj->mMtx3D0);
    fn_801BEB18(&pObj->mMtx400);
    fn_801BEB18(&pObj->mMtx430);
    fn_801BEB18(&pObj->mMtx2DC);

    pObj->mUnk4D0[0] = -1;
    pObj->mUnk4D0[1] = -1;
    pObj->mUnk4D0[2] = -1;

    {
        Unk803C591CStatePair pair;
        pair.mpUpdate = *(Unk803C591CPmf*)(lbl_803C5548 + 0x1c);
        pair.mpCallback = *(Unk803C591CPmf*)(lbl_803C5548 + 0x28);
        pObj->mStates[0].mpOwner = pObj;
        pObj->mStates[0].mpCallback = pair.mpCallback;
        pObj->mStates[0].mpUpdate = pair.mpUpdate;
    }
    {
        Unk803C591CStatePair pair;
        pair.mpUpdate = *(Unk803C591CPmf*)(lbl_803C5548 + 0x34);
        pair.mpCallback = *(Unk803C591CPmf*)(lbl_803C5548 + 0x40);
        pObj->mStates[1].mpOwner = pObj;
        pObj->mStates[1].mpCallback = pair.mpCallback;
        pObj->mStates[1].mpUpdate = pair.mpUpdate;
    }
    {
        Unk803C591CStatePair pair;
        pair.mpUpdate = *(Unk803C591CPmf*)(lbl_803C5548 + 0x4c);
        pair.mpCallback = *(Unk803C591CPmf*)(lbl_803C5548 + 0x58);
        pObj->mStates[2].mpOwner = pObj;
        pObj->mStates[2].mpCallback = pair.mpCallback;
        pObj->mStates[2].mpUpdate = pair.mpUpdate;
    }
    {
        Unk803C591CStatePair pair;
        pair.mpUpdate = *(Unk803C591CPmf*)(lbl_803C5548 + 0x64);
        pair.mpCallback = *(Unk803C591CPmf*)(lbl_803C5548 + 0x70);
        pObj->mStates[3].mpOwner = pObj;
        pObj->mStates[3].mpCallback = pair.mpCallback;
        pObj->mStates[3].mpUpdate = pair.mpUpdate;
    }
    {
        Unk803C591CStatePair pair;
        pair.mpUpdate = *(Unk803C591CPmf*)(lbl_803C5548 + 0x7c);
        pair.mpCallback = *(Unk803C591CPmf*)(lbl_803C5548 + 0x88);
        pObj->mStates[4].mpOwner = pObj;
        pObj->mStates[4].mpCallback = pair.mpCallback;
        pObj->mStates[4].mpUpdate = pair.mpUpdate;
    }
    {
        Unk803C591CStatePair pair;
        pair.mpUpdate = *(Unk803C591CPmf*)(lbl_803C5548 + 0x94);
        pair.mpCallback = *(Unk803C591CPmf*)(lbl_803C5548 + 0xa0);
        pObj->mStates[5].mpOwner = pObj;
        pObj->mStates[5].mpCallback = pair.mpCallback;
        pObj->mStates[5].mpUpdate = pair.mpUpdate;
    }
    {
        Unk803C591CStatePair pair;
        pair.mpUpdate = *(Unk803C591CPmf*)(lbl_803C5548 + 0xac);
        pair.mpCallback = *(Unk803C591CPmf*)(lbl_803C5548 + 0xb8);
        pObj->mStates[6].mpOwner = pObj;
        pObj->mStates[6].mpCallback = pair.mpCallback;
        pObj->mStates[6].mpUpdate = pair.mpUpdate;
    }
    {
        Unk803C591CStatePair pair;
        pair.mpUpdate = *(Unk803C591CPmf*)(lbl_803C5548 + 0xc4);
        pair.mpCallback = *(Unk803C591CPmf*)(lbl_803C5548 + 0xd0);
        pObj->mStates[7].mpOwner = pObj;
        pObj->mStates[7].mpCallback = pair.mpCallback;
        pObj->mStates[7].mpUpdate = pair.mpUpdate;
    }
    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_8025EB90(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_80259A50(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
