#include <Pack/RPGraphics/RPGrpDrawPath.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPKernel/RPSysEffectCreator.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

#include <egg/gfxe.h>

// Extern Data
//! @brief Resource file names for the boxing scene
extern char lbl_8038FB10[];

// Extern Data
//! @brief Current TV mode and its screen dimensions
extern u32 sTVMode__Q23EGG6Screen;
extern u16 sTVModeWidths__Q23EGG6Screen[];
extern u16 sTVModeHeights__Q23EGG6Screen[];

// Extern Functions
//! @brief Releases the effects of the object at 0xA4
extern "C" void fn_802EDB50(void* pObj);
//! @brief Updates the object at 0xA4
extern "C" void fn_802EDAAC(void* pObj);
//! @brief Updates the object at 0xA8
extern "C" void fn_802F59CC(void* pObj);
//! @brief Updates the object at 0xA0
extern "C" void fn_802EC618(void* pObj);
//! @brief Updates the object at 0xB0
extern "C" void fn_802F70E8(void* pObj);
//! @brief Updates the object at 0xB4
extern "C" void fn_803068A0(void* pObj);

// Forward declarations
class Unk802CB278VtObjA;
class Unk802CB278VtObjB;

/**
 * @brief Object operated on by this unit
 */
struct Unk802CB278 {
    u8 pad_00[0x34];                 // offset 0x0, size 0x34
    RPSysEffectCreator* pEffect_0x34; // offset 0x34, size 0x4
    u8 pad_38[0x64];                 // offset 0x38, size 0x64
    Unk802CB278VtObjA* pObj_0x9C;    // offset 0x9C, size 0x4
    void* pObj_0xA0;                 // offset 0xA0, size 0x4
    void* pObj_0xA4;                 // offset 0xA4, size 0x4
    void* pObj_0xA8;                 // offset 0xA8, size 0x4
    Unk802CB278VtObjB* pObj_0xAC;    // offset 0xAC, size 0x4
    void* pObj_0xB0;                 // offset 0xB0, size 0x4
    void* pObj_0xB4;                 // offset 0xB4, size 0x4
    u8 pad_B8[0x20];                 // offset 0xB8, size 0x20
    EGG::Screen* mpScreens[8];       // offset 0xD8, size 0x20
    u8 pad_F8[0x8];                  // offset 0xF8, size 0x8
    u16 field_0x100;                 // offset 0x100, size 0x2
    u8 pad_102[0x2];                 // offset 0x102, size 0x2
    u32 field_0x104;                 // offset 0x104, size 0x4
    u32 field_0x108;                 // offset 0x108, size 0x4
};

/**
 * @brief Object held at 0x9C, whose vtable pointer is at 0x408
 */
class Unk802CB278VtObjA {
public:
    u8 pad_00[0x408];

    virtual void vf00(); // at 0x8
    virtual void vf01(); // at 0xC
    virtual void vf02(); // at 0x10
    virtual void vf03(); // at 0x14
};

/**
 * @brief Object held at 0xAC, whose vtable pointer is at 0xEC
 */
class Unk802CB278VtObjB {
public:
    u8 pad_00[0xEC];

    virtual void vf00(); // at 0x8
    virtual void vf01(); // at 0xC
    virtual void vf02(); // at 0x10
    virtual void vf03(); // at 0x14
};
