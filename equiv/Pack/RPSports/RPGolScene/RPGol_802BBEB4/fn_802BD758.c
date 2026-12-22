// Behaviour-equivalent tier: golf shot result update and sound cue, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

extern "C" {

extern u8* lbl_804BF920;
extern u8* lbl_804BF8D0;
extern u8* lbl_804BF948;
extern u8* lbl_804BF868;
extern u8* lbl_804BF890;
extern u8* lbl_804BF8C4;
extern u8* lbl_804BF850;
extern u8* spInstance__13RPSndAudioMgr;

s32 fn_802AB30C(void* pObj);
s32 fn_802AB2D4(void* pObj);
s32 fn_802AB2B8(void* pObj);
void fn_802AB144(void* pObj);
s32 fn_802AB230(void* pObj, s32 arg1, s32 arg2);
s32 fn_802AB138(void* pObj);
s32 fn_802AB198(void* pObj, s32 arg1, s32 arg2);
void fn_8029F0A0(void* pObj, s32 arg1, s32 arg2);
void fn_802A0674(void* pObj, s32 arg1, s32 arg2);
void fn_802BABE8(void* pObj, s32 arg1, s32 arg2);
s32 fn_802BAACC(void* pObj, s32 arg1);
void fn_802977C8(void);
void fn_8029D238(void* pObj, u32 arg1, u32 arg2);
void fn_802937C8(void* pObj);
void fn_8028E2EC(void* pObj, u32 arg1);
void fn_802AC2A0(void* pObj);
u32 OSGetTick(void);
const char* GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(void* self, u32 id);

}

// Manager at lbl_804BF920: the shot state pointer sits at 0xC
struct UnkGolShotMgr {
    char unk00[0xC];
    u8* pState; // at 0xC
};

// Object at lbl_804BF890: the wind data pointer sits at 0x6B4
struct UnkGolWindRef {
    char unk00[0x6B4];
    struct UnkGolWindData* pData; // at 0x6B4
};

// Wind data: flag byte at 0x5C, counter pair at 0x98 and 0x9C
struct UnkGolWindData {
    char unk00[0x5C];
    u8 m5C;  // at 0x5C
    char unk5D[0x98 - 0x5D];
    s32 m98; // at 0x98
    s32 m9C; // at 0x9C
};

// Shot state: the table index at 0xE4, and two 4-byte tables at 0xF0 and 0x118
struct UnkGolShotState {
    char unk00[0xE4];
    u32 mIndex; // at 0xE4
};

// Wind manager at lbl_804BF8D0: the sound object pointer at 0x334
struct UnkGolWindMgr {
    char unk00[0x334];
    u8* mp334; // at 0x334
};

// Sound object at lbl_804BF948: the sound record pointer at 0xBC
struct UnkGolWindSoundRef {
    char unk00[0xBC];
    struct UnkGolWindSound* mpSound; // at 0xBC
};

// Sound record: the sequence index at 0x70
struct UnkGolWindSound {
    char unk00[0x70];
    s32 m70; // at 0x70
};

// Sound manager at spInstance__13RPSndAudioMgr
//   0x100: label archive, 0x924: current handle, 0x928: second slot, 0x940/0x944: tick pair, 0x970: flag byte
struct UnkGolSndMgr {
    char unk00[0x100];
    u8* mpArchive; // at 0x100
    char unk104[0x924 - 0x104];
    u8* mpHandle; // at 0x924
    char unk928[0x940 - 0x928];
};

// Handle in slot 0x924: the id word at 0x78
struct UnkGolSndHandle {
    char unk00[0x78];
    u32 mId; // at 0x78
};

// Sound manager virtual calls: slot 0x18 on a handle is V04(0), slot 0xB8 on the manager is V44(slot, id)
typedef void (*UnkVt04)(void* self, s32 arg);
typedef void (*UnkVt44)(void* self, void* slot, s32 id);

static inline void* unkVtSlot(void* obj, u32 off) {
    return *(void**)((*(u8**)obj) + off);
}

/**
 * @brief Updates the golf shot state and plays its result sound
 *
 * @param pObj Object
 */
extern "C" void fn_802BD758(void* pObj) {
    fn_802AB30C(pObj);

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AB144(pObj);
    }

    if (fn_802AB230(pObj, 1, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_8029F0A0(((UnkGolWindMgr*)lbl_804BF8D0)->mp334, 0, 0);
        fn_802BABE8(lbl_804BF948, 2, 0);

        UnkGolWindData* pCtx = ((UnkGolWindRef*)lbl_804BF890)->pData;
        UnkGolShotState* pState = (UnkGolShotState*)((UnkGolShotMgr*)lbl_804BF920)->pState;
        if (pCtx->m5C != 0) {
            fn_802977C8();
        }

        u32 index = pState->mIndex;
        fn_8029D238(lbl_804BF8C4, *(u32*)((u8*)pState + 0xF0 + index * 4),
                    *(u32*)((u8*)pState + 0x118 + index * 4));

        fn_802937C8(lbl_804BF868);
        fn_802A0674(((UnkGolWindMgr*)lbl_804BF8D0)->mp334, 0, 1);
        fn_8028E2EC(lbl_804BF850, 0);

        UnkGolSndMgr* pSnd = (UnkGolSndMgr*)spInstance__13RPSndAudioMgr;
        UnkGolSndHandle* pHandle = (UnkGolSndHandle*)pSnd->mpHandle;
        if (pHandle == NULL || pHandle->mId != 0x6D) {
            if (*(u8*)((u8*)pSnd + 0x970) == 0) {
                if (pSnd->mpHandle != NULL) {
                    ((UnkVt04)unkVtSlot(pSnd->mpHandle, 0x18))(pSnd->mpHandle, 0);
                }

                *(u32*)((u8*)pSnd + 0x940) = OSGetTick();
                *(u32*)((u8*)pSnd + 0x944) = 0;
                ((UnkVt44)unkVtSlot(pSnd, 0xB8))(pSnd, (u8*)pSnd + 0x924, 0x6D);
            }
        }
    }

    if (fn_802AB198(pObj, fn_802AB138(pObj) == 0, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        UnkGolShotState* pState = (UnkGolShotState*)((UnkGolShotMgr*)lbl_804BF920)->pState;
        s32 index = (s32)pState->mIndex + 1;
        ((UnkGolWindSoundRef*)lbl_804BF948)->mpSound->m70 = index;
        fn_802BABE8(lbl_804BF948, 7, 1);

        UnkGolSndMgr* pSnd = (UnkGolSndMgr*)spInstance__13RPSndAudioMgr;
        if (*(u8*)((u8*)pSnd + 0x970) != 0) {
            u8* pName = (u8*)GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(pSnd->mpArchive, 0x57);
            if (pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M') {
                goto skip;
            }
        }

        ((UnkVt44)unkVtSlot(pSnd, 0xB8))(pSnd, (u8*)pSnd + 0x928, 0x57);
    }

skip:
    if (fn_802AB198(pObj, fn_802BAACC(lbl_804BF948, 7) == 0, 0) != 0) {
        return;
    }

    fn_802AC2A0(((UnkGolShotMgr*)lbl_804BF920)->pState + 0x7C);
}
