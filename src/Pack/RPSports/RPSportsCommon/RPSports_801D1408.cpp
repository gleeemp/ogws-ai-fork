#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPSystem/RPSysPlayerMgr.h>

// Extern Functions

// Extern Data
extern u32 lbl_80384070[];
/**
 * @brief String table of the A+B press HUD resources and pane patterns
 * @details Members are the NUL-terminated strings of the retail pool, in pool order.
 */
struct Unk80384080Strings {
    char seCT[0x1A];    // at 0x0
    char seTV[0x1A];    // at 0x1A
    char arc[0xC];      // at 0x34
    char brlyt[0x11];   // at 0x40
    char inAnm[0x17];   // at 0x51
    char outAnm[0x18];  // at 0x68
    char bg[0x8];       // at 0x80
    char main[0xA];     // at 0x88
    char player[0xE];   // at 0x92
    char color1[0xF];   // at 0xA0
    char color2[0xF];   // at 0xAF
    char led[0xB];      // at 0xBE
    char ledPane[0xE];  // at 0xC9
    char ledAnm[0x18];  // at 0xD7
    char ok[0xA];       // at 0xEF
    char okAnm[0x19];   // at 0xF9
    char pName[0xD];    // at 0x112
    char okTxt[0xA];    // at 0x11F
    char abPress[0xD];  // at 0x129
    char unk136[0x2];   // at 0x136
};

extern "C" const Unk80384080Strings lbl_80384080 = {
    "SE_TR_COMMON_Push_AB_CTSP",
    "SE_TR_COMMON_Push_AB_TVSP",
    "ABPress.arc",
    "ABPress_00.brlyt",
    "ABPress_00_in_00.brlan",
    "ABPress_00_out_00.brlan",
    "N_bg_00",
    "N_main_00",
    "N_player_%02d",
    "P_pColor1_%02d",
    "P_pColor2_%02d",
    "N_LED_%02d",
    "P_P%dLED_%02d",
    "ABPress_00_LED_00.brlan",
    "N_ok_%02d",
    "ABPress_00_inOK_00.brlan",
    "T_pName_%02d",
    "T_ok_%02d",
    "T_ABPress_00",
};
const u32 lbl_803841B8[6] = {134217736, 16777220, 67109376, 33555456, 67584, 131072};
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

/**
 * @brief Constructs the button state list
 *
 * @param pObj Unknown object
 * @param index Controller index
 * @param pStates Button state array
 */
extern "C" Unk801D2580* fn_801D2620(Unk801D2580* pObj, s32 index, u16* pStates) __attribute__((never_inline));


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
 * @brief Entry of the 4-entry array at 0x30
 */
struct Unk801D24DCEntry {
    u8 pad_00[0x48];
    RPSysKokeshi* pKokeshi; // at 0x48
};

/**
 * @brief Pair of in/out animations and the pane they target
 */
struct Unk801D2204Group {
    RPSysLytAnmObj* pAnmIn; // at 0x0
    RPSysLytAnmObj* pAnmOut; // at 0x4
    nw4r::lyt::Pane* pPane; // at 0x8
};

/**
 * @brief One per-player group of layout panes and animations
 */
struct Unk801D2204Entry {
    nw4r::lyt::Pane* pPane00;     // at 0x0
    RPSysLytPicture* pPic04;      // at 0x4
    RPSysLytPicture* pPic08;      // at 0x8
    RPSysLytAnmObj* pAnm0C[4];    // at 0xC
    nw4r::lyt::Pane* pPane1C;     // at 0x1C
    nw4r::lyt::Pane* pPane20;     // at 0x20
    RPSysLytAnmObj* pAnm24;       // at 0x24
    RPSysLytAnmObj* pAnm28;       // at 0x28
    nw4r::lyt::Pane* pPane2C[4];  // at 0x2C
    s32 field_3C;                 // at 0x3C
    u8 field_40;                  // at 0x40
    u8 pad_41[3];                 // at 0x41
    RPSysLytTextBox* pTxt44;      // at 0x44
    RPSysKokeshi* pKokeshi;       // at 0x48
};

/**
 * @brief Object built by fn_801D2204
 */
struct Unk801D2204 {
    s32 field_000;                 // at 0x0
    s32 field_004;                 // at 0x4
    RPSysLayout* pLayout08;        // at 0x8
    RPSysMessage* pMessage0C;      // at 0xC
    s32 field_010;                 // at 0x10
    u8 field_014;                  // at 0x14
    u8 pad_015[3];                 // at 0x15
    Unk801D2204Group groups[2];    // at 0x18
    Unk801D2204Entry entries[4];   // at 0x30
};

extern "C" void* fn_801D2684(void* pObj) {
    ((u32*)pObj)[1] = (u32)lbl_803C1D68;

    Unk801D2580* pState = (Unk801D2580*)::operator new(0xC);
    if (pState != NULL) {
        pState = fn_801D2620(pState, 0, (u16*)lbl_803841B8);
    }
    ((u32*)pObj)[0] = (u32)pState;
    return pObj;
}

/**
 * @brief Deleting destructor
 *
 * @param pBlock Memory block
 * @param mode Delete mode
 */
extern "C" void* fn_801D2644(void* pBlock, s32 mode) {
    if (pBlock != NULL && mode > 0) {
        ::operator delete(pBlock);
    }
    return pBlock;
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
 * @brief Polls the controller buttons of a wrapper object
 *
 * @param pObj Wrapper object
 */
extern "C" void fn_801D2634(void** pObj) {
    fn_801D259C((Unk801D2580*)*pObj);
}

extern "C" Unk801D2580* fn_801D2620(Unk801D2580* pObj, s32 index, u16* pStates) {
    pObj->field_000 = index;
    pObj->field_004 = pStates;
    pObj->field_008 = 0;
    return pObj;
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

extern "C" bool fn_801D2580(Unk801D2580* pObj) {
    return pObj->field_004[pObj->field_008] == 0;
}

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

// TODO(fork): 99.04% registers: instruction sequence and offsets match; only the
// callee-saved register assignment differs (pAccessor r28 vs r27, group walker r29
// vs r28, group counter r31 vs r29, pEntry r27 vs r29).
/**
 * @brief Builds the player HUD layout and its animations
 *
 * @param pObj Object
 * @param pArchive Archive holding the layout resources
 * @param pMessage Message resource
 * @param flag Whether the extra animation is created
 */
extern "C" void fn_801D2204(Unk801D2204* pObj, EGG::Archive* pArchive,
                           RPSysMessage* pMessage, s32 flag) {
    char name[0x100];

    pObj->pMessage0C = pMessage;

    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);

    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, lbl_80384080.arc, NULL);
    pAccessor->mountArchive(pFile, NULL);

    pObj->pLayout08 = RPSysLayout::create(
        NULL, pAccessor, lbl_80384080.brlyt);

    for (int i = 0; i < 2; i++) {
        pObj->groups[i].pAnmIn = pObj->pLayout08->createAnmObj(
            NULL, pAccessor, lbl_80384080.inAnm);
        pObj->groups[i].pAnmOut = pObj->pLayout08->createAnmObj(
            NULL, pAccessor, lbl_80384080.outAnm);
    }

    pObj->groups[0].pPane =
        pObj->pLayout08->findPane(lbl_80384080.bg);
    pObj->groups[1].pPane =
        pObj->pLayout08->findPane(lbl_80384080.main);

    Unk801D2204Entry* pEntry = pObj->entries;
    for (int i = 0; i < 4; i++) {
        sprintf(name, lbl_80384080.player, i);
        pEntry->pPane00 = pObj->pLayout08->findPane(name);

        sprintf(name, lbl_80384080.color1, i);
        pEntry->pPic04 = pObj->pLayout08->findPicture(name);

        sprintf(name, lbl_80384080.color2, i);
        pEntry->pPic08 = pObj->pLayout08->findPicture(name);

        sprintf(name, lbl_80384080.led, i);
        pEntry->pPane1C = pObj->pLayout08->findPane(name);

        for (int j = 0; j < 4; j++) {
            sprintf(name, lbl_80384080.ledPane, j + 1, i);
            pEntry->pPane2C[j] = pObj->pLayout08->findPane(name);
            pEntry->pAnm0C[j] = pObj->pLayout08->createAnmObj(
                NULL, pAccessor, lbl_80384080.ledAnm);
        }

        sprintf(name, lbl_80384080.ok, i);
        pEntry->pPane20 = pObj->pLayout08->findPane(name);

        pEntry->pAnm24 = pObj->pLayout08->createAnmObj(
            NULL, pAccessor, lbl_80384080.okAnm);
        pEntry->pAnm28 = pObj->pLayout08->createAnmObj(
            NULL, pAccessor, lbl_80384080.okAnm);

        sprintf(name, lbl_80384080.pName, i);
        pEntry->pTxt44 = pObj->pLayout08->findTextBox(name);

        if (flag == 0) {
            pEntry->pKokeshi = NULL;
        }

        sprintf(name, lbl_80384080.okTxt, i);
        pObj->pLayout08->findTextBox(name)->setMessage(pObj->pMessage0C, 0x367, 0, 0);

        pEntry++;
    }

    pObj->pLayout08->findTextBox(lbl_80384080.abPress)
        ->setMessage(pObj->pMessage0C, 0x370, 0, 0);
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

// TODO(fork): 98.36% registers: instruction sequence matches; compiler register allocation differs.
/**
 * @brief Advances the A+B press HUD state and animations
 *
 * @param pObj Object built by fn_801D2204
 */
extern "C" void fn_801D1AC0(Unk801D2204* pObj) {
    if (pObj->field_000 == 0) {
        return;
    }

    if (pObj->field_004 < 0) {
        pObj->field_004 = 0;
    }

    switch (pObj->field_000) {
    case 0:
        break;

    case 1:
        pObj->pLayout08->reset();
        pObj->pLayout08->unbindAllAnmObj();

        for (int i = 0; i < 2; i++) {
            RPSysLayout::bindAnmObjToPane(pObj->groups[i].pAnmIn,
                                          pObj->groups[i].pPane, true);
            pObj->groups[i].pAnmIn->restart();
        }

        for (int i = 0; i < 4; i++) {
            Unk801D2204Entry* pEntry = &pObj->entries[i];
            RPSysLayout::forceBindAnmObjToPane(pEntry->pAnm24, pEntry->pPane1C,
                                               true);
            RPSysLayout::forceBindAnmObjToPane(pEntry->pAnm28, pEntry->pPane20,
                                               true);
            pEntry->pAnm24->restart();
            pEntry->pAnm28->restart();

            for (int j = 0; j < 4; j++) {
                RPSysLayout::forceBindAnmObjToPane(
                    pEntry->pAnm0C[j], pEntry->pPane2C[j], true);
                pEntry->pAnm0C[j]->restart();
            }

            pEntry->field_40 = 0;
            pEntry->field_3C = 0;
        }

        pObj->field_000 = 2;
        pObj->field_004 = -1;
        break;

    case 2:
        if (pObj->groups[0].pAnmIn->isFinished()) {
            pObj->field_000 = 3;
            pObj->field_004 = -1;
        }
        break;

    case 4:
        if (pObj->field_004 == 0x3C) {
            for (int i = 0; i < 2; i++) {
                RPSysLayout::unbindAnmObjToPane(pObj->groups[i].pAnmIn,
                                                pObj->groups[i].pPane, true);
                RPSysLayout::unbindAnmObjToPane(pObj->groups[i].pAnmOut,
                                                pObj->groups[i].pPane, true);
                RPSysLayout::bindAnmObjToPane(pObj->groups[i].pAnmOut,
                                              pObj->groups[i].pPane, true);

                for (int j = 0; j < 4; j++) {
                    RPSysLayout::unbindAnmObjToPane(pObj->groups[i].pAnmOut,
                                                    pObj->entries[j].pPane1C,
                                                    true);
                    RPSysLayout::unbindAnmObjToPane(pObj->groups[i].pAnmOut,
                                                    pObj->entries[j].pPane20,
                                                    true);
                }

                if (pObj->field_010 != -1) {
                    pObj->groups[i].pAnmOut->restart();
                }
            }
        }

        if (pObj->field_004 > 0x3C) {
            if (pObj->field_010 == -1) {
                pObj->field_014 = 1;
            } else if (pObj->groups[0].pAnmOut->isFinished()) {
                pObj->field_000 = 0;
                pObj->field_004 = -1;
                pObj->field_014 = 1;
            }
        }
        break;

    default:
        break;
    }

    pObj->field_004++;

    s32 allActive = 1;
    Unk801D2204Entry* pEntry = pObj->entries;
    for (s32 i = 0; i < 4; i++, pEntry++) {
        s32 player = pObj->field_010;
        if (player == -1) {
            player = i;
        }

        if (i >= RPSysPlayerMgr::instance()->getPlayerNum() ||
            (i != 0 && pObj->field_010 >= 0)) {
            pEntry->pPane00->SetVisible(false);
            continue;
        }

        pEntry->pPane00->SetVisible(true);

        s32 channel = RPSysPlayerMgr::instance()->getChannel(player);
        s32 channelId =
            EGG::CoreControllerMgr::instance()->getNthController(channel)
                ->getChannelID();

        pEntry->pPic04->applyPlayerColor(player);
        pEntry->pPic08->applyPlayerColor(player);

        pEntry->pAnm0C[0]->setFrame((f32)channelId);
        pEntry->pAnm0C[1]->setFrame((f32)channelId);
        pEntry->pAnm0C[2]->setFrame((f32)channelId);
        pEntry->pAnm0C[3]->setFrame((f32)channelId);

        if (pEntry->field_3C == 0) {
            pEntry->field_3C = 1;
        }

        if (pObj->field_000 == 3 && pEntry->field_3C != 2 &&
            EGG::CoreControllerMgr::instance()
                ->getNthController(channel)
                ->down(EGG::cCORE_BUTTON_A) &&
            EGG::CoreControllerMgr::instance()
                ->getNthController(channel)
                ->down(EGG::cCORE_BUTTON_B)) {
            pEntry->field_3C = 2;

            const char* pSeName = lbl_80384080.seCT;

            u32 remoteFlags[4] = {1, 2, 4, 8};
            u32 remote = remoteFlags[channel];

            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                pSeName, remote);
            RPSndAudioMgr::instance()->startSystemSeWithRemote(
                pSeName + 0x1A, remote);
        }

        if (pEntry->field_3C != 2) {
            allActive = 0;
        }

        if (pEntry->field_3C != 2) {
            pEntry->pPane20->SetVisible(false);
            pEntry->pAnm24->setRate(0.0f);
            pEntry->pAnm28->setRate(0.0f);
        } else {
            pEntry->pPane20->SetVisible(true);
            pEntry->pAnm24->setRate(1.0f);
            pEntry->pAnm28->setRate(1.0f);
        }

        pEntry->pTxt44->setMessage(
            pObj->pMessage0C, 0x366, 0, 1,
            pObj->entries[player].pKokeshi->GetAdditionalInfo()->name);
    }

    if (pObj->field_000 == 3 && allActive != 0) {
        pObj->field_000 = 4;
        pObj->field_004 = -1;

        if (pObj->field_010 == -1) {
            for (s32 i = 0; i < RPSysPlayerMgr::instance()->getPlayerNum();
                 i++) {
                RPSysPlayerMgr::instance()->setABPress(i);
            }
        } else {
            RPSysPlayerMgr::instance()->setABPress(pObj->field_010);
        }
    }

    if (pObj->field_000 != 0) {
        pObj->pLayout08->calc();
    }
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
 * @brief Returns the byte at 0x14
 *
 * @param pObj Unknown object
 */
extern "C" u8 fn_801D1948(Unk801D1408* pObj) {
    return pObj->field_014;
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
        pObj->mpEntries[i] = (Unk801D1428Entry*)::operator new(0xC);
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

/**
 * @brief Interpolates the value of the current entry
 *
 * @param pObj Unknown object
 * @return Interpolated value
 */
extern "C" s32 fn_801D174C(Unk801D174C* pObj) {
    if (pObj->count == 0) {
        return 0xFF;
    }
    if (pObj->count == 1) {
        return pObj->entries[0]->field_08;
    }

    s32 i = 1;
    for (; i < pObj->count; i++) {
        Unk801D174CEntry* pEntry = pObj->entries[i];
        if (pEntry == NULL) {
            return 0;
        }
        if (pEntry->field_04 > pObj->field_08) {
            break;
        }
    }

    s32 prevIndex = i - 1;
    Unk801D174CEntry* pPrev = pObj->entries[prevIndex];
    Unk801D174CEntry* pCur = pObj->entries[i];

    f32 prevValue = (f32)pPrev->field_08;
    f32 curValue = (f32)pCur->field_08;
    f32 range = (f32)(pCur->field_04 - pPrev->field_04);
    f32 t = (f32)(pObj->field_08 - pPrev->field_04);

    return (s32)(prevValue + t * (curValue - prevValue) / range);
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
 * @brief Sets the state field to 1
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801D16C8(Unk801D1408* pObj) {
    pObj->field_19C = 1;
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
        pObj->mpEntries[i] = (Unk801D1428Entry*)::operator new(0x10);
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
 * @brief Interpolates the 2D position of the current entry
 *
 * @param pObj Unknown object
 * @return Interpolated position
 */
extern "C" Vec2f fn_801D14AC(Unk801D14AC* pObj) {
    Vec2f pos;
    pos.x = 0.0f;
    pos.y = 0.0f;

    if (pObj->count <= 1) {
        return pObj->entries[0]->pos;
    }

    s32 i = 1;
    for (; i < pObj->count; i++) {
        Unk801D14ACEntry* pEntry = pObj->entries[i];
        if (pEntry == NULL) {
            return pos;
        }
        if (pEntry->field_04 > pObj->field_08) {
            break;
        }
    }

    s32 prevIndex = i - 1;
    Unk801D14ACEntry* pPrev = pObj->entries[prevIndex];
    Unk801D14ACEntry* pCur = pObj->entries[i];

    Vec2f prevPos = pPrev->pos;
    Vec2f curPos = pCur->pos;
    f32 range = (f32)(pCur->field_04 - pPrev->field_04);
    f32 t = (f32)(pObj->field_08 - pPrev->field_04);

    pos.x = prevPos.x + t * (curPos.x - prevPos.x) / range;
    pos.y = prevPos.y + t * (curPos.y - prevPos.y) / range;

    return pos;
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
 * @brief Sets the state field to 1
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801D141C(Unk801D1408* pObj) {
    pObj->field_19C = 1;
}

/**
 * @brief Tests whether the state field is 1
 *
 * @param pObj Unknown object
 */
extern "C" bool fn_801D1408(Unk801D1408* pObj) {
    return pObj->field_19C == 1;
}
