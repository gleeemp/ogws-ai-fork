// Behaviour-equivalent tier: two sound ids looked up through the object at 0x44 of pSound and set as the
// remote of the sound at 0xD0 of pObj, written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

// Functions and data used by fn_802B0E94
extern "C" void fn_80295CB0(void* pRemote, s32 id);
extern u16 lbl_804BF92A;
extern u16 lbl_804BF92C;

// Lookup slot at 0x44 of the vtable of the id table
typedef s32 (*Unk802B0E94Lookup)(void* pThis, u16 id);

struct Unk802B0E94Vtbl {
    u8 pad_00[0x44];           // at 0x0  // fabricated: slots before the lookup are not reached
    Unk802B0E94Lookup lookup;  // at 0x44
};

// The id table: its vtable pointer sits at 0x44 of the object
struct Unk802B0E94Table {
    u8 pad_00[0x44];          // at 0x0  // fabricated: contents unknown
    Unk802B0E94Vtbl* pVtbl;   // at 0x44
};

/**
 * @brief Sets the remote of the sound at 0xD0 to the ids looked up in the table, first then second
 *
 * @param pObj Object to update
 * @param pTable Table that maps the two ids
 */
extern "C" void fn_802B0E94(u8* pObj, Unk802B0E94Table* pTable) {
    Unk802B0E94Lookup lookup = pTable->pVtbl->lookup;
    s32 id = lookup(pTable, lbl_804BF92A);
    fn_80295CB0(pObj + 0xD0, id);

    lookup = pTable->pVtbl->lookup;
    id = lookup(pTable, lbl_804BF92C);
    fn_80295CB0(pObj + 0xD0, id);
}
