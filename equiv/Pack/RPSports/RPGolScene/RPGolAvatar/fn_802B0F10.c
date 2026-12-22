// Behaviour-equivalent tier: a 48-byte value copied into the avatar at 0xD0, written from the
// disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

// The 48-byte value the avatar holds at 0xD0 (a transform, by the code around it)
struct Unk802B0F10Value {
    u32 unk00; // at 0x0
    u32 unk04; // at 0x4
    u32 unk08; // at 0x8
    u32 unk0C; // at 0xC
    u32 unk10; // at 0x10
    u32 unk14; // at 0x14
    u32 unk18; // at 0x18
    u32 unk1C; // at 0x1C
    u32 unk20; // at 0x20
    u32 unk24; // at 0x24
    u32 unk28; // at 0x28
    u32 unk2C; // at 0x2C
};

// The avatar object, as RPGolAvatar.cpp sees it (only the member this function reaches)
struct Unk802B0F10Obj {
    u8 pad_00[0xD0];        // at 0x0
    Unk802B0F10Value value; // at 0xD0
};

/**
 * @brief Copies a 48-byte value into the avatar's transform at 0xD0
 *
 * @param pObj Avatar to update
 * @param pSrc Value to copy
 */
extern "C" void fn_802B0F10(Unk802B0F10Obj* pObj, const Unk802B0F10Value* pSrc) {
    pObj->value = *pSrc;
}
