#ifndef RP_SPORTS_TNS_80235CD0_H
#define RP_SPORTS_TNS_80235CD0_H
#include <Pack/types_pack.h>

// fabricated: the scene context and the objects it reaches are unnamed in the
// binary. Each layout below is the one the functions of RPTns_80235CD0.cpp
// read; every member sits at the offset those functions use.

class RPTnsSndObject;
class Unk80235CD0State;

/**
 * @brief Pane reached through a widget's object at +0x50
 */
class Unk80235CD0Pane {
public:
    char unk00[0x70 - 0x0]; // at 0x0
    u32 mUnk70;            // at 0x70
    u32 mUnk74;            // at 0x74
};

/**
 * @brief Widget holding the layout object at +0x50
 */
class Unk80235CD0PaneOwner {
public:
    char unk00[0x50 - 0x0];      // at 0x0
    Unk80235CD0Pane* mpPane;     // at 0x50
    char unk54[0x5C - 0x54];     // at 0x54
    void* mpUnk5C;               // at 0x5C
    s32 mUnk60;                  // at 0x60
};

/**
 * @brief View object at scene +0x14
 */
class Unk80235CD0View {
public:
    char unk00[0x18 - 0x0];             // at 0x0
    Unk80235CD0PaneOwner* mpUnk18;     // at 0x18
    Unk80235CD0PaneOwner* mpUnk1C;     // at 0x1C
    s32 mUnk20;                        // at 0x20
};

/**
 * @brief Scene state at manager +0x178
 */
class Unk80235CD0State {
public:
    char unk00[0x8 - 0x0];   // at 0x0
    s32 mUnk8;               // at 0x8
    char unk0C[0x2C - 0xC];  // at 0xC
    s32 mUnk2C;              // at 0x2C
    char unk30[0x34 - 0x30]; // at 0x30
    s32 mUnk34;              // at 0x34
    u32 mUnk38;              // at 0x38
    char unk3C[0x4C - 0x3C]; // at 0x3C
    u32 mUnk4C;              // at 0x4C
    char unk50[0x68 - 0x50]; // at 0x50
    s32 mUnk68[2];           // at 0x68
    s32 mUnk70;              // at 0x70
    char unk74[0x84 - 0x74]; // at 0x74
    s32 mUnk84;              // at 0x84
    s32 mUnk88;              // at 0x88
    char unk8C[0x90 - 0x8C]; // at 0x8C
    s32 mUnk90;              // at 0x90
    s32 mUnk94;              // at 0x94
    s32 mUnk98;              // at 0x98
};

/**
 * @brief Table of the state sound ids at .rodata:0x8038B878
 */
struct Unk80235CD0SeTable {
    s32 mIds[4][4]; // at 0x0
};

/**
 * @brief Scene manager at context +0x24
 */
class Unk80235CD0Mgr {
public:
    char unk00[0x178 - 0x0];      // at 0x0
    Unk80235CD0State* mpState;    // at 0x178
};

/**
 * @brief Small object whose word at +0x4 is cleared
 */
class Unk80235CD0Pair {
public:
    char unk00[0x4 - 0x0]; // at 0x0
    s32 mUnk04;           // at 0x4
    char unk08[0x48 - 0x8]; // at 0x8
    u32 mUnk48;           // at 0x48 (flags Unk803C47E8::unk0C tests against 0x20)
};

/**
 * @brief Widget at scene +0x28
 */
class Unk80235CD0Widget28 {
public:
    char unk00[0x2C - 0x0]; // at 0x0
    void* mpUnk2C;         // at 0x2C
    char unk30[0x48 - 0x30]; // at 0x30
    void* mpUnk48;         // at 0x48 (passed to fn_8024B234)
};

/**
 * @brief Widget holder at scene +0x30
 */
class Unk80235CD0WidgetHolder {
public:
    char unk00[0x8 - 0x0];         // at 0x0
    void* mpUnk08;                // at 0x8
    void* mpUnk0C;                // at 0xC
    Unk80235CD0Pair* mpUnk10;      // at 0x10
    Unk80235CD0Pair* mpUnk14;      // at 0x14
    char unk18[0x24 - 0x18];       // at 0x18
    void* mpUnk24;                // at 0x24
    void* mpUnk28;                // at 0x28
};

/**
 * @brief Scene context at lbl_804BF768
 */
class Unk80235CD0Ctx {
public:
    char unk00[0x10 - 0x0];              // at 0x0
    s32 mUnk10;                          // at 0x10
    Unk80235CD0View* mpView;             // at 0x14
    RPTnsSndObject** mppSndObject;       // at 0x18
    void* mpUnk1C;                       // at 0x1C
    char unk20[0x24 - 0x20];             // at 0x20
    Unk80235CD0Mgr* mpMgr;               // at 0x24
    Unk80235CD0Widget28* mpWidget28;      // at 0x28
    void* mpUnk2C;                       // at 0x2C
    Unk80235CD0WidgetHolder* mpWidget;   // at 0x30
    char unk34[0x3C - 0x34];             // at 0x34
    void* mpUnk3C;                       // at 0x3C
};

/**
 * @brief System object at lbl_804BF730
 */
class Unk80235CD0System {
public:
    char unk00[0x68 - 0x0]; // at 0x0
    void* mpUnk68;         // at 0x68
    void* mpUnk6C;         // at 0x6C
    char unk70[0x88 - 0x70]; // at 0x70
    void* mpUnk88;         // at 0x88
};

#endif
