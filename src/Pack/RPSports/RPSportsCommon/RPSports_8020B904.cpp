#include <types.h>

#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsButtonA.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_8020F96C.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <egg/gfxe/eggDrawGX.h>
#include <nw4r/math.h>
#include <revolution/GX.h>
#include <revolution/OS/OSTime.h>

/**
 * @brief One 0x10-byte slot of a group
 *
 * TODO(fork): placeholder names.
 */
struct Unk8020B904Slot {
    u32 unk00;                                // at 0x0
    u8 unk04;                                 // at 0x4
    char unk05[0x8 - 0x5];                    // at 0x5
    f32 unk08;                                // at 0x8
    f32 unk0C;                                // at 0xC
};

/**
 * @brief One 0x80-byte row of eight slots
 */
struct Unk8020B904Row {
    Unk8020B904Row() {}                       // ctor
    Unk8020B904Slot slots[8];                 // at 0x0
};

/**
 * @brief One 0x288-byte group: a header and five rows
 */
struct Unk8020B904Group {
    u8 unk00;                                 // at 0x0
    char unk01[0x4 - 0x1];                    // at 0x1
    s32 unk04;                                // at 0x4
    Unk8020B904Row rows[5];                   // at 0x8
};

// fabricated: no symbol; the flagged nodes collected for drawing
struct Unk8020B904List {
    s32 count;                                // at 0x0
    Unk8020B904Slot* entries[120];            // at 0x4
};

/**
 * @brief One 0x34-byte block of the object's state
 *
 * TODO(fork): placeholder name; the object holds two of them.
 */
struct Unk8020B904State {
    u8 unk00;                                 // at 0x0
    s32 unk04;                                // at 0x4
    s32 unk08;                                // at 0x8
    s32 unk0C;                                // at 0xC
    nw4r::math::VEC3 unk10;                   // at 0x10
    nw4r::math::VEC3 unk1C;                   // at 0x1C
    nw4r::math::VEC3 unk28;                   // at 0x28
};

/**
 * @brief Object operated on by this unit
 */
struct Unk8020B904 {
    Unk8020B904(s32 value);

    Unk8020B904State mState0;                 // at 0x0 (current)
    Unk8020B904State mState1;                 // at 0x34
    Unk8020B904Group mGroupsA[3];             // at 0x68
    Unk8020B904Group mGroupsB[3];             // at 0x800
    Unk8020B904Group mGroupsC[3];             // at 0xF98
    Unk8020B904List mList;                    // at 0x1730
    s32 unk1914;                              // at 0x1914
    u32 unk1918;                              // at 0x1918
    void* unk191C;                            // at 0x191C
    nw4r::math::VEC3 unk1920[4];              // at 0x1920
    nw4r::math::VEC2 unk1950[4];              // at 0x1950
    const EGG::ResTIMG* unk1970;              // at 0x1970
    RPGrpScreen* unk1974;                     // at 0x1974
    void* unk1978;                            // at 0x1978
    nw4r::lyt::Pane* mpPane197C;              // at 0x197C
    nw4r::lyt::Pane* mpPane1980;              // at 0x1980
    nw4r::lyt::Pane* mpPane1984;              // at 0x1984
    u16 unk1988;                              // at 0x1988
    s32 unk198C;                              // at 0x198C
    s32 unk1990;                              // at 0x1990
    s32 unk1994;                              // at 0x1994
    s32 unk1998;                              // at 0x1998
    s32 unk199C;                              // at 0x199C
    s32 unk19A0;                              // at 0x19A0
    void* unk19A4[3];                         // at 0x19A4
    void* unk19B0;                            // at 0x19B0
    void* unk19B4;                            // at 0x19B4
    u32 unk19B8[10];                          // at 0x19B8
    u8 unk19E0;                               // at 0x19E0
    u32 unk19E4;                              // at 0x19E4
    u8 unk19E8;                               // at 0x19E8
    u32 unk19EC[3];                           // at 0x19EC (the three score tracks)
};


/**
 * @brief Element of the tiling the range is split over
 */
struct Unk8020E464Elem {
    u8 mUnk00;             // at 0x0
    char unk01[0x4 - 0x1]; // at 0x1
    s32 mUnk04;            // at 0x4
    s32 mUnk08;            // at 0x8
    u8 mUnk0C;             // at 0xC
    char unk0D[0x10 - 0xD]; // at 0xD
};

// Declarations of data defined in this unit
extern "C" f32 lbl_804BDDA0;
extern "C" const GXColor lbl_804C22B8;
extern "C" const GXColor lbl_804C22C0;
extern "C" const GXColor lbl_804C22C4;
extern "C" const GXColor lbl_804C22B0;
extern "C" const GXColor lbl_804C22B4;
extern "C" const GXColor lbl_804C22BC;
extern "C" const f32 lbl_804C22F0;
extern "C" const char lbl_8038AB50[];
extern "C" const char* lbl_803C35D8[4];
extern "C" const char* lbl_803C35E8[4];
extern "C" void* lbl_804BF760;

// Declarations of functions defined in other units
extern "C" void fn_80208E64(s32 arg0, s32 arg1, s32 arg2, void* pOut,
                            s32 arg4, s32 arg5);
extern "C" u16 fn_802090F4(u32 arg);
extern "C" u16 fn_802091B0(u32 arg);
extern "C" u8 fn_80209294(s32 year, s32 month);
extern "C" u16 fn_80209320();
extern "C" u16 fn_80209350();
extern "C" u16 fn_80209380();
extern "C" s32 fn_80209388(u16 arg);
extern "C" u8 fn_8020943C(u16 arg);
extern "C" s32 fn_802095C8();
extern "C" void fn_802095D0(s32 arg);
extern "C" void fn_802095E0(s32* pOut, u16 arg);
extern "C" void fn_802096D4(u16 arg1, int arg2, u16* pOut);
extern "C" u32 fn_8021010C(int kind);
extern "C" void fn_8020B340(void* pObj);
extern "C" void fn_8020B368(void* pObj, void* pArg, int mode);
extern "C" void fn_8020B524(void* pObj);
extern "C" void fn_8020B54C(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_8020B634(void* pObj, u32 arg);
extern "C" void fn_8020B68C(void* pObj, void* pArg);
extern "C" void fn_8020B69C(void* pObj, s32 arg);
extern "C" void fn_80214318(void* pObj);
extern "C" void fn_8021431C(void* pObj);
extern "C" void fn_802143E8();
extern "C" void fn_801C8A08(void* pCursor, RPSysLytBounding* pBounding);
extern "C" s32 fn_801CDE0C(void* pObj);
extern "C" void fn_801CFE90(UnkButtonA* pButton);
extern "C" void fn_801CFEA8(UnkButtonA* pButton);
extern "C" nw4r::math::VEC2 fn_801D01F0(void* pButton);
extern "C" void fn_801D0164(nw4r::math::VEC2 src, f32* pDst, f32 z);
extern "C" bool fn_801D1408(void* pObj);
extern "C" void fn_801D141C(void* pObj);
extern "C" void fn_801D1428(void* pObj, s32 value, nw4r::math::VEC2 pos);
extern "C" nw4r::math::VEC2 fn_801D14AC(void* pObj);
extern "C" void fn_801D15E8(void* pObj);
extern "C" void* fn_801D1648(void* pObj, s32 arg);
extern "C" void fn_801D16C8(void* pObj);
extern "C" void fn_801D16D4(void* pObj, s32 arg1, s32 arg2);
extern "C" s32 fn_801D174C(void* pObj);
extern "C" void fn_801D1868(void* pObj);
extern "C" void* fn_801D18C8(void* pObj, s32 arg);
extern "C" f64 __fabs(f64 x);

// Declarations of functions defined in this unit
extern "C" void fn_8020F120(Unk8020B904* pObj);
extern "C" u32 fn_8020B904(Unk8020B904* pObj);
extern "C" u8 fn_8020BAA4(Unk8020B904* pObj);
extern "C" void fn_8020BAAC(Unk8020B904* pObj, u32 arg1);
extern "C" void fn_8020BC40(Unk8020B904* pObj, u8 arg1)
    __attribute__((never_inline));
extern "C" void fn_8020BD58(Unk8020B904* pObj, s32 arg1, s32 arg2,
                            Unk8020B904State state);
extern "C" void fn_8020C038(Unk8020B904* pObj);
extern "C" void fn_8020C530(Unk8020B904* pObj);
extern "C" void fn_8020C78C(Unk8020B904* pObj);
extern "C" void fn_8020C878(Unk8020B904* pObj, const f32* pPointA,
                            const f32* pPointB, GXColor color, f32 arg4,
                            f32 arg5, f32 arg6);
extern "C" void fn_8020CB74(Unk8020B904* pObj, Unk8020B904State* pCopy,
                            GXColor color, u32 arg3);
extern "C" void fn_8020CCA0(Unk8020B904* pObj, s32 arg1);
extern "C" void fn_8020D0EC(Unk8020B904* pObj, u32 arg1);
extern "C" void fn_8020D40C(Unk8020B904* pObj, u32 arg1);
extern "C" void fn_8020D6E0(Unk8020B904* pObj, u32 arg1);
extern "C" void fn_8020DED4(Unk8020B904* pObj);
extern "C" void fn_8020E324(Unk8020B904* pObj, int mode, f32* pOut0,
                            f32* pOut1);
extern "C" void fn_8020E3F8(Unk8020B904* pObj);
extern "C" void fn_8020E58C(u8* pObj);
extern "C" void fn_8020E800(Unk8020B904* pObj);
extern "C" bool fn_8020E918(Unk8020B904* pObj);
extern "C" u32 fn_8020E994(void* pArg);
extern "C" void fn_8020EB6C(Unk8020B904* pObj, s32 arg);
extern "C" void fn_8020EDBC(Unk8020B904* pObj, RPSysLayout* pLayout)
    __attribute__((never_inline));
extern "C" void fn_8020EEA4(Unk8020B904* pObj);
extern "C" void fn_8020EF88(Unk8020B904* pObj, nw4r::lyt::Pane* pPane0,
                            nw4r::lyt::Pane* pPane1, nw4r::lyt::Pane* pPane2);
extern "C" void fn_8020F030(Unk8020B904* pObj, RPSysLayout* pLayout);
extern "C" void fn_8020E464(Unk8020B904* pObj, Unk8020E464Elem* pElems,
                            int mode);

// fabricated: no symbol; scales a color's alpha by an 0..255 argument
static inline GXColor ScaleColor(const GXColor& base, u32 alpha) {
    f32 rate = (f32)alpha / 255.0f;
    GXColor color = base;
    color.a = (u8)((f32)color.a * rate);
    return color;
}

/**
 * @brief 2D point passed to fn_8020C878 (fabricated)
 */
struct Point2_8020B904 {
    f32 x;
    f32 y;
};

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

// fabricated: no symbol; places the two swing points, kept within the limits.
// Retail rounds the incoming x once into a single-precision copy before it
// writes the two points, so the corner arrives here at the wider width.
static inline void SetSwing(nw4r::math::VEC2& ptLo, nw4r::math::VEC2& ptHi,
                            f64 x, f32 yLo, f32 yHi, f32 span, f32 top,
                            f32 bottom) {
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
}

// fabricated: no symbol; tests whether the object still waits for its input
static inline bool IsWaiting(const Unk8020B904* pObj) {
    if (pObj->unk19E8 == 0 && fn_80209320() == 0) {
        return true;
    }
    return false;
}

// fabricated: no symbol; places the three corners of the triangle
static inline void CalcTriangle(Unk8020B904* pObj, Unk8020B904State& state,
                                f32 rate1C, f32 rate28, f32 rate10) {
    state.unk10 = CalcEdgePoint(pObj->unk1920[0], pObj->unk1920[1], rate10);
    state.unk28 = CalcEdgePoint(pObj->unk1920[3], pObj->unk1920[1], rate28);
    state.unk1C = CalcEdgePoint(pObj->unk1920[2], pObj->unk1920[1], rate1C);
}

// fabricated: no symbol; fills the track's triangle
static inline void FillTriangle(const Unk8020B904* pObj,
                                const Unk8020B904State& state, u32 alpha) {
    nw4r::math::VEC3 a = state.unk10;
    nw4r::math::VEC3 b = state.unk28;
    nw4r::math::VEC3 c = state.unk1C;

    GXColor color;
    if (pObj->unk198C == 0 && !IsWaiting(pObj)) {
        color = ScaleColor(lbl_804C22C4, alpha);
    } else {
        color = ScaleColor(lbl_804C22C0, alpha);
    }

    EGG::DrawGX::DrawPolygon(a, b, c, color);
}

// fabricated: no symbol; draws the three sides of the track's triangle
static inline void DrawTriangleLines(Unk8020B904* pObj,
                                     const Unk8020B904State& state,
                                     const GXColor& base, u32 alpha) {
    Point2_8020B904 a;
    Point2_8020B904 b;
    Point2_8020B904 c;

    a.x = state.unk10.x;
    a.y = state.unk10.y;
    b.x = state.unk28.x;
    b.y = state.unk28.y;
    c.x = state.unk1C.x;
    c.y = state.unk1C.y;

    GXColor color = base;
    f32 rate = (f32)alpha / 255.0f;
    color.a = (u8)((f32)color.a * rate);

    fn_8020C878(pObj, &a.x, &b.x, color, 16.0f, 0.0f, 0.0f);
    fn_8020C878(pObj, &b.x, &c.x, color, 16.0f, 0.0f, 0.0f);
    fn_8020C878(pObj, &c.x, &a.x, color, 16.0f, 0.0f, 0.0f);
}

extern "C" void fn_8020F8B0(Unk803C36C8* pObj) {
    pObj->mpLayout->calc();
    pObj->mpUnk94->calc();
    fn_8020EDBC((Unk8020B904*)pObj->mpUnk314, pObj->mpLayout);
    fn_8020DED4((Unk8020B904*)pObj->mpUnk314);

    if (pObj->mpUnk78 != NULL) {
        fn_801C8A08(&pObj->mCursor, pObj->mpUnk78);
    }

    pObj->mCursor.calc();

    fn_801CFEA8(pObj->mpButton);
    pObj->mUnk74 = (u8)fn_801CDE0C(pObj->mpUnk338);
    pObj->mpEffect340->update();
    pObj->mpEffect33C->update();

    fn_80214318(lbl_804BF760);
}

/**
 * @brief Draws the layout and its kokeshi icon
 *
 * @param pObj Object
 */
extern "C" void fn_8020F824(Unk803C36C8* pObj) {
    pObj->mpLayout->draw();
    pObj->mCursor.draw();
    fn_801CFE90(pObj->mpButton);

    GXColor color;
    color.r = 0xFF;
    color.g = 0xFF;
    color.b = 0xFF;
    color.a = (u8)pObj->mUnk74;

    RPSysLayout::drawKokeshiIcon(pObj->mpScreen, pObj->mpPane, pObj->mpIcon,
                                 color);

    pObj->mpPane->SetAlpha((u8)pObj->mUnk74);
}

/**
 * @brief Forwards to the layout draw routine
 */
extern "C" void fn_8020F81C(Unk803C36C8* pObj) {
    pObj->mpUnk94->draw();
}

/**
 * @brief Forwards to a helper with the object's mode
 */
extern "C" void fn_8020F808(Unk803C36C8* pObj) {
    fn_8020D6E0((Unk8020B904*)pObj->mpUnk314, (u8)pObj->mUnk74);
}

/**
 * @brief Calls two helpers on the object's sub-object
 */
extern "C" void fn_8020F7C0(Unk803C36C8* pObj) {
    fn_8020D0EC((Unk8020B904*)pObj->mpUnk314, (u8)pObj->mUnk74);
    fn_8020BC40((Unk8020B904*)pObj->mpUnk314, pObj->mUnk74);
}

/**
 * @brief Calls two helpers on the global instance
 */
extern "C" void fn_8020F798() {
    fn_8021431C(lbl_804BF760);
    fn_802143E8();
}

/**
 * @brief Starts the system sound effect of the event
 *
 * @param pObj Object
 * @param rPos Position of the event
 */
// Retail materialises rPos as a POD copy into the outgoing argument area and
// never reads it back; the member read below is what keeps that copy, so the
// original use of the position is still unknown.
extern "C" void fn_8020F718(void* pObj, const nw4r::math::VEC2& rPos) {
    (void)pObj;
    nw4r::math::_VEC2 pos = rPos;
    (void)pos.x;
    const char* pName = &lbl_8038AB50[0x3B0];
    RPSndAudioMgr::instance()->startSystemSe(pName);
}


extern "C" void fn_8020F120(Unk8020B904* pObj) {
    for (s32 i = 0; i < 3; i++) {
        pObj->mGroupsA[i].unk00 = 0;
        pObj->mGroupsA[i].unk04 = 0;
        for (s32 j = 0; j < 5; j++) {
            for (s32 k = 0; k < 8; k++) {
                pObj->mGroupsA[i].rows[j].slots[k].unk04 = 0;
                pObj->mGroupsA[i].rows[j].slots[k].unk00 = 0;
                pObj->mGroupsA[i].rows[j].slots[k].unk08 = 0.0f;
                pObj->mGroupsA[i].rows[j].slots[k].unk0C = 0.0f;
            }
        }
        pObj->mGroupsB[i].unk00 = 0;
        pObj->mGroupsB[i].unk04 = 0;
        for (s32 j = 0; j < 5; j++) {
            for (s32 k = 0; k < 8; k++) {
                pObj->mGroupsB[i].rows[j].slots[k].unk04 = 0;
                pObj->mGroupsB[i].rows[j].slots[k].unk00 = 0;
                pObj->mGroupsB[i].rows[j].slots[k].unk08 = 0.0f;
                pObj->mGroupsB[i].rows[j].slots[k].unk0C = 0.0f;
            }
        }
        pObj->mGroupsC[i].unk00 = 0;
        pObj->mGroupsC[i].unk04 = 0;
        for (s32 j = 0; j < 5; j++) {
            for (s32 k = 0; k < 8; k++) {
                pObj->mGroupsC[i].rows[j].slots[k].unk04 = 0;
                pObj->mGroupsC[i].rows[j].slots[k].unk00 = 0;
                pObj->mGroupsC[i].rows[j].slots[k].unk08 = 0.0f;
                pObj->mGroupsC[i].rows[j].slots[k].unk0C = 0.0f;
            }
        }
    }

    pObj->mState0.unk00 = 0;
    pObj->mState0.unk10.x = 0.0f;
    pObj->mState0.unk10.y = 0.0f;
    pObj->mState0.unk10.z = 0.0f;
    pObj->mState0.unk1C.x = 0.0f;
    pObj->mState0.unk1C.y = 0.0f;
    pObj->mState0.unk1C.z = 0.0f;
    pObj->mState0.unk28.x = 0.0f;
    pObj->mState0.unk28.y = 0.0f;
    pObj->mState0.unk28.z = 0.0f;
    pObj->mState0.unk04 = 0;
    pObj->mState0.unk08 = 0;
    pObj->mState0.unk0C = 0;
    pObj->mState1.unk00 = 0;
    pObj->mState1.unk10.x = 0.0f;
    pObj->mState1.unk10.y = 0.0f;
    pObj->mState1.unk10.z = 0.0f;
    pObj->mState1.unk1C.x = 0.0f;
    pObj->mState1.unk1C.y = 0.0f;
    pObj->mState1.unk1C.z = 0.0f;
    pObj->mState1.unk28.x = 0.0f;
    pObj->mState1.unk28.y = 0.0f;
    pObj->mState1.unk28.z = 0.0f;
    pObj->mState1.unk04 = 0;
    pObj->mState1.unk08 = 0;
    pObj->mState1.unk0C = 0;
    pObj->unk1914 = 1;
    pObj->unk1970 = 0;
    pObj->unk1974 = 0;
    pObj->unk1978 = 0;
    pObj->unk191C = 0;
    if (pObj->unk198C != 0) {
        pObj->unk1994 = 0;
    } else {
        pObj->unk1994 = 1;
    }

    for (s32 i = 0; i < 3; i++) {
        void* p = ::operator new(0x1A8);
        if (p != NULL) {
            p = fn_801D1648(p, 0x3C);
        }
        pObj->unk19A4[i] = p;
    }
    void* p = ::operator new(0x1A8);
    if (p != NULL) {
        p = fn_801D1648(p, 0x3C);
    }
    pObj->unk19B0 = p;
    p = ::operator new(0x1A8);
    if (p != NULL) {
        p = fn_801D18C8(p, 0x3C);
    }
    pObj->unk19B4 = p;

    pObj->mList.count = 0;
    for (s32 i = 0; i < 120; i++) {
        pObj->mList.entries[i] = 0;
    }

    pObj->unk19E0 = 0;
    pObj->unk19E4 = 0x50;
    pObj->unk19EC[0] = 0;
    pObj->unk19EC[1] = 0;
    pObj->unk19EC[2] = 0;
}

/**
 * @brief Constructor
 */
Unk8020B904::Unk8020B904(s32 value) : unk198C(value) {
    fn_8020F120(this);
}

/**
 * @brief Calculates the layout, then reads both rows of pane positions
 *
 * @param pObj Object
 * @param pLayout Layout to read the panes from
 */
extern "C" void fn_8020F030(Unk8020B904* pObj, RPSysLayout* pLayout) {
    nw4r::math::VEC2 pos;

    pLayout->calc();

    for (s32 i = 0; i < 4; i++) {
        pos = fn_801D01F0(pLayout->findPane(lbl_803C35D8[i]));
        pObj->unk1920[i].x = pos.x;
        pObj->unk1920[i].y = pos.y;
        pObj->unk1920[i].z = -120.0f;
    }

    for (s32 i = 0; i < 4; i++) {
        pObj->unk1950[i] =
            fn_801D01F0(pLayout->findPane(lbl_803C35E8[i]));
    }
}

/**
 * @brief Stores the sub-objects and flags one of them by mode
 */
extern "C" void fn_8020EF88(Unk8020B904* pObj, nw4r::lyt::Pane* pPane0,
                            nw4r::lyt::Pane* pPane1, nw4r::lyt::Pane* pPane2) {
    pObj->mpPane197C = pPane0;
    pObj->mpPane1980 = pPane1;
    pObj->mpPane1984 = pPane2;

    pObj->mpPane197C->SetVisible(false);
    pObj->mpPane1980->SetVisible(false);
    pObj->mpPane1984->SetVisible(false);

    switch (pObj->unk1914) {
    case 0:
        pObj->mpPane197C->SetVisible(true);
        break;
    case 1:
        pObj->mpPane1980->SetVisible(true);
        break;
    case 2:
        pObj->mpPane1984->SetVisible(true);
        break;
    }
}

/**
 * @brief Advances the mode, flags the active sub-object and forwards
 *
 * @param pObj Object
 */
extern "C" void fn_8020EEA4(Unk8020B904* pObj) {
    int mode = pObj->unk1914;
    mode++;
    mode %= 3;
    pObj->unk1914 = mode;

    pObj->mpPane197C->SetVisible(false);
    pObj->mpPane1980->SetVisible(false);
    pObj->mpPane1984->SetVisible(false);

    switch (pObj->unk1914) {
    case 0:
        pObj->mpPane197C->SetVisible(true);
        break;
    case 1:
        pObj->mpPane1980->SetVisible(true);
        break;
    case 2:
        pObj->mpPane1984->SetVisible(true);
        break;
    }

    if (pObj->unk1978 != NULL) {
        fn_8020B368(pObj->unk1978, pObj->unk191C, pObj->unk1914);
    }
}

/**
 * @brief Reads the position of each pane of the two rows into the object
 *
 * @param pObj Object
 * @param pLayout Layout to read the panes from
 */
extern "C" void fn_8020EDBC(Unk8020B904* pObj, RPSysLayout* pLayout)
    __attribute__((never_inline)) {
    nw4r::math::VEC2 pos;

    for (s32 i = 0; i < 4; i++) {
        pos = fn_801D01F0(pLayout->findPane(lbl_803C35D8[i]));
        pObj->unk1920[i].x = pos.x;
        pObj->unk1920[i].y = pos.y;
        pObj->unk1920[i].z = -120.0f;
    }

    for (s32 i = 0; i < 4; i++) {
        pObj->unk1950[i] =
            fn_801D01F0(pLayout->findPane(lbl_803C35E8[i]));
    }
}

// TODO(fork): 99.73% registers: six instructions, the block-B flag constant and
// the block-B accumulator are one callee-saved register apart (retail r28/r29,
// ours swapped). The flag is a hoisted constant, so it is a compiler temporary,
// and a temporary is coloured before every named local: it takes the higher
// register whatever the two values are spelled as (earlier batches tried seven spellings,
// one sum per branch, and two loop forms; all compile to the same six).
// Declaring the flag outside the branch does not help either: the front end
// propagates it (mwcc_locals lists no flag at all), and a block-B sum of its own
// mirrors the pair to nine instructions (four sweeps, about 30 spellings).
/**
 * @brief Reseeds the sound handle and reads its three values
 *
 * @param pObj Object
 * @param arg Sound argument forwarded to the update helper
 */
extern "C" void fn_8020EB6C(Unk8020B904* pObj, s32 arg) {
    u16 valueA[0x40];
    u16 valueB[0x40];
    int sum;

    if (pObj->unk198C == 0) {
        pObj->unk1988 = fn_80209380();
    } else {
        if ((u32)(10.0f * RPUtlRandom::getF32()) == 9) {
            pObj->unk19E0 = 1;
        } else if (pObj->unk19E0 != 1) {
            pObj->unk19E0 = 0;
        }
        pObj->unk1988 = fn_80209320();
    }

    if (pObj->unk198C == 0) {
        fn_802096D4(pObj->unk1988, 0, valueA);
        sum = valueA[0];
        fn_802096D4(pObj->unk1988, 1, valueA);
        sum += valueA[0];
        fn_802096D4(pObj->unk1988, 2, valueA);
        sum += valueA[0];
        if (sum != 0) {
            pObj->mState0.unk00 = 1;
            pObj->mState0.unk04 = fn_802090F4(1);
            pObj->mState0.unk08 = fn_802090F4(0);
            pObj->mState0.unk0C = fn_802090F4(2);
        }
    } else {
        u8 flag = 1;
        pObj->mState0.unk00 = flag;
        pObj->mState0.unk04 = fn_802091B0(1);
        pObj->mState0.unk08 = fn_802091B0(0);
        pObj->mState0.unk0C = fn_802091B0(2);
        fn_802096D4(pObj->unk1988, 0, valueB);
        sum = valueB[0];
        fn_802096D4(pObj->unk1988, 1, valueB);
        sum += valueB[0];
        fn_802096D4(pObj->unk1988, 2, valueB);
        sum += valueB[0];
        if (sum != 0) {
            pObj->mState1.unk00 = flag;
            pObj->mState1.unk04 = fn_802090F4(1);
            pObj->mState1.unk08 = fn_802090F4(0);
            pObj->mState1.unk0C = fn_802090F4(2);
        }
    }

    if (pObj->unk198C != 0) {
        fn_802095D0(arg);
    }

    fn_8020E994(pObj);
}

/**
 * @brief Updates the object's mode-specific state
 *
 * @param pArg Object
 * @return Whether the object is still active
 */
extern "C" u32 fn_8020E994(void* pArg) {
    Unk8020B904* pObj = (Unk8020B904*)pArg;

    if (pObj->unk198C != 0 && fn_802095C8() == 0) {
        return 0;
    }
    if (pObj->unk198C != 0) {
        pObj->unk1988 = fn_80209350();
    }
    if (pObj->unk198C != 0) {
        u32 value = fn_8020B904(pObj);

        pObj->unk19E4 = value;
        if (pObj->unk19E0 != 0) {
            fn_8020B54C(pObj->unk1978, (s32)value, (s32)pObj->unk1990);
        } else {
            fn_8020B54C(pObj->unk1978, (s32)pObj->unk1990, 0xA);
        }
    }

    pObj->unk19E8 = fn_80209388(pObj->unk1988) != 0;

    s32 values[10];
    fn_802095E0(values, pObj->unk1988);
    pObj->unk19B8[0] = values[0];
    pObj->unk19B8[1] = values[1];
    pObj->unk19B8[2] = values[2];
    pObj->unk19B8[3] = values[3];
    pObj->unk19B8[4] = values[4];
    pObj->unk19B8[5] = values[5];
    pObj->unk19B8[6] = values[6];
    pObj->unk19B8[7] = values[7];
    pObj->unk19B8[8] = values[8];
    pObj->unk19B8[9] = values[9];
    pObj->unk191C = (void*)pObj->unk19B8[4];

    fn_8020B368(pObj->unk1978, (void*)pObj->unk19B8[4], pObj->unk1914);

    u8 buf[0xC4];
    fn_80208E64((s32)pObj->unk19B8[5], (s32)pObj->unk19B8[4] + 1,
                (s32)pObj->unk19B8[3], buf, 0x64, 4);
    fn_8020B68C(pObj->unk1978, buf);
    fn_8020B69C(pObj->unk1978, (s32)pObj->unk19B8[6]);

    fn_8020E800(pObj);

    if (pObj->unk198C == 0) {
        pObj->unk1990 = 0x50;
        if (pObj->mState0.unk00 == 1) {
            pObj->unk1990 = (u8)fn_8020943C(
                (u16)(pObj->mState0.unk04 + pObj->mState0.unk08 + pObj->mState0.unk0C));
        }
        fn_8020B634(pObj->unk1978, pObj->unk1990);
    }
    if (pObj->unk198C != 0) {
        fn_8020B340(pObj->unk1978);
        fn_8020B524(pObj->unk1978);
    }
    return 1;
}

/**
 * @brief Tests whether any of the three values is non-zero
 */
extern "C" bool fn_8020E918(Unk8020B904* pObj) {
    u16 value[0x40];

    fn_802096D4(pObj->unk1988, 0, value);
    int sum = value[0];

    fn_802096D4(pObj->unk1988, 1, value);
    sum += value[0];

    fn_802096D4(pObj->unk1988, 2, value);
    sum += value[0];

    return sum == 0;
}

/**
 * @brief Builds the three score tracks from the saved calendar dates
 *
 * @param pObj Object
 */
// @bug retail evaluates the month's day before the loop and drops it, running
// the same call again for every date; the source keeps both calls.
extern "C" void fn_8020E800(Unk8020B904* pObj) {
    u16 value[0x40];
    OSCalendarTime time;

    for (s32 i = 0; i < 3; i++) {
        fn_802096D4(pObj->unk1988, (u8)i, value);

        fn_80209294((s32)pObj->unk19B8[5],
                    (pObj->unk19B8[4] + (12 - i)) % 12 + 1);

        Unk8020B904Group* pGroup = &pObj->mGroupsA[i];

        pObj->unk19EC[i] = value[0];
        for (s32 j = 0; j < (s32)value[0]; j++) {
            fn_802095E0((s32*)&time, value[j * 2 + 1]);
            s32 mday = time.mday;

            pGroup->unk00 = 1;
            pGroup->unk04 = (u8)fn_80209294(
                (s32)pObj->unk19B8[5],
                (pObj->unk19B8[4] + (12 - i)) % 12 + 1);

            pGroup->rows[0].slots[mday - 1].unk04 = 1;
            pGroup->rows[0].slots[mday - 1].unk00 =
                (u8)fn_8020943C(value[j * 2 + 2]);
        }
    }

    fn_8020E58C((u8*)pObj);
}

// TODO(fork): 95.38% registers: the inner-loop condition, the second pass and
// the register map match; only one branch layout (the max test), the loop
// pointer setup order and one tail increment ordering differ.
/**
 * @brief Merges the three animation tracks into the output tracks
 *
 * @param pObj Object holding the input and output track arrays
 */
extern "C" void fn_8020E58C(u8* pObj) {
    s32 total = 0;
    s32 last = 0;
    u8* pSrc;
    u8* pDst;
    s32 limit = *(s32*)(pObj + 0x19EC);
    if (limit != 0) {
        if (limit < 4) {
            limit = 4;
        }
    } else {
        limit = 4;
    }
    pSrc = pObj + 0x68;
    pDst = pObj + 0x800;

    for (s32 i = 0; i < 3; i++) {
        u8* pS0 = pSrc + i * 0x288;
        u8* pD0 = pDst + i * 0x288;
        pD0[0] = 1;
        *(s32*)(pD0 + 0x4) = *(s32*)(pS0 + 0x4);

        s32 count = *(s32*)(pS0 + 0x4);
        for (s32 k = count; k >= 0; k -= 2) {
            s32 idx = k - 1;
            if (idx < 0) {
                idx = 0;
            }
            u8* pS = pS0 + k * 0x10;
            u8* pD = pD0 + k * 0x10;
            u8* q = pS0 + idx * 0x10;
            u8 fS = pS[0xC];
            s32 vS = *(s32*)(pS + 0x8);
            u8 fQ = q[0xC];
            s32 vQ = *(s32*)(q + 0x8);

            if (fS == 1 && fQ == 1) {
                s32 sum = vS + vQ;
                s32 half = sum / 2;
                if (total >= limit) {
                    pD[0xC] = 0;
                    u8* r = pD0 + idx * 0x10;
                    r[0xC] = 1;
                    if (last < half) {
                        if (vS >= vQ) {
                            vQ = vS;
                        }
                    } else if (vS < vQ) {
                        vQ = vS;
                    }
                    *(s32*)(r + 0x8) = vQ;
                }
                total += 2;
                last = *(s32*)(pD0 + idx * 0x10 + 0x8);
            } else if (fS == 1 && fQ == 0) {
                if (total >= limit) {
                    pD[0xC] = 0;
                    *(u8*)(pD0 + idx * 0x10 + 0xC) = 1;
                }
                last = vS;
                *(s32*)(pD0 + idx * 0x10 + 0x8) = vS;
                total += 1;
            } else if (fS == 0 && fQ == 1) {
                pD[0xC] = 0;
                u8* r = pD0 + idx * 0x10;
                last = vQ;
                r[0xC] = 1;
                *(s32*)(r + 0x8) = vQ;
            } else {
                pD[0xC] = 0;
                *(u8*)(pD0 + idx * 0x10 + 0xC) = 0;
            }
        }
    }

    s32 total2 = 0;
    s32 limit2 = limit;
    s32 limit3 = limit + 1;
    s32 i = 0;
    do {
        pDst[0] = 1;
        s32 count = *(s32*)(pSrc + 0x4);
        for (; count >= 0; count--) {
            u8* pS = pSrc + count * 0x10;
            u8* pD = pDst + count * 0x10;
            if (total2 >= limit2) {
                break;
            }
            if (pS[0xC] == 1) {
                pD[0xC] = 1;
                total2++;
                *(s32*)(pD + 0x8) = *(s32*)(pS + 0x8);
                s32 diff = *(s32*)(pSrc + 0x4) - count;
                s32 parity = diff % 2;
                if (total2 == limit2 && parity == 0 && count - 1 >= 0 &&
                    pS[-4] == 1) {
                    limit2 = limit3;
                }
            }
        }
        if (total2 < limit) {
            i++;
            pSrc += 0x288;
            pDst += 0x288;
        }
    } while (i < 3);
}

/**
 * @brief Splits a range over the tiling's elements
 *
 * @param pObj Object the range comes from
 * @param pElems Element array, its first element holds the count
 * @param mode Mode passed to fn_8020E324
 */
// TODO(fork): 92.14% registers: named double temporaries for the two fabs
// results aligned the FPRs; retail still loads unk1950[2].y twice and keeps the
// loop pointer, index, count and conversion constant one register apart.
extern "C" void fn_8020E464(Unk8020B904* pObj, Unk8020E464Elem* pElems,
                            int mode) {
    if (pElems->mUnk00 == 0) {
        return;
    }

    f32 out0;
    f32 out1;
    fn_8020E324(pObj, mode, &out0, &out1);

    f64 distance = __fabs(out1 - out0);
    f32 span = (f32)distance;
    distance = __fabs(pObj->unk1950[1].y - pObj->unk1950[2].y);
    f32 drop = (f32)distance;
    nw4r::math::VEC2 range(out0, pObj->unk1950[2].y);

    f32 scale = 60.0f;
    for (s32 i = 0; i < pElems->mUnk04; i++) {
        if (pElems[i].mUnk0C == 1) {
            f32* pOut = (f32*)(&pElems[i] + 1);

            f32 v0 = span * ((f32)i / (f32)pElems->mUnk04) + out0;
            f32 v1 = range.y + -drop * (f32)(pElems[i].mUnk08 - 0x14) / scale;
            pOut[0] = v0;
            pOut[1] = v1;
        }
    }
}

/**
 * @brief Updates the object's state value
 */
extern "C" void fn_8020E3F8(Unk8020B904* pObj) {
    pObj->unk1990 = 0x50;

    if (pObj->mState0.unk00 == 1) {
        pObj->unk1990 =
            (u8)fn_8020943C((u16)(pObj->mState0.unk0C + (pObj->mState0.unk04 + pObj->mState0.unk08)));
    }

    fn_8020B634(pObj->unk1978, pObj->unk1990);
}

/**
 * @brief Computes two values of the range's tiling for a mode
 *
 * @param pObj Object the range comes from
 * @param mode Which pair of the tiling to return
 * @param pOut0 First value out
 * @param pOut1 Second value out
 */
extern "C" void fn_8020E324(Unk8020B904* pObj, int mode, f32* pOut0,
                            f32* pOut1) {
    f32 v[5];
    v[0] = pObj->unk1950[2].x;

    f64 distance = __fabs(pObj->unk1950[3].x - v[0]);

    v[1] = v[0] + ((f32)distance) / 3.0f;
    v[2] = ((f32)distance) * lbl_804C22F0 + v[0];
    v[3] = v[0] + (2.0f * ((f32)distance)) / 3.0f;
    v[4] = v[0] + ((f32)distance);

    switch (mode) {
    case 0:
        *pOut0 = v[0];
        *pOut1 = v[1];
        break;
    case 1:
        *pOut0 = v[1];
        *pOut1 = v[3];
        break;
    case 2:
        *pOut0 = v[3];
        *pOut1 = v[4];
        break;
    case 3:
        *pOut0 = v[0];
        *pOut1 = v[2];
        break;
    case 4:
        *pOut0 = v[2];
        *pOut1 = v[4];
        break;
    case 5:
        *pOut0 = v[0];
        *pOut1 = v[4];
        break;
    }
}

// TODO(fork): 99.63% registers: the six inlined edge-point calls are ordered
// differently. The join removed the local center copy (retail reads
// unk1920[1] at every call) and took the file from 77.18% to 99.63%.
/**
 * @brief Computes the six interpolated edge points and advances the timelines
 *
 * @param pObj Object
 */
extern "C" void fn_8020DED4(Unk8020B904* pObj) {
    if (pObj->unk1914 == 0) {
        fn_8020E464(pObj, (Unk8020E464Elem*)&pObj->mGroupsA[0],
                    5);
    } else if (pObj->unk1914 == 1) {
        fn_8020E464(pObj, (Unk8020E464Elem*)&pObj->mGroupsB[0],
                    4);
        fn_8020E464(pObj, (Unk8020E464Elem*)&pObj->mGroupsB[1],
                    3);
    } else {
        fn_8020E464(pObj, (Unk8020E464Elem*)&pObj->mGroupsB[0],
                    2);
        fn_8020E464(pObj, (Unk8020E464Elem*)&pObj->mGroupsB[1],
                    1);
        fn_8020E464(pObj, (Unk8020E464Elem*)&pObj->mGroupsB[2],
                    0);
    }

    f32 rateA = (f32)pObj->mState0.unk04 / 1000.0f;
    f32 rateC = (f32)pObj->mState0.unk08 / 1000.0f;
    f32 rateD = (f32)pObj->mState0.unk0C / 1000.0f;

    pObj->mState0.unk10 =
        CalcEdgePoint(pObj->unk1920[0], pObj->unk1920[1], rateA);
    pObj->mState0.unk28 =
        CalcEdgePoint(pObj->unk1920[3], pObj->unk1920[1], rateD);
    pObj->mState0.unk1C =
        CalcEdgePoint(pObj->unk1920[2], pObj->unk1920[1], rateC);

    f32 rateA2 = (f32)pObj->mState1.unk04 / 1000.0f;
    f32 rateD2 = (f32)pObj->mState1.unk0C / 1000.0f;
    f32 rateC2 = (f32)pObj->mState1.unk08 / 1000.0f;

    pObj->mState1.unk10 =
        CalcEdgePoint(pObj->unk1920[0], pObj->unk1920[1], rateA2);
    pObj->mState1.unk28 =
        CalcEdgePoint(pObj->unk1920[3], pObj->unk1920[1], rateD2);
    pObj->mState1.unk1C =
        CalcEdgePoint(pObj->unk1920[2], pObj->unk1920[1], rateC2);

    fn_801D15E8(pObj->unk19B0);
    fn_801D1868(pObj->unk19B4);
    for (s32 i = 0; i < 3; i++) {
        fn_801D15E8(pObj->unk19A4[i]);
    }
}

// TODO(fork): 99.79% frame: every instruction agrees; the colour locals of the
// inlined helpers take other stack slots than retail's. Retail most likely
// scales the line colour with ScaleColor after the three points, as fn_8020CB74
// does, but MWCC leaves that nested call out of line here.
/**
 * @brief Draws the lines and the triangle of the object's track
 *
 * @param pObj Object to read
 * @param arg1 Alpha of the drawing
 */
extern "C" void fn_8020D6E0(Unk8020B904* pObj, u32 arg1) {
    fn_8020D40C(pObj, arg1);

    if (pObj->unk198C != 0 && pObj->mState1.unk00 == 1) {
        DrawTriangleLines(pObj, pObj->mState1, lbl_804C22C4, arg1);
    }

    if (pObj->unk198C != 0) {
        if (pObj->unk1994 != 1) {
            fn_8020BAAC(pObj, arg1);
            return;
        }

        EGG::DrawGX::BeginDrawPolygon(EGG::DrawGX::COLORCHAN_LIGHT);

        FillTriangle(pObj, pObj->mState0, arg1);
        DrawTriangleLines(pObj, pObj->mState0, lbl_804C22C0, arg1);
        return;
    }

    if (pObj->mState0.unk00 != 1) {
        return;
    }

    EGG::DrawGX::BeginDrawPolygon(EGG::DrawGX::COLORCHAN_LIGHT);

    FillTriangle(pObj, pObj->mState0, arg1);

    if (IsWaiting(pObj)) {
        DrawTriangleLines(pObj, pObj->mState0, lbl_804C22C0, arg1);
        return;
    }

    DrawTriangleLines(pObj, pObj->mState0, lbl_804C22C4, arg1);
}

/**
 * @brief Draws the lines between the object's flagged nodes
 *
 * @param pObj Object to read
 * @param arg1 Alpha of the lines
 */
extern "C" void fn_8020D40C(Unk8020B904* pObj, u32 arg1) {
    fn_8020CCA0(pObj, pObj->unk1914);

    Unk8020B904List* pList = &pObj->mList;
    s32 count = pList->count;
    s32 found = 0;
    s32 prev = 0;

    for (s32 i = count - 1; i >= 0; i--) {
        Unk8020B904Slot* pEntry = pList->entries[i];

        if (pEntry->unk04 != 1) {
            continue;
        }

        if (found == 1) {
            GXColor color;
            if (pObj->unk198C != 0 || IsWaiting(pObj)) {
                color = ScaleColor(lbl_804C22B0, arg1);
            } else {
                color = ScaleColor(lbl_804C22B4, arg1);
            }

            if (pObj->unk1994 != 0) {
                fn_8020C878(pObj, &pList->entries[i]->unk08,
                            &pList->entries[prev]->unk08, color, 16.0f, 0.0f,
                            0.0f);
            }
        } else if (found > 1) {
            if (pList->entries[prev]->unk04 == 1) {
                GXColor color = ScaleColor(lbl_804C22B4, arg1);

                fn_8020C878(pObj, &pList->entries[i]->unk08,
                            &pList->entries[prev]->unk08, color, 16.0f, 0.0f,
                            0.0f);
            }
        }

        prev = i;
        found++;
    }
}

/**
 * @brief Draws the icons of the object's flagged nodes
 *
 * @param pObj Object to read
 * @param arg1 Alpha of the icons
 */
extern "C" void fn_8020D0EC(Unk8020B904* pObj, u32 arg1) {
    fn_8020CCA0(pObj, pObj->unk1914);

    s32 count = pObj->mList.count;
    s32 found = 0;
    Unk8020B904List& list = pObj->mList;

    pObj->unk1974->BeginDrawQuadTexture(false);

    for (s32 i = count - 1; i >= 0; i--) {
        if (list.entries[i]->unk04 != 1) {
            continue;
        }

        if (found == 0) {
            s32 size;
            GXColor color;

            if (pObj->unk198C != 0 || IsWaiting(pObj)) {
                color = ScaleColor(lbl_804C22B8, arg1);
                size = 5;
            } else {
                color = ScaleColor(lbl_804C22BC, arg1);
                size = 3;
            }

            if (pObj->unk1994 != 0) {
                pObj->unk1974->DrawQuadTexture(
                    list.entries[i]->unk08 - size,
                    list.entries[i]->unk0C + size,
                    list.entries[i]->unk08 + size,
                    list.entries[i]->unk0C - size, pObj->unk1970,
                    color);
            }
        } else {
            GXColor color = ScaleColor(lbl_804C22BC, arg1);

            pObj->unk1974->DrawQuadTexture(
                list.entries[i]->unk08 - 3.0f,
                list.entries[i]->unk0C + 3.0f,
                list.entries[i]->unk08 + 3.0f,
                list.entries[i]->unk0C - 3.0f, pObj->unk1970, color);
        }

        found++;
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
                pObj->mList.entries[node] =
                    &pGroupC->rows[0].slots[i];
                node++;
            }
        }
    case 1:
        if (pGroupB->unk00 == 1) {
            count = pGroupB->unk04;
            total += count;
            for (s32 i = 0; i < count; i++) {
                pObj->mList.entries[node] =
                    &pGroupB->rows[0].slots[i];
                node++;
            }
        }
    case 0:
        if (pGroupA->unk00 == 1) {
            count = pGroupA->unk04;
            total += count;
            for (s32 i = 0; i < count; i++) {
                pObj->mList.entries[node] =
                    &pGroupA->rows[0].slots[i];
                node++;
            }
        }
        break;
    }

    pObj->mList.count = total;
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
extern "C" void fn_8020CB74(Unk8020B904* pObj, Unk8020B904State* pCopy,
                            GXColor color, u32 arg3) {
    Point2_8020B904 pointA;
    Point2_8020B904 pointB;
    Point2_8020B904 pointC;

    pointA.x = pCopy->unk10.x;
    pointA.y = pCopy->unk10.y;
    pointB.x = pCopy->unk28.x;
    pointB.y = pCopy->unk28.y;
    pointC.x = pCopy->unk1C.x;
    pointC.y = pCopy->unk1C.y;

    GXColor shade = ScaleColor(color, arg3);

    fn_8020C878(pObj, &pointA.x, &pointB.x, shade, 16.0f, 0.0f, 0.0f);
    fn_8020C878(pObj, &pointB.x, &pointC.x, shade, 16.0f, 0.0f, 0.0f);
    fn_8020C878(pObj, &pointC.x, &pointA.x, shade, 16.0f, 0.0f, 0.0f);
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
        if (pObj->unk1914 == 2) {
            offset = -4;
        } else if (pObj->unk1914 == 1) {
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
        if (pObj->unk1914 == 2) {
            offset = -4;
        } else if (pObj->unk1914 == 1) {
            offset = -2;
        } else {
            offset = 0;
        }

        EGG::DrawGX::DrawLine(points, 2, color, (u8)(arg4 + offset));
    }
}

/**
 * @brief Marks the first two slots flagged in the object's groups
 *
 * Scans the slots of the three groups from the last to the first and records
 * the index of the first flagged slot in unk1998 and of the second in
 * unk199C, with the group of the second in unk19A0.
 *
 * @param pObj Object to update
 */
extern "C" void fn_8020C78C(Unk8020B904* pObj) {
    fn_8020DED4(pObj);

    pObj->unk1998 = -1;
    pObj->unk199C = -1;
    pObj->unk19A0 = -1;

    s32 found = 0;

    for (s32 g = 0; g < 3; g++) {
        Unk8020B904Group* pGroup = &pObj->mGroupsA[g];

        for (s32 i = pGroup->unk04 - 1; i >= 0; i--) {
            if (pGroup->rows[0].slots[i].unk04 != 1) {
                continue;
            }

            if (found == 0 && pObj->unk1998 == -1) {
                pObj->unk1998 = i;
            } else if (found == 1 && pObj->unk199C == -1) {
                pObj->unk199C = i;
                break;
            }

            found++;
        }

        if (pObj->unk199C != -1) {
            pObj->unk19A0 = g;
            break;
        }
    }

    fn_8020C530(pObj);
    fn_8020C038(pObj);
}

// TODO(fork): 99.60% registers: retail holds the picked x in f6, its
// single-precision copy in f5 and the segment's low limit in f3; ours colours x
// first (f0) and the copy in f3, so those three stay swapped.
/**
 * @brief Registers the points of the segment of the track the object draws
 *
 * @param pObj Object to read
 */
extern "C" void fn_8020C530(Unk8020B904* pObj) {
    nw4r::math::VEC2 ref;

    f32* pBase = (f32*)((u8*)pObj + 0x800);

    if (pObj->unk199C == -1) {
        ref.x = pObj->unk1950[1].x;
        ref.y = pObj->unk1950[1].y;
    } else {
        f32* pSlot = (f32*)((u8*)pObj + 0x810 + pObj->unk19A0 * 0x288
                            + pObj->unk199C * 0x10);
        ref.x = pSlot[0];
        ref.y = pSlot[1];
    }

    f32* pEdge = pBase + 4 + pObj->unk1998 * 4;

    nw4r::math::VEC2 edge;
    edge.x = pEdge[0];
    edge.y = pEdge[1];

    const Point2_8020B904* pPoint = (const Point2_8020B904*)pEdge;
    f64 x = pObj->unk1998 != -1 ? pPoint->x : pObj->unk1950[1].x;

    ref.x = x;

    f32 top = pObj->unk1950[3].y;
    f32 bottom = pObj->unk1950[1].y;
    f32 span = (top - bottom) / 10.0f;

    nw4r::math::VEC2 ptLo;
    nw4r::math::VEC2 ptHi;
    nw4r::math::VEC2 ptEnd;

    SetSwing(ptLo, ptHi, x, ref.y + span, ref.y - span, span, top, bottom);

    s32 ret = fn_8021010C(pObj->unk19E0);
    s32 rem = (ret - 30) % 30;

    fn_801D1428(pObj->unk19B0, 0, ref);

    s32 count = (ret - 15) / 30;
    for (s32 i = 0; i < count; i++) {
        if (i % 2 == 0) {
            fn_801D1428(pObj->unk19B0, 15 + i * 30, ptLo);
        } else {
            fn_801D1428(pObj->unk19B0, 15 + i * 30, ptHi);
        }
    }

    ptEnd.x = edge.x;
    ptEnd.y = ref.y;

    fn_801D1428(pObj->unk19B0, ret - rem - 15, ptEnd);

    fn_801D1428(pObj->unk19B0, ret, edge);

    fn_801D141C(pObj->unk19B0);
}

/**
 * @brief Registers the points of the object's track over its whole duration
 *
 * @param pObj Object to read
 */
extern "C" void fn_8020C038(Unk8020B904* pObj) {
    Unk8020B904State copy;

    if (pObj->mState1.unk00 == 1) {
        copy = pObj->mState1;
    } else {
        copy.unk10 = (pObj->unk1920[0] + pObj->unk1920[1]) / 2.0f;
        copy.unk1C = (pObj->unk1920[2] + pObj->unk1920[1]) / 2.0f;
        copy.unk28 = (pObj->unk1920[3] + pObj->unk1920[1]) / 2.0f;
        copy.unk04 = 500;
        copy.unk08 = 500;
        copy.unk0C = 500;
    }

    s32 width = fn_8021010C(pObj->unk19E0);
    s32 len = width - 25;
    s32 rem = len % 50;

    fn_8020BD58(pObj, 0, 0, copy);

    for (s32 i = 0; i < (width - 25) / 50; i++) {
        s32 pos = 25 + i * 50;

        if (i % 2 == 0) {
            fn_8020BD58(pObj, pos, 200, copy);
            fn_801D16D4(pObj->unk19B4, pos, 255);
        } else {
            fn_8020BD58(pObj, pos, -300, copy);
            fn_801D16D4(pObj->unk19B4, pos, 100);
        }
    }

    fn_8020BD58(pObj, width - rem, -500, pObj->mState0);
    fn_8020BD58(pObj, width, 0, pObj->mState0);

    fn_801D16D4(pObj->unk19B4, width - rem, 0x64);
    fn_801D16D4(pObj->unk19B4, width, 0xFF);

    for (s32 i = 0; i < 3; i++) {
        fn_801D141C(pObj->unk19A4[i]);
    }

    fn_801D16C8(pObj->unk19B4);
}

/**
 * @brief Registers three interpolated points around the object's center point
 *
 * @param pObj Object to read
 * @param arg1 Value registered with every point
 * @param arg2 Fraction of the distance travelled
 * @param state Offsets added to the distance
 */
extern "C" void fn_8020BD58(Unk8020B904* pObj, s32 arg1, s32 arg2,
                            Unk8020B904State state) {
    Unk8020B904State copy;

    for (s32 i = 0; i < 3; i++) {
        if (arg2 + (&state.unk04)[i] < 0) {
            (&copy.unk04)[i] = 0;
        } else if (arg2 + (&state.unk04)[i] > 1100) {
            (&copy.unk04)[i] = 1100;
        } else {
            (&copy.unk04)[i] = arg2 + (&state.unk04)[i];
        }
    }

    CalcTriangle(pObj, copy, (f32)copy.unk08 / 1000.0f,
                 (f32)copy.unk0C / 1000.0f,
                 (f32)copy.unk04 / 1000.0f);

    for (s32 i = 0; i < 3; i++) {
        nw4r::math::VEC2 pos;
        pos.x = (&copy.unk10)[i].x;
        pos.y = (&copy.unk10)[i].y;

        fn_801D1428(pObj->unk19A4[i], arg1, pos);
    }
}

/**
 * @brief Draws the icon of the current position of the track
 *
 * @param pObj Object to read
 * @param arg1 Alpha of the icon
 */
extern "C" void fn_8020BC40(Unk8020B904* pObj, u8 arg1) {
    if (!fn_801D1408(pObj->unk19B0) || pObj->unk198C == 0 ||
        pObj->unk1994 == 1) {
        return;
    }

    GXColor color = ScaleColor(lbl_804C22B8, arg1);

    nw4r::math::VEC2 pos = fn_801D14AC(pObj->unk19B0);

    pObj->unk1974->BeginDrawQuadTexture(false);
    pObj->unk1974->DrawQuadTexture(pos.x - 5.0f, pos.y + 5.0f,
                                        pos.x + 5.0f, pos.y - 5.0f,
                                        pObj->unk1970, color);
}

/**
 * @brief Draws the current position of the track as a triangle and its bars
 *
 * @param pObj Object to read
 * @param arg1 Alpha of the overlay
 */
extern "C" void fn_8020BAAC(Unk8020B904* pObj, u32 arg1) {
    if (!fn_801D1408(pObj->unk19A4[0])) {
        return;
    }

    EGG::DrawGX::BeginDrawPolygon(EGG::DrawGX::COLORCHAN_LIGHT);

    nw4r::math::VEC3 points[3];

    for (s32 i = 0; i < 3; i++) {
        nw4r::math::VEC2 pos = fn_801D14AC(pObj->unk19A4[i]);

        fn_801D0164(pos, &points[i].x, -120.0f);
    }

    GXColor color = lbl_804C22C0;
    color.a = (u8)((f32)color.a *
                   ((f32)fn_801D174C(pObj->unk19B4) / 255.0f));

    EGG::DrawGX::DrawPolygon(points[0], points[2], points[1], color);

    Unk8020B904State copy;
    copy.unk10 = points[0];
    copy.unk1C = points[1];
    copy.unk28 = points[2];

    fn_8020CB74(pObj, &copy, color, arg1);
}

/**
 * @brief Returns a flag of the object
 */
extern "C" u8 fn_8020BAA4(Unk8020B904* pObj) {
    return pObj->unk19E8;
}

/**
 * @brief Picks the value the object aims at for the current round
 *
 * @param pObj Object to read
 * @return Target value, between 20 and 80
 */
extern "C" u32 fn_8020B904(Unk8020B904* pObj) {
    u32 rnd = (u32)(10.0f * RPUtlRandom::getF32());

    s32 value = (u8)fn_8020943C(
        (u16)(pObj->mState0.unk0C + (pObj->mState0.unk04 + pObj->mState0.unk08)));
    pObj->unk1990 = value;

    s32 base = value + (s32)rnd;

    s32 target = base + 5;
    if ((s32)rnd - 5 < 0) {
        target = base - 15;
    }

    if (target < 20) {
        value = 20;
        if (pObj->unk1990 == 20) {
            value = 30 + (u32)(5.0f * RPUtlRandom::getF32());
        }
        return value;
    }

    if (target > 80) {
        value = 80;
        if (pObj->unk1990 == 80) {
            value = 80 - (u32)(5.0f * RPUtlRandom::getF32());
            value -= 10;
        }
        return value;
    }

    return target;
}
