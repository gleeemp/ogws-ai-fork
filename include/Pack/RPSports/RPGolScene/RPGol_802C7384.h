#ifndef RP_SPORTS_GOL_802C7384_H
#define RP_SPORTS_GOL_802C7384_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCamera.h>

//! @addtogroup rp_gol_scene
//! @{

/**
 * @brief Parameter whose depth RPGolCameraC7384::unk0C measures
 * @details unk0C reads the pointer at 0x4C and hands it to fn_8029BD90,
 * which reads three floats from it, so the member is a vector.
 *
 * fabricated: the parameter's class is unnamed in the binary. The layout is
 * the one the function reads.
 */
struct RPGolCameraC7384Param {
    char unk00[0x4C];          // at 0x0
    nw4r::math::VEC3* mpUnk4C; // at 0x4C
};

/**
 * @brief Camera of the RPGol_802C7384 unit
 * @details The object the camera manager keeps at +0x20: the manager's constructor
 * (RPGolCameraManager.cpp) allocates 0x48 bytes and calls this constructor,
 * which sets the state to 3 and makes the camera orbit its target. It adds
 * no data member. Its vtable is __vt__16RPGolCameraC7384 (0x803C8938): the
 * deleting destructor at 0x8, unk0C at 0xC, the base's Reset at 0x10,
 * unk14 at 0x14, unk18 at 0x18 and unk1C at 0x1C.
 *
 * fabricated: the class is unnamed in the binary. It is named after its unit
 * and the address of its first function, like RPGolCameraC445C.
 */
class RPGolCameraC7384 : public RPGolCamera {
public:
    /**
     * @brief Constructor
     */
    RPGolCameraC7384();

    /**
     * @brief Destructor
     */
    virtual ~RPGolCameraC7384(); // at 0x8 (the deleting destructor fn_802C7600)

    virtual f32 unk0C(void* pObj);             // at 0xC
    virtual void unk14();                     // at 0x14
    virtual void unk18(const RPGolCamera* pSrc); // at 0x18
    virtual void unk1C();                     // at 0x1C
};

//! @}

#endif
