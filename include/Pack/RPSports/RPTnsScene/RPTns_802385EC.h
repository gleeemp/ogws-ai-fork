#ifndef RP_TNS_SCENE_802385EC_H
#define RP_TNS_SCENE_802385EC_H
#include <Pack/RPSports/RPTnsScene/RPTns_8022F1EC.h>
#include <Pack/types_pack.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief Tennis match object driven through vtable lbl_803C48D0
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. The
 * vtable holds the deleting destructor fn_802389BC and then fn_8023895C,
 * fn_80238958, fn_80238944, fn_80238920 and fn_802385EC; the constructor is
 * fn_80238980, which runs the Unk803C38D8 constructor (fn_80216EA8) and then
 * installs lbl_803C48D0.
 *
 */
class Unk803C48D0 : public Unk803C38D8 {
public:
    Unk803C48D0();

    virtual ~Unk803C48D0(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(void* pArg, s32 mode); // at 0x18
    virtual void unk1C(void* pArg, s32 event); // at 0x1C

public:
    //! Match state: fn_80238944 sets 1, fn_80238920 sets 2 and fn_802385EC
    //! reads it as 2 or 3 and sets 3
    s32 mState; // at 0x4

private:
    char unk08[0x10 - 0x8]; // at 0x8

public:
    //! Cleared when the match starts
    s32 mUnk10; // at 0x10

private:
    char mUnk14[0x38 - 0x14]; // at 0x14

public:
    //! Words fn_8023895C resets; the third starts at ten
    s32 mUnk38; // at 0x38
    s32 mUnk3C; // at 0x3C
    s32 mUnk40; // at 0x40
    s32 mUnk44; // at 0x44
    f32 mUnk48; // at 0x48
};

//! @}

struct Unk80238A18At30 {
    char unk00[0x18]; // at 0x0
    s32 mUnk18;       // at 0x18
};

struct Unk80238A18At28 {
    char unk00[0x30]; // at 0x0
    Unk80238A18At30* mpUnk30; // at 0x30
    char unk34[0x44 - 0x34]; // at 0x34
    void* mpUnk44;    // at 0x44
};

#endif
