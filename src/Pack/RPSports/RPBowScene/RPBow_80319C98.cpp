#include <Pack/RPSports/RPBowScene/bowling.h>

/**
 * @brief Object pointed to by 0x178 of the object this unit operates on
 */
struct Unk80319C98Layout {
    // total size: 0x1C
    u8 pad_00[0x10];  // offset 0x0, size 0x10
    f32 field_0x10;   // offset 0x10, size 0x4
    f32 field_0x14;   // offset 0x14, size 0x4
    f32 field_0x18;   // offset 0x18, size 0x4
};

/**
 * @brief Block of the object that fn_8031C078 clears
 */
struct Unk80319C98State {
    // total size: 0xDC
    u8 pad_00[0x14];  // offset 0x0, size 0x14
    f32 field_0x14;   // offset 0x14, size 0x4
    u8 pad_18[0x10];  // offset 0x18, size 0x10
    f32 field_0x28;   // offset 0x28, size 0x4
    u8 pad_2C[0xC];   // offset 0x2C, size 0xC
    f32 field_0x38;   // offset 0x38, size 0x4
    u8 pad_3C[0x5C];  // offset 0x3C, size 0x5C
    f32 field_0x98;   // offset 0x98, size 0x4
    u8 pad_9C[0x24];  // offset 0x9C, size 0x24
    f32 field_0xC0;   // offset 0xC0, size 0x4
    u8 pad_C4[0x10];  // offset 0xC4, size 0x10
    f32 field_0xD4;   // offset 0xD4, size 0x4
    u8 pad_D8[0x4];   // offset 0xD8, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk80319C98 {
    // total size: 0x338
    u8 pad_00[0xC0];               // offset 0x0, size 0xC0
    nw4r::math::VEC3 field_0xC0;    // offset 0xC0, size 0xC
    nw4r::math::VEC3 field_0xCC;    // offset 0xCC, size 0xC
    u8 pad_D8[0x1C];               // offset 0xD8, size 0x1C
    nw4r::math::VEC3 field_0xF4;    // offset 0xF4, size 0xC
    u8 pad_100[0x78];              // offset 0x100, size 0x78
    Unk80319C98Layout* pLayout;    // offset 0x178, size 0x4
    Unk80319C98State state;        // offset 0x17C, size 0xDC
    f32 field_0x258;              // offset 0x258, size 0x4
    f32 field_0x25C;              // offset 0x25C, size 0x4
    f32 field_0x260;              // offset 0x260, size 0x4
    f32 field_0x264;              // offset 0x264, size 0x4
    f32 field_0x268;              // offset 0x268, size 0x4
    f32 field_0x26C;              // offset 0x26C, size 0x4
    f32 field_0x270;              // offset 0x270, size 0x4
    f32 field_0x274;              // offset 0x274, size 0x4
    f32 field_0x278;              // offset 0x278, size 0x4
    f32 field_0x27C;              // offset 0x27C, size 0x4
    f32 field_0x280;              // offset 0x280, size 0x4
    f32 field_0x284;              // offset 0x284, size 0x4
    f32 field_0x288;              // offset 0x288, size 0x4
    f32 field_0x28C;              // offset 0x28C, size 0x4
    f32 field_0x290;              // offset 0x290, size 0x4
    f32 field_0x294;              // offset 0x294, size 0x4
    f32 field_0x298;              // offset 0x298, size 0x4
    f32 field_0x29C;              // offset 0x29C, size 0x4
    f32 field_0x2A0;              // offset 0x2A0, size 0x4
    f32 field_0x2A4;              // offset 0x2A4, size 0x4
    f32 field_0x2A8;              // offset 0x2A8, size 0x4
    f32 field_0x2AC;              // offset 0x2AC, size 0x4
    f32 field_0x2B0;              // offset 0x2B0, size 0x4
    f32 field_0x2B4;              // offset 0x2B4, size 0x4
    f32 field_0x2B8;              // offset 0x2B8, size 0x4
    f32 field_0x2BC;              // offset 0x2BC, size 0x4
    f32 field_0x2C0;              // offset 0x2C0, size 0x4
    f32 field_0x2C4;              // offset 0x2C4, size 0x4
    f32 field_0x2C8;              // offset 0x2C8, size 0x4
    f32 field_0x2CC;              // offset 0x2CC, size 0x4
    f32 field_0x2D0;              // offset 0x2D0, size 0x4
    f32 field_0x2D4;              // offset 0x2D4, size 0x4
    f32 field_0x2D8;              // offset 0x2D8, size 0x4
    f32 field_0x2DC;              // offset 0x2DC, size 0x4
    f32 field_0x2E0;              // offset 0x2E0, size 0x4
    f32 field_0x2E4;              // offset 0x2E4, size 0x4
    f32 field_0x2E8;              // offset 0x2E8, size 0x4
    f32 field_0x2EC;              // offset 0x2EC, size 0x4
    f32 field_0x2F0;              // offset 0x2F0, size 0x4
    f32 field_0x2F4;              // offset 0x2F4, size 0x4
    f32 field_0x2F8;              // offset 0x2F8, size 0x4
    f32 field_0x2FC;              // offset 0x2FC, size 0x4
    f32 field_0x300;              // offset 0x300, size 0x4
    f32 field_0x304;              // offset 0x304, size 0x4
    f32 field_0x308;              // offset 0x308, size 0x4
    f32 field_0x30C;              // offset 0x30C, size 0x4
    f32 field_0x310;              // offset 0x310, size 0x4
    f32 field_0x314;              // offset 0x314, size 0x4
    f32 field_0x318;              // offset 0x318, size 0x4
    f32 field_0x31C;              // offset 0x31C, size 0x4
    f32 field_0x320;              // offset 0x320, size 0x4
    f32 field_0x324;              // offset 0x324, size 0x4
    s32 field_0x328;               // offset 0x328, size 0x4
    s32 field_0x32C;               // offset 0x32C, size 0x4
    void* pUnk80348158;            // offset 0x330, size 0x4
    u8 field_0x334;                // offset 0x334, size 0x1
    u8 pad_335[0x3];               // offset 0x335, size 0x3
};

// Declarations of functions defined in other units
extern "C" void fn_80348810(void* pUnk);
extern "C" void SinCosFIdx__Q24nw4r4mathFPfPff(f32* pSin, f32* pCos, f32 fidx);
extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);

// Declarations of data defined in other units
extern "C" char lbl_803980A8[];
extern "C" char lbl_8039808C[];
extern "C" s32 lbl_804C5BDC;

/**
 * @brief Table holder pointed to by lbl_804BF9A8
 */
struct Unk804BF9A8 {
    u8 pad_00[0x4];  // offset 0x0, size 0x4
    f32* pTable;     // offset 0x4, size 0x4
};

extern "C" Unk804BF9A8* lbl_804BF9A8;

/**
 * @brief Initialization parameters of the object operated on by this unit
 */
struct Unk80319C98Init {
    // total size: 0x1A8
    u8 pad_00[0xC0];              // offset 0x0, size 0xC0
    nw4r::math::VEC3 field_0xC0;  // offset 0xC0, size 0xC
    nw4r::math::VEC3 field_0xCC;  // offset 0xCC, size 0xC
    u8 pad_D8[0x1C];              // offset 0xD8, size 0x1C
    nw4r::math::VEC3 field_0xF4;  // offset 0xF4, size 0xC
    u8 pad_100[0x78];             // offset 0x100, size 0x78
    Unk80319C98Layout* pLayout;   // offset 0x178, size 0x4
    u8 pad_17C[0x28];             // offset 0x17C, size 0x28
    f32 field_0x1A4;              // offset 0x1A4, size 0x4
};

/**
 * @brief Sets the initial vectors and the field of view of the object
 *
 * @param pObj Object operated on
 * @param mode Which pair of vectors is used
 */
extern "C" void fn_80319C98(Unk80319C98Init* pObj, s32 mode) {
    nw4r::math::VEC3 v[2];

    if (mode == 0) {
        v[0] = nw4r::math::VEC3(-2.2778399f, 4.42f, -183.574f);
        v[1] = nw4r::math::VEC3(-6.03312f, 7.19999f, -179.143f);
    }

    if (mode == 1) {
        v[0] = nw4r::math::VEC3(0.0f, 4.42f, -191.9f);
        v[1] = nw4r::math::VEC3(0.0f, 8.08f, -197.2f);
    }

    if (mode == 2) {
        v[0] = nw4r::math::VEC3(0.0f, 1.47f, -178.1f);
        v[1] = nw4r::math::VEC3(0.0f, 1.69f, -174.7f);
    }

    nw4r::math::VEC3 offset1(pObj->field_0x1A4, 0.0f, 0.0f);
    pObj->field_0xCC = v[1] + offset1;

    nw4r::math::VEC3 offset2(pObj->field_0x1A4, 0.0f, 0.0f);
    pObj->field_0xC0 = v[0] + offset2;

    {
        nw4r::math::VEC3 up(0.0f, 1.0f, 0.0f);
        pObj->field_0xF4 = up;
    }

    Unk80319C98Layout* pLayout = pObj->pLayout;

    if (pLayout->field_0x10 != 45.0f) {
        pLayout->field_0x10 = 45.0f;

        f32 sin;
        f32 cos;
        SinCosFIdx__Q24nw4r4mathFPfPff(&sin, &cos, 45.0f * 0.5f * 0.7111111f);

        pLayout->field_0x14 = sin / cos;
    }
}

/**
 * @brief Updates the vectors and the field of view of the object
 *
 * @param pObj Object operated on
 */
extern "C" void fn_80319E94(Unk80319C98* pObj) {
    if (pObj->field_0x32C == 0) {
        f32 height = pObj->state.field_0x14;
        pObj->state.field_0xD4 = 10.0f;
        pObj->state.field_0xC0 = height + 10.0f;
    }

    nw4r::math::VEC3 v0(0.0f, pObj->field_0x2F8, pObj->field_0x304);
    nw4r::math::VEC3 v1(0.0f, pObj->field_0x2EC, pObj->state.field_0x14);

    f32 t = -pObj->state.field_0x14 / 182.6f;

    if (t < 0.0f) {
        t = 0.0f;
    }

    if (t > 1.0f) {
        t = 1.0f;
    }

    f32 scaled = t * (f32)(lbl_804C5BDC - 3);
    s32 idx = (s32)scaled;
    f32 frac = scaled - (f32)idx;

    f32* pTable = lbl_804BF9A8->pTable;
    f32 lo = pTable[idx + 0x525];
    f32 hi = pTable[idx + 0x526];
    f32 value = frac * (hi - lo) + lo;

    nw4r::math::VEC3 offset1(pObj->state.field_0x28, 0.0f, 0.0f);
    pObj->field_0xC0 = v0 + offset1;

    f32 angle =
        value * (pObj->field_0x300 - pObj->field_0x2D4) + pObj->field_0x2D4;

    nw4r::math::VEC3 offset2(pObj->state.field_0x28, 0.0f, 0.0f);
    pObj->field_0xCC = v1 + offset2;

    pObj->field_0xF4 = nw4r::math::VEC3(0.0f, pObj->field_0x2F8, 0.0f);

    Unk80319C98Layout* pLayout = pObj->pLayout;

    if (pLayout->field_0x10 != angle) {
        if (!(0.0f < angle && angle < 180.0f)) {
            system_halt(lbl_803980A8, 0x187, lbl_8039808C);
        }

        pLayout->field_0x10 = angle;

        f32 sin;
        f32 cos;
        SinCosFIdx__Q24nw4r4mathFPfPff(&sin, &cos, angle * 0.5f * 0.7111111f);

        pLayout->field_0x14 = sin / cos;
    }
}

extern "C" void fn_8031A0E0() {}

/**
 * @brief Unknown, blend factor used while the state is 3 or 4
 *
 * @param pObj Unknown object
 */
extern "C" f32 fn_8031B388(Unk80319C98* pObj) {
    if ((u32)(pObj->field_0x328 - 3) <= 1) {
        return pObj->state.field_0x98 *
               ((1.0f - pObj->field_0x294) * pObj->state.field_0x38 +
                pObj->field_0x294);
    }

    return 1.0f;
}

/**
 * @brief Unknown, blend factor used while the state is 3 or 4
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8031B3F4() {}

extern "C" f32 fn_8031B3C0(Unk80319C98* pObj) {
    if ((u32)(pObj->field_0x328 - 3) <= 1) {
        return pObj->state.field_0x98 *
               (-pObj->field_0x290 * pObj->state.field_0x38 +
                pObj->field_0x290);
    }

    return 1.0f;
}

/**
 * @brief Resets the state of the object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8031C078(Unk80319C98* pObj) {
    pObj->pLayout->field_0x18 = 1.0f;
    fn_80348810(pObj->pUnk80348158);
    memset(&pObj->state, 0, 0xDC);
    pObj->field_0x328 = -1;
    pObj->field_0x334 = 0;
}

extern "C" void fn_8031C0D4(Unk80319C98* pObj, Unk80319C98Layout* pLayout,
                            void* pUnk) {
    pObj->pLayout = pLayout;
    pObj->pUnk80348158 = pUnk;
    pObj->field_0x300 = 4.0f;
    pObj->field_0x308 = 0.96;
    pObj->field_0x320 = -0.6;
    pObj->field_0x324 = 0.4;
    pObj->field_0x258 = -1.0f;
    pObj->field_0x25C = 160.0f;
    pObj->field_0x260 = 0.01f;
    pObj->field_0x264 = 10.0f;
    pObj->field_0x268 = -150.0f;
    pObj->field_0x26C = -15.0f;
    pObj->field_0x270 = 0.035f;
    pObj->field_0x274 = 191.0f;
    pObj->field_0x278 = 2.0f;
    pObj->field_0x27C = 0.0f;
    pObj->field_0x280 = 20.0f;
    pObj->field_0x284 = 20.0f;
    pObj->field_0x288 = 35.0f;
    pObj->field_0x28C = 6.0f;
    pObj->field_0x290 = 0.3f;
    pObj->field_0x294 = 0.25f;
    pObj->field_0x298 = 0.02f;
    pObj->field_0x29C = 5.0f;
    pObj->field_0x2A0 = 5.0f;
    pObj->field_0x2A4 = 3.0f;
    pObj->field_0x2A8 = 0.98f;
    pObj->field_0x2AC = 6.0f;
    pObj->field_0x2B0 = 6.0f;
    pObj->field_0x2B4 = 6.0f;
    pObj->field_0x2B8 = 6.0f;
    pObj->field_0x2BC = 6.0f;
    pObj->field_0x2C0 = 6.0f;
    pObj->field_0x2C4 = 7.0f;
    pObj->field_0x2C8 = 8.0f;
    pObj->field_0x2CC = 9.0f;
    pObj->field_0x2D0 = 10.0f;
    pObj->field_0x2D4 = 20.0f;
    pObj->field_0x2E0 = 0.5f;
    pObj->field_0x2D8 = -170.0f;
    pObj->field_0x2E4 = 1.5f;
    pObj->field_0x2DC = -150.0f;
    pObj->field_0x2E8 = 0.95f;
    pObj->field_0x2EC = 2.0f;
    pObj->field_0x2F0 = 0.02f;
    pObj->field_0x2F4 = 0.04f;
    pObj->field_0x2F8 = 15.0f;
    pObj->field_0x2FC = 10.0f;
    pObj->field_0x304 = 40.0f;
    pObj->field_0x31C = 0.03f;
    pObj->field_0x30C = 0.8;
    pObj->field_0x310 = 3.0f;
    pObj->field_0x314 = 20;
    pObj->field_0x318 = 0.03f;
}
