// Behaviour-equivalent tier: constructs the object by setting its vtable and clearing the value of every slot.
#include <Pack/RPSports/RPSportsCommon.h>

// Vtable of the object handled by this unit
extern u32 lbl_803C1C50[];

//! One slot of the table owned by the object
struct Unk801CDD90Entry {
    s32 field_0x0;  // offset 0x0, size 0x4
    void* pUnk_0x4; // offset 0x4, size 0x4
};

//! Object owning the table of slots
struct Unk801CDD90 {
    void* vtable;                  // offset 0x0, size 0x4
    Unk801CDD90Entry entries[100]; // offset 0x4, size 0x320
};

/**
 * @brief Constructs the object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801CE528(Unk801CDD90* pObj) {
    pObj->vtable = lbl_803C1C50;

    for (s32 i = 0; i < 100; i++) {
        pObj->entries[i].pUnk_0x4 = NULL;
    }
}
