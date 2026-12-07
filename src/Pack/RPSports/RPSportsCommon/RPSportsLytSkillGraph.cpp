#include <types.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytPicture.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>

#include <Pack/RPGraphics/RPGrpRenderer.h>

#include <egg/gfxe.h>

#include <nw4r/math.h>

// Declarations of data defined in other units
extern "C" char* lbl_80387A48[4];

/**
 * @brief Object whose 0xB7 flag byte is toggled by fn_801EF944
 */
struct Unk801EF944_Obj {
    u8 mPad00[0xB7]; // at 0x0
    u8 field_0xB7;   // at 0xB7
};

/**
 * @brief Entry of the skill graph menu list
 */
struct RPSportsSkillEntry {
    RPSysLayout* pLayout;      // at 0x0
    u8 mPad04[0x4];            // at 0x4
    RPSysLytAnmObj* pAnm08;    // at 0x8
    u8 mPad0C[0x8];            // at 0xC
    union {
        nw4r::lyt::Pane* pPane14;   // at 0x14
        Unk801EF944_Obj* pObj14;    // at 0x14
    };
    nw4r::lyt::Pane* pPane18;  // at 0x18
    u8 mPad1C[0x8];            // at 0x1C
    union {
        nw4r::lyt::Pane* pPane24;   // at 0x24
        Unk801EF944_Obj* pObj24;    // at 0x24
    };
    union {
        nw4r::lyt::Pane* pPane28;   // at 0x28
        Unk801EF944_Obj* pObj28;    // at 0x28
    };
    void* mObj;                // at 0x2C
    s32 field_0x30;            // at 0x30
    u8 mPad34[0x200];          // at 0x34
    s32 field_0x234;           // at 0x234
    s32 field_0x238;           // at 0x238
    s32 field_0x23C;           // at 0x23C
    RPSysEffect* pEffect;      // at 0x240
    f32 field_0x244;           // at 0x244
    f32 field_0x248;           // at 0x248
    f32 field_0x24C;           // at 0x24C

    RPSportsSkillEntry(s32 index) {
        mObj = (void*)index;

        const char* pNames[4];
        pNames[0] = lbl_80387A48[0];
        pNames[1] = lbl_80387A48[1];
        pNames[2] = lbl_80387A48[2];
        pNames[3] = lbl_80387A48[3];

        pEffect = new RPSysEffect(pNames[index], 0, 0);
    }
};

/**
 * @brief Skill graph layout object
 */
struct RPSportsLytSkillGraph {
    void** ppVtbl;                    // at 0x0
    u8 mPad04[0x14];                  // at 0x4
    s32 field_0x18;                   // at 0x18
    u8 mPad1C[0x8];                   // at 0x1C
    RPSysLayout* pField24;            // at 0x24
    RPSysLytAnmObj* pField28;         // at 0x28
    u8 mPad2C[0x4];                   // at 0x2C
    RPSysLytAnmObj* pField30;         // at 0x30
    s32 field_0x34;                   // at 0x34
    s32 field_0x38;                   // at 0x38
    s32 field_0x3C;                   // at 0x3C
    u8 mPad40[0x4];                   // at 0x40
    nw4r::lyt::Pane* pField44;        // at 0x44
    u8 mPad48[0x8];                   // at 0x48
    nw4r::lyt::Pane* pField50;        // at 0x50
    nw4r::lyt::Pane* pField54;        // at 0x54
    nw4r::lyt::Pane* pField58;        // at 0x58
    nw4r::lyt::Pane* pField5C;        // at 0x5C
    u8 mPad60[0x4];                   // at 0x60
    nw4r::lyt::Pane* pField64[4];     // at 0x64
    u8 mPad74[0x10];                  // at 0x74
    s32 field_0x84;                   // at 0x84
    RPSportsSkillEntry* mEntries[4];  // at 0x88
    s32 field_0x98;                   // at 0x98
    s32 field_0x9C;                   // at 0x9C
    s32 field_0xA0;                   // at 0xA0
};

// Extern Functions
extern "C" void* lbl_804BF740;
extern "C" u8 lbl_80387A58[];

// sdata2 constants of this unit
extern "C" const f32 lbl_804C2028 = -1.0f;
extern "C" const f32 lbl_804C202C = 1.0f;
extern "C" const double lbl_804C2030 = 4503601774854144.0;

extern "C" void* fn_801F9390(void* pArg0, void* pArg1);
extern "C" f32 fn_801F8360(void* pArg0, s32 arg1);
extern "C" void fn_801F8268(void* pArg0, f32 arg1);
extern "C" u32 fn_801F9410(void* pObj);
extern "C" void fn_801EF228(RPSportsLytSkillGraph* pScene);
extern "C" void fn_801AF40C();
extern "C" RPSysKokeshiIcon* fn_801F84B8();
extern "C" void fn_801F18E8(void* pObj);
extern "C" void fn_801F1C2C(void* pObj);
extern "C" void fn_801F1CF0(void* pObj);
extern "C" void* lbl_803C2990;

/**
 * @brief Object initialized by fn_801F0CC0
 */
struct Unk801F0CC0 {
    RPSysLayout* pLayout;      // at 0x0
    RPSysLytAnmObj* pAnm04;    // at 0x4
    RPSysLytAnmObj* pAnm08;    // at 0x8
    RPSysLytAnmObj* pAnm0C;    // at 0xC
    nw4r::lyt::Pane* pPane10;  // at 0x10
    nw4r::lyt::Pane* pPane14;  // at 0x14
    nw4r::lyt::Pane* pPane18;  // at 0x18
    RPSysLytTextBox* pTb1C;    // at 0x1C
    RPSysLytTextBox* pTb20;    // at 0x20
    RPSysLytTextBox* pTb24;    // at 0x24
    RPSysLytTextBox* pTb28;    // at 0x28
    u32 playerIndex;          // at 0x2C
};

/**
 * @brief Initializes the layout and its panes
 *
 * @param pThis Object
 * @param pAccessor Layout resource accessor
 */
extern "C" void fn_801F0CC0(Unk801F0CC0* pThis, RPSysLytResAccessor* pAccessor) {
    const char* pBase = (const char*)lbl_80387A58;

    pThis->pLayout = RPSysLayout::create(NULL, pAccessor, pBase + 0xFB);
    pThis->pPane10 = pThis->pLayout->findPane(pBase + 0x10A);
    pThis->pPane14 = pThis->pLayout->findPane(pBase + 0x116);
    pThis->pPane18 = pThis->pLayout->findPane(pBase + 0x121);
    pThis->pAnm04 = pThis->pLayout->createAnmObj(NULL, pAccessor, pBase + 0x12E);
    pThis->pAnm08 = pThis->pLayout->createAnmObj(NULL, pAccessor, pBase + 0x147);
    pThis->pAnm0C = pThis->pLayout->createAnmObj(NULL, pAccessor, pBase + 0x160);
    pThis->pTb1C = pThis->pLayout->findTextBox(pBase + 0x179);
    pThis->pTb20 = pThis->pLayout->findTextBox(pBase + 0x183);
    pThis->pTb24 = pThis->pLayout->findTextBox(pBase + 0x18E);
    pThis->pTb28 = pThis->pLayout->findTextBox(pBase + 0x199);

    RPSysLytPicture* pPic1 = pThis->pLayout->findPicture(pBase + 0x1A4);
    RPSysLytPicture* pPic2 = pThis->pLayout->findPicture(pBase + 0x1B0);
    pPic1->applyPlayerColor(pThis->playerIndex);
    pPic2->applyPlayerColor(pThis->playerIndex);
}

/**
 * @brief Constructs the skill graph layout
 *
 * @param pThis Skill graph layout object
 */
extern "C" void* fn_801F1190(RPSportsLytSkillGraph* pThis) {
    fn_801F1CF0(pThis);
    pThis->ppVtbl = (void**)lbl_803C2990;
    pThis->field_0x84 = 0;

    s32 i = 3;
    do {
        pThis->mEntries[i] = new RPSportsSkillEntry(i);
    } while (--i >= 0);

    return pThis;
}

/**
 * @brief Resets the skill graph animation state
 *
 * @param pThis Skill graph layout object
 */
extern "C" void fn_801F0B24(RPSportsLytSkillGraph* pThis) {
    pThis->field_0x9C = 0x1E;
    pThis->field_0x84 = 4;

    s32 i = 3;
    do {
        RPSportsSkillEntry* pEntry = pThis->mEntries[i];
        pEntry->field_0x30 = 0;
        pEntry->field_0x234 = (s32)pEntry->mObj;
        pEntry->field_0x238 = 0;
        pEntry->field_0x23C = 0;
        pEntry->field_0x24C = 0.0f;
        pEntry->field_0x248 = 0.0f;
        pEntry->field_0x244 = 0.0f;

        pEntry->pLayout->unbindAllAnmObj();
        RPSysLayout::bindAnmObjToPane(pEntry->pAnm08, pEntry->pPane14, true);
        pEntry->pAnm08->restart();
        pEntry->pObj24->field_0xB7 = (u8)(pEntry->pObj24->field_0xB7 & 0xFE);
        pEntry->pObj28->field_0xB7 = (u8)((pEntry->pObj28->field_0xB7 & 0xFE) | 1);
        pEntry->pObj14->field_0xB7 = (u8)(pEntry->pObj14->field_0xB7 & 0xFE);
    } while (--i >= 0);

    pThis->pField24->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pThis->pField28, pThis->pField44, true);
    pThis->pField28->play(0);
    pThis->pField28->stop();

    RPSysLayout::bindAnmObjToPane(pThis->pField30, pThis->pField50, true);
    pThis->pField30->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pThis->pField30->play(0);
    pThis->pField30->stop();

    pThis->field_0x98 = fn_801F9410(lbl_804BF740);
    fn_801F1C2C(pThis);
    pThis->field_0x18 = 0;
    pThis->field_0xA0 = 0x3C;
}

/**
 * @brief Object driven by fn_801F133C
 */
struct Unk801F133C {
    u8 pad_00[0x28];          // at 0x0
    RPSysLytAnmObj* pAnm[3];  // at 0x28
    s32 index;                // at 0x34
    s32 field_0x38;           // at 0x38
    s32 field_0x3C;           // at 0x3C
};

/**
 * @brief Animates the object for the given mode
 *
 * @param pThis Object
 * @param mode Animation mode (0 to 2)
 */
extern "C" void fn_801F133C(Unk801F133C* pThis, s32 mode) {
    switch (mode) {
    case 1:
        if (pThis->field_0x3C != 0) {
            pThis->pAnm[1]->play((s16)pThis->pAnm[pThis->index]->getFrame());
            pThis->pAnm[1]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
            pThis->pAnm[1]->setRate(lbl_804C2028);
        } else {
            pThis->pAnm[1]->restart();
        }
        break;
    case 0:
        if (pThis->field_0x3C != 0) {
            pThis->pAnm[0]->play((s16)pThis->pAnm[pThis->index]->getFrame());
            pThis->pAnm[0]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
            pThis->pAnm[0]->setRate(lbl_804C202C);
        } else {
            pThis->pAnm[0]->restart();
        }
        break;
    case 2:
        pThis->pAnm[2]->restart();
        break;
    }
    pThis->index = mode;
}

/**
 * @brief Applies a value to one skill entry
 *
 * @param pThis Skill graph layout object
 * @param index Entry index
 * @param value Value to apply
 */
extern "C" void fn_801EF944(RPSportsLytSkillGraph* pThis, s32 index, f32 value) {
    RPSportsSkillEntry* pEntry = pThis->mEntries[index];
    void* pObj = fn_801F9390(lbl_804BF740, pEntry->mObj);
    f32 current = fn_801F8360(pObj, 0);

    pEntry->field_0x30 = (s32)value - (s32)current;

    pObj = fn_801F9390(lbl_804BF740, pEntry->mObj);
    fn_801F8268(pObj, value);

    pEntry->pObj24->field_0xB7 = (u8)((pEntry->pObj24->field_0xB7 & 0xFE) | 1);
    pEntry->pObj28->field_0xB7 = (u8)(pEntry->pObj28->field_0xB7 & 0xFE);
    pEntry->pObj14->field_0xB7 = (u8)((pEntry->pObj14->field_0xB7 & 0xFE) | 1);
}

/**
 * @brief Selects the skill entry at the given index
 */
extern "C" void fn_801EFA00(RPSportsLytSkillGraph* pThis, s32 index) {
    void* pResult = fn_801F9390(lbl_804BF740, pThis->mEntries[index]->mObj);

    fn_801F8360(pResult, 0);
}

/**
 * @brief Draws a quad along the segment from rPos1 to rPos2
 *
 * @param rPos1 Segment start
 * @param rPos2 Segment end
 * @param pColor Quad color
 * @param arg1 First width parameter
 * @param arg2 Second width parameter
 */
// TODO(fork): 93.74% layout: retail spills FSqrt's 0.0f arm to a stack temp,
// which moves `dir` from 0x28 to 0x18; registers and schedule now match
extern "C" void fn_801EF2F0(const nw4r::math::VEC2& rPos1, const nw4r::math::VEC2& rPos2,
                            const GXColor* pColor, f32 arg1, f32 arg2) {
    EGG::DrawGX::BeginDrawQuad(EGG::DrawGX::COLORCHAN_COLOR,
                               EGG::DrawGX::ZMODE_ALWAYS,
                               EGG::DrawGX::BLEND_NORMAL, false, false);

    nw4r::math::VEC2 dir(rPos2.x - rPos1.x, rPos2.y - rPos1.y);
    nw4r::math::VEC2 mid((rPos1.x + rPos2.x) * 0.5f, (rPos1.y + rPos2.y) * 0.5f);
    f32 length = nw4r::math::VEC2Len(&dir);

    if (length > 0.0f) {
        f32 scale2 = (arg1 + arg2) / length;
        f32 scale1 = (length + arg2) / length;
        nw4r::math::VEC2 scaledDir(dir.x * scale1, dir.y * scale1);
        nw4r::math::VEC2 scaledPerp(-dir.y * scale2, dir.x * scale2);
        nw4r::math::MTX34 mtx(scaledDir.x, scaledPerp.x, 0.0f, mid.x,
                              scaledDir.y, scaledPerp.y, 0.0f, mid.y,
                              0.0f, 0.0f, 1.0f, 0.0f);

        EGG::DrawGX::DrawDLWorld(EGG::DrawGX::DL_QUAD, mtx, *pColor);
    }
}

// TODO(fork): 38.53% big: frame/register allocation and load scheduling differ throughout
/**
 * @brief Draws the skill graph polyline for one entry
 *
 * @param pEntry Skill entry
 * @param pColor Line color
 * @param count Number of points
 * @param x0 Origin x
 * @param y0 Origin y
 * @param dx Horizontal span
 * @param dy Vertical scale
 */
extern "C" void fn_801EF4B8(RPSportsSkillEntry* pEntry, const GXColor* pColor, s32 count,
                            f32 x0, f32 y0, f32 dx, f32 dy) {
    void* pObj = fn_801F9390(lbl_804BF740, pEntry->mObj);

    GXColor color;
    color.r = pColor->r;
    color.g = pColor->g;
    color.b = pColor->b;
    color.a = (u8)(127.0f * (f32)pColor->a / 255.0f);

    nw4r::math::VEC2 prev(x0, y0 + dy * fn_801F8360(pObj, count - 1) / 1000.0f);
    nw4r::math::VEC2 cur;

    for (s32 i = 1; i <= count - 1; i++) {
        cur.x = x0 + dx * (f32)i / (f32)(count - 1);
        cur.y = y0 + dy * fn_801F8360(pObj, count - 1 - i) / 1000.0f;

        nw4r::math::VEC3 pts[2];
        pts[0].x = prev.x + 0.5f;
        pts[0].y = prev.y + 0.5f;
        pts[0].z = 0.0f;
        pts[1].x = cur.x + 0.5f;
        pts[1].y = cur.y + 0.5f;
        pts[1].z = 0.0f;
        EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR, EGG::DrawGX::ZMODE_ALWAYS);
        EGG::DrawGX::DrawLine(pts, 2, color, 12);

        pts[0].x = prev.x + 0.5f;
        pts[0].y = prev.y - 0.5f;
        pts[0].z = 0.0f;
        pts[1].x = cur.x + 0.5f;
        pts[1].y = cur.y - 0.5f;
        pts[1].z = 0.0f;
        EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR, EGG::DrawGX::ZMODE_ALWAYS);
        EGG::DrawGX::DrawLine(pts, 2, color, 12);

        pts[0].x = prev.x - 0.5f;
        pts[0].y = prev.y - 0.5f;
        pts[0].z = 0.0f;
        pts[1].x = cur.x - 0.5f;
        pts[1].y = cur.y - 0.5f;
        pts[1].z = 0.0f;
        EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR, EGG::DrawGX::ZMODE_ALWAYS);
        EGG::DrawGX::DrawLine(pts, 2, color, 12);

        pts[0].x = prev.x - 0.5f;
        pts[0].y = prev.y + 0.5f;
        pts[0].z = 0.0f;
        pts[1].x = cur.x - 0.5f;
        pts[1].y = cur.y + 0.5f;
        pts[1].z = 0.0f;
        EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR, EGG::DrawGX::ZMODE_ALWAYS);
        EGG::DrawGX::DrawLine(pts, 2, color, 12);

        prev = cur;
    }

    for (s32 j = 0; j <= count - 1; j++) {
        cur.x = x0 + dx * (f32)j / (f32)(count - 1);
        cur.y = y0 + dy * fn_801F8360(pObj, count - 1 - j) / 1000.0f;

        fn_801EF2F0(prev, cur, pColor, 2.0f, 0.0f);

        prev = cur;
    }
}

/**
 * @brief Assigns display delays to the entries matching each index
 *
 * @param pThis Skill graph layout object
 */
// TODO(fork): 86.77% registers: callee-saved allocation is rotated
// (delay/i/j/current take r28/r27/r26/r24, retail r27/r28/r29/r26)
extern "C" void fn_801EFA3C(RPSportsLytSkillGraph* pThis) {
    pThis->field_0x18 = 0;
    pThis->field_0x84 |= 1;
    pThis->field_0xA0 = 0x3C;

    fn_801EF228(pThis);

    s32 delay = 0x3C;
    s32 i = 0;
    do {
        s32 j = 0;
        do {
            RPSportsSkillEntry* pEntry = pThis->mEntries[j];
            if (i == pEntry->field_0x234) {
                fn_801F9390(lbl_804BF740, pEntry->mObj);
                s32 current = (s32)fn_801F8360(fn_801F9390(lbl_804BF740, pEntry->mObj), 0);
                s32 diff = (s32)fn_801F8360(fn_801F9390(lbl_804BF740, pEntry->mObj), 0) - pEntry->field_0x30;
                bool updated;

                if ((current >= 1000) != (diff >= 1000)) {
                    pEntry->field_0x238 = delay;
                    if (current >= 1000) {
                        pEntry->field_0x23C = 1;
                    }
                    updated = true;
                } else {
                    pEntry->field_0x238 = 0;
                    updated = false;
                }

                if (updated) {
                    delay += 0x3C;
                }
            }
        } while (++j < pThis->field_0x98);
    } while (++i < pThis->field_0x98);
}

