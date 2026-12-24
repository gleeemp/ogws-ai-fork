#include <Pack/RPSports/RPBowScene/RPBowSound.h>
#include <Pack/RPSports/RPBowScene/RPBowSceneObjects.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>
#include <Pack/RPUtility/RPUtlLytBase.h>

#include <math.h>
#include <string.h>

// Forward declarations

// Declarations of functions defined in other units
extern "C" void fn_8031EB18(Unk803CA2D0* pState);
extern "C" void fn_80347A2C(BowPad* pPad);

// Declarations of functions defined in this unit, used before their definition
extern "C" f32 fn_80321F0C(Unk803CA260* pObj, f32 angle);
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
        index = count - 1;
        return pTable[index + ofs];
    }

    s32 next = index + 1;
    f32 lo = pTable[index + ofs];
    f32 hi = pTable[next + ofs];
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
        index = count - 1;
        return pTable[index * stride + ofs];
    }

    s32 next = index + 1;
    f32 lo = pTable[index * stride + ofs];
    f32 hi = pTable[next * stride + ofs];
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
static inline f32 MapAngle(Unk803CA260* pObj, f32 angle) {
    if (angle > 1.570795f) {
        f32 temp = 1.570795f + angle;
        return pObj->mSettings.field_0x0C * (3.14159f - temp) + temp;
    }

    if (angle < -1.570795f) {
        return pObj->mSettings.field_0x08;
    }

    return -(1.570795f - angle) * pObj->mSettings.field_0x04 + 3.14159f;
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

// TODO(fork): 88.46% big: naming the trig results of the arm line and the five
// marks moved 78.30 to 81.99, the two table inlines clamping on a named `index`
// added 0.55 more, and 85.44 came from writing the guide loops' and the two
// flag-11/12 blocks' constants as the c570/c200/c350/c330 locals this function
// already declares: a folded literal (`350.0f - 330.0f` -> 20.0f) and a named
// local compile to different pool entries, which is what the 696 line difference
// was mostly made of. 88.01 came from the flag-10 block: retail
// normalises mAngle28 inline in two separate cos/sin statements (the wrap loops
// run twice) and draws the aim line from the RAW mAngle2C with no
// normalisation, where this body normalised both angles into locals first.
// What is left is one float register map over the whole
// body: 362 differing instructions at nearly the same count as retail's 1028
// and the same 0x520 frame, no differing call or immediate. The worst region is the
// 32-turn loop, where retail keeps the first sin result in f18 and this body
// keeps the mapped angle there instead. Refuted here, each measured on its own:
// x1 declared before x0 (486 differing), the first mark as a bare 0.0f literal
// for sin and cos (484), 0.03125f * (f32)i in the loop's angle (481), MapAngle
// called once for both the turn loop's cos and its sin (605), the locals in the
// axis, flag-10 and label-call blocks as well (82.99, worse than 83.92), and a
// hi-before-lo declaration order in the two table inlines (82.63). 88.46
// An earlier batch fixed a wrong constant: the flag-10 block's second aim line is
// 0xFFFF00FF in retail (lis 0xffff; addi 0xff), not 0xFFFFFF00.
extern "C" void fn_80320EFC(Unk803CA260* pObj) {
    if (pObj->mSettings.field_0x498 == 0) {
        return;
    }

    f32 x0 = 50.0f;
    f32 x1 = 180.0f;
    f32 y0 = 300.0f;
    f32 y1 = 430.0f;

    f32 f24 = 0.5f * (x0 + x1);
    f32 f23 = 0.5f * (y0 + y1);

    fn_801C3B94(0x60FFFFFF, 8, x0, f23, x1, f23);
    fn_801C3B94(0x60FFFFFF, 8, f24, y0, f24, y1);
    fn_801C3D40(0x60FFFFFF, 8, x0, y0, x1, y1);

    f32 sinArm = (f32)sin(pObj->mpUnk518->mAngle24);
    f32 cosArm = (f32)cos(pObj->mpUnk518->mAngle24);
    fn_801C3B94(-0x100, 0x18, f24, f23, 60.0f * cosArm + f24,
                60.0f * sinArm + f23);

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

    f32 mark0 = 0.0f;
    f32 sin0 = (f32)sin(mark0);
    f32 cos0 = (f32)cos(mark0);
    fn_801C38B8(lbl_803929E0, -1, 80.0f * cos0 + f24,
                80.0f * sin0 + f23, 1.0f, 1);
    f32 mark1 = 1.570795f;
    f32 sin1 = (f32)sin(mark1);
    f32 cos1 = (f32)cos(mark1);
    fn_801C38B8(lbl_803929E0 + 2, -1, 80.0f * cos1 + f24,
                80.0f * sin1 + f23 - 5.0f, 1.0f, 1);
    f32 mark2 = -1.570795f;
    f32 sin2 = (f32)sin(mark2);
    f32 cos2 = (f32)cos(mark2);
    fn_801C38B8(lbl_803929E0 + 5, -1, 80.0f * cos2 + f24,
                80.0f * sin2 + f23, 1.0f, 1);
    f32 mark3 = -2.967057f;
    f32 sin3 = (f32)sin(mark3);
    f32 cos3 = (f32)cos(mark3);
    fn_801C38B8(lbl_803929E0 + 9, -1, 80.0f * cos3 + f24,
                80.0f * sin3 + f23 - 3.0f, 1.0f, 1);
    f32 mark4 = 3.14159f;
    f32 sin4 = (f32)sin(mark4);
    f32 cos4 = (f32)cos(mark4);
    fn_801C38B8(lbl_803929E0 + 0xE, -1, 80.0f * cos4 + f24,
                80.0f * sin4 + f23, 1.0f, 1);

    for (s32 i = 0; i < 64; i++) {
        f32 angle = 2.0f * (3.14159f * ((f32)i * 0.015625f)) - 3.14159f;
        f32 cx = 50.0f * (f32)cos(angle) + f24;
        f32 cy = 50.0f * (f32)sin(angle) + f23;
        s32 value = (s32)(255.0f * ((f32 (*)(Unk803CA260*, f32))fn_80321F0C)(pObj, angle));
        u32 color = 0xFF000000 | (((u32)value & 0xFF) << 16) |
                    (((u32)value & 0xFF) << 8) | ((u32)value & 0xFF);

        fn_801C3CB0(color, cx - 3.0f, cy - 3.0f, 3.0f + cx, 3.0f + cy);
    }

    if (pObj->mpUnk518->mFlag10 != 0) {
        f32 armCos = (f32)cos(NormalizeAngle(pObj->mpUnk518->mAngle28));
        f32 armSin = (f32)sin(NormalizeAngle(pObj->mpUnk518->mAngle28));
        fn_801C3B94(0xFFA00000, 0x10, f24, f23,
                    80.0f * armCos + f24, 80.0f * armSin + f23);
        fn_801C3B94(0xFFFF00FF, 0x10, f24, f23,
                    80.0f * (f32)cos(pObj->mpUnk518->mAngle2C) + f24,
                    80.0f * (f32)sin(pObj->mpUnk518->mAngle2C) + f23);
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
            y = -(28.0f * value - c350);
            x = 12.0f * pos + c570;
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
                                        lbl_804C5DC8, 16, 0x5F4);
        fn_801C39CC(12.0f * pos + c570, -(28.0f * (10.0f * value) - c350));
    }
    fn_801C39E4();

    char text[0x100];

    if (pObj->mpUnk518->mFlag11 != 0) {
        f32 x = 12.0f * (10.0f * pObj->mpUnk518->mField5C) + c570;
        fn_801C3B94(0xFFFF00FF, 8, x, 30.0f + c350, x, c350 - c330);

        sprintf(text, lbl_803929E0 + 0x1A, 10.0f * pObj->mpUnk518->mField5C);
        fn_801C38B8(text, 0xFFFF00FF,
                    12.0f * (10.0f * pObj->mpUnk518->mField5C) + c570,
                    36.0f + c350, 1.0f, 1);

        RPUtlLytBase::beginDrawLine(0xFFFFFF00, 0x10, 8);
        for (s32 i = 0; i < 16; i++) {
            f32 pos = 16.0f * ((f32)i * 0.0625f);
            f32 value = fn_80321FB0(pObj->mpUnk518->mField58, pos);
            fn_801C39CC(12.0f * pos + c570, -(28.0f * value - c350));
        }
        fn_801C39E4();

        f32 value =
            fn_80321FB0(pObj->mpUnk518->mField58, 10.0f * pObj->mpUnk518->mField5C);
        f32 y = -(28.0f * value - c350);
        fn_801C3B94(0xFFFF00FF, 8, c570 - 20.0f, y, c570 + c200, y);

        sprintf(text, lbl_803929E0 + 0x1A, value);
        fn_801C38B8(text, 0xFFFF00FF, c570 - 42.0f,
                    -(28.0f * value - c350), 1.0f, 1);

        sprintf(text, lbl_803929E0 + 0x20, pObj->mpUnk518->mField58);
        fn_801C38B8(text, 0xFFFF00FF, 0.8f * c200 + c570, c350 - 30.0f,
                    1.0f, 1);
    }

    if (pObj->mpUnk518->mFlag12 != 0 && pObj->mpUnk518->mState14 == 2) {
        f32 value = InterpolateTablePair(10.0f * pObj->mpUnk518->mField5C,
                                        lbl_804BF9A8->pTable, lbl_804C5DC8, 16,
                                        0x5F4);
        sprintf(text, lbl_803929E0 + 0x2D, value);
        fn_801C38B8(text, 0xFF40FF40, c200 * 0.5f + c570,
                    -(c330 * 0.5f - c350) - 80.0f, 1.0f, 1);

        value = InterpolateTablePair(10.0f * pObj->mpUnk518->mField5C,
                                    lbl_804BF9A8->pTable, lbl_804C5DC8, 16,
                                    0x5F4);
        f32 y = -(28.0f * (10.0f * value) - 350.0f);
        fn_801C3B94(0xFF40FF40, 8, c570 - 20.0f, y, c570 + c200, y);
    }

    fn_801C3CB0(0xA0000000, 0.0f, -30.0f, 330.0f, 245.0f);
    fn_801C3B94(0xFFFFFFFF, 0x10, 80.0f, 200.0f, 80.0f + 200.0f, 200.0f);
    fn_801C3B94(0xFFFFFFFF, 0x10, 80.0f, 200.0f, 80.0f, 200.0f - 180.0f);

    RPUtlLytBase::beginDrawLine(0xFFFFFF00, 0x20, 8);
    for (s32 i = 0; i < 32; i++) {
        f32 pos = 16.0f * ((f32)i * 0.03125f);
        f32 value = InterpolateTable(pos, lbl_804BF9A8->pTable,
                                     lbl_804C5DCC, 0x6ED);
        fn_801C39CC(12.0f * pos + 80.0f, -(17.0f * value - c200));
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
        if (pObj->mpUnk518->mField60 < (s32)pObj->mSettings.field_0x4AC) {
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
    f32* pHiBase;
    f32* pVal;
    f32* pLoBase;
    f32 values[32];
    s32 n;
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

    n = lbl_804C5DC8;

    if (n > 0) {
        pLoBase = lbl_804BF9A8->pTable;
        pHiBase = lbl_804BF9A8->pTable;
        pVal = values;

        for (s32 i = 0; i < n; i++) {
            s32 i0 = idx;
            s32 i1 = idx + 1;
            if (i0 >= 6) {
                i0 = 6;
            }
            if (i1 >= 6) {
                i1 = 6;
            }

            f32 lo = pLoBase[i0 + 0x5ED];
            f32 hi = pHiBase[i1 + 0x5ED];

            if (lo < 0.0f) {
                lo = 0.0f;
            }

            if (hi < 0.0f) {
                hi = 0.0f;
            }

            *pVal++ = frac * (hi - lo) + lo;
            pLoBase += 16;
            pHiBase += 16;
        }
    }

    s32 j = (s32)b;
    f32 frac2 = b - (f32)j;

    if (j < 0) {
        j = 0;
    }

    s32 last = n - 1;

    if (j >= last) {
        return values[last];
    }

    s32 next = j + 1;
    return frac2 * (values[next] - values[j]) + values[j];
}

extern "C" s32 fn_80324584(Bowling::LaneContext* pLane, nw4r::math::VEC3* pPos,
                           nw4r::math::VEC3* pDirection, f32 offset);
extern "C" void fn_80324B18(Bowling::LaneContext* pLane, nw4r::math::VEC3* pSrc);
extern "C" void fn_80324B50(Bowling::LaneContext* pLane, nw4r::math::VEC3* pA,
                            nw4r::math::VEC3* pB);

namespace Bowling {
void fn_80324DD0(LaneContext* pLane, nw4r::math::VEC3* pDirection, u8 arg2);
} // namespace Bowling

/**
 * @brief Starts a throw along the given direction
 *
 * @param pLane Lane context
 * @param dir Throw direction
 * @param flag Stored in the throw context
 */
// fabricated: the two call sites hand the callee a copy of the vector, which is
// what a by-value parameter of an inline that takes the vector's address gives.
static inline void StartThrow(Bowling::LaneContext* pLane, nw4r::math::VEC3 dir,
                              u8 flag) {
    Bowling::fn_80324DD0(pLane, &dir, flag);
}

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
 * TODO(fork): 95.08% layout/types: the position update copies
 * throwContext.field_0x40 into a stack temporary of its own (`base`), as retail
 * does twice, the throw block's angle is this file's MapAngle inline, the last
 * block hands the sum of its two vectors straight to the call so it gets the
 * temporary retail reserves for it, and the three npc-data stores read their
 * members into locals first the way retail loads them. 94.39 came from declaring
 * the npc-data pointer after the three members read off the state object, and
 * 94.47 from naming the `interp * mapped` product before the vec multiply,
 * which is the temporary retail keeps. 95.08 came from computing the
 * offset ternary inline in the fn_80324584 call instead of as a statement,
 * which makes this head materialise &pos/&dir early the way retail does. What
 * is left is the stack-slot map and
 * the register colouring of the vector temporaries: 195 instructions against
 * retail's 655, the whole upper block of stack objects 8 bytes low, the first
 * block's two vectors and the flag-10 block's 12 bytes low, the loop's vector
 * temporary 0x30 the other way, and the throw block's temps in the opposite
 * order. Measured and no better: the npc-data pointer read off the object at
 * each store, the three stores in another order, the throw block's mapped angle
 * declared before the branch, the loop writing straight into vecs[i], the lane
 * pointer before the two vectors, `int` for the count, pos before dir, sin
 * before cos, the offset ternary before the lane pointer, `dir *= -1.0f`, the
 * sum into a named vector, the throw block stepped through named vectors, and
 * the limit of the slowdown product in its own local. Every call, referent and
 * instruction kind agrees.
 */
extern "C" void fn_8032212C(Unk803CA260* pObj) {
    if (pObj->mBlock.mUnk4F8 == 0) {
        f32 cosVal = -(f32)cos(pObj->mBlock.mField4EC);
        f32 sinVal = (f32)sin(pObj->mBlock.mField4EC);

        nw4r::math::VEC3 dir(sinVal, 0.0f, cosVal);
        nw4r::math::VEC3 pos(pObj->mBlock.mUnk4F0, 0.0f, pObj->mBlock.mField4E8);

        Bowling::LaneContext* pLane = pObj->mpLane;
        pObj->mBlock.mUnk508 = fn_80324584(pLane, &pos, &dir,
            pObj->mBlock.mUnk4FE != 0 ? -pObj->mSettings.field_0x4E4 : pObj->mSettings.field_0x4E4);
    }

    fn_8034771C(pObj->mpPad, 0.0f, pObj->mSettings.field_0x464);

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
        pObj->mBlock.mUnk510 > pObj->mSettings.field_0x4D8) {
        flag = 1;
    }

    fn_8031C3F8(pObj->mpUnk518, vecs, count, flag, pObj->mBlock.mUnk4FE,
                pObj->mSettings.field_0x468);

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

        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            (unsigned int)9, fn_80347B0C(pObj->mpPad));
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            (unsigned int)10, fn_80347B0C(pObj->mpPad));
    }

    Unk803CA2D0* pState = pObj->mpUnk518;
    s32 state = pState->mState1C;
    u8 flag10 = pState->mFlag10;
    f32 value4C = pState->mField4C;
    Bowling::NpcLaneDataHolder* pNpcData = pObj->mpNpcLaneData;

    pNpcData->subData.field_0x8 = value4C;
    pNpcData->subData.flag_0xC = state <= 2;
    pNpcData->subData.flag_0xD = flag10;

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
            if (pObj->mpUnk518->mField58 > pObj->mSettings.field_0x478) {
                f32 angle;

                if (pObj->mBlock.mUnk515 != 0) {
                    angle = NormalizeAngle(pObj->mpUnk518->mAngle28);
                } else {
                    angle = 3.0543237f;
                }

                f32 f31 = MapAngle(pObj, angle);

                f32 cosA = (f32)cos(f31);
                f32 sinA = (f32)sin(f31);

                nw4r::math::VEC3 dir(0.0f, sinA, cosA);
                if (pObj->mpUnk518->mFlag18 != 0) {
                    pObj->mBlock.mUnk4FA = 1;
                    dir = -dir;
                }

                f32 scale = InterpolateTable(pObj->mpUnk518->mField58,
                                             lbl_804BF9A8->pTable,
                                             lbl_804C5DCC, 0x6ED);
                dir *= scale;

                nw4r::math::VEC3 pos(dir.x, dir.y * pObj->mSettings.field_0x4D4, dir.z);

                nw4r::math::MTX34 rotMtx;
                MTX34RotXYZFIdx(&rotMtx, 0.0f,
                                40.743664f * -pObj->mBlock.mField4EC, 0.0f);
                VEC3TransformNormal(&pos, &rotMtx, &pos);

                StartThrow(pObj->mpLane, pos, pObj->mBlock.mUnk4FA);
            } else {
                nw4r::math::VEC3 dir(0.0f, -0.0001f, 0.0f);
                pObj->mBlock.mUnk4FA = 1;
                StartThrow(pObj->mpLane, dir, pObj->mBlock.mUnk4FA);
            }

            // TODO(fork): pObj->mpBallSndObject's sound sub-object (member at
            // 0x78) gets the calls at its vtable slots 0x60 (3, 0) and (4, 0).
            pObj->mpBallSndObject->startSound(3u, 0);
            pObj->mpBallSndObject->startSound(4u, 0);
            pObj->mBlock.mUnk4F9 = 1;
        }
    }

    if (pObj->mBlock.mUnk4FB == 0) {
        if (pObj->mpUnk518->mFlag11 != 0) {
            f32 value58 = pObj->mpUnk518->mField58;
            f32 value5C = 10.0f * pObj->mpUnk518->mField5C;

            f32 angle = NormalizeAngle(pObj->mpUnk518->mAngle28);

            f32 mapped =
                ((f32 (*)(Unk803CA260*, f32))fn_80321F0C)(pObj, angle);
            f32 interp = ((f32 (*)(f32, f32))fn_80321FB0)(value58, value5C);

            f32 scale = interp * mapped;
            nw4r::math::VEC3 vec = pObj->mSettings.field_0x48C * scale;
            nw4r::math::VEC3 normal = pObj->mSettings.field_0x480;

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
            VEC3TransformNormal(&vec, &rotMtx, &vec);
            VEC3TransformNormal(&normal, &rotMtx, &normal);

            fn_80324B50(pObj->mpLane, &normal, &vec);
            pObj->mBlock.mUnk4FB = 1;
        }
    }

    if (pObj->mpUnk518->mFlag12 != 0 && pObj->mBlock.mUnk4FD == 0) {
        if (pObj->mpUnk518->mState14 == 2) {
            nw4r::math::VEC3 pos = pObj->mpLane->throwContext.field_0x40;
            f32 mag = PSVECMag((const Vec*)&pos);

            if (mag / pObj->mpUnk518->mField58 > pObj->mSettings.field_0x47C) {
                PSVECNormalize((const Vec*)&pos, (Vec*)&pos);

                f32 magDiff = pObj->mpUnk518->mField58 *
                                  pObj->mSettings.field_0x47C -
                              mag;
                f32 scale = pObj->mSettings.field_0x4DC * magDiff + mag;
                pos *= scale;

                f32 tableScale = InterpolateTablePair(
                    10.0f * pObj->mpUnk518->mField5C,
                    lbl_804BF9A8->pTable, lbl_804C5DC8, 16, 0x5F4);

                nw4r::math::VEC3 base = pObj->mpLane->throwContext.field_0x40;
                pos = (pos - base) * tableScale + base;

                fn_80324B18(pObj->mpLane, &pos);
            }
        }

        pObj->mBlock.mUnk4FD = 1;
    }

    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 offset(0.0f, 4.0f, 0.0f);
    fn_8031FCB4(&pos, pObj->mpNpcLaneData);

    // TODO(fork): pObj->mpBallSndObject's sound sub-object (member at 0x78)
    // takes the position at its vtable slot 0x48.
    pObj->mpBallSndObject->set3DPosition(pos + offset);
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
 * TODO(fork): matched at 100%, but the untouched lines still read the 0x4xx
 * settings block by offset (no named type yet), so the function stays
 * MATCH-PENDING for the layout cleanup pass. Fixed in this pass: cosVal negates
 * the truncated float (retail: frsp then fneg, not fneg then frsp), the sideways
 * offset is `base + nq * twenty` with named locals (retail keeps the fneg and
 * the fmadds separate instead of contracting to fnmsubs), the constant temps
 * are created in retail's order (twenty before limit, limit after x - a
 * constant load temp takes the FPR of its creation order), and mUnk50C is a
 * bool (retail materialises the flip as cntlzw/srwi, not a masked rotate).
 */
extern "C" void fn_80322B68(Unk803CA260* pObj, s32 arg, f32 f1, f32 f2) {
    u8* p = (u8*)pObj;
    f32 f30 = f1;
    f32 f31 = f2;

    pObj->mpSoundActor->mRemoteFlag = fn_80347B0C(pObj->mpPad);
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

    if (fn_80347A38(pObj->mpPad)) {
        pObj->mBlock.mUnk4F4 = 1 - pObj->mBlock.mUnk4F4;

        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            (unsigned int)0xB, fn_80347B0C(pObj->mpPad));
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            (unsigned int)0xC, fn_80347B0C(pObj->mpPad));
    }

    bool b29 = true;
    bool b30 = true;

    if (arg != 0) {
        f32 cosVal = -(f32)cos(pObj->mBlock.mField4EC);
        f32 sinVal = sin(*(f32*)(p + 0x4ec));

        nw4r::math::VEC3 dir(sinVal, 0.0f, cosVal);
        f32 twenty = 20.0f;
        f32 nq = -(dir.x / dir.z);
        f32 x = pObj->mBlock.mUnk4F0 + nq * twenty;
        f32 limit = f30 - pObj->mSettings.field_0x4E0;

        if (x < -limit) {
            b29 = false;
        }

        if (x > limit) {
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

    if (*(f32*)(p + 0x4f0) < -f30 + pObj->mBlock.mUnk500) {
        *(f32*)(p + 0x4f0) = -f30 + pObj->mBlock.mUnk500;
        b27 = true;
    }

    if (*(f32*)(p + 0x4f0) > f30 + pObj->mBlock.mUnk500) {
        *(f32*)(p + 0x4f0) = f30 + pObj->mBlock.mUnk500;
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
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                (unsigned int)0x29, fn_80347B0C(pObj->mpPad));
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                (unsigned int)0x2A, fn_80347B0C(pObj->mpPad));
        }

        pObj->mBlock.mUnk514 = 1;
    } else if (b28) {
        if (pObj->mBlock.mUnk4F4 == 0) {
            pObj->mpSoundActor->holdSound((u32)5, fn_80347B0C(pObj->mpPad));
            pObj->mpSoundActor->holdSound((u32)6, fn_80347B0C(pObj->mpPad));
        } else {
            pObj->mpSoundActor->holdSound((u32)7, fn_80347B0C(pObj->mpPad));
            pObj->mpSoundActor->holdSound((u32)8, fn_80347B0C(pObj->mpPad));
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
    }

    if (pObj->mBlock.mUnk50C == 0 && fn_80347850(pObj->mpPad)) {
        b27b = true;
    }

    if (b27b) {
        bool s50c = pObj->mBlock.mUnk50C;
        pObj->mBlock.mUnk510 = 0;
        pObj->mBlock.mUnk50C = (s50c == 0);

        if (pObj->mBlock.mUnk50C) {
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                (unsigned int)0xD, fn_80347B0C(pObj->mpPad));
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                (unsigned int)0xE, fn_80347B0C(pObj->mpPad));
        } else {
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                (unsigned int)0xF, fn_80347B0C(pObj->mpPad));
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                (unsigned int)0x10, fn_80347B0C(pObj->mpPad));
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
 */
extern "C" void fn_80323228(Unk803CA260* pObj) {
    Unk80323228Settings* pSettings = &pObj->mSettings;

    memset(pSettings, 0, sizeof(*pSettings));

    pObj->mpSoundActor = new RPBowSoundActor();
    pObj->mpBallSndObject = new RPBowBallSndObject();

    pSettings->field_0x08 = 2.28f;
    pSettings->field_0x04 = 0.14f;
    pSettings->field_0x0C = 0.57f;
    pSettings->field_0x450 = 2.0f;
    pSettings->field_0x454 = 0.1f;
    pSettings->field_0x458 = 0.0015f;
    pSettings->field_0x45C = 0.05f;
    pSettings->field_0x460 = 0.0006f;
    pSettings->field_0x464 = 0.1f;
    pSettings->field_0x468 = 3.4f;
    pSettings->field_0x46C = 6.0f;
    pSettings->field_0x470 = 0.14f;
    pSettings->field_0x474 = 0.3f;
    pSettings->field_0x478 = 1.2f;
    pSettings->field_0x498 = 0;
    pSettings->field_0x47C = 0.01f;
    pSettings->field_0x48C = nw4r::math::VEC3(-0.22f, 0.0f, -0.22f);
    pSettings->field_0x480 = nw4r::math::VEC3(-1.0f, 1.0f, 0.0f);
    pSettings->field_0x49C = 0.22f;
    pSettings->field_0x4A0 = 1.8f;
    pSettings->field_0x4A4 = 1.8f;
    pSettings->field_0x4A8 = 0.22f;
    pSettings->field_0x4AC = 15;
    pSettings->field_0x4B0 = 85.0f;
    pSettings->field_0x464 = 1.0f;
    pSettings->field_0x468 = 3.4f;
    pSettings->field_0x4B4 = -90.0f;
    pSettings->field_0x4B8 = -20.0f;
    pSettings->field_0x4BC = 0.2f;
    pSettings->field_0x4C0 = 1.0f;
    pSettings->field_0x4C4 = 100.0f;
    pSettings->field_0x4C8 = 180.0f;
    pSettings->field_0x4CC = 1.0f;
    pSettings->field_0x4D0 = 0.1f;
    pSettings->field_0x4D4 = 0.7f;
    pSettings->field_0x4D8 = 50;
    pSettings->field_0x4DC = 0.8f;
    pSettings->field_0x4E0 = 0.7f;
    pSettings->field_0x4E4 = 0.15f;

    pObj->field_0x534 = 0.0f;
}

/**
 * @brief Maps an angle to a value between the two ranges of this object
 *
 * @param pObj Unknown object
 * @param angle Angle in radians
 * @return Mapped value
 */
extern "C" f32 fn_80321F0C(Unk803CA260* pObj, f32 angle) {
    f32 deg = 180.0f * angle / 3.14159f;

    f32 t;

    if (deg < 0.0f) {
        t = (deg - pObj->mSettings.field_0x4B4) / (pObj->mSettings.field_0x4B8 - pObj->mSettings.field_0x4B4);

        if (t < 0.0f) {
            t = 0.0f;
        }

        if (t > 1.0f) {
            t = 1.0f;
        }

        return pObj->mSettings.field_0x4BC + t * (pObj->mSettings.field_0x4C0 - pObj->mSettings.field_0x4BC);
    }

    t = (deg - pObj->mSettings.field_0x4C4) / (pObj->mSettings.field_0x4C8 - pObj->mSettings.field_0x4C4);

    if (t < 0.0f) {
        t = 0.0f;
    }

    if (t > 1.0f) {
        t = 1.0f;
    }

    return pObj->mSettings.field_0x4CC + t * (pObj->mSettings.field_0x4D0 - pObj->mSettings.field_0x4CC);
}

/**
 * @brief Checks the state of the object handled by this unit
 *
 * @param pObj Unknown object
 * @return Whether the state is the expected one
 */
extern "C" u32 fn_80322114(Unk803CA260* pObj) {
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
extern "C" void fn_803231A4(Unk803CA260* pObj, BowPad* pPad,
                            Unk803CA2D0* pState, Bowling::LaneContext* pLane,
                            Bowling::NpcLaneDataHolder* pNpcLaneData, u8 e,
                            f32 value) {
    pObj->mpPad = pPad;
    pObj->mpUnk518 = pState;

    pObj->mpLane = pLane;
    pObj->mpNpcLaneData = pNpcLaneData;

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
