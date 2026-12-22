#ifndef RP_SPORTS_TNS_80214F44_H
#define RP_SPORTS_TNS_80214F44_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

//! @addtogroup rp_tns_scene
//! @{

// Forward declarations
class Unk803C4658;
class Unk803C4B30;
class Unk803C43E4;
struct RPTnsSndInfoHolder;

//! Sound object of one player, kept in the context's table at 0x18
class RPTnsSndObject;

/**
 * @brief Context object the tennis scene keeps at lbl_804BF768, vtable __vt__11Unk803C3870
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its constructor
 * is inlined into fn_80215000, which allocates 0x40 bytes for it and clears the word at
 * 0x10; its deleting destructor stores the vtable, tears down the sound archive and the
 * game resources and then runs RP_DEBUG_STUB_2's destructor with freeFlag 0, so it is
 * the class between the scene context object and RP_DEBUG_STUB_2.
 *
 * RPTnsScene keeps the one instance at 0x9C of its scene object and passes it to the
 * per-frame functions of RPTns_8021462C and RPTns_80214B64.
 */
class Unk803C3870 : public RP_DEBUG_STUB_2 {
public:
    Unk803C3870() : mUnk10(0) {}

    virtual ~Unk803C3870(); // at 0x8

public:
    f32 mUnk04;              // at 0x4
    s32 mUnk08;              // at 0x8
    s32 mUnk0C;              // at 0xC
    s32 mUnk10;              // at 0x10
    //! Scene node whose 0x18 is the tennis scene, read by RPTns_8024B3BC
    Unk803C4658* mpUnk14;    // at 0x14
    //! The sound objects of the scene, one per player from element 1 up: every
    //! reader indexes them as `[player + 1]` (fn_8021D2D0, RPTns_80244D94 and
    //! the widgets of RPTns_80235CD0), and RPTns_80233F68 tests the word at
    //! 0x30 of elements 1 to 4 for the players still in the match.
    RPTnsSndObject** mppSndObject; // at 0x18
    Unk803C43E4* mpUnk1C;    // at 0x1C
    void* mpUnk20;           // at 0x20
    //! Sound info holder the scene reads and updates
    RPTnsSndInfoHolder* mpInfoHolder; // at 0x24
    //! Menu widget the state changes drive (fn_80233168, fn_802330D0)
    void* mpUnk28;           // at 0x28
    void* mpUnk2C;           // at 0x2C
    Unk803C4B30* mpUnk30;    // at 0x30
    char unk34[0x38 - 0x34]; // at 0x34
    void* mpUnk38;           // at 0x38
    void* mpUnk3C;           // at 0x3C
};

/**
 * @brief RPSndAudioActorBase part of the sound actor this unit turns down
 *
 * Declared by hand because RPSndAudioActorBase leaves six of its virtual functions
 * pure, and the unit only reads the interpolated volume at 0x20. The layout is that
 * class's: the disposer's words fill 0x0..0x10, the silenced flag sits at 0x10, the
 * actor word and its list link at 0x14, and the volume interpolator at 0x20.
 */
struct Unk80215054ActorBase {
    char unk00[0x10];          // at 0x0
    bool mIsSilenced;          // at 0x10
    char unk14[0x20 - 0x14];   // at 0x14
    RPSndMoveValueF32 mVolume; // at 0x20
};

/**
 * @brief Sound actor whose handles this unit turns down to its own volume
 *
 * The layout is TRPSndAudioActorBaseWithHandles<4, 4>: the actor part above ends at
 * 0x3C, where the handle set keeps its vtable, its count at 0x40 and its
 * nw4r::snd::SoundHandle values at 0x48.
 *
 * TODO(fork): placeholder name; nothing in the binary names the actor, and no
 * recovered constructor fixes its handle count, so eight stands for the array the
 * loop indexes (the count it walks comes from the object at run time).
 */
struct Unk80215054SndActor : public Unk80215054ActorBase,
                             public TRPSndAudioHandles<8> {
public:
    using TRPSndAudioHandles<8>::mHandleCount;
    using TRPSndAudioHandles<8>::mSoundHandles;
};

//! Context object of the tennis scene, created by fn_80215000
extern Unk803C3870* lbl_804BF768;

//! @}

#endif
