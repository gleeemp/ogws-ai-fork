#ifndef RP_SPORTS_COMMON_LYT_SKILL_GRAPH_H
#define RP_SPORTS_COMMON_LYT_SKILL_GRAPH_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>

#include <nw4r/lyt.h>
#include <nw4r/math.h>

//! @addtogroup rp_sports
//! @{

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

//! @}

#endif
