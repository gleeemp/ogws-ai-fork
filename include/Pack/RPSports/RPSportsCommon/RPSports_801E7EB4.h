#ifndef RP_SPORTS_801E7EB4_H
#define RP_SPORTS_801E7EB4_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/IRPSysHostIOSocket.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

#include <egg/core/eggController.h>
#include <egg/math/eggVector.h>

// Forward declarations
class RPGrpCamera;
class RPGrpModel;
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysLytResAccessor;
class RPSysMessage;
class RPSysLytMenuFrame;

namespace nw4r {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw4r

struct RPSportsLogoModelCallback;

typedef void (RPSportsLogoModelCallback::*Callback)(void);

/**
 * @brief Callback list with three parallel pointer-to-member-function arrays
 * @details Built by RPSportsLogoModel.cpp, whose entry setters and runners
 * take it; shared here so this unit's state objects are the declared class
 * instead of offset views.
 */
struct RPSportsLogoModelCallback {
    s32 m0;     // at 0x0
    s32 m4;     // at 0x4
    s32 m8;     // at 0x8
    s32 mC;     // at 0xC
    u8 m10;     // at 0x10
    u8 m11;     // at 0x11
    u8 mPad12[2];
    RPSportsLogoModelCallback* m14; // at 0x14
    Callback* m18; // at 0x18
    Callback* m1C; // at 0x1C
    Callback* m20; // at 0x20
    s32 m24;    // at 0x24
    u8 m28;     // at 0x28
};

/**
 * @brief Layout holder interface shared by the player-select sub-objects
 * @details Five virtual slots at vtable offsets 0x8..0x18: slot 0 creates
 * the layout from an archive or accessor, slot 1 resets the holder, slot 2
 * calculates the layout (the frame cursor, the layout at 0x60 and the
 * layout at 0x64 all call RPSysLayout::calc there), slot 3 draws it (all
 * three call RPSysLayout::draw there) and slot 4 is the shared empty
 * fn_801C348C. The concrete classes are not named in symbols.txt yet.
 */
class Unk801E7EB4Node {
public:
    virtual void unk08(void* pArg);
    virtual void unk0C();
    virtual void calc();
    virtual void draw();
    virtual void unk18();
};

/**
 * @brief One player-select entry (0x34 bytes, constructor fn_801E7A58)
 * @details TODO(fork): placeholder name; fields from RPSportsStaticMem's
 * Unk801E7A58 view of the same object (floats at 0xC/0x10, pane at 0x30).
 */
class Unk801E7EB4Entry : public Unk801E7EB4Node {
public:
    RPSysLytResAccessor* mpUnk04;                  // at 0x4
    RPSportsLogoModelCallback* mpUnk08;            // at 0x8
    f32 mUnk0C;                                    // at 0xC
    f32 mUnk10;                                    // at 0x10
    char unk14[0x30 - 0x14];
    nw4r::lyt::Pane* mpUnk30;                      // at 0x30
};

/**
 * @brief Layout holder held by the singleton at 0x64 (constructor
 * fn_801EB388, 0x28 bytes)
 * @details TODO(fork): placeholder name. The constructor fn_801EB388
 * creates the state at 0x8 and fn_801EB2C0 the layout at 0x10 with the four
 * animation objects at 0x14; the shared virtual interface lets the
 * player-select code drive it.
 */
class Unk801E7EB4Advice : public Unk801E7EB4Node {
public:
    RPSysLytResAccessor* mpUnk04;                  // at 0x4
    RPSportsLogoModelCallback* mpUnk08;            // at 0x8
    u8 mUnk0C;                                     // at 0xC
    char unk0D[0x10 - 0xD];
    //! Layout of the advice screen (playAdvice.arc)
    RPSysLayout* mpLayout;                         // at 0x10
    //! In, button, blink and out animations (playAdvice_00_*.brlan)
    RPSysLytAnmObj* mpAnmObj[4];                   // at 0x14
    //! Sound advice value played by fn_801EAE50
    s32 mUnk24;                                    // at 0x24
};

/**
 * @brief Model, camera and render view holder of the sports logo screens
 * @details 0x28 bytes, allocated by its callers with `::operator new(0x28)`
 * and constructed by its constructor; the scenes store it as an opaque
 * pointer. fn_801EA90C creates its model, fn_801EA890 resets its camera and
 * transform and fn_801EA7EC applies the transform and draws the model on its
 * view.
 *
 * TODO(fork): placeholder name; symbols.txt does not name the class.
 */
class Unk801E7EB4Model : public RP_DEBUG_STUB_1 {
public:
    Unk801E7EB4Model(u8 viewNo, u8 drawScene);
    virtual ~Unk801E7EB4Model(); // at 0x8

    u8 mViewNo;            // at 0x4 (render view the model draws to)
    u8 mDrawScene;         // at 0x5 (model scene of the view and the model)
    char unk06[0x8 - 0x6];
    RPGrpModel* mpModel;   // at 0x8
    RPGrpCamera* mpCamera; // at 0xC
    EGG::Vector3f mOffset;  // at 0x10 (model position, relative to the camera)
    EGG::Vector3f mScale;   // at 0x1C (model scale)
};

/**
 * @brief Player-select layout screen held by the singleton at 0x60
 * (0x70 bytes, constructor fn_801E90E4)
 * @details TODO(fork): placeholder name. Evidence: fn_801E90E4 allocates
 * the state objects at 0x8 and 0xC/0x10 and four entries at 0x5C; the
 * six panes at 0x44 are the bounding panes read by fn_801E8298 and the
 * panes fn_801E8320 finds at indices 2..5.
 */
class Unk801E7EB4Layout : public Unk801E7EB4Node {
public:
    RPSysLytResAccessor* mpUnk04;                  // at 0x4
    RPSportsLogoModelCallback* mpUnk08;            // at 0x8
    RPSportsLogoModelCallback* mpStates[2];        // at 0xC
    s32 mUnk14;                                    // at 0x14
    s32 mUnk18;                                    // at 0x18
    s32 mUnk1C;                                    // at 0x1C
    RPSysLayout* mpLayout;                         // at 0x20
    RPSysLytAnmObj* mpUnk24[2];                    // at 0x24
    RPSysLytAnmObj* mpUnk2C[2][2];                 // at 0x2C
    nw4r::lyt::Pane* mpUnk3C[2];                   // at 0x3C
    nw4r::lyt::Pane* mpPanes[6];                   // at 0x44
    Unk801E7EB4Entry* mpEntries[4];                // at 0x5C
    s32 mUnk6C;                                    // at 0x6C
};

/**
 * @brief A+B press object held by the singleton at 0x70 (0x160 bytes)
 * @details TODO(fork): placeholder name; fn_801E98A0 writes the four
 * words at 0x78, 0xC4, 0x110 and 0x15C (stride 0x4C) before calling
 * fn_801D19DC on it. The header at 0x0..0x78 is the view the
 * fn_801D19xx functions in RPSports_801D1408 use.
 */
struct Unk801E7EB4Press {
    char unk00[0x78];
    s32 mUnk78;                                    // at 0x78
    char unk7C[0xC4 - 0x7C];
    s32 mUnkC4;                                    // at 0xC4
    char unkC8[0x110 - 0xC8];
    s32 mUnk110;                                   // at 0x110
    char unk114[0x15C - 0x114];
    s32 mUnk15C;                                   // at 0x15C
};

/**
 * @brief Player-select data handed to Unk801E7EB4Obj by the player select scene
 * @details fn_801D46A0 (RPSysPlayerSelectScene) fills one of these and passes
 * it to fn_801E9658, which copies it member by member, in order, onto the ten
 * words at 0x8..0x2C of Unk801E7EB4Obj and the byte at 0x30. fn_801EA458 resets
 * it to the defaults those copies need. Its first three members are the ones
 * the scene fills from RPSysPlayerMgr and the kokeshi records.
 *
 * TODO(fork): placeholder name, from the function that fills it; no symbol,
 * string or other project names the record. 0x38 bytes by the frame of
 * fn_801D46A0's local (a 0x3C body puts that frame at 0x70 instead of
 * retail's 0x60); only 0x0..0x2C is read by the reconstructed code.
 */
struct Unk801D46A0Info {
    //! Number of players taking part (RPSysPlayerMgr::getPlayerNum())
    s32 mPlayerNum;   // at 0x0
    //! Leading word of each player's kokeshi record (fn_801D973C)
    s32 mEntries[4];  // at 0x4
    //! Remote channel of each player (RPSysPlayerMgr::getChannel)
    s32 mChannels[4]; // at 0x14
    //! Mode the object is asked for: -1 for a pack game, otherwise 0 or 1
    s32 mUnk24;       // at 0x24
    //! Set when the next scene is a multiplayer one (6, 3, 7 or 0xB)
    u8 mUnk28;        // at 0x28
    char unk29[0x38 - 0x29]; // at 0x29
};

/**
 * @brief Player-select controller singleton (0x78 bytes, constructor
 * fn_801EA1C4, destructor and deleting destructor fn_801EA3BC)
 * @details TODO(fork): placeholder name; the playerSelect_02 strings and
 * the IRPSysHostIOSocket base in its constructor and vtable
 * (lbl_803C2638) name its role, not the class. Fields from
 * fn_801EA1C4's stores and this unit's uses; the state object at 0x34
 * targets this object, and the sub-objects at 0x60/0x64/0x6C share the
 * Unk801E7EB4Node interface (0x68 is a RPSysLytMenuFrame by its
 * fn_801D71E0/fn_801D7210 callees).
 */
class Unk801E7EB4Obj : public IRPSysHostIOSocket {
public:
    Unk801E7EB4Obj(s32 arg);                      // at 0x...
    virtual ~Unk801E7EB4Obj();                     // at 0x8

    s32 mUnk04;                                    // at 0x4
    s32 mUnk08;                                    // at 0x8
    s32 mUnk0C;                                    // at 0xC
    s32 mUnk10;                                    // at 0x10
    s32 mUnk14;                                    // at 0x14
    s32 mUnk18;                                    // at 0x18
    s32 mUnk1C;                                    // at 0x1C
    s32 mUnk20;                                    // at 0x20
    s32 mUnk24;                                    // at 0x24
    s32 mUnk28;                                    // at 0x28
    s32 mUnk2C;                                    // at 0x2C
    u8 mUnk30;                                     // at 0x30
    char unk31[0x34 - 0x31];
    RPSportsLogoModelCallback* mpUnk34;            // at 0x34
    s32 mUnk38;                                    // at 0x38
    s32 mUnk3C;                                    // at 0x3C
    s32 mUnk40;                                    // at 0x40
    char unk44[0x48 - 0x44];
    s32 mUnk48;                                    // at 0x48
    s32 mUnk4C;                                    // at 0x4C
    u8 mUnk50;                                     // at 0x50
    char unk51[0x54 - 0x51];
    f32 mUnk54;                                    // at 0x54
    f32 mUnk58;                                    // at 0x58
    u8 mUnk5C;                                     // at 0x5C
    char unk5D[0x60 - 0x5D];
    Unk801E7EB4Layout* mpUnk60;                    // at 0x60
    Unk801E7EB4Advice* mpUnk64;                    // at 0x64
    RPSysLytMenuFrame* mpUnk68;                    // at 0x68
    Unk801E7EB4Node* mpUnk6C;                      // at 0x6C
    Unk801E7EB4Press* mpUnk70;                     // at 0x70
    RPSysMessage* mpUnk74;                         // at 0x74
};

#endif
