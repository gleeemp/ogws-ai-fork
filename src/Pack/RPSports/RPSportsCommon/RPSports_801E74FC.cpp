#include <decomp/decomp.h>

#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytPicture.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsStaticMem.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801E7EB4.h>

extern "C" const char lbl_80386F48[];
extern "C" Unk801E7EB4Obj* lbl_804BF710;

/**
 * @brief Member function pointer target
 */
class CPtmfTarget {
public:
    void Method();
};

typedef void (CPtmfTarget::*Ptmf)();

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
    nw4r::lyt::Pane* pPane_0x2C;              // offset 0x2C, size 0x4
    void* pPane_0x30;              // offset 0x30, size 0x4
};
extern "C" void fn_801E7CD4(Unk801E7B78* pState);
extern "C" void fn_801E7D60(Unk801E7B78* pState);
extern "C" void fn_801E7DC0(Unk801E7B78* pState);
extern "C" void fn_801E7E20(Unk801E7B78* pState);

/**
 * @brief 3-float vector
 */
struct Vec3f {
    f32 x; // offset 0x0, size 0x4
    f32 y; // offset 0x4, size 0x4
    f32 z; // offset 0x8, size 0x4
};

extern "C" char* lbl_80386F38[];
extern "C" void fn_801E7CC0(Unk801E7B78* pState, u32 index);
extern "C" int fn_801E7E80(Unk801E7B78* pState, s32 index);
/**
 * @brief Enter/leave handler table of the player select state machine
 * @details Four states, two entries each (enter, leave). The advice state
 * machine in RPSportsPlayAdviceSound has its own, differently sized table,
 * so this is its own type.
 */
struct PlayerSelectHandlerTable {
    Ptmf entries[4];
};

extern "C" u8 lbl_803C25F8[];
extern PlayerSelectHandlerTable lbl_80386F08;
extern Ptmf __ptmf_null;
extern "C" void* fn_801C4074(void* pObj);

extern "C" void fn_801C4034(void* pAccessor, const char* pName, void* pResource);

/**
 * @brief Rewinds one animation to its start frame
 *
 * @param pAnmObj Animation object
 */
static inline void ResetAnmFrame(RPSysLytAnmObj* pAnmObj) {
    pAnmObj->mFrameCtrl.reset();
}

/**
 * @brief Stops the controller of one animation
 *
 * @param pAnmObj Animation object
 */
static inline void StopAnmFrame(RPSysLytAnmObj* pAnmObj) {
    pAnmObj->mFrameCtrl.stop();
}

/**
 * @brief Moves the controller of one animation to the specified frame
 *
 * @param pAnmObj Animation object
 * @param frame Frame to move to
 */
static inline void SetAnmFrame(RPSysLytAnmObj* pAnmObj, f32 frame) {
    pAnmObj->mFrameCtrl.setFrame(frame);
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
 * @brief Calls the "enter" member function pointer of the current state
 *
 * @param pState State data
 */
extern "C" void fn_801E7D60(Unk801E7B78* pState) {
    if (pState->arr_0x20[pState->field_0x0] != NULL) {
        (pState->pTarget->*pState->arr_0x20[pState->field_0x0])();
    }
}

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
 * @brief Resets the state machine data
 *
 * @param pState State data
 * @param value Initial value
 */
extern "C" void fn_801E7C9C(Unk801E7B78* pState, u32 value) {
    pState->field_0x4 = value;
    pState->field_0x0 = value;
    pState->field_0x8 = value;
    pState->field_0x10 = 1;
    pState->field_0x11 = 0;
    pState->field_0xC = 0;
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

    PlayerSelectHandlerTable handlers = lbl_80386F08;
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
    RPSysMessage* pMessage = lbl_804BF710->mpUnk74;

    if (player < 2) {
        pObj->pLayout->findTextBox(lbl_80386F48 + 0x44)
            ->setMessage(pMessage, player + 0x276, 0, 0);
    }
}

/**
 * @brief Initializes the animation objects of the player select entry
 *
 * @param pObj Object
 */
extern "C" void fn_801E780C(Unk801E7A58* pObj) {
    fn_801E7C9C(pObj->pState, 0);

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

/**
 * @brief Updates the animation and the pane position
 *
 * @param pObj Object
 */
extern "C" void fn_801E779C(Unk801E7A58* pObj) {
    fn_801E7CD4(pObj->pState);

    if (pObj->pState->field_0x0 != 0) {
        pObj->pPane_0x2C->SetTranslate(
            nw4r::math::VEC3(pObj->field_0xC, pObj->field_0x10, 0.0f));
        pObj->pLayout->calc();
    }
}

/**
 * @brief Empty function
 */
extern "C" void fn_801E7798() {}

/**
 * @brief Empty function
 */
extern "C" void fn_801E7794() {}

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
 * @brief Player select data of the current run
 * @details fn_801E9658 copies the record the player select scene fills in
 * (Unk801D46A0Info) onto the singleton word by word from 0x8, so the record
 * lies there. The singleton declares its words one by one, which keeps the
 * per-player arrays out of reach: this view reads them.
 */
static inline Unk801D46A0Info* GetConfirmInfo() {
    return (Unk801D46A0Info*)&lbl_804BF710->mUnk08;
}

/**
 * @brief Sets up the animation objects of one player entry
 *
 * @param pObj Object
 * @param value Whether the entry is active
 */
extern "C" void fn_801E74FC(Unk801E7A58* pObj, s32 value) {
    Unk801D46A0Info* pParams;

    if (value == 0) {
        fn_801E7CC0(pObj->pState, 0);
        return;
    }

    if (!fn_801E7E80(pObj->pState, 0)) {
        return;
    }

    pParams = GetConfirmInfo();
    const char* lampPanes[4] = {
        "P_lamp_00",
        "P_lamp_01",
        "P_lamp_02",
        "P_lamp_03",
    };
    for (s32 i = 0; i < 4; i++) {
        nw4r::lyt::Pane* pPane = pObj->pLayout->findPane(lampPanes[i]);
        pPane->UnbindAllAnimation(true);

        RPSysLayout::forceBindAnmObjToPane(pObj->arr_0x1C[i], pPane, true);
        pObj->arr_0x1C[i]->restart();

        EGG::CoreController* pCtrl = EGG::CoreControllerMgr::instance()->getNthController(
            pParams->mChannels[pObj->field_0x14]);
        if (i == pCtrl->getChannelID()) {
            pObj->arr_0x1C[i]->setRate(1.0f);
        } else {
            pObj->arr_0x1C[i]->setRate(0.0f);
        }
    }

    pObj->pLayout->findTextBox(lbl_80386F48 + 0x28)->setMessage(
        lbl_804BF710->mpUnk74, 0x280, 0,
        reinterpret_cast<const wchar_t*>(
            pParams->mEntries[pObj->field_0x14] + 0x68));

    if (lbl_804BF710->mUnk04 == 0) {
        pObj->pLayout->findPane(lbl_80386F48 + 0x32)->SetVisible(true);
        pObj->pLayout->findPane(lbl_80386F48 + 0x3A)->SetVisible(true);
        pObj->pLayout->findPane(lbl_80386F48 + 0x44)->SetVisible(false);
    } else {
        pObj->pLayout->findPane(lbl_80386F48 + 0x32)->SetVisible(false);
        pObj->pLayout->findPane(lbl_80386F48 + 0x3A)->SetVisible(false);
        pObj->pLayout->findPane(lbl_80386F48 + 0x44)->SetVisible(true);
    }

    fn_801E7CC0(pObj->pState, 1);
}
