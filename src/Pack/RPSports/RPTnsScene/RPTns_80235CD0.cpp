#include <Pack/RPSports/RPTnsScene.h>

extern "C" {
// Extern Functions
void fn_8021D2D0(void* pArg);
void fn_802209F4(void* pArg, int value);
void fn_80220BB0(void* pArg, int value, void* pArg3);
void fn_80227F3C(void* pArg);
void fn_80231E30(void* pArg1, void* pArg2);
void* fn_802340D4(void* pArg);
void fn_80234128(void* pArg, int value);
bool fn_802341BC(void* pArg, int value);
int fn_80234204(void* pArg, int value, int value2);
void fn_802287E4(void* pArg, int value, int value2);
void fn_8022A7C0(void* pArg);
void fn_8024B234(void* pArg, int value);
void fn_801F89DC(void* pArg);
void fn_80243980(void* pArg);
void fn_80242E88(void* pArg);
bool fn_80234160(void* pArg, int value);
int fn_801F8748(void* pArg);
void fn_80234130(void* pArg, int value, int value2);
void fn_80220A2C(void* pArg, int value);
void* fn_8022C5C0(void* pArg);
void fn_80240074(void* pArg);
void fn_80243970(void* pArg);
void fn_80243980(void* pArg);
void fn_80240FE0(void* pArg);
void fn_80241044(void* pArg, void* pArg2, int value);
void fn_80242E60(void* pArg);
void fn_80242E88(void* pArg);
void fn_802499F8(void* pArg);
void fn_80249A28(void* pArg);
void fn_802479EC(void* pArg);
int fn_802479CC(void* pArg);
int fn_80216D84(void* pArg);
void* getNthController__Q23EGG17CoreControllerMgrFi(void* pMgr, int index);

// Extern Data
extern u8* lbl_804BF768;
extern u8* lbl_804BF770;
extern u8* lbl_804BF730;
extern u8* sInstance__Q23EGG17CoreControllerMgr;
extern u8* lbl_804BDDD0;
extern u8 lbl_803C39D8[];
}

extern "C" void fn_8023758C(void) {
    u8* pObj = *(u8**)((u8*)lbl_804BF768 + 0x24);

    if (*(s32*)(*(u8**)(pObj + 0x178) + 4) == 3) {
        fn_80234128(pObj, 10);
    }
}

extern "C" void fn_80237888(void) {
    u8* pBase = lbl_804BF768;
    u8* pObj = *(u8**)(pBase + 0x24);
    u8* p18 = *(u8**)(pBase + 0x18);
    u8* p178 = *(u8**)(pObj + 0x178);
    u8* pIter;
    int i;

    fn_802209F4(p18, 1);
    fn_80227F3C(p178);
    fn_80231E30(*(void**)(pBase + 0x14), fn_802340D4(pObj));

    pIter = p18 + 0xC;
    for (i = 3; i >= 0; i--) {
        fn_80220BB0(p18, i, NULL);
        fn_8021D2D0(*(void**)(pIter + 4));
        pIter -= 4;
    }

    lbl_804BDDD0 = lbl_803C39D8;
    fn_80234128(*(u8**)(lbl_804BF768 + 0x24), 7);
}

extern "C" void fn_80237944(void) {
    u8* pBase = lbl_804BF768;

    if (fn_802341BC(*(void**)(pBase + 0x24), 0x242)) {
        fn_802287E4(*(void**)(*(u8**)(pBase + 0x14) + 0x18), 0, 0);
        *(s32*)(*(u8**)(*(u8**)(*(u8**)(pBase + 0x14) + 0x18) + 0x50) + 0x70) = 0;
    }

    if (fn_80234204(*(void**)(lbl_804BF768 + 0x24), 0x245, 0x1E) == 0) {
        switch (*(s32*)(lbl_804BF770 + 0x8)) {
        case 1:
            fn_80234128(*(void**)(lbl_804BF768 + 0x24), 0xF);
            break;
        case 2:
            fn_80234128(*(void**)(lbl_804BF768 + 0x24), 0x14);
            break;
        case 3:
            fn_80234128(*(void**)(lbl_804BF768 + 0x24), 0x19);
            break;
        }
    }
}

extern "C" void fn_80237764(void) {
    u8* pBase = lbl_804BF768;

    if (fn_802341BC(*(void**)(pBase + 0x24), 0x87)) {
        fn_8022A7C0(*(void**)(*(u8**)(pBase + 0x28) + 0x2C));
        fn_8024B234(*(void**)(*(u8**)(pBase + 0x28) + 0x48), 1);
    }

    if (fn_80234204(*(void**)(lbl_804BF768 + 0x24), 0x8A, 0x3C) == 0) {
        if (fn_802341BC(*(void**)(lbl_804BF768 + 0x24), 0x96)) {
            fn_801F89DC(*(void**)(lbl_804BF730 + 0x70));
            fn_80243980(*(void**)(*(u8**)(pBase + 0x30) + 0x14));
            fn_80242E88(*(void**)(*(u8**)(pBase + 0x30) + 0x10));
        }

        if (fn_80234160(*(void**)(lbl_804BF768 + 0x24), 0x98)) {
            int ret = fn_801F8748(*(void**)(lbl_804BF730 + 0x70));

            if (ret != 0) {
                return;
            }

            fn_80234130(*(void**)(lbl_804BF768 + 0x24), 0x98, ret);
        }

        if (fn_802341BC(*(void**)(lbl_804BF768 + 0x24), 0x9F)) {
            fn_80220A2C(*(void**)(pBase + 0x18), 1);
        }

        fn_80234128(*(void**)(lbl_804BF768 + 0x24), 8);
    }
}

extern "C" void fn_802375B0(void) {
    u8* pBase = lbl_804BF768;
    u8* pObj = (u8*)fn_8022C5C0(*(void**)(pBase + 0x1C));
    u8* p178 = *(u8**)(*(u8**)(pBase + 0x24) + 0x178);
    u8* p8 = *(u8**)(*(u8**)(pBase + 0x30) + 0x8);
    u8* pC = *(u8**)(*(u8**)(pBase + 0x30) + 0xC);
    u8* p10 = *(u8**)(*(u8**)(pBase + 0x30) + 0x10);
    u8* p28 = *(u8**)(*(u8**)(pBase + 0x30) + 0x28);

    if (fn_802341BC(*(void**)(lbl_804BF768 + 0x24), 0xC0)) {
        fn_80240074(p8);
        fn_80240074(pC);
        fn_80240074(p28);
        fn_8024B234(*(void**)(*(u8**)(lbl_804BF768 + 0x28) + 0x48), 1);
    }

    if (*(s32*)(p178 + 4) != 1) {
        fn_80243970(*(void**)(*(u8**)(lbl_804BF768 + 0x30) + 0x14));
        fn_80240FE0(p8);
        fn_80242E60(p10);
        fn_802499F8(p28);
        fn_802479EC(*(void**)(*(u8**)(lbl_804BF768 + 0x30) + 0x24));
        fn_80234128(*(void**)(lbl_804BF768 + 0x24), 9);
        return;
    }

    if (pObj != NULL && *(s32*)(pObj + 0x1C4) == 1) {
        fn_80243970(*(void**)(*(u8**)(lbl_804BF768 + 0x30) + 0x14));
        fn_80240FE0(p8);
        fn_80242E60(p10);
        fn_802499F8(p28);
        fn_802479EC(*(void**)(*(u8**)(lbl_804BF768 + 0x30) + 0x24));
    } else {
        fn_80243980(*(void**)(*(u8**)(lbl_804BF768 + 0x30) + 0x14));
        int index = fn_80216D84(p178);

        fn_80241044(p8, *(void**)(*(u8**)(lbl_804BF768 + 0x18) + index * 4 + 4), 0);
        fn_80242E88(p10);
        if (fn_802479CC(*(void**)(*(u8**)(lbl_804BF768 + 0x30) + 0x24))) {
            fn_80249A28(p28);
        }
    }

    {
        int count = *(int*)(lbl_804BF770 + 0x24);
        int i = count;

        while (--i >= 0) {
            u8* pCtrl = (u8*)getNthController__Q23EGG17CoreControllerMgrFi(
                sInstance__Q23EGG17CoreControllerMgr, i);

            if ((*(u32*)(pCtrl + 0x18) & 0xF000F) != 0) {
                *(s32*)(p28 + 0x18) = 0;
            }
        }
    }
}
