// Behaviour-equivalent tier: binds the player-select layout's panes to the
// object's animation entries and resets the per-slot selection flags.
#include <types.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPSports/RPSportsCommon/Unk801CBB00.h>

//! Slot table object both animation groups are registered with
struct Unk801CDD90;

//! One group of layout pane names
struct RPSportsNameSet {
    const char* field_00; // at 0x0
    const char* field_04; // at 0x4
    const char* field_08; // at 0x8
};

//! Static name table used by the player-select layout setup
struct RPSportsNameTable {
    RPSportsNameSet anm[13]; // at 0x0
    const char* field_9C;    // at 0x9C
    const char* anm2[6];     // at 0xA0
    u8 unk_B8[0x11C - 0xB8]; // at 0xB8
    const char* pane[7];     // at 0x11C
};

extern "C" RPSportsNameTable lbl_803C2490;

//! Pair of flags kept for each player slot
struct RPSportsFlagPair {
    u8 mSelected; // at 0x0
    u8 mOther;    // at 0x1
};

//! Player-select menu object, at the offsets this function uses
struct RPSportsSelectObj {
    u8 unk00[0x6C];              // at 0x0
    s32 field_06C;               // at 0x6C
    Unk801CDD90* field_070;      // at 0x70
    Unk801CBB00* anmObjs[13];    // at 0x74
    Unk801CDD90* field_A8;       // at 0xA8
    Unk801CBB00* anmObjs2[6];    // at 0xAC
    nw4r::lyt::Pane* field_C4[7]; // at 0xC4
    u8 unk_E0[0x5E4 - 0xE0];     // at 0xE0
    RPSportsFlagPair flags[6];  // at 0x5E4
};

extern "C" void fn_801CB56C(Unk801CBB00* pObj, nw4r::lyt::Pane* pPane);
extern "C" void fn_801CB574(Unk801CBB00* pObj, nw4r::lyt::Pane* pPane);
extern "C" void fn_801CE404(Unk801CDD90* pObj, u32 key, void* pValue);

/**
 * @brief Binds the animation objects to their panes
 *
 * @param pObj Object
 * @param pLayout Layout
 */
extern "C" void fn_801E5BF4(RPSportsSelectObj* pObj, RPSysLayout* pLayout,
                           s16 end, s16 start, void* pFrame) {
    (void)end;
    (void)start;
    (void)pFrame;
    pObj->field_06C = 0;

    for (s32 i = 0; i < 13; i++) {
        fn_801CB574(pObj->anmObjs[i],
                    pLayout->findPane(lbl_803C2490.anm[i].field_00));
        fn_801CB56C(pObj->anmObjs[i],
                    pLayout->findPane(lbl_803C2490.anm[i].field_04));
        fn_801CE404(pObj->field_070, i, pObj->anmObjs[i]);
    }

    for (s32 i = 0; i < 6; i++) {
        fn_801CB574(pObj->anmObjs2[i],
                    pLayout->findPane(lbl_803C2490.anm2[i]));
        fn_801CE404(pObj->field_A8, i, pObj->anmObjs2[i]);
    }

    for (s32 i = 0; i < 6; i++) {
        pObj->flags[i].mOther = 1;
        pObj->flags[i].mSelected = 0;
    }

    for (s32 i = 0; i < 7; i++) {
        pObj->field_C4[i] = pLayout->findPane(lbl_803C2490.pane[i]);
    }
}
