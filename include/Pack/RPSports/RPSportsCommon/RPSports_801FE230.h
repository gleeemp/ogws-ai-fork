#ifndef RP_SPORTS_801FE230_H
#define RP_SPORTS_801FE230_H
#include <Pack/types_pack.h>

#include <egg/core.h>

#include <nw4r/math/math_types.h>

// Forward declarations
class RPGrpModel;
class RPSysEffect;
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysLytResAccessor;
class RPSysMessage;
class RPSysSaveDataMgr;
struct Unk801CDD90;
struct UnkButtonA;

namespace nw4r {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw4r

//! @addtogroup rp_sports
//! @{

/**
 * @brief Layout frame cursor embedded at 0xC8 of Unk801FE230
 * @details The same object as RPUtlLytFrameCursor in RPUtlLytFrameCursor.cpp:
 * 0x258 bytes, vtable lbl_803C1B48. Only its first slot is used here; it is
 * fn_801C9CFC, which creates the cursor's layout in the heap the caller gives
 * it.
 * TODO(fork): placeholder name; the frame cursor's own unit still defines this
 * object as a local struct, so the shared header has to come from there.
 */
class Unk801FE230Cursor {
public:
    /**
     * @brief Creates the cursor's layout
     *
     * @param pHeap Heap to create the layout in
     */
    virtual void create(EGG::Heap* pHeap); // at 0x8

private:
    char unk04[0x258 - 0x4]; // at 0x4
};

/**
 * @brief Mii face expression switcher (0x14 bytes)
 * @details Allocated by the layouts that own one (RPGolAvatar, RPBsbFieldCloud,
 * RPBoxGlove, RPBow_8031EFE4, RPSportsLytIntroMedal). fn_801FFD00 counts
 * mTimer down against mInterval and picks the next expression from
 * lbl_80389610 or at random through RPUtlRandom.
 */
class Unk801FE230Expression {
public:
    RPGrpModel* mpModel; // at 0x0
    s32 mUnk04;          // at 0x4
    s32 mState;          // at 0x8
    f32 mTimer;          // at 0xC
    f32 mInterval;       // at 0x10
};

/**
 * @brief Menu layout part held at 0x7C of the sports manager (lbl_804BF730)
 * @details fn_801FFCAC gives it its button object, fn_801FF9D0 attaches one of
 * the part's panes to it, fn_801FF94C sets the button byte at 0x21, and
 * fn_801FFA18 / fn_801FFC74 draw and release it.
 * TODO(fork): placeholder name.
 */
class Unk801FE230Part {
public:
    s32 mUnk00;           // at 0x0
    UnkButtonA* mpButton; // at 0x4
    s32 mState;           // at 0x8
    char unk0C[0x4];      // at 0xC
};

/**
 * @brief Object reset by fn_801FFEC0, held at 0x84 of the sports manager
 * @details Reached only from RPSportsLytIntroMedal here.
 * TODO(fork): placeholder name; the three members are all this unit reads.
 */
class Unk801FE230Medal {
public:
    char unk00[0x18];      // at 0x0
    u32 mUnk18;            // at 0x18
    char unk1C[0x6C - 0x1C]; // at 0x1C
    u32 mUnk6C;            // at 0x6C
    char unk70[0x84 - 0x70]; // at 0x70
    s32 mUnk84;            // at 0x84
};

/**
 * @brief Effect resource owner (lbl_804BF720), as seen by this unit
 * @details Only its effect creator is read here.
 * TODO(fork): placeholder name; the unit that owns lbl_804BF720 has not
 * declared this object yet.
 */
class Unk801FE230EffectRes {
public:
    char unk00[0x34];                // at 0x0
    RPSysEffectCreator* mpCreator;   // at 0x34
};

/**
 * @brief Eight parameter words of a training game icon
 */
struct Unk801FE230IconData {
    u32 mWords[8]; // at 0x0
};

/**
 * @brief Icon parameter block copied by fn_802005BC (0x24 bytes)
 * @details fn_80206AE8 constructs it and fn_80206A30 destroys it, so it
 * starts with a vtable pointer; fn_80200418 fills the eight words from an
 * fn_801F90E0 record.
 * TODO(fork): placeholder name.
 */
class Unk801FE230IconParams {
public:
    virtual ~Unk801FE230IconParams(); // at 0x8

    Unk801FE230IconData mData; // at 0x4
};

/**
 * @brief Training menu game icon, as seen by this unit
 * @details Held in the icon array at 0x70 of the manager fn_80200418 walks.
 * TODO(fork): placeholder name; fn_801FFFBC (0x45C) is its own method.
 */
class Unk801FE230Icon {
public:
    char unk00[0x44];          // at 0x0
    Unk801FE230IconData mData; // at 0x44
};

/**
 * @brief Global game state object (lbl_804BF708), as seen by this unit
 * @details Five other units view the same object as GolSys / UnkGolSys /
 * Unk80313F60Mode; none of those is declared yet.
 * TODO(fork): placeholder name.
 */
struct Unk801FE230Sys {
    char unk00[0x4]; // at 0x0
    s32 mMode;       // at 0x4
    s32 mState;      // at 0x8
    s32 mOffset;     // at 0xC
};

/**
 * @brief Training menu object of RPSportsTrainingMenuScene
 * @details The scene holds it at 0x6C (RPSportsTrainingMenuScene.cpp). Its
 * strings ("training.arc", "training_00.brlyt", "sports_message.bmg",
 * "Effect/sports_training.breff") name the resources it loads.
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
class Unk801FE230 {
public:
    char unk00[0x4];             // at 0x0
    s32 mUnk04;                  // at 0x4
    u32 mUnk08;                  // at 0x8
    char unk0C[0x20 - 0xC];      // at 0xC
    s32 mUnk20;                  // at 0x20
    Unk801CDD90* mpUnk24;        // at 0x24
    char unk28[0x64 - 0x28];     // at 0x28
    Unk801CDD90* mpUnk64;        // at 0x64
    char unk68[0x84 - 0x68];     // at 0x68
    s32 mUnk84;                  // at 0x84
    u32 mUnk88;                  // at 0x88
    char unk8C[0x90 - 0x8C];     // at 0x8C
    u32 mUnk90;                  // at 0x90
    s32 mUnk94;                  // at 0x94
    u8 mUnk98;                   // at 0x98
    u8 mUnk99;                   // at 0x99
    u8 mUnk9A;                   // at 0x9A
    char unk9B[0xA4 - 0x9B];     // at 0x9B
    nw4r::lyt::Pane* mpPane;     // at 0xA4
    nw4r::math::VEC2 mCursorPos; // at 0xA8
    nw4r::math::VEC2 mCursorNorm; // at 0xB0
    char unkB8[0xBC - 0xB8];     // at 0xB8
    RPSysLayout* mpLayout;       // at 0xBC
    void* mpUnkC0;               // at 0xC0
    RPSysLytAnmObj* mpAnmObj;    // at 0xC4
    Unk801FE230Cursor mCursor;   // at 0xC8
    RPSysLytResAccessor* mpAccessor; // at 0x320
    RPSysMessage* mpCourseMsg;   // at 0x324
    RPSysMessage* mpTitleMsg;    // at 0x328
    u8 mGameOpen[0xF];           // at 0x32C
    char unk33B[0x33C - 0x33B];  // at 0x33B
    s32 mUnk33C;                 // at 0x33C
    RPSysSaveDataMgr* mpSaveDataMgr; // at 0x340
    RPSysEffect* mpEffect;       // at 0x344
};

//! @}

#endif
