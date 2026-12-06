#include <Pack/RPSports/RPSportsCommon.h>

// Extern Functions
extern "C" int sprintf(char* pBuf, const char* pFormat, ...);

//! Number of players whose panes this layout holds
static const int PLAYER_COUNT = 4;

/**
 * @brief Panes looked up per player of this layout
 */
struct Unk801CD384Entry {
    nw4r::lyt::Pane* mpBgPanes[6]; // at 0x0
    RPSysLytTextBox* mpNameTexts[3]; // at 0x18
    RPSysLytPicture* mpBasePictures[2]; // at 0x24
    RPSysLytTextBox* mpScoreTexts[2]; // at 0x2C
};

/**
 * @brief Object operated on by this unit
 */
struct Unk801CD384 {
    // total size: 0xF8
    u8 pad_00[0xC];                // offset 0x0, size 0xC
    RPSysLayout* pLayout;          // offset 0xC, size 0x4
    RPSysLytAnmObj* pInAnm;        // offset 0x10, size 0x4
    RPSysLytAnmObj* pOutAnm;       // offset 0x14, size 0x4
    Unk801CD384Entry mEntries[4];  // offset 0x18, size 0xD0
    u32 field_0xE8;                // offset 0xE8, size 0x4
    nw4r::lyt::Pane* pLineL;       // offset 0xEC, size 0x4
    nw4r::lyt::Pane* pLineS;       // offset 0xF0, size 0x4
    u32 field_0xF4;                // offset 0xF4, size 0x4
};

/**
 * @brief Tests whether the layout pointer slot is unused
 *
 * @param pObj Unknown object
 */
extern "C" bool fn_801CD384(Unk801CD384* pObj) {
    return pObj->field_0xF4 == 0;
}

/**
 * @brief Draws the associated layout
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801CD394(Unk801CD384* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Resets the associated layout
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801CDAB0(Unk801CD384* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();
    pObj->field_0xF4 = 0;
}

/**
 * @brief Creates the layout, its panes and its animations
 *
 * @param pObj Unknown object
 * @param pAccessor Layout resource accessor
 * @param arg Third creation parameter
 */
extern "C" void fn_801CDAF0(Unk801CD384* pObj,
                            RPSysLytResAccessor* pAccessor, u32 arg) {
    pObj->field_0xE8 = arg;

    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, "pIRecord_00.brlyt");
    pObj->pInAnm =
        pObj->pLayout->createAnmObj(NULL, pAccessor, "pIRecord_00_in_00.brlan");
    pObj->pOutAnm =
        pObj->pLayout->createAnmObj(NULL, pAccessor, "pIRecord_00_out_00.brlan");

    char name[64];

    for (int i = 0; i < PLAYER_COUNT; i++) {
        sprintf(name, "N_p%dBg_00", i + 1);
        pObj->mEntries[i].mpBgPanes[0] = pObj->pLayout->findPane(name);

        sprintf(name, "P_p%dBgL_00", i + 1);
        pObj->mEntries[i].mpBgPanes[1] = pObj->pLayout->findPane(name);

        sprintf(name, "P_p%dBgS_00", i + 1);
        pObj->mEntries[i].mpBgPanes[2] = pObj->pLayout->findPane(name);

        sprintf(name, "P_p%dTLineL_00", i + 1);
        pObj->mEntries[i].mpBgPanes[3] = pObj->pLayout->findPane(name);

        sprintf(name, "P_p%dTLineS_00", i + 1);
        pObj->mEntries[i].mpBgPanes[4] = pObj->pLayout->findPane(name);

        sprintf(name, "N_p%d_00", i + 1);
        pObj->mEntries[i].mpBgPanes[5] = pObj->pLayout->findPane(name);

        sprintf(name, "T_p%dName_00", i + 1);
        pObj->mEntries[i].mpNameTexts[0] = pObj->pLayout->findTextBox(name);

        sprintf(name, "T_p%dNBest_00", i + 1);
        pObj->mEntries[i].mpNameTexts[1] = pObj->pLayout->findTextBox(name);

        sprintf(name, "T_p%dNSkill_00", i + 1);
        pObj->mEntries[i].mpNameTexts[2] = pObj->pLayout->findTextBox(name);

        sprintf(name, "P_p%dBaseL_00", i + 1);
        pObj->mEntries[i].mpBasePictures[0] = pObj->pLayout->findPicture(name);

        sprintf(name, "P_p%dBaseS_00", i + 1);
        pObj->mEntries[i].mpBasePictures[1] = pObj->pLayout->findPicture(name);

        sprintf(name, "T_p%dSkill_00", i + 1);
        pObj->mEntries[i].mpScoreTexts[0] = pObj->pLayout->findTextBox(name);

        sprintf(name, "T_p%dBest_00", i + 1);
        pObj->mEntries[i].mpScoreTexts[1] = pObj->pLayout->findTextBox(name);
    }

    pObj->pLineL = pObj->pLayout->findPane("P_bLineL_00");
    pObj->pLineS = pObj->pLayout->findPane("P_bLineS_00");
}
