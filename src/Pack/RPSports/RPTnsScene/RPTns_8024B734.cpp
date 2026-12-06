#include <Pack/RPSports/RPTnsScene.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <egg/core.h>

// Extern Functions
extern "C" void unbindAllAnmObj__11RPSysLayoutFv(void* pLayout);
extern "C" void bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
    void* pAnmObj, void* pPane, bool recursive);
extern "C" void fn_802400A4(void* pObj);
extern "C" void fn_80228540(void* pObj);
extern "C" void fn_8024C804(void* pObj);
extern "C" void fn_80249068(void* pObj, u32 index, void* pArg);
extern "C" void fn_8024CF30(void* pObj);
extern "C" void fn_8024D358(void* pObj);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __ct__15RP_DEBUG_STUB_2Fv(void* pObj);
extern void* lbl_803C4F48[];
extern "C" void fn_8024C914(void* pObj);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int flag);

// Extern Data
extern void* lbl_803C4F20[];
extern void* lbl_803C4F58[];
extern u8* lbl_804BF770;
extern const f32 lbl_804C3210;

/**
 * @brief Acceleration sample of a controller
 */
struct Unk8024BF58Accel {
    u32 mWords[3]; // at 0x0
};

/**
 * @brief Layout animation object handled by this unit
 */
struct Unk8024C230AnmObj {
    u8 pad_00[0x5];   // at 0x0
    u8 field_0x5;     // at 0x5
    u16 field_0x6;    // at 0x6
    s16 mStartFrame;  // at 0x8
    u8 pad_0A[0x6];   // at 0xA
    f32 field_0x10;   // at 0x10
    f32 mFrame;       // at 0x14
};

/**
 * @brief Object with a virtual release function
 */
class UnkVirtObject {
public:
    virtual void v0();
    virtual void v1(); // at 0x8
    virtual void v2();
    virtual void v3(); // at 0xC
};

/**
 * @brief Object handled by this unit
 */
struct Unk8024B734 {
    void* mVtable;       // at 0x0
    u8 pad_4[0x4];       // at 0x4
    RPSysLayout* mLayout; // at 0x8
    u8 pad_C[0x4];       // at 0xC
    u8* mpUnk;           // at 0x10
    u8 pad_14[0x4];      // at 0x14
    u32 mFlags;          // at 0x18
};

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_8024C13C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Clears the first flag bit of the object
 *
 * @param pObj Object to update
 */
extern "C" void fn_8024C194(Unk8024B734* pObj) {
    pObj->mFlags &= ~1;
}

/**
 * @brief Sets the first flag bit of the object
 *
 * @param pObj Object to update
 */
extern "C" void fn_8024C1A4(Unk8024B734* pObj) {
    pObj->mFlags |= 1;
}

/**
 * @brief Draws the layout of the object when the second flag is set
 *
 * @param pObj Object to draw
 */
extern "C" void fn_8024C1B4(Unk8024B734* pObj) {
    if ((pObj->mFlags & 2) != 0) {
        pObj->mLayout->draw();
    }
}

/**
 * @brief Constructs the object of this unit
 *
 * @param pObj Object to construct
 * @return Constructed object
 */
extern "C" void* fn_8024C3B0(void* pObj) {
    fn_802400A4(pObj);

    *(u32*)((u8*)pObj + 0x18) = 0;
    *(void**)pObj = lbl_803C4F20;

    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_8024C3F4(void* pObj, int freeFlag) {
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
 * @brief Gets an element of a pointer array
 *
 * @param pObj Object to read
 * @param index Element index
 * @return Element, or the fallback pointer
 */
extern "C" void* fn_8024C450(void* pObj, int index) {
    void* p = *(void**)((u8*)pObj + 0xC4 + index * 4);

    if (p != NULL) {
        return p;
    }

    return *(void**)((u8*)pObj + 0xE4);
}

/**
 * @brief Gets an element of a pointer array
 */
extern "C" void* fn_8024C474(void* pObj, int index) {
    return *(void**)((u8*)pObj + 0xB0 + index * 4);
}

/**
 * @brief Gets an element of a pointer array
 */
extern "C" void* fn_8024C484(void* pObj, int index) {
    void* p = *(void**)((u8*)pObj + 0x8C + index * 4);

    if (p != NULL) {
        return p;
    }

    return *(void**)((u8*)pObj + 0xAC);
}

/**
 * @brief Gets an element of a pointer array
 */
extern "C" void* fn_8024C4A8(void* pObj, int index) {
    return *(void**)((u8*)pObj + 0x78 + index * 4);
}

/**
 * @brief Gets an element of a pointer array
 */
extern "C" void* fn_8024C4B8(void* pObj, int index) {
    void* p = *(void**)((u8*)pObj + 0xFC + index * 4);

    if (p != NULL) {
        return p;
    }

    return *(void**)((u8*)pObj + 0x11C);
}

/**
 * @brief Gets an element of a pointer array
 */
extern "C" void* fn_8024C4DC(void* pObj, int index) {
    return *(void**)((u8*)pObj + 0xE8 + index * 4);
}

/**
 * @brief Gets an element of a pointer array
 */
extern "C" void* fn_8024C4EC(void* pObj, int index) {
    void* p = *(void**)((u8*)pObj + 0x54 + index * 4);

    if (p != NULL) {
        return p;
    }

    return *(void**)((u8*)pObj + 0x74);
}

/**
 * @brief Gets an element of a two-dimensional pointer array
 */
struct Unk8024C510 {
    void* mUnk0;        // at 0x0
    void* mArray[4][4]; // at 0x4
};

extern "C" void* fn_8024C510(Unk8024C510* pObj, int row, int column) {
    void* p = pObj->mArray[row][column];

    if (p != NULL) {
        return p;
    }

    return pObj->mArray[0][0];
}
/**
 * @brief Selects and runs one of the update functions
 *
 * @param pObj Object to update
 */
extern "C" void fn_8024CCA4(void* pObj) {
    if (*(u32*)(lbl_804BF770 + 0x8) == 0) {
        fn_8024C914(pObj);
    } else {
        fn_8024C804(pObj);
    }
}

/**
 * @brief Destroys and optionally frees the specified object
 */
extern "C" void* fn_8024DD1C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Empty stub
 */
extern "C" void fn_8024DD74(void) {}

/**
 * @brief Stores a value in the object
 */
extern "C" void fn_8024DD78(void* pObj, u32 value) {
    *(u32*)((u8*)pObj + 0x60) = value;
}

/**
 * @brief Constructs the object of this unit
 */
extern "C" void* fn_8024DF34(void* pObj) {
    fn_80228540(pObj);

    *(void**)pObj = lbl_803C4F58;

    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 */
extern "C" void* fn_8024DF70(void* pObj, int freeFlag) {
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
 * @brief Updates the flags of the object and recalculates its layout
 *
 * @param pObj Object to update
 */
extern "C" void fn_8024C1CC(Unk8024B734* pObj) {
    if ((pObj->mFlags & 1) != 0) {
        if ((pObj->mFlags & 2) == 0) {
            pObj->mFlags |= 2;
            pObj->mpUnk[0xB7] = (pObj->mpUnk[0xB7] & 0xFE) | 1;
        }
    } else {
        if ((pObj->mFlags & 2) == 0) {
            return;
        }

        if ((pObj->mFlags & 2) != 0) {
            pObj->mFlags &= ~2;
            pObj->mpUnk[0xB7] &= 0xFE;
        }
    }

    pObj->mLayout->calc();
}

/**
 * @brief Resets the layout animation of the object
 *
 * @param pObj Object to reset
 */
extern "C" void fn_8024C230(void* pObj) {
    Unk8024C230AnmObj* pAnmObj;
    u32* pFlags = (u32*)((u8*)pObj + 0x18);

    *pFlags = 0;
    unbindAllAnmObj__11RPSysLayoutFv(*(void**)((u8*)pObj + 0x8));
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        *(void**)((u8*)pObj + 0xC), *(void**)((u8*)pObj + 0x14), true);

    pAnmObj = (Unk8024C230AnmObj*)*(void**)((u8*)pObj + 0xC);

    pAnmObj->mFrame = (f32)pAnmObj->mStartFrame;
    pAnmObj->field_0x5 = 0;
    pAnmObj->field_0x6 = 1;
    *(f32*)((u8*)*(void**)((u8*)pObj + 0xC) + 0x10) = lbl_804C3210;
    *(u8*)(*(u8**)((u8*)pObj + 0x10) + 0xB7) &= ~1;
}

// Extern Functions
extern "C" void fn_8024BE00(void* pObj, EGG::Vector3f* pAccel);
extern "C" Unk8024BF58Accel getAccel__Q23EGG10CoreStatusCFv(
    EGG::CoreStatus* pStatus);


// Extern Data
struct Vec3 {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

/**
 * @brief Second table entry of fn_8024DEA0
 */
struct TblBEntry {
    u32 mWords[9]; // at 0x0
};

/**
 * @brief Object initialized by fn_8024DEA0
 */
struct Unk8024DEA0 {
    u8 pad_00[0x8]; // at 0x0
    Vec3 mVec;      // at 0x8
    TblBEntry mEntry; // at 0x14
    f32 field_0x38; // at 0x38
    u8 pad_3C[0x24]; // at 0x3C
    s32 field_0x60; // at 0x60
    s32 field_0x64; // at 0x64
};

extern Vec3 lbl_804A6400[];
extern TblBEntry lbl_804A63B8[];
extern const f32 lbl_804C322C;

/**
 * @brief Initializes the object from the shared tables
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_8024DEA0(Unk8024DEA0* pObj) {
    s32 index;
    f32* pVec;

    pObj->field_0x60 = 0;
    index = pObj->field_0x60;
    pVec = (f32*)lbl_804A6400 + index * 3;

    pObj->mVec.x = *pVec;
    pObj->mVec.y = pVec[1];
    pObj->mVec.z = pVec[2];
    pObj->mEntry = lbl_804A63B8[index];
    pObj->field_0x64 = index;
    pObj->field_0x38 = lbl_804C322C;
}


/**
 * @brief Feeds the recent acceleration samples of a controller to the object
 *
 * @param pObj Object to update
 * @param controller Controller index
 * @param value Value stored in the object
 */
extern "C" void fn_8024BF58(void* pObj, int controller, u32 value) {
    s32* pCount = (s32*)((u8*)pObj + 0x4470);

    if (--*pCount < 0) {
        *pCount = 0;
    }

    *(u32*)((u8*)pObj + 0x4468) = value;

    s32 readLength = *(s32*)((u8*)EGG::CoreControllerMgr::instance()
                                 ->getNthController(controller) +
                             0x854);

    while (--readLength >= 0) {
        Unk8024BF58Accel accel = getAccel__Q23EGG10CoreStatusCFv(
            EGG::CoreControllerMgr::instance()
                ->getNthController(controller)
                ->getCoreStatus(readLength));
        fn_8024BE00(pObj, (EGG::Vector3f*)&accel);
    }
}

/**
 * @brief Constructs the object of this unit
 *
 * @param p Object to construct
 * @return Constructed object
 */
extern "C" void* fn_8024DC50(u8* p) {
    __ct__15RP_DEBUG_STUB_2Fv(p);
    *(void**)p = lbl_803C4F48;

    u32* pGrid = (u32*)(p + 0x50);
    u32* pA = (u32*)(p + 0x88);
    u32* pB = (u32*)(p + 0xC0);
    u32* pC = (u32*)(p + 0xF8);

    for (s32 i = 3; i >= 0; i--) {
        for (s32 j = 3; j >= 0; j--) {
            *pGrid-- = 0;
        }

        *pA = 0;
        *pB = 0;
        *pC = 0;
        pA -= 1;
        pB -= 1;
        pC -= 1;
    }

    u32* pArray = (u32*)(p + 0x54);
    u32* pDefault = (u32*)(p + 0x8C);
    u32* pArray2 = (u32*)(p + 0xC4);
    u32* pDefault2 = (u32*)(p + 0xFC);

    for (s32 i = 8; i >= 0; i--) {
        *(pArray + i) = 0;
        *(pDefault + i) = 0;
        *(pArray2 + i) = 0;
        *(pDefault2 + i) = 0;
    }

    if (*(s32*)(lbl_804BF770 + 0x8) == 0) {
        fn_8024D358(p);
    } else {
        fn_8024CF30(p);
    }

    return p;
}

/**
 * @brief Releases the effect objects owned by this object
 *
 * @param p Object to release
 */
// TODO(fork): 99.00% registers: retail keeps the grid row base in r30 and the element cursor in r31.
extern "C" void fn_8024C728(u8* p) {
    fn_80249068(*(void**)(p + 0xE8), 0, *(void**)(p + 0x78));
    fn_80249068(*(void**)(p + 0xEC), 1, *(void**)(p + 0x7C));
    fn_80249068(*(void**)(p + 0xF0), 2, *(void**)(p + 0x80));
    fn_80249068(*(void**)(p + 0xF4), 3, *(void**)(p + 0x84));

    for (s32 i = 4; i >= 0; i--) {
        for (s32 j = 3; j >= 0; j--) {
            UnkVirtObject* pObj = *(UnkVirtObject**)(p + i * 0x10 + j * 4 + 4);

            if (pObj != NULL) {
                pObj->v1();
            }
        }
    }

    for (s32 i = 8; i >= 0; i--) {
        UnkVirtObject* pObj = *(UnkVirtObject**)(p + i * 4 + 0x54);

        if (pObj != NULL) {
            pObj->v1();
        }
    }
}
