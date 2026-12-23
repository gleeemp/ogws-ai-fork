#ifndef RP_SPORTS_COMMON_801F9150_H
#define RP_SPORTS_COMMON_801F9150_H
#include <Pack/types_pack.h>

// Forward declarations
class RPGrpScreen;
class RPSysLytMenuFrame;

namespace EGG {
class Archive;
} // namespace EGG

//! @addtogroup rp_sports
//! @{

/**
 * @brief Common object created by fn_801FABB0 and held by lbl_804BF748
 * @details The object is 0x5CC bytes long and owns the layouts on the menu
 * scenes. Only its vtable and the members below are recovered so far.
 */
class Unk801F9150Obj {
public:
    virtual ~Unk801F9150Obj(); // at 0x8
    virtual void VF_0x0C();    // at 0xC

    /**
     * @brief Loads this object's resources
     *
     * @param pLocal Local archive of the current pack
     * @param pStaticLocal Static locale archive
     */
    virtual void VF_0x10(EGG::Archive* pLocal,
                         EGG::Archive* pStaticLocal); // at 0x10

    /**
     * @brief Hands this object the menu frame it animates
     *
     * @param pFrame Menu frame
     */
    virtual void VF_0x14(RPSysLytMenuFrame* pFrame); // at 0x14

    virtual void VF_0x18(); // at 0x18
    virtual void VF_0x1C(); // at 0x1C
    virtual void VF_0x20(); // at 0x20

public:
    //! State fn_801F96FC tests against 2
    s32 mUnk04; // at 0x4
    char unk08[0xC4 - 0x8]; // at 0x8
    //! Last index the cursor settled on
    s32 mUnkC4; // at 0xC4
    char unkC8[0xD0 - 0xC8]; // at 0xC8
    //! Index into the scene table lbl_80388608
    s32 mUnkD0; // at 0xD0
    char unkD4[0xD6 - 0xD4]; // at 0xD4
    //! Set once the cursor sound has played
    u8 mUnkD6; // at 0xD6
    char unkD7[0x5A0 - 0xD7]; // at 0xD7
    //! Screen the main scene hands this object in fn_801F96B4
    RPGrpScreen* mpUnk5A0; // at 0x5A0
    char unk5A4[0x5CC - 0x5A4]; // at 0x5A4
};

//! @}

#endif
