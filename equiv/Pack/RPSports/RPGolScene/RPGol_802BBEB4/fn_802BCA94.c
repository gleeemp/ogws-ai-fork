// Behaviour-equivalent tier: the golf shot's BGM step, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

// Extern Functions
extern "C" void fn_801F5014(void* pObj, s32 arg1, s32 arg2, f32 value, s32 arg3);
extern "C" void fn_802BABE8(void* pObj, s32 arg1, s32 arg2);
extern "C" s32 fn_80297088(void* pObj);
extern "C" void fn_802BB458(void* pObj, f32 value);
extern "C" const char* GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(void* pArchive, u32 id);

// Extern Data
extern u8* spInstance__13RPSndAudioMgr;
extern u8* lbl_804BF730;
extern u8* lbl_804BF890;
extern u8* lbl_804BF948;
extern f32 lbl_804C4A80;

extern "C" void fn_802BCA94(void* pObj) {
    u8* pObjB = (u8*)pObj;

    if (*(f32*)(pObjB + 0xE0) == lbl_804C4A80) {
        fn_801F5014(*(u8**)(lbl_804BF730 + 0x6C), 0, 0xA, lbl_804C4A80, 0);

        // Start the BGM track on the sound manager unless it is already playing it.
        u8* pSnd = spInstance__13RPSndAudioMgr;
        bool bgmPlaying = false;
        if (*(u8*)(pSnd + 0x970) != 0) {
            const char* pName =
                GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(*(void**)(pSnd + 0x100), 0x54);
            bgmPlaying = pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M';
        }
        if (!bgmPlaying) {
            ((RPSndAudioMgrVt*)pSnd)->V44((u8*)pSnd + 0x928, 0x54);
        }

        pSnd = spInstance__13RPSndAudioMgr;
        bgmPlaying = false;
        if (*(u8*)(pSnd + 0x970) != 0) {
            const char* pName =
                GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(*(void**)(pSnd + 0x100), 0x80);
            bgmPlaying = pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M';
        }
        if (!bgmPlaying) {
            ((RPSndAudioMgrVt*)pSnd)->V44((u8*)pSnd + 0x928, 0x80);
        }
        return;
    }

    // The value differs from the constant: queue the other BGM track and refresh the wind sound.
    u8* pSnd = spInstance__13RPSndAudioMgr;
    RPGolWindSound* pSound = ((RPGolWind948*)lbl_804BF948)->mpSound;

    bool bgmPlaying = false;
    if (*(u8*)(pSnd + 0x970) != 0) {
        const char* pName =
            GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(*(void**)(pSnd + 0x100), 0x3E);
        bgmPlaying = pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M';
    }
    if (!bgmPlaying) {
        ((RPSndAudioMgrVt*)pSnd)->V44((u8*)pSnd + 0x928, 0x3E);
    }

    if (*(s32*)(pObjB + 0xEC) > 0) {
        pSound->m78 = 1;

        pSnd = spInstance__13RPSndAudioMgr;
        bgmPlaying = false;
        if (*(u8*)(pSnd + 0x970) != 0) {
            const char* pName =
                GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(*(void**)(pSnd + 0x100), 0x87);
            bgmPlaying = pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M';
        }
        if (!bgmPlaying) {
            ((RPSndAudioMgrVt*)pSnd)->V44((u8*)pSnd + 0x928, 0x87);
        }
    } else {
        pSound->m78 = 0;
    }

    u8* pCtx = *(u8**)(lbl_804BF890 + 0x6B4);
    s32 state = fn_80297088(pCtx);
    fn_802BB458(pSound, *(f32*)(pObjB + 0xE0));

    pSound->m68 = (u8)state;
    pSound->m80 = 0;
    pSound->m7C = (state == 0) ? 7 : 0;
    fn_802BABE8(lbl_804BF948, 9, 1);
}
