// Behaviour-equivalent tier: the training menu scene's state machine, a dispatch on mState that
// counts timers, drives the menu/cursor objects and finally changes scene.
#include <Pack/types_pack.h>

#ifdef __cplusplus
#define EXTC extern "C"
#else
#define EXTC extern
#endif

//! Two floats passed to the menu objects (nw4r::math::VEC2).
typedef struct Vec2 {
    f32 x; // at 0x0
    f32 y; // at 0x4
} Vec2;

//! Training menu object at 0x6C of the scene (Unk801FE230, only the member read here is named).
typedef struct Unk801FE230 {
    u8 unk00[0x88]; // at 0x0
    u32 mUnk88;     // at 0x88
} Unk801FE230;

//! One 0xC-byte record of the table at lbl_80387648 (only the words copied are named).
typedef struct Unk80387648Entry {
    u32 mValue0; // at 0x0
    u32 mValue1; // at 0x4
    u32 mValue2; // at 0x8
} Unk80387648Entry;

//! Global game state object (lbl_804BF708), as this unit sees it.
typedef struct Unk801FE230Sys {
    u8 unk00[0x4]; // at 0x0
    s32 mMode;     // at 0x4
    s32 mState;    // at 0x8
    s32 mOffset;   // at 0xC
} Unk801FE230Sys;

//! Scene fields the state machine touches (RPSportsTrainingMenuScene).
typedef struct RPSportsTrainingMenuScene {
    u8 unk00[0x4C];             // at 0x0
    u32 mState;                 // at 0x4C
    s32 mUnk50;                 // at 0x50
    s32 mTimer;                 // at 0x54
    u8 unk58[0x68 - 0x58];       // at 0x58
    void* mp68;                 // at 0x68
    Unk801FE230* mpTrainingMenu; // at 0x6C
} RPSportsTrainingMenuScene;

EXTC void fn_801ECA7C(s32 arg);
EXTC s32 fn_801FF36C(Unk801FE230* pMenu);
EXTC void fn_801FEFC0(Unk801FE230* pMenu);
EXTC void fn_801FE454(Unk801FE230* pMenu);
EXTC s32 fn_801FEEA0(Unk801FE230* pMenu);
EXTC s32 fn_801FEEB4(Unk801FE230* pMenu);
EXTC void fn_801FEF64(Unk801FE230* pMenu);
EXTC void fn_801FEE6C(Unk801FE230* pMenu, Vec2* pPos);
EXTC void fn_801FEEC8(Unk801FE230* pMenu);
EXTC void fn_801FD730(void* pObj, u32 value);
EXTC void fn_801FD8E0(void* pObj, Vec2* pPos);
EXTC void fn_801FD6E8(void* pObj);
EXTC void fn_801FD3C8(void* pObj);
EXTC s32 fn_801FD71C(void* pObj);
EXTC s32 fn_801FD708(void* pObj);

EXTC void changeSceneAfterFade__17RPSysSceneCreatorFlb(void* self, s32 id, int reconfigure);

EXTC void* spInstance__17RPSysSceneCreator;
EXTC f32 lbl_804C1F80;
EXTC Unk80387648Entry lbl_80387648[];
EXTC Unk801FE230Sys* lbl_804BF708;

EXTC void fn_801EC034(RPSportsTrainingMenuScene* pObj) {
    u32 state = pObj->mState;

    if (state == 0) {
        if (pObj->mTimer < 0) {
            pObj->mState = 1;
            pObj->mTimer = 0x1E;
            fn_801ECA7C(0);
        } else {
            pObj->mTimer--;
        }
    } else if (state == 1) {
        if (fn_801FF36C(pObj->mpTrainingMenu) != 0) {
            pObj->mState = 2;
        }
    } else if (state == 2) {
        fn_801FEFC0(pObj->mpTrainingMenu);
        pObj->mState = 4;
        pObj->mTimer = 0x1E;
    } else if (state == 3) {
        changeSceneAfterFade__17RPSysSceneCreatorFlb(spInstance__17RPSysSceneCreator, 9, 0);
    } else if (state == 4) {
        if (pObj->mTimer < 0) {
            fn_801FE454(pObj->mpTrainingMenu);
            if (fn_801FEEA0(pObj->mpTrainingMenu) != 0) {
                pObj->mState = 5;
                pObj->mTimer = 0x10;
                fn_801FD730(pObj->mp68, pObj->mpTrainingMenu->mUnk88);
            } else if (fn_801FEEB4(pObj->mpTrainingMenu) != 0) {
                pObj->mState = 3;
            }
        } else {
            pObj->mTimer--;
        }
    } else if (state == 5) {
        if (pObj->mTimer < 0) {
            pObj->mState = 7;
            fn_801FEF64(pObj->mpTrainingMenu);
        } else {
            Vec2 posA;
            Vec2 posB;
            s32 t = pObj->mTimer - 1;
            s32 divisor = pObj->mUnk50 / 16;

            pObj->mTimer = t;

            posA.x = (f32)(divisor * (t - 16));
            posA.y = lbl_804C1F80;
            fn_801FEE6C(pObj->mpTrainingMenu, &posA);

            posB.x = (f32)(divisor * t);
            if (t <= 0) {
                posB.x = lbl_804C1F80;
            }
            posB.y = lbl_804C1F80;
            fn_801FD8E0(pObj->mp68, &posB);
        }
    } else if (state == 6) {
        if (pObj->mTimer < 0) {
            pObj->mState = 4;
            fn_801FD6E8(pObj->mp68);
        } else {
            Vec2 posA;
            Vec2 posB;
            s32 t = pObj->mTimer - 1;
            s32 divisor = pObj->mUnk50 / 16;
            s32 remaining = 16 - t;

            pObj->mTimer = t;

            posA.x = (f32)(divisor * remaining);
            posA.y = lbl_804C1F80;
            fn_801FD8E0(pObj->mp68, &posA);

            posB.x = (f32)(divisor * (remaining - 16));
            if (t <= 0) {
                posB.x = lbl_804C1F80;
            }
            posB.y = lbl_804C1F80;
            fn_801FEE6C(pObj->mpTrainingMenu, &posB);
        }
    } else if (state == 7) {
        fn_801FD3C8(pObj->mp68);
        if (fn_801FD71C(pObj->mp68) != 0) {
            pObj->mState = 8;
        } else if (fn_801FD708(pObj->mp68) != 0) {
            pObj->mState = 6;
            pObj->mTimer = 0x10;
            fn_801FEEC8(pObj->mpTrainingMenu);
        }
    } else if (state == 8) {
        Unk80387648Entry* pEntry = &lbl_80387648[pObj->mpTrainingMenu->mUnk88];
        u32 value0 = pEntry->mValue0;
        u32 value1 = pEntry->mValue1;

        lbl_804BF708->mMode = (s32)value0;
        lbl_804BF708->mOffset = (s32)value1;
        changeSceneAfterFade__17RPSysSceneCreatorFlb(spInstance__17RPSysSceneCreator, 2, 0);
    }
}
