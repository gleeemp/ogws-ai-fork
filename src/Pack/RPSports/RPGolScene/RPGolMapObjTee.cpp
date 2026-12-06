#include <Pack/RPSports/RPGolScene.h>

// Forward declarations
struct Unk80296F54;

// Declarations of functions defined in other units
extern "C" void fn_80290654(Unk80296F54* pObj);
extern "C" f32 fn_8029792C();
extern "C" void fn_80290A48(Unk80296F54* pObj);

//! Vtable of the object handled by this unit
extern u32 lbl_803C7908[];

/**
 * @brief Object operated on by this unit
 */
struct Unk80296F54 {
    // total size: 0x54
    void* vtable;           // offset 0x0, size 0x4
    u8 pad_04[0x48];        // offset 0x4, size 0x48
    void* pUnk_0x4C;        // offset 0x4C, size 0x4
    u32 field_0x50;         // offset 0x50, size 0x4
};

/**
 * @brief Unused
 */
extern "C" void fn_80296F50() {}

/**
 * @brief Constructs the object and applies the current offset
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80296F54(Unk80296F54* pObj) {
    fn_80290654(pObj);

    f32 ofs = fn_8029792C();

    *(f32*)((u8*)pObj->pUnk_0x4C + 0x4) += ofs;
}

/**
 * @brief Constructs the object
 *
 * @param pObj Unknown object
 */
extern "C" Unk80296F54* fn_80296F94(Unk80296F54* pObj) {
    fn_80290A48(pObj);

    pObj->field_0x50 = 0;
    pObj->vtable = lbl_803C7908;
    return pObj;
}
