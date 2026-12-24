#include <types.h>

#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPUtility/RPUtlRandom.h>

#include <egg/gfxe/eggDrawGX.h>
#include <nw4r/math.h>

/**
 * @brief One 0x10-byte slot of a group
 *
 * TODO(fork): placeholder names. The layout is the one fn_8020C530 indexes and
 * the parallel unit RPSports_8020DED4 uses for the same groups.
 */
struct Unk8020B904Slot {
    u32 unk00;                                // at 0x0
    u8 unk04;                                 // at 0x4
    char unk05[0x8 - 0x5];                    // at 0x5
    f32 unk08;                                // at 0x8
    f32 unk0C;                                // at 0xC
};

/**
 * @brief One 0x288-byte group: a header and forty slots
 */
struct Unk8020B904Group {
    u8 unk00;                                 // at 0x0
    char unk01[0x4 - 0x1];                    // at 0x1
    s32 unk04;                                // at 0x4
    Unk8020B904Slot slots[40];                // at 0x8
};

/**
 * @brief One entry of the object's node list (fields read by fn_8020D0EC and fn_8020D40C)
 */
struct Unk8020D40CEntry {
    char unk00[0x4];                         // at 0x0
    u8 field_04;                             // at 0x4
    char unk05[0x8 - 0x5];                    // at 0x5
    f32 x;                                   // at 0x8
    f32 y;                                   // at 0xC
};

/**
 * @brief Object operated on by this unit
 */
struct Unk8020B904 {
    u8 field_0x00;                            // at 0x0
    char unk01[0x4 - 0x1];                    // at 0x1
    u32 field_0x04;                           // at 0x4
    u32 field_0x08;                           // at 0x8
    u32 field_0x0C;                           // at 0xC
    nw4r::math::VEC3 field_0x10;              // at 0x10
    nw4r::math::VEC3 field_0x1C;              // at 0x1C
    nw4r::math::VEC3 field_0x28;              // at 0x28
    u8 field_0x34;                            // at 0x34
    char unk35[0x38 - 0x35];                  // at 0x35
    s32 field_0x38;                           // at 0x38
    s32 field_0x3C;                           // at 0x3C
    s32 field_0x40;                           // at 0x40
    nw4r::math::VEC3 field_0x44;              // at 0x44
    nw4r::math::VEC3 field_0x50;              // at 0x50
    nw4r::math::VEC3 field_0x5C;              // at 0x5C
    Unk8020B904Group mGroupsA[3];             // at 0x68
    Unk8020B904Group mGroupsB[3];             // at 0x800
    Unk8020B904Group mGroupsC[3];             // at 0xF98
    s32 field_0x1730;                         // at 0x1730
    Unk8020D40CEntry* field_0x1734[120];      // at 0x1734
    s32 field_0x1914;                         // at 0x1914
    char unk1918[0x1920 - 0x1918];            // at 0x1918
    nw4r::math::VEC3 field_0x1920;            // at 0x1920
    nw4r::math::VEC3 field_0x192C;            // at 0x192C
    nw4r::math::VEC3 field_0x1938;            // at 0x1938
    nw4r::math::VEC3 field_0x1944;            // at 0x1944
    char unk1950[0x1958 - 0x1950];            // at 0x1950
    f32 field_0x1958;                         // at 0x1958
    f32 field_0x195C;                         // at 0x195C
    char unk1960[0x196C - 0x1960];            // at 0x1960
    f32 field_0x196C;                         // at 0x196C
    const EGG::ResTIMG* field_0x1970;         // at 0x1970
    RPGrpScreen* field_0x1974;                // at 0x1974
    char unk1978[0x198C - 0x1978];            // at 0x1978
    s32 field_0x198C;                         // at 0x198C
    s32 field_0x1990;                         // at 0x1990
    s32 field_0x1994;                         // at 0x1994
    s32 field_0x1998;                         // at 0x1998
    s32 field_0x199C;                         // at 0x199C
    s32 field_0x19A0;                         // at 0x19A0
    void* field_0x19A4[3];                    // at 0x19A4
    void* field_0x19B0;                       // at 0x19B0
    void* field_0x19B4;                       // at 0x19B4
    char unk19B8[0x19E0 - 0x19B8];            // at 0x19B8
    u8 field_0x19E0;                          // at 0x19E0
    char unk19E1[0x19E8 - 0x19E1];            // at 0x19E1
    u8 flag19E8;                              // at 0x19E8
};

/**
 * @brief 52-byte copy passed to fn_8020BD58 (fabricated)
 */
struct Unk8020B904Copy {
    u8 field_00;                            // at 0x0
    s32 field_04;                           // at 0x4
    s32 field_08;                           // at 0x8
    s32 field_0C;                           // at 0xC
    nw4r::math::VEC3 field_10;              // at 0x10
    nw4r::math::VEC3 field_1C;              // at 0x1C
    nw4r::math::VEC3 field_28;              // at 0x28
};

// Declarations of data defined in this unit
extern "C" const f32 lbl_804BDDA0;
extern "C" u8 lbl_804C22B8;
extern "C" u8 lbl_804C22B9;
extern "C" u8 lbl_804C22BA;
extern "C" u8 lbl_804C22BB;
extern "C" u8 lbl_804C22C0;
extern "C" u8 lbl_804C22C1;
extern "C" u8 lbl_804C22C2;
extern "C" u8 lbl_804C22C3;
extern "C" u8 lbl_804C22C4;
extern "C" u8 lbl_804C22C5;
extern "C" u8 lbl_804C22C6;
extern "C" u8 lbl_804C22C7;
extern "C" u8 lbl_804C22B0;
extern "C" u8 lbl_804C22B1;
extern "C" u8 lbl_804C22B2;
extern "C" u8 lbl_804C22B3;
extern "C" u8 lbl_804C22B4;
extern "C" u8 lbl_804C22B5;
extern "C" u8 lbl_804C22B6;
extern "C" u8 lbl_804C22B7;
extern "C" u8 lbl_804C22BC;
extern "C" u8 lbl_804C22BD;
extern "C" u8 lbl_804C22BE;
extern "C" u8 lbl_804C22BF;

// Declarations of functions defined in other units
extern "C" u16 fn_80209320();
extern "C" u8 fn_8020943C(u16 arg);
extern "C" u32 fn_8021010C(int kind);
extern "C" void fn_801D0164(nw4r::math::VEC2 src, f32* pDst, f32 z);
extern "C" void fn_801D141C(void* pObj);
extern "C" void fn_801D1428(void* pObj, s32 value, nw4r::math::VEC2 pos);
extern "C" void fn_801D16C8(void* pObj);
extern "C" void fn_801D16D4(void* pObj, s32 arg1, s32 arg2);
extern "C" bool fn_801D1408(void* pObj);
extern "C" nw4r::math::VEC2 fn_801D14AC(void* pObj);
extern "C" s32 fn_801D174C(void* pObj);
extern "C" void fn_8020DED4(void* pObj);
extern "C" void fn_8020BD58(Unk8020B904* pObj, s32 arg1, s32 arg2,
                            const Unk8020B904Copy* pCopy);

// Declarations of functions defined in this unit
extern "C" void fn_8020BAAC(Unk8020B904* pObj, u32 arg1);
extern "C" void fn_8020CB74(Unk8020B904* pObj, Unk8020B904Copy* pCopy,
                            GXColor color, u32 arg3);
extern "C" void fn_8020C878(Unk8020B904* pObj, const f32* pPointA,
                            const f32* pPointB, GXColor color, f32 arg4,
                            f32 arg5, f32 arg6);
extern "C" void fn_8020C038(Unk8020B904* pObj);
extern "C" void fn_8020D40C(Unk8020B904* pObj, u32 arg1);

/**
 * @brief 2D point passed to fn_8020C878 (fabricated)
 */
struct Point2_8020B904 {
    f32 x;
    f32 y;
};

/**
 * @brief Picks the value the object aims at for the current round
 *
 * @param pObj Object to read
 * @return Target value, between 20 and 80
 */
extern "C" u32 fn_8020B904(Unk8020B904* pObj) {
    u32 rnd = (u32)(10.0f * RPUtlRandom::getF32());

    s32 value = (u8)fn_8020943C(
        (u16)(pObj->field_0x0C + (pObj->field_0x04 + pObj->field_0x08)));
    pObj->field_0x1990 = value;

    s32 base = value + (s32)rnd;

    s32 target = base + 5;
    if ((s32)rnd - 5 < 0) {
        target = base - 15;
    }

    if (target < 20) {
        value = 20;
        if (pObj->field_0x1990 == 20) {
            value = 30 + (u32)(5.0f * RPUtlRandom::getF32());
        }
        return value;
    }

    if (target > 80) {
        value = 80;
        if (pObj->field_0x1990 == 80) {
            value = 80 - (u32)(5.0f * RPUtlRandom::getF32());
            value -= 10;
        }
        return value;
    }

    return target;
}

/**
 * @brief Returns a flag of the object
 */
extern "C" u8 fn_8020BAA4(Unk8020B904* pObj) {
    return pObj->flag19E8;
}

/**
 * @brief Draws the current position of the track as a triangle and its bars
 *
 * @param pObj Object to read
 * @param arg1 Alpha of the overlay
 */
extern "C" void fn_8020BAAC(Unk8020B904* pObj, u32 arg1) {
    if (!fn_801D1408(pObj->field_0x19A4[0])) {
        return;
    }

    EGG::DrawGX::BeginDrawPolygon(EGG::DrawGX::COLORCHAN_LIGHT);

    nw4r::math::VEC3 points[3];

    for (s32 i = 0; i < 3; i++) {
        nw4r::math::VEC2 pos = fn_801D14AC(pObj->field_0x19A4[i]);

        fn_801D0164(pos, &points[i].x, -120.0f);
    }

    GXColor color;
    color.r = lbl_804C22C0;
    color.g = lbl_804C22C1;
    color.b = lbl_804C22C2;
    color.a = lbl_804C22C3;
    color.a = (u8)((f32)color.a *
                   ((f32)fn_801D174C(pObj->field_0x19B4) / 255.0f));

    EGG::DrawGX::DrawPolygon(points[0], points[2], points[1], color);

    Unk8020B904Copy copy;
    copy.field_10 = points[0];
    copy.field_1C = points[1];
    copy.field_28 = points[2];

    fn_8020CB74(pObj, &copy, color, arg1);
}

// TODO(fork): 99.90% frame: the local below and its by-value copy swap the
// frame's two four-byte slots (0x8 and 0xC); every other instruction agrees.
/**
 * @brief Draws the icon of the current position of the track
 *
 * @param pObj Object to read
 * @param arg1 Alpha of the icon
 */
extern "C" void fn_8020BC40(Unk8020B904* pObj, u8 arg1) {
    if (!fn_801D1408(pObj->field_0x19B0) || pObj->field_0x198C == 0 ||
        pObj->field_0x1994 == 1) {
        return;
    }

    f32 rate = (f32)arg1 / 255.0f;

    GXColor color;
    color.r = lbl_804C22B8;
    color.g = lbl_804C22B9;
    color.b = lbl_804C22BA;
    color.a = (u8)((f32)lbl_804C22BB * rate);

    nw4r::math::VEC2 pos = fn_801D14AC(pObj->field_0x19B0);

    pObj->field_0x1974->BeginDrawQuadTexture(false);
    pObj->field_0x1974->DrawQuadTexture(pos.x - 5.0f, pos.y + 5.0f,
                                        pos.x + 5.0f, pos.y - 5.0f,
                                        pObj->field_0x1970, color);
}

/**
 * @brief Interpolates a point between the center of the track and one of its edges
 * (fabricated: the three copies of the center point in the retail code are this
 * helper's by-value arguments)
 *
 * @param edge Edge of the track
 * @param center Center of the track
 * @param rate Fraction of the distance travelled
 * @return Interpolated point
 */
static inline nw4r::math::VEC3 CalcEdgePoint(nw4r::math::VEC3 edge,
                                      nw4r::math::VEC3 center, f32 rate) {
    nw4r::math::VEC3 point;
    point.x = lbl_804BDDA0 * (edge.x - center.x) +
              (rate * ((1.0f - lbl_804BDDA0) * (edge.x - center.x)) + center.x);
    point.y = lbl_804BDDA0 * (edge.y - center.y) +
              (rate * ((1.0f - lbl_804BDDA0) * (edge.y - center.y)) + center.y);
    point.z = -120.0f;
    return point;
}

// TODO(fork): 98.74% registers: everything but the ternary's register matches. Retail reloads
// the edge x for that ternary (its cast through the point type is what makes this body reload
// too) and keeps the pick in f6 with the rounded copy in f5, while this body reuses f0; every
// statement and declaration order tried puts it back in f0.
/**
 * @brief Registers the points of the segment of the track the object draws
 *
 * @param pObj Object to read
 */
extern "C" void fn_8020C530(Unk8020B904* pObj) {
    nw4r::math::VEC2 ref;

    f32* pBase = (f32*)((u8*)pObj + 0x800);

    if (pObj->field_0x199C == -1) {
        ref.x = pObj->field_0x1958;
        ref.y = pObj->field_0x195C;
    } else {
        f32* pSlot = (f32*)((u8*)pObj + 0x810 + pObj->field_0x19A0 * 0x288
                            + pObj->field_0x199C * 0x10);
        ref.x = pSlot[0];
        ref.y = pSlot[1];
    }

    f32* pEdge = pBase + 4 + pObj->field_0x1998 * 4;

    nw4r::math::VEC2 edge;
    edge.x = pEdge[0];
    edge.y = pEdge[1];

    const Point2_8020B904* pPoint = (const Point2_8020B904*)pEdge;
    f32 x = pObj->field_0x1998 != -1 ? pPoint->x : pObj->field_0x1958;

    f32 top = pObj->field_0x196C;
    f32 bottom = pObj->field_0x195C;
    f32 span = (top - bottom) / 10.0f;

    ref.x = x;

    nw4r::math::VEC2 ptLo;
    nw4r::math::VEC2 ptHi;
    nw4r::math::VEC2 ptEnd;

    f32 yLo = ref.y + span;
    f32 yHi = ref.y - span;

    ptLo.x = ptHi.x = x;
    ptLo.y = yLo;
    ptHi.y = yHi;

    if (yLo >= top) {
        ptLo.y = top;
        ptHi.y = top - 2.0f * span;
    } else if (yHi <= bottom) {
        ptHi.y = bottom;
        ptLo.y = 2.0f * span + bottom;
    }

    s32 ret = fn_8021010C(pObj->field_0x19E0);
    s32 rem = (ret - 30) % 30;

    fn_801D1428(pObj->field_0x19B0, 0, ref);

    s32 count = (ret - 15) / 30;
    for (s32 i = 0; i < count; i++) {
        if (i % 2 == 0) {
            fn_801D1428(pObj->field_0x19B0, 15 + i * 30, ptLo);
        } else {
            fn_801D1428(pObj->field_0x19B0, 15 + i * 30, ptHi);
        }
    }

    ptEnd.x = edge.x;
    ptEnd.y = ref.y;

    fn_801D1428(pObj->field_0x19B0, ret - rem - 15, ptEnd);

    fn_801D1428(pObj->field_0x19B0, ret, edge);

    fn_801D141C(pObj->field_0x19B0);
}

/**
 * @brief Marks the first two slots flagged in the object's groups
 *
 * Scans the slots of the three groups from the last to the first and records
 * the index of the first flagged slot in field_0x1998 and of the second in
 * field_0x199C, with the group of the second in field_0x19A0.
 *
 * @param pObj Object to update
 */
extern "C" void fn_8020C78C(Unk8020B904* pObj) {
    fn_8020DED4(pObj);

    pObj->field_0x1998 = -1;
    pObj->field_0x199C = -1;
    pObj->field_0x19A0 = -1;

    s32 found = 0;

    for (s32 g = 0; g < 3; g++) {
        Unk8020B904Group* pGroup = &pObj->mGroupsA[g];

        for (s32 i = pGroup->unk04 - 1; i >= 0; i--) {
            if (pGroup->slots[i].unk04 != 1) {
                continue;
            }

            if (found == 0 && pObj->field_0x1998 == -1) {
                pObj->field_0x1998 = i;
            } else if (found == 1 && pObj->field_0x199C == -1) {
                pObj->field_0x199C = i;
                break;
            }

            found++;
        }

        if (pObj->field_0x199C != -1) {
            pObj->field_0x19A0 = g;
            break;
        }
    }

    fn_8020C530(pObj);
    fn_8020C038(pObj);
}

/**
 * @brief Draws the two pairs of ticks of a bar between two points
 *
 * @param pObj Object to read
 * @param pPointA First corner of the bar
 * @param pPointB Second corner of the bar
 * @param pColor Color of the ticks
 * @param arg4 Bar thickness
 * @param arg5 Vertical offset of the bar
 * @param arg6 Horizontal offset of the bar
 */
extern "C" void fn_8020C878(Unk8020B904* pObj, const f32* pPointA,
                            const f32* pPointB, GXColor rColor, f32 arg4,
                            f32 arg5, f32 arg6) {
    EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR,
                               EGG::DrawGX::ZMODE_ALWAYS);

    GXColor color = rColor;

    f32 step = 2.0f;

    nw4r::math::VEC3 points[2];

    for (s32 i = 0; i < 2; i++) {
        points[0].x = pPointA[0] + arg5 - 0.5f * step + (f32)i * step;
        points[0].y = pPointA[1] + arg6;
        points[0].z = -100.0f;
        points[1].x = pPointB[0] + arg5 - 0.5f * step + (f32)i * step;
        points[1].y = pPointB[1] + arg6;
        points[1].z = -100.0f;

        color.a = rColor.a / 3;

        s32 offset;
        if (pObj->field_0x1914 == 2) {
            offset = -4;
        } else if (pObj->field_0x1914 == 1) {
            offset = -2;
        } else {
            offset = 0;
        }

        EGG::DrawGX::DrawLine(points, 2, color, (u8)(arg4 + offset));
    }

    for (s32 i = 0; i < 2; i++) {
        points[0].x = pPointA[0] + arg5;
        points[0].y = pPointA[1] + arg6 - 0.5f * step + (f32)i * step;
        points[0].z = -100.0f;
        points[1].x = pPointB[0] + arg5;
        points[1].y = pPointB[1] + arg6 - 0.5f * step + (f32)i * step;
        points[1].z = -100.0f;

        color.a = rColor.a / 3;

        s32 offset;
        if (pObj->field_0x1914 == 2) {
            offset = -4;
        } else if (pObj->field_0x1914 == 1) {
            offset = -2;
        } else {
            offset = 0;
        }

        EGG::DrawGX::DrawLine(points, 2, color, (u8)(arg4 + offset));
    }
}

// TODO(fork): 99.83% scheduling: the shade master and its three ABI copies are
// rotated one stack slot against retail's (master lowest, copies above it).
// pCopy is a plain pointer: retail interleaves each point load with its store,
// which a const pointer would let MWCC hoist.
/**
 * @brief Draws the three sides of the triangle of the position copy
 *
 * @param pObj Object to read
 * @param pCopy Corners of the triangle
 * @param color Color of the sides
 * @param arg3 Alpha of the overlay
 */
extern "C" void fn_8020CB74(Unk8020B904* pObj, Unk8020B904Copy* pCopy,
                            GXColor color, u32 arg3) {
    Point2_8020B904 pointA;
    Point2_8020B904 pointB;
    Point2_8020B904 pointC;

    pointA.x = pCopy->field_10.x;
    pointA.y = pCopy->field_10.y;
    pointB.x = pCopy->field_28.x;
    pointB.y = pCopy->field_28.y;
    pointC.x = pCopy->field_1C.x;
    pointC.y = pCopy->field_1C.y;

    f32 rate = (f32)arg3 / 255.0f;
    GXColor shade;
    shade = color;
    shade.a = (u8)((f32)shade.a * rate);

    fn_8020C878(pObj, &pointA.x, &pointB.x, shade, 16.0f, 0.0f, 0.0f);
    fn_8020C878(pObj, &pointB.x, &pointC.x, shade, 16.0f, 0.0f, 0.0f);
    fn_8020C878(pObj, &pointC.x, &pointA.x, shade, 16.0f, 0.0f, 0.0f);
}

/**
 * @brief Registers three interpolated points around the object's center point
 *
 * @param pObj Object to read
 * @param arg1 Value registered with every point
 * @param arg2 Fraction of the distance travelled
 * @param pCopy Offsets added to the distance
 */
// TODO(fork): 96.23% registers: retail computes inner (f0), outer (f13) and -120 (f12)
// once for the whole function; writing the constant straight into the expression and
// declaring the rates X, Y, Z got this far, but the three expanded copies still renumber
// those floats and rotate the argument-copy arena.
extern "C" void fn_8020BD58(Unk8020B904* pObj, s32 arg1, s32 arg2,
                            const Unk8020B904Copy* pCopy) {
    Unk8020B904Copy copy;

    for (s32 i = 0; i < 3; i++) {
        if (arg2 + (&pCopy->field_04)[i] < 0) {
            (&copy.field_04)[i] = 0;
        } else if (arg2 + (&pCopy->field_04)[i] > 1100) {
            (&copy.field_04)[i] = 1100;
        } else {
            (&copy.field_04)[i] = arg2 + (&pCopy->field_04)[i];
        }
    }

    f32 rateX = (f32)copy.field_04 / 1000.0f;
    f32 rateY = (f32)copy.field_08 / 1000.0f;
    f32 rateZ = (f32)copy.field_0C / 1000.0f;

    copy.field_10 = CalcEdgePoint(pObj->field_0x1920, pObj->field_0x192C, rateX);
    copy.field_28 = CalcEdgePoint(pObj->field_0x1944, pObj->field_0x192C, rateZ);
    copy.field_1C = CalcEdgePoint(pObj->field_0x1938, pObj->field_0x192C, rateY);

    for (s32 i = 0; i < 3; i++) {
        nw4r::math::VEC2 pos;
        pos.x = (&copy.field_10)[i].x;
        pos.y = (&copy.field_10)[i].y;

        fn_801D1428(pObj->field_0x19A4[i], arg1, pos);
    }
}

/**
 * @brief Builds the object's node list from the groups of the current layout
 *
 * @param pObj Object to update
 * @param arg1 Layout index
 */
extern "C" void fn_8020CCA0(Unk8020B904* pObj, s32 arg1) {
    s32 count = 0;
    Unk8020B904Group* pGroupC;
    Unk8020B904Group* pGroupB;
    Unk8020B904Group* pGroupA;
    s32 total = 0;
    s32 node = 0;

    if (arg1 != 0) {
        if (arg1 >= 0 && arg1 < 3) {
            pGroupC = &pObj->mGroupsB[2];
            pGroupB = &pObj->mGroupsB[1];
            pGroupA = &pObj->mGroupsB[0];
        }
    } else {
        pGroupC = &pObj->mGroupsA[2];
        pGroupB = &pObj->mGroupsA[1];
        pGroupA = &pObj->mGroupsA[0];
    }

    switch (arg1) {
    case 2:
        if (pGroupC->unk00 == 1) {
            count = pGroupC->unk04;
            total += count;
            for (s32 i = 0; i < count; i++) {
                pObj->field_0x1734[node] =
                    (Unk8020D40CEntry*)&pGroupC->slots[i];
                node++;
            }
        }
    case 1:
        if (pGroupB->unk00 == 1) {
            count = pGroupB->unk04;
            total += count;
            for (s32 i = 0; i < count; i++) {
                pObj->field_0x1734[node] =
                    (Unk8020D40CEntry*)&pGroupB->slots[i];
                node++;
            }
        }
    case 0:
        if (pGroupA->unk00 == 1) {
            count = pGroupA->unk04;
            total += count;
            for (s32 i = 0; i < count; i++) {
                pObj->field_0x1734[node] =
                    (Unk8020D40CEntry*)&pGroupA->slots[i];
                node++;
            }
        }
        break;
    }

    pObj->field_0x1730 = total;
}

// fabricated: no symbol; scales a color's alpha by an 0..255 argument
static inline GXColor ScaleColor(GXColor color, u32 alpha) {
    f32 rate = (f32)alpha / 255.0f;
    color.a = (u8)((f32)color.a * rate);
    return color;
}

// TODO(fork): 96.52% registers: the color-scaling inline is retail's shape (the
// copies 0xC->0x18->0x28->0x2C fall out of it); what is left is the rotation of
// colorA/colorB (0x28/0x2C here, 0x8/0xC retail) and the count/loop-pointer
// register numbers.
/**
 * @brief Draws the icons of the object's flagged nodes
 *
 * @param pObj Object to read
 * @param arg1 Alpha of the icons
 */
extern "C" void fn_8020D0EC(Unk8020B904* pObj, u32 arg1) {
    fn_8020CCA0(pObj, pObj->field_0x1914);

    s32 count = pObj->field_0x1730;
    s32 found = 0;

    pObj->field_0x1974->BeginDrawQuadTexture(false);

    GXColor colorA;
    colorA.r = lbl_804C22B8;
    colorA.g = lbl_804C22B9;
    colorA.b = lbl_804C22BA;
    colorA.a = lbl_804C22BB;

    GXColor colorB;
    colorB.r = lbl_804C22BC;
    colorB.g = lbl_804C22BD;
    colorB.b = lbl_804C22BE;
    colorB.a = lbl_804C22BF;

    for (s32 i = count - 1; i >= 0; i--) {
        if (pObj->field_0x1734[i]->field_04 != 1) {
            continue;
        }

        if (found == 0) {
            bool useA = pObj->field_0x198C != 0 ||
                        (pObj->flag19E8 == 0 && fn_80209320() == 0);

            s32 size;
            GXColor color;

            if (useA) {
                color = ScaleColor(colorA, arg1);
                size = 5;
            } else {
                color = ScaleColor(colorB, arg1);
                size = 3;
            }

            if (pObj->field_0x1994 != 0) {
                pObj->field_0x1974->DrawQuadTexture(
                    pObj->field_0x1734[i]->x - size,
                    pObj->field_0x1734[i]->y + size,
                    pObj->field_0x1734[i]->x + size,
                    pObj->field_0x1734[i]->y - size, pObj->field_0x1970,
                    color);
            }
        } else {
            GXColor color = ScaleColor(colorB, arg1);

            pObj->field_0x1974->DrawQuadTexture(
                pObj->field_0x1734[i]->x - 3.0f,
                pObj->field_0x1734[i]->y + 3.0f,
                pObj->field_0x1734[i]->x + 3.0f,
                pObj->field_0x1734[i]->y - 3.0f, pObj->field_0x1970, color);
        }

        found++;
    }
}

// TODO(fork): 96.41% registers: the color locals still land in a different
// stack-slot permutation than retail's and the count/loop registers are rotated.
/**
 * @brief Draws the lines between the object's flagged nodes
 *
 * @param pObj Object to read
 * @param arg1 Alpha of the lines
 */
extern "C" void fn_8020D40C(Unk8020B904* pObj, u32 arg1) {
    fn_8020CCA0(pObj, pObj->field_0x1914);

    s32 count = pObj->field_0x1730;
    s32 prev = 0;
    s32 found = 0;

    GXColor colorA;
    colorA.r = lbl_804C22B0;
    colorA.g = lbl_804C22B1;
    colorA.b = lbl_804C22B2;
    colorA.a = lbl_804C22B3;

    GXColor colorB;
    colorB.r = lbl_804C22B4;
    colorB.g = lbl_804C22B5;
    colorB.b = lbl_804C22B6;
    colorB.a = lbl_804C22B7;

    for (s32 i = count - 1; i >= 0; i--) {
        Unk8020D40CEntry* pEntry = pObj->field_0x1734[i];

        if (pEntry->field_04 != 1) {
            continue;
        }

        if (found == 1) {
            bool useA = pObj->field_0x198C != 0 ||
                        (pObj->flag19E8 == 0 && fn_80209320() == 0);

            GXColor color;
            if (useA) {
                color = ScaleColor(colorA, arg1);
            } else {
                color = ScaleColor(colorB, arg1);
            }

            if (pObj->field_0x1994 != 0) {
                fn_8020C878(pObj, &pObj->field_0x1734[i]->x,
                            &pObj->field_0x1734[prev]->x, color, 16.0f, 0.0f,
                            0.0f);
            }
        } else if (found > 1) {
            if (pObj->field_0x1734[prev]->field_04 == 1) {
                GXColor color = ScaleColor(colorB, arg1);

                fn_8020C878(pObj, &pObj->field_0x1734[i]->x,
                            &pObj->field_0x1734[prev]->x, color, 16.0f, 0.0f,
                            0.0f);
            }
        }

        prev = i;
        found++;
    }
}

// TODO(fork): 79.00% scheduling: 467 of retail's 526 lines and a 0x120 frame against
// retail's 0x140. Retail materialises the colour choice into a flag (a `li 1`/`li 0` pair
// then `cmpwi`) where this body branches on the condition directly, and it computes the
// line colour a second time inside the 0x1994 block (43 instructions) where this body
// writes the C0 group once; those two are the missing 59 instructions.
extern "C" void fn_8020D6E0(Unk8020B904* pObj, u32 arg1) {
    fn_8020D40C(pObj, arg1);

    if (pObj->field_0x198C != 0 && pObj->field_0x34 == 1) {
        Point2_8020B904 pointA;
        Point2_8020B904 pointB;
        Point2_8020B904 pointC;
        GXColor color;

        pointA.x = pObj->field_0x44.x;
        pointA.y = pObj->field_0x44.y;
        pointB.x = pObj->field_0x5C.x;
        pointB.y = pObj->field_0x5C.y;
        pointC.x = pObj->field_0x50.x;
        pointC.y = pObj->field_0x50.y;

        color.r = lbl_804C22C4;
        color.g = lbl_804C22C5;
        color.b = lbl_804C22C6;
        color.a = (u8)((f32)lbl_804C22C7 * ((f32)arg1 / 255.0f));

        fn_8020C878(pObj, &pointA.x, &pointB.x, color, 16.0f, 0.0f, 0.0f);
        fn_8020C878(pObj, &pointB.x, &pointC.x, color, 16.0f, 0.0f, 0.0f);
        fn_8020C878(pObj, &pointC.x, &pointA.x, color, 16.0f, 0.0f, 0.0f);
    }

    if (pObj->field_0x198C != 0) {
        if (pObj->field_0x1994 != 1) {
            fn_8020BAAC(pObj, arg1);
            return;
        }

        EGG::DrawGX::BeginDrawPolygon(EGG::DrawGX::COLORCHAN_LIGHT);

        nw4r::math::VEC3 vecA = pObj->field_0x10;
        nw4r::math::VEC3 vecB = pObj->field_0x28;
        nw4r::math::VEC3 vecC = pObj->field_0x1C;

        GXColor color;
        if (pObj->field_0x198C != 0 ||
            (pObj->flag19E8 == 0 && fn_80209320() == 0)) {
            color.r = lbl_804C22C0;
            color.g = lbl_804C22C1;
            color.b = lbl_804C22C2;
            color.a = (u8)((f32)lbl_804C22C3 * ((f32)arg1 / 255.0f));
        } else {
            color.r = lbl_804C22C4;
            color.g = lbl_804C22C5;
            color.b = lbl_804C22C6;
            color.a = (u8)((f32)lbl_804C22C7 * ((f32)arg1 / 255.0f));
        }

        EGG::DrawGX::DrawPolygon(vecA, vecB, vecC, color);

        Point2_8020B904 pointA;
        Point2_8020B904 pointB;
        Point2_8020B904 pointC;
        GXColor lineColor;

        pointA.x = pObj->field_0x10.x;
        pointA.y = pObj->field_0x10.y;
        pointB.x = pObj->field_0x28.x;
        pointB.y = pObj->field_0x28.y;
        pointC.x = pObj->field_0x1C.x;
        pointC.y = pObj->field_0x1C.y;

        lineColor.r = lbl_804C22C0;
        lineColor.g = lbl_804C22C1;
        lineColor.b = lbl_804C22C2;
        lineColor.a = (u8)((f32)lbl_804C22C3 * ((f32)arg1 / 255.0f));

        fn_8020C878(pObj, &pointA.x, &pointB.x, lineColor, 16.0f, 0.0f, 0.0f);
        fn_8020C878(pObj, &pointB.x, &pointC.x, lineColor, 16.0f, 0.0f, 0.0f);
        fn_8020C878(pObj, &pointC.x, &pointA.x, lineColor, 16.0f, 0.0f, 0.0f);
        return;
    }

    if (pObj->field_0x00 != 1) {
        return;
    }

    EGG::DrawGX::BeginDrawPolygon(EGG::DrawGX::COLORCHAN_LIGHT);

    nw4r::math::VEC3 vecA = pObj->field_0x10;
    nw4r::math::VEC3 vecB = pObj->field_0x28;
    nw4r::math::VEC3 vecC = pObj->field_0x1C;

    GXColor color;
    if (pObj->field_0x198C != 0 || (pObj->flag19E8 == 0 && fn_80209320() == 0)) {
        color.r = lbl_804C22C0;
        color.g = lbl_804C22C1;
        color.b = lbl_804C22C2;
        color.a = (u8)((f32)lbl_804C22C3 * ((f32)arg1 / 255.0f));
    } else {
        color.r = lbl_804C22C4;
        color.g = lbl_804C22C5;
        color.b = lbl_804C22C6;
        color.a = (u8)((f32)lbl_804C22C7 * ((f32)arg1 / 255.0f));
    }

    EGG::DrawGX::DrawPolygon(vecA, vecB, vecC, color);

    if (pObj->flag19E8 == 0 && fn_80209320() == 0) {
        Point2_8020B904 pointA;
        Point2_8020B904 pointB;
        Point2_8020B904 pointC;
        GXColor lineColor;

        pointA.x = pObj->field_0x10.x;
        pointA.y = pObj->field_0x10.y;
        pointB.x = pObj->field_0x28.x;
        pointB.y = pObj->field_0x28.y;
        pointC.x = pObj->field_0x1C.x;
        pointC.y = pObj->field_0x1C.y;

        lineColor.r = lbl_804C22C0;
        lineColor.g = lbl_804C22C1;
        lineColor.b = lbl_804C22C2;
        lineColor.a = (u8)((f32)lbl_804C22C3 * ((f32)arg1 / 255.0f));

        fn_8020C878(pObj, &pointA.x, &pointB.x, lineColor, 16.0f, 0.0f, 0.0f);
        fn_8020C878(pObj, &pointB.x, &pointC.x, lineColor, 16.0f, 0.0f, 0.0f);
        fn_8020C878(pObj, &pointC.x, &pointA.x, lineColor, 16.0f, 0.0f, 0.0f);
        return;
    }

    Point2_8020B904 pointA;
    Point2_8020B904 pointB;
    Point2_8020B904 pointC;
    GXColor lineColor;

    pointA.x = pObj->field_0x10.x;
    pointA.y = pObj->field_0x10.y;
    pointB.x = pObj->field_0x28.x;
    pointB.y = pObj->field_0x28.y;
    pointC.x = pObj->field_0x1C.x;
    pointC.y = pObj->field_0x1C.y;

    lineColor.r = lbl_804C22C4;
    lineColor.g = lbl_804C22C5;
    lineColor.b = lbl_804C22C6;
    lineColor.a = (u8)((f32)lbl_804C22C7 * ((f32)arg1 / 255.0f));

    fn_8020C878(pObj, &pointA.x, &pointB.x, lineColor, 16.0f, 0.0f, 0.0f);
    fn_8020C878(pObj, &pointB.x, &pointC.x, lineColor, 16.0f, 0.0f, 0.0f);
    fn_8020C878(pObj, &pointC.x, &pointA.x, lineColor, 16.0f, 0.0f, 0.0f);
}

// TODO(fork): 78.74% scheduling: retail keeps two 0xC-byte temporaries per midpoint (the
// sum and the scaled result, the result then written into the copy float by float), which
// is the 0x3c of frame and the 24 instructions this body has not got. Spelling them per
// midpoint through the VEC3 operators put retail's shape in but scored 73.80, so the flat
// VEC3Add/VEC3Scale into the copy stays.
extern "C" void fn_8020C038(Unk8020B904* pObj) {
    Unk8020B904Copy copy;

    if (pObj->field_0x34 == 1) {
        copy = *(Unk8020B904Copy*)((u8*)pObj + 0x34);
    } else {
        nw4r::math::VEC3 tmp;

        nw4r::math::VEC3Add(&tmp, &pObj->field_0x1920, &pObj->field_0x192C);
        nw4r::math::VEC3Scale(&copy.field_10, &tmp, 0.5f);
        nw4r::math::VEC3Add(&tmp, &pObj->field_0x1938, &pObj->field_0x192C);
        nw4r::math::VEC3Scale(&copy.field_1C, &tmp, 0.5f);
        nw4r::math::VEC3Add(&tmp, &pObj->field_0x1944, &pObj->field_0x192C);
        nw4r::math::VEC3Scale(&copy.field_28, &tmp, 0.5f);
        copy.field_04 = 0x1F4;
        copy.field_08 = 0x1F4;
        copy.field_0C = 0x1F4;
    }

    s32 width = fn_8021010C(pObj->field_0x19E0);
    s32 len = width - 0x19;
    s32 rem = len % 50;

    {
        Unk8020B904Copy copy1 = copy;

        fn_8020BD58(pObj, 0, 0, &copy1);
    }

    {
        s32 i = 0;
        s32 pos = 0x19;

        while (i < len / 50) {
            if (i % 2 == 0) {
                Unk8020B904Copy copyEven = copy;

                fn_8020BD58(pObj, pos, 0xC8, &copyEven);
                fn_801D16D4(pObj->field_0x19B4, pos, 0xFF);
            } else {
                Unk8020B904Copy copyOdd = copy;

                fn_8020BD58(pObj, pos, -0x12C, &copyOdd);
                fn_801D16D4(pObj->field_0x19B4, pos, 0x64);
            }
            pos += 0x32;
            i++;
        }
    }

    s32 firstPos = width - rem;

    {
        Unk8020B904Copy copyFirst = *(Unk8020B904Copy*)pObj;

        fn_8020BD58(pObj, firstPos, -0x1F4, &copyFirst);
    }

    {
        Unk8020B904Copy copyLast = *(Unk8020B904Copy*)pObj;

        fn_8020BD58(pObj, width, 0, &copyLast);
    }

    fn_801D16D4(pObj->field_0x19B4, firstPos, 0x64);
    fn_801D16D4(pObj->field_0x19B4, width, 0xFF);

    for (s32 i = 0; i < 3; i++) {
        fn_801D141C(pObj->field_0x19A4[i]);
    }

    fn_801D16C8(pObj->field_0x19B4);
}
