// Behaviour-equivalent C for fn_802F4F68 (unit Pack/RPSports/RPBoxScene/RPBoxAvatar).
//
// The avatar manager's virtual at 0x14. It picks the state word at 0x2A4 from
// how much round time is left - below a second 0, below two seconds 1,
// otherwise 2 - while the match is in its opening or finished state, and takes
// state 2 directly once a round is running; then it clears the manager's scan
// and camera state and tells the player object of the new state to reset.

typedef unsigned long u32;
typedef float f32;

//! Owner of the screen fn_80304A3C measures the remaining time on
struct TimeOwner {
    char unk00[0x438];     // at 0x0
    void* unk438;          // at 0x438
};

//! Match state the scene's pointer at 0xAC refers to
struct State {
    u32 mMode;             // at 0x0
};

//! Object the global lbl_804BF958 points at, the boxing scene
struct Scene {
    char unk00[0x68];      // at 0x0
    void* mpTime;          // at 0x68
    char unk6C[0x30];      // at 0x6C
    void* mpLocal;         // at 0x9C
    char unkA0[0xC];       // at 0xA0
    State* mpState;        // at 0xAC
};

//! Table the per-player object's pointer at 0x2C names
struct SlotVtbl {
    char unk00[0x4];          // at 0x0
    void (*mReset)(void);     // at 0x4
};

/**
 * @brief Per-player object the manager's reset below is forwarded to
 *
 * Only its table pointer at 0x2C is reached, and through it slot 0x0C - the
 * reset called here. Its members are counted from 0 because the table only ever
 * comes through that pointer.
 */
struct Slot {
    char unk00[0x2C];         // at 0x0
    struct SlotVtbl* mpVtbl;  // at 0x2C
};

//! Avatar manager of the boxing scene
struct Manager {
    char unk00[0x18];            // at 0x0
    void* unk18;                 // at 0x18
    char unk1C[0x2A4 - 0x1C];    // at 0x1C
    u32 mState;                  // at 0x2A4
    char unk2A8[0x2B0 - 0x2A8];  // at 0x2A8
    f32 mUnk2B0;                 // at 0x2B0
    f32 mUnk2B4;                 // at 0x2B4
    f32 mUnk2B8;                 // at 0x2B8
    f32 mUnk2BC;                 // at 0x2BC
    f32 mUnk2C0;                 // at 0x2C0
    f32 mUnk2C4;                 // at 0x2C4
    u32 mUnk2C8;                 // at 0x2C8
    u32 mUnk2CC;                 // at 0x2CC
    u32 mUnk2D0;                 // at 0x2D0
    u32 mUnk2D4;                 // at 0x2D4
    u32 mUnk2D8;                 // at 0x2D8
    f32 mUnk2DC;                 // at 0x2DC
    f32 mUnk2E0;                 // at 0x2E0
    u32 mUnk2E4;                 // at 0x2E4
};

extern Scene* lbl_804BF958;
extern f32 lbl_804C5304;
extern f32 lbl_804C5358;
extern f32 lbl_804C535C;

extern "C" f32 fn_80304A3C(void* pObj, u32 arg);

extern "C" void fn_802F4F68(Manager* pObj) {
    pObj->mState = 0;

    Scene* pScene = lbl_804BF958;
    u32 mode = pScene->mpState->mMode;

    if (mode == 0 || mode == 7) {
        f32 time = fn_80304A3C(((TimeOwner*)pScene->mpLocal)->unk438, 0);
        if (time < lbl_804C5358) {
            pObj->mState = 0;
        } else if (time < lbl_804C535C) {
            pObj->mState = 1;
        } else {
            pObj->mState = 2;
        }
    } else if (mode == 1) {
        pObj->mState = 2;
    }

    pObj->mUnk2D8 = -1;
    pObj->mUnk2D4 = -1;
    pObj->mUnk2E0 = lbl_804C5304;
    pObj->mUnk2DC = lbl_804C5304;
    pObj->mUnk2E4 = 0;
    pObj->mUnk2D0 = 0;
    pObj->mUnk2CC = 0;
    pObj->mUnk2C8 = 2;
    pObj->mUnk2B4 = lbl_804C5304;
    pObj->mUnk2B0 = lbl_804C5304;
    pObj->mUnk2C0 = lbl_804C5304;
    pObj->mUnk2BC = lbl_804C5304;
    pObj->mUnk2B8 = lbl_804C5304;
    pObj->mUnk2C4 = lbl_804C5304;

    Slot* pSlot = (Slot*)pObj->unk18;
    pSlot->mpVtbl->mReset();
}
