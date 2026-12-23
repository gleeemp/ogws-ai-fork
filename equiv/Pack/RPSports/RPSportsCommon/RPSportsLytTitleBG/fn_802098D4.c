// Behaviour-equivalent tier: the title background's random table picker, as
// the unit's own C writes it.
#include <types.h>

#include <Pack/RPUtility/RPUtlRandom.h>

/**
 * @brief Entry of this unit's lookup tables
 */
struct Unk80208744_Entry {
    s32 field_0x0; // at 0x0
    s32 field_0x4; // at 0x4
    s32 field_0x8; // at 0x8
};

/**
 * @brief Lookup tables held by this unit
 */
struct Unk80208744_Tables {
    Unk80208744_Entry* pEntries0; // at 0x0
    Unk80208744_Entry* pEntries1; // at 0x4
    Unk80208744_Entry* pEntries2; // at 0x8
};

/**
 * @brief Indices of the three entries picked for one random group
 */
struct Unk802098D4_Index {
    u16 field_0x0; // at 0x0
    u16 field_0x2; // at 0x2
    u16 field_0x4; // at 0x4
};

// Data defined in this unit
extern "C" const u16 lbl_804C2210[4];
extern "C" const u16 lbl_804C2218[4];
extern "C" Unk802098D4_Index lbl_8038A584[6];
extern "C" Unk80208744_Tables lbl_803C34E8;

// Functions defined in this unit
extern "C" void fn_80208CA0(Unk80208744_Entry* pOut, u32 count,
                            u16 defaultIdx, Unk80208744_Entry* pTable,
                            s32 flag);

/**
 * @brief Picks one entry from a table
 */
static inline Unk80208744_Entry PickEntry(u32 count, u16 defaultIdx,
                                          Unk80208744_Entry* pTable,
                                          s32 flag) {
    Unk80208744_Entry tmp;
    fn_80208CA0(&tmp, count, defaultIdx, pTable, flag);
    return tmp;
}

/**
 * @brief Picks one entry from each of the three tables
 *
 * @param[out] pOut0 First output array
 * @param[out] pOut1 Second output array
 * @param flag Whether a played event is acceptable
 */
extern "C" void fn_802098D4(u32* pOut0, u32* pOut1, s32 flag) {
    Unk80208744_Entry entry;
    u16 index = RPUtlRandom::getU32(6);

    entry = PickEntry(lbl_804C2210[0], lbl_804C2218[0],
                      lbl_803C34E8.pEntries0, flag);
    Unk802098D4_Index* pIndex = &lbl_8038A584[index];
    u16 idx = pIndex->field_0x0;
    pOut0[idx] = entry.field_0x0;
    pOut1[idx] = entry.field_0x4;

    entry = PickEntry(lbl_804C2210[1], lbl_804C2218[1],
                      lbl_803C34E8.pEntries1, flag);
    idx = pIndex->field_0x2;
    pOut0[idx] = entry.field_0x0;
    pOut1[idx] = entry.field_0x4;

    entry = PickEntry(lbl_804C2210[2], lbl_804C2218[2],
                      lbl_803C34E8.pEntries2, flag);
    idx = pIndex->field_0x4;
    pOut0[idx] = entry.field_0x0;
    pOut1[idx] = entry.field_0x4;
}
