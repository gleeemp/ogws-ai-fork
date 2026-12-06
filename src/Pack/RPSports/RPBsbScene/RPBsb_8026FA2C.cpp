#include <types.h>

//! Number of boards the list below holds
static const int BOARD_COUNT = 4;

/**
 * @brief Object called through the slots of the interface below
 */
class IRPBsfCull {
public:
    virtual void vf08(); // at 0x8
    virtual void vf0C(); // at 0xC
    virtual void vf10(); // at 0x10
    virtual void vf14(); // at 0x14
};

/**
 * @brief Object reaching its interface through the pointer at 0x28
 */
struct Unk8026FA2CInner {
    u8 pad_00[0x28]; // at 0x0
    void** mpVtbl;   // at 0x28
};

/**
 * @brief Board of the list below
 */
struct Unk8026FA2CBoard {
    u8 pad_00[0x28];         // at 0x0
    void** mpVtbl;           // at 0x28
    u8 pad_2C[0x4F0 - 0x2C]; // at 0x2C
};

/**
 * @brief Object holding the value written by fn_8026FA2C
 */
struct Unk8026FA2CValue {
    u8 pad_00[0x4]; // at 0x0
    void* mpUnk4;   // at 0x4
};

/**
 * @brief Scene object driven by this unit
 */
struct Unk8026FA2CObj {
    u8 pad_00[0x110];           // at 0x0
    Unk8026FA2CValue* mpValue;  // at 0x110
    u8 pad_114[0x8];            // at 0x114
    Unk8026FA2CInner* mpInner;  // at 0x11C
    u8 pad_120[0x4];            // at 0x120
    Unk8026FA2CBoard* mpBoards; // at 0x124
    IRPBsfCull* mpCull;         // at 0x128
    u8 pad_12C[0xD8];           // at 0x12C
    IRPBsfCull* mpUnk204;       // at 0x204
    IRPBsfCull* mpUnk208;       // at 0x208
    IRPBsfCull* mpUnk20C;       // at 0x20C
    IRPBsfCull* mpUnk210;       // at 0x210
    IRPBsfCull* mpUnk214;       // at 0x214
};

//! Function the interfaces above hold, taking their own object
typedef void (*VtblFunc)(void* pThis);

/**
 * @brief Interface whose vtable pointer sits at 0x28
 */
struct Unk8026FB18Base {
    u8 pad_00[0x28]; // at 0x0
};
struct Unk8026FB18Obj : Unk8026FB18Base {
    virtual void v08(); // at 0x8
    virtual void v0C(); // at 0xC
    virtual void v10(); // at 0x10
    virtual void v14(); // at 0x14
    virtual void v18(); // at 0x18
    virtual void v1C(); // at 0x1C
    virtual void v20(); // at 0x20
    virtual void v24(); // at 0x24
    virtual void v28(); // at 0x28
};

// Extern Data
extern void* lbl_804BF740;

// Extern Functions
extern "C" void* fn_801F93C4(void* pObj, s32 index);
extern "C" void* fn_801F93FC(void* pObj);
extern "C" void fn_80271A50(void* pObj, void* pUnk);
extern "C" void fn_80272908(void* pObj);
extern "C" void fn_802729E4(void* pObj);

/**
 * @brief Hides everything this object owns
 */
extern "C" void fn_8026FA2C(Unk8026FA2CObj* pObj) {
    fn_80272908(pObj);
    pObj->mpCull->vf14();

    void* pUnk = fn_801F93FC(lbl_804BF740);
    fn_80271A50(pObj, pUnk);
    pObj->mpValue->mpUnk4 = fn_801F93C4(lbl_804BF740, (s32)pUnk);

    ((VtblFunc)pObj->mpInner->mpVtbl[0x2C / 4])(pObj->mpInner);

    pObj->mpUnk20C->vf14();
    pObj->mpUnk208->vf14();
    pObj->mpUnk204->vf14();
    pObj->mpUnk210->vf14();
    pObj->mpUnk214->vf14();
}

/**
 * @brief Shows everything this object owns
 */
extern "C" void fn_8026FB18(Unk8026FA2CObj* pObj) {
    fn_802729E4(pObj);
    pObj->mpCull->vf10();

    for (s32 i = 0; i < BOARD_COUNT; i++) {
        ((Unk8026FB18Obj*)&pObj->mpBoards[i])->v28();
    }

    ((Unk8026FB18Obj*)pObj->mpInner)->v28();

    pObj->mpUnk20C->vf10();
    pObj->mpUnk208->vf10();
    pObj->mpUnk210->vf10();
    pObj->mpUnk214->vf10();
}
