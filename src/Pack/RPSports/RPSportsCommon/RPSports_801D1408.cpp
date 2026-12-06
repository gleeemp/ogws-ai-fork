#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPSystem/RPSysPlayerMgr.h>

// Extern Functions
extern "C" void __dl__FPv(void* pBlock);
extern "C" void* __nw__FUl(u32 size);

// Extern Data
extern u32 lbl_80384070[];
extern u32 lbl_80384080[];
extern u32 lbl_803841B8[];
extern u32 lbl_803C1D68[];

/**
 * @brief Entry of the object list at 0xC
 */
struct Unk801D1428Entry {
    u8 active;     // at 0x0
    u8 pad_01[3];  // at 0x1
    u32 field_04;  // at 0x4
    f32 x;         // at 0x8
    f32 y;         // at 0xC
};

/**
 * @brief Entry of the object list at 0xC (integer variant)
 */
struct Unk801D16D4Entry {
    u8 active;     // at 0x0
    u8 pad_01[3];  // at 0x1
    u32 field_04;  // at 0x4
    u32 field_08;  // at 0x8
};

/**
 * @brief Object operated on by this unit
 */
struct Unk801D1408 {
    s32 field_000;                            // at 0x0
    s32 field_004;                            // at 0x4
    s32 field_008;                            // at 0x8
    void* field_00C;                          // at 0xC
    s32 field_010;                            // at 0x10
    u8 field_014;                             // at 0x14
    u8 pad_015[3];                            // at 0x15
    Unk801D1428Entry* mpEntries10[2];         // at 0x18
    u8 pad_020[0x19C - 0x20];                  // at 0x20
    s32 field_19C;                            // at 0x19C
    s32 field_1A0;                            // at 0x1A0
    s32 field_1A4;                            // at 0x1A4
};

/**
 * @brief Entry list object
 */
struct Unk801D1428 {
    s32 field_000;                        // at 0x0
    s32 field_004;                        // at 0x4
    s32 field_008;                        // at 0x8
    Unk801D1428Entry* mpEntries[2];       // at 0xC
    u8 pad_014[0x19C - 0x14];              // at 0x14
    s32 field_19C;                        // at 0x19C
    s32 field_1A0;                        // at 0x1A0
    s32 field_1A4;                        // at 0x1A4
};

/**
 * @brief Tests whether the state field is 1
 *
 * @param pObj Unknown object
 */
extern "C" bool fn_801D1408(Unk801D1408* pObj) {
    return pObj->field_19C == 1;
}

/**
 * @brief Sets the state field to 1
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801D141C(Unk801D1408* pObj) {
    pObj->field_19C = 1;
}

/**
 * @brief Registers an entry in the object list
 *
 * @param pObj Unknown object
 * @param value Value stored in the entry
 * @param pPos Position stored in the entry
 */
extern "C" void fn_801D1428(Unk801D1428* pObj, s32 value, const f32* pPos) {
    s32 i;

    for (i = 0; i < pObj->field_1A4; i++) {
        if (!pObj->mpEntries[i]->active) {
            break;
        }
    }

    pObj->mpEntries[i]->active = true;
    pObj->mpEntries[i]->field_04 = value;

    Unk801D1428Entry* pEntry = pObj->mpEntries[i];
    pEntry->x = pPos[0];
    pEntry->y = pPos[1];

    pObj->field_000++;
    if (value > pObj->field_004) {
        pObj->field_004 = value;
    }
}

/**
 * @brief Constructs the object with 0x10-byte entries
 *
 * @param pObj Unknown object
 * @param count Number of entries
 */
extern "C" Unk801D1428* fn_801D1648(Unk801D1428* pObj, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        pObj->mpEntries[i] = (Unk801D1428Entry*)__nw__FUl(0x10);
        pObj->mpEntries[i]->active = 0;
    }

    pObj->field_1A4 = count;
    pObj->field_000 = 0;
    pObj->field_008 = 0;
    pObj->field_004 = 0;
    pObj->field_19C = 0;
    pObj->field_1A0 = 1;
    return pObj;
}

/**
 * @brief Sets the state field to 1
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801D16C8(Unk801D1408* pObj) {
    pObj->field_19C = 1;
}

/**
 * @brief Registers an entry with an integer value in the object list
 *
 * @param pObj Unknown object
 * @param arg1 Value stored at 0x4
 * @param arg2 Value stored at 0x8
 */
extern "C" void fn_801D16D4(Unk801D1428* pObj, s32 arg1, s32 arg2) {
    s32 i;

    for (i = 0; i < pObj->field_1A4; i++) {
        if (!((Unk801D16D4Entry*)pObj->mpEntries[i])->active) {
            break;
        }
    }

    ((Unk801D16D4Entry*)pObj->mpEntries[i])->active = true;
    ((Unk801D16D4Entry*)pObj->mpEntries[i])->field_04 = arg1;
    ((Unk801D16D4Entry*)pObj->mpEntries[i])->field_08 = arg2;

    pObj->field_000++;
    if (arg1 > pObj->field_004) {
        pObj->field_004 = arg1;
    }
}

/**
 * @brief Constructs the object with 0xC-byte entries
 *
 * @param pObj Unknown object
 * @param count Number of entries
 */
extern "C" Unk801D1428* fn_801D18C8(Unk801D1428* pObj, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        pObj->mpEntries[i] = (Unk801D1428Entry*)__nw__FUl(0xC);
        pObj->mpEntries[i]->active = 0;
    }

    pObj->field_1A4 = count;
    pObj->field_000 = 0;
    pObj->field_008 = 0;
    pObj->field_004 = 0;
    pObj->field_19C = 0;
    pObj->field_1A0 = 1;
    return pObj;
}

/**
 * @brief Returns the byte at 0x14
 *
 * @param pObj Unknown object
 */
extern "C" u8 fn_801D1948(Unk801D1408* pObj) {
    return pObj->field_014;
}

/**
 * @brief Draws the layout when the object is active
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801D1AA8(Unk801D1408* pObj) {
    if (pObj->field_000 != 0) {
        ((RPSysLayout*)pObj->field_008)->draw();
    }
}

/**
 * @brief Resets the layout and the object state
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801D21A8(Unk801D1408* pObj) {
    pObj->field_000 = 0;
    pObj->field_004 = -1;
    ((RPSysLayout*)pObj->field_008)->reset();
    pObj->field_000 = 0;
    ((RPSysLayout*)pObj->field_008)->unbindAllAnmObj();
    pObj->field_010 = 0;
    pObj->field_014 = 0;
}

/**
 * @brief Object holding a button state list
 */
struct Unk801D2580 {
    s32 field_000;  // at 0x0
    u16* field_004; // at 0x4
    s32 field_008;  // at 0x8
};

extern "C" void fn_801D259C(Unk801D2580* pObj) __attribute__((never_inline));

/**
 * @brief Tests whether the current button state is zero
 *
 * @param pObj Unknown object
 */
extern "C" bool fn_801D2580(Unk801D2580* pObj) __attribute__((never_inline));
extern "C" bool fn_801D2580(Unk801D2580* pObj) {
    return pObj->field_004[pObj->field_008] == 0;
}

/**
 * @brief Constructs the button state list
 *
 * @param pObj Unknown object
 * @param index Controller index
 * @param pStates Button state array
 */
extern "C" Unk801D2580* fn_801D2620(Unk801D2580* pObj, s32 index, u16* pStates) __attribute__((never_inline));
extern "C" Unk801D2580* fn_801D2620(Unk801D2580* pObj, s32 index, u16* pStates) {
    pObj->field_000 = index;
    pObj->field_004 = pStates;
    pObj->field_008 = 0;
    return pObj;
}

/**
 * @brief Polls the controller buttons of a wrapper object
 *
 * @param pObj Wrapper object
 */
extern "C" void fn_801D2634(void** pObj) {
    fn_801D259C((Unk801D2580*)*pObj);
}

/**
 * @brief Tests the current button state of a wrapper object
 *
 * @param pObj Wrapper object
 */
extern "C" bool fn_801D263C(void** pObj) {
    return fn_801D2580((Unk801D2580*)*pObj);
}

/**
 * @brief Deleting destructor
 *
 * @param pBlock Memory block
 * @param mode Delete mode
 */
extern "C" void* fn_801D2644(void* pBlock, s32 mode) {
    if (pBlock != NULL && mode > 0) {
        __dl__FPv(pBlock);
    }
    return pBlock;
}

/**
 * @brief Polls the controller buttons
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801D259C(Unk801D2580* pObj) {
    if (pObj->field_004[pObj->field_008] == 0) {
        return;
    }

    EGG::CoreController* pCtrl =
        EGG::CoreControllerMgr::instance()->getNthController(pObj->field_000);
    u32 trig = pCtrl->getCoreStatus()->getTrigger();
    if (trig == 0) {
        return;
    }

    if (trig & pObj->field_004[pObj->field_008]) {
        pObj->field_008++;
    } else {
        pObj->field_008 = 0;
    }
}

/**
 * @brief Tests whether no player is pressing A+B
 *
 * @param pObj Unknown object
 * @param player Player index, or -1 for all players
 */
extern "C" bool fn_801D1950(Unk801D1408*, s32 player) {
    bool pressed = true;

    if (player == -1) {
        for (s32 i = 0; i < RPSysPlayerMgr::instance()->getPlayerNum(); i++) {
            if (!RPSysPlayerMgr::instance()->isABPress(i)) {
                pressed = false;
            }
        }
    } else {
        if (!RPSysPlayerMgr::instance()->isABPress(player)) {
            pressed = false;
        }
    }

    return !pressed;
}


/**
 * @brief 2D vector
 */
struct Vec2f {
    f32 x; // at 0x0
    f32 y; // at 0x4
};

/**
 * @brief Entry used by the interpolation object
 */
struct Unk801D14ACEntry {
    u8 active;     // at 0x0
    u8 pad_01[3];  // at 0x1
    s32 field_04;  // at 0x4
    Vec2f pos;     // at 0x8
};

/**
 * @brief Interpolation object
 */
struct Unk801D14AC {
    s32 count;                  // at 0x0
    s32 field_04;               // at 0x4
    s32 field_08;               // at 0x8
    Unk801D14ACEntry* entries[2]; // at 0xC
};



/**
 * @brief Entry used by the value interpolation object
 */
struct Unk801D174CEntry {
    u8 active;     // at 0x0
    u8 pad_01[3];  // at 0x1
    s32 field_04;  // at 0x4
    s32 field_08;  // at 0x8
};

/**
 * @brief Value interpolation object
 */
struct Unk801D174C {
    s32 count;                     // at 0x0
    s32 field_04;                  // at 0x4
    s32 field_08;                  // at 0x8
    Unk801D174CEntry* entries[2];  // at 0xC
};

/**
 * @brief Updates the A+B press state
 *
 * @param pObj Unknown object
 * @param player Player index, or -1 for all players
 */
extern "C" void fn_801D19DC(Unk801D1408* pObj, s32 player) {
    s32 i;
    bool pressed = true;

    if (player == -1) {
        for (i = 0; i < RPSysPlayerMgr::instance()->getPlayerNum(); i++) {
            if (!RPSysPlayerMgr::instance()->isABPress(i)) {
                pressed = false;
            }
        }
    } else {
        if (!RPSysPlayerMgr::instance()->isABPress(player)) {
            pressed = false;
        }
    }

    if (pressed) {
        pObj->field_014 = 1;
    } else {
        pObj->field_000 = 1;
        pObj->field_004 = -1;
        pObj->field_010 = player;
        pObj->field_014 = 0;
    }
}



/**
 * @brief Advances the entry index
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801D15E8(Unk801D1408* pObj) {
    if (pObj->field_19C == 0 || pObj->field_000 == 0) {
        return;
    }
    if (pObj->field_008 >= pObj->field_004 - 1) {
        if (pObj->field_1A0 == 0) {
            pObj->field_008 = 0;
        } else if (pObj->field_1A0 == 1) {
            return;
        }
    }

    pObj->field_008++;
}

/**
 * @brief Advances the entry index
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801D1868(Unk801D1408* pObj) {
    if (pObj->field_19C == 0 || pObj->field_000 == 0) {
        return;
    }
    {
        if (pObj->field_008 >= pObj->field_004 - 1) {
            if (pObj->field_1A0 == 0) {
                pObj->field_008 = 0;
                return;
            }
            if (pObj->field_1A0 != 1) {
                return;
            }
            return;
        }

        pObj->field_008++;
    }
}

extern "C" void* fn_801D2684(void* pObj) {
    ((u32*)pObj)[1] = (u32)lbl_803C1D68;

    Unk801D2580* pState = (Unk801D2580*)__nw__FUl(0xC);
    if (pState != NULL) {
        pState = fn_801D2620(pState, 0, (u16*)lbl_803841B8);
    }
    ((u32*)pObj)[0] = (u32)pState;
    return pObj;
}

/**
 * @brief Entry of the 4-entry array at 0x30
 */
struct Unk801D24DCEntry {
    u8 pad_00[0x48];
    RPSysKokeshi* pKokeshi; // at 0x48
};

extern "C" void fn_801D24DC(u8* pObj, s32 create) {
    Unk801D24DCEntry* pEntry = (Unk801D24DCEntry*)(pObj + 0x30);

    s32 i = 0;
    do {
        if (create != 0) {
            RPSysKokeshiGenInfo info;
            info.SetGenType((RPSysKokeshiManager::GenType)0);
            info.SetPlayerNo(i);
            pEntry->pKokeshi = new RPSysKokeshi(&info);
        } else {
            pEntry->pKokeshi = NULL;
        }
        i++;
        pEntry++;
    } while (i < 4);
}
