#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoard.h>

extern "C" void fn_801C48F4(void* pObj, void* pSub);
extern "C" void fn_80254AD0(void* buf, void* pArg);
extern "C" s32 fn_80256EDC(void* pObj, void* pArg, float f);
extern "C" s32 fn_802571A0(void* pObj, void* pBuf);
extern "C" void fn_80253470(void* pObj);
extern "C" void fn_80253DBC(void* pObj, s32 arg);
extern "C" void fn_8028A920(void* pObj, s32 arg);
extern "C" void fn_8028A878(void* pObj);
extern "C" void fn_8028A79C(void* pObj, s32 arg);
extern "C" void fn_8028A850(void* pObj);
extern "C" void fn_802803B0(void* pObj, s32 arg);
extern "C" void fn_80271170(void* pObj, s32 arg);
extern "C" u32 lbl_8038D6D8[];
extern "C" float lbl_804C3D14;
extern "C" float lbl_804BE5C4;
extern "C" float lbl_804BE59C;

/* The board's vtable pointer sits at +0x28; slot 0x8C takes the 0x100 member and one float. */
typedef void (*VirtualSetFFn)(void* pThis, void* pArg, float f);

static void VirtualSetF(void* pThis, void* pArg, float f) {
    VirtualSetFFn fn = *(VirtualSetFFn*)(*(u8**)((u8*)pThis + 0x28) + 0x8C);
    fn(pThis, pArg, f);
}

extern "C" void fn_8028090C(u8* pThis) {
    u8 buf[0x10];
    u8* p8;
    u8* p28 = *(u8**)(pThis + 0x128);
    s32 hit;
    u8* p;

    p8 = *(u8**)(p28 + 0x8);

    fn_80254AD0(buf, p8);
    p = *(u8**)(*(u8**)(pThis + 0x100));
    hit = 0;
    VirtualSetF(pThis, *(void**)(pThis + 0x100), *(float*)(pThis + 0xF0));
    *(float*)(pThis + 0xF8) = *(float*)(pThis + 0xF8) + *(float*)(pThis + 0xF0);
    if (*(u8*)(p8 + 0xAC) != 0) {
        *(float*)(p28 + 0x78) = lbl_804C3D14;
        if (*(u8*)(*(u8**)(pThis + 0x120) + 0x280) != 0 && fn_80256EDC(p, p28, lbl_804BE5C4) != 0) {
            fn_8028A920(*(void**)(pThis + 0x1C8), ++*(s32*)(pThis + 0x1D4));
            if (*(s32*)(pThis + 0x1D8) == 0) {
                fn_8028A878(*(void**)(pThis + 0x1C8));
            }
            s32 n = ++*(s32*)(pThis + 0x1D8);
            if (n > 1) {
                fn_8028A79C(*(void**)(pThis + 0x1C8), n);
            }
            fn_802803B0(pThis, *(s32*)(pThis + 0x1D8));
            if (*(s32*)(pThis + 0x1D8) > 0) {
                if (*(s32*)(pThis + 0x1D8) % 5 == 0) {
                    s32 idx = *(s32*)(pThis + 0x1D8) / 5 - 1;
                    if (idx < 0) {
                        idx = 0;
                    } else if (idx > 5) {
                        idx = 5;
                    }
                    fn_80271170(pThis, lbl_8038D6D8[idx]);
                }
            }
            *(float*)(pThis + 0x1E4) += (f32)(*(s32*)(pThis + 0x1D8));
            if (*(s32*)(pThis + 0x1D8) > *(s32*)(pThis + 0x1DC)) {
                *(s32*)(pThis + 0x1DC) = *(s32*)(pThis + 0x1D8);
            }
        } else {
            fn_802803B0(pThis, -1);
            hit = 1;
        }
        fn_801C48F4(pThis, pThis + 0x1A4);
    } else {
        if (fn_802571A0(p, buf) != 0) {
            fn_80253DBC(p28, 0);
            fn_80253470(p28);
            fn_802803B0(pThis, -1);
            hit = 1;
            fn_801C48F4(pThis, pThis + 0x1A4);
        } else if (*(float*)(pThis + 0xF8) > lbl_804BE59C) {
            hit = 1;
            fn_801C48F4(pThis, pThis + 0x1A4);
        }
    }
    if (hit != 0) {
        if (*(s32*)(pThis + 0x1D8) > 0) {
            fn_8028A850(*(void**)(pThis + 0x1C8));
        }
        *(s32*)(pThis + 0x1D8) = 0;
    }
}
