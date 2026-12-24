#include <types.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytBounding.h>
#include <Pack/RPKernel/RPSysLytPicture.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPKernel/RPSysController.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

#include <Pack/RPGraphics/RPGrpRenderer.h>

#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>

#include <egg/gfxe.h>

#include <nw4r/math.h>

// Declarations of data defined in other units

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
    RPSysLayout* pLayout;        // at 0x0
    RPSysLytAnmObj* pAnm04;      // at 0x4
    RPSysLytAnmObj* pAnm08;      // at 0x8
    RPSysLytAnmObj* pAnm0C;      // at 0xC
    nw4r::lyt::Pane* pPane10;    // at 0x10
    union {
        nw4r::lyt::Pane* pPane14;   // at 0x14
        Unk801EF944_Obj* pObj14;    // at 0x14
    };
    nw4r::lyt::Pane* pPane18;    // at 0x18
    RPSysLytTextBox* pTb1C;      // at 0x1C
    RPSysLytTextBox* pTb20;      // at 0x20
    union {
        RPSysLytTextBox* pTb24;     // at 0x24
        Unk801EF944_Obj* pObj24;    // at 0x24
    };
    union {
        RPSysLytTextBox* pTb28;     // at 0x28
        Unk801EF944_Obj* pObj28;    // at 0x28
    };
    void* mObj;                  // at 0x2C
    s32 field_0x30;              // at 0x30
    wchar_t mBuffer34[0x80];     // at 0x34
    wchar_t mBuffer134[0x80];    // at 0x134
    s32 field_0x234;             // at 0x234
    s32 field_0x238;             // at 0x238
    s32 field_0x23C;             // at 0x23C
    RPSysEffect* pEffect;        // at 0x240
    nw4r::math::VEC3 mEffectPos; // at 0x244

    RPSportsSkillEntry(s32 index) {
        mObj = (void*)index;

        const char* pNames[4] = {
            "Scm_skillgraph_blue",
            "Scm_skillgraph_red",
            "Scm_skillgraph_green",
            "Scm_skillgraph_yellow",
        };

        pEffect = new RPSysEffect(pNames[(s32)mObj], 0, 0);
    }

    // Returns the entry to its hidden, zero-score state
    void Reset() {
        field_0x30 = 0;
        field_0x234 = (s32)mObj;
        field_0x238 = 0;
        field_0x23C = 0;
        mEffectPos.z = 0.0f;
        mEffectPos.y = 0.0f;
        mEffectPos.x = 0.0f;

        pLayout->unbindAllAnmObj();
        RPSysLayout::bindAnmObjToPane(pAnm08, pPane14, true);
        pAnm08->restart();
        pObj24->field_0xB7 = (u8)(pObj24->field_0xB7 & 0xFE);
        pObj28->field_0xB7 = (u8)((pObj28->field_0xB7 & 0xFE) | 1);
        pObj14->field_0xB7 = (u8)(pObj14->field_0xB7 & 0xFE);
    }
};

/**
 * @brief Skill graph layout object
 */
struct RPSportsLytSkillGraph {
    void** ppVtbl;                    // at 0x0
    u8 mPad04[0x14];                  // at 0x4
    s32 field_0x18;                   // at 0x18
    u8 mPad1C[0x4];                   // at 0x1C
    RPSysMessage* pMessage;           // at 0x20
    RPSysLayout* pField24;            // at 0x24
    RPSysLytAnmObj* pField28;         // at 0x28
    RPSysLytAnmObj* pField2C;         // at 0x2C
    RPSysLytAnmObj* pField30[5];      // at 0x30
    nw4r::lyt::Pane* pField44;        // at 0x44
    nw4r::lyt::Pane* pField48;        // at 0x48
    nw4r::lyt::Pane* pField4C;        // at 0x4C
    nw4r::lyt::Pane* pField50;        // at 0x50
    nw4r::lyt::Pane* pField54;        // at 0x54
    nw4r::lyt::Pane* pField58;        // at 0x58
    nw4r::lyt::Pane* pField5C;        // at 0x5C
    nw4r::lyt::Pane* pField60;        // at 0x60
    nw4r::lyt::Pane* pField64[4];     // at 0x64
    RPSysLytTextBox* pField74;        // at 0x74
    RPSysLytTextBox* pField78;        // at 0x78
    RPSysLytTextBox* pField7C;        // at 0x7C
    RPSysLytTextBox* pField80;        // at 0x80
    s32 field_0x84;                   // at 0x84
    RPSportsSkillEntry* mEntries[4];  // at 0x88
    s32 field_0x98;                   // at 0x98
    s32 field_0x9C;                   // at 0x9C
    s32 field_0xA0;                   // at 0xA0

    bool IsDelayDone() const {
        s32 i = 0;
        do {
            if (mEntries[i]->field_0x238 > 0) {
                return false;
            }
        } while (++i < field_0x98);
        return true;
    }
};

// Extern Functions
extern "C" void* lbl_804BF740;
extern "C" RPSportsBaseScene* lbl_804BF730;
extern "C" u8 lbl_80387A58[];
extern "C" char lbl_80387DE0[];

// sdata2 constants of this unit
extern "C" const f32 lbl_804C2028 = -1.0f;
extern "C" const f32 lbl_804C202C = 1.0f;
extern "C" const double lbl_804C2030 = 4503601774854144.0;

extern "C" void* fn_801F9390(void* pArg0, void* pArg1);
extern "C" f32 fn_801F8360(void* pArg0, s32 arg1);
extern "C" void fn_801F8268(void* pArg0, f32 arg1);
extern "C" u32 fn_801F9410(void* pObj);
extern "C" const wchar_t* fn_801F938C(void* pArg0, f32 arg1);
extern "C" const wchar_t* fn_801F84C0(void* pArg0);
extern "C" u8* fn_801F8534(void* pArg0);
extern "C" void fn_801EF228(RPSportsLytSkillGraph* pScene);
extern "C" void fn_801F18FC(RPSportsLytSkillGraph* pObj, const EGG::Vector2f* pPos, s32 arg);
extern "C" void fn_801AF40C();
extern "C" RPSysKokeshiIcon* fn_801F84B8(void* pObj);
extern "C" void fn_801F18E8(void* pObj);
extern "C" void fn_801F1C2C(void* pObj);
extern "C" void fn_801F1CF0(void* pObj);
extern "C" u8 lbl_803C2990[];

// Byte constants of this unit's .sdata2 pool
extern "C" u8 lbl_804C1FC8;
extern "C" u8 lbl_804C1FC9;
extern "C" u8 lbl_804C1FCA;
extern "C" u8 lbl_804C1FCC;
extern "C" u8 lbl_804C1FCD;
extern "C" u8 lbl_804C1FCE;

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
 * @param pMessage Message holder
 */
extern "C" void fn_801F0CC0(Unk801F0CC0* pThis, RPSysLytResAccessor* pAccessor,
                            RPSysMessage* pMessage) {
    (void)pMessage;
    const char* pBase = "Scm_skillgraph_blue";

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
 * @brief Node created by fn_801F0E00
 */
struct Unk801F0E00Node { // fabricated: constructed by fn_801F17D4
    u8 pad_00[0x10];              // at 0x0
    Unk801F0E00Node* field_0x10;  // at 0x10
    Unk801F0E00Node* field_0x14;  // at 0x14
};

/**
 * @brief Arguments of the node constructor
 */
struct Unk801F0E00NodeInfo { // fabricated: read by fn_801F17D4
    s32 field_0x00;                 // at 0x0
    RPSysLayout* pLayout;          // at 0x4
    RPSysLytResAccessor* pAccessor; // at 0x8
    const char* pPaneName;         // at 0xC
    const char* pBoundingName;     // at 0x10
    const char* pAnmNameA;         // at 0x14
    const char* pAnmNameB;         // at 0x18
    const char* pAnmNameC;         // at 0x1C
};

extern "C" void* fn_801F17D4(void* pMem, void* pInfo);
extern "C" void fn_801F1CB0(void* pList, void* pNode);
extern "C" void fn_801F1CDC(void* pList, void* pArg);

/**
 * @brief Creates the skill graph layout, panes, text and list nodes
 *
 * @param pThis Skill graph layout object
 * @param pArchive Archive holding the layout resources
 * @param pMessage Message holder
 */
extern "C" void fn_801F0E00(RPSportsLytSkillGraph* pThis, EGG::Archive* pArchive,
                            RPSysMessage* pMessage) {
    pThis->pMessage = pMessage;
    Unk801F0E00Node* pNodeA;
    Unk801F0E00Node* pNodeB;

    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    const char* pBase = (const char*)lbl_80387A58;
    void* pFile = RPSysResourceManager::GetFileFromArchive(pArchive, pBase + 0x1BC,
                                                           NULL);
    pAccessor->mountArchive(pFile, NULL);

    pThis->pField24 = RPSysLayout::create(NULL, pAccessor, pBase + 0x1C6);
    pThis->pField28 = pThis->pField24->createAnmObj(NULL, pAccessor, pBase + 0x1D5);
    pThis->pField2C = pThis->pField24->createAnmObj(NULL, pAccessor, pBase + 0x1EF);
    pThis->pField30[0] = pThis->pField24->createAnmObj(NULL, pAccessor, pBase + 0x20A);
    pThis->pField30[1] = pThis->pField24->createAnmObj(NULL, pAccessor, pBase + 0x225);
    pThis->pField30[2] = pThis->pField24->createAnmObj(NULL, pAccessor, pBase + 0x23D);
    pThis->pField30[3] = pThis->pField24->createAnmObj(NULL, pAccessor, pBase + 0x255);
    pThis->pField30[4] = pThis->pField24->createAnmObj(NULL, pAccessor, pBase + 0x26D);

    pThis->pField44 = pThis->pField24->findPane(pBase + 0x285);
    pThis->pField48 = pThis->pField24->findPane(pBase + 0x290);
    pThis->pField4C = pThis->pField24->findPane(pBase + 0x29C);
    pThis->pField50 = pThis->pField24->findPane(pBase + 0x2A8);
    pThis->pField54 = pThis->pField24->findPane(pBase + 0x2B4);
    pThis->pField58 = pThis->pField24->findPane(pBase + 0x2BC);
    pThis->pField5C = pThis->pField24->findPane(pBase + 0x2C4);
    pThis->pField60 = pThis->pField24->findPane(pBase + 0x10A);
    pThis->pField64[0] = pThis->pField24->findPane(pBase + 0x2CC);
    pThis->pField64[1] = pThis->pField24->findPane(pBase + 0x2D4);
    pThis->pField64[2] = pThis->pField24->findPane(pBase + 0x2DC);
    pThis->pField64[3] = pThis->pField24->findPane(pBase + 0x2E4);

    pThis->pField74 = pThis->pField24->findTextBox(pBase + 0x2EC);
    pThis->pField78 = pThis->pField24->findTextBox(pBase + 0x2F7);
    pThis->pField7C = pThis->pField24->findTextBox(pBase + 0x300);
    pThis->pField80 = pThis->pField24->findTextBox(pBase + 0x30C);

    pThis->pField74->setMessage(pThis->pMessage, 0x733C, 0, 0);
    pThis->pField78->setMessage(pThis->pMessage, 0x733D, 0, 0);
    pThis->pField7C->setMessage(pThis->pMessage, 0x733E, 0, 0);
    pThis->pField80->setMessage(pThis->pMessage, 0x733F, 0, 0);

    s32 i = 3;
    do {
        fn_801F0CC0((Unk801F0CC0*)pThis->mEntries[i], pAccessor, pThis->pMessage);
    } while (--i >= 0);

    Unk801F0E00NodeInfo info = {};
    info.field_0x00 = 0;
    info.pLayout = pThis->pField24;
    info.pAccessor = pAccessor;
    info.pPaneName = (const char*)lbl_80387A58 + 0x318;
    info.pBoundingName = (const char*)lbl_80387A58 + 0x324;
    info.pAnmNameA = (const char*)lbl_80387A58 + 0x330;
    info.pAnmNameC = (const char*)lbl_80387A58 + 0x34F;

    pNodeA = (Unk801F0E00Node*)::operator new(0x44);
    if (pNodeA != NULL) {
        pNodeA = (Unk801F0E00Node*)fn_801F17D4(pNodeA, &info);
    }

    info.field_0x00 = 1;
    info.pPaneName = (const char*)lbl_80387A58 + 0x36C;
    info.pBoundingName = (const char*)lbl_80387A58 + 0x378;

    pNodeB = (Unk801F0E00Node*)::operator new(0x44);
    if (pNodeB != NULL) {
        pNodeB = (Unk801F0E00Node*)fn_801F17D4(pNodeB, &info);
    }

    pNodeA->field_0x10 = pNodeB;
    pNodeB->field_0x14 = pNodeA;
    fn_801F1CB0(pThis, pNodeB);
    fn_801F1CB0(pThis, pNodeA);
    fn_801F1CDC(pThis, pArchive);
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
        pThis->mEntries[i]->Reset();
    } while (--i >= 0);

    pThis->pField24->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pThis->pField28, pThis->pField44, true);
    pThis->pField28->play(0);
    pThis->pField28->stop();

    RPSysLayout::bindAnmObjToPane(pThis->pField30[0], pThis->pField50, true);
    pThis->pField30[0]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pThis->pField30[0]->play(0);
    pThis->pField30[0]->stop();

    pThis->field_0x98 = fn_801F9410(lbl_804BF740);
    fn_801F1C2C(pThis);
    pThis->field_0x18 = 0;
    pThis->field_0xA0 = 0x3C;
}

/**
 * @brief Object tested by fn_801F125C (fabricated)
 */
struct Unk801F125CObj {
    u32 mUnk00;               // at 0x0
    RPSysLayout* mpLayout;    // at 0x4
    nw4r::lyt::Pane* mpPane;  // at 0x8
    RPSysLytBounding* mpBounding; // at 0xC
    u8 pad10[0x38 - 0x10];    // at 0x10
    s32 mUnk38;               // at 0x38
};

// TODO(fork): 96.25% scheduling: the cursor position copy loads both floats
// before storing instead of loading and storing each in turn.
/**
 * @brief Tests whether the cursor position selects this skill graph object
 *
 * @param pObj Object
 * @param pPos Cursor position
 * @param active Whether the cursor is active
 * @return Whether the position is inside this object's bounds
 */
extern "C" s32 fn_801F125C(Unk801F125CObj* pObj,
                           const nw4r::math::_VEC2* pPos, s32 active) {
    if (active != 0) {
        EGG::Vector2f pos;
        pos.x = pPos->x;
        pos.y = pPos->y;

        s32 result = pObj->mpLayout->isInsideBounding(pObj->mpBounding, pos);
        if (result != 0 && pObj->mUnk38 == 0) {
            const char* pName = lbl_80387DE0;
            RPSndAudioMgr::instance()->startSystemSe(pName);
            RPSysCoreController::getActiveController()->rumble(
                RPSysCoreController::ERumblePattern_Cursor);
        }
        pObj->mUnk38 = result;
    } else {
        pObj->mUnk38 = 0;
    }

    return pObj->mUnk38;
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
// TODO(fork): 95.13% layout: retail's sqrt clamp keeps its floor in a stack
// temp at 0x28, so mid/dir sit 8 bytes lower than ours; the m2/m3 store order
// also differs
extern "C" void fn_801EF2F0(const nw4r::math::VEC2& rPos1, const nw4r::math::VEC2& rPos2,
                            GXColor color, f32 arg1, f32 arg2) DECOMP_DONT_INLINE {
    EGG::DrawGX::BeginDrawQuad(EGG::DrawGX::COLORCHAN_COLOR,
                               EGG::DrawGX::ZMODE_ALWAYS,
                               EGG::DrawGX::BLEND_NORMAL, false, false);

    nw4r::math::VEC2 mid;
    mid.x = (rPos1.x + rPos2.x) * 0.5f;
    mid.y = (rPos1.y + rPos2.y) * 0.5f;
    nw4r::math::VEC2 dir;
    dir.x = rPos2.x - rPos1.x;
    dir.y = rPos2.y - rPos1.y;
    f32 sq = dir.x * dir.x + dir.y * dir.y;
    f32 zero = 0.0f;
    f32 length = sq <= zero ? zero : sq * nw4r::math::FrSqrt(sq);

    if (length > 0.0f) {
        f32 scale2 = (arg1 + arg2) / length;
        f32 scale1 = (length + arg2) / length;
        nw4r::math::VEC2 scaledDir;
        scaledDir.x = dir.x * scale1;
        scaledDir.y = dir.y * scale1;
        nw4r::math::VEC2 scaledPerp;
        scaledPerp.x = -dir.y * scale2;
        scaledPerp.y = dir.x * scale2;
        nw4r::math::MTX34 mtx(scaledDir.x, scaledPerp.x, 0.0f, mid.x,
                              scaledDir.y, scaledPerp.y, 0.0f, mid.y,
                              0.0f, 0.0f, 1.0f, 0.0f);

        EGG::DrawGX::DrawDLWorld(EGG::DrawGX::DL_QUAD, mtx, color);
    }
}

/**
 * @brief Draws one offset line segment of the skill graph
 *
 * @param rPrev Previous point
 * @param rCur Current point
 * @param color Line color
 * @param offX Horizontal offset
 * @param offY Vertical offset
 */
static inline void RPSportsDrawSegment(const nw4r::math::VEC2& rPrev,
                                       const nw4r::math::VEC2& rCur,
                                       GXColor color, f32 offX, f32 offY) {
    EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR, EGG::DrawGX::ZMODE_ALWAYS);

    nw4r::math::VEC3 pts[2];
    pts[0].x = rPrev.x + offX;
    pts[0].y = rPrev.y + offY;
    pts[0].z = 0.0f;
    pts[1].x = rCur.x + offX;
    pts[1].y = rCur.y + offY;
    pts[1].z = 0.0f;

    EGG::DrawGX::DrawLine(pts, 2, color, 12);
}

// TODO(fork): 99.02% registers: the two loop counters' initial 0 lands in a scratch
// register (r0/r3) where retail puts it in the counter's home register (r25/r26)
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
extern "C" void fn_801EF4B8(RPSportsSkillEntry* pEntry, GXColor color, s32 count,
                            f32 x0, f32 y0, f32 dx, f32 dy) {
    void* pObj = fn_801F9390(lbl_804BF740, pEntry->mObj);

    GXColor lineColor;
    lineColor.r = color.r;
    lineColor.g = color.g;
    lineColor.b = color.b;
    lineColor.a = (u8)(127.0f * (f32)color.a / 255.0f);

    s32 j, i = 0;
    nw4r::math::VEC2 prev;
    prev.x = x0 + dx * (f32)i / (f32)(count - 1);
    prev.y = y0 + dy * fn_801F8360(pObj, count - 1) / 1000.0f;
    nw4r::math::VEC2 cur;

    i = 1;
    do {
        cur.x = x0 + dx * (f32)i / (f32)(count - 1);
        cur.y = y0 + dy * fn_801F8360(pObj, count - 1 - i) / 1000.0f;
        i++;

        RPSportsDrawSegment(prev, cur, lineColor, 0.5f, 0.5f);
        RPSportsDrawSegment(prev, cur, lineColor, 0.5f, -0.5f);
        RPSportsDrawSegment(prev, cur, lineColor, -0.5f, -0.5f);
        RPSportsDrawSegment(prev, cur, lineColor, -0.5f, 0.5f);

        prev = cur;
    } while (i <= count - 1);

    j = 0;
    prev.x = x0 + dx * (f32)j / (f32)(count - 1);
    prev.y = y0 + dy * fn_801F8360(pObj, count - 1) / 1000.0f;
    j = 1;
    do {
        cur.x = x0 + dx * (f32)j / (f32)(count - 1);
        cur.y = y0 + dy * fn_801F8360(pObj, count - 1 - j) / 1000.0f;
        j++;

        fn_801EF2F0(prev, cur, color, 2.0f, 0.0f);

        prev = cur;
    } while (j <= count - 1);
}

static inline bool SetDelay(RPSportsSkillEntry* pEntry, s32 delay) {
    fn_801F9390(lbl_804BF740, pEntry->mObj);
    s32 current = (s32)fn_801F8360(fn_801F9390(lbl_804BF740, pEntry->mObj), 0);
    s32 diff = (s32)fn_801F8360(fn_801F9390(lbl_804BF740, pEntry->mObj), 0) - pEntry->field_0x30;

    if ((current >= 1000 && diff < 1000) ||
        (current < 1000 && diff >= 1000)) {
        pEntry->field_0x238 = delay;
        if (current >= 1000) {
            pEntry->field_0x23C = 1;
        }
        return true;
    }

    pEntry->field_0x238 = 0;
    return false;
}

/**
 * @brief Assigns display delays to the entries matching each index
 *
 * @param pThis Skill graph layout object
 */
// TODO(fork): 98.60% registers: i, j, the mEntries pointer and current are coloured
// differently from retail's; delay and entry match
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
                if (SetDelay(pEntry, delay)) {
                    delay += 0x3C;
                }
            }
        } while (++j < pThis->field_0x98);
    } while (++i < pThis->field_0x98);
}

// TODO(fork): 86.84% scheduling: the float locals' register map is rotated one slot from
// retail's (f19..f22/f28) and the stack slots sit 4-8 bytes off, so the whole loop body
// schedules differently; the GXColor byte constants and the entry pointer now match
/**
 * @brief Draws the skill graph lines, entry markers and Mii icons
 *
 * @param pThis Skill graph layout object
 */
extern "C" void fn_801EFB68(RPSportsLytSkillGraph* pThis) {
    bool skip = (pThis->field_0x84 & 2) == 0 && (pThis->field_0x84 & 4) != 0;
    if (skip) {
        return;
    }

    pThis->pField24->draw();

    f32 x5C = pThis->pField5C->GetGlobalMtx()._03;
    f32 y5C = pThis->pField5C->GetGlobalMtx()._13;
    f32 dx = pThis->pField58->GetGlobalMtx()._03 - x5C;
    f32 dy = pThis->pField54->GetGlobalMtx()._13 - y5C;
    f32 y0 = y5C - 0.5f;
    f32 scaleY = -1.58f + dy;
    f32 centerX = x5C + dx;

    u8 alpha = pThis->pField44->GetGlbAlpha();
    GXColor color = {lbl_804C1FC8, lbl_804C1FC9, lbl_804C1FCA, alpha};

    s32 i = pThis->field_0x98 - 1;
    do {
        GXColor playerColor;
        playerColor.r = RPSysLayout::getPlayerColor((u32)i).r;
        playerColor.g = RPSysLayout::getPlayerColor((u32)i).g;
        playerColor.b = RPSysLayout::getPlayerColor((u32)i).b;
        playerColor.a = alpha;

        GXColor lineColor = playerColor;
        lineColor.a = (u8)(127.0f * (f32)playerColor.a / 255.0f);

        RPSportsSkillEntry* pEntry = pThis->mEntries[i];

        fn_801EF4B8(pEntry, playerColor, pThis->field_0x9C, x5C, y0, dx, scaleY);

        nw4r::lyt::Pane* pPane = pThis->pField64[pEntry->field_0x234];
        nw4r::math::VEC2 center(pPane->GetGlobalMtx()._03,
                                pPane->GetGlobalMtx()._13 - 2.0f);
        nw4r::math::VEC2 left = center;
        left.x -= 6.0f;
        nw4r::math::VEC2 right = center;
        right.x += 6.0f;

        f32 value =
            fn_801F8360(fn_801F9390(lbl_804BF740, pEntry->mObj), 0);
        pEntry->mEffectPos.x = centerX;
        f32 posY = y0 + scaleY * value / 1000.0f;
        pEntry->mEffectPos.y = posY;
        pEntry->mEffectPos.z = 0.0f;

        nw4r::math::VEC2 pt(centerX, posY);
        nw4r::math::VEC2 dir(left.x - pt.x, left.y - pt.y);
        f32 length = nw4r::math::FSqrt(dir.x * dir.x + dir.y * dir.y);
        f32 scale = 8.0f / length;
        nw4r::math::VEC2 ext1(pt.x + dir.x * scale, pt.y + dir.y * scale);

        fn_801EF2F0(ext1, left, lineColor, 4.0f, 1.0f);
        fn_801EF2F0(left, right, lineColor, 4.0f, 1.0f);
        fn_801EF2F0(ext1, left, playerColor, 4.0f, 0.0f);
        fn_801EF2F0(left, right, playerColor, 4.0f, 0.0f);

        EGG::DrawGX::BeginDrawCircleZ(EGG::DrawGX::COLORCHAN_COLOR,
                                      EGG::DrawGX::ZMODE_ALWAYS);
        EGG::DrawGX::DrawCircle2D(EGG::DrawGX::CIRCLE_32, pt.x, pt.y, 4.05f,
                                  color);
        EGG::DrawGX::DrawCircle2D(EGG::DrawGX::CIRCLE_32, pt.x, pt.y, 2.4f,
                                  playerColor);
    } while (--i >= 0);

    fn_801AF40C();

    i = pThis->field_0x98 - 1;
    do {
        RPSportsSkillEntry* pEntry = pThis->mEntries[i];

        pEntry->pLayout->draw();
        void* pPlayer = fn_801F9390(lbl_804BF740, pEntry->mObj);

        GXColor iconColor = {lbl_804C1FCC, lbl_804C1FCD, lbl_804C1FCE, alpha};

        RPSysLayout::drawKokeshiIcon(RPGrpRenderer::GetCurrentScreen(),
                                     pEntry->pPane18, fn_801F84B8(pPlayer),
                                     iconColor);
        fn_801AF40C();
    } while (--i >= 0);

    fn_801F18E8(pThis);
}

// TODO(fork): 99.95% registers: the converted current and field_0x30 subtract
// operands land in r0/r4 swapped from retail
/**
 * @brief Updates the skill entry's text, countdown and effect
 *
 * @param pEntry Skill entry
 * @param alpha Entry alpha
 * @param pPos Entry position
 */
extern "C" void fn_801F0020(RPSportsSkillEntry* pEntry, u8 alpha,
                            const nw4r::math::VEC3* pPos) {
    RPSysMessage* pMessage = lbl_804BF730->mpMessage;
    nw4r::math::VEC3 pos = *pPos;

    if (EGG::Screen::GetTVMode() == EGG::Screen::TV_MODE_WIDE) {
        pos.x *= (f32)EGG::Screen::GetSizeXMax(EGG::Screen::TV_MODE_STD) /
                 (f32)EGG::Screen::GetSizeXMax(EGG::Screen::TV_MODE_WIDE);
    }

    pEntry->pPane10->SetTranslate(pos);
    pEntry->pPane10->SetAlpha(alpha);
    pEntry->pLayout->unbindAllAnmObj();

    if (pEntry->field_0x30 > 0) {
        RPSysLayout::bindAnmObjToPane(pEntry->pAnm04, pEntry->pPane14, true);
        pEntry->pAnm04->restart();
    } else if (pEntry->field_0x30 < 0) {
        RPSysLayout::bindAnmObjToPane(pEntry->pAnm0C, pEntry->pPane14, true);
        pEntry->pAnm0C->restart();
    } else {
        RPSysLayout::bindAnmObjToPane(pEntry->pAnm08, pEntry->pPane14, true);
        pEntry->pAnm08->restart();
    }

    RPSysStringUtility::GetStringHalfSizeNumber(pEntry->field_0x30,
                                                pEntry->mBuffer34, 0x80, true);
    pEntry->pTb24->setText(pEntry->mBuffer34, 0);

    RPSysStringUtility::GetStringFullSizeNumber(
        (s32)fn_801F8360(fn_801F9390(lbl_804BF740, pEntry->mObj), 0),
        pEntry->mBuffer134, 0x80, false);
    pEntry->pTb20->setMessage(pMessage, 0x7347, 0, 1, pEntry->mBuffer134);

    void* pObj = fn_801F9390(lbl_804BF740, pEntry->mObj);
    s32 current = (s32)fn_801F8360(
        fn_801F9390(lbl_804BF740, pEntry->mObj), 0);
    const wchar_t* pLevelText;
    const wchar_t* pDelta;
    pDelta =
        fn_801F938C(lbl_804BF740, (f32)(current - pEntry->field_0x30));
    pLevelText = fn_801F84C0(pObj);
    f32 scale = 0.6f;

    pEntry->pTb1C->setMessage(pMessage, 0x7346, 0, 2,
                              fn_801F8534(pObj), pLevelText);
    u16 width = pEntry->pTb1C->GetTextLength();
    pEntry->pTb1C->setMessage(pMessage, 0x7346, 0, 2,
                              fn_801F8534(pObj), pDelta);
    if (pEntry->pTb1C->GetTextLength() > width) {
        width = pEntry->pTb1C->GetTextLength();
    }
    if (width <= 10) {
        scale = 0.75f;
    }

    const wchar_t* pZero = fn_801F938C(lbl_804BF740, 0.0f);
    pEntry->pTb1C->setMessage(pMessage, 0x7346, 0, 2,
                              fn_801F8534(pObj), pZero);
    pEntry->pTb1C->setScaleX(scale);
    nw4r::ut::Rect rect1 =
        pEntry->pTb1C->GetTextDrawRect(*pEntry->pLayout->getDrawInfo());

    pEntry->pTb1C->setMessage(
        pMessage, 0x7346, 0, 2, fn_801F8534(pObj),
        fn_801F938C(lbl_804BF740, 2000.0f));
    pEntry->pTb1C->setScaleX(scale);
    nw4r::ut::Rect rect2 =
        pEntry->pTb1C->GetTextDrawRect(*pEntry->pLayout->getDrawInfo());

    nw4r::math::VEC3 trans = pEntry->pTb1C->GetTranslate();
    nw4r::math::VEC3 effectPos;
    effectPos.x = pPos->x + trans.x + rect1.right +
                  0.5f * (rect2.right - rect1.right);
    effectPos.y = pPos->y + trans.y + 0.5f * (rect1.top + rect1.bottom);
    effectPos.z = 0.0f;

    if (pEntry->field_0x238 > 0) {
        if (--pEntry->field_0x238 == 0) {
            const char* pName;
            if (pEntry->field_0x23C != 0) {
                pName = (const char*)lbl_80387A58 + 0x67;
                const char* pSound = (const char*)lbl_80387A58 + 0x7C;
                RPSndAudioMgr* pAudio = RPSndAudioMgr::instance();
                if (!pAudio->isFanfareDisabled() || pSound[7] != 'B' ||
                    pSound[8] != 'G' || pSound[9] != 'M') {
                    ((RPSndAudioMgrVt*)pAudio)
                        ->V45((u8*)pAudio->getSystemSeHandle(), pSound);
                }
            } else {
                pName = (const char*)lbl_80387A58 + 0x9E;
                const char* pSound = (const char*)lbl_80387A58 + 0xB6;
                RPSndAudioMgr* pAudio = RPSndAudioMgr::instance();
                if (!pAudio->isFanfareDisabled() || pSound[7] != 'B' ||
                    pSound[8] != 'G' || pSound[9] != 'M') {
                    ((RPSndAudioMgrVt*)pAudio)
                        ->V45((u8*)pAudio->getSystemSeHandle(), pSound);
                }
            }

            RPSysEffect effect(pName, 0, 0);
            effect.create();
            effect.setPos(effectPos);
            effect.update();
        }
    } else {
        pDelta = pLevelText;
    }

    pEntry->pTb1C->setMessage(pMessage, 0x7346, 0, 2,
                              fn_801F8534(pObj), pDelta);
    pEntry->pTb1C->setScaleX(scale);
    pEntry->pLayout->calc();

    if (pEntry->field_0x23C != 0 && alpha == 0xFF) {
        pEntry->pEffect->create();
        pEntry->pEffect->setPos(pEntry->mEffectPos);
        pEntry->pEffect->update();
    } else {
        pEntry->pEffect->forceKill();
    }
}

/**
 * @brief Updates the skill graph animation and entries
 *
 * @param pThis Skill graph layout object
 */
extern "C" void fn_801F062C(RPSportsLytSkillGraph* pThis) {
    nw4r::math::VEC3 pos;
    RPSysLytAnmObj* pAnm;

    if (pThis->field_0x84 & 1) {
        if (!(pThis->field_0x84 & 2)) {
            pThis->field_0x84 = (pThis->field_0x84 | 2) & ~0xC;
            RPSysLayout::unbindAnmObjToPane(pThis->pField28, pThis->pField44, true);
            RPSysLayout::unbindAnmObjToPane(pThis->pField2C, pThis->pField44, true);
            RPSysLayout::bindAnmObjToPane(pThis->pField28, pThis->pField44, true);
            pThis->pField28->restart();
        } else if (pThis->pField28->isFinished()) {
            if (!(pThis->field_0x84 & 4)) {
                const char* pBase = (const char*)lbl_80387A58;
                bool found = false;
                s32 i = pThis->field_0x98 - 1;
                do {
                    if (pThis->mEntries[i]->field_0x23C != 0) {
                        nw4r::math::VEC3 effectPos =
                            pThis->mEntries[i]->pPane10->GetTranslate();
                        RPSysEffect effect(pBase + 0x52, 0, 0);
                        effect.create();
                        effect.setPos(effectPos);
                        effect.update();
                    }
                    if (pThis->mEntries[i]->field_0x23C != 0) {
                        found = true;
                    }
                } while (--i >= 0);

                if (found) {
                    RPSndAudioMgr* pAudio = RPSndAudioMgr::instance();
                    const char* pName = (const char*)lbl_80387A58 + 0xd8;
                    if (!pAudio->isFanfareDisabled() || pName[7] != 'B' ||
                        pName[8] != 'G' || pName[9] != 'M') {
                        ((RPSndAudioMgrVt*)pAudio)->V45(
                            (u8*)pAudio->getSystemSeHandle(), pName);
                    }
                }
            }

            pThis->field_0x84 |= 4;
            if (pThis->field_0x84 & 8) {
                if (pThis->pField30[0]->isFinished()) {
                    pThis->field_0x18 = 1;
                }
            } else {
                if (pThis->IsDelayDone()) {
                    pThis->field_0xA0--;
                    if (pThis->field_0xA0 < 0) {
                        pThis->field_0xA0 = 0;
                        pThis->field_0x84 |= 8;
                        pThis->pField30[0]->restart();
                        pThis->pField30[0]->setPlayMode(
                            RPSysFrameCtrl::EPlayMode_OneTime);
                    }
                }
            }
        } else {
            pThis->field_0x84 &= ~4;
        }
    } else {
        s32 flags2 = pThis->field_0x84 & 2;
        bool skip = false;
        if (flags2 == 0) {
            if (pThis->field_0x84 & 4) {
                skip = true;
            }
        }
        if (skip) {
            return;
        }

        if (flags2 != 0) {
            pThis->field_0x84 &= ~6;
            RPSysLayout::unbindAnmObjToPane(pThis->pField28, pThis->pField44, true);
            RPSysLayout::unbindAnmObjToPane(pThis->pField2C, pThis->pField44, true);
            RPSysLayout::bindAnmObjToPane(pThis->pField2C, pThis->pField44, true);
            pThis->pField2C->restart();

            pAnm = pThis->pField30[0];
            pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
            pThis->pField30[0]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
        } else if (pThis->pField2C->isFinished()) {
            pThis->field_0x84 |= 4;
        } else {
            pThis->field_0x84 &= ~4;
        }
    }

    RPSysLayout::unbindAnmObjToPane(pThis->pField30[1], pThis->pField60, true);
    RPSysLayout::unbindAnmObjToPane(pThis->pField30[2], pThis->pField60, true);
    RPSysLayout::unbindAnmObjToPane(pThis->pField30[3], pThis->pField60, true);
    RPSysLayout::unbindAnmObjToPane(pThis->pField30[4], pThis->pField60, true);
    RPSysLayout::bindAnmObjToPane(pThis->pField30[pThis->field_0x98],
                                  pThis->pField60, true);
    pThis->pField30[pThis->field_0x98]->restart();
    RPSysLayout::unbindAnmObjToPane(pThis->pField30[0], pThis->pField50, true);
    RPSysLayout::bindAnmObjToPane(pThis->pField30[0], pThis->pField50, true);

    EGG::Vector2f cursor = RPSysCursorDrawMgr::instance()->getActiveCursorPos();
    fn_801F18FC(pThis, &cursor, 1);

    pThis->pField24->calc();
    u8 alpha = pThis->pField44->GetGlbAlpha();
    fn_801EF228(pThis);

    s32 i = pThis->field_0x98 - 1;
    do {
        nw4r::lyt::Pane* pPane = pThis->pField64[pThis->mEntries[i]->field_0x234];
        f32 x, y, z;
        z = pPane->GetGlobalMtx()._23;
        y = pPane->GetGlobalMtx()._13;
        x = pPane->GetGlobalMtx()._03;
        pos.x = x;
        pos.y = y;
        pos.z = z;
        fn_801F0020(pThis->mEntries[i], alpha, &pos);
    } while (--i >= 0);
}

