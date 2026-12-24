#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_80201A48.h>
#include <Pack/RPSports/RPSportsCommon/Unk80206A70.h>

/**
 * @brief Object operated on by this unit
 */
struct Unk802013D0 {
    // total size: 0x260
    u8 pad_00[0x170];        // offset 0x0, size 0x170
    RPSysLayout* pLayout;    // offset 0x170, size 0x4
    u8 pad_174[0x25D - 0x174]; // offset 0x174, size 0xE9
    u8 field_0x25D;          // offset 0x25D, size 0x1
};

/**
 * @brief View of the table entry shared with fn_802016CC
 */
struct Unk802013D0Entry {
    s32 field_0x0;  // at 0x0
    s32 field_0x4;  // at 0x4
    s32 field_0x8;  // at 0x8
    s32 field_0xC;  // at 0xC
    s32 field_0x10; // at 0x10
    s32 field_0x14; // at 0x14
    s32 field_0x18; // at 0x18
};

extern "C" Unk80201A48Entry* fn_801F9390(void* pObj, s32 arg);
extern "C" const char* fn_801F84C0(void* pObj);
extern "C" u8* fn_801F8534(void* pObj);
extern "C" void fn_80206AE8(Unk80206A70* pObj);
extern "C" void fn_801F90E0(void* pThis, void* pArg, s32 idx);
extern "C" void* fn_80206A30(void* pObj, int freeFlag);
extern "C" bool fn_802068A4(void* pObj, int index, wchar_t* pBuffer,
                            u32 maxLen, bool fullSize);

extern "C" Unk80201A48Mgr* lbl_804BF730;
extern "C" Unk80201A48Mode* lbl_804BF708;
extern "C" void* lbl_804BF740;
extern "C" const char* lbl_803C31E4[];
extern "C" {
//! @brief Menu entry table, 0x968 bytes (86 entries), at 0x804A4AA0
Unk802013D0Entry lbl_804A4AA0[86];

//! @brief Name buffer the menu texts are formatted into, at 0x804A5408
wchar_t lbl_804A5408[32];
}
extern "C" s32 lbl_804BF75C;
extern "C" char lbl_80389958[];

/**
 * @brief Unused stub
 */
extern "C" void fn_80201A44() {}

/**
 * @brief Calculates the layout of this object
 *
 * @param pObj Object
 */
extern "C" void fn_80201A3C(Unk802013D0* pObj) {
    pObj->pLayout->calc();
}

/**
 * @brief Clears a flag of this object
 *
 * @param pObj Object
 */
extern "C" void fn_80201A30(Unk802013D0* pObj) {
    pObj->field_0x25D = 0;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80201A2C() {}

/**
 * @brief Starts the stream sound for the current player state
 */
extern "C" void fn_802016CC() {
    Unk80201A48Entry* pPlayer = fn_801F9390(lbl_804BF740, -1);

    if (pPlayer->mUnk28 != 0) {
        RPSndAudioMgr::instance()->startStream(lbl_80389958 + 0x3D1);
    } else if (pPlayer->mUnk29 != 0) {
        RPSndAudioMgr::instance()->startStream(lbl_80389958 + 0x3E8);
    } else {
        RPSndAudioMgr::instance()->startStream(lbl_80389958 + 0x3FF);
    }
}

/**
 * @brief Sets up the text boxes of the sports menu from the entry table
 *
 * @param pObj Object
 */
extern "C" void fn_802013D0(Unk802013D0* pObj) {
    s32 mode = ((Unk80201A48Mgr*)lbl_804BF730)->mMode;
    s32 cursor = (s32)lbl_804BF708->mCursor;
    void* pPlayer = (void*)fn_801F9390(lbl_804BF740, -1);
    int flag = 0;

    for (int i = 0; i < 0x19; i++) {
        for (int j = 0; j < lbl_804BF75C; j++) {
            Unk802013D0Entry* pEntry = &lbl_804A4AA0[j];
            bool match = false;
            if (mode == pEntry->field_0x8 && cursor == pEntry->field_0xC) {
                match = true;
            }
            s32 type = pEntry->field_0x0;
            s32 value = pEntry->field_0x10;
            s32 group = pEntry->field_0x14;
            s32 index = pEntry->field_0x18;

            if (i != pEntry->field_0x4) {
                continue;
            }

            switch (type) {
            case 0:
                if (match) {
                    pObj->pLayout->findTextBox(lbl_803C31E4[i])
                        ->setMessage(lbl_804BF730->mpMessage, group, index, 0);
                }
                break;

            case 1:
                pObj->pLayout->findTextBox(lbl_803C31E4[i])
                    ->setMessage(lbl_804BF730->mpMessage, group, index, 0);
                break;

            case 2: {
                u8* pIcon;
                const char* pName;
                pName = fn_801F84C0(pPlayer);
                pIcon = fn_801F8534(pPlayer);
                RPSysMessage* pMessage = lbl_804BF730->mpMessage;

                if (pIcon != NULL) {
                    pObj->pLayout->findTextBox(lbl_803C31E4[i])
                        ->setMessage(pMessage, group, index, 2, pIcon, pName);
                } else {
                    pObj->pLayout->findTextBox(lbl_803C31E4[i])
                        ->setMessage(pMessage, group, index, 0);
                }
                break;
            }

            case 3: {
                Unk80206A70 params;
                Unk80206A70 key;
                void* pMgr = lbl_804BF740;
                fn_80206AE8(&key);
                fn_801F90E0(&params, pMgr, -1);
                key.mKey = params.mKey;
                fn_80206A30(&params, -1);
                flag = fn_802068A4(&key, value, lbl_804A5408, 0x20, false);
                pObj->pLayout->findTextBox(lbl_803C31E4[i])
                    ->setText(lbl_804A5408, 0);
                fn_80206A30(&key, -1);
                break;
            }

            case 4:
                if (match) {
                    if (flag != 0) {
                        if (value == 1) {
                            pObj->pLayout->findTextBox(lbl_803C31E4[i])
                                ->setMessage(lbl_804BF730->mpMessage, group,
                                             index, 0);
                        }
                    } else {
                        if (value == 2) {
                            pObj->pLayout->findTextBox(lbl_803C31E4[i])
                                ->setMessage(lbl_804BF730->mpMessage, group,
                                             index, 0);
                        }
                    }
                }
                break;
            }
        }
    }
}
