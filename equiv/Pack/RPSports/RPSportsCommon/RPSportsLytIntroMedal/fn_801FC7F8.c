// Behaviour-equivalent tier: fills the intro medal's score text boxes.
// The unit has no header of its own, so the object layouts are declared here at the
// offsets the unit's code uses, and the externals keep the names the retail binary gives them.
#include <types.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>

// Data left in the retail binary, not yet reproduced from source
extern "C" void* lbl_804BF730;
extern "C" void* lbl_804BF740;
extern "C" wchar_t lbl_804A4A60[];
extern "C" u8 lbl_80388B48[];

// Functions defined in other units
extern "C" s32 fn_801F9410(void* pMgr);
extern "C" void* fn_801F9390(void* pMgr, s32 arg);
extern "C" f32 fn_801F8360(void* pObj, s32 count);
extern "C" s32 fn_801BEBC0(s32 max);

/**
 * @brief Layout owner of the medal list
 * @details Only the layout it owns is read here.
 */
struct UnkIntroMedalPanes {
    void* mpUnk00;         // at 0x00
    RPSysLayout* mpLayout; // at 0x04
};

/**
 * @brief Manager object seen through lbl_804BF730
 */
struct UnkIntroMedalMgr {
    u8 pad_00[0x54];         // at 0x00
    s32 field_54;            // at 0x54
    u8 pad_58[0x60 - 0x58];   // at 0x58
    RPSysMessage* field_60;   // at 0x60
};

/**
 * @brief Gets the medal score from the current player
 *
 * @param pObj Object
 * @return Score value
 */
extern "C" f32 fn_801FC7F8(UnkIntroMedalPanes* pObj) {
    void* pMgr = lbl_804BF740;
    RPSysMessage* pMessage = ((UnkIntroMedalMgr*)lbl_804BF730)->field_60;
    s32 count = fn_801F9410(pMgr);

    void* pPlayer0 = fn_801F9390(pMgr, 0);
    s32 value = (s32)fn_801F8360(pPlayer0, 0);
    RPSysStringUtility::GetStringHalfSizeNumber(value, lbl_804A4A60, 0x20,
                                                false);

    pObj->mpLayout->findTextBox((const char*)lbl_80388B48)
        ->setMessage(pMessage, 0x58B7, 0, 1, lbl_804A4A60);
    pObj->mpLayout->findTextBox((const char*)(lbl_80388B48 + 0x0C))
        ->setMessage(pMessage, 0x58B7, 0, 1, lbl_804A4A60);

    if (count == 2) {
        void* pPlayer1 = fn_801F9390(pMgr, 1);
        value = (s32)fn_801F8360(pPlayer1, 0);
    } else {
        s32 limit = ((UnkIntroMedalMgr*)lbl_804BF730)->field_54 == 0 ? 0x4B0
                                                                     : 0x5DC;
        if (value > limit) {
            value = limit;
        }
        value = value + fn_801BEBC0(100) + 0x32;
    }

    RPSysStringUtility::GetStringHalfSizeNumber(value, lbl_804A4A60, 0x20,
                                                false);
    pObj->mpLayout->findTextBox((const char*)(lbl_80388B48 + 0x18))
        ->setMessage(pMessage, 0x58C1, 0, 1, lbl_804A4A60);
    pObj->mpLayout->findTextBox((const char*)(lbl_80388B48 + 0x24))
        ->setMessage(pMessage, 0x58C1, 0, 1, lbl_804A4A60);

    return (f32)value;
}
