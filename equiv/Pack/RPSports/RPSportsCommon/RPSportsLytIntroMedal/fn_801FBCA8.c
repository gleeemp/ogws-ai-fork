// Behaviour-equivalent tier: fills the intro medal's text box from the medal table.
// The unit has no header of its own, so the object layouts are declared here at the offsets
// the unit's code uses, and the externals keep the names the retail binary gives them.
#include <types.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSports/RPSportsCommon/Unk80206A70.h>

// Data left in the retail binary, not yet reproduced from source
extern "C" void* lbl_804BF730;
extern "C" void* lbl_804BF740;
extern "C" void* lbl_804BF708;
extern "C" u32 lbl_804A48A0[];
extern "C" s32 lbl_804BF750;
extern "C" u8 lbl_803889A0[];

// Functions defined in other units
extern "C" s32 fn_801F9390(void* pMgr, s32 arg);
extern "C" void fn_80206AE8(Unk80206A70* pObj);
extern "C" void* fn_80206A30(Unk80206A70* pObj, s32 freeFlag);
extern "C" bool fn_802068A4(Unk80206A70* pObj, int index, wchar_t* pBuffer,
                            u32 maxLen, bool fullSize);
extern "C" void fn_801F7D58(Unk80206A70* pOut, void* pEntry);
extern "C" u16 fn_801F8010(void* pEntry);

/**
 * @brief Intro medal of the intro scene
 * @details Only the layout it owns is read here.
 */
struct UnkIntroMedal {
    void* mpUnk00;         // at 0x00
    RPSysLayout* mpLayout; // at 0x04
};

/**
 * @brief Manager object seen through lbl_804BF730
 */
struct UnkIntroMedalMgr {
    u8 unk00[0x54];         // at 0x00
    s32 field_54;          // at 0x54
    u8 unk58[0x60 - 0x58];  // at 0x58
    RPSysMessage* field_60; // at 0x60
};

/**
 * @brief Game state object seen through lbl_804BF708
 */
struct UnkIntroMedalMode {
    u8 unk00[0xC]; // at 0x00
    s32 mCursor;   // at 0x0C
};

/**
 * @brief One medal of the table filled by fn_801FC648
 */
struct UnkIntroMedalEntry {
    s32 field_0;  // at 0x0
    s32 field_4;  // at 0x4
    s32 field_8;  // at 0x8
    s32 field_C;  // at 0xC
    s32 field_10; // at 0x10
};

/**
 * @brief Medal table at lbl_804A48A0 and its two string buffers
 */
struct UnkIntroMedalTable {
    UnkIntroMedalEntry entries[16]; // at 0x0
    wchar_t buf0[0x20];             // at 0x140
    wchar_t buf1[0x20];             // at 0x180
};

/**
 * @brief Fills the medal text box from the entry table
 *
 * @param pObj Medal
 */
extern "C" void fn_801FBCA8(UnkIntroMedal* pObj) {
    UnkIntroMedalMgr* pMgr = (UnkIntroMedalMgr*)lbl_804BF730;
    UnkIntroMedalTable* pTable = (UnkIntroMedalTable*)lbl_804A48A0;
    s32 mode = pMgr->field_54;
    s32 cursor = ((UnkIntroMedalMode*)lbl_804BF708)->mCursor;
    void* pPlayer = (void*)fn_801F9390(lbl_804BF740, -1);
    RPSysMessage* pMessage = pMgr->field_60;

    Unk80206A70 key;
    fn_80206AE8(&key);

    Unk80206A70 tmp;
    fn_801F7D58(&tmp, pPlayer);
    key.mKey = tmp.mKey;
    fn_80206A30(&tmp, -1);

    RPSysLytTextBox* pTextBox =
        pObj->mpLayout->findTextBox((const char*)(lbl_803889A0 + 0x41));

    for (s32 i = 0; i < lbl_804BF750; i++) {
        UnkIntroMedalEntry* pEntry = &pTable->entries[i];
        if (pEntry->field_0 != mode || pEntry->field_4 != cursor) {
            continue;
        }
        s32 index = pEntry->field_10;
        if (!fn_802068A4(&key, 0, pTable->buf0, 0x20, true)) {
            index++;
        }
        if (pEntry->field_8 == 1) {
            pTextBox->setMessage(pMessage, pEntry->field_C, index, 1,
                                 pTable->buf0);
        } else {
            fn_802068A4(&key, 1, pTable->buf1, 0x20, true);
            pTextBox->setMessage(pMessage, pEntry->field_C, index, 2,
                                 pTable->buf0, pTable->buf1);
        }
    }

    pTextBox->SetVisible(fn_801F8010(pPlayer) != 0);
    fn_80206A30(&key, -1);
}
