//! @brief Object reset by fn_802CC428 (layout as the unit's RPBoxEffect.cpp sees it)
struct Unk802CC428 {
    u8 pad00[0x2C];  // at 0x00
    f32 unk2C;       // at 0x2C
    f32 unk30;       // at 0x30
    u8 pad34[0x2];   // at 0x34
    u16 unk36;       // at 0x36
    u32 unk38;       // at 0x38
    u32 unk3C[12];   // at 0x3C
    f32 unk6C[12];   // at 0x6C
    f32 unk9C[12];   // at 0x9C
    u8 unkCC;        // at 0xCC
    u8 unkCD;        // at 0xCD
    u8 padCE[0x2];   // at 0xCE
    f32 unkD0;       // at 0xD0
    u8 unkD4;        // at 0xD4
    u8 padD5[0x5];   // at 0xD5
    u16 unkDA;       // at 0xDA
    u16 unkDC;       // at 0xDC
};

extern f32 lbl_804C4D78;
extern f32 lbl_804C4D88;

extern "C" void fn_802CC428(Unk802CC428* pObj) {
    f32 value = lbl_804C4D78;

    pObj->unk2C = value;
    pObj->unk30 = value;
    pObj->unk36 = 0;
    pObj->unkCC = 0;
    pObj->unkCD = 0xFF;
    pObj->unkD0 = lbl_804C4D88;
    pObj->unk38 = 0;
    pObj->unkD4 = 0xFF;

    int idx = 0;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 6; j++) {
            pObj->unk6C[idx] = value;
            pObj->unk9C[idx] = value;
            pObj->unk3C[idx] = 0;
            idx++;
        }
    }

    pObj->unkDC = 0;
    pObj->unkDA = 0;
}
