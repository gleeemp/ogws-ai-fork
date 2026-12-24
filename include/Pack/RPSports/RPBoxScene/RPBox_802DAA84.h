#ifndef RP_BOX_802DAA84_H
#define RP_BOX_802DAA84_H
#include <nw4r/math.h>
#include <Pack/types_pack.h>

//! @addtogroup rp_box
//! @{

// Forward declarations
class Unk802DAA84EffectParts;
class Unk802DAA84Obj;

/**
 * @brief Object the boxing effects are drawn by
 *
 * The object the scene's per-player objects keep at 0x270, and the one
 * fn_802D7A94 (RPBox_802CF94C.cpp) virtual-calls at 0x5C. Its vtable pointer
 * sits at 0x5C: MWCC places it after the members the two units read, so the
 * float triple at 0x14 comes before it and the mode at 0x60 after.
 *
 * TODO(fork): placeholder name; the class has no symbol of its own. Only the
 * slots fn_802D7A94 reaches are known, so the whole interface is still open.
 */
class Unk802DAA84Effect {
public:
    //! Bit 0 tells the object whether its scale was already applied
    u8 mUnk0;                      // at 0x0
    char unk1[0x4 - 0x1];          // at 0x1
    s32 mUnk4;                     // at 0x4
    char unk8[0x14 - 0x8];         // at 0x8
    f32 mUnk14;                    // at 0x14
    f32 mUnk18;                    // at 0x18
    f32 mUnk1C;                    // at 0x1C
    char unk20[0x40 - 0x20];       // at 0x20
    Unk802DAA84EffectParts* mpUnk40; // at 0x40
    f32 mUnk44;                    // at 0x44
    char unk48[0x5C - 0x48];       // at 0x48

    virtual void vf00();           // at 0x8
    virtual void vf01();           // at 0xC
    virtual void vf02();           // at 0x10

    s32 mUnk60;                    // at 0x60
};

/**
 * @brief Object the effect keeps at 0x40
 *
 * TODO(fork): placeholder name; only the flag word at 0x8 is reached, by the
 * functions of RPBox_802CF94C.cpp.
 */
class Unk802DAA84EffectParts {
public:
    char unk0[0x8];                // at 0x0
    u16 mUnk8;                     // at 0x8
};

/**
 * @brief Matrix object the players keep at 0x140; only its position is reached
 *
 * TODO(fork): placeholder name.
 */
struct Unk802DAA84Mtx {
    char unk0[0x68];       // at 0x0
    nw4r::math::VEC3 mPos; // at 0x68
};

/**
 * @brief One of the per-player objects the boxing scene keeps at 0xE0..0xF4
 *
 * All six entries are this class: every one of them answers the call at
 * vtable offset 0x34 (fn_802DC1C4), two of them are passed to fn_80300268
 * (RPBox_803001EC.cpp, "Unk803002A4") and the vtable pointer the
 * other units read at 0x144 is at that offset here: MWCC places it after the
 * members declared before the first virtual.
 *
 * The 0x148 scale, the 0x154 and 0x17C draw objects and the effect at 0x270
 * are the fields RPBox_802CF94C.cpp and RPBox_802CF94C.cpp read; the state
 * machine those two units drive at 0x28, 0x44, 0x48 and 0x5C is not declared
 * here yet.
 *
 * TODO(fork): placeholder name; the class has no symbol of its own, and
 * RPBox_802CF94C.cpp and RPBox_803001EC.cpp still carry their own views of
 * it (Unk802DA574State, Unk803002A4) instead of this one.
 */
class Unk802DAA84Obj {
public:
    char unk00[0x44 - 0x0];        // at 0x0
    //! Effect flags; fn_802DB098 clears bits 0x10 and 0x40 of the four of them
    u32 mUnk44;                    // at 0x44
    char unk48[0x140 - 0x48];      // at 0x48
    Unk802DAA84Mtx* mpUnk140;      // at 0x140

    virtual void vf00();           // at 0x8
    virtual void vf01();           // at 0xC
    virtual void vf02();           // at 0x10
    virtual void vf03();           // at 0x14
    virtual void vf04();           // at 0x18
    virtual void vf05();           // at 0x1C
    virtual void vf06();           // at 0x20
    virtual void vf07();           // at 0x24
    virtual void vf08();           // at 0x28
    virtual void vf09();           // at 0x2C
    virtual void vf10();           // at 0x30
    virtual void vf11();           // at 0x34
    virtual void vf12(s32 mode);   // at 0x38
    virtual s32 vf13();            // at 0x3C
    virtual void vf14();           // at 0x40
    virtual void vf15();           // at 0x44
    virtual void vf16();           // at 0x48
    virtual void vf17();           // at 0x4C
    virtual void vf18(Unk802DAA84Obj* pOther); // at 0x50

    //! Scale the effects at 0x270 are drawn with
    f32 mUnk148;                   // at 0x148
    f32 mUnk14C;                   // at 0x14C
    char unk150[0x154 - 0x150];    // at 0x150
    void* mpUnk154;                // at 0x154
    char unk158[0x17C - 0x158];    // at 0x158
    void* mpUnk17C;                // at 0x17C
    char unk180[0x190 - 0x180];    // at 0x180
    f32 mUnk190;                   // at 0x190
    char unk194[0x270 - 0x194];    // at 0x194
    Unk802DAA84Effect* mpUnk270;   // at 0x270
    char unk274[0x2F4 - 0x274];    // at 0x274
    s32 mUnk2F4;                   // at 0x2F4
    char unk2F8[0x3E0 - 0x2F8];    // at 0x2F8
    s32 mUnk3E0;                   // at 0x3E0
    char unk3E4[0x4F4 - 0x3E4];    // at 0x3E4
    void* mpUnk4F4;                // at 0x4F4
};

//! @}

#endif
