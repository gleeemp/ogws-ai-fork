#include <Pack/RPSports/RPBowScene/RPBowSound.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>
#include <Pack/RPUtility/RPUtlLytBase.h>

#include <math.h>
#include <string.h>

// Forward declarations
struct BowPad;
struct Unk80320EFC;
struct Unk80320EFCState;

// Declarations of functions defined in other units
extern "C" void fn_8031EB18(Unk80320EFCState* pState);
extern "C" void fn_80347A2C(BowPad* pPad);

// Declarations of functions defined in this unit, used before their definition
extern "C" f32 fn_80321F0C(Unk80320EFC* pObj, f32 angle);
extern "C" f32 fn_80321FB0(f32 a, f32 b);

/**
 * @brief Linearly interpolates a float table at a fractional index
 *
 * @param value Fractional index
 * @param pTable Table to read
 * @param count Table length
 * @return Interpolated value
 */
static inline f32 InterpolateTable(f32 value, const f32* pTable, s32 count,
                                   s32 ofs) {
    s32 index = (s32)value;
    f32 frac = value - (f32)index;

    if (index < 0) {
        index = 0;
    }

    if (index >= count - 1) {
        return pTable[(count - 1) + ofs];
    }

    f32 lo = pTable[index + ofs];
    f32 hi = pTable[index + 1 + ofs];
    return frac * (hi - lo) + lo;
}

static inline f32 InterpolateTablePair(f32 value, const f32* pTable,
                                       s32 count, s32 stride, s32 ofs) {
    s32 index = (s32)value;
    f32 frac = value - (f32)index;

    if (index < 0) {
        index = 0;
    }

    if (index >= count - 1) {
        return pTable[(count - 1) * stride + ofs];
    }

    f32 lo = pTable[index * stride + ofs];
    f32 hi = pTable[(index + 1) * stride + ofs];
    return frac * (hi - lo) + lo;
}

/**
 * @brief Wraps an angle in radians into [-pi, pi]
 *
 * @param angle Angle in radians
 * @return Wrapped angle
 */
static inline f32 NormalizeAngle(f32 angle) {
    while (angle > 6.28318f) {
        angle -= 6.28318f;
    }

    while (angle < -6.28318f) {
        angle += 6.28318f;
    }

    if (angle > 3.14159f) {
        angle = -3.14159f + (angle - 3.14159f);
    }

    if (angle < -3.14159f) {
        angle = 3.14159f - (-angle - 3.14159f);
    }

    return angle;
}

/**
 * @brief Destroys and optionally frees the specified sound actor
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 *
 * TODO(fork): the nested null tests and the two explicit base destructors are
 * the destructor body the compiler inlined for the original's own `~T()`:
 * retail keeps four null tests (three before the handle set, one before the
 * base) and `pObj->~RPBowSoundActor()` cannot spell them, because it dispatches
 * through the vtable (50.09%) and the single-test form lands at 97.78%.
 */
extern "C" void* fn_80323680(RPBowSoundActor* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                pObj->TRPSndAudioHandles<8>::~TRPSndAudioHandles();
                pObj->RPSndAudioActorBase::~RPSndAudioActorBase();
            }
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Object holding the table fn_80321FB0 interpolates
 */
struct Unk804BF9A8 {
    u8 pad_00[0x4];  // offset 0x0, size 0x4
    f32* pTable;     // offset 0x4, size 0x4
};

// Declarations of data defined in other units
extern "C" Unk804BF9A8* lbl_804BF9A8;
extern "C" const s32 lbl_804C5DC8;
extern "C" const s32 lbl_804C5DCC;

/**
 * @brief State object the unit keeps at field_0x518 of Unk80320EFC
 *
 * fn_8031EB18 (RPBowSwing.cpp) clears the 0xDC-byte block at 0x10 of it and
 * fn_80322114 tests the word at 0x78. The fields from 0x10 to 0x60 are read by
 * fn_80320EFC and fn_8032212C. TODO(fork): placeholder name and field names;
 * the class is not modeled yet, the two functions are the evidence.
 */
struct Unk80320EFCState {
    char unk00[0x10];   // at 0x0
    u8 mFlag10;         // at 0x10
    u8 mFlag11;         // at 0x11
    u8 mFlag12;         // at 0x12
    u8 mFlag13;         // at 0x13
    s32 mState14;       // at 0x14
    u8 mFlag18;         // at 0x18
    char unk19[0x3];    // at 0x19
    s32 mState1C;       // at 0x1C
    char unk20[0x4];    // at 0x20
    f32 mAngle24;       // at 0x24
    f32 mAngle28;       // at 0x28
    f32 mAngle2C;       // at 0x2C
    char unk30[0x1C];   // at 0x30
    f32 mField4C;       // at 0x4C
    char unk50[0x8];    // at 0x50
    f32 mField58;       // at 0x58
    f32 mField5C;       // at 0x5C
    s32 mField60;       // at 0x60
    char unk64[0x14];   // at 0x64
    u32 mUnk78;         // at 0x78
    char unk7C[0x24];   // at 0x7C
    f32 mFieldA0;       // at 0xA0
    f32 mFieldA4;       // at 0xA4
    f32 mFieldA8;       // at 0xA8
    f32 mFieldAC;       // at 0xAC
};

/**
 * @brief Block at 0x4E8 of Unk80320EFC, cleared as one piece by the reset
 *
 * TODO(fork): placeholder names; the members are the words fn_803231A4 writes,
 * and nothing in the unit names them yet (R7 open naming).
 */
struct Unk80320EFCBlock {
    // total size: 0x30
    f32 mField4E8;                // at 0x4E8
    f32 mField4EC;                // at 0x4EC
    f32 mUnk4F0;                  // at 0x4F0
    u32 mUnk4F4;                  // at 0x4F4
    u8 mUnk4F8;                   // at 0x4F8
    u8 mUnk4F9;                   // at 0x4F9
    u8 mUnk4FA;                   // at 0x4FA
    u8 mUnk4FB;                   // at 0x4FB
    u8 mUnk4FC;                   // at 0x4FC
    u8 mUnk4FD;                   // at 0x4FD
    u8 mUnk4FE;                   // at 0x4FE
    u8 unk4FF;                    // at 0x4FF
    f32 mUnk500;                  // at 0x500
    s32 mUnk504;                  // at 0x504
    s32 mUnk508;                  // at 0x508
    u8 mUnk50C;                   // at 0x50C
    char unk50D[0x3];              // at 0x50D
    s32 mUnk510;                  // at 0x510
    u8 mUnk514;                   // at 0x514
    u8 mUnk515;                   // at 0x515
    char unk516[0x2];              // at 0x516
};

/**
 * @brief Object operated on by this unit
 */
struct Unk80320EFC {
    // total size: 0x538
    u8 pad_00[0x4];               // at 0x0
    f32 field_0x04;               // at 0x4
    f32 field_0x08;               // at 0x8
    f32 field_0x0C;               // at 0xC
    u8 pad_10[0x460 - 0x10];       // at 0x10
    f32 field_0x460;              // at 0x460
    f32 field_0x464;              // at 0x464
    f32 field_0x468;              // at 0x468
    u8 pad_46C[0x478 - 0x46C];     // at 0x46C
    f32 field_0x478;              // at 0x478
    f32 field_0x47C;              // at 0x47C
    nw4r::math::VEC3 field_0x480;  // at 0x480
    nw4r::math::VEC3 field_0x48C;  // at 0x48C
    u8 field_0x498;               // at 0x498
    u8 pad_499[0x4AC - 0x499];     // at 0x499
    u32 field_0x4AC;              // at 0x4AC
    u8 pad_4B0[0x4B4 - 0x4B0];     // at 0x4B0
    f32 field_0x4B4;              // at 0x4B4
    f32 field_0x4B8;              // at 0x4B8
    f32 field_0x4BC;              // at 0x4BC
    f32 field_0x4C0;              // at 0x4C0
    f32 field_0x4C4;              // at 0x4C4
    f32 field_0x4C8;              // at 0x4C8
    f32 field_0x4CC;              // at 0x4CC
    f32 field_0x4D0;              // at 0x4D0
    f32 field_0x4D4;              // at 0x4D4
    s32 field_0x4D8;              // at 0x4D8
    f32 field_0x4DC;              // at 0x4DC
    f32 field_0x4E0;              // at 0x4E0
    f32 field_0x4E4;              // at 0x4E4
    Unk80320EFCBlock mBlock;       // at 0x4E8
    Unk80320EFCState* mpUnk518;    // at 0x518
    Bowling::LaneContext* mpLane; // at 0x51C
    Bowling::NpcLaneDataHolder* mpNpcLaneData; // at 0x520
    BowPad* mpPad;                 // at 0x524
    u32 field_0x528;               // at 0x528
    RPBowSoundActor* mpSoundActor; // at 0x52C
    RPBowBallSndObject* mpBallSndObject; // at 0x530
    f32 field_0x534;               // at 0x534
};

/**
 * @brief Object tested against the bounds handled by this unit
 */
struct UnkBBox {
    // total size: 0x10
    f32 field_0x00;         // offset 0x0, size 0x4
    u8 pad_04[0x4];         // offset 0x4, size 0x4
    f32 field_0x08;         // offset 0x8, size 0x4
};

/**
 * @brief Bounds used by the test of this unit
 */
struct UnkBBoxBounds {
    // total size: 0x5C
    u8 pad_00[0x10];        // offset 0x0, size 0x10
    f32 field_0x10;         // offset 0x10, size 0x4
    u8 pad_14[0x38];        // offset 0x14, size 0x38
    f32 field_0x4C;         // offset 0x4C, size 0x4
    f32 field_0x50;         // offset 0x50, size 0x4
    f32 field_0x54;         // offset 0x54, size 0x4
    f32 field_0x58;         // offset 0x58, size 0x4
};

/**
 * @brief Maps an angle to the range handled by the object's three fields
 *
 * @param pObj Object holding the range
 * @param angle Angle in radians
 * @return Mapped angle
 */
static inline f32 MapAngle(Unk80320EFC* pObj, f32 angle) {
    if (angle > 1.570795f) {
        f32 temp = 1.570795f + angle;
        return pObj->field_0x0C * (3.14159f - temp) + temp;
    }

    if (angle < -1.570795f) {
        return pObj->field_0x08;
    }

    return -(1.570795f - angle) * pObj->field_0x04 + 3.14159f;
}

extern "C" void fn_801C3B94(u32 color, u8 width, f32 x1, f32 y1, f32 x2,
                            f32 y2);
extern "C" void fn_801C3CB0(u32 color, f32 x1, f32 y1, f32 x2, f32 y2);
extern "C" void fn_801C3D40(u32 color, u8 width, f32 x1, f32 y1, f32 x2,
                            f32 y2);
extern "C" void fn_801C38B8(const char* pStr, int arg1, f32 x, f32 y,
                            f32 scale, int arg5);
extern "C" void fn_801C39CC(f32 x, f32 y);
extern "C" void fn_801C39E4();
extern "C" char lbl_803929E0[];
extern "C" f32 lbl_804BF9B0[2];

extern "C" void fn_80320EFC(Unk80320EFC* pObj) {
    if (pObj->field_0x498 == 0) {
        return;
    }

    f32 f23 = 0.5f * (300.0f + 430.0f);
    f32 f24 = 0.5f * (50.0f + 180.0f);

    fn_801C3B94(0x60FFFFFF, 8, 50.0f, f23, 180.0f, f23);
    fn_801C3B94(0x60FFFFFF, 8, f24, 300.0f, f24, 430.0f);
    fn_801C3D40(0x60FFFFFF, 8, 50.0f, 300.0f, 180.0f, 430.0f);

    fn_801C3B94(-0x100, 0x18, f24, f23,
                60.0f * (f32)cos(pObj->mpUnk518->mAngle24) + f24,
                60.0f * (f32)sin(pObj->mpUnk518->mAngle24) + f23);

    for (s32 i = 0; i < 32; i++) {
        f32 angle = 2.0f * (3.14159f * ((f32)i * 0.03125f)) - 3.14159f;
        f32 cx = 60.0f * (f32)cos(angle) + f24;
        f32 cy = 60.0f * (f32)sin(angle) + f23;

        fn_801C3CB0(0xC0FF0000, f24 - 2.0f, f23 - 2.0f, 2.0f + f24,
                    2.0f + f23);

        f32 mapped1 = MapAngle(pObj, angle);
        f32 mapped2 = MapAngle(pObj, angle);
        fn_801C3B94(0xC0FFFFFF, 8, cx, cy,
                    cx - 15.0f * (f32)cos(mapped1),
                    cy - 15.0f * (f32)sin(mapped2));
    }

    fn_801C38B8(lbl_803929E0, -1, 80.0f * (f32)cos(0.0f) + f24,
                80.0f * (f32)sin(0.0f) + f23, 1.0f, 1);
    fn_801C38B8(lbl_803929E0 + 2, -1,
                80.0f * (f32)cos(1.570795f) + f24,
                80.0f * (f32)sin(1.570795f) + f23 - 5.0f, 1.0f, 1);
    fn_801C38B8(lbl_803929E0 + 5, -1,
                80.0f * (f32)cos(-1.570795f) + f24,
                80.0f * (f32)sin(-1.570795f) + f23, 1.0f, 1);
    fn_801C38B8(lbl_803929E0 + 9, -1,
                80.0f * (f32)cos(-2.967057f) + f24,
                80.0f * (f32)sin(-2.967057f) + f23 - 3.0f, 1.0f, 1);
    fn_801C38B8(lbl_803929E0 + 0xE, -1,
                80.0f * (f32)cos(3.14159f) + f24,
                80.0f * (f32)sin(3.14159f) + f23, 1.0f, 1);

    for (s32 i = 0; i < 64; i++) {
        f32 angle = 2.0f * (3.14159f * ((f32)i * 0.015625f)) - 3.14159f;
        f32 cx = 50.0f * (f32)cos(angle) + f24;
        f32 cy = 50.0f * (f32)sin(angle) + f23;
        s32 value = (s32)(255.0f * fn_80321F0C(pObj, angle));
        u32 color = 0xFF000000 | (((u32)value & 0xFF) << 16) |
                    (((u32)value & 0xFF) << 8) | ((u32)value & 0xFF);

        fn_801C3CB0(color, cx - 3.0f, cy - 3.0f, 3.0f + cx, 3.0f + cy);
    }

    if (pObj->mpUnk518->mFlag10 != 0) {
        fn_801C3B94(0xFFA00000, 0x10, f24, f23,
                    80.0f * (f32)cos(NormalizeAngle(pObj->mpUnk518->mAngle28)) +
                        f24,
                    80.0f * (f32)sin(NormalizeAngle(pObj->mpUnk518->mAngle28)) +
                        f23);
        fn_801C3B94(0xFFFFFFFF, 0x10, f24, f23,
                    80.0f * (f32)cos(NormalizeAngle(pObj->mpUnk518->mAngle2C)) +
                        f24,
                    80.0f * (f32)sin(NormalizeAngle(pObj->mpUnk518->mAngle2C)) +
                        f23);
    }

    f32 c570 = 570.0f;
    f32 c200 = 200.0f;
    f32 c350 = 350.0f;
    f32 c330 = 330.0f;

    fn_801C3CB0(0xA0000000, c570 - 80.0f, c350 - c330 - 50.0f,
                c570 + c200 + 50.0f, c350 + c330);

    fn_801C3B94(0xFFFFFFFF, 0x10, c570, c350, c570 + c200, c350);
    fn_801C3B94(0xFFFFFFFF, 0x10, c570, c350, c570, c350 - c330);

    for (f32 f = 1.0f; f <= 16.0f; f += 1.0f) {
        RPUtlLytBase::beginDrawLine(0xFF808000, 0x10, 8);
        f32 x = 0.0f;
        f32 y = 0.0f;

        for (s32 i = 0; i < 16; i++) {
            f32 pos = 16.0f * ((f32)i * 0.0625f);
            f32 value = fn_80321FB0(f, pos);
            y = -(28.0f * value - 350.0f);
            x = 12.0f * pos + 570.0f;
            fn_801C39CC(x, y);
        }

        fn_801C39E4();

        char text[0x100];
        sprintf(text, lbl_803929E0 + 0x12, f);
        fn_801C38B8(text, 0xFFFF00FF, x, y, 0.7f, 0);
    }

    RPUtlLytBase::beginDrawLine(0xFF80FF80, 0x10, 8);
    for (s32 i = 0; i < 16; i++) {
        f32 pos = 16.0f * ((f32)i * 0.0625f);
        f32 value = InterpolateTablePair(pos, lbl_804BF9A8->pTable,
                                        lbl_804C5DC8, 64, 0x5F4);
        fn_801C39CC(12.0f * pos + 570.0f, -(28.0f * (10.0f * value) - 350.0f));
    }
    fn_801C39E4();

    if (pObj->mpUnk518->mFlag11 != 0) {
        f32 x = 12.0f * (10.0f * pObj->mpUnk518->mField5C) + 570.0f;
        fn_801C3B94(0xFFFF00FF, 8, x, 30.0f + 350.0f, x, 350.0f - 330.0f);

        char text[0x100];
        sprintf(text, lbl_803929E0 + 0x1A, 10.0f * pObj->mpUnk518->mField5C);
        fn_801C38B8(text, 0xFFFF00FF,
                    12.0f * (10.0f * pObj->mpUnk518->mField5C) + 570.0f,
                    36.0f + 350.0f, 1.0f, 1);

        RPUtlLytBase::beginDrawLine(0xFFFFFF00, 0x10, 8);
        for (s32 i = 0; i < 16; i++) {
            f32 pos = 16.0f * ((f32)i * 0.0625f);
            f32 value = fn_80321FB0(pObj->mpUnk518->mField58, pos);
            fn_801C39CC(12.0f * pos + 570.0f, -(28.0f * value - 350.0f));
        }
        fn_801C39E4();

        f32 value =
            fn_80321FB0(pObj->mpUnk518->mField58, 10.0f * pObj->mpUnk518->mField5C);
        f32 y = -(28.0f * value - 350.0f);
        fn_801C3B94(0xFFFF00FF, 8, 570.0f - 20.0f, y, 570.0f + 200.0f, y);

        sprintf(text, lbl_803929E0 + 0x1A, value);
        fn_801C38B8(text, 0xFFFF00FF, 570.0f - 42.0f,
                    -(28.0f * value - 350.0f), 1.0f, 1);

        sprintf(text, lbl_803929E0 + 0x20, pObj->mpUnk518->mField58);
        fn_801C38B8(text, 0xFFFF00FF, 0.8f * 200.0f + 570.0f, 350.0f - 30.0f,
                    1.0f, 1);
    }

    if (pObj->mpUnk518->mFlag12 != 0 && pObj->mpUnk518->mState14 == 2) {
        f32 value = InterpolateTablePair(10.0f * pObj->mpUnk518->mField5C,
                                        lbl_804BF9A8->pTable, lbl_804C5DC8, 64,
                                        0x5F4);
        char text[0x100];
        sprintf(text, lbl_803929E0 + 0x2D, value);
        fn_801C38B8(text, 0xFF40FF40, 200.0f * 0.5f + 570.0f,
                    -(330.0f * 0.5f - 350.0f) - 80.0f, 1.0f, 1);

        value = InterpolateTablePair(10.0f * pObj->mpUnk518->mField5C,
                                    lbl_804BF9A8->pTable, lbl_804C5DC8, 64,
                                    0x5F4);
        f32 y = -(28.0f * (10.0f * value) - 350.0f);
        fn_801C3B94(0xFF40FF40, 8, 570.0f - 20.0f, y, 570.0f + 200.0f, y);
    }

    fn_801C3CB0(0xA0000000, 0.0f, -30.0f, 330.0f, 245.0f);
    fn_801C3B94(0xFFFFFFFF, 0x10, 80.0f, 200.0f, 80.0f + 200.0f, 200.0f);
    fn_801C3B94(0xFFFFFFFF, 0x10, 80.0f, 200.0f, 80.0f, 200.0f - 180.0f);

    RPUtlLytBase::beginDrawLine(0xFFFFFF00, 0x20, 8);
    for (s32 i = 0; i < 32; i++) {
        f32 pos = 16.0f * ((f32)i * 0.03125f);
        f32 value = InterpolateTable(pos, lbl_804BF9A8->pTable,
                                     lbl_804C5DCC, 0x6ED);
        fn_801C39CC(12.0f * pos + 80.0f, -(17.0f * value - 200.0f));
    }
    fn_801C39E4();

    if (pObj->mpUnk518->mFlag10 != 0) {
        char text[0x100];
        f32 x = 12.0f * pObj->mpUnk518->mField58 + 80.0f;
        fn_801C3B94(0xFFFF00FF, 8, x, 30.0f + 200.0f, x, 200.0f - 180.0f);

        sprintf(text, lbl_803929E0 + 0x1A, pObj->mpUnk518->mField58);
        fn_801C38B8(text, 0xFFFF00FF,
                    12.0f * pObj->mpUnk518->mField58 + 80.0f, 36.0f + 200.0f,
                    1.0f, 1);

        f32 value = InterpolateTable(pObj->mpUnk518->mField58,
                                     lbl_804BF9A8->pTable,
                                     lbl_804C5DCC, 0x6ED);
        f32 y = -(17.0f * value - 200.0f);
        fn_801C3B94(0xFFFF00FF, 8, 80.0f - 20.0f, y, 80.0f + 200.0f, y);

        sprintf(text, lbl_803929E0 + 0x1A, value);
        fn_801C38B8(text, 0xFFFF00FF, 80.0f - 42.0f, -(17.0f * value - 200.0f),
                    1.0f, 1);
    }

    if (pObj->mpUnk518->mFlag10 != 0) {
        if (pObj->mpUnk518->mField60 < (s32)pObj->field_0x4AC) {
            lbl_804BF9B0[0] = pObj->mpUnk518->mFieldA0;
            lbl_804BF9B0[1] = pObj->mpUnk518->mFieldA4;
        }

        char text[0x100];
        sprintf(text, lbl_803929E0 + 0x42, lbl_804BF9B0[0], lbl_804BF9B0[1]);
        fn_801C38B8(text, -1, 570.0f, 400.0f, 1.0f, 0);

        sprintf(text, lbl_803929E0 + 0x5B, pObj->mpUnk518->mFieldA8,
                pObj->mpUnk518->mFieldA8 /
                    (pObj->mpUnk518->mFieldA8 + pObj->mpUnk518->mFieldAC));
        fn_801C38B8(text, -1, 570.0f, 420.0f, 1.0f, 0);

        if ((s32)pObj->mBlock.mUnk504 == 1) {
            fn_801C38B8(lbl_803929E0 + 0x65, -1, 570.0f, 440.0f, 1.0f, 0);
        }
        if ((s32)pObj->mBlock.mUnk504 == 2) {
            fn_801C38B8(lbl_803929E0 + 0x6E, -1, 570.0f, 440.0f, 1.0f, 0);
        }
        if ((s32)pObj->mBlock.mUnk504 == 3) {
            fn_801C38B8(lbl_803929E0 + 0x77, -1, 570.0f, 440.0f, 1.0f, 0);
        }
        if ((s32)pObj->mBlock.mUnk504 == 4) {
            fn_801C38B8(lbl_803929E0 + 0x80, -1, 570.0f, 440.0f, 1.0f, 0);
        }
        if ((s32)pObj->mBlock.mUnk504 == 5) {
            fn_801C38B8(lbl_803929E0 + 0x89, -1, 570.0f, 440.0f, 1.0f, 0);
        }
    }
}

/**
 * @brief Interpolates the table of this object at the given position
 *
 * @param a Row selector
 * @param b Position inside the row
 * @return Interpolated value
 */
extern "C" f32 fn_80321FB0(f32 a, f32 b) {
    f32 t = a - 1.0f;
    s32 idx = (s32)t;

    if (idx >= 14) {
        idx = 14;
    }

    f32 frac = t - (f32)idx;

    if (idx < 0) {
        idx = 0;
        frac = 0.0f;
    }

    s32 n = lbl_804C5DC8;
    f32 values[32];

    if (n > 0) {
        f32* pLoBase = lbl_804BF9A8->pTable;
        f32* pHiBase = lbl_804BF9A8->pTable;

        for (s32 i = 0; i < n; i++) {
            s32 i0 = idx < 6 ? idx : 6;
            s32 i1 = idx + 1 < 6 ? idx + 1 : 6;

            f32 lo = pLoBase[i0 + 0x5ED];
            f32 hi = pHiBase[i1 + 0x5ED];

            if (lo < 0.0f) {
                lo = 0.0f;
            }

            if (hi < 0.0f) {
                hi = 0.0f;
            }

            values[i] = frac * (hi - lo) + lo;
            pLoBase += 16;
            pHiBase += 16;
        }
    }

    s32 j = (s32)b;
    f32 frac2 = b - (f32)j;

    if (j < 0) {
        j = 0;
    }

    if (j >= n - 1) {
        return values[n - 1];
    }

    return frac2 * (values[j + 1] - values[j]) + values[j];
}

extern "C" s32 fn_80324584(Bowling::LaneContext* pLane, nw4r::math::VEC3* pPos,
                           nw4r::math::VEC3* pDirection, f32 offset);
extern "C" void fn_80324B18(Bowling::LaneContext* pLane, nw4r::math::VEC3* pSrc);
extern "C" void fn_80324B50(Bowling::LaneContext* pLane, nw4r::math::VEC3* pA,
                            nw4r::math::VEC3* pB);

namespace Bowling {
void fn_80324DD0(LaneContext* pLane, nw4r::math::VEC3* pDirection, u8 arg2);
} // namespace Bowling

extern "C" s32 fn_8031C3C0(void* pObj);
extern "C" s32 fn_8031C388(void* pObj, f32* pOut, u32* pIndex);
extern "C" void fn_8031C3F8(void* pObj, nw4r::math::VEC3* pVecs, s32 count,
                            s32 flag, u8 arg, f32 value);
extern "C" void fn_8031FDA8(Bowling::NpcLaneDataHolder* pObj);
extern "C" void fn_8031EFE4(nw4r::math::MTX34* pOut,
                            Bowling::NpcLaneDataHolder* pObj);
extern "C" void fn_8031FCB4(nw4r::math::VEC3* pOut,
                            Bowling::NpcLaneDataHolder* pObj);
extern "C" void fn_8034771C(BowPad* pPad, f32 f1, f32 f2);
extern "C" s32 fn_803476EC(BowPad* pPad);
extern "C" void fn_80347638(nw4r::math::VEC3* pOut, BowPad* pPad, int index);
extern "C" s32 fn_803479A8(BowPad* pPad);
extern "C" void fn_803475E4(BowPad* pPad, int frame, f32 power);
extern "C" u32 fn_80347B0C(BowPad* pPad);

/**
 * @brief Updates the ball, the swing state and the sound of the object
 *
 * @param pObj Object to update
 *
 * TODO(fork): 86.69% registers: retail copies the VEC3 arguments into fresh
 * stack slots before the fn_80324DD0/fn_80324B18 calls and allocates the FPRs
 * differently; every call and referent otherwise agrees.
 */
extern "C" void fn_8032212C(Unk80320EFC* pObj) {
    if (pObj->mBlock.mUnk4F8 == 0) {
        f32 cosVal = -(f32)cos(pObj->mBlock.mField4EC);
        f32 sinVal = (f32)sin(pObj->mBlock.mField4EC);

        nw4r::math::VEC3 dir(sinVal, 0.0f, cosVal);
        nw4r::math::VEC3 pos(pObj->mBlock.mUnk4F0, 0.0f, pObj->mBlock.mField4E8);

        f32 offset =
            pObj->mBlock.mUnk4FE != 0 ? -pObj->field_0x4E4 : pObj->field_0x4E4;
        pObj->mBlock.mUnk508 =
            fn_80324584(pObj->mpLane, &pos, &dir, offset);
    }

    fn_8034771C(pObj->mpPad, 0.0f, pObj->field_0x464);

    s32 count = fn_803476EC(pObj->mpPad);
    if (count > 16) {
        count = 16;
    }

    nw4r::math::VEC3 vecs[16];
    for (s32 i = 0; i < count; i++) {
        nw4r::math::VEC3 vec;
        fn_80347638(&vec, pObj->mpPad, count - i - 1);
        vecs[i] = vec;
    }

    fn_8031C3C0(pObj->mpUnk518);

    s32 flag = 0;
    if (fn_803479A8(pObj->mpPad) != 0 &&
        pObj->mBlock.mUnk510 > pObj->field_0x4D8) {
        flag = 1;
    }

    fn_8031C3F8(pObj->mpUnk518, vecs, count, flag, pObj->mBlock.mUnk4FE,
                pObj->field_0x468);

    f32 fValue;
    u32 index;
    if (fn_8031C388(pObj->mpUnk518, &fValue, &index) != 0) {
        fn_803475E4(pObj->mpPad, index, fValue);
    }

    u8 old13 = pObj->mpUnk518->mFlag13;
    pObj->mpUnk518->mFlag13 = 0;
    if (old13 != 0) {
        fn_8031FDA8(pObj->mpNpcLaneData);
        pObj->mBlock.mUnk4F8 = 1;

        u32 remote = fn_80347B0C(pObj->mpPad);
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        if (pMgr->startSound(pMgr->getSystemSeHandle(), (unsigned int)9)) {
            pMgr->setRemote(remote);
        }
        remote = fn_80347B0C(pObj->mpPad);
        if (pMgr->startSound(pMgr->getSystemSeHandle(), (unsigned int)10)) {
            pMgr->setRemote(remote);
        }
    }

    pObj->mpNpcLaneData->subData.field_0x8 = pObj->mpUnk518->mField4C;
    pObj->mpNpcLaneData->subData.flag_0xC = pObj->mpUnk518->mState1C <= 2;
    pObj->mpNpcLaneData->subData.flag_0xD = pObj->mpUnk518->mFlag10;

    if (pObj->mpUnk518->mState1C >= 4) {
        f32 angle = pObj->mpUnk518->mAngle24;
        if (angle > -1.2217295f && angle < 3.0543237f) {
            pObj->mBlock.mUnk515 = 1;
        }
    }

    if (pObj->mBlock.mUnk4F9 == 0) {
        nw4r::math::MTX34 mtx;
        fn_8031EFE4(&mtx, pObj->mpNpcLaneData);
        pObj->mpLane->throwContext.ballMtx = mtx;

        if (pObj->mpUnk518->mFlag10 != 0) {
            if (pObj->mpUnk518->mField58 > pObj->field_0x478) {
                f32 angle;

                if (pObj->mBlock.mUnk515 != 0) {
                    angle = NormalizeAngle(pObj->mpUnk518->mAngle28);
                } else {
                    angle = 3.0543237f;
                }

                f32 f31;
                if (angle > 1.570795f) {
                    f32 temp = 1.570795f + angle;
                    f31 = pObj->field_0x0C * (3.14159f - temp) + temp;
                } else if (angle < -1.570795f) {
                    f31 = pObj->field_0x08;
                } else {
                    f31 = -(1.570795f - angle) * pObj->field_0x04 + 3.14159f;
                }

                f32 cosA = (f32)cos(f31);
                f32 sinA = (f32)sin(f31);

                nw4r::math::VEC3 dir(0.0f, sinA, cosA);
                if (pObj->mpUnk518->mFlag18 != 0) {
                    pObj->mBlock.mUnk4FA = 1;
                    dir = nw4r::math::VEC3(-0.0f, -sinA, -cosA);
                }

                f32 scale = InterpolateTable(pObj->mpUnk518->mField58,
                                             lbl_804BF9A8->pTable,
                                             lbl_804C5DCC, 0x6ED);
                dir *= scale;

                nw4r::math::VEC3 pos(dir.x, dir.y * pObj->field_0x4D4, dir.z);

                nw4r::math::MTX34 rotMtx;
                MTX34RotXYZFIdx(&rotMtx, 0.0f,
                                40.743664f * -pObj->mBlock.mField4EC, 0.0f);
                VEC3TransformNormal(&pos, &rotMtx, &pos);

                Bowling::fn_80324DD0(pObj->mpLane, &pos,
                                     pObj->mBlock.mUnk4FA);
            } else {
                nw4r::math::VEC3 dir(0.0f, -0.0001f, 0.0f);
                pObj->mBlock.mUnk4FA = 1;
                Bowling::fn_80324DD0(pObj->mpLane, &dir,
                                     pObj->mBlock.mUnk4FA);
            }

            // TODO(fork): pObj->mpBallSndObject's sound sub-object (member at
            // 0x78) gets the calls at its vtable slots 0x60 (3, 0) and (4, 0).
            pObj->mpBallSndObject->startSound((u32)3, (u32)0);
            pObj->mpBallSndObject->startSound((u32)4, (u32)0);
            pObj->mBlock.mUnk4F9 = 1;
        }
    }

    if (pObj->mBlock.mUnk4FB == 0) {
        if (pObj->mpUnk518->mFlag11 != 0) {
            f32 value58 = pObj->mpUnk518->mField58;
            f32 value5C = 10.0f * pObj->mpUnk518->mField5C;

            f32 angle = NormalizeAngle(pObj->mpUnk518->mAngle28);

            f32 mapped =
                ((f32 (*)(Unk80320EFC*, f32))fn_80321F0C)(pObj, angle);
            f32 interp = ((f32 (*)(f32, f32))fn_80321FB0)(value58, value5C);

            nw4r::math::VEC3 vec = pObj->field_0x48C * (interp * mapped);
            nw4r::math::VEC3 normal = pObj->field_0x480;

            if (pObj->mBlock.mUnk4FE == 0) {
                normal.x *= -1.0f;
                normal.z *= -1.0f;
            }

            if ((pObj->mBlock.mUnk4FE != 0 && pObj->mBlock.mUnk508 != 0) ||
                (pObj->mBlock.mUnk4FE == 0 && pObj->mBlock.mUnk508 == 0)) {
                normal.x *= -1.0f;
                normal.z *= -1.0f;
            }

            nw4r::math::MTX34 rotMtx;
            MTX34RotXYZFIdx(&rotMtx, 0.0f,
                            40.743664f * -pObj->mBlock.mField4EC, 0.0f);
            VEC3TransformNormal(&normal, &rotMtx, &normal);
            VEC3TransformNormal(&vec, &rotMtx, &vec);

            fn_80324B50(pObj->mpLane, &normal, &vec);
            pObj->mBlock.mUnk4FB = 1;
        }
    }

    if (pObj->mpUnk518->mFlag12 != 0 && pObj->mBlock.mUnk4FD == 0) {
        if (pObj->mpUnk518->mState14 == 2) {
            nw4r::math::VEC3 pos = pObj->mpLane->throwContext.field_0x40;
            f32 mag = PSVECMag((const Vec*)&pos);

            if (mag / pObj->mpUnk518->mField58 > pObj->field_0x47C) {
                PSVECNormalize((const Vec*)&pos, (Vec*)&pos);

                f32 magDiff = pObj->field_0x47C *
                                  pObj->mpUnk518->mField58 -
                              mag;
                f32 scale = pObj->field_0x4DC * magDiff + mag;
                pos *= scale;

                f32 tableScale = InterpolateTablePair(
                    10.0f * pObj->mpUnk518->mField5C,
                    lbl_804BF9A8->pTable, lbl_804C5DC8, 16, 0x5F4);

                nw4r::math::VEC3 dir = pObj->mpLane->throwContext.field_0x40;
                nw4r::math::VEC3 vec = pos - dir;
                vec *= tableScale;
                vec += dir;

                fn_80324B18(pObj->mpLane, &vec);
            }
        }

        pObj->mBlock.mUnk4FD = 1;
    }

    nw4r::math::VEC3 offset(0.0f, 4.0f, 0.0f);
    nw4r::math::VEC3 pos;
    fn_8031FCB4(&pos, pObj->mpNpcLaneData);
    pos += offset;

    // TODO(fork): pObj->mpBallSndObject's sound sub-object (member at 0x78)
    // takes pos at its vtable slot 0x48.
    pObj->mpBallSndObject->set3DPosition(pos);
}

extern "C" u32 fn_80347B0C(BowPad* pPad);
extern "C" s32 fn_80347A38(BowPad* pPad);
extern "C" s32 fn_803477C0(BowPad* pPad);
extern "C" s32 fn_80347778(BowPad* pPad);
extern "C" s32 fn_80347850(BowPad* pPad);
extern "C" s32 fn_80347960(BowPad* pPad);

/**
 * @brief Updates the rolling sounds and the remote sound flags of the object
 *
 * @param pObj Object to update
 * @param arg Whether the ball's direction bounds are tested
 * @param f1 Sideways bound (a negative value takes the object's own)
 * @param f2 Depth bound (a negative value takes the object's own)
 *
 * TODO(fork): layout/types. The 0x4xx settings block has no named type yet,
 * so most of its fields are still read by offset, and the actor's
 * startSoundWithRemotePlayer slot is unverified.
 */
extern "C" void fn_80322B68(Unk80320EFC* pObj, s32 arg, f32 f1, f32 f2) {
    u8* p = (u8*)pObj;
    f32 f30 = f1;
    f32 f31 = f2;

    pObj->mpSoundActor->field_0x68 = fn_80347B0C(pObj->mpPad);
    pObj->mpBallSndObject->mRemoteFlag = fn_80347B0C(pObj->mpPad);

    if (f30 < 0.0f) {
        f30 = *(f32*)(p + 0x46c);
    }

    if (f31 < 0.0f) {
        f31 = *(f32*)(p + 0x470);
    }

    if (pObj->mBlock.mUnk4F8 != 0) {
        return;
    }

    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();

    if (fn_80347A38(pObj->mpPad)) {
        pObj->mBlock.mUnk4F4 = 1 - pObj->mBlock.mUnk4F4;

        u32 flag = fn_80347B0C(pObj->mpPad);
        if (pMgr->startSound(pMgr->getSystemSeHandle(), (unsigned int)0xB)) {
            pMgr->setRemote(flag);
        }

        flag = fn_80347B0C(pObj->mpPad);
        if (pMgr->startSound(pMgr->getSystemSeHandle(), (unsigned int)0xC)) {
            pMgr->setRemote(flag);
        }
    }

    bool b29 = true;
    bool b30 = true;

    if (arg != 0) {
        f32 s = sin(*(f32*)(p + 0x4ec));
        f32 c = -cos(*(f32*)(p + 0x4ec));
        f32 x = *(f32*)(p + 0x4f0) + (s / -c) * 20.0f;

        if (x < -(f30 - *(f32*)(p + 0x4e0))) {
            b29 = false;
        }

        if (x > f30 - *(f32*)(p + 0x4e0)) {
            b30 = false;
        }
    }

    bool b28 = false;
    bool b27 = false;
    f32 f29;

    if (pObj->mBlock.mUnk4F4 == 0) {
        f29 = pObj->mBlock.mUnk50C ? *(f32*)(p + 0x45c) : *(f32*)(p + 0x454);

        if (fn_803477C0(pObj->mpPad)) {
            if (b29) {
                b28 = true;
                *(f32*)(p + 0x4f0) -= f29;
            } else {
                b27 = true;
            }
        }

        if (fn_80347778(pObj->mpPad)) {
            if (b30) {
                b28 = true;
                *(f32*)(p + 0x4f0) += f29;
            } else {
                b27 = true;
            }
        }
    } else {
        f29 = pObj->mBlock.mUnk50C ? *(f32*)(p + 0x460) : *(f32*)(p + 0x458);

        if (fn_803477C0(pObj->mpPad)) {
            if (b29) {
                b28 = true;
                *(f32*)(p + 0x4ec) -= f29;
            } else {
                b27 = true;
            }
        }

        if (fn_80347778(pObj->mpPad)) {
            if (b30) {
                b28 = true;
                *(f32*)(p + 0x4ec) += f29;
            }
        }
    }

    if (*(f32*)(p + 0x4f0) < pObj->mBlock.mUnk500 - f30) {
        *(f32*)(p + 0x4f0) = pObj->mBlock.mUnk500 - f30;
        b27 = true;
    }

    if (*(f32*)(p + 0x4f0) > pObj->mBlock.mUnk500 + f30) {
        *(f32*)(p + 0x4f0) = pObj->mBlock.mUnk500 + f30;
        b27 = true;
    }

    if (*(f32*)(p + 0x4ec) < -f31) {
        *(f32*)(p + 0x4ec) = -f31;
        b27 = true;
    }

    if (*(f32*)(p + 0x4ec) > f31) {
        *(f32*)(p + 0x4ec) = f31;
        b27 = true;
    }

    u8 old514 = pObj->mBlock.mUnk514;
    pObj->mBlock.mUnk514 = 0;

    if (b27) {
        if (old514 == 0) {
            u32 flag = fn_80347B0C(pObj->mpPad);
            if (pMgr->startSound(pMgr->getSystemSeHandle(), (unsigned int)0x29)) {
                pMgr->setRemote(flag);
            }

            flag = fn_80347B0C(pObj->mpPad);
            if (pMgr->startSound(pMgr->getSystemSeHandle(), (unsigned int)0x2A)) {
                pMgr->setRemote(flag);
            }
        }

        pObj->mBlock.mUnk514 = 1;
    } else if (b28) {
        u32 flag = fn_80347B0C(pObj->mpPad);

        if (pObj->mBlock.mUnk4F4 == 0) {
            pObj->mpSoundActor->startSoundWithRemotePlayer(5, flag);
            flag = fn_80347B0C(pObj->mpPad);
            pObj->mpSoundActor->startSoundWithRemotePlayer(6, flag);
        } else {
            pObj->mpSoundActor->startSoundWithRemotePlayer(7, flag);
            flag = fn_80347B0C(pObj->mpPad);
            pObj->mpSoundActor->startSoundWithRemotePlayer(8, flag);
        }
    }

    bool b27b = false;

    if (pObj->mBlock.mUnk50C) {
        if (fn_80347850(pObj->mpPad) || fn_80347960(pObj->mpPad)) {
            b27b = true;

            if (fn_80347960(pObj->mpPad)) {
                pObj->mBlock.mUnk510 = 0;
            }
        }
    } else if (fn_80347850(pObj->mpPad)) {
        b27b = true;
    }

    if (b27b) {
        u8 s50c = pObj->mBlock.mUnk50C;
        pObj->mBlock.mUnk510 = 0;
        pObj->mBlock.mUnk50C = s50c ? 0 : 1;

        if (s50c) {
            u32 flag = fn_80347B0C(pObj->mpPad);
            if (pMgr->startSound(pMgr->getSystemSeHandle(), (unsigned int)0xD)) {
                pMgr->setRemote(flag);
            }

            flag = fn_80347B0C(pObj->mpPad);
            if (pMgr->startSound(pMgr->getSystemSeHandle(), (unsigned int)0xE)) {
                pMgr->setRemote(flag);
            }
        } else {
            u32 flag = fn_80347B0C(pObj->mpPad);
            if (pMgr->startSound(pMgr->getSystemSeHandle(), (unsigned int)0xF)) {
                pMgr->setRemote(flag);
            }

            flag = fn_80347B0C(pObj->mpPad);
            if (pMgr->startSound(pMgr->getSystemSeHandle(), (unsigned int)0x10)) {
                pMgr->setRemote(flag);
            }
        }
    }

    if (pObj->mBlock.mUnk50C) {
        pObj->mBlock.mUnk510 = 0;
    } else {
        pObj->mBlock.mUnk510++;
    }
}

/**
 * @brief Sets up the bowling object this unit operates on
 *
 * @param pObj Object to set up
 *
 * TODO(fork): 49% layout/types. The 0x4E4-byte settings block at 0x4 has no
 * named type yet, so its stores below are by offset, in retail order; the two
 * sound objects at 0x52C/0x530 are the header's RPBowSoundActor and
 * RPBowBallSndObject, and the rest of the layout is in Unk80320EFC.
 */
extern "C" void fn_80323228(Unk80320EFC* pObj) {
    u8* q = (u8*)pObj + 4;

    memset(q, 0, 0x4E4);

    pObj->mpSoundActor = new RPBowSoundActor();
    pObj->mpBallSndObject = new RPBowBallSndObject();

    *(f32*)(q + 0x460) = 0.1f;
    *(f32*)(q + 0x464) = 3.4f;
    *(f32*)(q + 0x4) = 2.28f;
    *(f32*)(q + 0x0) = 0.14f;
    *(f32*)(q + 0x8) = 0.57f;
    *(f32*)(q + 0x44c) = 2.0f;
    *(f32*)(q + 0x450) = 0.1f;
    *(f32*)(q + 0x454) = 0.0015f;
    *(f32*)(q + 0x458) = 0.05f;
    *(f32*)(q + 0x45c) = 0.0006f;
    *(f32*)(q + 0x468) = 6.0f;
    *(f32*)(q + 0x46c) = 0.14f;
    *(f32*)(q + 0x470) = 0.3f;
    *(f32*)(q + 0x474) = 1.2f;
    *(u8*)(q + 0x494) = 0;
    *(f32*)(q + 0x478) = 0.01f;
    *(nw4r::math::VEC3*)(q + 0x488) = nw4r::math::VEC3(-0.22f, 0.0f, -0.22f);
    *(nw4r::math::VEC3*)(q + 0x47c) = nw4r::math::VEC3(-1.0f, 1.0f, 0.0f);
    *(f32*)(q + 0x498) = 0.22f;
    *(f32*)(q + 0x49c) = 1.8f;
    *(f32*)(q + 0x4a0) = 1.8f;
    *(f32*)(q + 0x4a4) = 0.22f;
    *(u32*)(q + 0x4a8) = 15;
    *(f32*)(q + 0x4ac) = 85.0f;
    *(f32*)(q + 0x460) = 1.0f;
    *(f32*)(q + 0x464) = 3.4f;
    *(f32*)(q + 0x4b0) = -90.0f;
    *(f32*)(q + 0x4b4) = -20.0f;
    *(f32*)(q + 0x4b8) = 0.2f;
    *(f32*)(q + 0x4bc) = 1.0f;
    *(f32*)(q + 0x4c0) = 100.0f;
    *(f32*)(q + 0x4c4) = 180.0f;
    *(f32*)(q + 0x4c8) = 1.0f;
    *(f32*)(q + 0x4cc) = 0.1f;
    *(f32*)(q + 0x4d0) = 0.7f;
    *(u32*)(q + 0x4d4) = 50;
    *(f32*)(q + 0x4d8) = 0.8f;
    *(f32*)(q + 0x4dc) = 0.7f;
    *(f32*)(q + 0x4e0) = 0.15f;

    pObj->field_0x534 = 0.0f;
}

/**
 * @brief Maps an angle to a value between the two ranges of this object
 *
 * @param pObj Unknown object
 * @param angle Angle in radians
 * @return Mapped value
 */
extern "C" f32 fn_80321F0C(Unk80320EFC* pObj, f32 angle) {
    f32 deg = 180.0f * angle / 3.14159f;

    f32 t;

    if (deg < 0.0f) {
        t = (deg - pObj->field_0x4B4) / (pObj->field_0x4B8 - pObj->field_0x4B4);

        if (t < 0.0f) {
            t = 0.0f;
        }

        if (t > 1.0f) {
            t = 1.0f;
        }

        return pObj->field_0x4BC + t * (pObj->field_0x4C0 - pObj->field_0x4BC);
    }

    t = (deg - pObj->field_0x4C4) / (pObj->field_0x4C8 - pObj->field_0x4C4);

    if (t < 0.0f) {
        t = 0.0f;
    }

    if (t > 1.0f) {
        t = 1.0f;
    }

    return pObj->field_0x4CC + t * (pObj->field_0x4D0 - pObj->field_0x4CC);
}

/**
 * @brief Checks the state of the object handled by this unit
 *
 * @param pObj Unknown object
 * @return Whether the state is the expected one
 */
extern "C" u32 fn_80322114(Unk80320EFC* pObj) {
    return pObj->mpUnk518->mUnk78 == 2;
}

/**
 * @brief Stores the objects this unit works from and resets the state
 *
 * @param pObj Unknown object
 * @param pPad Pad whose latch the reset clears
 * @param pState State object the reset clears
 * @param c Third object
 * @param d Fourth object
 * @param e Flag written to the block's 0x4FE
 * @param value Value written to the block's 0x4F0 and 0x500
 */
extern "C" void fn_803231A4(Unk80320EFC* pObj, BowPad* pPad,
                            Unk80320EFCState* pState, u32 c, u32 d, u8 e,
                            f32 value) {
    pObj->mpPad = pPad;
    pObj->mpUnk518 = pState;

    pObj->mpLane = (Bowling::LaneContext*)c;
    pObj->mpNpcLaneData = (Bowling::NpcLaneDataHolder*)d;

    memset(&pObj->mBlock, 0, sizeof(pObj->mBlock));

    pObj->mBlock.mUnk4FE = e;

    fn_8031EB18(pObj->mpUnk518);

    pObj->mBlock.mUnk500 = value;
    pObj->mBlock.mUnk4F0 = value;
    pObj->mBlock.mUnk510 = 1000;

    fn_80347A2C(pObj->mpPad);
}

/**
 * @brief Tests the specified objects against each other
 *
 * @param unused Unused
 * @param pBox Unknown object
 * @param pBounds Unknown object
 * @return Whether the two objects are apart
 */
extern "C" u32 fn_80323734(u32 unused, const UnkBBox* pBox,
                           const UnkBBoxBounds* pBounds) {
    (void)unused;

    if (pBox->field_0x08 < pBounds->field_0x10) {
        return 0;
    }

    if (pBox->field_0x00 > pBounds->field_0x4C && pBox->field_0x00 < pBounds->field_0x50 &&
        pBox->field_0x08 > pBounds->field_0x54 && pBox->field_0x08 < pBounds->field_0x58) {
        return 0;
    }

    return 1;
}
