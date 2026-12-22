#include <Pack/types_pack.h>

// Behaviour-equivalent tier: the scene's per-frame sound gate. Types and externs
// as the unit RPTns_80232118 declares them.

class TnsSoundObj {
public:
    virtual void s0();  // at 0x08
    virtual void s1();  // at 0x0C
    virtual void s2();  // at 0x10
    virtual void s3();  // at 0x14
    virtual void s4(s32 arg);  // at 0x18
};

struct TnsGameMgr {
    u8 pad00[0x8];
    u8* mpField08;  // at 0x08
    u8 pad0C[0x4];
    u32 field10;    // at 0x10
    u8* mpField14;  // at 0x14
    u8* mpField18;  // at 0x18
    u8 pad1C[0x4];
    u8* mpField20;  // at 0x20
    u8* mpField24;  // at 0x24
    u8 pad28[0x8];
    u8* mpField30;  // at 0x30
};

extern "C" s32 fn_802341BC(void* pObj, s32 code);
extern "C" s32 fn_80234204(void* pObj, s32 code, s32 arg);
extern "C" void fn_801F8750(void* pObj);
extern "C" void fn_80246F80(void* pObj);
extern "C" void fn_801EE838(void* pObj);

extern "C" void* spInstance__13RPSndAudioMgr;
extern "C" void* lbl_804BF730;
extern "C" void* lbl_804BF768;

extern "C" void fn_802338A4() {
    TnsGameMgr* pMgr = (TnsGameMgr*)lbl_804BF768;
    u8* pObj = pMgr->mpField18;

    if (fn_802341BC(pMgr->mpField24, 0xF2) != 0) {
        u8* pSub = *(u8**)(pObj + 0x8);
        *(u32*)(pSub + 0xC0) &= ~1u;

        TnsSoundObj* pSound =
            *(TnsSoundObj**)((u8*)spInstance__13RPSndAudioMgr + 0x924);
        if (pSound != NULL) {
            pSound->s4(5);
        }
    }

    if (fn_80234204(pMgr->mpField24, 0xF5, 0x3C) == 0) {
        if (fn_802341BC(pMgr->mpField24, 0xFC) != 0) {
            fn_801F8750(*(void**)((u8*)lbl_804BF730 + 0x70));
        }

        if (fn_80234204(pMgr->mpField24, 0xFF, 0xB4) == 0) {
            if (fn_802341BC(pMgr->mpField24, 0x10C) != 0) {
                fn_80246F80(*(void**)(pMgr->mpField30 + 0x1C));
                fn_801EE838(lbl_804BF730);
                pMgr->field10 = 1;
            }
        }
    }
}
