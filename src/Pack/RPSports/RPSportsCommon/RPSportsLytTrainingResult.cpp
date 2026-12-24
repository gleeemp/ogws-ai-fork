#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801FE230.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

// Declarations of functions defined in other units
extern "C" void fn_801F1CF0(void* pObj);
extern "C" void fn_80206AE8(Unk801FE230IconParams* pObj);

// Declarations of data defined in other units
extern "C" u8 lbl_803C3188[];
extern "C" const char lbl_8038969C[];

/**
 * @brief Effect owned by fn_80201194, as seen by this unit
 */
struct Unk80201194;

struct Unk80201194Effect {
    // total size: 0x264
    u8 pad_00[0x34];                  // at 0x0
    RPSysEffect* pEffect;             // at 0x34
    Unk80201194* pOwner;              // at 0x38
    s32 index;                       // at 0x3C
    Unk801FE230IconParams iconParams; // at 0x40
    u8 pad_64[0x264 - 0x64];          // at 0x64
};

/**
 * @brief Object constructed by fn_80201194
 */
struct Unk80201194 {
    // total size: 0x80
    u8* pVtbl;                         // offset 0x0, size 0x4
    u8 pad_04[0x6C - 0x4];             // offset 0x4, size 0x68
    s32 field_0x6C;                    // offset 0x6C, size 0x4
    Unk80201194Effect* effects[4];     // offset 0x70, size 0x10
};

/**
 * @brief Creates the effects of this training result layout
 *
 * @param pObj Object to initialize
 * @return Initialized object
 */
extern "C" Unk80201194* fn_80201194(Unk80201194* pObj) {
    fn_801F1CF0(pObj);

    pObj->pVtbl = lbl_803C3188;
    pObj->field_0x6C = 0;

    for (s32 i = 3; i >= 0; i--) {
        Unk80201194Effect* pEffect =
            static_cast<Unk80201194Effect*>(::operator new(0x264));

        if (pEffect != NULL) {
            fn_80206AE8(&pEffect->iconParams);
            pEffect->pOwner = pObj;
            pEffect->index = i;

            pEffect->pEffect = new RPSysEffect(&lbl_8038969C[0x27D], 0, 0);
        }

        pObj->effects[i] = pEffect;
    }

    return pObj;
}

// Declarations of data defined in other units
extern "C" const char* lbl_8038967C[];
extern "C" const char* lbl_80389688[];
extern "C" const char* lbl_804C2178;
extern "C" const char* lbl_804C2180;
extern "C" const char* lbl_804C2184;
extern "C" const char* lbl_804C2188;

/**
 * @brief Training result layout and its panes
 */
struct TrainingResultLayout { // fabricated: this layout object has no header yet
    RPSysLayout* mpLayout;         // at 0x00
    RPSysLytAnmObj* mpAnmObjs[1];   // at 0x04
    nw4r::lyt::Pane* mpPanes[3];    // at 0x08
    RPSysLytPicture* mpPics[2];     // at 0x14
    RPSysLytWindow* mpWins[1];      // at 0x1C
    RPSysLytTextBox* mpTexts[5];    // at 0x20
};

/**
 * @brief Creates the layout, animations and panes of the training result screen
 *
 * @param pObj Object to initialize
 * @param pAccessor Layout resource accessor
 */
extern "C" void fn_80200BC0(TrainingResultLayout* pObj,
                           RPSysLytResAccessor* pAccessor, RPSysMessage*) {
    pObj->mpLayout =
        RPSysLayout::create(NULL, pAccessor, lbl_8038969C + 0x1BC);

    s32 i = 0;
    const char* pAnmName = lbl_804C2178;
    do {
        pObj->mpAnmObjs[i] =
            pObj->mpLayout->createAnmObj(NULL, pAccessor, pAnmName);
    } while (--i >= 0);

    const char* pPaneNames[3];
    const char* const* ppPaneName = lbl_8038967C;
    for (i = 0; i < 3; i++) {
        pPaneNames[i] = *ppPaneName++;
    }

    i = 2;
    do {
        pObj->mpPanes[i] = pObj->mpLayout->findPane(pPaneNames[i]);
    } while (--i >= 0);

    const char* pPicNames[2] = {lbl_804C2180, lbl_804C2184};
    i = 1;
    do {
        pObj->mpPics[i] = pObj->mpLayout->findPicture(pPicNames[i]);
    } while (--i >= 0);

    const char* pWinName = lbl_804C2188;
    i = 0;
    do {
        pObj->mpWins[i] = pObj->mpLayout->findWindow(pWinName);
    } while (--i >= 0);

    const char* pTextNames[5];
    const char* const* ppTextName = lbl_80389688;
    for (i = 0; i < 5; i++) {
        pTextNames[i] = *ppTextName++;
    }

    i = 4;
    do {
        pObj->mpTexts[i] = pObj->mpLayout->findTextBox(pTextNames[i]);
    } while (--i >= 0);
}

// Declarations of data defined in other units
extern "C" char lbl_80389958[];
extern f32 lbl_804BDD30;
extern f32 lbl_804BDD34;

/**
 * @brief Position source of the training result effects
 */
struct TrainingResultPos {
    u8 pad_00[0x90]; // at 0x0
    f32 field_0x90;  // at 0x90
    u8 pad_94[0xC];  // at 0x94
    f32 field_0xA0;  // at 0xA0
    u8 pad_A4[0xC];  // at 0xA4
    f32 field_0xB0;  // at 0xB0
};

/**
 * @brief Training result object
 */
struct TrainingResult { // fabricated: this object has no header yet
    u8 pad_00[0x20];                // at 0x0
    RPSysMessage* pMessage;         // at 0x20
    RPSysLayout* pLayout;           // at 0x24
    RPSysLytAnmObj* pAnmObjs[5];    // at 0x28
    nw4r::lyt::Pane* pPanes[9];     // at 0x3C
    RPSysLytTextBox* pTextBoxes[3]; // at 0x60
    u8 pad_6C[0x4];                 // at 0x6C
    TrainingResultLayout* pSubLayouts[4]; // at 0x70
    u8 pad_80[0x1A0 - 0x80];        // at 0x80
    TrainingResultPos* pPos;        // at 0x1A0
    u8 pad_1A4[0x254 - 0x1A4];      // at 0x1A4
    s32 field_0x254;                // at 0x254
};

/**
 * @brief Spawns the effect matching the current training result state
 *
 * @param pObj Object
 */
extern "C" void fn_80201240(TrainingResult* pObj) {
    TrainingResultPos* pPos = pObj->pPos;

    nw4r::math::VEC3 pos(pPos->field_0x90 + lbl_804BDD30,
                        pPos->field_0xA0 + lbl_804BDD34, pPos->field_0xB0);

    switch (pObj->field_0x254) {
    case 0: {
        RPSysEffect effect(lbl_80389958 + 0x362, 0, 0);
        effect.create();
        effect.setPos(pos);
        effect.update();
        break;
    }
    case 1: {
        RPSysEffect effect(lbl_80389958 + 0x378, 0, 0);
        effect.create();
        effect.setPos(pos);
        effect.update();
        break;
    }
    case 2: {
        RPSysEffect effect(lbl_80389958 + 0x38E, 0, 0);
        effect.create();
        effect.setPos(pos);
        effect.update();
        break;
    }
    case 3: {
        RPSysEffect effect(lbl_80389958 + 0x3A2, 0, 0);
        effect.create();
        effect.setPos(pos);
        effect.update();
        break;
    }
    }
}

// Declarations of functions defined in other units
extern "C" void* fn_801F17D4(void* pMem, void* pInfo);
extern "C" void fn_801F1CB0(void* pList, void* pNode);
extern "C" void fn_801F1CDC(void* pList, void* pArg);

/**
 * @brief Menu manager holding the training result state
 */
struct TrainingMenuMgr { // fabricated: only the fields read here are known
    u8 pad_00[0x48]; // at 0x0
    s32 field_0x48;  // at 0x48
    u8 pad_4C[0x8];  // at 0x4C
    s32 field_0x54;  // at 0x54
};

// Declarations of data defined in other units
extern "C" const char* lbl_80389638[];
extern "C" TrainingMenuMgr* lbl_804BF730;

/**
 * @brief Node created for each training result list
 */
struct TrainingResultNode { // fabricated: constructed by fn_801F17D4
    u8 pad_00[0x10];              // at 0x0
    TrainingResultNode* field_0x10; // at 0x10
    TrainingResultNode* field_0x14; // at 0x14
};

/**
 * @brief Arguments of the node constructor
 */
struct TrainingResultNodeInfo { // fabricated: read by fn_801F17D4
    s32 field_0x00;                // at 0x0
    RPSysLayout* pLayout;          // at 0x4
    RPSysLytResAccessor* pAccessor; // at 0x8
    const char* pPaneName;         // at 0xC
    const char* pBoundingName;     // at 0x10
    const char* pAnmNameA;         // at 0x14
    const char* pAnmNameB;         // at 0x18
    const char* pAnmNameC;         // at 0x1C
};

// TODO(fork): 94.63% registers: 276 instructions against retail's 279, and 262 of the 279 are the same
// instruction once register names are ignored, so the loss is three address copies and one sunk store. Retail
// keeps a caller-saved copy of each name block's base (table + 0x0, + 0x14, + 0x38) and loads every element after
// the first through it; this front end folds that address into the table register. Tried here and refuted:
// aggregate list, element statements, a named pointer per block, (ppName + k)[i], the extern indexed directly
// (90.35%: the base is then no longer hoisted), indexed and walking copy loops, memcpy, a template copy helper.
// One store moves as well: retail zeroes the node-info words 0x1c..0x34 and writes word 0x18 last, this body
// zeroes them ascending. Those three instructions also shift the whole callee-saved map (this/pArchive/pMessage
// land in r27-r29 where retail has r24-r26).
/**
 * @brief Builds the layout, panes and list of the training result screen
 *
 * @param pObj Object
 * @param pArchive Archive holding the layout files
 * @param pMessage Message holder
 */
extern "C" void fn_80200D38(TrainingResult* pObj, EGG::Archive* pArchive,
                           RPSysMessage* pMessage) {
    pObj->pMessage = pMessage;

    const char* const* ppName = lbl_80389638;
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, lbl_8038969C + 0x1D4, NULL);
    pAccessor->mountArchive(pFile, NULL);

    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038969C + 0x1E7);

    const char* pAnmNames[5] = {ppName[0], ppName[1], ppName[2], ppName[3],
                                ppName[4]};
    for (s32 i = 4; i >= 0; i--) {
        pObj->pAnmObjs[i] =
            pObj->pLayout->createAnmObj(NULL, pAccessor, pAnmNames[i]);
    }

    const char* pPaneNames[9] = {
        ppName[5], ppName[6], ppName[7], ppName[8], ppName[9], ppName[10],
        ppName[11], ppName[12], ppName[13]};
    for (s32 i = 8; i >= 0; i--) {
        pObj->pPanes[i] = pObj->pLayout->findPane(pPaneNames[i]);
    }

    const char* pTextBoxNames[3] = {ppName[14], ppName[15], ppName[16]};
    for (s32 i = 2; i >= 0; i--) {
        pObj->pTextBoxes[i] = pObj->pLayout->findTextBox(pTextBoxNames[i]);
    }

    TrainingMenuMgr* pMgr = lbl_804BF730;
    s32 mode = pMgr->field_0x54;
    s32 state = pMgr->field_0x48;
    s32 id = 0x74A4;
    switch (mode) {
    case 1:
        switch (state) {
        case 0:
            id = 0x74A4;
            break;
        case 1:
            id = 0x74A5;
            break;
        case 2:
            id = 0x74A6;
            break;
        }
        break;
    case 0:
        switch (state) {
        case 0:
            id = 0x74A7;
            break;
        case 1:
            id = 0x74A9;
            break;
        case 2:
            id = 0x74A8;
            break;
        }
        break;
    case 4:
        switch (state) {
        case 0:
            id = 0x74AA;
            break;
        case 1:
            id = 0x74AC;
            break;
        case 2:
            id = 0x74AB;
            break;
        }
        break;
    case 2:
        switch (state) {
        case 0:
            id = 0x74AD;
            break;
        case 1:
            id = 0x74AE;
            break;
        case 2:
            id = 0x74AF;
            break;
        }
        break;
    case 3:
        switch (state) {
        case 0:
            id = 0x74B2;
            break;
        case 1:
            id = 0x74B1;
            break;
        case 2:
            id = 0x74B0;
            break;
        }
        break;
    }

    pObj->pTextBoxes[0]->setMessage(pMessage, id, 0, 0);
    pObj->pTextBoxes[1]->setMessage(pMessage, 0x74B8, 0, 0);
    pObj->pTextBoxes[2]->setMessage(pMessage, 0x74B9, 0, 0);

    for (s32 i = 3; i >= 0; i--) {
        fn_80200BC0(pObj->pSubLayouts[i], pAccessor, pObj->pMessage);
    }

    TrainingResultNodeInfo info = {};
    info.pLayout = pObj->pLayout;
    info.pAccessor = pAccessor;
    info.pPaneName = lbl_8038969C + 0x1FF;
    info.pBoundingName = lbl_8038969C + 0x20B;
    info.pAnmNameA = lbl_8038969C + 0x217;
    info.pAnmNameC = lbl_8038969C + 0x23F;

    TrainingResultNode* pNodeA = (TrainingResultNode*)::operator new(0x44);
    if (pNodeA != NULL) {
        pNodeA = (TrainingResultNode*)fn_801F17D4(pNodeA, &info);
    }

    info.field_0x00 = 1;
    info.pPaneName = lbl_8038969C + 0x265;
    info.pBoundingName = lbl_8038969C + 0x271;

    TrainingResultNode* pNodeB = (TrainingResultNode*)::operator new(0x44);
    if (pNodeB != NULL) {
        pNodeB = (TrainingResultNode*)fn_801F17D4(pNodeB, &info);
    }

    pNodeA->field_0x10 = pNodeB;
    pNodeB->field_0x14 = pNodeA;
    fn_801F1CB0(pObj, pNodeB);
    fn_801F1CB0(pObj, pNodeA);
    fn_801F1CDC(pObj, pArchive);
}
