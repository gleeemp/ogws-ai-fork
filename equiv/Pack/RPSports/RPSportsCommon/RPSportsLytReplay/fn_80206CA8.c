// Behaviour-equivalent tier: builds one key-frame entry for the layout replay,
// with a special case for the final entry.
#include <types.h>

#include <Pack/RPSystem/RPSysProjectLocal.h>
#include <Pack/RPSports/RPSportsCommon/Unk80206A70.h>

struct Unk80206CA8Src {
    s32 field_0x0;          // at 0x0
    s32 field_0x4;          // at 0x4
    Unk80206A70 entries[1]; // at 0x8
};

extern "C" u32 lbl_803C34D8[];

extern "C" void fn_80206A10(Unk80206A70* pObj, int index, u32 value);
extern "C" void fn_80206A30(Unk80206A70* pObj, int freeFlag);

/**
 * @brief Builds one key-frame entry, with a special case for the final entry
 *
 * @param[out] pOut Entry to write
 * @param pSrc Owner of the entry table
 * @param index Entry index
 */
extern "C" void fn_80206CA8(Unk80206A70* pOut, Unk80206CA8Src* pSrc,
                            s32 index) {
    RPSysProjectLocal* pLocal;

    if (pSrc->field_0x0 == 0 && pSrc->field_0x4 == 0 && index == 4 &&
        (pLocal = RPSysProjectLocal::instance()) != NULL &&
        pLocal->getRegion() == RPSysProjectLocal::ERegion_NTSC_U) {
        Unk80206A70 key;
        key.mpVtbl = lbl_803C34D8;
        key.mKey = pSrc->entries[index].mKey;
        fn_80206A10(&key, 1, 0x1612);
        pOut->mpVtbl = lbl_803C34D8;
        pOut->mKey = key.mKey;
        fn_80206A30(&key, -1);
    } else {
        pOut->mpVtbl = lbl_803C34D8;
        pOut->mKey = pSrc->entries[index].mKey;
    }
}
