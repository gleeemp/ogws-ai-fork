#include <Pack/types_pack.h>

// Declarations of data defined in other units
extern "C" void* lbl_804BF740;

// Declarations of functions defined in other units
extern "C" void fn_80272908(void* pObj);
extern "C" void fn_802729E4(void* pObj);
extern "C" void fn_80271A50(void* pObj, u32 arg);
extern "C" u32 fn_801F93FC(void* pLayout);
extern "C" void* fn_801F93C4(void* pLayout, int index);

/**
 * @brief Object whose virtual function is called in a loop
 */
class Unk80281024Obj {
public:
    virtual void vf08(); // at 0x8
    virtual void vf0C(); // at 0xC
    virtual void vf10(); // at 0x10
    virtual void vf14(); // at 0x14
};

/**
 * @brief Interface embedded at 0x28 of an object
 */
class Unk80281024Sub {
public:
    virtual void vf08(); // at 0x8
    virtual void vf0C(); // at 0xC
    virtual void vf10(); // at 0x10
    virtual void vf14(); // at 0x14
    virtual void vf18(); // at 0x18
    virtual void vf1C(); // at 0x1C
    virtual void vf20(); // at 0x20
    virtual void vf24(); // at 0x24
    virtual void vf28(); // at 0x28
};

/**
 * @brief Object with the interface above at 0x28
 */
/**
 * @brief Polymorphic part of the interface at 0x11C, its vtable pointer sits at 0x28
 */
struct Unk80281024IfaceVtBase {
    u8 pad_00[0x28]; // at 0x0
};

struct Unk80281024IfaceVt : public Unk80281024IfaceVtBase {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
};

struct Unk80281024Iface {
    u8 pad_00[0x28];     // at 0x0
    Unk80281024Sub mSub; // at 0x28
};

/**
 * @brief Object operated on by this unit
 */
struct Unk80281024This {
    u8 pad_00[0x110];        // at 0x0
    u8* p110;                // at 0x110
    u8 pad_114[0x8];         // at 0x114
    Unk80281024Iface* p11C;  // at 0x11C
    u8 pad_120[0x4];         // at 0x120
    u8* p124;                // at 0x124
    u8 pad_128[0xA0];        // at 0x128
    Unk80281024Obj* p1C8;    // at 0x1C8
    Unk80281024Obj* p1CC;    // at 0x1CC
};

/**
 * @brief Sets up the objects of this unit
 *
 * @param pThis Object
 */
extern "C" void fn_80281024(Unk80281024This* pThis) {
    fn_80272908(pThis);

    Unk80281024Obj* pObj = pThis->p1CC;
    for (int i = 0; i < 0x32; i++) {
        pObj->vf14();
        pObj = (Unk80281024Obj*)((u8*)pObj + 0x94);
    }

    u32 index = fn_801F93FC(lbl_804BF740);
    fn_80271A50(pThis, index);
    *(u32*)(pThis->p110 + 0x4) = (u32)fn_801F93C4(lbl_804BF740, index);

    ((Unk80281024IfaceVt*)pThis->p11C)->v09();
    pThis->p1C8->vf14();
}

/**
 * @brief Cleans up the objects of this unit
 *
 * @param pThis Object
 */
extern "C" void fn_802810E0(Unk80281024This* pThis) {
    fn_802729E4(pThis);

    pThis->p1C8->vf10();

    Unk80281024Obj* pObj = pThis->p1CC;
    for (int i = 0; i < 0x32; i++) {
        pObj->vf10();
        pObj = (Unk80281024Obj*)((u8*)pObj + 0x94);
    }

    for (int i = 0; i < 4; i++) {
        u8* pEntry = pThis->p124 + i * 0x4F0;
        ((Unk80281024IfaceVt*)pEntry)->v08();
    }

    ((Unk80281024IfaceVt*)pThis->p11C)->v08();
}
