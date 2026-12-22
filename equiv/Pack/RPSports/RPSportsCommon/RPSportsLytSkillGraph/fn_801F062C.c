// Behaviour-equivalent tier: updates the skill graph's animation objects,
// entries and effects according to its state flags.
#include <types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

#include <nw4r/math.h>

/**
 * @brief Entry of the skill graph menu list
 */
struct RPSportsSkillEntry {
    u8 mPad00[0x10];          // at 0x0
    nw4r::lyt::Pane* pPane10;  // at 0x10
    u8 mPad14[0x1C];          // at 0x14
    s32 field_0x30;           // at 0x30
    u8 mPad34[0x200];         // at 0x34
    s32 field_0x234;          // at 0x234
    s32 field_0x238;          // at 0x238
    s32 field_0x23C;          // at 0x23C
};

/**
 * @brief Skill graph layout object
 */
struct RPSportsLytSkillGraph {
    void** ppVtbl;                   // at 0x0
    u8 mPad04[0x14];                 // at 0x4
    s32 field_0x18;                  // at 0x18
    u8 mPad1C[0x4];                  // at 0x1C
    RPSysMessage* pMessage;          // at 0x20
    RPSysLayout* pField24;           // at 0x24
    RPSysLytAnmObj* pField28;        // at 0x28
    RPSysLytAnmObj* pField2C;        // at 0x2C
    RPSysLytAnmObj* pField30[5];     // at 0x30
    nw4r::lyt::Pane* pField44;       // at 0x44
    nw4r::lyt::Pane* pField48;       // at 0x48
    nw4r::lyt::Pane* pField4C;       // at 0x4C
    nw4r::lyt::Pane* pField50;       // at 0x50
    nw4r::lyt::Pane* pField54;       // at 0x54
    nw4r::lyt::Pane* pField58;       // at 0x58
    nw4r::lyt::Pane* pField5C;       // at 0x5C
    nw4r::lyt::Pane* pField60;       // at 0x60
    nw4r::lyt::Pane* pField64[4];    // at 0x64
    RPSysLytTextBox* pField74;       // at 0x74
    RPSysLytTextBox* pField78;       // at 0x78
    RPSysLytTextBox* pField7C;       // at 0x7C
    RPSysLytTextBox* pField80;       // at 0x80
    s32 field_0x84;                 // at 0x84
    RPSportsSkillEntry* mEntries[4]; // at 0x88
    s32 field_0x98;                 // at 0x98
    s32 field_0x9C;                 // at 0x9C
    s32 field_0xA0;                 // at 0xA0
};

// Data and functions defined in other units
extern "C" u8 lbl_80387A58[];
extern "C" const f32 lbl_804C1FD8;

extern "C" void fn_801EF228(RPSportsLytSkillGraph* pScene);
extern "C" void fn_801F18FC(RPSportsLytSkillGraph* pObj, const EGG::Vector2f* pPos, s32 arg);
extern "C" void fn_801F0020(RPSportsSkillEntry* pEntry, u8 alpha, const nw4r::math::VEC3* pPos);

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
                        ((RPSndAudioMgrVt*)pAudio)
                            ->V45((u8*)pAudio->getSystemSeHandle(), pName);
                    }
                }
            }

            pThis->field_0x84 |= 4;
            if (pThis->field_0x84 & 8) {
                if (pThis->pField30[0]->isFinished()) {
                    pThis->field_0x18 = 1;
                }
            } else {
                bool done;
                for (s32 i = 0;;) {
                    if (pThis->mEntries[i]->field_0x238 > 0) {
                        done = false;
                        break;
                    }
                    i++;
                    if (i >= pThis->field_0x98) {
                        done = true;
                        break;
                    }
                }
                if (done) {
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
            pAnm->play((s16)(pAnm->getFrameMax() - lbl_804C1FD8));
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
