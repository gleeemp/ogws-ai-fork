#ifndef RP_SPORTS_GOL_802B831C_H
#define RP_SPORTS_GOL_802B831C_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCamera.h>

//! @addtogroup rp_gol_scene
//! @{
//! The two classes are declared in reverse vtable order: MWCC emits a class's
//! vtable after the ones of the classes declared below it, so RPGolCameraB8474
//! comes first to leave RPGolCameraB831C's vtable at lbl_803C8360, where the
//! binary has it.

/**
 * @brief Camera of the RPGol_802B831C unit whose vtable is lbl_803C8380
 * @details The second vtable of the unit: it holds this class's
 * deleting destructor at 0x8 and its override of unk1C at 0x1C, and the
 * base's implementations elsewhere (Reset included). The constructor is
 * fn_802B8478, sets the camera state to 7 and initializes the view matrix to
 * the identity with the position 100 units ahead.
 *
 * fabricated: the class is unnamed in the binary. It is named after its unit
 * and the address of its first function, and it adds no data member to
 * RPGolCamera.
 */
class RPGolCameraB8474 : public RPGolCamera {
public:
    /**
     * @brief Constructor
     */
    RPGolCameraB8474();

    /**
     * @brief Destructor
     */
    virtual ~RPGolCameraB8474(); // at 0x8 (the deleting destructor fn_802B8508)

    //! at 0x1C: empty (fn_802B8474)
    virtual void unk1C();
};

/**
 * @brief Camera of the RPGol_802B831C unit whose vtable is lbl_803C8360
 * @details The second of the two cameras this unit owns: its vtable holds
 * this class's deleting destructor at 0x8, its override of Reset at 0x10 and
 * its override of unk1C at 0x1C, and the base's implementations elsewhere.
 * The constructor is fn_802B83D0 and sets the camera state to 8.
 *
 * fabricated: the class is unnamed in the binary. It is named after its unit
 * and the address of its first function, like RPGolCameraC445C, and it adds
 * no data member to RPGolCamera.
 */
class RPGolCameraB831C : public RPGolCamera {
public:
    /**
     * @brief Constructor
     */
    RPGolCameraB831C();

    /**
     * @brief Destructor
     */
    virtual ~RPGolCameraB831C(); // at 0x8 (the deleting destructor fn_802B8414)

    //! at 0x10: places the camera behind the object it follows (fn_802B8320)
    virtual void Reset();

    //! at 0x1C: empty (fn_802B831C)
    virtual void unk1C();
};

//! @}

#endif
