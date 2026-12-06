#include <Pack/RPUtility.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

/**
 * @brief Layout pane wrapper (only the flags byte is used here)
 */
struct RPUtlLytPane {
    u8 pad[0xB7];
    u8 mFlags; // at 0xB7
};

/**
 * @brief Layout frame cursor state
 */
struct RPUtlLytFrameCursor {
    void* mpVTable;  // at 0x0
    void* mpResource; // at 0x4
    s32 mState;     // at 0x8
    s32 mPrevState; // at 0xC
    u32 mIndex;     // at 0x10
    s32 mMode;      // at 0x14
    s32 mSubState;  // at 0x18
    s32 mTimer;     // at 0x1C
    u8 mFlag;       // at 0x20
    u8 pad1[0x67];
    f32 mFloat88; // at 0x88
    f32 mFloat8C; // at 0x8C
    u8 pad2[0x80];
    f32 mFloat110; // at 0x110
    f32 mFloat114; // at 0x114
    u8 pad3[0x80];
    f32 mFloat198; // at 0x198
    f32 mFloat19C; // at 0x19C
    u8 pad4[0x18];
    RPUtlLytPane* mpPanes[3]; // at 0x1B8
    u8 pad5[0x68];
    f32 mFloat22C; // at 0x22C
    f32 mFloat230; // at 0x230
    u8 pad6[0x20];
    RPSysLayout* mpLayout; // at 0x254
};

/**
 * @brief Tests whether the cursor is in its initial state
 */
extern "C" int fn_801C9764(RPUtlLytFrameCursor* pCursor) {
    return pCursor->mState == 1;
}

/**
 * @brief Highlights one pane and clears the highlight of the others
 *
 * @param pCursor Cursor
 * @param index Pane index
 */
extern "C" void fn_801C970C(RPUtlLytFrameCursor* pCursor, u32 index) {
    pCursor->mIndex = index;

    for (int i = 0; i < 3; i++) {
        pCursor->mpPanes[i]->mFlags &= ~1;
    }

    RPUtlLytPane* pPane = pCursor->mpPanes[pCursor->mIndex];
    pPane->mFlags &= ~1;
    pPane->mFlags |= 1;
}



/**
 * @brief Tests whether any pane is missing
 *
 * @param pCursor Cursor
 * @return Whether any pane is missing
 */
static u32 isPanesNull(RPUtlLytFrameCursor* pCursor) {
    for (int i = 0; i < 3; i++) {
        if (pCursor->mpPanes[i] == NULL) {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Sets the cursor state if all panes are bound
 *
 * @param pCursor Cursor
 * @param mode Requested state
 */
extern "C" void fn_801C9778(RPUtlLytFrameCursor* pCursor, u32 mode) {
    if (isPanesNull(pCursor)) {
        return;
    }

    if (mode == 1) {
        pCursor->mState = 1;
    } else {
        pCursor->mState = 0;
    }
}

/**
 * @brief Draws the layout when the cursor is ready
 */
extern "C" void fn_801C97E0(RPUtlLytFrameCursor* pCursor) {
    if (isPanesNull(pCursor)) {
        return;
    }

    if (pCursor->mState == 1 || pCursor->mSubState == 2) {
        pCursor->mpLayout->draw();
    }
}

extern "C" void fn_801C8744(RPUtlLytFrameCursor* pCursor, u32 index);

/**
 * @brief Advances the cursor state machine and recalculates the layout
 */
extern "C" void fn_801C984C(RPUtlLytFrameCursor* pCursor) {
    if (isPanesNull(pCursor)) {
        return;
    }

    if (pCursor->mMode == 1) {
        if (pCursor->mPrevState == 1 && pCursor->mState == 0) {
            pCursor->mSubState = 2;
            pCursor->mTimer = 60;
        } else if (pCursor->mState == 1 && pCursor->mPrevState == 0) {
            pCursor->mSubState = 3;
            pCursor->mTimer = 0;
        }
    }

    if (pCursor->mState == 1 || (u32)(pCursor->mSubState - 2) <= 1) {
        fn_801C8744(pCursor, pCursor->mIndex);
    }

    pCursor->mpLayout->calc();
    pCursor->mPrevState = pCursor->mState;
}

extern "C" void fn_801C4034(void* pAccessor, const char* pName, void* pResource);

extern char lbl_80383830[];

/**
 * @brief Creates the layout and binds the cursor panes
 *
 * @param pCursor Cursor
 * @param pAccessor Layout resource accessor
 */
extern "C" void fn_801C9CFC(RPUtlLytFrameCursor* pCursor,
                           RPSysLytResAccessor* pAccessor) {
    if (RPSysProjectLocal::instance()->getPack() ==
        RPSysSceneCreator::EPackID_HealthPack) {
        fn_801C4034(pAccessor, lbl_80383830 + 0xA9, pCursor->mpResource);
    } else {
        fn_801C4034(pAccessor, lbl_80383830 + 0xBE, pCursor->mpResource);
    }

    pCursor->mpLayout =
        RPSysLayout::create(NULL, reinterpret_cast<RPSysLytResAccessor*>(
                                      pCursor->mpResource),
                            lbl_80383830 + 0xCD);
    pCursor->mpPanes[0] = reinterpret_cast<RPUtlLytPane*>(
        pCursor->mpLayout->findPane(lbl_80383830 + 0xE1));
    pCursor->mpPanes[1] = reinterpret_cast<RPUtlLytPane*>(
        pCursor->mpLayout->findPane(lbl_80383830 + 0xF1));
    pCursor->mpPanes[2] = reinterpret_cast<RPUtlLytPane*>(
        pCursor->mpLayout->findPane(lbl_80383830 + 0x101));

    if (!isPanesNull(pCursor)) {
        for (int i = 0; i < 3; i++) {
            RPUtlLytPane* pPane = pCursor->mpPanes[i];
            pPane->mFlags = (pPane->mFlags & 0xFB) | 4;
        }
    }
}

/**
 * @brief Creates the layout in the specified heap and binds the cursor panes
 *
 * @param pCursor Cursor
 * @param pAccessor Layout resource accessor
 * @param pHeap Heap to create the layout in
 */
extern "C" void fn_801C9B40(RPUtlLytFrameCursor* pCursor,
                           RPSysLytResAccessor* pAccessor, EGG::Heap* pHeap) {
    if (RPSysProjectLocal::instance()->getPack() ==
        RPSysSceneCreator::EPackID_HealthPack) {
        fn_801C4034(pAccessor, lbl_80383830 + 0xA9, pCursor->mpResource);
    } else {
        fn_801C4034(pAccessor, lbl_80383830 + 0xBE, pCursor->mpResource);
    }

    pCursor->mpLayout = RPSysLayout::create(
        pHeap, reinterpret_cast<RPSysLytResAccessor*>(pCursor->mpResource),
        lbl_80383830 + 0xCD);
    pCursor->mpPanes[0] =
        reinterpret_cast<RPUtlLytPane*>(pCursor->mpLayout->findPane(
            lbl_80383830 + 0xE1));
    pCursor->mpPanes[1] =
        reinterpret_cast<RPUtlLytPane*>(pCursor->mpLayout->findPane(
            lbl_80383830 + 0xF1));
    pCursor->mpPanes[2] =
        reinterpret_cast<RPUtlLytPane*>(pCursor->mpLayout->findPane(
            lbl_80383830 + 0x101));

    if (!isPanesNull(pCursor)) {
        for (int i = 0; i < 3; i++) {
            RPUtlLytPane* pPane = pCursor->mpPanes[i];
            pPane->mFlags = (pPane->mFlags & 0xFB) | 4;
        }
    }
}

extern "C" void fn_801C4074(RPUtlLytFrameCursor* pCursor);

extern char lbl_803C1B48[];

/**
 * @brief Destroys the layout cursor
 *
 * @return Destroyed cursor
 */
extern "C" RPUtlLytFrameCursor* fn_801C9C8C(RPUtlLytFrameCursor* pCursor) {
    fn_801C4074(pCursor);

    pCursor->mFloat88 = 0.0f;
    pCursor->mpVTable = lbl_803C1B48;
    pCursor->mFloat8C = 0.0f;
    pCursor->mFloat110 = 0.0f;
    pCursor->mFloat114 = 0.0f;
    pCursor->mFloat198 = 0.0f;
    pCursor->mFloat19C = 0.0f;
    pCursor->mFloat22C = 0.0f;
    pCursor->mFloat230 = 0.0f;
    pCursor->mpPanes[0] = NULL;
    pCursor->mpPanes[1] = NULL;
    pCursor->mpPanes[2] = NULL;
    return pCursor;
}

nw4r::math::VEC2 lbl_804BF6C8;
nw4r::math::VEC2 lbl_804BF6D0;
nw4r::math::VEC3 lbl_804A4880;

/**
 * @brief Initializes the cursor's global defaults
 */
extern "C" void fn_801C9E3C() {
    lbl_804BF6C8.x = 1000.0f;
    lbl_804BF6C8.y = 1000.0f;
    lbl_804BF6D0.x = 1.0f;
    lbl_804BF6D0.y = 1.0f;
    lbl_804A4880.x = 100.0f;
    lbl_804A4880.y = 100.0f;
    lbl_804A4880.z = 0.0f;
}
