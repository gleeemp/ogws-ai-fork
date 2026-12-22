// Behaviour-equivalent tier: whether a player who has to act presses A or B this frame.
//
// In modes 0 and 7 the first player decides; in mode 1 each of the two players the mode
// selects (1: the first, 2: the second, 3: both) decides unless it has no controller.
#include <Pack/types_pack.h>

#include <egg/core.h>

// Extern Data
//! @brief Pointer to the boxing scene
extern "C" void* lbl_804BF958;

// Extern Functions
//! @brief Returns the controller ID assigned to the player at the given index
extern "C" s8 fn_802F5AB0(void* pPlayer);

//! Player entry held by the scene's entry table
struct Unk802CC03CPlayer {
    u8 pad00[0xB4]; // at 0x0
    void* mpUnkB4;  // at 0xB4
};

//! Entry table the scene keeps at 0x414
struct Unk802CC03CLocal {
    u8 pad000[0x414];                // at 0x0
    Unk802CC03CPlayer* mpPlayers[2]; // at 0x414
};

//! Head of the boxing scene
struct Unk802CC03CScene {
    u8 pad00[0x9C];         // at 0x0
    Unk802CC03CLocal* mp9C; // at 0x9C
};

//! Object whose mode and player selection this check reads
struct Unk802CC03C {
    s32 mMode;            // at 0x0
    u8 pad04[0x38 - 0x4]; // at 0x4
    s32 mPlayer;          // at 0x38
};

//! Controller id of a player that has none
static const s32 NO_CONTROLLER = -1;

//! Buttons the players have to press
static const u32 BTN_A_B = EGG::cCORE_BUTTON_A | EGG::cCORE_BUTTON_B;

/**
 * @brief Returns the controller the player at the given index is assigned to
 *
 * @param index Index of the player's entry in the scene's table
 *
 * @return The controller id, or -1 when the player has none
 */
static s32 playerController(int index) {
    Unk802CC03CLocal* pTable = ((Unk802CC03CScene*)lbl_804BF958)->mp9C;

    return fn_802F5AB0(pTable->mpPlayers[index]->mpUnkB4);
}

/**
 * @brief Checks whether the controller with the given id presses A or B
 *
 * @param controller Controller id
 *
 * @return Whether that controller presses A or B
 */
static bool controllerPresses(s32 controller) {
    return EGG::CoreControllerMgr::instance()
        ->getNthController(controller)
        ->downTrigger(BTN_A_B);
}

/**
 * @brief Checks whether the players selected by the mode press A or B
 *
 * @param pObj Unknown object
 *
 * @return Whether a selected player presses A or B
 */
extern "C" bool fn_802CC03C(Unk802CC03C* pObj) {
    bool press = false;

    if (pObj->mMode == 0 || pObj->mMode == 7) {
        press = controllerPresses(playerController(0));
    } else if (pObj->mMode == 1) {
        // The player field selects one player (1: the first, 2: the second) or both (3)
        for (int i = 0; i < 2; i++) {
            bool selected = pObj->mPlayer == 3 ||
                            (pObj->mPlayer == 1 && i == 0) ||
                            (pObj->mPlayer == 2 && i == 1);

            if (selected) {
                s32 controller = playerController(i);
                if (controller != NO_CONTROLLER) {
                    press = controllerPresses(controller) || press;
                }
            }
        }
    }

    return press;
}
