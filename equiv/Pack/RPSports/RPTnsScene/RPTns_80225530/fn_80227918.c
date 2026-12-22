// Behaviour-equivalent tier: the scene's sequence counter, advanced and reported.
#include <types.h>

// Declarations of data defined in this unit
struct SceneState {
    u8 pad_00[0x30];   // at 0x0
    struct SceneView* mpSceneView; // at 0x30
};

struct SceneView {
    u8 pad_00[0x10];   // at 0x0
    void* mpHandle;    // at 0x10
};

struct SceneLimits {
    u8 pad_00[0xC];    // at 0x0
    s32 count;         // at 0xC
};

extern struct SceneState* lbl_804BF768;
extern struct SceneLimits* lbl_804BF770;

// Declarations of functions defined in other units
extern "C" void fn_80216C14(void* pObj, u32 id);
extern "C" void fn_80242E4C(void* pHandle, s32 index, u32 value);

/**
 * @brief Object operated on by this unit
 */
struct SceneSeq {
    u8 pad_00[0x38];  // at 0x0
    u8 pad_38[0x40];  // at 0x38, per-row and per-track counters (see fn_80227918)
    s32 mRow;         // at 0x78
    u8 pad_7C[0xC];   // at 0x7C
    s32 mPhase;       // at 0x88
    u8 pad_8C[0x20];  // at 0x8C
    s32 mTarget;      // at 0xAC
};

/**
 * @brief Advances the sequence counter for a track and notifies the scene
 *
 * @param pObj The sequence object
 * @param track Index of the track whose counter advances
 */
extern "C" void fn_80227918(void* pObj, s32 track) {
    struct SceneSeq* seq = (struct SceneSeq*)pObj;
    s32 limit = lbl_804BF770->count;
    s32* pCount;
    s32 count;

    if (seq->mRow >= limit) {
        return;
    }

    pCount = (s32*)((u8*)seq + track * 0x14 + seq->mRow * 4 + 0x38);
    count = *pCount + 1;
    *pCount = count;

    if (count == seq->mTarget) {
        s32 half = (limit + 1) / 2;
        s32* pTally = (s32*)((u8*)seq + track * 4 + 0x60);
        s32 tally = *pTally + 1;
        *pTally = tally;

        if (half == tally) {
            seq->mPhase = 3;
            fn_80216C14(pObj, 0x39);
        } else {
            s32 next = seq->mRow + 1;

            seq->mPhase = 2;
            seq->mRow = next;
            *(s32*)((u8*)seq + next * 4 + 0x38) = 0;
            *(s32*)((u8*)seq + seq->mRow * 4 + 0x4C) = 0;
        }
    }

    fn_80242E4C(lbl_804BF768->mpSceneView->mpHandle, track, *pCount);
}
