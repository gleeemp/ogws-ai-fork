#include <Pack/types_pack.h>

// Behaviour-equivalent tier: the scene's per-frame sound and effect update.
// Types and externs as the unit RPTns_80232118 declares them.

class TnsSoundObj {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4(s32 arg);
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
extern "C" void fn_802474E4(void* pObj);
extern "C" void fn_801E746C(void* pObj, u16 value);
extern "C" void fn_801E7440(void* pObj);

extern "C" void* spInstance__13RPSndAudioMgr;
extern "C" void* lbl_804BF730;
extern "C" void* lbl_804BF768;
extern "C" void* lbl_804BF708;

extern "C" void fn_80233738() {
    TnsGameMgr* pMgr = (TnsGameMgr*)lbl_804BF768;
    u8* pObj = pMgr->mpField18;
    u8* pEntry = *(u8**)(pMgr->mpField24 + 0x180);

    if (fn_802341BC(pMgr->mpField24, 0x122) != 0) {
        u8* pSub = *(u8**)(pObj + 0x8);
        *(u32*)(pSub + 0xC0) &= ~1u;
    }

    if (fn_80234204(pMgr->mpField24, 0x125, 0x3C) == 0) {
        if (fn_802341BC(pMgr->mpField24, 0x12F) != 0) {
            fn_801F8750(*(void**)((u8*)lbl_804BF730 + 0x70));

            TnsSoundObj* pSound =
                *(TnsSoundObj**)((u8*)spInstance__13RPSndAudioMgr + 0x924);
            if (pSound != NULL) {
                pSound->s4(5);
            }
        }

        if (fn_80234204(pMgr->mpField24, 0x132, 0xB4) == 0) {
            if (fn_802341BC(pMgr->mpField24, 0x139) != 0) {
                fn_802474E4(*(void**)(pMgr->mpField30 + 0x20));
            }

            f32 value = 1000.0f * *(f32*)(pEntry + 0x50);
            s32 rounded;
            if (value >= 0.0f) {
                rounded = (s32)(value + 0.5f);
            } else {
                rounded = (s32)(value - 0.5f);
            }
            fn_801E746C(lbl_804BF708, (u16)rounded);
            fn_801E7440(lbl_804BF708);
        }
    }
}
