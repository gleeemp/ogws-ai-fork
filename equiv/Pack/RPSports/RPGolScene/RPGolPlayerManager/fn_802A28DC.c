// Behaviour-equivalent tier: the per-frame update of the current player entry.
#include <types.h>

#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>

extern "C" u8* fn_802A0CA8(void* pObj);
extern "C" void* lbl_804BF890;
extern "C" int fn_8029EA9C(void* pObj);
extern "C" void fn_8029ED2C(void* pObj, u32 a, u32 b);
extern "C" void fn_802912AC(void* pObj);
extern "C" void fn_8028EE0C(void);
extern "C" void fn_802A9BC8(void* pObj, int flag);
extern "C" void fn_802A8850(void* pObj);
extern "C" void fn_8028E098(void* pObj);
extern "C" void fn_80291294(void* pObj);
extern "C" void fn_8028EDF8(void);
extern "C" void fn_8028E0A4(void* pObj);
extern "C" int fn_8029EB80(void* pObj, int flag);
extern "C" void fn_8029E63C(void* pObj);
extern "C" int fn_8029EC30(void* pObj);
extern "C" void fn_8029EAC0(void* pObj);
extern "C" void fn_80297868(void* pMgr, u32 id);
extern "C" void fn_802A8FE4(void* pObj, u16 mode, f32 value, int a, int b);
extern "C" void fn_802A0318(void* pObj);
extern "C" void fn_8029EACC(void* pObj);
extern "C" void* lbl_804BF850;
extern "C" void* lbl_804BF868;
extern "C" void* lbl_804BF900;
extern "C" void* lbl_804BF8C4;
extern "C" const f32 lbl_804C42C0;

extern "C" void fn_802A28DC(u8* pObj) {
    u8* pEntry0 = *(u8**)(pObj + 0x334);
    u8* pCtx = fn_802A0CA8(pEntry0);
    u8* pSnd = *(u8**)((u8*)lbl_804BF890 + 0x6B4);

    if (*(u8*)(pObj + 0x33C) != 0) {
        u32 v = *(u32*)(pCtx + 0x14);
        u32 flagA = v & 1;
        u32 flagB = (v >> 1) & 1;

        if (*(u8*)(pObj + 0x33D) != 0) {
            if (fn_8029EA9C(pEntry0) != 0) {
                f32 spd = *(f32*)(pEntry0 + 0x74);
                if (spd == lbl_804C42C0) {
                    fn_8029ED2C(pEntry0, flagA, flagB);

                    if (*(u32*)(pCtx + 0x18) & 0x200) {
                        s32 gameMode = *(s32*)((u8*)lbl_804BF8C4 + 0x94);
                        s32 inMode = 0;
                        if (gameMode == 5 || gameMode == 8) {
                            inMode = 1;
                        }
                        if (!inMode) {
                            fn_802912AC(lbl_804BF868);
                        }
                    }

                    u32 mode = *(u16*)(pEntry0 + 0x6C) + 0xFFFA;
                    int inList = (u16)mode <= 5 && ((1 << mode) & 0x31) != 0;

                    if (inList) {
                        if (*(u32*)(pCtx + 0x18) & 0x100) {
                            s32 gameMode = *(s32*)((u8*)lbl_804BF8C4 + 0x94);
                            s32 inMode = 0;
                            if (gameMode == 5 || gameMode == 8) {
                                inMode = 1;
                            }
                            if (!inMode) {
                                fn_8028EE0C();
                            }
                        }
                    }

                    if ((*(u32*)(pCtx + 0x14) & 3) == 0) {
                        if (*(u32*)(pCtx + 0x18) & 8) {
                            fn_802A9BC8(lbl_804BF900, 0);
                        }
                        if (*(u32*)(pCtx + 0x18) & 4) {
                            fn_802A9BC8(lbl_804BF900, 1);
                        }
                    }
                }

                fn_802A8850(lbl_804BF900);
            }

            if (*(s32*)(pObj + 0x4F4) > 0) {
                *(s32*)(pObj + 0x4F4) -= 1;
            }

            if (*(s32*)(pObj + 0x4F4) == 0 &&
                (*(u32*)(pCtx + 0x14) & 0x800) && fn_8029EB80(pEntry0, 1)) {
                fn_8028E098(lbl_804BF850);
                fn_80291294(lbl_804BF868);
                fn_8028EDF8();
                *(s32*)(pObj + 0x340) += 1;
            } else {
                fn_8028E0A4(lbl_804BF850);
                fn_8029EB80(pEntry0, 0);
                *(s32*)(pObj + 0x340) = 0;
            }
        } else if (*(u8*)(pObj + 0x4F0) != 0 && fn_8029EA9C(pEntry0) != 0) {
            fn_8029ED2C(pEntry0, flagA, flagB);

            if ((*(u32*)(pCtx + 0x14) & 3) == 0) {
                if (*(u32*)(pCtx + 0x18) & 8) {
                    fn_802A9BC8(lbl_804BF900, 0);
                }
                if (*(u32*)(pCtx + 0x18) & 4) {
                    fn_802A9BC8(lbl_804BF900, 1);
                }
            }
        }
    }

    if (*(u8*)(pObj + 0x33C) != 0 && *(u8*)(pObj + 0x33D) == 0) {
        fn_8029EB80(pEntry0, 0);
        *(s32*)(pObj + 0x340) = 0;
    }

    if (*(s32*)(pObj + 0x340) > 0 && *(s32*)(pObj + 0x340) < 8) {
        fn_8029E63C(pEntry0);
    }

    if (fn_8029EC30(pEntry0) != 0 && *(u8*)(pObj + 0x33D) != 0) {
        if (*(s32*)(pObj + 0x340) > 0x14) {
            u8* pEntry = pEntry0;
            fn_8029EAC0(pEntry);
            fn_80297868(pSnd, *(u32*)(pEntry + 0x8C));

            *(u8*)(pObj + 0x33C) = 0;
            *(u8*)(pObj + 0x33D) = 0;

            pEntry = pEntry0;
            f32 value = *(f32*)(*(u8**)(pEntry + 0x8C) + 0xC);
            fn_802A8FE4(lbl_804BF900, *(u16*)(pEntry + 0x6C), value, 0, 0);
            fn_802A0318(pEntry0);
        } else {
            u8* pEntry = pEntry0;
            u16 mode = *(u16*)(pEntry + 0x6C);
            u32 mode2 = mode + 0xFFFA;
            int active = (u16)mode2 <= 5 && ((1 << mode2) & 0x31) != 0;

            int playing = active || mode == 9;

            if (playing && *(s32*)((u8*)lbl_804BF900 + 0x1C) == 3) {
                f32 value = *(f32*)(*(u8**)(pEntry + 0x8C) + 0xC);
                fn_802A8FE4(lbl_804BF900, *(u16*)(pEntry + 0x6C), value, 1, 0);
            }

            *(s32*)(pObj + 0x348) += 1;
        }
    }

    fn_8029EACC(pEntry0);
}
