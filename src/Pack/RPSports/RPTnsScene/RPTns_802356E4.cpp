#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>
#include <Pack/types_pack.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80234488.h>

// Declarations of functions defined in other units
extern "C" void fn_80234128(void* pObj, s32 id);
extern "C" void fn_80246EEC(void* pObj, u32 flags);
extern "C" void fn_80247450(void* pObj, u32 flags);
extern "C" void fn_80206AE8(void* pData, void* pSrc);
extern "C" void fn_80206A10(void* pData, s32 arg, u32 flags);
extern "C" void fn_80206A30(void* pData, s32 arg);
extern "C" void fn_801F9150(void* pObj, void* pData, s32 player);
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

/**
 * @brief Gets the scene state
 */
static inline Unk802356E4At770* GetSystem() {
    return lbl_804BF770;
}

/**
 * @brief Gets the object that stores the score
 */
static inline void* GetSave() {
    return lbl_804BF708;
}

/**
 * @brief Rounds a value to the nearest integer
 */
static inline s32 RoundF32(f32 value) {
    if (value >= 0.0f) {
        return (s32)(value + 0.5f);
    }
    return (s32)(value - 0.5f);
}

/**
 * @brief Turns a time in seconds into milliseconds
 */
static inline f32 ToMsec(f32 value) {
    return 1000.0f * value;
}

void Unk803C47A8::unk0C() {
    Unk80244BF768* pContext = lbl_804BF768;
    Unk80244D94Player** pPlayers = pContext->GetPlayers();
    Unk802356E4At770* pSystem = GetSystem();
    int count = fn_801F93FC(lbl_804BF740);

    if (fn_802341BC(lbl_804BF768->mpMgr, 0x6B)) {
        fn_80231E30(pContext->mpUnk14, NULL);
        lbl_804BDDF8 = lbl_804A60C0 + 0x18;
        lbl_804BDDF0 = lbl_803C4418 + 0x10;
        fn_80220C80(pPlayers, 0, count + 1, 1, 1);
        fn_80220C80(pPlayers, 1, 0x11, 2, 2);
        fn_80220B9C(pPlayers, 2, 0);
        fn_80220B9C(pPlayers, 3, 0);
        fn_80220A2C(pPlayers, 4);
    }

    if (pSystem->mUnk1C != 0) {
        fn_80234128(lbl_804BF768->mpMgr, 5);
    } else {
        fn_80234128(lbl_804BF768->mpMgr, 3);
    }
}

void Unk803C4798::unk0C() {
    Unk802356E4At770* pSystem = GetSystem();
    Unk80244BF768* pContext = lbl_804BF768;
    Unk802356E4Record* pRecord = pContext->mpMgr->GetUnk184();
    Unk80244D94Player** pPlayers = pContext->GetPlayers();

    if (fn_802341BC(pContext->mpMgr, 0x8E)) {
        pContext->mpUnk14->mpUnk18->mpActor->mUnk74 &= ~1;
        fn_801F8890(lbl_804BF730->mpUnk70, 0x45);
        fn_8022F2B8(pContext->mpUnk28->mpUnk28);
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
            fn_802474F4(pContext->mpUnk30->mpUnk20);
            fn_80247450(pContext->mpUnk30->mpUnk20, pRecord->mUnk44);
        } else {
            fn_80246F90(pContext->mpUnk30->mpUnk1C);
        }
    }

    if (fn_802341BC(lbl_804BF768->mpMgr, 0xB2)) {
        fn_80216DB8(pRecord);
        fn_802209F4(pPlayers, 4);
        fn_80234128(lbl_804BF768->mpMgr, 0x15);
    }
}

/**
 * @brief Updates the data displayed by this unit
 */
void Unk803C4788::unk0C() {
    Unk80244BF768* pContext = lbl_804BF768;
    void* pDisplay = pContext->mpUnk30->mpUnk1C;
    Unk802356E4Record* pRecord = pContext->GetMgr()->GetUnk184();
    if (pDisplay != NULL) {
        fn_80246EEC(pDisplay, pRecord->mUnk38);
    }

    pDisplay = pContext->mpUnk30->mpUnk20;
    if (pDisplay != NULL) {
        fn_80247450(pDisplay, pRecord->mUnk44);
    }

    if (pRecord->mKind == 3) {
        if (lbl_804BF770->mUnk1C != 0) {
            fn_80234128(lbl_804BF768->mpMgr, 0x17);
        } else {
            u8 buf[0x30];
            Unk80244D94Record* pSrc = pContext->GetPlayers()[1]->mpRecord;
            s32 player = pSrc->mPlayer;

            fn_80206AE8(buf, pSrc);
            fn_80206A10(buf, 0, pRecord->mUnk38);
            fn_801F9150(lbl_804BF740, buf, player);
            fn_80234128(lbl_804BF768->mpMgr, 0x16);
            fn_80206A30(buf, -1);
        }
    }
}

/**
 * @brief Updates the sound state of this unit
 */
void Unk803C4778::unk0C() {
    Unk80244BF768* pContext = lbl_804BF768;
    Unk80244D94Player** pPlayers = pContext->GetPlayers();

    if (fn_802341BC(pContext->mpMgr, 0xF3)) {
        pPlayers[2]->mUnkC0 &= ~1;

        RPSndAudioMgr::instance()->stopStream(5);
    }

    if (fn_80234204(lbl_804BF768->mpMgr, 0xF6, 0x3C) == 0) {
        if (fn_802341BC(lbl_804BF768->mpMgr, 0xFD)) {
            fn_801F8750(lbl_804BF730->mpUnk70);
        }

        if (fn_80234204(lbl_804BF768->mpMgr, 0x100, 0xB4) == 0) {
            if (fn_802341BC(lbl_804BF768->mpMgr, 0x10D)) {
                fn_80246F80(pContext->mpUnk30->mpUnk1C);
                fn_801EE838(lbl_804BF730);
                pContext->mUnk10 = 1;
            }
        }
    }
}

/**
 * @brief Updates the state of this unit
 */
void Unk803C4768::unk0C() {
    Unk80244BF768* pContext = lbl_804BF768;
    Unk80244D94Player** pPlayers = pContext->GetPlayers();
    Unk802356E4Record* pRecord = pContext->GetMgr()->GetUnk184();

    if (fn_802341BC(pContext->GetMgr(), 0x124)) {
        pPlayers[2]->mUnkC0 &= ~1;
    }

    if (fn_80234204(lbl_804BF768->mpMgr, 0x127, 0x3C) == 0) {
        if (fn_802341BC(lbl_804BF768->mpMgr, 0x131)) {
            fn_801F8750(lbl_804BF730->mpUnk70);

            RPSndAudioMgr::instance()->stopStream(5);
        }

        if (fn_80234204(lbl_804BF768->mpMgr, 0x134, 0xB4) == 0) {
            if (fn_802341BC(lbl_804BF768->mpMgr, 0x13B)) {
                fn_802474E4(pContext->mpUnk30->mpUnk20);
            }

            void* pSave = GetSave();
            fn_801E746C(pSave, (u16)RoundF32(ToMsec(pRecord->mUnk48)));
            fn_801E7440(pSave);
        }
    }
}
