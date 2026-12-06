#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_80259A50(void* pObj, int arg);
extern "C" void fn_801C178C(void* pObj);
extern "C" void fn_801C177C(void* pObj);
extern f32 lbl_804C3660;
extern "C" void CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(void* pAnm, int anm, u16 num);
extern "C" void fn_801C1908(void* pObj);
extern "C" s32 fn_801C1838(void* pObj, int a, int b, int c, int d, int e);
extern "C" void fn_801C17F8(void* pObj);
extern "C" void fn_801C18B0(void* pObj, int arg);
extern "C" void __dl__FPv(void* pObj);

// Extern Data
extern u32 lbl_803C5C10[];
extern f32 lbl_804A732C[3];
extern u32 lbl_804A7320[];
extern s8 lbl_804BF7CC;
extern f32 lbl_804C3664;

extern "C" void fn_801BEA7C();
extern "C" void fn_801C1794(void* pObj, void* pMtx, void* pOut);
extern "C" void fn_801C1784(void* pObj);
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pNode);

/**
 * @brief Object of the functions of this unit
 */
struct Unk80263878 {
    u8 pad00[0x4]; // at 0x00
    u8* unk04;     // at 0x04
};

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_80263878(void* pObj, int size) {
    if (pObj != NULL) {
        fn_80259A50(pObj, 0);
        if (size > 0) {
            __dl__FPv(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Feeds the two byte fields of the held object
 *
 * @param pObj Object to update
 */
extern "C" void fn_80263AC8(Unk80263878* pObj) {
    *(u8*)(*(u32*)((char*)pObj + 4) + 3) = 12;
    *(u8*)(*(u32*)((char*)pObj + 4) + 4) = 12;
}

/**
 * @brief Initializes the two bases of the object
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_80263A10(void* pObj) {
    fn_801C178C(pObj);
    fn_801C177C(pObj);
}

/**
 * @brief Sets the transform of the object
 *
 * @param pObj Object to update
 */
extern "C" void fn_80263A44(void* pObj) {
    if (!lbl_804BF7CC) {
        f32 value = lbl_804C3664;

        lbl_804A732C[0] = value;
        lbl_804A732C[1] = value;
        lbl_804A732C[2] = value;
        __register_global_object(lbl_804A732C, (void*)fn_801BEA7C, lbl_804A7320);
        lbl_804BF7CC = 1;
    }

    fn_801C1794(pObj, lbl_804A732C, (char*)pObj + 8);
    fn_801C1784(pObj);
}

/**
 * @brief Sets up the object with the given arguments
 *
 * @param pObj Object to set up
 * @param a First argument
 * @param b Second argument
 */
extern "C" void fn_80263BFC(void* pObj, int a, int b) {
    fn_801C1838(pObj, a, b, 0, 0, 0);
    fn_801C17F8(pObj);
}

/**
 * @brief Empty virtual function
 */
extern "C" void fn_80263CD0() {}

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_80263C3C(void* pObj, int size) {
    if (pObj != NULL) {
        fn_801C18B0(pObj, 0);
        if (size > 0) {
            __dl__FPv(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Constructs the object
 *
 * @param pObj Object to construct
 */
extern "C" void* fn_80263C94(void* pObj) {
    fn_801C1908(pObj);
    *(u32*)pObj = (u32)lbl_803C5C10;
    return pObj;
}

/**
 * @brief Base whose data puts the vtable pointer of the animation object at 0x68
 */
struct Unk80263AE0Pad {
    u8 pad0[0x68]; // at 0x0
};

/**
 * @brief Animation object whose vtable pointer sits at 0x68
 */
class Unk80263AE0Anm : public Unk80263AE0Pad {
public:
    virtual void VF_08(); // at 0x8
    virtual void VF_0C(); // at 0xC
    virtual void VF_10(s32 a, s32 b, u16 c, s32 d, s32 e); // at 0x10
    virtual void VF_14(); // at 0x14
    virtual void VF_18(); // at 0x18
    virtual void VF_1C(); // at 0x1C
    virtual void VF_20(); // at 0x20
    virtual void VF_24(); // at 0x24
    virtual void VF_28(); // at 0x28
    virtual void VF_2C(); // at 0x2C
    virtual void VF_30(); // at 0x30
    virtual void VF_34(); // at 0x34
    virtual void VF_38(); // at 0x38
    virtual void VF_3C(); // at 0x3C
    virtual void VF_40(s32 a, s32 b, f32 c); // at 0x40
    virtual void VF_44(); // at 0x44
    virtual void VF_48(); // at 0x48
    virtual void VF_4C(); // at 0x4C
    virtual void VF_50(); // at 0x50
    virtual void VF_54(s32 a, s32 b, f32 c); // at 0x54
    virtual void VF_58(); // at 0x58
    virtual void VF_5C(s32 a, s32 b, f32 c); // at 0x5C
};

/**
 * @brief Object holding the animation object of fn_80263AE0
 */
struct Unk80263AE0Owner {
    u8 pad0[0x4]; // at 0x0
    u8* mp4;      // at 0x4
};

/**
 * @brief Sets up the animation of the object with the given arguments
 *
 * @param pObj Object to set up
 * @param a1 First argument
 * @param a2 Second argument
 * @param a3 Unused fourth argument
 * @param a4 Frame of the animation
 */
extern "C" void fn_80263AE0(void* pObj, s32 a1, s32 a2, s32, s32 a4) {
    Unk80263AE0Anm* pAnm;
    s32 idx;

    idx = fn_801C1838(pObj, a1, a2, 0, 0, 0);
    fn_801C17F8(pObj);
    pAnm = (Unk80263AE0Anm*)*(void**)(((Unk80263AE0Owner*)pObj)->mp4 + 0x2C);
    CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(pAnm, 2, 1);
    pAnm->VF_10(2, 0, (u16)idx, a2, 0);
    pAnm->VF_40(2, 0, lbl_804C3660);
    pAnm->VF_5C(2, 0, lbl_804C3660);
    pAnm->VF_54(2, 0, (f32)a4);
}
