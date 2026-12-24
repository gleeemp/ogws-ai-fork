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
class RPSysLytTextBox;
class RPSysMessage;
class RPSysSaveDataMgr;
struct Unk801CDD90;
struct Unk801CBB00;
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
 * fn_801C9CFC, which mounts the caller's archive and creates the cursor's
 * layout from it. Callers pass either a heap (RPSports_801FE230) or an archive
 * (fn_802059D4), so the slot's parameter stays an opaque pointer.
 * TODO(fork): placeholder name; the frame cursor's own unit still defines this
 * object as a local struct, so the shared header has to come from there.
 */
class Unk801FE230Cursor {
public:
    /**
     * @brief Creates the cursor's layout
     *
     * @param pArg Heap the layout is created in, or the archive it is mounted from
     */
    virtual void create(void* pArg); // at 0x8
    //! Resets the cursor animation state
    virtual void reset(); // at 0xC
    //! Advances the cursor state machine and recalculates its layout
    virtual void calc(); // at 0x10
    //! Draws the cursor's layout when it is ready
    virtual void draw(); // at 0x14
    // TODO(fork): the slots at 0x18 (empty fn_801C348C) and 0x1C (null) are
    // not recovered.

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
 * @details The last two words are read back as the menu index and the game
 * id (fn_801FFFBC, fn_801FFEE0).
 */
struct Unk801FE230IconData {
    u32 mWords[6]; // at 0x0
    s32 mIdx;      // at 0x18
    u32 mId;       // at 0x1C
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
    u32* mpVtbl;              // at 0x0 (lbl_803C34D8)
    Unk801FE230IconData mData; // at 0x4
};

/**
 * @brief Training menu game icon, as seen by this unit
 * @details Held in the icon array at 0x70 of the manager fn_80200418 walks.
 * TODO(fork): placeholder name; fn_801FFFBC (0x45C) is its own method.
 */
class RPSysLytWindow;
class RPSysLytPicture;

/**
 * @brief Object at 0x38 of a training game icon
 * TODO(fork): placeholder name; only its message holder is read here.
 */
struct Unk801FE230IconOwner {
    char unk00[0x20];        // at 0x0
    RPSysMessage* mpMessage; // at 0x20
};

class Unk801FE230Icon {
public:
    RPSysLayout* mpLayout;          // at 0x0
    RPSysLytAnmObj* mpAnm;          // at 0x4
    nw4r::lyt::Pane* mpPane8;       // at 0x8
    nw4r::lyt::Pane* mpPaneC;       // at 0xC
    nw4r::lyt::Pane* mpPane;        // at 0x10
    RPSysLytPicture* mpPicture14;   // at 0x14
    u32 mUnk18;                     // at 0x18
    RPSysLytWindow* mpWindow1C;     // at 0x1C
    RPSysLytTextBox* mpText20;      // at 0x20
    RPSysLytTextBox* mpText24;      // at 0x24
    RPSysLytTextBox* mpText28;      // at 0x28
    RPSysLytTextBox* mpText2C;      // at 0x2C
    RPSysLytTextBox* mpText30;      // at 0x30
    RPSysEffect* mpEffect;          // at 0x34
    Unk801FE230IconOwner* mpOwner;  // at 0x38
    u8 mUnk3C[0x40 - 0x3C];         // at 0x3C
    Unk801FE230IconParams mParams;  // at 0x40
    wchar_t mValueText0[0x80];      // at 0x64
    wchar_t mValueText1[0x80];      // at 0x164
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
    //! Initializes the layout accessor and cursor counters
    virtual void init(); // at 0x8
    virtual void v0C();  // at 0xC
    virtual void v10();  // at 0x10
    //! Updates the object's counter and sub-objects
    virtual void update(); // at 0x14
    //! Draws the object's layout
    virtual void draw(); // at 0x18
    virtual void v1C();  // at 0x1C

    s32 mUnk04;                  // at 0x4
    s32 mUnk08;                  // at 0x8
    RPSysLytTextBox* mpTextBoxes[5]; // at 0xC
    s32 mUnk20;                  // at 0x20
    Unk801CDD90* mpUnk24;        // at 0x24
    char unk28[0x64 - 0x28];     // at 0x28
    Unk801CDD90* mpUnk64;        // at 0x64
    char unk68[0x70 - 0x68];     // at 0x68
    union {
        //! Icon array walked by fn_80200418
        Unk801FE230Icon* mpIcons[4]; // at 0x70
        struct {
            char unk70[0x7C - 0x70]; // at 0x70
            Unk801CDD90* mpTable;    // at 0x7C
        } mTable;
    };
    union {
        //! Icon count read by fn_80200418
        s32 mUnk80;              // at 0x80
        Unk801CBB00* mpObj80;    // at 0x80
    };
    s32 mUnk84;                  // at 0x84
    u32 mUnk88;                  // at 0x88
    char unk8C[0x90 - 0x8C];     // at 0x8C
    u32 mUnk90;                  // at 0x90
    s32 mUnk94;                  // at 0x94
    u8 mUnk98;                   // at 0x98
    u8 mUnk99;                   // at 0x99
    u8 mUnk9A;                   // at 0x9A
    char unk9B[0x9C - 0x9B];     // at 0x9B
    s32 mUnk9C;                  // at 0x9C
    void* mUnkA0;                // at 0xA0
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
