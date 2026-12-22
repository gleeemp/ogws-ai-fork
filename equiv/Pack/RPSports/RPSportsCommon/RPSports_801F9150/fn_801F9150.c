// Behaviour-equivalent tier: picks the two entries of the player tables for a
// player index, copies the sort key of the given entry into a stack entry,
// compares it with the player's stored data and records a medal flag and count
// on the second entry.
#include <Pack/types_pack.h>

#include <Pack/RPSystem.h>
#include <Pack/RPSports/RPSportsCommon/Unk801F6EBC.h>
#include <Pack/RPSports/RPSportsCommon/Unk80206A70.h>

// Declarations of data defined in this unit
extern "C" u32 lbl_803C34D8[];

// Declarations of functions defined in other units
extern "C" Unk801F6EBC_Entry* fn_801F6F1C(Unk801F6EBC* pObj, s32 idx);
extern "C" Unk801F6EBC_Entry* fn_801F6F2C(Unk801F6EBC* pObj, s32 idx);
extern "C" void fn_801F7B80(Unk801F6EBC_Entry* pObj, Unk80206A70* pEntry);
extern "C" void fn_801F7D58(Unk80206A70* pOut, Unk801F6EBC_Entry* pEntry);
extern "C" void fn_80206AE8(Unk80206A70* pObj);
extern "C" void* fn_80206A30(Unk80206A70* pObj, s32 freeFlag);
extern "C" s32 fn_80206670(Unk80206A70* pA, Unk80206A70* pB, Unk80206A70* pOut);
extern "C" s32 fn_80206E1C(Unk80206A70* pObj);
extern "C" u8 fn_801F7FE4(Unk801F6EBC_Entry* pEntry);
extern "C" void fn_801F7FD4(Unk801F6EBC_Entry* pEntry, u8 value);

/**
 * @brief Holds the player tables and the entry the layouts read from
 */
class Unk801F94C8 {
public:
    virtual ~Unk801F94C8(); // at 0x8

public:
    //! Tables the entry getters below read from
    Unk801F6EBC* mpTable04; // at 0x4
    //! Entry the layouts use when nothing selects another one
    u32 mUnk08; // at 0x8
};

/**
 * @brief Updates a player entry against a sort key
 *
 * @param pObj Object holding the entry tables
 * @param pEntry Entry whose key is compared against the stored data
 * @param index Player index, or a negative value for the current entry
 */
extern "C" void fn_801F9150(Unk801F94C8* pObj, Unk80206A70* pEntry,
                            s32 index) {
    Unk801F6EBC_Entry* pEntry1;
    Unk801F6EBC_Entry* pEntry2;
    Unk80206A70 tmp74;
    Unk80206A70 tmp50;
    Unk80206A70 tmp08;
    Unk80206A70 tmp2C;

    if (index < 0) {
        pEntry1 = fn_801F6F1C(pObj->mpTable04, pObj->mUnk08);
        pEntry2 = fn_801F6F2C(pObj->mpTable04, pObj->mUnk08);
    } else {
        s32 player = index;
        if (RPSysPlayerMgr::instance()->getPlayerNum() <= player) {
            player = 0;
        }
        pEntry1 = fn_801F6F1C(pObj->mpTable04, player);
        pEntry2 = fn_801F6F2C(pObj->mpTable04, player);
    }

    // The stack entry is built inline: its vtable, then the copied key
    tmp74.mpVtbl = lbl_803C34D8;
    tmp74.mKey = pEntry->mKey;
    fn_801F7B80(pEntry1, &tmp74);

    fn_80206AE8(&tmp50);
    fn_801F7D58(&tmp08, pEntry2);
    tmp50.mKey = tmp08.mKey;
    fn_80206A30(&tmp08, -1);

    fn_80206AE8(&tmp2C);
    pEntry2->mUnk29 = (u8)fn_80206670(&tmp50, &tmp74, &tmp2C);
    fn_801F7B80(pEntry2, &tmp2C);

    s32 count = fn_80206E1C(&tmp2C);
    u8 medal = fn_801F7FE4(pEntry2);
    if (count > medal) {
        pEntry2->mUnk28 = 1;
        fn_801F7FD4(pEntry2, (u8)count);
    } else {
        pEntry2->mUnk28 = 0;
    }

    fn_80206A30(&tmp2C, -1);
    fn_80206A30(&tmp50, -1);
    fn_80206A30(&tmp74, -1);
}
