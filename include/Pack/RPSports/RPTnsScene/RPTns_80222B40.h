#ifndef RP_SPORTS_TNS_80222B40_H
#define RP_SPORTS_TNS_80222B40_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSportsSndObject.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/RPUtility/RPUtlModel.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief Object whose deleting destructor is in this unit, vtable lbl_803C40C8
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor fn_80224948 runs Unk803C17E8's constructor and stores
 * lbl_803C40C8, so it derives from Unk803C17E8.
 */
class Unk803C40C8 : public Unk803C17E8 {
public:
    virtual ~Unk803C40C8(); // at 0x8
};

/**
 * @brief Sound object the constructor allocates, vtable lbl_803C3D38
 *
 * TODO(fork): placeholder name, from its vtable label; nothing in the binary
 * names the class. fn_80224948 allocates 0x90 bytes and constructs it like
 * the bowling sound object RPBowBallSndObject, so it is the tennis sound
 * object: a sports sound object plus the three words at 0x84.
 */
class Unk803C3D38 : public RPSportsSndObject {
public:
    Unk803C3D38()
        : RPSportsSndObject(RPSndAudioMgr::instance()->getPlayer(),
                            RPSndAudioMgr::instance()->getSound3DManager(0),
                            FLAG_REMOTE_ALL),
          field_0x84(0),
          field_0x88(0),
          field_0x8C(0) {}

    virtual ~Unk803C3D38();

    u32 field_0x84; // at 0x84
    u32 field_0x88; // at 0x88
    u32 field_0x8C; // at 0x8C
};

/**
 * @brief Object whose deleting destructor is in this unit, vtable lbl_803C4108
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor fn_802253F4 runs Unk803C4668's constructor fn_80232A34 and then
 * stores lbl_803C4108, so it derives from Unk803C4668.
 */
class Unk803C4108 : public Unk803C4668 {
public:
    virtual ~Unk803C4108(); // at 0x8

public:
    Unk803C17E8* mpUnk08; // at 0x8
    void* mpUnk0C;        // at 0xC
};

//! @}

#endif
