#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_801BEB18(void* pObj);
extern "C" void fn_801C177C(void* pObj);
extern "C" void fn_801C17F8(void* pObj);
extern "C" void fn_801C1838(void* pObj, u32 arg1, u32 arg2, s32 arg3, s32 arg4,
                            s32 arg5);
extern "C" void fn_80259A50(void* pObj, int arg);

// Extern Data
extern u32 lbl_804BDF20;
extern u32 lbl_804BDF24;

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

extern s8 lbl_804BF7AC;
extern f32 lbl_804A6F0C[3];
extern u8 lbl_804A6F00[];
extern const f32 lbl_804C344C;
extern "C" void fn_801BEA7C();
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pChain);
extern "C" void fn_801C1794(void* pObj, void* pVec, void* pFloats);
extern "C" void fn_801C1784(void* pObj);

/**
 * @brief Initializes the object's float blocks
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8025F2AC(Unk8025F3D4* pObj) {
    if (lbl_804BF7AC == 0) {
        f32 zero = lbl_804C344C;

        lbl_804A6F0C[0] = zero;
        lbl_804A6F0C[1] = zero;
        lbl_804A6F0C[2] = zero;

        __register_global_object(lbl_804A6F0C, (void*)fn_801BEA7C, lbl_804A6F00);
        lbl_804BF7AC = 1;
    }

    fn_801C1794(pObj, lbl_804A6F0C, pObj->mFloats);
    fn_801C1784(pObj);

    for (int i = 0; i < 12; i++) {
        pObj->mFloats40[i] = pObj->mFloats[i];
    }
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
 * @brief Resets the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8025F420(void* pObj) {
    fn_801C1838(pObj, lbl_804BDF20, lbl_804BDF24, 0, 0, 0);
    fn_801C17F8(pObj);
}
