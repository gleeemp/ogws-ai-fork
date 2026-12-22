#ifndef RP_SPORTS_TNS_8022F1EC_H
#define RP_SPORTS_TNS_8022F1EC_H
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118_inline.h>
#include <Pack/types_pack.h>

//! @addtogroup rp_tns_scene
//! @{

// Forward declarations
struct TListNodeList80230574;
struct Unk803C4564Entry;
template <int N> class TRPSndObject;
class Unk803C17E8;

/**
 * @brief Debug stub base of the objects below, vtable lbl_803C38D8
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor is fn_80216EA8 and its vtable sits in RPTns_802151B4's .data.
 * The empty destructor is inline in the original: inlined into a derived
 * deleting destructor it leaves two checks of `this`, as the bytes show.
 */
class Unk803C38D8 : public RP_DEBUG_STUB_2 {
public:
    virtual ~Unk803C38D8() {} // at 0x8
};

/**
 * @brief Object whose deleting destructor RPTns_8022F1EC emits, vtable lbl_803C45E0
 *
 * TODO(fork): placeholder name; nothing in the binary names the class.
 */
class Unk803C45E0 : public Unk803C38D8 {
public:
    virtual ~Unk803C45E0(); // at 0x8
};

/**
 * @brief Object whose deleting destructor RPTns_8022F1EC emits, vtable lbl_803C4570
 *
 * TODO(fork): placeholder name; nothing in the binary names the class.
 */
class Unk803C4570 : public Unk803C4668 {
public:
    virtual ~Unk803C4570(); // at 0x8

public:
    char unk08[0x2C - 0x8];       // at 0x8
    TRPSndObject<4>* mpSound;     // at 0x2C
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
    virtual ~Unk803C4638(); // at 0x8
};

/**
 * @brief Object whose deleting destructor RPTns_8022F1EC emits, vtable lbl_803C4564
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor fn_80230280 runs the RP_DEBUG_STUB_2 constructor directly.
 */
class Unk803C4564 : public RP_DEBUG_STUB_2 {
public:
    Unk803C4564();
    virtual ~Unk803C4564(); // at 0x8

public:
    Unk803C4564Entry** mppEffectEntries;    // at 0x4
    s32 mCount;                             // at 0x8
    TListNodeList80230574* mpNodeList[2];   // at 0xC
};

//! @}

#endif
