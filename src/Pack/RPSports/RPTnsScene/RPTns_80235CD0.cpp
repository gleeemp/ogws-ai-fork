#include <Pack/RPSports/RPTnsScene.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80235CD0.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80234488.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80227C3C.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>

#include <nw4r/math.h>

#include <egg/core/eggController.h>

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
void fn_80235CD0(void);
void fn_802479FC(void* pArg, int value);
void fn_80227F2C(void* pArg);
void fn_80216DB8(void* pArg);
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
void* fn_8021CAB4(void* pArg);
void* fn_8021CA94(void* pArg);
void* fn_8021CA74(void* pArg);
void fn_8021BA24(void* pArg);
void fn_8022A750(void* pArg, void* pVec);
void fn_8022A988(void* pArg);
void fn_801C7E80(void* pArg, int a, int b, int c);
void fn_80235FA0(void*);
void fn_801F5014(void* pArg, int value, int value2, int value3, f32 a, f32 b);
s32 fn_801F560C(void* pArg);
s32 fn_801F4FA8(void* pArg, int value);
void fn_8024DD78(void* pArg, int value, void* pArg3);
void fn_802318A4(void* pArg);
void fn_80206B24(void* pArg);
void fn_8021D44C(void* pArg);
s32 fn_8021CB1C(void* pArg);
void fn_80233020(void* pArg, int value);
void* fn_801C7C94(void* pArg);
void fn_802437EC(void* pArg);
void fn_801F5524(void* pArg, int a, int b);
void* fn_801F54B8(void* pArg);
void fn_801F5634(void* pArg, int a, int b, void* pColor);
void fn_80240138(void* pArg, int value);
void fn_802318E0(void* pArg);
void fn_80206B30(void* pArg);
void fn_8022A740(void* pArg, int value);
void fn_80242CC4(void* pArg);
void* fn_80242C90(void* pArg);
bool fn_80233F68(void* pArg);
void* fn_801C7C50(void* pArg);
u32 OSGetTick(void);
f32 fn_801EFA00(void* pArg, int index);
void fn_801EF944(void* pArg, int index, f32 value);
void* fn_801F9390(void* pArg, int index);
void fn_801F813C(void* pArg, u16 value);
void fn_801F7F34(void* pArg);
void fn_801EE840(void* pArg);
void fn_802330D0(void* pArg, int value);
void setDimming__10RPSysSceneFb(void* pArg, bool value);

// Extern Data
extern u8* lbl_804BF768;
extern u8* lbl_804BF770;
extern u8* sInstance__Q23EGG17CoreControllerMgr;
extern u8* lbl_804BDDD0;
extern u8 lbl_803C39D8[];
extern const s32 lbl_804C2B00;
extern const s32 lbl_804C2B04;
extern const s32 lbl_804C2B08;
extern const s32 lbl_804C2B0C;
extern const Unk80235CD0SeTable lbl_8038B878;
extern u8 lbl_804C2B48, lbl_804C2B49, lbl_804C2B4A, lbl_804C2B4B;
extern u8 lbl_804C2B3C, lbl_804C2B3D, lbl_804C2B3E, lbl_804C2B3F;
extern u8 lbl_804C2B44, lbl_804C2B45, lbl_804C2B46, lbl_804C2B47;
extern u8 lbl_804C2B38, lbl_804C2B39, lbl_804C2B3A, lbl_804C2B3B;
extern void* lbl_804BF740;
}

// Extern Functions
extern "C" void fn_80248CD0(void* pArg);
extern "C" void fn_80248BE4(void* pArg);
extern "C" void fn_80248BD4(void* pArg, f32 value);
extern "C" void fn_80248C0C(void* pArg, f32 value);

void Unk803C4838::unk0C() {
    u8* pBase = lbl_804BF768;
    Unk80244BF768* pCtx = (Unk80244BF768*)pBase;

    if (fn_802341BC(pCtx->mpMgr, 0x242)) {
        fn_802287E4(pCtx->mpUnk14->mpUnk18, 0, 0);
        pCtx->mpUnk14->mpUnk18->mpActor->mUnk70 = 0;
    }

    if (fn_80234204(((Unk80244BF768*)lbl_804BF768)->mpMgr, 0x245, 0x1E) == 0) {
        switch (((Unk802356E4At770*)lbl_804BF770)->mUnk8) {
        case 1:
            fn_80234128(((Unk80244BF768*)lbl_804BF768)->mpMgr, 0xF);
            break;
        case 2:
            fn_80234128(((Unk80244BF768*)lbl_804BF768)->mpMgr, 0x14);
            break;
        case 3:
            fn_80234128(((Unk80244BF768*)lbl_804BF768)->mpMgr, 0x19);
            break;
        }
    }
}

void Unk803C4828::unk0C() {
    Unk80227C3C* pScene;
    Unk80244D94Player** pPlayers;
    Unk802356E4Mgr* pMgr;
    Unk80244BF768* pCtx;
    pCtx = (Unk80244BF768*)lbl_804BF768;
    pMgr = pCtx->mpMgr;
    pPlayers = pCtx->mppPlayer;
    pScene = pMgr->mpScene;

    fn_802209F4(pPlayers, 1);
    fn_80227F3C(pScene);
    fn_80231E30(pCtx->mpUnk14, fn_802340D4(pMgr));

    for (int i = 3; i >= 0; i--) {
        fn_80220BB0(pPlayers, i, NULL);
        fn_8021D2D0(pPlayers[i + 1]);
    }

    lbl_804BDDD0 = lbl_803C39D8;
    fn_80234128(((Unk80244BF768*)lbl_804BF768)->mpMgr, 7);
}

void Unk803C4818::unk0C() {
    u8* pBase = lbl_804BF768;
    Unk80244BF768* pCtx = (Unk80244BF768*)pBase;

    if (fn_802341BC(pCtx->mpMgr, 0x87)) {
        fn_8022A7C0(pCtx->mpUnk28->mpUnk2C);
        fn_8024B234(pCtx->mpUnk28->mpUnk48, 1);
    }

    if (fn_80234204(((Unk80244BF768*)lbl_804BF768)->mpMgr, 0x8A, 0x3C) == 0) {
        if (fn_802341BC(((Unk80244BF768*)lbl_804BF768)->mpMgr, 0x96)) {
            fn_801F89DC(lbl_804BF730->mpUnk70);
            fn_80243980(((Unk80244BF768*)pBase)->mpUnk30->mpUnk14);
            fn_80242E88(((Unk80244BF768*)pBase)->mpUnk30->mpUnk10);
        }

        if (fn_80234160(((Unk80244BF768*)lbl_804BF768)->mpMgr, 0x98)) {
            int ret = fn_801F8748(lbl_804BF730->mpUnk70);

            if (ret != 0) {
                return;
            }

            fn_80234130(((Unk80244BF768*)lbl_804BF768)->mpMgr, 0x98, ret);
        }

        if (fn_802341BC(((Unk80244BF768*)lbl_804BF768)->mpMgr, 0x9F)) {
            fn_80220A2C(((Unk80244BF768*)pBase)->mppPlayer, 1);
        }

        fn_80234128(((Unk80244BF768*)lbl_804BF768)->mpMgr, 8);
    }
}

// fabricated: inline getter hypotheses for the widget pointers
static inline u8* Get1784808(Unk80235CD0Mgr* p) { return (u8*)p->mpState; }
static inline u8* Get84808(Unk80235CD0WidgetHolder* p) { return (u8*)p->mpUnk08; }
static inline u8* GetC4808(Unk80235CD0WidgetHolder* p) { return (u8*)p->mpUnk0C; }
static inline u8* Get104808(Unk80235CD0WidgetHolder* p) { return (u8*)p->mpUnk10; }
static inline u8* Get284808(Unk80235CD0WidgetHolder* p) { return (u8*)p->mpUnk28; }

void Unk803C4808::unk0C() {
    u8* pBase;
    u8* pObj;
    u8* p28;
    u8* p8;
    u8* pC;
    u8* p178;
    u8* p10;
    pBase = lbl_804BF768;
    pObj = (u8*)fn_8022C5C0(*(void**)(pBase + 0x1C));
    p178 = Get1784808(((Unk80235CD0Ctx*)pBase)->mpMgr);
    p8 = Get84808(((Unk80235CD0Ctx*)pBase)->mpWidget);
    pC = GetC4808(((Unk80235CD0Ctx*)pBase)->mpWidget);
    p10 = Get104808(((Unk80235CD0Ctx*)pBase)->mpWidget);
    p28 = Get284808(((Unk80235CD0Ctx*)pBase)->mpWidget);

    if (fn_802341BC(*(void**)(lbl_804BF768 + 0x24), 0xC0)) {
        fn_80240074(p8);
        fn_80240074(pC);
        fn_80240074(p28);
        fn_8024B234(*(void**)(*(u8**)(pBase + 0x28) + 0x48), 1);
    }

    if (*(s32*)(p178 + 4) != 1) {
        fn_80243970(*(void**)(*(u8**)(pBase + 0x30) + 0x14));
        fn_80240FE0(p8);
        fn_80242E60(p10);
        fn_802499F8(p28);
        fn_802479EC(*(void**)(*(u8**)(pBase + 0x30) + 0x24));
        fn_80234128(*(void**)(lbl_804BF768 + 0x24), 9);
        return;
    }

    if (pObj != NULL && *(s32*)(pObj + 0x1C4) == 1) {
        fn_80243970(*(void**)(*(u8**)(pBase + 0x30) + 0x14));
        fn_80240FE0(p8);
        fn_80242E60(p10);
        fn_802499F8(p28);
        fn_802479EC(*(void**)(*(u8**)(pBase + 0x30) + 0x24));
    } else {
        fn_80243980(*(void**)(*(u8**)(pBase + 0x30) + 0x14));
        int index = fn_80216D84(p178);

        fn_80241044(p8, *(void**)(*(u8**)(pBase + 0x18) + index * 4 + 4), 0);
        fn_80242E88(p10);
        if (fn_802479CC(*(void**)(*(u8**)(pBase + 0x30) + 0x24))) {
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

void Unk803C47F8::unk0C() {
    Unk80244BF768* pCtx = (Unk80244BF768*)lbl_804BF768;
    Unk802356E4Mgr* pMgr = pCtx->mpMgr;

    if (pMgr->mpScene->state == 3) {
        fn_80234128(pMgr, 10);
    }
}

// fabricated: inline getter hypotheses for the state and 0x2C pointers
static inline u8* GetState47E8(u8* p) { return (u8*)((Unk80235CD0Ctx*)p)->mpMgr->mpState; }
static inline u8* Get2C47E8(u8* p) { return (u8*)((Unk80235CD0Ctx*)p)->mpUnk2C; }

void Unk803C47E8::unk0C() {
    u8* pBase = lbl_804BF768;
    u8* p0x2C;
    u8* pState;
    pState = GetState47E8(pBase);
    p0x2C = Get2C47E8(pBase);
    RPTnsSndObject* pEntry;

    if (fn_802341BC(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x126)) {
        fn_8024B234(((Unk80235CD0Ctx*)pBase)->mpWidget28->mpUnk48, 0);
        ((Unk80235CD0Ctx*)pBase)->mpView->mpUnk18->mpPane->mUnk74 &= ~4;
        ((Unk80235CD0Ctx*)pBase)->mpView->mpUnk1C->mpPane->mUnk74 &= ~4;
        fn_8022A988(((Unk80235CD0Ctx*)pBase)->mpWidget28->mpUnk2C);
        fn_801C7E80(((Unk80235CD0Ctx*)pBase)->mpUnk2C, 4, 0, 0);
    }

    {
        u8* pArc = (u8*)((Unk80235CD0Ctx*)pBase)->mppSndObject[((Unk80235CD0State*)pState)->mUnk98 + 1];
        u8* pOther = (u8*)fn_8021CAB4((u8*)((Unk80235CD0Ctx*)pBase)->mppSndObject[((Unk80235CD0State*)pState)->mUnk98 + 1]);
        nw4r::math::VEC3 pos;

        nw4r::math::VEC3Add(&pos, (nw4r::math::VEC3*)(pArc + 0x44),
                            (nw4r::math::VEC3*)(pOther + 0x44));
        nw4r::math::VEC3Scale(&pos, &pos, 0.5f);

        fn_8022A750(((Unk80235CD0Ctx*)pBase)->mpWidget28->mpUnk2C, &pos);
    }

    if (fn_80234204(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x134, 0x14) != 0) {
        return;
    }

    if (fn_802341BC(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x143)) {
        fn_80235FA0(fn_801C7C94(p0x2C));
        fn_80243980(((Unk80235CD0Ctx*)pBase)->mpWidget->mpUnk14);
        fn_80242E88(((Unk80235CD0Ctx*)pBase)->mpWidget->mpUnk10);
        fn_802437EC(((Unk80235CD0Ctx*)pBase)->mpWidget->mpUnk14);
    }

    if (fn_80234160(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x146)) {
        Unk80235CD0Pair* p14 = ((Unk80235CD0Ctx*)pBase)->mpWidget->mpUnk14;
        int ret = !(p14->mUnk48 & 0x20);

        if (ret != 0) {
            return;
        }

        fn_80234130(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x146, ret);
    }

    if ((((Unk80235CD0State*)pState)->mUnk88 == 1) | (((Unk80235CD0State*)pState)->mUnk88 == 2) |
        (((Unk80235CD0State*)pState)->mUnk88 == 3)) {
        if (fn_802341BC(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x154)) {
            fn_801F5524(((Unk80235CD0System*)lbl_804BF730)->mpUnk6C, 7, 0);
        }

        if (fn_80234160(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x157)) {
            int ret = fn_801F54B8(((Unk80235CD0System*)lbl_804BF730)->mpUnk6C) == 0;

            if (ret != 0) {
                return;
            }

            fn_80234130(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x157, ret);
        }
    } else {
        if (fn_802341BC(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x162)) {
            void* pSys = ((Unk80235CD0System*)lbl_804BF730)->mpUnk6C;
            u8 color[4];

            color[0] = lbl_804C2B48;
            color[1] = lbl_804C2B49;
            color[2] = lbl_804C2B4A;
            color[3] = lbl_804C2B4B;
            fn_801F5634(pSys, 7, 0, color);
        }

        if (fn_80234204(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x165, 1) != 0) {
            return;
        }
    }

    if (fn_802341BC(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x18E)) {
        fn_80240074(((Unk80235CD0Ctx*)pBase)->mpWidget->mpUnk08);
        fn_80240074(((Unk80235CD0Ctx*)pBase)->mpWidget->mpUnk0C);

        {
            int i = 3;

            do {
                fn_8021BA24(((Unk80235CD0Ctx*)pBase)->mppSndObject[i + 1]);
                i--;
            } while (i >= 0);
        }

        fn_80240138(p0x2C, 2);
        fn_802287E4(((Unk80235CD0Ctx*)pBase)->mpView->mpUnk18, 3, 1);
        {
            u8* p18 = (u8*)((Unk80235CD0Ctx*)pBase)->mpView->mpUnk18;
            p18 = (u8*)((Unk80235CD0PaneOwner*)p18)->mpUnk5C;

            ((Unk80235CD0PaneOwner*)p18)->mUnk60 = (s32)fn_8022C5C0(((Unk80235CD0Ctx*)lbl_804BF768)->mpUnk1C);
        }
        fn_802318E0(((Unk80235CD0Ctx*)pBase)->mpView);
        fn_80231E30(((Unk80235CD0Ctx*)pBase)->mpView, 0);
        fn_8022A7C0(((Unk80235CD0Ctx*)pBase)->mpWidget28->mpUnk2C);
        fn_80206B30(((Unk80235CD0System*)lbl_804BF730)->mpUnk88);

        if (((Unk80235CD0State*)pState)->mUnk88 == 3) {
            RPSndAudioMgr::instance()->startStreamUnsigned(0x43);
        }
    }

    fn_8022A740(((Unk80235CD0Ctx*)pBase)->mpUnk3C, 0x32);

    if ((((Unk80235CD0State*)pState)->mUnk88 == 1) | (((Unk80235CD0State*)pState)->mUnk88 == 2) |
        (((Unk80235CD0State*)pState)->mUnk88 == 3)) {
        if (fn_80234204(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x199, 0x2D) != 0) {
            return;
        }

        if (fn_802341BC(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x19E)) {
            fn_80242CC4(((Unk80235CD0Ctx*)lbl_804BF768)->mpWidget->mpUnk10);
        }

        if (fn_80234160(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x1A1)) {
            int ret = fn_80242C90(((Unk80235CD0Ctx*)pBase)->mpWidget->mpUnk10) == 0;

            if (ret != 0) {
                return;
            }

            fn_80234130(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x1A1, ret);
        }
    }

    {
        pEntry = ((Unk80235CD0Ctx*)pBase)->mppSndObject[((Unk80235CD0State*)pState)->mUnk98 + 1];

        if (pEntry->mUnk30 == 1) {
            EGG::CoreController* pCtrl = EGG::CoreControllerMgr::instance()->getNthController(pEntry->mpUnk38->mUnk8);

            if ((pCtrl->getCoreStatus()->getTrigger() & (EGG::cCORE_BUTTON_A | EGG::cCORE_BUTTON_B)) != 0) {
                RPSndAudioMgr::instance()->startSystemSeWithRemote(
                    "SE_TR_Common_Sports_DemoSkipButton", 1 << pEntry->mpUnk38->mUnk8);
                RPSndAudioMgr::instance()->startSystemSeWithRemote("SE_TR_Common_Sports_DemoSkipButton_TVSP", 0xF);

                fn_80234128(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0xB);
            }
        } else if (fn_80233F68(((Unk80235CD0Ctx*)pBase)->mpMgr)) {
            fn_80242CC4(((Unk80235CD0Ctx*)lbl_804BF768)->mpWidget->mpUnk10);
            fn_80234128(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0xB);
        }
    }

    if (fn_80234160(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x1C4)) {
        int ret = fn_801C7C50(((Unk80235CD0Ctx*)lbl_804BF768)->mpUnk2C) == 0;

        if (ret != 0) {
            return;
        }

        fn_80234130(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x1C4, ret);
    }

    fn_80234128(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0xB);
}

void Unk803C47D8::unk0C() {
    void* pSys = ((Unk80235CD0System*)lbl_804BF730)->mpUnk6C;
    Unk80235CD0State* pState;
    Unk80235CD0Mgr* pMgr;
    Unk80235CD0Ctx* pCtx;

    pCtx = (Unk80235CD0Ctx*)lbl_804BF768;
    pMgr = pCtx->mpMgr;
    pState = pMgr->mpState;

    if (fn_802341BC(pMgr, 0x1E9)) {
        RPSndAudioMgr::instance()->stopStream(0x1E);

        if ((pState->mUnk88 == 1) | (pState->mUnk88 == 2) |
            (pState->mUnk88 == 3)) {
            fn_80235CD0();
        }
    }

    if (pState->mUnk88 != 3) {
        if (fn_802341BC(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x1F2)) {
            u8 color[4];

            color[0] = lbl_804C2B44;
            color[1] = lbl_804C2B45;
            color[2] = lbl_804C2B46;
            color[3] = lbl_804C2B47;
            fn_801F5634(pSys, 7, 1, color);
        }

        if (fn_80234204(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x1F3, 1) == 0) {
            fn_802287E4(pCtx->mpView->mpUnk18, 0, 0);
            fn_802287E4(pCtx->mpView->mpUnk1C, 0, 0);

            pCtx->mpView->mpUnk18->mpPane->mUnk74 |= 4;
            pCtx->mpView->mpUnk1C->mpPane->mUnk74 |= 4;
            pCtx->mpView->mpUnk18->mpPane->mUnk70 = 0;
            pCtx->mpView->mpUnk1C->mpPane->mUnk70 = 0;

            fn_80231E30(pCtx->mpView, fn_802340D4(pMgr));
            fn_802318A4(pCtx->mpView);
            fn_801C7C94(pCtx->mpUnk2C);
            fn_80206B24(((Unk80235CD0System*)lbl_804BF730)->mpUnk88);

            pCtx->mpView->mpUnk18->mpPane->mUnk74 |= 2;
            pCtx->mpView->mpUnk1C->mpPane->mUnk74 |= 2;

            {
                bool isBothThree = pState->mUnk68[0] == 3 && pState->mUnk68[1] == 3;

                if (isBothThree) {
                    fn_802479FC(pCtx->mpWidget->mpUnk24, 0);
                } else if (pState->mUnk70 == 3) {
                    fn_802479FC(pCtx->mpWidget->mpUnk24, 1);
                } else if (pState->mUnk70 == 4) {
                    fn_802479FC(pCtx->mpWidget->mpUnk24, 2);
                } else if (pState->mUnk70 == 2) {
                    fn_802479FC(pCtx->mpWidget->mpUnk24, 3);
                }
            }

            if (pState->mUnk88 == 1) {
                fn_80227F2C(pState);
                fn_802209F4(pCtx->mppSndObject, 1);
                fn_80234128(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 7);
            } else {
                fn_80216DB8(pState);
                fn_8022A7C0(pCtx->mpWidget28->mpUnk2C);
                fn_80234128(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 8);
            }
        }
    } else {
        fn_80234128(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0xC);
    }
}

// TODO(fork): 92.68% registers, layout/types: the frame matches retail; the callee-saved colours of
// pBase, p18 and pState differ (retail r27, r29, r31), and the 0x2FE block needs retail's merged
// literal-byte ranks instead of the compare chains ours builds. Retail's second fn_801F5014 there
// passes the inverse flag as its fourth argument; spelling that out costs the match (91.70%).
// A later pass measured the rest of that block: retail's two-arm flag assignment scores 89.77%, the
// section's global written out at every site instead of the pBase alias 83.61%, a ternary in the
// 0x2D4 loop's value 92.48%, the pState/p6C declarations swapped 92.56% - the colouring is what
// holds this function, so the next try should rework the flags and the colour map together.
// The second fn_801F5014's fourth argument is flagB in retail; fixing that plus the branchy flag
// pair lowers the score, so the body below keeps the old shape.
void Unk803C47C8::unk0C() {
    u8* pBase = lbl_804BF768;
    u8* pObj = *(u8**)(pBase + 0x24);
    u8* p6C = *(u8**)((u8*)lbl_804BF730 + 0x6C);
    u8* pState = *(u8**)(pObj + 0x178);
    u8* p18 = *(u8**)(pBase + 0x18);

    if (fn_802341BC(*(void**)(lbl_804BF768 + 0x24), 0x259)) {
        u8 color[4] = {lbl_804C2B3C, lbl_804C2B3D, lbl_804C2B3E, lbl_804C2B3F};

        fn_801F5634(p6C, 7, 1, color);
    }

    if (fn_80234204(*(void**)(lbl_804BF768 + 0x24), 0x25A, 1) != 0) {
        return;
    }

    if (fn_802341BC(*(void**)(lbl_804BF768 + 0x24), 0x262)) {
        fn_80231E30(*(void**)(pBase + 0x14), fn_802340D4(pObj));
    }

    int stateFlag = 0;
    int index94 = *(s32*)(pState + 0x94);
    int flag = 1;

    {
        u8* pEntryPtr = *(u8**)(pBase + 0x18) + 0xC;
        int count = 3;

        for (;;) {
            if (*(s32*)(*(u8**)(pEntryPtr + 4) + 0x30) != 0) {
                flag = 0;
                break;
            }
            count--;
            pEntryPtr -= 4;
            if (count < 0) {
                break;
            }
        }
    }

    if (flag != 0 && index94 == 1) {
        stateFlag = 1;
        index94 = 0;
    }

    if (*(s32*)(*(u8**)(pBase + 0x14) + 0x20) == 0) {
        s32 hitA = *(s32*)(*(u8**)(p18 + *(s32*)(pState + 0x2C) * 4 + 4) + 0x30);
        s32 hitB = *(s32*)(*(u8**)(p18 + *(s32*)(pState + 0x34) * 4 + 4) + 0x30);

        if (hitA == 1 || hitB == 1) {
            index94 ^= 1;
            stateFlag = 1;
        }
    }

    if (fn_802341BC(*(void**)(lbl_804BF768 + 0x24), 0x2D4)) {
        int i = 1;
        int offset = 4;

        do {
            int value;

            fn_8024DD78(
                *(void**)(*(u8**)(*(u8**)(pBase + 0x14) + offset + 0x18) + 0x6C),
                i != index94,
                *(u8**)(*(u8**)(pBase + 0x14) + offset + 0x18));
            if (i == 0) {
                value = stateFlag != 0;
            } else {
                value = 1;
            }
            i--;
            *(s32*)(*(u8**)(*(u8**)(*(u8**)(pBase + 0x14) + offset + 0x18) + 0x6C) +
                    0x64) = value;
            offset -= 4;
        } while (i >= 0);

        fn_802287E4(*(void**)(*(u8**)(pBase + 0x14) + 0x18), 7, 0);
        fn_802287E4(*(void**)(*(u8**)(pBase + 0x14) + 0x1C), 7, 0);
        fn_802318A4(*(void**)(pBase + 0x14));
        fn_801C7C94(*(void**)(pBase + 0x2C));
        fn_80206B24(*(void**)((u8*)lbl_804BF730 + 0x88));
        *(s32*)(*(u8**)(*(u8**)(*(u8**)(pBase + 0x14) + 0x18) + 0x50) + 0x74) &= ~2;
        *(s32*)(*(u8**)(*(u8**)(*(u8**)(pBase + 0x14) + 0x1C) + 0x50) + 0x74) &= ~2;

        {
            int j = 3;
            u8* pDesc = p18 + 0xC;

            do {
                u8* pEntry = *(u8**)(pDesc + 4);

                fn_8021D44C(pEntry);

                s32 state94 = *(s32*)(pState + 0x94);

                if (state94 != fn_8021CB1C(pEntry)) {
                    *(f32*)(*(u8**)(pEntry + 0xC) + 0x48) = 0.0f;
                    *(s32*)(pEntry + 0xC0) |= 0x10;
                } else {
                    *(s32*)(pEntry + 0xC0) |= 4;
                }
                j--;
                pDesc -= 4;
            } while (j >= 0);
        }

        fn_80233020(*(void**)(pBase + 0x28), 4);
        fn_8022A988(*(void**)(*(u8**)(pBase + 0x28) + 0x2C));
    }

    {
        u8* pEntry = *(u8**)(*(u8**)(pBase + 0x18) + *(s32*)(pState + 0x94) * 4 + 4);
        u8* pOther = (u8*)fn_8021CAB4(pEntry);
        nw4r::math::VEC3 pos;

        nw4r::math::VEC3Add(&pos, (nw4r::math::VEC3*)(pEntry + 0x44),
                            (nw4r::math::VEC3*)(pOther + 0x44));
        nw4r::math::VEC3Scale(&pos, &pos, 0.5f);

        fn_8022A750(*(void**)(*(u8**)(pBase + 0x28) + 0x2C), &pos);
    }

    if (fn_80234160(*(void**)(lbl_804BF768 + 0x24), 0x2E1)) {
        int ret = fn_801F560C(p6C) == 0;

        if (ret != 0) {
            return;
        }

        fn_80234130(*(void**)(lbl_804BF768 + 0x24), 0x2E1, ret);
    }

    if (fn_80234204(*(void**)(lbl_804BF768 + 0x24), 0x2E4, 0x2D) != 0) {
        return;
    }

    if (fn_802341BC(*(void**)(lbl_804BF768 + 0x24), 0x2FE)) {
        int flagB = index94 != 0;
        int flagA = flagB == 0;

        if (*(s32*)(*(u8**)(pBase + 0x14) + 0x20) != 0) {
            fn_801F5014(p6C, 4, flagB, flagA, 0.0f, 0.0f);
            fn_801F5014(p6C, 5, flagA, flagA, 0.0f, 0.0f);
        } else {
            fn_801F5014(p6C, 4, flagB, 1, 0.0f, 0.0f);
        }
    }

    if (fn_80234204(*(void**)(lbl_804BF768 + 0x24), 0x302, 0xDC) != 0) {
        return;
    }

    RPSndAudioMgr::instance()->startStreamUnsigned(0x41);

    if (fn_80234160(*(void**)(lbl_804BF768 + 0x24), 0x309)) {
        int ret1 = fn_801F4FA8(p6C, 1) == 0;
        int ret = (fn_801F4FA8(p6C, 0) == 0) | ret1;

        if (ret != 0) {
            return;
        }

        fn_80234130(*(void**)(lbl_804BF768 + 0x24), 0x309, ret);
    }

    if (fn_80234204(*(void**)(lbl_804BF768 + 0x24), 0x314, 0x14) != 0) {
        return;
    }

    fn_80234128(*(void**)(lbl_804BF768 + 0x24), 0xD);
}

// fabricated: inline getter for the sound object at a byte offset
static inline RPTnsSndObject* GetSndAtOffsetB8(Unk80235CD0Ctx* pCtx, u32 offset) {
    return *(RPTnsSndObject**)((u8*)pCtx->mppSndObject + offset + 4);
}

// TODO(fork): 99.17% registers: the instruction stream matches retail's (the count * 4 lookup and
// the snd id in place), but retail colours one more temporary than we do - its pSystem sits in r27
// as a temp, pushing used to r26 and ctx to r25. Scope, declaration order, const pointers and a
// file-local helper for the block all move it the wrong way.
void Unk803C47B8::unk0C() {
    Unk80235CD0Ctx* pCtx = (Unk80235CD0Ctx*)lbl_804BF768;
    void* pSys = ((Unk80235CD0System*)lbl_804BF730)->mpUnk6C;

    if (fn_802341BC(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x329)) {
        u8 color[4];

        color[0] = lbl_804C2B38;
        color[1] = lbl_804C2B39;
        color[2] = lbl_804C2B3A;
        color[3] = lbl_804C2B3B;
        fn_801F5634(pSys, 7, 1, color);
    }

    if (fn_80234204(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x32B, 1) == 0) {
        if (fn_802341BC(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x34A)) {
            fn_802287E4(pCtx->mpView->mpUnk18, 5, 1);
            fn_80220A2C(pCtx->mppSndObject, 8);
            fn_80233020(pCtx->mpWidget28, 1);
            fn_80231E30(pCtx->mpView, NULL);
            pCtx->mpWidget->mpUnk14->mUnk04 = 0;
            pCtx->mpWidget->mpUnk10->mUnk04 = 0;
            fn_80206B24(((Unk80235CD0System*)lbl_804BF730)->mpUnk88);
            fn_802318E0(pCtx->mpView);
            fn_801C7C94(pCtx->mpUnk2C);
            setDimming__10RPSysSceneFb(lbl_804BF730, true);
            fn_802330D0(pCtx->mpWidget28, 4);
        }

        if (fn_80234160(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x34D)) {
            int ret = fn_801F560C(pSys) == 0;

            if (ret != 0) {
                return;
            }

            fn_80234130(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x34D, ret);
        }

        {
            int used[4] = {0, 0, 0, 0};
            Unk80235CD0System* pSystem = (Unk80235CD0System*)lbl_804BF730;
            RPTnsSndObject* pThird;
            RPTnsSndObject* pOther;
            RPTnsSndObject* pSnd;
            s32 unk94;
            u32 value;
            int count;

            if (fn_802341BC(((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr, 0x398)) {
                Unk80235CD0State* pState = pCtx->mpMgr->mpState;
                value = pState->mUnk38 + pState->mUnk4C;
                count = 3;

                do {
                    pSnd = GetSndAtOffsetB8(pCtx, count * 4);
                    pOther = (RPTnsSndObject*)fn_8021CA94(pSnd);

                    if (pOther->mUnk30 == 0) {
                        pThird = (RPTnsSndObject*)fn_8021CA74(pSnd);

                        if (pThird->mUnk30 == 0 && pSnd->mUnk30 == 1) {
                            RPTnsSndSub* pSub = pSnd->mpUnk38;
                            int index = pSub->mUnk8;

                            if (used[index] == 0) {
                                f32 value2 = pSub->mUnk18;

                                if (((RPTnsSndObject*)fn_8021CAB4(pSnd))->mUnk30 == 1 &&
                                    index != ((RPTnsSndObject*)fn_8021CAB4(pSnd))->mpUnk38->mUnk8 &&
                                    fn_801EFA00(pSystem->mpUnk68, index) > value2) {
                                    value2 = fn_801EFA00(pSystem->mpUnk68, index);
                                }

                                fn_801EF944(pSystem->mpUnk68, index, value2);
                                used[index] = 1;

                                void* p9390 = fn_801F9390(lbl_804BF740, index);
                                fn_801F813C(p9390, value);

                                unk94 = pCtx->mpMgr->mpState->mUnk94;

                                if (fn_8021CB1C(pSnd) == unk94) {
                                    u32 unkA = pOther->mpUnk38->mUnk28;
                                    u32 unkB = pThird->mpUnk38->mUnk28;

                                    if (unkA == 0 || unkB == 0) {
                                        fn_801F7F34(p9390);
                                    }
                                }
                            }
                        }
                    }

                    count--;
                } while (count >= 0);

                fn_801EE840(pSystem);
                pCtx->mUnk10 = 1;
            }
        }
    }
}

// fabricated: tests whether the state's pair of indices matches (a, b)
static inline bool IsStatePair(s32 first, s32 second, s32 a, s32 b) {
    return first == a && second == b;
}

// TODO(fork): 97.18% registers: the snd-object lookups now read retail's element
// (the pointer's first word is skipped); what is left is the table copy's address
// fold (retail lwzu, ours lis+addi+lwz) and the register map it decides - the snd
// object pointer stays in r4 where retail keeps it in r0, and the sound id lands in
// r21 where retail uses r22.
extern "C" void fn_80235FA0(void*) {
    Unk80235CD0Ctx* pCtx = (Unk80235CD0Ctx*)lbl_804BF768;
    RPSndAudioMgr* pAudio = RPSndAudioMgr::instance();
    Unk80235CD0State* pState = pCtx->mpMgr->mpState;
    RPTnsSndObject** ppSndObject = pCtx->mppSndObject;

    if (pState->mUnk84 > 0) {
        return;
    }

    Unk80235CD0SeTable sounds = lbl_8038B878;
    u32 soundId = (u32)sounds.mIds[2][0];
    s32 first = pState->mUnk68[0];
    s32 second = pState->mUnk68[1];

    if (first <= 3 && second <= 3) {
        if (IsStatePair(first, second, 3, 3) && pState->mUnk90 > 1) {
            pAudio->startSystemSe(0x57u);
            return;
        }

        s32 index = pState->mUnk8;
        soundId = (u32)sounds.mIds[pState->mUnk68[index]][pState->mUnk68[index ^ 1]];
        pAudio->startSystemSe(soundId);
        return;
    }

    if (pCtx->mpView->mUnk20 != 0) {
        if (pState->mUnk88 != 0) {
            if (pState->mUnk94 == 0) {
                soundId = 0x5E;
            } else {
                soundId = 0x5F;
            }
        } else if (IsStatePair(first, second, 4, 3)) {
            soundId = 0x5A;
        } else if (IsStatePair(first, second, 3, 4)) {
            soundId = 0x5B;
        }
    } else {
        s32 winIds[2] = {lbl_804C2B00, lbl_804C2B04};
        s32 ids[2] = {lbl_804C2B08, lbl_804C2B0C};
        RPTnsSndObject* pObj1 = ppSndObject[pState->mUnk2C + 1];
        RPTnsSndObject* pObj2 = ppSndObject[pState->mUnk34 + 1];
        s32 flag;
        if (pObj1->mUnk30 == 1 || pObj2->mUnk30 == 1) {
            flag = 1;
        } else {
            flag = 0;
        }

        if (pState->mUnk88 != 0) {
            soundId = (u32)winIds[flag ^ pState->mUnk94];
        } else if (IsStatePair(first, second, 4, 3)) {
            soundId = (u32)ids[flag];
        } else if (IsStatePair(first, second, 3, 4)) {
            soundId = (u32)ids[flag ^ 1];
        }
    }

    pAudio->startSystemSe(soundId);
}

// fabricated: inline getter for the sound object at a byte offset
static inline RPTnsSndObject* GetSndAtOffset35CD0(u32 offset) {
    return *(RPTnsSndObject**)((u8*)((Unk80235CD0Ctx*)lbl_804BF768)->mppSndObject + offset + 4);
}

// TODO(fork): 99.31% registers: the instruction stream and every FPR match retail;
// the callee-saved GPR colours still differ (count r28 vs retail r26, flag r26 vs r28,
// and the loop pSnd/pSub colours follow from those two).
extern "C" void fn_80235CD0(void) {
    s32 index;
    s32 flag;
    f32 f31;
    f32 f30;
    f32 f29;
    f32 f28;
    f32 f27;
    u32 offset;
    Unk80235CD0State* pState;
    int count;
    pState = ((Unk80235CD0Ctx*)lbl_804BF768)->mpMgr->mpState;
    index = pState->mUnk94;
    flag = index ^ 1;

    count = 3;
    offset = 0xC;
    do {
        RPTnsSndObject* pSnd = GetSndAtOffset35CD0(offset);
        fn_80248CD0(pSnd->mpUnk38);
        count--;
        offset -= 4;
    } while (count >= 0);

    count = 3;
    offset = 0xC;
    do {
        RPTnsSndObject* pSnd = GetSndAtOffset35CD0(offset);
        if (((RPTnsSndObject*)fn_8021CA94(pSnd))->mUnk30 == 0 &&
            ((RPTnsSndObject*)fn_8021CA74(pSnd))->mUnk30 == 0 &&
            pSnd->mUnk30 == 1) {
            fn_80248BE4(pSnd->mpUnk38);
        }
        count--;
        offset -= 4;
    } while (count >= 0);

    switch (pState->mUnk68[flag]) {
    case 0:
        f28 = 60.0f;
        break;
    case 1:
        f28 = 45.0f;
        break;
    case 2:
        f28 = 30.0f;
        break;
    case 3:
        f28 = 20.0f;
        break;
    default:
        break;
    }

    f29 = 60.0f;
    count = 3;
    f30 = 120.0f;
    offset = 0xC;
    f31 = 0.25f;
    do {
        RPTnsSndObject* pSnd = GetSndAtOffset35CD0(offset);
        if (((RPTnsSndObject*)fn_8021CA94(pSnd))->mUnk30 == 0 &&
            ((RPTnsSndObject*)fn_8021CA74(pSnd))->mUnk30 == 0 &&
            pSnd->mUnk30 == 1) {
            RPTnsSndSub* pSub = pSnd->mpUnk38;
            f32 v;
            if (fn_8021CB1C(pSnd) == index) {
                v = f29 + f28;
            } else {
                v = f29 + -f28;
            }
            f32 w = pSub->mUnk24;
            w = w * w;
            v = f30 * w + v;
            v *= f31;
            fn_80248BD4(pSub, v);
        }
        count--;
        offset -= 4;
    } while (count >= 0);

    count = 3;
    offset = 0xC;
    do {
        RPTnsSndObject* pSnd = GetSndAtOffset35CD0(offset);
        if (((RPTnsSndObject*)fn_8021CA94(pSnd))->mUnk30 == 0 &&
            ((RPTnsSndObject*)fn_8021CA74(pSnd))->mUnk30 == 0 &&
            pSnd->mUnk30 == 1) {
            RPTnsSndSub* pSub = pSnd->mpUnk38;
            switch (pState->mUnk68[flag]) {
            case 0:
                f27 = 1.0f;
                break;
            case 1:
                f27 = 0.75f;
                break;
            case 2:
                f27 = 0.5f;
                break;
            case 3:
                f27 = 0.33333334f;
                break;
            default:
                break;
            }
            if (fn_8021CB1C(pSnd) != index) {
                f27 = -f27;
            }
            fn_80248C0C(pSub, f27);
        }
        count--;
        offset -= 4;
    } while (count >= 0);
}
