#include <Pack/RPAudio.h>
#include <Pack/RPSports/RPBowScene/bowling.h>

//! @brief Undecompiled functions
extern "C" f32 fn_8031B3C0(void* pObj);
extern "C" void fn_8031641C(void* pObj, u32 index);
extern "C" void fn_803165D8(void* pObj);
extern "C" void fn_803415A4(void* pObj);
extern "C" void fn_80320EF8(void* pObj);
extern "C" void fn_80320EFC(void* pObj);
extern "C" void fn_8032F514(void* pObj);
extern "C" void fn_80347C9C(void* pObj, s32 index);
extern "C" void fn_80345D88(void* pObj, u32 index);
extern "C" void fn_8031FDC4(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_8031F28C(void* pObj, s32 arg1);
extern "C" void fn_8031EFE4(void* pOut, void* pObj);
extern "C" s32 fn_801F93FC(void* pObj);
extern "C" void fn_80344650(void* pObj, s32 lane, u32 arg2, s32 arg3);
extern "C" s32 fn_80347AC4(void* pObj);
extern "C" u32 fn_80347B0C(void* pObj);
extern "C" void fn_803231A4(void* p18, void* p28, void* p20, void* p1C,
                           void* p0C, u8 arg, f32 value);
extern "C" void fn_80322B68(void* p18, s32 arg, f32 f1, f32 f2);
extern "C" void fn_8032212C(void* p18);
extern "C" u8 fn_80322114(void* p18);
extern "C" f32 fn_80347A80(void* p28);
extern "C" s32 fn_803479A8(void* p28);
extern "C" s32 fn_80347898(void* p28);
extern "C" s32 fn_80347808(void* p28);
extern "C" s32 fn_803477C0(void* p28);
extern "C" s32 fn_80347778(void* p28);
extern "C" s32 fn_803478E0(void* p28);
extern "C" s32 fn_80347A38(void* p28);
extern "C" void fn_801EE518(void* pObj, s32 arg);
extern "C" s32 fn_80324B10(void* pLane);
extern "C" void fn_8034588C(void* pObj);
extern "C" void fn_80324994__7BowlingFPQ27Bowling9PinStatusPQ27Bowling11LaneContext(
    void* pStatus, void* pLane);
extern "C" void Reset__Q27Bowling20RPBowTrajectoryGuideFv(void* pGuide);
extern "C" void Stop__Q34nw4r3snd6detail10BasicSoundFUl(void* pSound, u32 fade);
extern "C" f32 lbl_804C64D8;
extern "C" f32 lbl_804C64DC;
extern "C" f32 lbl_804C64E0;
extern "C" f32 lbl_804C64E4;
extern "C" f32 lbl_804C64E8;
extern "C" f32 lbl_804C64EC;
extern "C" void* lbl_804BF740;

extern "C" f32 lbl_804C64F0;
extern "C" f32 lbl_804C64F4;

/**
 * @brief Object operated on by this unit
 *
 * @note Skipped from 0x20 to 0x1C7D0
 */
struct Unk803433E4 {
    u8 pad_00[0x4];    // at 0x0
    void* p04;         // at 0x4
    void* p08;         // at 0x8
    void* p0C;         // at 0xC
    void* p10;         // at 0x10
    void* p14;         // at 0x14
    void* p18;         // at 0x18
    void* p1C;         // at 0x1C
    void* p20;         // at 0x20
    void* p24;         // at 0x24
    void* p28;         // at 0x28
    void* p2C;         // at 0x2C
    u8 pad_30[0x1C7D0 - 0x30];
    u8 unk_1C7D0[0x4];  // at 0x1C7D0
    s32 field_1C7D4;   // at 0x1C7D4
    s32 field_1C7D8;   // at 0x1C7D8
    u8 unk_1C7DC[0x4]; // at 0x1C7DC
    u8* field_1C7E0;   // at 0x1C7E0
    u8 field_1C7E4;    // at 0x1C7E4
    u8 pad_1C7E5[0x3]; // at 0x1C7E5
    f32 field_1C7E8;   // at 0x1C7E8
    u8 field_1C7EC;    // at 0x1C7EC
    u8 pad_1C7ED[0x1]; // at 0x1C7ED
    u8 field_1C7EE;    // at 0x1C7EE
    u8 pad_1C7EF[0x1]; // at 0x1C7EF
    f32 field_1C7F0;   // at 0x1C7F0
    f32 field_1C7F4;   // at 0x1C7F4
    u8 pad_1C7F8[0x8]; // at 0x1C7F8
    s32 field_1C800;   // at 0x1C800
    u8 pad_1C804[0x5]; // at 0x1C804
    u8 field_1C809;    // at 0x1C809
};

//! @brief Small object reached from Unk803433E4::p04
struct Unk04 {
    u8 pad_00[0x3];  // at 0x0
    u8 field_03;     // at 0x3
    u8 pad_04[0x2];  // at 0x4
    u8 field_06;     // at 0x6
    u8 field_07;     // at 0x7
    u8 pad_08[0x12 - 0x8];
    u8 field_12;     // at 0x12
    u8 field_13;     // at 0x13
    u8 field_14;     // at 0x14
    u8 pad_15[0x1C - 0x15];
    u8 field_1C;     // at 0x1C
    u8 pad_1D[0x21 - 0x1D];
    u8 field_21;     // at 0x21
    u8 field_22;     // at 0x22
    u8 pad_23[0x25 - 0x23];
    u8 field_25;     // at 0x25
    u8 pad_26[0x2C - 0x26];
    u8 field_2C;     // at 0x2C
    u8 pad_2D[0x2F - 0x2D];
    u8 field_2F;     // at 0x2F
};

//! @brief Small object reached from Unk803433E4::p08
struct Unk08 {
    u8 pad_00[0x4];  // at 0x0
    void* p04;       // at 0x4
    u8 pad_08[0x4];  // at 0x8
    void* p0C;       // at 0xC
    u8 pad_10[0x20]; // at 0x10
    void* p30;       // at 0x30
};

//! @brief Object at 0x44 reached through Unk08::p04
struct Unk44 {
    u8 pad_00[0x44]; // at 0x0
    s32 field_44;    // at 0x44
};

//! @brief Object at 0x78 reached through Unk08::p30
struct Unk78 {
    u8 pad_00[0x78]; // at 0x0
    s32 field_78;    // at 0x78
};

//! @brief Small object reached from Unk803433E4::p0C
struct Unk0C {
    u8 pad_00[0x8]; // at 0x0
    u32 field_08;   // at 0x8
    u8 pad_0C[0x48 - 0xC];
    f32 field_48;   // at 0x48
    f32 field_4C;   // at 0x4C
};

//! @brief Layout-like object reached from Unk803433E4::p10
struct Unk10 {
    u8 pad_00[0x194];   // at 0x0
    f32 field_194;      // at 0x194
    f32 field_198;      // at 0x198
    f32 field_19C;      // at 0x19C
    s32 field_1A0;      // at 0x1A0
    f32 field_1A4;      // at 0x1A4
    u8 field_1A8;       // at 0x1A8
    u8 pad_1A9[0x328 - 0x1A9];
    s32 field_328;      // at 0x328
    s32 field_32C;      // at 0x32C
    u8 pad_330[0x334 - 0x330];
    u8 field_334;       // at 0x334
    u8 pad_335[0x33C - 0x335];
    s32 field_33C;      // at 0x33C
    u8 pad_340[0x348 - 0x340];
    u8 field_348;       // at 0x348
};

//! @brief List-like object reached from Unk803433E4::p14
struct Unk14 {
    u8 pad_00[0x8];  // at 0x0
    s32 field_08;    // at 0x8
    u8 pad_0C[0xAC - 0xC];
    u8 unk_AC;       // at 0xAC
    u8 unk_AD;       // at 0xAD
    u8 pad_AE[0x1];  // at 0xAE
    u8 unk_AF;       // at 0xAF
    u8 unk_B0;       // at 0xB0
    u8 field_B1;     // at 0xB1
    u8 pad_B2[0x2];  // at 0xB2
    s32 field_B4;    // at 0xB4
    s32 unk_B8;      // at 0xB8
    u32 field_BC;    // at 0xBC
    u32 field_C0;    // at 0xC0
    u32 field_C4;    // at 0xC4
    u32 field_C8;    // at 0xC8
    u32 field_CC;    // at 0xCC
    s32 field_D0;    // at 0xD0
};

//! @brief Object reached from Unk803433E4::p1C
struct Unk1C {
    u8 pad_00[0x1EF8]; // at 0x0
    s32 field_1EF8;    // at 0x1EF8
    u8 field_1EFC[0x30]; // at 0x1EFC
};

//! @brief Pin-setter like object reached from Unk803433E4::p18
struct Unk18 {
    u8 pad_00[0x4EC];  // at 0x0
    f32 field_4EC;     // at 0x4EC
    f32 field_4F0;     // at 0x4F0
    s32 field_4F4;     // at 0x4F4
    u8 field_4F8;      // at 0x4F8
    u8 field_4F9;      // at 0x4F9
    u8 field_4FA;      // at 0x4FA
    u8 pad_4FB[0x50C - 0x4FB];
    u8 field_50C;      // at 0x50C
};

//! @brief Object reached from Unk803433E4::p28
struct Unk28 {
    u8 pad_00[0x8];  // at 0x0
    u8 field_08;     // at 0x8
    u8 pad_09[0x3];  // at 0x9
    u32 entries[1];  // at 0xC
};

//! @brief Lane fields this batch reaches that bowling.h keeps padded
struct LaneView {
    u8 pad_00[0x1F08];   // at 0x0
    f32 field_1F08;      // at 0x1F08
    u8 pad_1F0C[0x1F18 - 0x1F0C];
    f32 field_1F18;      // at 0x1F18
    u8 pad_1F1C[0x1F28 - 0x1F1C];
    f32 field_1F28;      // at 0x1F28
    u8 pad_1F2C[0x1FA1 - 0x1F2C];
    u8 field_1FA1;       // at 0x1FA1
    u8 pad_1FA2[0x1FF0 - 0x1FA2];
    u8 field_1FF0;       // at 0x1FF0
    u8 field_1FF1;       // at 0x1FF1
};

//! @brief Trajectory guide reached from Unk08::p0C
struct UnkTrajectory {
    u8 pad_00[0x4C];   // at 0x0
    s32 field_4C;      // at 0x4C
    s32 field_50;      // at 0x50
    f32 field_54;      // at 0x54
    f32 field_58;      // at 0x58
    u8 field_5C;       // at 0x5C
    u8 pad_5D[0x64 - 0x5D];
    f32 field_64;      // at 0x64
    f32 field_68;      // at 0x68
};

//! @brief Clears two flags through a fresh pointer, as retail does
static inline void ClearUnk04Flags(Unk04* p) {
    p->field_07 = 0;
    p->field_22 = 0;
}

//! @brief 0x30-byte value produced by fn_8031EFE4
struct Unk30 {
    u32 words[12];
};

//! @brief Looks up the current entry flag from a Unk14
static inline s32 GetUnk14Flag(Unk14* p) {
    s32 v = p->field_B4;
    return v >= 0 ? v : *(s32*)((u8*)p + p->field_08 * 0x28 + 0x30);
}

/**
 * @brief Updates the bowling lane state machine
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80344400(Unk803433E4* pObj) {
    if (pObj->field_1C7D8 == 0) {
        Unk14* p14 = (Unk14*)pObj->p14;
        f32 f = (GetUnk14Flag(p14) & 1) ? lbl_804C64F0 : lbl_804C64F4;

        pObj->field_1C7E8 = f;
        ((Unk10*)pObj->p10)->field_1A4 = (f32)(f64)f;

        ((Unk14*)pObj->p14)->field_D0 = GetUnk14Flag((Unk14*)pObj->p14);

        Unk10* p10 = (Unk10*)pObj->p10;
        if (p10->field_328 != 2) {
            p10->field_328 = 2;
            p10->field_32C = -1;
            p10->field_334 = 0;
        }

        fn_8031FDC4(pObj->p0C, 0, 1);
        ((Unk1C*)pObj->p1C)->field_1EF8 = 0;
        Unk04* p04 = (Unk04*)pObj->p04;
        p04->field_12 = 1;
        p04->field_22 = 0;

        s32 idx = fn_801F93FC(lbl_804BF740);
        fn_80347C9C(pObj->p28, idx);

        ((Unk0C*)pObj->p0C)->field_08 = fn_801F93FC(lbl_804BF740);

        Unk78* p78 = (Unk78*)((Unk08*)pObj->p08)->p30;
        idx = fn_801F93FC(lbl_804BF740);
        p78->field_78 = *(u32*)((u8*)pObj->p28 + idx * 4 + 0xC);

        idx = fn_801F93FC(lbl_804BF740);
        fn_80345D88(pObj, pObj->field_1C7E0[idx]);
        pObj->field_1C7E4 = 1;
        ((Unk44*)((Unk08*)pObj->p08)->p04)->field_44 = 8;
    }

    Unk04* p04 = (Unk04*)pObj->p04;
    if (p04->field_22 != 0) {
        p04->field_12 = 0;
        p04->field_22 = 0;
        pObj->field_1C7D4 = 1;
        pObj->field_1C7D8 = -1;
        ((Unk44*)((Unk08*)pObj->p08)->p04)->field_44 = 1;
    }

    fn_8031B3C0(pObj->p10);
    fn_8031F28C(pObj->p0C, 0);

    Unk30 local;
    fn_8031EFE4(&local, pObj->p0C);
    *(Unk30*)((Unk1C*)pObj->p1C)->field_1EFC = local;
}

/**
 * @brief Sets up the state of this object for the given state IDs
 *
 * @param pObj Unknown object
 * @param stateID State ID
 * @param prevStateID Previous state ID
 */
extern "C" void fn_803449B8(Unk803433E4* pObj, u32 stateID,
                           s32 prevStateID) {
    if (prevStateID == 2) {
        fn_8031B3C0(pObj->p10);
        fn_8031641C(pObj->p08, stateID);
    }

    if (stateID == 1 && prevStateID == 6) {
        fn_803165D8(pObj->p08);
        fn_803415A4(pObj->p1C);

        if (pObj->field_1C7D4 == 2) {
            fn_80320EF8(pObj->p18);
        }
    }

    if (stateID == 4 && prevStateID == 3) {
        fn_8032F514(pObj->p04);
        fn_80320EFC(pObj->p18);
    }
}

/**
 * @brief Does nothing
 */
extern "C" void fn_803460F8() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_80346568() {}
