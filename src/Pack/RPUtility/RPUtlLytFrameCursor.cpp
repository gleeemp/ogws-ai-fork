#include <Pack/RPUtility.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>
#include <string.h>

/**
 * @brief Layout pane wrapper (only the flags byte is used here)
 */
struct RPUtlLytPane {
    u8 pad0[0x2C];
    f32 mX;   // at 0x2C
    f32 mY;   // at 0x30
    f32 mZ;   // at 0x34
    u8 pad1[0x7C];
    u8 mAlpha; // at 0xB4
    u8 pad2[2];
    u8 mFlags; // at 0xB7
};

/**
 * @brief One cursor animation slot: a flag byte, a name and its transform
 */
struct RPUtlLytAnim {
    u8 mFlag;         // at 0x0
    char mName[0x64]; // at 0x1
    f32 mFloats[7];   // at 0x68
    u8 mByte84;       // at 0x84
    u8 mByte85;       // at 0x85
};

/**
 * @brief Layout frame cursor state
 */
struct RPUtlLytFrameCursor {
    void* mpVTable;   // at 0x0
    void* mpResource; // at 0x4
    s32 mState;       // at 0x8
    s32 mPrevState;   // at 0xC
    u32 mIndex;       // at 0x10
    s32 mMode;        // at 0x14
    s32 mSubState;    // at 0x18
    s32 mTimer;       // at 0x1C
    RPUtlLytAnim mAnims[3];   // at 0x20
    RPUtlLytPane* mpPanes[3]; // at 0x1B8
    u8 pad5[0x68];           // at 0x1C4
    f32 mFloat22C;           // at 0x22C
    f32 mFloat230;           // at 0x230
    f32 mFloat234;           // at 0x234
    f32 mFloat238;           // at 0x238
    f32 mFloat23C;           // at 0x23C
    f32 mFloat240;           // at 0x240
    f32 mFloat244;           // at 0x244
    u8 mByte248;             // at 0x248
    u8 mByte249;             // at 0x249
    u8 pad7[2];              // at 0x24A
    s32 mField24C;           // at 0x24C
    s32 mField250;           // at 0x250
    RPSysLayout* mpLayout;   // at 0x254
};

extern nw4r::math::VEC2 lbl_804BF6C8;
extern nw4r::math::VEC2 lbl_804BF6D0;
extern nw4r::math::VEC3 lbl_804A4880;
extern char lbl_80383830[];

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


/**
 * @brief Advances the cursor state machine and recalculates the layout
 */
extern "C" void fn_801C8744(RPUtlLytFrameCursor* pCursor, u32 index);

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

extern char lbl_80383830[];

/**
 * @brief Resets the cursor animation state
 *
 * @param pCursor Cursor
 */
extern "C" void fn_801C9950(RPUtlLytFrameCursor* pCursor) {
    if (isPanesNull(pCursor)) {
        return;
    }

    if (!isPanesNull(pCursor)) {
        pCursor->mState = 0;
    }

    fn_801C970C(pCursor, 0);

    pCursor->mFloat22C = lbl_804BF6C8.x;
    pCursor->mFloat230 = lbl_804BF6C8.y;
    pCursor->mFloat234 = lbl_804BF6D0.x;
    pCursor->mFloat238 = lbl_804BF6D0.y;
    pCursor->mFloat23C = lbl_804A4880.x;
    pCursor->mFloat240 = lbl_804A4880.y;
    pCursor->mFloat244 = lbl_804A4880.z;
    pCursor->mField24C = 0;
    pCursor->mField250 = 0x23;
    pCursor->mPrevState = 0;
    pCursor->mMode = 1;

    pCursor->mAnims[0].mFlag = 0;
    strcpy(pCursor->mAnims[0].mName, lbl_80383830 + 0xA8);

    pCursor->mAnims[1].mFlag = 0;
    strcpy(pCursor->mAnims[1].mName, lbl_80383830 + 0xA8);

    pCursor->mSubState = 1;
    pCursor->mTimer = 0;

    pCursor->mAnims[1].mFlag = 0;
    strcpy(pCursor->mAnims[1].mName, lbl_80383830 + 0xA8);
    pCursor->mAnims[0].mFlag = 0;
    strcpy(pCursor->mAnims[0].mName, lbl_80383830 + 0xA8);
    pCursor->mAnims[2].mFlag = 0;
    strcpy(pCursor->mAnims[2].mName, lbl_80383830 + 0xA8);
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

    pCursor->mAnims[0].mFloats[0] = 0.0f;
    pCursor->mpVTable = lbl_803C1B48;
    pCursor->mAnims[0].mFloats[1] = 0.0f;
    pCursor->mAnims[1].mFloats[0] = 0.0f;
    pCursor->mAnims[1].mFloats[1] = 0.0f;
    pCursor->mAnims[2].mFloats[0] = 0.0f;
    pCursor->mAnims[2].mFloats[1] = 0.0f;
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
