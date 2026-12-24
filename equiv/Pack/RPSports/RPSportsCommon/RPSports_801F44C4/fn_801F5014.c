// Behaviour-equivalent tier: binds a controller to one of the object's three
// entries (reusing the entry already bound to it, or recycling the oldest one),
// fills the state object of the controller slot and flags the entry, then
// plays the result's fanfare unless BGM is the sound it would start.
#include <types.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPUtility/RPUtlState.h>

extern f32 lbl_804C204C;
extern const char lbl_80387EA0[];
extern RPSndAudioMgr* spInstance__13RPSndAudioMgr;

extern "C" {

/**
 * @brief State of the objects driven by this unit
 */
enum EUnkSubState {
    EUnkSubState_None = -1,
    EUnkSubState_Idle,
    EUnkSubState_Active,
};

/**
 * @brief State object driven by this unit
 */
struct UnkSub {
    s32 m00;                            // at 0x0
    RPUtlStateBase<EUnkSubState> mState; // at 0x4
    u8 pad_20[4];                       // at 0x20
    s16 m24;                            // at 0x24
    s8 m26;                             // at 0x26
    void* mpVtbl;                       // at 0x28
    s16 m2C;                            // at 0x2C
    u8 m2E;                             // at 0x2E
    u8 m2F;                             // at 0x2F
    f32 m30;                            // at 0x30
    f32 m34;                            // at 0x34
};

/**
 * @brief Entry of the three-slot tables of this unit
 */
struct UnkEntry {
    u8 m00;                 // at 0x0
    u8 m01;                 // at 0x1
    u8 m02;                 // at 0x2
    u8 m03;                 // at 0x3
    RPGrpView* mpView;      // at 0x4
    u8 m08;                 // at 0x8
    u8 m09;                 // at 0x9
    u8 pad_0A[2];           // at 0xA
    void* mp0C;             // at 0xC
    void* mpScreen;         // at 0x10
    u16 m14;                // at 0x14
    s16 m16;                // at 0x16
};

/**
 * @brief Object driven by this unit
 */
struct Unk801F44C4 {
    UnkEntry mEntries[3]; // at 0x0
    u8 pad_48[0x10];      // at 0x48
    UnkSub* mp58[3];      // at 0x58
};

/**
 * @brief Starts the wipe of a slot and plays the game-set fanfare
 *
 * @param pObj Object
 * @param id Slot id
 * @param result Game result (0 win, 1 lose, 2 tie)
 * @param playSound Whether to play the fanfare
 * @param frame1 First frame value
 * @param frame2 Second frame value
 */
void fn_801F5014(Unk801F44C4* pObj, u8 id, u32 result, s32 playSound,
                 f32 frame1, f32 frame2) {
    u8 index = 0;

    while (index < 3 && pObj->mEntries[index].m09 != id) {
        index++;
    }
    if (index == 3) {
        index = pObj->mEntries[0].m01;
        pObj->mEntries[index].m09 = id;
        pObj->mEntries[0].m01 = (u8)((pObj->mEntries[0].m01 + 1) % 3);
    }

    UnkSub* pSub = pObj->mp58[result];
    UnkEntry* pEntry = &pObj->mEntries[index];

    pSub->m24 = index;
    pSub->m30 = frame1;
    pSub->m34 = frame2;
    // Retail resets the state with both timers at lbl_804C204C, not zero.
    pSub->mState.mPrevState = EUnkSubState_None;
    pSub->mState.mLastState = EUnkSubState_None;
    pSub->mState.mLastTimer = lbl_804C204C;
    pSub->mState.mTimer = lbl_804C204C;
    pSub->mState.mUnk18 = 0;
    pSub->mState.mNextState = EUnkSubState_Active;
    pSub->mState.mState = EUnkSubState_Active;

    pEntry->m14 |= 8;
    pEntry->m16 = result;
    pEntry->mpView->SetFlags(RPGrpView::EFlag_SysCalc);

    if (playSound == 0) {
        return;
    }

    if (pObj->mEntries[0].m00 == 1 || pObj->mEntries[0].m00 == 0 ||
        pObj->mEntries[0].m00 == 3) {
        switch (result) {
        case 0:
            spInstance__13RPSndAudioMgr->startSystemSe(lbl_80387EA0 + 0x5C5);
            break;
        case 1:
            spInstance__13RPSndAudioMgr->startSystemSe(lbl_80387EA0 + 0x5D9);
            break;
        case 2:
            spInstance__13RPSndAudioMgr->startSystemSe(lbl_80387EA0 + 0x5EE);
            break;
        }
    }
}

} // extern "C"
