#ifndef RP_TNS_SCENE_80248050_H
#define RP_TNS_SCENE_80248050_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>

#include <nw4r/math.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief Tennis scene object, vtable lbl_803C4E10
 *
 * TODO(fork): placeholder name, from the unit; nothing in the binary names the
 * class. Its constructor fn_802483D4 runs Unk803C42A8's constructor and stores
 * the vtable at 0x0. The vtable's slots are the destructor at 0x8 and the
 * overrides at 0xC, 0x10, 0x14 and 0x1C; 0x18 and 0x20 stay the base's. The
 * members from 0x60 are the match timer, the index into the two tables and the
 * tables themselves.
 */
class Unk80248050 : public Unk803C42A8 {
public:
    Unk80248050();
    virtual ~Unk80248050(); // at 0x8
    virtual void unk0C();   // at 0xC
    virtual void unk10();   // at 0x10
    virtual void unk14();   // at 0x14
    virtual void unk1C();   // at 0x1C

public:
    s32 mTimer;                     // at 0x60
    s32 mIndex;                     // at 0x64
    nw4r::math::VEC3* mpPosArray;    // at 0x68
    nw4r::math::MTX33* mpEntryArray; // at 0x6C
};

//! @}

#endif
