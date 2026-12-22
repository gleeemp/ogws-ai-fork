#ifndef RP_TNS_SCENE_8022EBA4_H
#define RP_TNS_SCENE_8022EBA4_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802178E0.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief Tennis scene object with the state copy buffer, vtable lbl_803C4478
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor fn_8022EE0C runs the Unk803C38F8 constructor, stores this vtable
 * and allocates the buffer at 0x358, so it derives from Unk803C38F8. The
 * object is 0x35C bytes long: fn_8022ECEC/fn_8022ECF8 copy that many bytes
 * between it and the buffer, which holds four copies (0xD70 bytes). Its
 * vtable lbl_803C4478 has the same slots as Unk803C38F8's, with the
 * overrides this unit emits.
 */
class Unk803C4478 : public Unk803C38F8 {
public:
    u8* mpBuffer; // at 0x358
};

//! @}

#endif
