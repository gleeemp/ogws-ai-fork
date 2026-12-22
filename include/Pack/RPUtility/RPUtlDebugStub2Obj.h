#ifndef RP_UTILITY_DEBUG_STUB_2_OBJ_H
#define RP_UTILITY_DEBUG_STUB_2_OBJ_H
#include <Pack/types_pack.h>

// Forward declarations
class RPGrpModel;

//! @addtogroup rp_utility
//! @{

/**
 * @brief Data the debug manager and its interface share (0x408 bytes)
 *
 * Evidence: the unit's functions keep 256 model pointers from 0x8 and a u16
 * count at 0x4, and RPBoxScene's RPBoxMainGameObj9C view has the same prefix
 * with its own fields from 0x40C.
 */
class Unk803C18C8Data {
public:
    u32 unk00;                 // at 0x0
    u16 mCount;                // at 0x4
    char unk06[0x8 - 0x6];      // at 0x6
    RPGrpModel* mpModels[256]; // at 0x8
};

/**
 * @brief Debug manager of the RP utility library (0x40C bytes)
 *
 * Evidence: fn_801C2E04 stores the interface table at 0x408, clears 0x0 and
 * 0x4 and publishes the object at 0x804BF6B8.
 *
 * TODO(fork): placeholder name, taken from the vtable label the object stores:
 * no string or symbol carries its name, and the unit calls it Unk801C2B64.
 * The vtable pointer is a member because the constructor that writes it is
 * still called as the C symbol fn_801C2E04 by RPBoxScene.
 */
class Unk803C18C8 : public Unk803C18C8Data {
public:
    void** mpVtbl; // at 0x408 (lbl_803C18C8)
};

/**
 * @brief Interface the table at 0x408 exposes
 *
 * The slots are the entries of lbl_803C18C8 in order; the deleting destructor
 * at 0x8 is fn_801C2E74.
 *
 * TODO(fork): the twelve slots are placeholders named by offset: their bodies
 * are still fn_ functions of this unit, because other units call slots 0x1C,
 * 0x24 and 0x28 by name.
 */
class Unk803C18C8Iface : public Unk803C18C8Data {
public:
    virtual ~Unk803C18C8Iface(); // at 0x8
    virtual void unk0C();       // at 0xC
    virtual void unk10();       // at 0x10
    virtual void unk14();       // at 0x14
    virtual void unk18();       // at 0x18
    virtual void unk1C();       // at 0x1C
    virtual void unk20();       // at 0x20
    virtual void unk24();       // at 0x24
    virtual void unk28();       // at 0x28
    virtual void unk2C();       // at 0x2C
    virtual void unk30();       // at 0x30
    virtual void unk34();       // at 0x34
};

//! @}

#endif
