#include <decomp/decomp.h>

#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytPicture.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

// Declarations of data defined in other units
extern "C" char lbl_803C25E8[];
extern "C" const char lbl_80386F48[];
extern "C" void* lbl_804BF708;
extern "C" void* lbl_804BF710;

// Declarations of functions defined in other units
extern "C" void* fn_801C348C();


/**
 * @brief Member function pointer target
 */
class CPtmfTarget {
public:
    void Method();
};

typedef void (CPtmfTarget::*Ptmf)();

/**
 * @brief Static memory manager object
 */
struct Unk801E7290 {
    void* vtable;         // offset 0x0, size 0x4
    u32 field_0x4;        // offset 0x4, size 0x4
    u32 field_0x8;        // offset 0x8, size 0x4
    u32 field_0xC;        // offset 0xC, size 0x4
    u32 field_0x10;       // offset 0x10, size 0x4
    u32 arr_0x14[0x23];   // offset 0x14, size 0x8C
    union {
        u32 field_0xA0;   // offset 0xA0, size 0x4
        u16 arr_0xA2[2];  // offset 0xA0, size 0x4
    };
    u16 arr_0xA4[2];      // offset 0xA4, size 0x4
    u16 field_0xA8;       // offset 0xA8, size 0x2
    u8 pad_0xAA[2];       // offset 0xAA, size 0x2
    u32 field_0xAC;       // offset 0xAC, size 0x4
    u32 field_0xB0;       // offset 0xB0, size 0x4
    u32 arr_0xB4[3];      // offset 0xB4, size 0xC
    u32 arr_0xC0[3];      // offset 0xC0, size 0xC
    u8 field_0xCC;        // offset 0xCC, size 0x1
    u8 pad_0xCD[3];       // offset 0xCD, size 0x3
};

/**
 * @brief State machine data
 */
struct Unk801E7B78 {
    u32 field_0x0;                // offset 0x0, size 0x4
    u32 field_0x4;                // offset 0x4, size 0x4
    u32 field_0x8;                // offset 0x8, size 0x4
    s32 field_0xC;                // offset 0xC, size 0x4
    u8 field_0x10;                // offset 0x10, size 0x1
    u8 field_0x11;                // offset 0x11, size 0x1
    u8 pad_0x12[2];               // offset 0x12, size 0x2
    CPtmfTarget* pTarget;         // offset 0x14, size 0x4
    Ptmf* arr_0x18;               // offset 0x18, size 0x4
    Ptmf* arr_0x1C;               // offset 0x1C, size 0x4
    Ptmf* arr_0x20;               // offset 0x20, size 0x4
    u32 count;                    // offset 0x24, size 0x4
};

/**
 * @brief Layout owner object
 */
struct Unk801E7A58 {
    void* vtable;                  // offset 0x0, size 0x4
    RPSysLytResAccessor* pAccessor; // offset 0x4, size 0x4
    Unk801E7B78* pState;           // offset 0x8, size 0x4
    f32 field_0xC;                 // offset 0xC, size 0x4
    f32 field_0x10;                // offset 0x10, size 0x4
    s32 field_0x14;                // offset 0x14, size 0x4
    RPSysLayout* pLayout;          // offset 0x18, size 0x4
    RPSysLytAnmObj* arr_0x1C[4];    // offset 0x1C, size 0x10
    void* pPane_0x2C;              // offset 0x2C, size 0x4
    void* pPane_0x30;              // offset 0x30, size 0x4
};

/**
 * @brief 3-word vector
 */
extern "C" void fn_801E72D0(Unk801E7290* pObj);
extern "C" void fn_801E7CD4(Unk801E7B78* pState);
extern "C" void fn_801E7D60(Unk801E7B78* pState);
extern "C" void fn_801E7DC0(Unk801E7B78* pState);
extern "C" void fn_801E7E20(Unk801E7B78* pState);

/**
 * @brief 3-word vector
 */
struct Vec3i {
    u32 x; // offset 0x0, size 0x4
    u32 y; // offset 0x4, size 0x4
    u32 z; // offset 0x8, size 0x4
};

/**
 * @brief 3-float vector
 */
struct Vec3f {
    f32 x; // offset 0x0, size 0x4
    f32 y; // offset 0x4, size 0x4
    f32 z; // offset 0x8, size 0x4
};

/**
 * @brief Deleting destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" Unk801E7290* fn_801E7290(Unk801E7290* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        delete pObj;
    }

    return pObj;
}

/**
 * @brief Sets the "initialized" flag
 *
 * @param pObj Object
 */
extern "C" void fn_801E73B0(Unk801E7290* pObj) {
    pObj->field_0xCC = 1;
}

/**
 * @brief Gets the two values for the specified slot
 *
 * @param pObj Object
 * @param slot Slot index
 * @param pValueA[out] First value
 * @param pValueB[out] Second value
 */
extern "C" void fn_801E73BC(Unk801E7290* pObj, u32* pValueA, u32* pValueB, u32 slot) {
    *pValueA = pObj->arr_0xB4[slot];
    *pValueB = pObj->arr_0xC0[slot];
}

/**
 * @brief Gets a 16-bit value
 *
 * @param pObj Object
 * @param index Index
 */
extern "C" u16 fn_801E73D8(Unk801E7290* pObj, u32 index) {
    return pObj->arr_0xA4[index];
}

/**
 * @brief Sets a 16-bit value
 *
 * @param pObj Object
 * @param value Value
 * @param index Index
 */
extern "C" void fn_801E73E8(Unk801E7290* pObj, u16 value, u32 index) {
    pObj->arr_0xA4[index] = value;
}

/**
 * @brief Converts an index and an offset to a byte value
 *
 * @param index Index
 * @param offset Offset
 */
extern "C" u8 fn_801E73F8(void* pThis, u32 index, u32 offset) {
    (void)pThis;
    return (u8)(offset + index * 3);
}

/**
 * @brief Copies two 3-word vectors into the slot tables
 *
 * @param pObj Object
 * @param pVecA First vector
 * @param pVecB Second vector
 */
extern "C" void fn_801E740C(Unk801E7290* pObj, Vec3i* pVecA, Vec3i* pVecB) {
    pObj->arr_0xB4[0] = pVecA->x;
    pObj->arr_0xC0[0] = pVecB->x;
    pObj->arr_0xB4[1] = pVecA->y;
    pObj->arr_0xC0[1] = pVecB->y;
    pObj->arr_0xB4[2] = pVecA->z;
    pObj->arr_0xC0[2] = pVecB->z;
}

/**
 * @brief Changes to a scene based on the current mode
 *
 * @param pObj Object
 */
extern "C" void fn_801E7440(Unk801E7290* pObj) {
    if (pObj->field_0xB0 < 3) {
        RPSysSceneCreator::instance()->changeSceneAfterFade(12, false);
    } else {
        RPSysSceneCreator::instance()->changeSceneAfterFade(13, false);
    }
}


/**
 * @brief Creates the static memory manager
 */
extern "C" void fn_801E74B0() {
    Unk801E7290* pObj = new Unk801E7290;

    if (pObj != NULL) {
        pObj->vtable = lbl_803C25E8;
        fn_801E72D0(pObj);
    }

    lbl_804BF708 = pObj;
}

/**
 * @brief Initializes the static memory manager
 *
 * @param pObj Object
 */
extern "C" void fn_801E72D0(Unk801E7290* pObj) {
    pObj->field_0x4 = 0;
    pObj->field_0x8 = 2;
    pObj->field_0xC = 0;
    pObj->field_0x10 = 0;
    pObj->arr_0x14[0] = 0;
    pObj->arr_0x14[1] = 0;
    pObj->arr_0x14[2] = 0;
    pObj->arr_0x14[3] = 0;
    pObj->arr_0x14[4] = 0;
    pObj->arr_0x14[5] = 0;
    pObj->arr_0x14[6] = 0;
    pObj->arr_0x14[7] = 0;
    pObj->arr_0x14[8] = 0;
    pObj->arr_0x14[9] = 0;
    pObj->arr_0x14[10] = 0;
    pObj->arr_0x14[11] = 0;
    pObj->arr_0x14[12] = 0;
    pObj->arr_0x14[13] = 0;
    pObj->arr_0x14[14] = 0;
    pObj->arr_0x14[15] = 0;
    pObj->arr_0x14[16] = 0;
    pObj->arr_0x14[17] = 0;
    pObj->arr_0x14[18] = 0;
    pObj->arr_0x14[19] = 0;
    pObj->arr_0x14[20] = 0;
    pObj->arr_0x14[21] = 0;
    pObj->arr_0x14[22] = 0;
    pObj->arr_0x14[23] = 0;
    pObj->arr_0x14[24] = 0;
    pObj->arr_0x14[25] = 0;
    pObj->arr_0x14[26] = 0;
    pObj->arr_0x14[27] = 0;
    pObj->arr_0x14[28] = 0;
    pObj->arr_0x14[29] = 0;
    pObj->arr_0x14[30] = 0;
    pObj->arr_0x14[31] = 0;
    pObj->arr_0x14[32] = 0;
    pObj->arr_0x14[33] = 0;
    pObj->arr_0x14[34] = 0;
    pObj->field_0xA0 = 0;
    pObj->field_0xAC = 0;
    pObj->field_0xB0 = 0;
    pObj->arr_0xA4[0] = 0;
    pObj->arr_0xB4[0] = 0;
    pObj->arr_0xC0[0] = 0;
    pObj->arr_0xA4[1] = 0;
    pObj->arr_0xB4[1] = 1;
    pObj->arr_0xC0[1] = 0;
    pObj->field_0xA8 = 0;
    pObj->arr_0xB4[2] = 2;
    pObj->arr_0xC0[2] = 0;
    pObj->field_0xCC = 0;
}

/**
 * @brief Sets a 16-bit value for the current slot
 *
 * @param pObj Object
 * @param value Value
 */
extern "C" void fn_801E746C(Unk801E7290* pObj, u16 value) {
    pObj->arr_0xA2[1 + pObj->field_0xB0] = value;
}

/**
 * @brief Gets a value from the 2D table
 *
 * @param pObj Object
 * @param row Row
 * @param col Column
 */
extern "C" u32 fn_801E7480(Unk801E7290* pObj, u32 row, u32 col) {
    return ((u32(*)[4])pObj->arr_0x14)[row][col];
}

/**
 * @brief Sets a value in the 2D table
 *
 * @param pObj Object
 * @param value Value
 * @param row Row
 * @param col Column
 */
extern "C" void fn_801E7498(Unk801E7290* pObj, u32 value, u32 row, u32 col) {
    ((u32(*)[4])pObj->arr_0x14)[row][col] = value;
}

/**
 * @brief Draws the layout if it is active
 *
 * @param pObj Object
 */
extern "C" void fn_801E7778(Unk801E7A58* pObj) {
    if (pObj->pState->field_0x0 != 0) {
        pObj->pLayout->draw();
    }
}

/**
 * @brief Empty function
 */
extern "C" void fn_801E7794() {}

/**
 * @brief Empty function
 */
extern "C" void fn_801E7798() {}

/**
 * @brief Updates the animation and the pane position
 *
 * @param pObj Object
 */
extern "C" void fn_801E779C(Unk801E7A58* pObj) {
    fn_801E7CD4(pObj->pState);

    if (pObj->pState->field_0x0 != 0) {
        Vec3f vec;
        Vec3f* pDst = (Vec3f*)((u8*)pObj->pPane_0x2C + 0x2C);

        vec.y = pObj->field_0x10;
        vec.x = pObj->field_0xC;
        vec.z = 0.0f;

        pDst->x = vec.x;
        pDst->y = vec.y;
        pDst->z = vec.z;
        pObj->pLayout->calc();
    }
}

/**
 * @brief Initializes the state machine data
 *
 * @param pState State data
 * @param pTarget Member function target
 * @param count Number of states
 */
extern "C" Unk801E7B78* fn_801E7B78(Unk801E7B78* pState, CPtmfTarget* pTarget, u32 count) {
    pState->count = count;
    pState->pTarget = pTarget;
    pState->arr_0x18 = new Ptmf[pState->count];
    pState->arr_0x1C = new Ptmf[pState->count];
    pState->arr_0x20 = new Ptmf[pState->count];

    for (s32 i = 0; i < (s32)pState->count; i++) {
        pState->arr_0x18[i] = NULL;
        pState->arr_0x1C[i] = NULL;
        pState->arr_0x20[i] = NULL;
    }

    return pState;
}

/**
 * @brief Stores two member function pointers at the specified state
 *
 * @param pState State data
 * @param pEnter Enter function
 * @param pLeave Leave function
 * @param index State index
 */
extern "C" void fn_801E7C58(Unk801E7B78* pState, const Ptmf& rEnter,
                            const Ptmf& rLeave, u32 index) {
    pState->arr_0x18[index] = rEnter;
    pState->arr_0x1C[index] = rLeave;
}

/**
 * @brief Initializes a member function pointer
 *
 * @param pPtr Pointer
 * @param pFunc Function
 */
extern "C" void fn_801E7C9C(Ptmf* pPtr, u32 value) {
    ((u32*)pPtr)[1] = value;
    ((u32*)pPtr)[0] = value;
    ((u32*)pPtr)[2] = value;
    ((u8*)pPtr)[0x10] = 1;
    ((u8*)pPtr)[0x11] = 0;
    ((u32*)pPtr)[3] = 0;
}

/**
 * @brief Sets the current state
 *
 * @param pState State data
 * @param index State index
 */
extern "C" void fn_801E7CC0(Unk801E7B78* pState, u32 index) {
    pState->field_0x8 = index;
    pState->field_0x10 = 1;
    pState->field_0x11 = 1;
}

/**
 * @brief Runs the state machine for one step
 *
 * @param pState State data
 */
// TODO(fork): dont_inline stands in for the calls to fn_801E7D60, fn_801E7E20 and fn_801E7DC0, which
// -inline deferred inlines into fn_801E7CD4 (it is their only caller).
#pragma dont_inline on
extern "C" void fn_801E7CD4(Unk801E7B78* pState) {
    if (pState->field_0x10 != 0) {
        if (pState->field_0x11 != 0) {
            fn_801E7D60(pState);
        }

        pState->field_0x4 = pState->field_0x0;
        pState->field_0x0 = pState->field_0x8;
        pState->field_0x10 = 0;
        pState->field_0xC = 0;
        fn_801E7E20(pState);
    }

    fn_801E7DC0(pState);

    if (pState->field_0xC < 0x7FFFFFFF) {
        pState->field_0xC++;
    }
}
#pragma dont_inline off

/**
 * @brief Calls the "enter" member function pointer of the current state
 *
 * @param pState State data
 */
extern "C" void fn_801E7D60(Unk801E7B78* pState) {
    if (pState->arr_0x20[pState->field_0x0] != NULL) {
        (pState->pTarget->*pState->arr_0x20[pState->field_0x0])();
    }
}

/**
 * @brief Calls the "update" member function pointer of the current state
 *
 * @param pState State data
 */
extern "C" void fn_801E7DC0(Unk801E7B78* pState) {
    if (pState->arr_0x1C[pState->field_0x0] != NULL) {
        (pState->pTarget->*pState->arr_0x1C[pState->field_0x0])();
    }
}

/**
 * @brief Calls the "leave" member function pointer of the current state
 *
 * @param pState State data
 */
extern "C" void fn_801E7E20(Unk801E7B78* pState) {
    if (pState->arr_0x18[pState->field_0x0] != NULL) {
        (pState->pTarget->*pState->arr_0x18[pState->field_0x0])();
    }
}

/**
 * @brief Tests whether the specified state index is the current one
 *
 * @param pState State data
 * @param index State index
 */
extern "C" int fn_801E7E80(Unk801E7B78* pState, s32 index) {
    int result = 0;

    if (index == (s32)pState->field_0x0) {
        if (index == (s32)pState->field_0x8 || pState->field_0x10 == 0) {
            result = 1;
        }
    }

    return result;
}

/**
 * @brief Enter/leave handler table of the player select state machine
 */
struct HandlerTable {
    Ptmf entries[4];
};

extern "C" u8 lbl_803C25F8[];
extern HandlerTable lbl_80386F08;
extern Ptmf __ptmf_null;
extern "C" void* fn_801C4074(void* pObj);

/**
 * @brief Constructor
 *
 * @param pObj Object
 * @param player Player index
 */
extern "C" Unk801E7A58* fn_801E7A58(Unk801E7A58* pObj, s32 player) {
    fn_801C4074(pObj);

    pObj->vtable = lbl_803C25F8;

    Unk801E7B78* pState = (Unk801E7B78*)::operator new(0x28);
    if (pState != NULL) {
        pState = fn_801E7B78(pState, (CPtmfTarget*)pObj, 2);
    }
    pObj->pState = pState;

    HandlerTable handlers = lbl_80386F08;
    Ptmf null = __ptmf_null;
    handlers.entries[0] = null;
    handlers.entries[1] = null;

    Ptmf* pEntry = handlers.entries;
    for (s32 i = 0; i < 2; i++) {
        fn_801E7C58(pObj->pState, pEntry[0], pEntry[1], i);
        pEntry += 2;
    }

    pObj->field_0x14 = player;
    return pObj;
}

extern "C" void fn_801C4034(void* pAccessor, const char* pName, void* pResource);

/**
 * @brief Creates the layout and animation objects of the player select entry
 *
 * @param pObj Object
 * @param pAccessor Layout resource accessor
 */
extern "C" void fn_801E7934(Unk801E7A58* pObj, void* pAccessor) {
    s32 i;

    fn_801C4034(pAccessor, lbl_80386F48 + 0x4B, pObj->pAccessor);

    pObj->pLayout = RPSysLayout::create(NULL, pObj->pAccessor, lbl_80386F48 + 0x5C);

    for (i = 0; i < 4; i++) {
        pObj->arr_0x1C[i] = pObj->pLayout->createAnmObj(
            NULL, pObj->pAccessor, lbl_80386F48 + 0x72);
    }

    pObj->pPane_0x2C = pObj->pLayout->findPane(lbl_80386F48 + 0x95);
    pObj->pPane_0x30 = pObj->pLayout->findPane(lbl_80386F48 + 0x9F);

    pObj->pLayout->findPicture(lbl_80386F48 + 0xA7)->applyPlayerColor(
        pObj->field_0x14);
    pObj->pLayout->findPicture(lbl_80386F48 + 0xAF)->applyPlayerColor(
        pObj->field_0x14);

    s32 player = pObj->field_0x14;
    RPSysMessage* pMessage = *(RPSysMessage**)((u8*)lbl_804BF710 + 0x74);

    if (player < 2) {
        pObj->pLayout->findTextBox(lbl_80386F48 + 0x44)
            ->setMessage(pMessage, player + 0x276, 0, 0);
    }
}

/**
 * @brief Animation controller, as seen by this unit
 */
struct RPSysFrameCtrlView {
    u8 mPlayMode;    // offset 0x0, size 0x1
    u8 mFlags;       // offset 0x1, size 0x1
    s16 mIsEnabled;  // offset 0x2, size 0x2
    s16 mStartFrame; // offset 0x4, size 0x2
    s16 mEndFrame;   // offset 0x6, size 0x2
    s16 mLoopFrame;  // offset 0x8, size 0x2
    f32 mUpdateRate; // offset 0xC, size 0x4
    f32 mFrame;      // offset 0x10, size 0x4
};

/**
 * @brief Layout animation object, as seen by this unit
 */
struct RPSysLytAnmObjView {
    u8 pad_00[0x4];           // offset 0x0, size 0x4
    RPSysFrameCtrlView mCtrl; // offset 0x4, size 0x14
};

/**
 * @brief Rewinds one animation to its start frame
 *
 * @param pAnmObj Animation object
 */
static inline void ResetAnmFrame(RPSysLytAnmObj* pAnmObj) {
    RPSysFrameCtrlView* pFrameCtrl = &((RPSysLytAnmObjView*)pAnmObj)->mCtrl;

    pFrameCtrl->mFrame = (f32)pFrameCtrl->mStartFrame;
    pFrameCtrl->mFlags = 0;
}

/**
 * @brief Stops the controller of one animation
 *
 * @param pAnmObj Animation object
 */
static inline void StopAnmFrame(RPSysLytAnmObj* pAnmObj) {
    ((RPSysLytAnmObjView*)pAnmObj)->mCtrl.mIsEnabled = 0;
}

/**
 * @brief Moves the controller of one animation to the specified frame
 *
 * @param pAnmObj Animation object
 * @param frame Frame to move to
 */
static inline void SetAnmFrame(RPSysLytAnmObj* pAnmObj, f32 frame) {
    ((RPSysLytAnmObjView*)pAnmObj)->mCtrl.mFrame = frame;
}

/**
 * @brief Initializes the animation objects of the player select entry
 *
 * @param pObj Object
 */
extern "C" void fn_801E780C(Unk801E7A58* pObj) {
    fn_801E7C9C((Ptmf*)pObj->pState, 0);

    ResetAnmFrame(pObj->arr_0x1C[0]);
    StopAnmFrame(pObj->arr_0x1C[0]);
    SetAnmFrame(pObj->arr_0x1C[0], 0.0f);
    ResetAnmFrame(pObj->arr_0x1C[1]);
    StopAnmFrame(pObj->arr_0x1C[1]);
    SetAnmFrame(pObj->arr_0x1C[1], 0.0f);
    ResetAnmFrame(pObj->arr_0x1C[2]);
    StopAnmFrame(pObj->arr_0x1C[2]);
    SetAnmFrame(pObj->arr_0x1C[2], 0.0f);
    ResetAnmFrame(pObj->arr_0x1C[3]);
    StopAnmFrame(pObj->arr_0x1C[3]);
    SetAnmFrame(pObj->arr_0x1C[3], 0.0f);

    pObj->pLayout->unbindAllAnmObj();

    pObj->field_0xC = EGG::Vector2f::zero.x;
    pObj->field_0x10 = EGG::Vector2f::zero.y;
}
