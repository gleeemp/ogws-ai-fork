#ifndef RP_SPORTS_GOL_MAIN_H
#define RP_SPORTS_GOL_MAIN_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGol_802AD660.h>

//! @addtogroup rp_gol
//! @{

// Forward declarations
class RPGolScene;

/**
 * @brief The 0x14-byte object at lbl_804BF850, vtable __vt__13UnkGolMainObj
 * @details RP_DEBUG_STUB_1 is its base: fn_8028E858 allocates 0x14 bytes and
 * calls __ct__15RP_DEBUG_STUB_1Fv before storing the vtable. Its deleting
 * destructor (fn_8028E760) has two null checks, one per level, so the object
 * derives through a class with an inline destructor: RPGolStubHead is the head
 * already declared over RP_DEBUG_STUB_1 for that (RPGol_802AD660.h), reused
 * rather than declared a second time. The fields at 0x10 and 0x11 are the
 * ones RPGolDrawManager.cpp reads and RPGol_802AAF88.cpp writes.
 */
class UnkGolMainObj : public RPGolStubHead {
public:
    /**
     * @brief Constructor
     */
    UnkGolMainObj() {}

    /**
     * @brief Destructor
     */
    virtual ~UnkGolMainObj(); // at 0x8

    //! The scene this object belongs to, the one RPGolScene::fn_8028DFF0
    //! stores here
    RPGolScene* unk04; // at 0x4

    char unk08[0xC - 0x8]; // at 0x8
    u32 mUnk0C;            // at 0xC (position passed to the tutorial window)
    char unk10[0x14 - 0x10]; // at 0x10
};

//! @}

#endif
