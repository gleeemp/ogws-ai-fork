// Behaviour-equivalent tier: the boxing layout extension's object reset, written from the
// disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_802FFB2C(void* pBlock);
extern "C" void fn_80310E40(void* pObj);

// Extern Data
extern f32 lbl_804C59B4;

// Object reset by fn_80310FA8 (layout of the unit's own struct)
struct Unk80310FA8 {
    u8 pad00[0xC];                  // at 0x00
    void* unk0C;                    // at 0x0C
    s32 unk10, unk14, unk18, unk1C; // at 0x10
    f32 unk20, unk24;               // at 0x20
    s32 unk28;                      // at 0x28
    u8 pad2C[0x4];                  // at 0x2C
    s32 unk30, unk34, unk38, unk3C; // at 0x30
    f32 unk40, unk44;               // at 0x40
    s32 unk48;                      // at 0x48
    u8 pad4C[0x3C];                 // at 0x4C
    u16 unk88;                      // at 0x88
    u8 pad8A[0x2];                  // at 0x8A
    f32 unk8C;                      // at 0x8C
};

extern "C" void fn_80310FA8(void* pObjV) {
    Unk80310FA8* pObj = (Unk80310FA8*)pObjV;
    f32 zero = lbl_804C59B4;
    s32 minusOne = -1;
    s32 zeroInt = 0;
    void* pBlock = pObj->unk0C;

    pObj->unk1C = minusOne;
    pObj->unk18 = minusOne;
    pObj->unk24 = zero;
    pObj->unk20 = zero;
    pObj->unk28 = zeroInt;
    pObj->unk14 = zeroInt;
    pObj->unk10 = zeroInt;
    pObj->unk3C = minusOne;
    pObj->unk38 = minusOne;
    pObj->unk44 = zero;
    pObj->unk40 = zero;
    pObj->unk48 = zeroInt;
    pObj->unk34 = zeroInt;
    pObj->unk30 = zeroInt;

    if (pBlock != NULL) {
        fn_802FFB2C(pBlock);
    }

    pObj->unk88 = 0;
    pObj->unk8C = lbl_804C59B4;
    fn_80310E40(pObj);
}
