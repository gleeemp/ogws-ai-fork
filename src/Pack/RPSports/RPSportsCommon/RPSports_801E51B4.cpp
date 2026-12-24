#include <decomp/decomp.h>

#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSystem/RPSysPlayerSelectScene.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSports/RPSportsCommon/Unk801CBB00.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysController.h>

#include <nw4r/math.h>

#include <egg/core/eggController.h>
#include <egg/gfxe/eggScreen.h>

struct Unk801E51B4;

// Declarations of functions defined in other units
extern "C" s32 fn_801CE28C(void* pObj, const f32* pVec, void* pLayout);
extern "C" void fn_801E6014(Unk801E51B4* pObj);
extern "C" void fn_801E59FC(Unk801E51B4* pObj);
extern "C" u8 lbl_80386A18[];

/**
 * @brief Sub-object with a virtual table, as seen by this unit
 *
 * TODO(fork): R13 stand-in. 0x134 holds an RPUtlLytFrameCursor (constructed by
 * fn_801C9C8C) and 0x38C the layout-animation object of RPUtl_801C9E7C.cpp
 * (constructed by fn_801CB3B8); both of those classes keep their vtable pointer
 * as a plain member, so the virtual calls cannot be written through them
 * without changing those units.
 */
struct RPSportsVSub {
    virtual void v0(s32 value); // at 0x0
    virtual void v1();          // at 0x4
    virtual void v2();          // at 0x8
    virtual void v3();          // at 0xC
};

/**
 * @brief Pair of flags kept for each player slot
 */
struct RPSportsFlagPair {
    u8 mSelected; // at 0x0
    u8 mOther;    // at 0x1
};

/**
 * @brief Animation object, as seen by this unit
 */
struct RPSportsAnmEntry {
    u8 unk_00[0x30];         // at 0x0
    u32 field_30;            // at 0x30
    u8 unk_34[0xB4 - 0x34];   // at 0x34
    u8 field_B4;             // at 0xB4
    u8 field_B5;             // at 0xB5
    u8 field_B6;             // at 0xB6
};

/**
 * @brief Detailed view of the 0x610-byte player-select menu object
 *
 * The class is RPSportsPlayerSelectMenu (RPSysPlayerSelectScene.h), the type
 * the scene and the global lbl_804BF700 use; this unit needs its embedded
 * sub-objects and fields, which that header does not model yet.
 */
struct Unk801E51B4 {
    void* mpVTable;                // at 0x0
    s32 field_004;                 // at 0x4
    RPSysLytTextBox* mpTextBoxes[13]; // at 0x8
    u8 unk_03C[0x6C - 0x3C];      // at 0x3C
    s32 field_06C;                 // at 0x6C
    void* field_070;               // at 0x70
    RPSportsAnmEntry* anmObjs[13]; // at 0x74
    RPSportsAnmEntry* field_A8;    // at 0xA8
    RPSportsAnmEntry* anmObjs2[6]; // at 0xAC
    nw4r::lyt::Pane* field_C4[7];  // at 0xC4
    RPSysLytAnmObj* field_E0[5];   // at 0xE0
    s32 field_F4;                  // at 0xF4
    s32 field_F8;                  // at 0xF8
    s32 field_FC;                  // at 0xFC
    s32 field_100;                 // at 0x100
    u8 field_104;                  // at 0x104
    u8 field_105;                  // at 0x105
    u8 unk_106[0x2];               // at 0x106
    s32 field_108;                 // at 0x108
    u8 field_10C;                  // at 0x10C
    u8 unk_10D[0x3];               // at 0x10D
    void* field_110;               // at 0x110
    nw4r::lyt::Pane* field_114;    // at 0x114
    EGG::Vector2f field_118;       // at 0x118
    u8 unk_120[0x8];               // at 0x120
    RPSysLayout* pLayout;          // at 0x128
    void* field_12C;               // at 0x12C
    RPSysLytAnmObj* field_130;     // at 0x130
    RPSportsVSub sub_134;          // at 0x134
    u8 unk_138[0x254];             // at 0x138
    RPSportsVSub sub_38C;          // at 0x38C
    u8 unk_390[0x5DC - 0x390];     // at 0x390
    RPSysMessage* mpMessage;      // at 0x5DC
    RPSysLytResAccessor* field_5E0; // at 0x5E0
    union {
        RPSportsFlagPair flags[6]; // at 0x5E4
        u8 flagBytes[12];          // at 0x5E4
    };
    s32 field_5F0;                 // at 0x5F0
    s32 field_5F4;                 // at 0x5F4
    s32 field_5F8;                 // at 0x5F8
    f32 field_5FC;                 // at 0x5FC
    f32 field_600;                 // at 0x600
    s32 field_604;                 // at 0x604
    s32 field_608;                 // at 0x608
    u8 field_60C;                  // at 0x60C
};

/**
 * @brief Stores the controlled indices
 *
 * @param pObj Object
 * @param controller Controller index
 * @param player Player index
 */
extern "C" void fn_801E51B4(Unk801E51B4* pObj, s32 controller, s32 player) {
    pObj->field_5F4 = controller;
    pObj->field_5F8 = player;
}

/**
 * @brief Tests whether a player slot is selected
 *
 * @param pObj Object
 * @param index Player slot index
 */
extern "C" u8 fn_801E5348(Unk801E51B4* pObj, s32 index) {
    return pObj->flags[index].mSelected;
}

/**
 * @brief Sets the selection flags of one player slot
 *
 * @param pObj Object
 * @param index Player slot index
 * @param selected Whether the slot is selected
 */
extern "C" void fn_801E5358(Unk801E51B4* pObj, s32 index, u32 selected) {
    if (selected == 1) {
        pObj->flags[index].mSelected = 1;
        pObj->flags[index].mOther = 0;
    } else {
        pObj->flags[index].mSelected = 0;
        pObj->flags[index].mOther = 1;
    }
}

/**
 * @brief Tests whether the object is in state 2
 *
 * @param pObj Object
 */
extern "C" BOOL fn_801E53D8(Unk801E51B4* pObj) {
    return pObj->field_004 == 2;
}

/**
 * @brief Tests whether the object is in state 3
 *
 * @param pObj Object
 */
extern "C" BOOL fn_801E53EC(Unk801E51B4* pObj) {
    return pObj->field_004 == 3;
}

/**
 * @brief Draws the layout
 *
 * @param pObj Object
 */
extern "C" void fn_801E6D10(Unk801E51B4* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Empty function
 */
extern "C" void fn_801E6CBC() {}

/**
 * @brief Converts a position to normalized screen coordinates
 *
 * @param pOut Output position
 * @param pIn Input position
 */
extern "C" void fn_801E51C0(f32* pOut, Unk801E51B4*, const f32* pIn)
    DECOMP_DONT_INLINE {
    pOut[0] = pIn[0] / (f32)(u16)((u32)EGG::Screen::GetSizeXMax() >> 1);
    pOut[1] = pIn[1] / (f32)(u16)((u32)EGG::Screen::GetSizeYMax() >> 1);
}

/**
 * @brief Resets the object
 *
 * @param pObj Object
 */
extern "C" void fn_801E5398(Unk801E51B4* pObj) {
    fn_801E6014(pObj);
    fn_801E59FC(pObj);
    pObj->field_60C = 0;
    pObj->field_004 = 0;
}

/**
 * @brief Clamps an index into the range of the current mode
 *
 * @param pObj Object
 * @param index Index to clamp
 */
extern "C" s32 fn_801E54D0(Unk801E51B4* pObj, s32 index) {
    s32 state = pObj->field_5F0;
    s32 lower;
    s32 upper;

    if (state == 5) {
        return index;
    }

    if (state == 0) {
        lower = state;
        upper = state + 1;
    } else if (state == 1) {
        lower = state;
        upper = state + 2;
    } else {
        lower = state + 1;
        upper = state + 2;
    }

    if (lower <= index && index < upper) {
        return index;
    }
    return 6;
}

extern "C" s32 fn_801E5534(Unk801E51B4* pObj, s32 index, s32 direction)
    DECOMP_DONT_INLINE;

/**
 * @brief Selects the next menu index from the controller input
 *
 * @param pObj Object
 * @param index Current index, returned when no direction is held
 * @return New index
 */
extern "C" s32 fn_801E559C(Unk801E51B4* pObj, s32 index) {
    if (pObj->field_105 == 1) {
        s32 dir = pObj->field_604;
        s32 cursor = pObj->field_FC / 2;

        if (((RPSysCoreController*)EGG::CoreControllerMgr::instance()
                 ->getNthController(pObj->field_5F4))
                ->getCursorHold() &
            (EGG::cCORE_BUTTON_UP | EGG::cCORE_FSSTICK_UP)) {
            cursor--;
        }
        if (((RPSysCoreController*)EGG::CoreControllerMgr::instance()
                 ->getNthController(pObj->field_5F4))
                ->getCoreStatus()
                ->getTrigger() &
            (EGG::cCORE_BUTTON_LEFT | EGG::cCORE_FSSTICK_LEFT)) {
            if (dir == 1) {
                dir--;
            }
        }
        if (((RPSysCoreController*)EGG::CoreControllerMgr::instance()
                 ->getNthController(pObj->field_5F4))
                ->getCoreStatus()
                ->getTrigger() &
            (EGG::cCORE_BUTTON_RIGHT | EGG::cCORE_FSSTICK_RIGHT)) {
            if (dir == 0) {
                dir++;
            }
        }
        if (((RPSysCoreController*)EGG::CoreControllerMgr::instance()
                 ->getNthController(pObj->field_5F4))
                ->getCursorHold() &
            (EGG::cCORE_BUTTON_DOWN | EGG::cCORE_FSSTICK_DOWN)) {
            cursor++;
        }

        if (pObj->field_60C == 0 && pObj->field_FC == 12 &&
            cursor != pObj->field_FC / 2) {
            s32 value;
            if (pObj->flags[0].mSelected == 1) {
                value = 1;
                pObj->field_604 = 1;
            } else {
                value = 0;
                pObj->field_604 = 0;
            }
            pObj->field_FC = value;
            pObj->field_60C = 1;
            return value;
        }

        s32 dirMod = (dir + 2) % 2;
        s32 mod = (cursor + 7) % 7;
        if (mod != 6) {
            pObj->field_604 = dirMod;
        }
        s32 result = fn_801E5534(pObj, mod, pObj->field_FC / 2);
        if (result == 6) {
            dirMod = 0;
        }
        result = dirMod + result * 2;
        pObj->field_FC = result;
        return result;
    }

    if ((((RPSysCoreController*)EGG::CoreControllerMgr::instance()
              ->getNthController(pObj->field_5F4))
             ->getCursorHold() &
         (EGG::cCORE_BUTTON_UP | EGG::cCORE_FSSTICK_UP)) ||
        (((RPSysCoreController*)EGG::CoreControllerMgr::instance()
              ->getNthController(pObj->field_5F4))
             ->getCursorHold() &
         (EGG::cCORE_BUTTON_DOWN | EGG::cCORE_FSSTICK_DOWN)) ||
        (((RPSysCoreController*)EGG::CoreControllerMgr::instance()
              ->getNthController(pObj->field_5F4))
             ->getCursorHold() &
         (EGG::cCORE_BUTTON_LEFT | EGG::cCORE_FSSTICK_LEFT)) ||
        (((RPSysCoreController*)EGG::CoreControllerMgr::instance()
              ->getNthController(pObj->field_5F4))
             ->getCursorHold() &
         (EGG::cCORE_BUTTON_RIGHT | EGG::cCORE_FSSTICK_RIGHT))) {
        s32 value = pObj->field_F8;
        pObj->field_105 = 1;
        pObj->field_FC = value;
        if (value != 12) {
            pObj->field_604 = value % 2;
        }
        return value;
    }
    return index;
}
/**
 * @brief Resolves an index for the current mode and direction
 *
 * @param pObj Object
 * @param index Index
 * @param direction Direction
 */
extern "C" s32 fn_801E5534(Unk801E51B4* pObj, s32 index, s32 direction)
    DECOMP_DONT_INLINE {
    s32 state = pObj->field_5F0;

    if (state == 5 || index == direction) {
        return index;
    }

    if (state == 1) {
        if (direction == 6) {
            if (index == 0) {
                return state;
            }
            return state + 1;
        }
        return fn_801E54D0(pObj, index);
    }

    if (direction == 6) {
        if (state == 0) {
            return state;
        }
        return state + 1;
    }
    return 6;
}

/**
 * @brief Converts a menu index to a slot index for the current mode
 *
 * @param pObj Object
 * @param index Menu index
 */
extern "C" s32 fn_801E5804(Unk801E51B4* pObj, s32 index) {
    s32 state;
    s32 lower;
    s32 upper;

    if (index == 12 || pObj->field_5F0 == 5) {
        return index;
    }

    state = pObj->field_5F0;

    if (state == 0) {
        lower = state * 2;
        upper = (state + 1) * 2;
    } else if (state == 1) {
        lower = state * 2;
        upper = (state + 2) * 2;
    } else {
        lower = (state + 1) * 2;
        upper = (state + 2) * 2;
    }

    if (lower <= index && index < upper) {
        return index;
    }
    return -1;
}

/**
 * @brief Resolves the slot of a cursor position
 *
 * @param pObj Object
 * @param pPos Cursor position
 */
extern "C" s32 fn_801E5880(Unk801E51B4* pObj, const nw4r::math::VEC2* pPos) DECOMP_DONT_INLINE {
    nw4r::math::VEC2 pos = *pPos;

    return fn_801E5804(pObj,
                       fn_801CE28C(pObj->field_070, &pos.x, pObj->pLayout));
}

//! Global object created by this unit
extern "C" RPSportsPlayerSelectMenu* lbl_804BF700;

//! Virtual table of the object created by this unit
extern "C" char lbl_803C25C8[];

extern "C" u8 fn_801E5400(Unk801E51B4* pObj);
extern "C" void fn_801E6B54(Unk801E51B4* pObj);
extern "C" void fn_801C9C8C(void* pObj);
extern "C" void fn_801CB3B8(void* pObj);
extern "C" void fn_801C8A08(void* pObj, void* pArg);
extern "C" void fn_801CA3DC(void* pObj, void* pData);

/**
 * @brief Creates the layout resource accessor and resets the state
 *
 * @param pObj Object
 */
extern "C" void fn_801E6FF4(Unk801E51B4* pObj) {
    pObj->field_5E0 = RPSysLytResAccessor::create();
    pObj->field_5F4 = 0;
    pObj->field_5F8 = 0;
    pObj->field_5F0 = 5;
}

/**
 * @brief Deletes the object when requested
 *
 * @param pBlock Object
 * @param flag Whether to delete it
 * @return Object
 */
extern "C" void* fn_801E703C(void* pBlock, s32 flag) {
    if (pBlock != NULL && flag > 0) {
        ::operator delete(pBlock);
    }
    return pBlock;
}

/**
 * @brief Destroys the global object
 */
extern "C" void fn_801E707C() {
    delete lbl_804BF700;
    lbl_804BF700 = NULL;
}

/**
 * @brief Creates the global object
 */
extern "C" void fn_801E70C0() {
    Unk801E51B4* pObj = (Unk801E51B4*)::operator new(0x610);

    if (pObj != NULL) {
        pObj->mpVTable = lbl_803C25C8;
        fn_801C9C8C(&pObj->sub_134);
        fn_801CB3B8(&pObj->sub_38C);
    }
    lbl_804BF700 = (RPSportsPlayerSelectMenu*)pObj;
}

/**
 * @brief Releases the virtual sub-objects
 *
 * @param pObj Object
 */
extern "C" void fn_801E6CC0(Unk801E51B4* pObj) {
    pObj->sub_38C.v3();
    pObj->sub_134.v3();
}

/**
 * @brief Updates the object
 *
 * @param pObj Object
 */
extern "C" void fn_801E6D18(Unk801E51B4* pObj) {
    pObj->field_104 = fn_801E5400(pObj);
    fn_801E6B54(pObj);
    pObj->pLayout->calc();

    if (NULL != pObj->field_110) {
        fn_801C8A08(&pObj->sub_134, pObj->field_110);
        fn_801CA3DC(&pObj->sub_38C, pObj->field_110);
    }

    pObj->sub_134.v2();
    pObj->sub_38C.v2();
}

extern "C" {
}

/**
 * @brief Reads the controller and updates the cursor position
 *
 * @param pObj Object
 * @return Whether the cursor was valid
 */
extern "C" u8 fn_801E5400(Unk801E51B4* pObj) {
    EGG::CoreController* pController =
        EGG::CoreControllerMgr::instance()->getNthController(pObj->field_5F4);
    EGG::CoreStatus status = *pController->getCoreStatus();

    pObj->field_118.x = -5000.0f;
    pObj->field_118.y = -5000.0f;

    if (status.dpd_valid_fg > 0) {
        const EGG::Vector2f& rPos = RPSysCursorDrawMgr::instance()->getPlayerCursorPos(
            (RPSysCursorDrawMgr::EPlayer)pObj->field_5F8);

        pObj->field_118 = rPos;

        EGG::Vector2f pos = pObj->field_118;
        EGG::Vector2f out;

        fn_801E51C0(&out.x, pObj, &pos.x);

        pObj->field_5FC = out.x;
        pObj->field_600 = out.y;
        return 1;
    }
    return 0;
}

extern "C" {
}

extern "C" void fn_801CBA0C(void* pAnmObj, RPSysLayout* pLayout);
extern "C" void fn_801C9778(void* pObj, s32 arg);
extern "C" void fn_801CB0B8(void* pObj, s32 arg);
extern "C" void fn_801E60E8(Unk801E51B4* pObj);

/**
 * @brief Binds the animations to the layout panes
 *
 * @param pObj Object
 */
extern "C" void fn_801E60E8(Unk801E51B4* pObj) {
    s32 i;

    for (i = 0; i < 12; i++) {
        if (pObj->flagBytes[i] == 1) {
            pObj->anmObjs[i]->field_30 = 2;
        } else {
            pObj->anmObjs[i]->field_30 = 6;
        }
        fn_801CBA0C(pObj->anmObjs[i], pObj->pLayout);
    }

    pObj->anmObjs[12]->field_30 = 2;
    fn_801CBA0C(pObj->anmObjs[12], pObj->pLayout);

    for (s32 j = 0; j < 6; j++) {
        pObj->anmObjs2[j]->field_30 = 2;
        fn_801CBA0C(pObj->anmObjs2[j], pObj->pLayout);
    }

    fn_801C9778(&pObj->sub_134, 0);
    fn_801CB0B8(&pObj->sub_38C, 0);
}

/**
 * @brief Initializes the object
 *
 * @param pObj Object
 */
extern "C" void fn_801E6014(Unk801E51B4* pObj) {
    RPSysLytAnmObj* pAnm = pObj->field_130;

    pObj->field_F4 = pAnm->getFrameCtrl().mEndFrame - pAnm->getFrameCtrl().mStartFrame;
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->getFrameCtrl().mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;
    pObj->field_130->mFrameCtrl.mFrame = 0.0f;

    pObj->field_004 = 3;
    pObj->field_FC = 12;
    pObj->field_100 = -1;
    pObj->field_F8 = 12;
    pObj->field_104 = 0;
    pObj->field_105 = 1;
    pObj->field_110 = 0;

    fn_801E60E8(pObj);

    pObj->field_114->SetVisible(false);

    pObj->field_06C = 0;
    pObj->field_108 = 2;
    pObj->field_10C = 0;
    pObj->field_604 = 0;
}

extern "C" s32 fn_801CE134(void* pMgr, s32 index);
extern "C" void fn_801CE31C(void* pMgr, s32 index, s32 mode, RPSysLayout* pLayout);
extern "C" void fn_801C970C(void* pObj, s32 arg);

/**
 * @brief Selects a player slot and updates the cursor animations
 *
 * @param pObj Object
 * @param index New player slot index, or -1
 */
extern "C" void fn_801E61BC(Unk801E51B4* pObj, s32 index) {
    if (pObj->field_100 == index) {
        return;
    }

    if (pObj->field_100 != -1) {
        s32 mode;
        if (pObj->field_100 >= 12) {
            mode = 2;
        } else if (pObj->flagBytes[pObj->field_100] == 1) {
            mode = 2;
        } else {
            mode = 6;
        }
        fn_801CE31C(pObj->field_070, pObj->field_100, mode, pObj->pLayout);
    }

    if (index != -1) {
        s32 mode;
        if (index >= 12) {
            mode = 1;
        } else if (pObj->flagBytes[index] == 1) {
            mode = 1;
        } else {
            mode = 5;
        }
        fn_801CE31C(pObj->field_070, index, mode, pObj->pLayout);

        pObj->field_110 = (void*)fn_801CE134(pObj->field_070, index);
        if (pObj->field_110 != NULL) {
            fn_801C8A08(&pObj->sub_134, pObj->field_110);
            fn_801CA3DC(&pObj->sub_38C, pObj->field_110);
            if (index == 12) {
                fn_801C970C(&pObj->sub_134, 0);
            } else {
                fn_801C970C(&pObj->sub_134, 1);
            }
        }

        RPSysLayout::becomeYoungestChild(pObj->field_C4[index / 2]);
        if ((u32)(index / 2 - 1) <= 1) {
            RPSysLayout::becomeYoungestChild(pObj->field_C4[6]);
        }
    }

    if (pObj->field_100 != -1 && pObj->field_100 < 12 &&
        (pObj->field_100 + 2) / 2 != (index + 2) / 2) {
        fn_801CE31C(pObj->field_A8, pObj->field_100 / 2, 2, pObj->pLayout);
    }

    if (index != -1 && index < 12 &&
        (pObj->field_100 + 2) / 2 != (index + 2) / 2) {
        fn_801CE31C(pObj->field_A8, index / 2, 1, pObj->pLayout);
    }
}

const u32 lbl_80386EE0[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 0};

/**
 * @brief Nine-word lookup table
 */
struct Unk801E7118 {
    u32 values[9]; // at 0x0
};

/**
 * @brief Looks up a value in a table, or -1 for an invalid index
 *
 * @param index Table index
 */
extern "C" s32 fn_801E7118(s32 index) {
    if (index == 9) {
        return -1;
    }
    Unk801E7118 table = *(Unk801E7118*)lbl_80386EE0;
    return table.values[index];
}

/**
 * @brief Reads one entry of the sports table
 *
 * @param rTable Table to read
 * @param index Entry index
 * @return Entry value, or -1 for the sentinel index
 */
static inline s32 GetTableValue(const Unk801E7118& rTable, s32 index) {
    if (index == 9) {
        return -1;
    }
    Unk801E7118 table = rTable;
    return table.values[index];
}

// TODO(fork): 99.57% registers: retail puts the once-copied table at 0x8
// and the per-iteration copy at 0x2C; MWCC allocates ours the other way
// round, the instruction sequence is otherwise identical.
/**
 * @brief Finds the table index of a value
 *
 * @param value Value to find
 * @return Table index, or 9 when the value is not in the table
 */
extern "C" s32 fn_801E718C(s32 value) {
    if (value == -1) {
        return 9;
    }
    Unk801E7118 table = *(Unk801E7118*)lbl_80386EE0;
    for (s32 i = 0; i < 9; i++) {
        if (GetTableValue(table, i) == value) {
            return i;
        }
    }
    return 9;
}

extern "C" void fn_801E5BF4(Unk801E51B4* pObj, RPSysLayout* pLayout, s16 end, s16 start, void* pFrame);
extern "C" void fn_801E58D4(Unk801E51B4* pObj);
extern "C" void fn_801E5D3C(Unk801E51B4* pObj, RPSysLayout* pLayout);

/**
 * @brief Initializes the object for a new round
 *
 * @param pObj Object
 * @param pArg Animation to bind, or NULL
 */
extern "C" void fn_801E6DA0(Unk801E51B4* pObj, void* pArg) {
    RPSysLytAnmObj* pAnm = pObj->field_130;
    s16 start = pAnm->getFrameCtrl().mStartFrame;
    s16 end = pAnm->getFrameCtrl().mEndFrame;

    pObj->field_F4 = end - start;
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->getFrameCtrl().mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;
    pObj->field_004 = 3;
    pObj->field_FC = 0;
    pObj->field_100 = 0;
    pObj->field_F8 = 0;

    fn_801E5BF4(pObj, pObj->pLayout, end, start, pAnm);

    pObj->field_104 = 1;
    pObj->field_105 = 0;
    pObj->sub_134.v1();
    pObj->sub_38C.v1();

    pObj->field_110 = 0;

    if (pArg != NULL) {
        pObj->field_12C = pArg;
    }

    fn_801E60E8(pObj);
    pObj->field_114->SetVisible(false);
    fn_801E58D4(pObj);

    pObj->field_5F4 = 0;
    pObj->field_5F8 = 0;
    pObj->field_10C = 0;
    pObj->field_608 = 2;
}

/**
 * @brief Builds the layout, animation and message of the player-select menu
 *
 * @param pObj Object
 * @param pArchive Archive holding the menu layout
 * @param arg2 Argument passed to the sub-object animations
 */
extern "C" void fn_801E6EC0(Unk801E51B4* pObj, EGG::Archive* pArchive,
                            s32 arg2) {
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, (const char*)(lbl_80386A18 + 0x45C), NULL);
    pObj->field_5E0->mountArchive(pFile, NULL);

    pObj->pLayout = RPSysLayout::create(
        NULL, pObj->field_5E0, (const char*)(lbl_80386A18 + 0x46D));
    pObj->field_130 = pObj->pLayout->createAnmObj(
        NULL, pObj->field_5E0, (const char*)(lbl_80386A18 + 0x483));
    pObj->field_130->mFrameCtrl.mPlayMode = RPSysFrameCtrl::EPlayMode_OneTime;
    pObj->pLayout->bindAnmObjToPane(
        pObj->field_130, (const char*)(lbl_80386A18 + 0x4A4), true);

    s16 startFrame = pObj->field_130->getFrameCtrl().mStartFrame;
    pObj->field_F4 = pObj->field_130->getFrameCtrl().mEndFrame - startFrame;
    fn_801E5D3C(pObj, pObj->pLayout);

    pObj->sub_134.v0(arg2);
    pObj->sub_38C.v0(arg2);

    pObj->field_114 =
        pObj->pLayout->findPane((const char*)(lbl_80386A18 + 0x4A4));

    void* pMessage =
        RPSysResourceManager::GetMessageResource((const char*)(lbl_80386A18 + 0x4AF));
    pObj->mpMessage = new RPSysMessage(pMessage, NULL);
}

extern "C" u8* spInstance__13RPSndAudioMgr;

/**
 * @brief Plays the slot sound effect, unless the BGM of the same name is loaded
 *
 * @param pName Sound name
 */
#define RPSPORTS_STOP_SE(pName)                                                       \
    {                                                                                 \
        u8* pMgr_ = spInstance__13RPSndAudioMgr;                                      \
        const char* pSnd_ = (const char*)(pName);                                     \
                                                                                      \
        if (*(u8*)(pMgr_ + 0x970) == 0 || pSnd_[7] != 'B' || pSnd_[8] != 'G' ||        \
            pSnd_[9] != 'M') {                                                        \
            ((RPSndAudioMgrVt*)pMgr_)->V45(pMgr_ + 0x928, pSnd_);                     \
        }                                                                             \
    }

/**
 * @brief Stops the slot sound effect for the current player slot
 *
 * @param pObj Object
 * @param value Player slot to compare against
 * @param pArgs Unused sound arguments
 */
extern "C" void fn_801E5234(u8* pObj, s32 value, const u32* pArgs) {
    EGG::Vector2f args = *(const nw4r::math::VEC2*)pArgs;

    if (*(u8*)(pObj + 0x10C) == 1) {
        if (*(s32*)(pObj + 0xF8) / 2 != value / 2) {
            RPSPORTS_STOP_SE(lbl_80386A18 + 0x39E);
        } else {
            RPSPORTS_STOP_SE(lbl_80386A18 + 0x3B9);
        }
    } else {
        *(u8*)(pObj + 0x10C) = 1;
    }
}

const char* lbl_803C2548[8] = {
    "playerSelect_01_activeLR_00.brlan",
    "playerSelect_01_activeLR_01.brlan",
    "playerSelect_01_pushLR_00.brlan",
    "playerSelect_01_pushLR_01.brlan",
    "playerSelect_01_activeButton_00.brlan",
    "playerSelect_01_pushButton_00.brlan",
    "playerSelect_01_offButton_00.brlan",
    NULL,
};
const char* lbl_803C2568[12] = {
    "T_handSelect",
    "T_tennis_00",
    "T_baseball_00",
    "T_bowling_00",
    "T_golf_00",
    "T_boxing_00",
    "T_title_00",
    "T_title_01",
    "T_title_02",
    "T_title_03",
    "T_title_04",
    "T_title_05",
};
const char* lbl_803C2598[12] = {
    "N_tennis_00",
    "N_baseball_00",
    "N_bowling_00",
    "N_golf_00",
    "N_boxing_00",
    "N_tennis_00",
    "N_baseThrow_00",
    "N_baseHit_00",
    "N_bowling_00",
    "N_golf_00",
    "N_boxing_00",
    "N_baseball_00",
};
const char* lbl_804BDCB8 = "playerSelect_01_activeBar_00.brlan";
const char* lbl_804BDCBC = "playerSelect_01_onOffSports_00.brlan";

/**
 * @brief Rebinds the animation objects of the inactive player slots
 *
 * @param pObj Object
 */
extern "C" void fn_801E59FC(Unk801E51B4* pObj) {
    if (pObj->field_5F0 == 5) {
        return;
    }

    for (s32 i = 0; i < 5; i++) {
        if (pObj->field_5F0 != i) {
            nw4r::lyt::Pane* pPane = pObj->pLayout->findPane(lbl_803C2598[i]);
            RPSysLytAnmObj* pAnmObj = pObj->field_E0[i];
            pObj->pLayout->unbindAnmObj(pAnmObj);
            pAnmObj->mFrameCtrl.mFrame = (f32)pAnmObj->getFrameCtrl().mEndFrame;
            RPSysLayout::bindAnmObjToPane(pAnmObj, pPane, true);

            if (i == 0) {
                pObj->anmObjs[i << 1]->field_30 = 0;
                pObj->anmObjs[(i << 1) + 1]->field_30 = 0;
                fn_801CBA0C(pObj->anmObjs[i << 1], pObj->pLayout);
                fn_801CBA0C(pObj->anmObjs[(i << 1) + 1], pObj->pLayout);
            } else if (i == 1) {
                pObj->anmObjs[i << 1]->field_30 = 0;
                pObj->anmObjs[(i << 1) + 1]->field_30 = 0;
                fn_801CBA0C(pObj->anmObjs[i << 1], pObj->pLayout);
                fn_801CBA0C(pObj->anmObjs[(i << 1) + 1], pObj->pLayout);
                pObj->anmObjs[(i + 1) << 1]->field_30 = 0;
                pObj->anmObjs[((i + 1) << 1) + 1]->field_30 = 0;
                fn_801CBA0C(pObj->anmObjs[(i + 1) << 1], pObj->pLayout);
                fn_801CBA0C(pObj->anmObjs[((i + 1) << 1) + 1], pObj->pLayout);
            } else {
                pObj->anmObjs[(i + 1) << 1]->field_30 = 0;
                pObj->anmObjs[((i + 1) << 1) + 1]->field_30 = 0;
                fn_801CBA0C(pObj->anmObjs[(i + 1) << 1], pObj->pLayout);
                fn_801CBA0C(pObj->anmObjs[((i + 1) << 1) + 1], pObj->pLayout);
            }
        }
    }

    pObj->pLayout->findWindow((const char*)(lbl_80386A18 + 0x3D4))
        ->applyPlayerColor(pObj->field_5F8, false);
    pObj->pLayout->findWindow((const char*)(lbl_80386A18 + 0x3E2))
        ->applyPlayerColor(pObj->field_5F8, false);
}

extern "C" void fn_801C8330(nw4r::math::VEC2* pOut, void* pCursor);
extern "C" void fn_801C9778(void* pObj, s32 arg);
extern "C" void fn_801CB0B8(void* pObj, s32 arg);
extern "C" void fn_801CBA0C(void* pAnmObj, RPSysLayout* pLayout);
extern "C" s32 fn_801CE040(void* pMgr, s32 index);
extern "C" s32 fn_801D0120(s32 playerNo);
extern "C" s32 fn_801D71E0(void* p);
extern "C" void fn_801D7210(void* p, s32 value);
extern "C" void fn_801D7220(void* p, s32 a, s32 b);
extern "C" s32 fn_801D72EC(void* p, const nw4r::math::VEC2* pPos);
extern "C" s32 fn_801D7374(void* p);
extern "C" s32 fn_801E559C(Unk801E51B4* pObj, s32 index);
extern "C" void fn_801E61BC(Unk801E51B4* pObj, s32 index);
extern "C" void fn_801E5234(u8* pObj, s32 value, const u32* pArgs);
extern "C" void fn_801CB574(Unk801CBB00* pObj, nw4r::lyt::Pane* pPane);
extern "C" void fn_801CB56C(Unk801CBB00* pObj, nw4r::lyt::Pane* pPane);
extern "C" void fn_801CE404(void* pObj, s32 index, Unk801CBB00* pAnm);

// TODO(fork): 97.90% registers: the condition and call set match; what is left
// is the slot order of the VEC2 temporaries (retail gives the four cursor-sound
// ones 0x08..0x20 and the later ones 0x28..0x58, ours the reverse), the r29/r31
// swap for the sound name, the hoisted field_100 load in state 5, and retail's
// extra word-copy of the cursor position before the last sound call.
/**
 * @brief Updates the player-select menu
 *
 * @param pObj Object
 */
extern "C" void fn_801E63B8(Unk801E51B4* pObj) {
    s32 index;

    if (pObj->field_06C == 6) {
        if (--pObj->field_F4 >= 0) {
            return;
        }
        pObj->field_004 = 3;
        pObj->field_114->SetVisible(false);
        fn_801C9778(&pObj->sub_134, 0);
        return;
    }

    if (pObj->field_06C == 5) {
        if (--pObj->field_F4 >= 0) {
            return;
        }
        pObj->field_06C = 0;
        if (pObj->field_5F0 != 5 && pObj->field_5F0 != 1) {
            index = 0xC;
        } else {
            index = pObj->field_100 % 2;
            s32 part = fn_801E54D0(pObj, pObj->field_100 / 2 + 1);
            index += part * 2;
            if (part == 6) {
                index = part * 2;
            }
        }
        fn_801E61BC(pObj, index);
        pObj->field_FC = index;
        pObj->field_100 = index;
        if (index != -1) {
            pObj->field_F8 = index;
        }
        nw4r::math::VEC2 pos = *(const nw4r::math::VEC2*)&pObj->field_118;
        if (fn_801E5880(pObj, &pos) != -1) {
            pObj->field_105 = 0;
        }
        return;
    }

    if (pObj->field_06C == 4) {
        if (--pObj->field_F4 >= 0) {
            return;
        }
        pObj->field_06C = 0;
        nw4r::math::VEC2 pos = *(const nw4r::math::VEC2*)&pObj->field_118;
        s32 hit = fn_801E5880(pObj, &pos);
        if (hit == pObj->field_100) {
            pObj->field_100 = -1;
            fn_801E61BC(pObj, hit);
        } else {
            pObj->field_105 = 1;
            fn_801E61BC(pObj, hit);
        }
        pObj->field_100 = hit;
        return;
    }

    if (pObj->field_06C == 2) {
        if (fn_801D71E0(pObj->field_12C) != 0) {
            pObj->field_004 = 2;
        }
        return;
    }

    EGG::CoreController* pController =
        EGG::CoreControllerMgr::instance()->getNthController(pObj->field_5F4);
    if ((pController->getCoreStatus()->getTrigger() &
         (EGG::cCORE_BUTTON_B | EGG::cCORE_BUTTON_MINUS)) != 0 &&
        fn_801D7374(pObj->field_12C) != 0) {
        fn_801E61BC(pObj, -1);
        fn_801C9778(&pObj->sub_134, 0);
        fn_801CB0B8(&pObj->sub_38C, 0);
        pObj->field_06C = 2;
        fn_801D7210(pObj->field_12C, fn_801D0120(pObj->field_5F4));
        return;
    }

    fn_801C9778(&pObj->sub_134, 0);
    fn_801CB0B8(&pObj->sub_38C, 0);

    pController =
        EGG::CoreControllerMgr::instance()->getNthController(pObj->field_5F4);
    if ((pController->getCoreStatus()->getTrigger() & EGG::cCORE_BUTTON_A) == 0 ||
        pObj->field_100 == -1) {
        goto noPress;
    }

    if (pObj->field_100 == 12) {
        const char* pName = (const char*)(lbl_80386A18 + 0x3F0);

        if (pObj->field_105 == 1) {
            nw4r::math::VEC2 pos;
            fn_801C8330(&pos, &pObj->sub_134);
            RPSndAudioMgr* pAudio = (RPSndAudioMgr*)spInstance__13RPSndAudioMgr;
            pAudio->startPointCursorSe(pName, pos, 0.5f,
                                       fn_801D0120(pObj->field_5F4));
        } else {
            RPSndAudioMgr* pAudio = (RPSndAudioMgr*)spInstance__13RPSndAudioMgr;
            pAudio->startPointCursorSe(
                pName, *(const nw4r::math::VEC2*)&pObj->field_5FC,
                0.5f, fn_801D0120(pObj->field_5F4));
        }

        pName = (const char*)(lbl_80386A18 + 0x40B);

        if (pObj->field_105 == 1) {
            nw4r::math::VEC2 pos;
            fn_801C8330(&pos, &pObj->sub_134);
            RPSndAudioMgr* pAudio = (RPSndAudioMgr*)spInstance__13RPSndAudioMgr;
            pAudio->startPointCursorSe(pName, pos, 0.5f,
                                       fn_801D0120(pObj->field_5F4));
        } else {
            RPSndAudioMgr* pAudio = (RPSndAudioMgr*)spInstance__13RPSndAudioMgr;
            pAudio->startPointCursorSe(
                pName, *(const nw4r::math::VEC2*)&pObj->field_5FC,
                0.5f, fn_801D0120(pObj->field_5F4));
        }

        pObj->field_06C = 6;
    } else {
        const char* pName = (const char*)(lbl_80386A18 + 0x426);

        if (pObj->field_105 == 1) {
            nw4r::math::VEC2 pos;
            fn_801C8330(&pos, &pObj->sub_134);
            RPSndAudioMgr* pAudio = (RPSndAudioMgr*)spInstance__13RPSndAudioMgr;
            pAudio->startPointCursorSe(pName, pos, 0.5f,
                                       fn_801D0120(pObj->field_5F4));
        } else {
            RPSndAudioMgr* pAudio = (RPSndAudioMgr*)spInstance__13RPSndAudioMgr;
            pAudio->startPointCursorSe(
                pName, *(const nw4r::math::VEC2*)&pObj->field_5FC,
                0.5f, fn_801D0120(pObj->field_5F4));
        }

        pName = (const char*)(lbl_80386A18 + 0x441);

        if (pObj->field_105 == 1) {
            nw4r::math::VEC2 pos;
            fn_801C8330(&pos, &pObj->sub_134);
            RPSndAudioMgr* pAudio = (RPSndAudioMgr*)spInstance__13RPSndAudioMgr;
            pAudio->startPointCursorSe(pName, pos, 0.5f,
                                       fn_801D0120(pObj->field_5F4));
        } else {
            RPSndAudioMgr* pAudio = (RPSndAudioMgr*)spInstance__13RPSndAudioMgr;
            pAudio->startPointCursorSe(
                pName, *(const nw4r::math::VEC2*)&pObj->field_5FC,
                0.5f, fn_801D0120(pObj->field_5F4));
        }

        if (pObj->field_105 == 0) {
            pObj->field_06C = 4;
        } else {
            pObj->field_06C = 5;
        }
    }

    index = pObj->field_100;
    s32 step = 1;
    if (index % 2 == 1) {
        step = -1;
    }
    s32 other = index + step;
    pObj->flagBytes[index] = 1;
    pObj->flagBytes[other] = 0;
    pObj->anmObjs[index]->field_30 = 2;
    pObj->anmObjs[other]->field_30 = 6;
    fn_801CBA0C(pObj->anmObjs[other], pObj->pLayout);
    fn_801CE31C(pObj->field_070, index, 1, pObj->pLayout);

    index = pObj->field_100;
    s32 mode;
    if (index >= 12) {
        mode = 3;
    } else if (pObj->flagBytes[index] == 1) {
        mode = 3;
    } else {
        mode = 7;
    }
    fn_801CE31C(pObj->field_070, index, mode, pObj->pLayout);
    pObj->field_F4 = fn_801CE040(pObj->field_070, index);
    return;

noPress:
    pController =
        EGG::CoreControllerMgr::instance()->getNthController(pObj->field_5F4);
    {
        nw4r::math::VEC2 pos = *(const nw4r::math::VEC2*)&pObj->field_118;
        index = fn_801E5880(pObj, &pos);
    }
    if (index != -1) {
        pObj->field_60C = 1;
        if (index != 12) {
            fn_801CB0B8(&pObj->sub_38C, 1);
        }
        if (index != pObj->field_100 || pObj->field_105 != 1) {
            ((RPSysCoreController*)EGG::CoreControllerMgr::instance()
                 ->getNthController(pObj->field_5F4))
                ->rumble(RPSysCoreController::ERumblePattern_Cursor);
            nw4r::math::VEC2 pos = *(const nw4r::math::VEC2*)&pObj->field_5FC;
            fn_801E5234((u8*)pObj, index, (const u32*)&pos);
        }
        pObj->field_105 = 0;
        fn_801E61BC(pObj, index);
        pObj->field_108 = 2;
        goto done;
    }

    {
        if (fn_801D72EC(pObj->field_12C,
                        (const nw4r::math::VEC2*)&pObj->field_118) != 0) {
            pObj->field_60C = 1;
            pObj->field_105 = 0;
            fn_801E61BC(pObj, index);
            pController = EGG::CoreControllerMgr::instance()->getNthController(
                pObj->field_5F4);
            if ((pController->getCoreStatus()->getTrigger() &
                 EGG::cCORE_BUTTON_A) != 0 &&
                fn_801D7374(pObj->field_12C) != 0) {
                pObj->field_06C = 2;
                fn_801D7210(pObj->field_12C,
                            fn_801D0120(pObj->field_5F4));
                goto done;
            }
            if (pObj->field_108 == 2) {
                pObj->field_108 = 0;
                ((RPSysCoreController*)EGG::CoreControllerMgr::instance()
                     ->getNthController(pObj->field_5F4))
                    ->rumble(RPSysCoreController::ERumblePattern_Cursor);
                fn_801D7220(pObj->field_12C, 1, -1);
                nw4r::math::VEC2 pos = *(const nw4r::math::VEC2*)&pObj->field_5FC;
                fn_801E5234((u8*)pObj, 0, (const u32*)&pos);
            }
            goto done;
        }
    }

    pObj->field_108 = 2;
    fn_801D7220(pObj->field_12C, 0, -1);
    index = fn_801E559C(pObj, index);
    if (pObj->field_105 == 1) {
        fn_801C9778(&pObj->sub_134, 1);
        if (index != 12) {
            fn_801CB0B8(&pObj->sub_38C, 1);
        }
    }
    fn_801E61BC(pObj, index);
    if (index != pObj->field_100 && index != -1) {
        nw4r::math::VEC2 pos;
        fn_801C8330(&pos, &pObj->sub_134);
        fn_801E5234((u8*)pObj, index, (const u32*)&pos);
    }

done:
    pObj->field_100 = index;
    if (index != -1) {
        pObj->field_F8 = index;
    }
}
extern "C" void* fn_801CBB00(void* pObj);
extern "C" void* fn_801CE528(void* pObj);
extern "C" void fn_801CB57C(Unk801CBB00* pObj, s32 index, RPSysLytAnmObj* pAnm);

extern "C" void fn_801E5D3C(Unk801E51B4* pObj, RPSysLayout* pLayout) {
    void* p = ::operator new(0x324);
    if (p != NULL) {
        p = fn_801CE528(p);
    }
    pObj->field_070 = p;

    for (s32 i = 0; i < 13; i++) {
        p = ::operator new(0xBC);
        if (p != NULL) {
            p = fn_801CBB00(p);
        }
        pObj->anmObjs[i] = (RPSportsAnmEntry*)p;

        if (i != 12) {
            fn_801CB57C((Unk801CBB00*)pObj->anmObjs[i], 5,
                        pLayout->createAnmObj(NULL, pObj->field_5E0,
                                              lbl_803C2548[0]));
            fn_801CB57C((Unk801CBB00*)pObj->anmObjs[i], 1,
                        pLayout->createAnmObj(NULL, pObj->field_5E0,
                                              lbl_803C2548[1]));
            fn_801CB57C((Unk801CBB00*)pObj->anmObjs[i], 7,
                        pLayout->createAnmObj(NULL, pObj->field_5E0,
                                              lbl_803C2548[2]));
            fn_801CB57C((Unk801CBB00*)pObj->anmObjs[i], 3,
                        pLayout->createAnmObj(NULL, pObj->field_5E0,
                                              lbl_803C2548[3]));
            fn_801CB57C((Unk801CBB00*)pObj->anmObjs[i], 6,
                        pLayout->createAnmObj(NULL, pObj->field_5E0,
                                              lbl_803C2548[0]));
            fn_801CB57C((Unk801CBB00*)pObj->anmObjs[i], 2,
                        pLayout->createAnmObj(NULL, pObj->field_5E0,
                                              lbl_803C2548[1]));
            fn_801CB57C((Unk801CBB00*)pObj->anmObjs[i], 0,
                        pLayout->createAnmObj(NULL, pObj->field_5E0,
                                              lbl_803C2548[6]));
            pObj->anmObjs[i]->field_B6 = 1;
        } else {
            fn_801CB57C((Unk801CBB00*)pObj->anmObjs[i], 2,
                        pLayout->createAnmObj(NULL, pObj->field_5E0,
                                              lbl_803C2548[4]));
            fn_801CB57C((Unk801CBB00*)pObj->anmObjs[i], 1,
                        pLayout->createAnmObj(NULL, pObj->field_5E0,
                                              lbl_803C2548[4]));
            fn_801CB57C((Unk801CBB00*)pObj->anmObjs[i], 3,
                        pLayout->createAnmObj(NULL, pObj->field_5E0,
                                              lbl_803C2548[5]));
            pObj->anmObjs[i]->field_B6 = 1;
        }
        pObj->anmObjs[i]->field_B4 = 1;
    }

    p = ::operator new(0x324);
    if (p != NULL) {
        p = fn_801CE528(p);
    }
    pObj->field_A8 = (RPSportsAnmEntry*)p;

    for (s32 i = 0; i < 6; i++) {
        p = ::operator new(0xBC);
        if (p != NULL) {
            p = fn_801CBB00(p);
        }
        pObj->anmObjs2[i] = (RPSportsAnmEntry*)p;

        fn_801CB57C((Unk801CBB00*)pObj->anmObjs2[i], 2,
                    pLayout->createAnmObj(NULL, pObj->field_5E0,
                                          lbl_804BDCB8));
        fn_801CB57C((Unk801CBB00*)pObj->anmObjs2[i], 1,
                    pLayout->createAnmObj(NULL, pObj->field_5E0,
                                          lbl_804BDCB8));
        pObj->anmObjs2[i]->field_B4 = 0;
    }

    for (s32 i = 0; i < 5; i++) {
        pObj->field_E0[i] = pObj->pLayout->createAnmObj(NULL, pObj->field_5E0,
                                                       lbl_804BDCBC);
    }
}

/**
 * @brief Updates the player-select state machine
 *
 * @param pObj Object
 */
extern "C" void fn_801E6B54(Unk801E51B4* pObj) {
    switch (pObj->field_004) {
    case 0:
        if (pObj->field_F4 < 0) {
            pObj->field_004 = 1;
            pObj->field_FC = 12;
            pObj->field_100 = -1;
            pObj->field_F8 = 12;
            pObj->field_104 = 0;
            pObj->field_105 = 1;
            fn_801E5400(pObj);

            nw4r::math::VEC2 pos = *(const nw4r::math::VEC2*)&pObj->field_118;
            s32 index = fn_801E5880(pObj, &pos);
            if (index == -1) {
                if (fn_801D72EC(pObj->field_12C, &pObj->field_118) == 0) {
                    pObj->field_105 = 1;
                    fn_801E61BC(pObj, pObj->field_FC);
                }
            } else if (index != -1) {
                fn_801E61BC(pObj, index);
                fn_801C9778(&pObj->sub_134, 0);

                nw4r::math::VEC2 pos2 =
                    *(const nw4r::math::VEC2*)&pObj->field_5FC;
                fn_801E5234((u8*)pObj, index, (const u32*)&pos2);
                pObj->field_100 = index;
                if (index != -1) {
                    pObj->field_F8 = index;
                }
            }
            pObj->field_F4--;
            break;
        }
        pObj->field_114->SetVisible(true);
        pObj->field_F4--;
        break;
    case 1:
        fn_801E63B8(pObj);
        break;
    case 3:
        break;
    }
}

/**
 * @brief One group of layout pane and text box names
 */
struct RPSportsNameSet {
    const char* field_00; // at 0x0
    const char* field_04; // at 0x4
    const char* field_08; // at 0x8
};

/**
 * @brief Static name table used by the player-select layout setup
 */
struct RPSportsNameTable {
    RPSportsNameSet anm[13]; // at 0x0
    const char* field_9C;    // at 0x9C
    const char* anm2[6];     // at 0xA0
    u8 unk_B8[0x11C - 0xB8]; // at 0xB8
    const char* pane[7];     // at 0x11C
};

extern "C" RPSportsNameTable lbl_803C2490;

/**
 * @brief One message group and index pair
 */
struct RPSportsMessageId {
    u32 mGroup; // at 0x0
    u32 mIndex; // at 0x4
};

extern "C" const RPSportsMessageId lbl_803869A0[3];
extern "C" const RPSportsMessageId lbl_803869B8[12];

/**
 * @brief Sets up the object's text boxes and their messages
 *
 * @param pObj Object
 */
extern "C" void fn_801E58D4(Unk801E51B4* pObj) {
    for (s32 i = 0; i < 13; i++) {
        if (i == 12) {
            RPSysLytTextBox* pTextBox = pObj->pLayout->findTextBox(
                lbl_803C2490.anm[i].field_08);
            pObj->mpTextBoxes[i] = pTextBox;
            pTextBox->setMessage(pObj->mpMessage, lbl_803869A0[2].mGroup,
                                 lbl_803869A0[2].mIndex, 0);
        } else {
            RPSysLytTextBox* pTextBox = pObj->pLayout->findTextBox(
                lbl_803C2490.anm[i].field_08);
            pObj->mpTextBoxes[i] = pTextBox;
            pTextBox->setMessage(pObj->mpMessage, lbl_803869A0[i % 2].mGroup,
                                 lbl_803869A0[i % 2].mIndex, 0);
        }
    }

    for (s32 i = 0; i < 12; i++) {
        RPSysLytTextBox* pTextBox =
            pObj->pLayout->findTextBox(lbl_803C2568[i]);
        pObj->mpTextBoxes[i] = pTextBox;
        pTextBox->setMessage(pObj->mpMessage, lbl_803869B8[i].mGroup,
                             lbl_803869B8[i].mIndex, 0);
    }
}

// TODO(fork): 97.80% registers: the name-table base and its iterators take
// r29-r31 in a different order than retail.
/**
 * @brief Binds the animation objects to their panes
 *
 * @param pObj Object
 * @param pLayout Layout
 */
extern "C" void fn_801E5BF4(Unk801E51B4* pObj, RPSysLayout* pLayout, s16 end,
                           s16 start, void* pFrame) {
    (void)end;
    (void)start;
    (void)pFrame;
    pObj->field_06C = 0;
    RPSportsNameTable* pTable = &lbl_803C2490;

    RPSportsNameSet* pName = pTable->anm;
    for (s32 i = 0; i < 13; i++) {
        fn_801CB574((Unk801CBB00*)pObj->anmObjs[i],
                    pLayout->findPane(pName[i].field_00));
        fn_801CB56C((Unk801CBB00*)pObj->anmObjs[i],
                    pLayout->findPane(pName[i].field_04));
        fn_801CE404(pObj->field_070, i, (Unk801CBB00*)pObj->anmObjs[i]);
    }

    const char** pName2 = pTable->anm2;
    for (s32 i = 0; i < 6; i++) {
        fn_801CB574((Unk801CBB00*)pObj->anmObjs2[i],
                    pLayout->findPane(pName2[i]));
        fn_801CE404(pObj->field_A8, i, (Unk801CBB00*)pObj->anmObjs2[i]);
    }

    for (s32 i = 0; i < 6; i++) {
        pObj->flags[i].mOther = 1;
        pObj->flags[i].mSelected = 0;
    }

    const char** pPaneName = pTable->pane;
    for (s32 i = 0; i < 7; i++) {
        pObj->field_C4[i] = pLayout->findPane(pPaneName[i]);
    }
}

