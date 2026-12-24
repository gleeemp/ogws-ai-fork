#ifndef RP_SPORTS_TNS_8022F1EC_H
#define RP_SPORTS_TNS_8022F1EC_H
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <Pack/RPSports/RPTnsScene/RPTnsObjectPool.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118_inline.h>
#include <Pack/types_pack.h>

//! @addtogroup rp_tns_scene
//! @{

// Forward declarations
struct Unk803C4564Entry;
template <int N1, int N2> class TRPSndObject;
class Unk803C17E8;

/**
 * @brief Debug stub base of the objects below, vtable lbl_803C38D8
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor is fn_80216EA8 and its vtable sits in RPTns_80216810's .data.
 * The empty destructor is inline in the original: inlined into a derived
 * deleting destructor it leaves two checks of `this`, as the bytes show. The
 * five virtuals after it are empty stubs the derived classes override.
 */
class Unk803C38D8 : public RP_DEBUG_STUB_2 {
public:
    Unk803C38D8();

    virtual ~Unk803C38D8() {} // at 0x8

    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(void* pArg, s32 mode); // at 0x18
    virtual void unk1C(void* pArg, s32 event); // at 0x1C
};

/**
 * @brief Object at vtable lbl_803C45E0, one of the state objects of a session
 *
 * TODO(fork): placeholder name; symbols.txt names its constructor and
 * destructor (`__ct__11Unk803C45E0Fv`, `__dt__11Unk803C45E0Fv`), which
 * RPTns_80230904 defines, and the .data block at lbl_803C45E0 holds that
 * vtable: the deleting destructor, then the five overrides, the last of which
 * is fn_80230904. RPTns_80234488 allocates it with `::operator new(0x58)`.
 */
class Unk803C45E0 : public Unk803C38D8 {
public:
    Unk803C45E0();

    virtual ~Unk803C45E0(); // at 0x8

public:
    //! Session mode: fn_80230E8C sets 2, and the case-5 and case-6 arms of
    //! fn_80230904 set 3 once the session is over
    s32 mMode;                   // at 0x4
    s32 mUnk08;                  // at 0x8
    char unk0C[0x10 - 0xC];      // at 0xC
    u32 mUnk10;                  // at 0x10
    char unk14[0x18 - 0x14];     // at 0x14
    //! Slot indices fn_80216D5C turns into the look-up table; fn_80230904
    //! swaps the first with the third while it counts a combo down, and tests
    //! bit 1 of the first
    s32 mSlotIndex[4];           // at 0x18
    //! Look-up table fn_80216D5C rebuilds from mSlotIndex
    u32 mLut[4];                 // at 0x28
    //! Points the case-5 arm counts up to 999; the case-5 and case-6 arms add
    //! it to mUnk3C and end the session at 50
    s32 mPoints;                 // at 0x38
    //! Shots the case-5 and case-6 arms count and add to mPoints
    s32 mUnk3C;                  // at 0x3C
    //! Count-down the case-7 arm decrements and clamps at 0
    s32 mUnk40;                  // at 0x40
    s32 mUnk44;                  // at 0x44
    s32 mUnk48;                  // at 0x48
    s32 mUnk4C;                  // at 0x4C
    f32 mUnk50;                  // at 0x50
    //! Combo counter: the case-2 and case-8 arms test it against 5 and 10
    s32 mUnk54;                  // at 0x54
};

/**
 * @brief Object whose deleting destructor RPTns_8022F1EC emits, vtable lbl_803C4570
 *
 * TODO(fork): placeholder name; nothing in the binary names the class.
 */
class Unk803C4570 : public Unk803C4668 {
public:
    /**
     * @brief Constructor
     */
    Unk803C4570();

    virtual ~Unk803C4570(); // at 0x8

public:
    char unk08[0x2C - 0x8];       // at 0x8
    TRPSndObject<4, 4>* mpSound;     // at 0x2C
    u8 unk30[0x34 - 0x30];        // at 0x30
    Unk803C17E8* mpModels[2];     // at 0x34
};

/**
 * @brief Object whose deleting destructor RPTns_8022F1EC emits, vtable lbl_803C4638
 *
 * TODO(fork): placeholder name; nothing in the binary names the class.
 */
class Unk803C4638 : public Unk803C38D8 {
public:
    Unk803C4638();

    virtual ~Unk803C4638(); // at 0x8

public:
    //! Unknown state; the constructor allocates 0x50 bytes for it
    char unk04[0x50 - 0x4]; // at 0x4
};

/**
 * @brief Object whose deleting destructor RPTns_8022F1EC emits, vtable lbl_803C4564
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor fn_80230280 runs the RP_DEBUG_STUB_2 constructor directly.
 */
class Unk803C4564 : public RP_DEBUG_STUB_2,
                    public RPTnsObjectPoolBase<Unk803C4564Entry> {
public:
    Unk803C4564();
    virtual ~Unk803C4564(); // at 0x8
};

//! @}

#endif
