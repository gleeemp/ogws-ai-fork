#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

// Functions defined in other units
extern "C" void fn_8023EF1C(u8* pObj, s32 value);
extern "C" s32 fn_80244270(void* pObj, s32 arg1, s32 arg2);

// Data defined in other units
extern "C" char lbl_8038C000[];
extern "C" char lbl_803C9E18[];
extern "C" char lbl_803C9E38[];
extern "C" u32 lbl_804A6000;
extern "C" u8* lbl_804BF768;

extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);

/**
 * @brief Player entry used by the player-select update
 */
struct Unk802449E8Entry {
    u8 pad_00[0x8];    // at 0x0
    s32 controller;    // at 0x8
    u8 pad_0C[0x28];   // at 0xC
    void* pTarget;     // at 0x34? (entry + 0x2C from 0x8 base)
};

// TODO(fork): first draft, never attempted before; the sound branches and the
// anm bind/unbind loops are reconstructed from the disassembly and need their types.
extern "C" void fn_802449E8(u8* pThis) {
    u8* pEntry = pThis + 0x84;

    for (s32 i = 3; i >= 0; i--) {
        s32 isFirst = (i == 3) ? 1 : 0;
        u8* pObj = pEntry + 0x200;
        nw4r::lyt::Pane* pPane =
            RPSysLayout::castToBounding(*(nw4r::lyt::Pane**)(pThis + 0x28 + (3 - i) * 4));

        s32 matched = 0;
        s32 played = 0;
        s32 entry = *(s32*)(pThis + 0x14C) - 1;
        u8* pPlayer = pThis + entry * 0x34 + 0x7C;

        do {
            f32 vec[2];
            vec[0] = *(f32*)(pPlayer + 0xC);
            vec[1] = *(f32*)(pPlayer + 0x10);

            if (*(s32*)(pObj + 0x28) == 0) {
                if (!((RPSysLayout*)*(void**)(pThis + 8))->isInsideBounding(
                        (RPSysLytBounding*)pPane, *(EGG::Vector2f*)vec)) {
                    goto next;
                }
                if (*(s32*)(pPlayer + 0x30) == 0) {
                    goto next;
                }
            }

            *(void**)(pPlayer + 0x2C) = pObj;
            matched = 1;

            EGG::CoreController* pController =
                EGG::CoreControllerMgr::instance()->getNthController(*(s32*)(pPlayer + 8));
            if (*(s32*)(pObj + 0x28) == 0) {
                if (!(*(u32*)((u8*)pController + 0x18) & 0x1000)) {
                    goto next;
                }
            }
            if (played != 0) {
                goto skip;
            }
            if (*(u32*)(pThis + 0x58) & 8) {
                goto skip;
            }

            if (isFirst != 0) {
                RPSndAudioMgr* pAudio = RPSndAudioMgr::instance();
                u32 bit = 1 << *(s32*)(pPlayer + 8);
                u32 id = (u32)((nw4r::snd::SoundArchive*)*(void**)((u8*)pAudio + 0x100))
                             ->ConvertLabelStringToSoundId(lbl_8038C000 + 0x2E8);
                if ((s32)id == -1) {
                    system_halt(lbl_803C9E38, 0xCE, lbl_803C9E18, lbl_8038C000 + 0x2E8);
                }
                if (((RPSndAudioMgrVt*)pAudio)->V43((u8*)pAudio + 0x928, id)) {
                    pAudio->setRemote(bit);
                }
                u32 id2 = (u32)((nw4r::snd::SoundArchive*)*(void**)((u8*)pAudio + 0x100))
                              ->ConvertLabelStringToSoundId(lbl_8038C000 + 0x303);
                if ((s32)id2 == -1) {
                    system_halt(lbl_803C9E38, 0xCE, lbl_803C9E18, lbl_8038C000 + 0x303);
                }
                if (((RPSndAudioMgrVt*)pAudio)->V43((u8*)pAudio + 0x928, id2)) {
                    pAudio->setRemote(0xF);
                }
                for (s32 k = 3; k >= 0; k--) {
                    fn_8023EF1C(*(u8**)(*(u8**)(lbl_804BF768 + 0x18) + 0x1E8 + k * 4), 0);
                }
            } else {
                RPSndAudioMgr* pAudio = RPSndAudioMgr::instance();
                u32 bit = 1 << *(s32*)(pPlayer + 8);
                if (((RPSndAudioMgrVt*)pAudio)->V44((u8*)pAudio + 0x928, 0x17)) {
                    pAudio->setRemote(bit);
                }
                if (((RPSndAudioMgrVt*)pAudio)->V44((u8*)pAudio + 0x928, 0x18)) {
                    pAudio->setRemote(0xF);
                }
            }
        skip:
            played = 1;
        next:
            pPlayer -= 0x34;
        } while (--entry >= 0);

        if (*(u32*)(pThis + 0x58) & 8) {
            played = 0;
            matched = 0;
        }

        switch (fn_80244270(pObj, matched, played)) {
        case 1:
            if (matched != 0 && played != 0) {
                *(u32*)(pThis + 0x58) |= 8;
            }
            if (*(s32*)(pThis + 0x2D0) < 0) {
                *(s32*)(pThis + 0x2D0) = i + 4;
                if (isFirst == 0) {
                    *(u32*)(&lbl_804A6000 + 0x10) = i;
                }
            }
            break;
        case 2:
            *(s32*)(pThis + 0x2D4) = i + 4;
            break;
        }

        for (s32 j = 2; j >= 0; j--) {
            RPSysLayout::unbindAnmObjToPane(
                *(RPSysLytAnmObj**)(pObj + 0x1C + j * 4),
                *(nw4r::lyt::Pane**)(pThis + 0x10 + j * 4 + (3 - i) * 4), true);
        }
        RPSysLayout::bindAnmObjToPane(
            *(RPSysLytAnmObj**)(pObj + 0x1C + *(s32*)(pObj + 0x18) * 4),
            *(nw4r::lyt::Pane**)(pThis + 0x18 + (3 - i) * 4), true);

        pEntry -= 0x2C;
    }
}
