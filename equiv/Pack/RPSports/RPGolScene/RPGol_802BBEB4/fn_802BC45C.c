// Behaviour-equivalent tier: golf shot state machine, written from the disassembly;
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

void fn_802AB30C(void);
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

}

// Manager at lbl_804BF920: the shot state pointer sits at 0x10
struct UnkGolShotMgr {
    char unk00[0x10];
    u8* pState; // at 0x10
};

// Shot state reached through the manager: the 0xCC word, and a table of 4-byte slots
struct UnkGolShot {
    char unk00[0xCC];
    u32 mCC; // at 0xCC
};

// Object at lbl_804BF890: the wind data pointer sits at 0x6B4
struct UnkGolWindRef {
    char unk00[0x6B4];
    struct UnkGolWindData* pData; // at 0x6B4
};

// Wind data: flag byte at 0x5C
struct UnkGolWindData {
    char unk00[0x5C];
    u8 m5C; // at 0x5C
};

// Object at lbl_804BF8D0: a pointer sits at 0x334
struct UnkGolRoot {
    char unk00[0x334];
    u8* p334; // at 0x334
};

// Object at lbl_804BF948: a counter pointer sits at 0xBC
struct UnkGolCounter {
    char unk00[0x70];
    s32 m70; // at 0x70
};

struct UnkGolWind948 {
    char unk00[0xBC];
    struct UnkGolCounter* pCounter; // at 0xBC
};

// Virtual interface of the object at 0x924: slot v4 sits at vtable offset 0x18
struct VtObj {
    virtual void v0();        // at 0x8
    virtual void v1();        // at 0xC
    virtual void v2(void* pArg); // at 0x10
    virtual void v3();        // at 0x14
    virtual void v4(s32 arg); // at 0x18
};

// Object held at 0x924 of the sound manager: the state word sits at 0x78
struct UnkSndState {
    char unk00[0x78];
    s32 m78; // at 0x78
};

// Sound manager at spInstance__13RPSndAudioMgr
struct UnkSndMgr {
    char unk000[0x100];
    void* pArchive;      // at 0x100
    char unk104[0x924 - 0x104];
    VtObj* pObj924;      // at 0x924
    void* m928;          // at 0x928 (its address is handed on)
    char unk92C[0x940 - 0x92C];
    u32 m940;            // at 0x940
    u32 m944;            // at 0x944
    char unk948[0x970 - 0x948];
    u8 m970;             // at 0x970
};

// Calls the virtual slot at byte offset `slot` of pThis's vtable, with two arguments
typedef void (*VtSlot2Fn)(void* pThis, void* pArg, s32 arg);

static void callSlot2(void* pThis, u32 slot, void* pArg, s32 arg) {
    void** vt = *(void***)pThis;
    VtSlot2Fn fn = (VtSlot2Fn)vt[slot / 4];
    fn(pThis, pArg, arg);
}

/**
 * @brief Runs the golf scene's shot state machine
 *
 * @param pObj Object
 */
extern "C" void fn_802BC45C(void* pObj) {
    UnkSndMgr* pSnd;

    fn_802AB30C();

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        fn_802AB144(pObj);
    }

    if (fn_802AB230(pObj, 1, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        UnkGolShotMgr* pMgr = (UnkGolShotMgr*)lbl_804BF920;
        UnkGolShot* pShot;
        u8* pEntry;

        fn_8029F0A0(((UnkGolRoot*)lbl_804BF8D0)->p334, 0, 0);
        fn_802BABE8(lbl_804BF948, 2, 0);

        if (((UnkGolWindRef*)lbl_804BF890)->pData->m5C != 0) {
            fn_802977C8();
        }

        pShot = (UnkGolShot*)pMgr->pState;
        pEntry = (u8*)pShot + pShot->mCC * 4;
        fn_8029D238(lbl_804BF8C4, *(u32*)(pEntry + 0xD8), *(u32*)(pEntry + 0x100));

        fn_802937C8(lbl_804BF868);
        fn_802A0674(((UnkGolRoot*)lbl_804BF8D0)->p334, 0, 0);
        fn_8028E2EC(lbl_804BF850, 0);

        pSnd = (UnkSndMgr*)spInstance__13RPSndAudioMgr;
        if (!(pSnd->pObj924 != NULL && ((UnkSndState*)pSnd->pObj924)->m78 == 0x6C)) {
            if (pSnd->m970 == 0) {
                if (pSnd->pObj924 != NULL) {
                    pSnd->pObj924->v4(0);
                }
                pSnd->m940 = OSGetTick();
                pSnd->m944 = 0;
                callSlot2(pSnd, 0xB8, &pSnd->pObj924, 0x6C);
            }
        }
    }

    // Common tail for both branches above
    if (fn_802AB198(pObj, fn_802AB138(pObj) == 0, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pObj) != 0 && fn_802AB2B8(pObj) != 0) {
        UnkGolWind948* pWind = (UnkGolWind948*)lbl_804BF948;
        UnkGolShotMgr* pMgr = (UnkGolShotMgr*)lbl_804BF920;
        u32 cc = ((UnkGolShot*)pMgr->pState)->mCC;

        pWind->pCounter->m70 = (s32)(cc + 1);
        fn_802BABE8(pWind, 7, 1);

        pSnd = (UnkSndMgr*)spInstance__13RPSndAudioMgr;
        if (pSnd->m970 == 0) {
            callSlot2(pSnd, 0xB8, &pSnd->m928, 0x57);
        } else {
            const char* pName = ((nw4r::snd::SoundArchive*)pSnd->pArchive)->GetSoundLabelString(0x57);
            bool isBgm = pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M';
            if (!isBgm) {
                callSlot2(pSnd, 0xB8, &pSnd->m928, 0x57);
            }
        }
    }

    if (fn_802AB198(pObj, fn_802BAACC(lbl_804BF948, 7) == 0, 0) != 0) {
        return;
    }

    fn_802AC2A0(((UnkGolShotMgr*)lbl_804BF920)->pState + 0x68);
}
