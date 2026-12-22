#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>
#include <Pack/types_pack.h>

// Declarations of functions defined in other units
extern "C" void fn_80234128(void* pObj, s32 id);
extern "C" void fn_80246EEC(void* pObj, u32 flags);
extern "C" void fn_80247450(void* pObj, u32 flags);
extern "C" void fn_80206AE8(void* pData, void* pSrc);
extern "C" void fn_80206A10(void* pData, s32 arg, u32 flags);
extern "C" void fn_80206A30(void* pData, s32 arg);
extern "C" void fn_801F9150(void* pObj, void* pData, void* pSrc);
extern "C" bool fn_802341BC(void* pObj, s32 id);
extern "C" int fn_80234204(void* pObj, s32 id, s32 value);
extern "C" void fn_801F8750(void* pObj);
extern "C" void fn_80246F80(void* pObj);
extern "C" void fn_801EE838(void* pObj);
extern "C" void fn_80231E30(void* pObj, void* pArg);
extern "C" void fn_80220C80(void* pObj, int a, int b, int c, int d);
extern "C" void fn_80220B9C(void* pObj, int a, int b);
extern "C" void fn_80220A2C(void* pObj, int a);
extern "C" int fn_801F93FC(void* pObj);
extern "C" void fn_801F8890(void* pObj, u32 value);
extern "C" void fn_8022F2B8(void* pObj);
extern "C" void fn_802474F4(void* pObj);
extern "C" void fn_80246F90(void* pObj);
extern "C" void fn_80216DB8(void* pObj);
extern "C" void fn_802209F4(void* pObj, int value);
extern "C" bool fn_80234160(void* pObj, s32 id);
extern "C" void fn_80234130(void* pObj, s32 id, int value);
extern "C" int fn_801F8748(void* pObj);
extern "C" void fn_802474E4(void* pObj);
extern "C" void fn_801E746C(void* pObj, u16 value);
extern "C" void fn_801E7440(void* pObj);

// Instances of other units
extern "C" Unk80244BF768* lbl_804BF768;
extern Unk802356E4At770* lbl_804BF770;
extern void* lbl_804BF740;
extern u8* spInstance__13RPSndAudioMgr;
extern u8* lbl_804BDDF8;
extern u8* lbl_804BDDF0;
extern u8 lbl_804A60C0[];
extern u8 lbl_803C4418[];
extern u8* lbl_804BF708;
extern f32 lbl_804C2AF0;
extern f32 lbl_804C2AF4;
extern f32 lbl_804C2AF8;

/**
 * @brief Data gathered by this unit, as seen by this unit
 */
struct Unk80235960Data {
    u8 pad_00[0x4];   // offset 0x0, size 0x4
    s32 field_0x04;   // offset 0x4, size 0x4
    u8 pad_08[0x30];  // offset 0x8, size 0x30
    u32 field_0x38;   // offset 0x38, size 0x4
    u8 pad_3C[0x8];   // offset 0x3C, size 0x8
    u32 field_0x44;   // offset 0x44, size 0x4
};

/**
 * @brief Game object operated on by this unit
 */
struct Unk80235850 {
    u8 pad_00[0x18];                // offset 0x0, size 0x18
    void* pUnk_0x18;                // offset 0x18, size 0x4
    u8 pad_1C[0x8];                 // offset 0x1C, size 0x8
    void* pUnk_0x24;                // offset 0x24, size 0x4
    u8 pad_28[0x8];                 // offset 0x28, size 0x8
    void* pUnk_0x30;                // offset 0x30, size 0x4
};

extern "C" void fn_80235BAC(void) {
    int count;
    Unk80244D94Player** pObj;
    Unk802356E4At770* pSystem;
    u8* pBase;

    pBase = (u8*)lbl_804BF768;
    pSystem = lbl_804BF770;
    // TODO(fork): R4 kept at 0x14 and 0x18: pBase written as Unk80244BF768*
    // swaps retail's r28/r30 assignment (100% -> 99.2%).
    pObj = ((Unk80244BF768*)pBase)->mppPlayer;
    count = fn_801F93FC(lbl_804BF740);

    if (fn_802341BC(lbl_804BF768->mpMgr, 0x6B)) {
        fn_80231E30(*(void**)(pBase + 0x14), NULL);
        lbl_804BDDF8 = lbl_804A60C0 + 0x18;
        lbl_804BDDF0 = lbl_803C4418 + 0x10;
        fn_80220C80(pObj, 0, count + 1, 1, 1);
        fn_80220C80(pObj, 1, 0x11, 2, 2);
        fn_80220B9C(pObj, 2, 0);
        fn_80220B9C(pObj, 3, 0);
        fn_80220A2C(pObj, 4);
    }

    if (pSystem->mUnk1C != 0) {
        fn_80234128(lbl_804BF768->mpMgr, 5);
    } else {
        fn_80234128(lbl_804BF768->mpMgr, 3);
    }
}

extern "C" void fn_80235A4C(void) {
    Unk802356E4At770* pSystem = lbl_804BF770;
    u8* pBase = (u8*)lbl_804BF768;
    // TODO(fork): R4 kept in this function: the four pointers typed as the
    // classes they are put retail's r28..r31 the other way round
    // (100% -> 99.4%).
    u8* p24 = *(u8**)(pBase + 0x24);
    u8* p184 = *(u8**)(p24 + 0x184);
    u8* p18 = *(u8**)(pBase + 0x18);

    if (fn_802341BC(p24, 0x8E)) {
        u8* p50 = *(u8**)(*(u8**)(pBase + 0x14) + 0x18);

        p50 = *(u8**)(p50 + 0x50);
        *(u32*)(p50 + 0x74) &= ~1;
        fn_801F8890(lbl_804BF730->mpUnk70, 0x45);
        fn_8022F2B8(*(void**)(*(u8**)(pBase + 0x28) + 0x28));
    }

    if (fn_80234160(lbl_804BF768->mpMgr, 0x91)) {
        int ret = fn_801F8748(lbl_804BF730->mpUnk70);

        if (ret != 0) {
            return;
        }

        fn_80234130(lbl_804BF768->mpMgr, 0x91, ret);
    }

    if (fn_802341BC(lbl_804BF768->mpMgr, 0xA6)) {
        if (pSystem->mUnk1C != 0) {
            fn_802474F4(*(void**)(*(u8**)(pBase + 0x30) + 0x20));
            fn_80247450(*(void**)(*(u8**)(pBase + 0x30) + 0x20), *(u32*)(p184 + 0x44));
        } else {
            fn_80246F90(*(void**)(*(u8**)(pBase + 0x30) + 0x1C));
        }
    }

    if (fn_802341BC(lbl_804BF768->mpMgr, 0xB2)) {
        fn_80216DB8(p184);
        fn_802209F4(p18, 4);
        fn_80234128(lbl_804BF768->mpMgr, 0x15);
    }
}

/**
 * @brief Updates the data displayed by this unit
 */
extern "C" void fn_80235960() {
    u8 buf[0x30];
    Unk80235960Data* pData;
    Unk80235850* pObj;
    void* pUnk;

    // TODO(fork): R4 kept: the display, the record and the player table typed
    // as classes put retail's r30/r31 the other way round (100% -> 99.0%).
    pObj = (Unk80235850*)lbl_804BF768;
    pData = (Unk80235960Data*) * (void**)((u8*)pObj->pUnk_0x24 + 0x184);

    pUnk = *(void**)((u8*)pObj->pUnk_0x30 + 0x1C);
    if (pUnk != NULL) {
        fn_80246EEC(pUnk, pData->field_0x38);
    }

    pUnk = *(void**)((u8*)pObj->pUnk_0x30 + 0x20);
    if (pUnk != NULL) {
        fn_80247450(pUnk, pData->field_0x44);
    }

    if (pData->field_0x04 == 3) {
        if (lbl_804BF770->mUnk1C != 0) {
            fn_80234128(lbl_804BF768->mpMgr, 0x17);
        } else {
            void* pSrc = *(void**)((u8*)*(void**)((u8*)pObj->pUnk_0x18 +
                                                  0x4) +
                                   0x38);
            void* pUnk2 = *(void**)((u8*)pSrc + 0x4);

            fn_80206AE8(buf, pSrc);
            fn_80206A10(buf, 0, pData->field_0x38);
            fn_801F9150(lbl_804BF740, buf, pUnk2);
            fn_80234128(lbl_804BF768->mpMgr, 0x16);
            fn_80206A30(buf, -1);
        }
    }
}

/**
 * @brief Updates the sound state of this unit
 */
extern "C" void fn_80235850() {
    u8* p18;
    u8* pBase = (u8*)lbl_804BF768;

    p18 = *(u8**)(pBase + 0x18);

    if (fn_802341BC(*(void**)(pBase + 0x24), 0xF3)) {
        // TODO(fork): R4 kept: the player table and the context typed as
        // Unk80244BF768*/Unk80244D94Player** swap retail's r30/r31 (100% ->
        // 99.5%).
        u8* pObj = *(u8**)(p18 + 8);

        *(u32*)(pObj + 0xC0) &= ~1;

        RPSndAudioMgr::instance()->stopStream(5);
    }

    if (fn_80234204(lbl_804BF768->mpMgr, 0xF6, 0x3C) == 0) {
        if (fn_802341BC(lbl_804BF768->mpMgr, 0xFD)) {
            fn_801F8750(lbl_804BF730->mpUnk70);
        }

        if (fn_80234204(lbl_804BF768->mpMgr, 0x100, 0xB4) == 0) {
            if (fn_802341BC(lbl_804BF768->mpMgr, 0x10D)) {
                fn_80246F80(*(void**)(*(u8**)(pBase + 0x30) + 0x1C));
                fn_801EE838(lbl_804BF730);
                *(s32*)(pBase + 0x10) = 1;
            }
        }
    }
}

/**
 * @brief Updates the state of this unit
 */
extern "C" void fn_802356E4() {
    u8* p18;
    u8* p184;
    u8* pBase;
    u8* p24;

    pBase = (u8*)lbl_804BF768;
    p24 = *(u8**)(pBase + 0x24);
    p18 = *(u8**)(pBase + 0x18);
    p184 = *(u8**)(p24 + 0x184);

    if (fn_802341BC(p24, 0x124)) {
        *(u32*)(*(u8**)(p18 + 8) + 0xC0) &= ~1;
    }

    if (fn_80234204(lbl_804BF768->mpMgr, 0x127, 0x3C) == 0) {
        if (fn_802341BC(lbl_804BF768->mpMgr, 0x131)) {
            fn_801F8750(lbl_804BF730->mpUnk70);

            RPSndAudioMgr::instance()->stopStream(5);
        }

        if (fn_80234204(lbl_804BF768->mpMgr, 0x134, 0xB4) == 0) {
            if (fn_802341BC(lbl_804BF768->mpMgr, 0x13B)) {
                fn_802474E4(*(void**)(*(u8**)(pBase + 0x30) + 0x20));
            }

            f32 value = *(f32*)(p184 + 0x48) * lbl_804C2AF0;
            u8* p708 = (u8*)lbl_804BF708;
            int rounded;

            if (value >= lbl_804C2AF8) {
                rounded = (int)(value + lbl_804C2AF4);
            } else {
                rounded = (int)(value - lbl_804C2AF4);
            }

            fn_801E746C(p708, (u16)rounded);
            fn_801E7440(p708);
        }
    }
}
