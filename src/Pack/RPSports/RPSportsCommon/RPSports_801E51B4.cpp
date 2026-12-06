#include <decomp/decomp.h>

#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>

#include <egg/core/eggController.h>
#include <egg/gfxe/eggScreen.h>

struct Unk801E51B4;

// Declarations of functions defined in other units
extern "C" s32 fn_801CE28C(void* pObj, const f32* pVec, void* pLayout);
extern "C" void fn_801E6014(Unk801E51B4* pObj);
extern "C" void fn_801E59FC(Unk801E51B4* pObj);

/**
 * @brief Sub-object with a virtual table, as seen by this unit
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
 * @brief Object operated on by this unit
 */
/**
 * @brief Animation object, as seen by this unit
 */
struct RPSportsAnmEntry {
    u8 pad_00[0x30]; // at 0x0
    u32 field_30;   // at 0x30
};

/**
 * @brief Frame controller, as seen by this unit
 */
struct RPSportsFrame {
    u8 pad_00[0x5]; // at 0x0
    u8 field_05;   // at 0x5
    s16 field_06;  // at 0x6
    s16 field_08;  // at 0x8
    s16 field_0A;  // at 0xA
    u8 pad_0C[0x8]; // at 0xC
    f32 field_14;  // at 0x14
};

/**
 * @brief Sub-object with bit flags at 0xB7
 */
struct RPSportsFlags {
    u8 pad_00[0xB7]; // at 0x0
    u8 field_B7;     // at 0xB7
};

struct Unk801E51B4 {
    u8 pad_000[0x4];               // at 0x0
    s32 field_004;                 // at 0x4
    u8 pad_008[0x64];               // at 0x8
    s32 field_06C;                 // at 0x6C
    void* field_070;               // at 0x70
    RPSportsAnmEntry* anmObjs[13]; // at 0x74
    RPSportsAnmEntry* field_A8;     // at 0xA8
    RPSportsAnmEntry* anmObjs2[6];  // at 0xAC
    void* field_C4[7];             // at 0xC4
    void* field_E0[5];             // at 0xE0
    s32 field_F4;                  // at 0xF4
    s32 field_F8;                  // at 0xF8
    s32 field_FC;                  // at 0xFC
    s32 field_100;                 // at 0x100
    u8 field_104;                  // at 0x104
    u8 field_105;                  // at 0x105
    u8 pad_106[0x2];               // at 0x106
    s32 field_108;                 // at 0x108
    u8 field_10C;                  // at 0x10C
    u8 pad_10D[0x3];               // at 0x10D
    void* field_110;               // at 0x110
    RPSportsFlags* field_114;       // at 0x114
    EGG::Vector2f field_118;        // at 0x118
    u8 pad_120[0x8];               // at 0x120
    RPSysLayout* pLayout;          // at 0x128
    void* field_12C;               // at 0x12C
    RPSportsFrame* field_130;       // at 0x130
    RPSportsVSub sub_134;          // at 0x134
    u8 pad_138[0x254];             // at 0x138
    RPSportsVSub sub_38C;          // at 0x38C
    u8 pad_390[0x250];             // at 0x390
    void* field_5E0;               // at 0x5E0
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

/**
 * @brief Resolves an index for the current mode and direction
 *
 * @param pObj Object
 * @param index Index
 * @param direction Direction
 */
extern "C" s32 fn_801E5534(Unk801E51B4* pObj, s32 index, s32 direction) {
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
extern "C" s32 fn_801E5880(Unk801E51B4* pObj, const nw4r::math::VEC2* pPos) {
    nw4r::math::VEC2 pos = *pPos;

    return fn_801E5804(pObj,
                       fn_801CE28C(pObj->field_070, &pos.x, pObj->pLayout));
}

//! Global object created by this unit
extern "C" RPSportsVSub* lbl_804BF700;

//! Virtual table of the object created by this unit
extern "C" char lbl_803C25C8[];

extern "C" void* __nw__FUl(u32 size);
extern "C" void __dl__FPv(void* pBlock);
extern "C" u8 fn_801E5400(Unk801E51B4* pObj);
extern "C" void fn_801E6B54(Unk801E51B4* pObj);
extern "C" void fn_801C9C8C(void* pObj);
extern "C" void fn_801CB3B8(void* pObj);
extern "C" void fn_801C8A08(void* pObj);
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
        __dl__FPv(pBlock);
    }
    return pBlock;
}

/**
 * @brief Destroys the global object
 */
extern "C" void fn_801E707C() {
    if (lbl_804BF700 != NULL) {
        lbl_804BF700->v0(1);
    }
    lbl_804BF700 = NULL;
}

/**
 * @brief Creates the global object
 */
extern "C" void fn_801E70C0() {
    Unk801E51B4* pObj = (Unk801E51B4*)__nw__FUl(0x610);

    if (pObj != NULL) {
        *(void**)pObj = lbl_803C25C8;
        fn_801C9C8C(&pObj->sub_134);
        fn_801CB3B8(&pObj->sub_38C);
    }
    lbl_804BF700 = (RPSportsVSub*)pObj;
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
        fn_801C8A08(&pObj->sub_134);
        fn_801CA3DC(&pObj->sub_38C, pObj->field_110);
    }

    pObj->sub_134.v2();
    pObj->sub_38C.v2();
}

extern "C" {
extern const f32 lbl_804C1EE8;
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

    pObj->field_118.x = lbl_804C1EE8;
    pObj->field_118.y = lbl_804C1EE8;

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
extern const f32 lbl_804C1F00;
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
    RPSportsFrame* pFrame = pObj->field_130;

    pObj->field_F4 = pFrame->field_0A - pFrame->field_08;
    pFrame->field_14 = (f32)pFrame->field_08;
    pFrame->field_05 = 0;
    pFrame->field_06 = 1;
    pObj->field_130->field_14 = lbl_804C1F00;

    pObj->field_004 = 3;
    pObj->field_FC = 12;
    pObj->field_100 = -1;
    pObj->field_F8 = 12;
    pObj->field_104 = 0;
    pObj->field_105 = 1;
    pObj->field_110 = 0;

    fn_801E60E8(pObj);

    pObj->field_114->field_B7 &= 0xFE;

    pObj->field_06C = 0;
    pObj->field_108 = 2;
    pObj->field_10C = 0;
    pObj->field_604 = 0;
}

extern "C" u32 lbl_80386EE0[9];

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

extern "C" void fn_801E5BF4(Unk801E51B4* pObj, void* pLayout, s16 end, s16 start, void* pFrame);
extern "C" void fn_801E58D4(Unk801E51B4* pObj);

/**
 * @brief Initializes the object for a new round
 *
 * @param pObj Object
 * @param pArg Animation to bind, or NULL
 */
extern "C" void fn_801E6DA0(Unk801E51B4* pObj, void* pArg) {
    RPSportsFrame* pFrame = pObj->field_130;
    s16 start = pFrame->field_08;
    s16 end = pFrame->field_0A;

    pObj->field_F4 = end - start;
    pFrame->field_14 = (f32)pFrame->field_08;
    pFrame->field_05 = 0;
    pFrame->field_06 = 1;
    pObj->field_004 = 3;
    pObj->field_FC = 0;
    pObj->field_100 = 0;
    pObj->field_F8 = 0;

    fn_801E5BF4(pObj, pObj->pLayout, end, start, pFrame);

    pObj->field_104 = 1;
    pObj->field_105 = 0;
    pObj->sub_134.v1();
    pObj->sub_38C.v1();

    pObj->field_110 = 0;

    if (pArg != NULL) {
        pObj->field_12C = pArg;
    }

    fn_801E60E8(pObj);
    pObj->field_114->field_B7 &= 0xFE;
    fn_801E58D4(pObj);

    pObj->field_5F4 = 0;
    pObj->field_5F8 = 0;
    pObj->field_10C = 0;
    pObj->field_608 = 2;
}

extern "C" u8* spInstance__13RPSndAudioMgr;
extern "C" u8 lbl_80386A18[];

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
            (*(void (**)(u8*, u8*))(*(u32*)pMgr_ + 0xBC))(pMgr_, pMgr_ + 0x928);      \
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
    struct ArgPair {
        u32 v[2];
    } args = *(const ArgPair*)pArgs;

    if (*(u8*)(pObj + 0x10C) == 1) {
        if (*(s32*)(pObj + 0xF8) / 2 == value / 2) {
            RPSPORTS_STOP_SE(lbl_80386A18 + 0x3B9);
        } else {
            RPSPORTS_STOP_SE(lbl_80386A18 + 0x39E);
        }
    } else {
        *(u8*)(pObj + 0x10C) = 1;
    }
}
