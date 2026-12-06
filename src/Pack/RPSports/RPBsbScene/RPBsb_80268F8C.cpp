#include <revolution/MTX/vec.h>
#include <types.h>

/**
 * @brief Table of the functions called by the objects below
 */
struct Unk80268F8CVtbl {
    u8 pad_00[0x3C];                    // at 0x0
    void (*mFn3C)(void* pObj, u16 value, void* pUnk); // at 0x3C
};

/**
 * @brief Object holding the table above
 */
struct Unk80268F8CObj {
    u8 pad_00[0x44];              // at 0x0
    Unk80268F8CVtbl* mpVtbl;      // at 0x44
};

/**
 * @brief Second level object reached through the field at 0xA8
 */
struct Unk80268F8CInner {
    u8 pad_00[0xA8];              // at 0x0
    Unk80268F8CObj* mpUnkA8;      // at 0xA8
};

/**
 * @brief Object handled by this unit
 */
struct Unk80268F8C {
    u8 pad_00[0x40];                  // at 0x0
    Unk80268F8CInner* mpUnk40;        // at 0x40
    u8 pad_44[0xB4];                  // at 0x44
    u32 mUnkF8;                       // at 0xF8
    u8 pad_FC[0x160];                 // at 0xFC
    u8 mUnk25C[0x54];                 // at 0x25C
};

/**
 * @brief Second object handled by this unit
 */
struct Unk8026943C {
    u8 pad_00[0x118]; // at 0x0
    f32 mUnk118;      // at 0x118
    u8 pad_11C[0x4];  // at 0x11C
    f32 mUnk120;      // at 0x120
    u8 pad_124[0x368]; // at 0x124
    f32 mUnk48C;       // at 0x48C
};

/**
 * @brief Object reached through the field at 0x54
 */
struct Unk80268F8CModel {
    u8 pad_00[0x8]; // at 0x0
    void* mpUnk08;  // at 0x8
    u8 pad_0C[0x1]; // at 0xC
    u8 mUnk0D;      // at 0xD
};

/**
 * @brief Object holding the model above
 */
struct Unk80269268 {
    u8 pad_00[0x54];              // at 0x0
    Unk80268F8CModel* mpUnk54;    // at 0x54
    u8 pad_58[0xF0];              // at 0x58
    f32 mUnk148;                  // at 0x148
    f32 mUnk14C;                  // at 0x14C
    f32 mUnk150;                  // at 0x150
};

// Extern Functions
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 count,
                              u32 elemSize);
extern "C" void fn_80254AD0(Vec* pVec, void* pSource);
extern "C" void fn_802588A0(void* pObj, void* pUnk, int value);
extern "C" void fn_801C48F4(void* pObj, void* pUnk);

// Declarations of data defined in this unit
extern u8 lbl_804A74B8[];

extern "C" void fn_801BEA7C(void* pObj, int freeFlag);

/**
 * @brief Destroys the array of objects of this unit
 */
extern "C" void fn_8026924C(void) {
    __destroy_arr(lbl_804A74B8, (void*)fn_801BEA7C, 0xC, 0x4);
}

/**
 * @brief Advances the animation value and notifies the owner once it is over
 *        its limit
 */
extern "C" void fn_8026943C(Unk8026943C* pObj) {
    f32 value = pObj->mUnk120 + pObj->mUnk118;

    pObj->mUnk120 = value;

    if (value > pObj->mUnk48C) {
        fn_801C48F4(pObj, (u8*)pObj + 0x414);
    }
}

/**
 * @brief Registers the state of this object with its owner
 */
extern "C" void fn_80268F8C(Unk80268F8C* pObj) {
    Unk80268F8CObj* pObj2 = pObj->mpUnk40->mpUnkA8;

    pObj2->mpVtbl->mFn3C(pObj2, (u16)pObj->mUnkF8, (u8*)pObj + 0x25C);

    fn_802588A0(pObj, (u8*)pObj + 0x25C, 2);
}

/**
 * @brief Copies the position of the model of this object
 */
extern "C" void fn_80269268(Unk80269268* pObj) {
    if (pObj->mpUnk54 != NULL) {
        Vec vec;

        fn_80254AD0(&vec, pObj->mpUnk54->mpUnk08);

        if (pObj->mpUnk54->mUnk0D != 0) {
            pObj->mUnk148 = vec.x;
            pObj->mUnk14C = vec.y;
            pObj->mUnk150 = vec.z;
        }
    }
}
