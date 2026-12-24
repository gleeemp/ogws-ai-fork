#ifndef RP_UTILITY_MODEL_DEBUG_OBJ_H
#define RP_UTILITY_MODEL_DEBUG_OBJ_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

// Forward declarations
class RPGrpModel;

//! @addtogroup rp_utility
//! @{

/******************************************************************************
 *
 * RPUtlModelDebugObj
 *
 ******************************************************************************/

/**
 * @brief Object that owns one model and acts on it on request (0x8 bytes)
 *
 * Evidence: RPUtlModelDebug.cpp defines its constructor (which runs
 * RP_DEBUG_STUB_1's and clears the model pointer), its destructor (the deleting
 * destructor the object's vtable carries at 0x8, lbl_803C1870) and fn_801C1838,
 * which creates the model into 0x4.
 *
 * TODO(fork): placeholder name, taken from the vtable label the object stores:
 * the unit calls it UnkModelDebug and no string or symbol carries its name.
 * The operations it offers are still fn_ functions in the unit (an entry, a
 * calculation, a frame update, a scale, a bound and a model creation).
 */
class Unk803C1870 : public RP_DEBUG_STUB_1 {
public:
    Unk803C1870();
    virtual ~Unk803C1870(); // at 0x8

    RPGrpModel* mpModel; // at 0x4
};

/**
 * @brief Object the field clouds allocate (0xC bytes): the object above with
 * their own slots and flag
 *
 * Its constructor runs Unk803C1870's, stores its own vtable and clears the
 * flag at 0x8 (RPBsbFieldCloud.cpp inlines it in `new RPUtlModelDebugObj()`).
 * The slots of that
 * vtable (lbl_803C54B8) are fn_8025654C at 0xC, fn_802564FC at 0x10,
 * fn_802564F8 at 0x14, fn_802564F4 at 0x18 and fn_802564B4 at 0x1C, which
 * RPBsbFieldScore.cpp calls.
 *
 * TODO(fork): placeholder name, and the slots are still fn_ functions of the
 * units that define them.
 */
class RPUtlModelDebugObj : public Unk803C1870 {
public:
    RPUtlModelDebugObj() : mUnk8(false) {}
    virtual void unk0C(const char* pName, const char* pModelName); // at 0xC
    virtual void unk10(const char* pName, const char* pModelName); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C

    bool mUnk8; // at 0x8
};

//! @}

#endif
