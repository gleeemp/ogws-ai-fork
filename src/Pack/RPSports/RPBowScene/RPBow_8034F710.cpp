#include <Pack/RPKernel/RPSysLayout.h>

// Extern Functions
extern "C" void* __nw__FUl(u32 size);
extern "C" void fn_801C4034(void* pObj, const char* pName, void* pResource);

// Extern Data
extern void* lbl_803CAA20[];

extern "C" {
/**
 * @brief Capture layout of the bowling scene
 */
extern void* lbl_804BFA00;
}

//! Number of lanes the scorecard tracks
static const int LANE_COUNT = 18;
//! Size of one lane row of the lane manager
static const int LANE_ROW_SIZE = 0x2C0;
//! Size of one draw slot of a lane row
static const int LANE_SLOT_SIZE = 0x40;

/**
 * @brief Object drawn by the scorecard, one per lane
 */
class IRPBowLaneObj {
public:
    virtual void vf08();                  // at 0x08
    virtual void vf0C(void*, void*);      // at 0x0C
    virtual void vf10();                  // at 0x10
    virtual void vf14(void*);             // at 0x14
    virtual void vf18();                  // at 0x18
    virtual void vf1C();                  // at 0x1C
    virtual void vf20();                  // at 0x20
    virtual void vf24(u8);                // at 0x24
    virtual bool vf28();                  // at 0x28
};

/**
 * @brief Per-lane state of the scorecard
 */
struct RPBowLaneEntry {
    IRPBowLaneObj* mpObj;  // at 0x0
    u8 mState;             // at 0x4
    u8 mFlag;              // at 0x5
    u8 pad_0x06[2];        // at 0x6
    u32 mFrame;            // at 0x8
};

/**
 * @brief Capture texture of the bowling scene
 */
class IRPBowCaptureTexture {
public:
    virtual void* vf08(int);  // at 0x08
};

/**
 * @brief Scorecard of the bowling scene
 */
struct RPBowScorecard {
    u8 pad_0x00[0xC];                   // at 0x0
    RPBowLaneEntry mLanes[LANE_COUNT];  // at 0xC
    void* mpUnkE4;                      // at 0xE4
    void* mpUnkE8;                      // at 0xE8
    void* mpUnkEC;                      // at 0xEC
    void* mpCaptureTex;                 // at 0xF0
    u32 mUnkF4;                         // at 0xF4
    u8 pad_0xF8[0x4];                   // at 0xF8
    void* mpUnkFC;                      // at 0xFC
    u32 mState;                         // at 0x100
};

/**
 * @brief One draw slot of a lane row
 */
struct RPBowLaneSlot {
    u8 pad_0x00[0x14];      // at 0x0
    RPSysLayout* mpLayout;  // at 0x14
    u8 pad_0x18[0x28];      // at 0x18
};

/**
 * @brief One row of lanes of the lane manager
 */
struct RPBowLaneRow {
    RPBowLaneSlot mSlots[LANE_ROW_SIZE / LANE_SLOT_SIZE];  // at 0x0
};

/**
 * @brief Manager of the lanes of the bowling scene
 */
struct RPBowLaneManager {
    RPBowLaneRow mRows[4];  // at 0x0
    u8 pad_0xB00[0xA0];     // at 0xB00
    s32 mUnkBA0;            // at 0xBA0
    s32 mSlotCount;         // at 0xBA4
    s32 mRowCount;          // at 0xBA8
};

/**
 * @brief Updates the lane animations and the lane states of the scorecard
 *
 * @param pLyt Scorecard to update
 */
extern "C" void fn_8034F984(RPBowScorecard* pLyt) {
    if (pLyt->mpCaptureTex == NULL) {
        return;
    }

    RPBowLaneEntry* pEntry = pLyt->mLanes;

    for (int i = 0; i < LANE_COUNT; i++, pEntry++) {
        pEntry->mpObj->vf24(pEntry->mState);

        if (pEntry->mFlag != 0) {
            pEntry->mpObj->vf14(pLyt->mpCaptureTex);
            pEntry->mFrame++;
        } else {
            pEntry->mFrame = 0;
        }

        if (pEntry->mState == 0 && pEntry->mpObj->vf28() != false) {
            pEntry->mFlag = 0;
        }
    }
}

/**
 * @brief Resets the lane state of the scorecard
 *
 * @param pLyt Scorecard to reset
 */
extern "C" void fn_8034FA68(RPBowScorecard* pLyt) {
    for (int i = 0; i < LANE_COUNT; i++) {
        pLyt->mLanes[i].mpObj->vf10();

        pLyt->mLanes[i].mFlag = 0;
        pLyt->mLanes[i].mState = 0;
        pLyt->mLanes[i].mFrame = 0;
    }

    pLyt->mUnkF4 = -1;
    pLyt->mState = 0;
}

/**
 * @brief Binds the layout resources of the scorecard
 *
 * @param pLyt Scorecard to bind
 * @param pAccessor Layout resource accessor
 * @param pArg Third binding parameter
 * @param pUnk Fourth binding parameter
 */
extern "C" void fn_8034FAF4(RPBowScorecard* pLyt, void* pAccessor, void* pArg,
                            void* pUnk) {
    fn_801C4034(pAccessor, "bowling.arc", pLyt->mpUnkE4);
    fn_801C4034(pArg, "playerIntroduction.arc", pLyt->mpUnkE8);
    fn_801C4034(pAccessor, "BwgGlfScorecard.arc", pLyt->mpUnkEC);

    for (int i = 0; i < LANE_COUNT; i++) {
        if (i == 13) {
            pLyt->mLanes[i].mpObj->vf0C(pLyt->mpUnkEC, pUnk);
        } else if (i == 2 || i == 3) {
            pLyt->mLanes[i].mpObj->vf0C(pLyt->mpUnkE8, pUnk);
        } else {
            pLyt->mLanes[i].mpObj->vf0C(pLyt->mpUnkE4, pUnk);
        }
    }
}

/**
 * @brief Destroys and optionally frees the scorecard
 *
 * @param pLyt Scorecard to destroy
 * @param freeFlag Whether the scorecard should be freed
 * @return Destroyed scorecard
 */
extern "C" void* fn_80350058(RPBowScorecard* pLyt, int freeFlag) {
    if (pLyt != NULL && freeFlag > 0) {
        ::operator delete(pLyt);
    }

    return pLyt;
}

/**
 * @brief Destroys the capture layout of the bowling scene
 */
extern "C" void fn_80350098() {
    IRPBowCaptureTexture* pTex = static_cast<IRPBowCaptureTexture*>(
        static_cast<void*>(lbl_804BFA00));

    if (pTex != NULL) {
        pTex->vf08(1);
    }

    lbl_804BFA00 = NULL;
}

/**
 * @brief Creates the capture layout of the bowling scene
 */
extern "C" void fn_803500DC() {
    IRPBowCaptureTexture* pTex =
        static_cast<IRPBowCaptureTexture*>(__nw__FUl(0x104));

    if (pTex != NULL) {
        *reinterpret_cast<void**>(pTex) = static_cast<void*>(lbl_803CAA20);
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(pTex) + 0xF0) = 0;
    }

    lbl_804BFA00 = pTex;
}

/**
 * @brief Tests whether the capture layout has finished capturing
 *
 * @param pTex Capture layout
 */
extern "C" bool fn_80350120(IRPBowCaptureTexture* pTex) {
    return *reinterpret_cast<u32*>(reinterpret_cast<u8*>(pTex) + 0xBCC) == 0;
}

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
