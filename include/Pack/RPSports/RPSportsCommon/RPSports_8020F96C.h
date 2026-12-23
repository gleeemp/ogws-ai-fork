#ifndef RP_SPORTS_8020F96C_H
#define RP_SPORTS_8020F96C_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlLytBase.h>

#include <nw4r/math.h>

// Forward declarations
namespace EGG {
class Archive;
}
class Unk8020B340;
namespace nw4r {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw4r
class RPGrpScreen;
class RPSysEffect;
class RPSysKokeshiIcon;
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysMessage;
class RPSysLytBounding;
class RPSysLytResAccessor;
struct UnkButtonA;
struct Unk801CBB00;

/**
 * @brief Builds the layout frame cursor at the given address
 *
 * @param pCursor Cursor storage
 * @return The same cursor
 */
extern "C" void* fn_801C9C8C(void* pCursor);

//! @addtogroup rp_sports
//! @{

/**
 * @brief Sub-object at 0x314 of the sports common object, as seen by this unit
 *
 * Allocated with a size of 0x19F8 in fn_80211A80. Only the members this unit
 * touches are named.
 *
 * TODO(fork): placeholder name; the class is not named in the binary.
 */
class Unk803C36C8Sound {
public:
    char unk00[0x1970];                 // at 0x0
    u32 mUnk1970;                       // at 0x1970
    u32 mUnk1974;                       // at 0x1974
    u32 mUnk1978;                       // at 0x1978
    char unk197C[0x1994 - 0x197C];      // at 0x197C
    s32 mUnk1994;                       // at 0x1994
    char unk1998[0x19E0 - 0x1998];      // at 0x1998
    u8 mUnk19E0;                        // at 0x19E0
};

/**
 * @brief Sports common interface object of a scene, at 0x44 of the scene
 *
 * The object is allocated with a size of 0x348 (RPSportsPhysicalResultScene,
 * fn_801ED4F8's configure step) and its vtable is lbl_803C36C8, whose six
 * slots (0x8..0x1C) are declared below.
 *
 * TODO(fork): placeholder name, taken from the vtable. The slots' names and
 * the members the matched code does not touch are still unknown.
 */
class Unk803C36C8 {
public:
    /**
     * @brief Constructor
     */
    Unk803C36C8() {
        fn_801C9C8C(&mCursor);
    }

    virtual void unk08();                                            // at 0x8
    virtual void unk0C(EGG::Archive* pCommon, EGG::Archive* pLocal,
                       EGG::Archive* pStaticLocal);                  // at 0xC
    virtual void unk10(RPGrpScreen* pScreen);                        // at 0x10
    virtual void unk14();                                            // at 0x14
    virtual void unk18();                                            // at 0x18
    virtual void unk1C();                                            // at 0x1C

    s32 mState;                         // at 0x4
    s32 mUnk08;                         // at 0x8
    s32 mUnk0C;                         // at 0xC
    void* mpUnk10;                      // at 0x10
    Unk801CBB00* mpUnk14[2];            // at 0x14
    void* mpUnk1C;                      // at 0x1C
    Unk801CBB00* mpUnk20[8];            // at 0x20
    nw4r::lyt::Pane* mpPane;            // at 0x40
    nw4r::lyt::Pane* mpUnk44;           // at 0x44
    nw4r::lyt::Pane* mpUnk48;           // at 0x48
    nw4r::lyt::Pane* mpUnk4C;           // at 0x4C
    nw4r::lyt::Pane* mpUnk50;           // at 0x50
    nw4r::lyt::Pane* mpUnk54;           // at 0x54
    nw4r::lyt::Pane* mpUnk58;           // at 0x58
    s32 mAnmFrameRange;                 // at 0x5C
    s32 mUnk60;                         // at 0x60
    char unk64[0x68 - 0x64];            // at 0x64
    s32 mUnk68;                         // at 0x68
    s32 mUnk6C;                         // at 0x6C
    u8 mUnk70;                          // at 0x70
    u8 mUnk71;                          // at 0x71
    u8 mUnk72;                          // at 0x72
    u8 pad73;                           // at 0x73
    u32 mUnk74;                         // at 0x74
    RPSysLytBounding* mpUnk78;          // at 0x78
    nw4r::math::VEC2 mUnk7C;            // at 0x7C
    nw4r::math::VEC2 mUnk84;            // at 0x84
    RPGrpScreen* mpScreen;              // at 0x8C
    RPSysLayout* mpLayout;              // at 0x90
    RPSysLayout* mpUnk94;               // at 0x94
    char unk98[0x9C - 0x98];            // at 0x98
    RPSysLytAnmObj* mpAnm9C;            // at 0x9C
    RPSysLytAnmObj* mpAnmA0;            // at 0xA0
    RPUtlLytBase mCursor;              // at 0xA4 (RPUtlLytFrameCursor: 0x258 bytes
                                        //   built by fn_801C9C8C, draw is slot +0x14)
    char unkA8[0x2FC - 0xA8];           // at 0xA8
    RPSysLytResAccessor* mpResAccessor; // at 0x2FC
    char unk300[0x304 - 0x300];         // at 0x300
    RPSysMessage* mpMessage;           // at 0x304
    void* mpUnk308;                     // at 0x308
    RPSysKokeshiIcon* mpIcon;           // at 0x30C
    void* mpUnk310;                     // at 0x310
    Unk803C36C8Sound* mpUnk314;         // at 0x314
    char unk318[0x330 - 0x318];         // at 0x318
    void* mpCommonFile;                // at 0x330
    UnkButtonA* mpButton;               // at 0x334
    void* mpUnk338;                     // at 0x338
    RPSysEffect* mpEffect33C;           // at 0x33C
    RPSysEffect* mpEffect340;           // at 0x340 (both created in unk0C)
    s32 mUnk344;                        // at 0x344
};

//! @}

#endif
