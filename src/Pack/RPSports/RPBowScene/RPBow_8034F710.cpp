#include <Pack/RPSports/RPBowScene/RPBowLane.h>
#include <Pack/RPGraphics/RPGrpCaptureTexture.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>

#include <egg/core/eggArchive.h>
#include <egg/gfxe/eggDrawGX.h>
#include <egg/gfxe/eggStateGX.h>

#include <revolution/GX.h>

#include <string.h>

// Extern Functions
extern "C" void fn_801C4034(EGG::Archive* pArchive, const char* pName,
                            RPSysLytResAccessor* pAccessor);

// Extern Data
extern "C" s32 lbl_804BF6E8;
extern Unk803CAA20* lbl_804BFA00;

//! Color of the scorecard quad draw
static const GXColor sQuadColor = {0xFF, 0xFF, 0xFF, 0xFF};

//! Number of lanes the scorecard tracks
static const int LANE_COUNT = 18;
//! Size of one lane row of the lane manager
static const int LANE_ROW_SIZE = 0x2C0;
//! Size of one draw slot of a lane row
static const int LANE_SLOT_SIZE = 0x40;

/**
 * @brief One draw slot of a lane row
 */
struct RPBowLaneSlot {
    char unk_00[0x14];        // at 0x0
    RPSysLayout* mpLayout;    // at 0x14
    char unk_18[0x40 - 0x18]; // at 0x18
};

/**
 * @brief One row of lanes of the lane manager
 */
struct RPBowLaneRow {
    RPBowLaneSlot mSlots[LANE_ROW_SIZE / LANE_SLOT_SIZE]; // at 0x0
};

/**
 * @brief Manager of the lanes of the bowling scene
 *
 * The lane object fn_8034FBE8 allocates into lane 0 of the scorecard (0xBD0 bytes, vtable
 * lbl_803CAB40): its rows start at 0, on top of the vtable and the IRPSysHostIOSocket
 * subobject at 0xC that its ctor writes, which is the layout fn_80350130 walks.
 */
struct RPBowLaneManager {
    RPBowLaneRow mRows[4];            // at 0x0
    char unk_B00[0xBA0 - 0xB00];      // at 0xB00
    s32 mUnkBA0;                      // at 0xBA0
    s32 mSlotCount;                   // at 0xBA4
    s32 mRowCount;                    // at 0xBA8
    char unk_BAC[0xBCC - 0xBAC];      // at 0xBAC
    u32 mUnkBCC;                      // at 0xBCC
};

/**
 * @brief Draws every lane of every row of the lane manager
 *
 * @param pMgr Lane manager to draw
 */
extern "C" void fn_80350130(RPBowLaneManager* pMgr) {
    for (int i = 0; i < pMgr->mRowCount; i++) {
        for (int j = 0; j < pMgr->mSlotCount; j++) {
            int idx = j;

            if (pMgr->mSlotCount == 3 && pMgr->mUnkBA0 + j == 9) {
                idx = 10;
            }

            pMgr->mRows[i].mSlots[idx].mpLayout->draw();
        }
    }
}

/**
 * @brief Tests whether the lane manager has finished capturing
 *
 * @param pMgr Lane manager
 */
extern "C" bool fn_80350120(RPBowLaneManager* pMgr) {
    return pMgr->mUnkBCC == 0;
}

/**
 * @brief Creates the scorecard of the bowling scene
 */
extern "C" void fn_803500DC() {
    lbl_804BFA00 = new Unk803CAA20();
}

/**
 * @brief Deletes the scorecard of the bowling scene
 */
extern "C" void fn_80350098() {
    delete lbl_804BFA00;
    lbl_804BFA00 = NULL;
}

/**
 * @brief Destructor
 */
Unk803CAA20::~Unk803CAA20() {}

/**
 * @brief Initializes the scorecard lanes and their layouts
 *
 * @param pLyt Scorecard to initialize
 * @param count Count stored in the scorecard
 * @param mode Mode stored in the scorecard
 * @param pScreen Screen the scorecard captures
 * @param mode2 Second mode stored in the scorecard
 * @param mode3 Third mode stored in the scorecard
 * @param mode4 Fourth mode stored in the scorecard
 */
extern "C" void fn_8034FBE8(Unk803CAA20* pLyt, u8 count, u8 mode,
                            RPGrpScreen* pScreen, u8 mode2, u8 mode3,
                            u8 mode4) {
    lbl_804BF6E8 = 0;

    pLyt->unk_04 = count;
    pLyt->unk_05 = mode;
    pLyt->unk_06 = mode2;
    pLyt->unk_07 = mode3;
    pLyt->unk_08 = mode4;

    for (int i = 0; i < 3; i++) {
        pLyt->mpAccessors[i] = RPSysLytResAccessor::create(NULL);
    }

    memset(pLyt->mLanes, 0, sizeof(pLyt->mLanes));

    pLyt->mLanes[0].mpObj = (IRPBowLaneObj*)new Unk803CAB40();
    pLyt->mLanes[1].mpObj = (IRPBowLaneObj*)new Unk803CABA8();
    pLyt->mLanes[2].mpObj = (IRPBowLaneObj*)new Unk803C1BF0();
    pLyt->mLanes[3].mpObj = (IRPBowLaneObj*)new Unk803C1C20();
    pLyt->mLanes[4].mpObj = (IRPBowLaneObj*)new Unk803CAC10();
    pLyt->mLanes[5].mpObj = (IRPBowLaneObj*)new Unk803CAD78();
    pLyt->mLanes[6].mpObj = (IRPBowLaneObj*)new Unk803CAD48();
    pLyt->mLanes[7].mpObj = (IRPBowLaneObj*)new Unk803CADC8();
    pLyt->mLanes[8].mpObj = (IRPBowLaneObj*)new Unk803CAE10();
    pLyt->mLanes[9].mpObj = (IRPBowLaneObj*)new Unk803CAE60();
    pLyt->mLanes[10].mpObj = (IRPBowLaneObj*)new Unk803CAD18();
    pLyt->mLanes[11].mpObj = (IRPBowLaneObj*)new Unk803CACE8();
    pLyt->mLanes[12].mpObj = (IRPBowLaneObj*)new Unk803C1C70();
    pLyt->mLanes[13].mpObj = (IRPBowLaneObj*)new RPSportsKokeshiLyt();
    pLyt->mLanes[14].mpObj = (IRPBowLaneObj*)new Unk803CACB8();
    pLyt->mLanes[15].mpObj = (IRPBowLaneObj*)new Unk803CAC88();
    pLyt->mLanes[16].mpObj = (IRPBowLaneObj*)new Unk803CAED0();
    pLyt->mLanes[17].mpObj = (IRPBowLaneObj*)new Unk803CAC58();

    for (int i = 0; i < LANE_COUNT; i++) {
        pLyt->mLanes[i].mpObj->VF_0x08();
        pLyt->mLanes[i].mpObj->unk08 = 1;
    }

    pLyt->mpScreen = pScreen;
    pLyt->mpCaptureTexture =
        new RPGrpCaptureTexture(pLyt->mpScreen, GX_TF_RGBA8, 0);
    pLyt->mpCaptureTexture->SetEfbFlags(7);
}

/**
 * @brief Binds the layout resources of the scorecard
 *
 * @param pLyt Scorecard to bind
 * @param pArchive Archive holding bowling.arc and BwgGlfScorecard.arc
 * @param pPlayerArchive Archive holding playerIntroduction.arc
 * @param pMessage Message resource of the scorecard
 */
extern "C" void fn_8034FAF4(Unk803CAA20* pLyt, EGG::Archive* pArchive,
                            EGG::Archive* pPlayerArchive,
                            RPSysMessage* pMessage) {
    fn_801C4034(pArchive, "bowling.arc", pLyt->mpAccessors[0]);
    fn_801C4034(pPlayerArchive, "playerIntroduction.arc", pLyt->mpAccessors[1]);
    fn_801C4034(pArchive, "BwgGlfScorecard.arc", pLyt->mpAccessors[2]);

    for (int i = 0; i < LANE_COUNT; i++) {
        if (i == 13) {
            pLyt->mLanes[i].mpObj->VF_0x0C(pLyt->mpAccessors[2], pMessage);
        } else if (i == 2 || i == 3) {
            pLyt->mLanes[i].mpObj->VF_0x0C(pLyt->mpAccessors[1], pMessage);
        } else {
            pLyt->mLanes[i].mpObj->VF_0x0C(pLyt->mpAccessors[0], pMessage);
        }
    }
}

/**
 * @brief Resets the lane state of the scorecard
 *
 * @param pLyt Scorecard to reset
 */
extern "C" void fn_8034FA68(Unk803CAA20* pLyt) {
    for (int i = 0; i < LANE_COUNT; i++) {
        pLyt->mLanes[i].mpObj->VF_0x10();

        pLyt->mLanes[i].mFlag = 0;
        pLyt->mLanes[i].mState = 0;
        pLyt->mLanes[i].mFrame = 0;
    }

    pLyt->mUnkF4 = -1;
    pLyt->mState = 0;
}

/**
 * @brief Updates the lane animations and the lane states of the scorecard
 *
 * @param pLyt Scorecard to update
 */
extern "C" void fn_8034F984(Unk803CAA20* pLyt) {
    if (pLyt->mpUnkF0 == NULL) {
        return;
    }

    RPBowLaneEntry* pEntry = pLyt->mLanes;

    for (int i = 0; i < LANE_COUNT; i++, pEntry++) {
        pEntry->mpObj->VF_0x24(pEntry->mState);

        if (pEntry->mFlag != 0) {
            pEntry->mpObj->VF_0x14(pLyt->mpUnkF0);
            pEntry->mFrame++;
        } else {
            pEntry->mFrame = 0;
        }

        if (pEntry->mState == 0 && pEntry->mpObj->VF_0x28() != false) {
            pEntry->mFlag = 0;
        }
    }
}

/**
 * @brief Updates the scorecard when a lane event arrives
 *
 * @param pLyt Scorecard to update
 * @param lane Lane that raised the event
 * @param event Event type
 */
extern "C" void fn_8034F710(Unk803CAA20* pLyt, u32 lane, int event) {
    RPBowLaneEntry* pEntry;

    if (pLyt->mState == 1 && lane == pLyt->unk_06) {
        if (event == 5) {
            EGG::StateGX::GXSetAlphaUpdate_(true);
            pLyt->mLanes[0].mpObj->VF_0x1C();
        }

        if (event == 3) {
            pLyt->mpCaptureTexture->Capture(-1);
            pLyt->mState = 2;
        }
    }

    if ((lane == pLyt->unk_04 || lane == pLyt->unk_07) && event == 5) {
        pEntry = pLyt->mLanes;

        for (int i = 0; i < LANE_COUNT; i++, pEntry++) {
            if (i == 15) {
                if (lane == pLyt->unk_04) {
                    continue;
                }
            } else if (lane != pLyt->unk_04) {
                continue;
            }

            if (pEntry->mFlag != 0) {
                pEntry->mpObj->VF_0x18();

                if (pLyt->mState == 0) {
                    pEntry->mpObj->VF_0x1C();
                }
            }
        }
    }

    if (lane == pLyt->unk_08 && event == 5) {
        pEntry = pLyt->mLanes;

        for (int i = 0; i < LANE_COUNT; i++, pEntry++) {
            if (pEntry->mFlag != 0) {
                pEntry->mpObj->VF_0x20();
            }
        }
    }

    if (pLyt->mState == 2 && lane == pLyt->unk_04 && event == 3) {
        RPGrpScreen* pScreen = RPGrpRenderer::GetCurrentScreen();
        nw4r::math::MTX34 mtx;

        PSMTXIdentity(mtx);
        mtx._00 = (f32)pScreen->GetWidth();
        mtx._11 = (f32)(pScreen->GetHeight() / 2);
        mtx._13 = pLyt->mLanes[0].mpObj->mUnkBC8;

        EGG::DrawGX::BeginDrawQuad(EGG::DrawGX::COLORCHAN_COLOR,
                                   EGG::DrawGX::ZMODE_ALWAYS,
                                   EGG::DrawGX::BLEND_NORMAL, true, false);
        pLyt->mpCaptureTexture->GetCapTexture()->load(GX_TEXMAP0);

        EGG::DrawGX::DrawDL(EGG::DrawGX::DL_QUAD_TEXTURE, mtx, sQuadColor);
    }
}
