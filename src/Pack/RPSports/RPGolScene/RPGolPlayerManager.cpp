#include <types.h>

#include <egg/gfxe/eggDrawGX.h>

// Declarations of functions defined in other units
extern "C" void fn_8029E684(void* pObj);
extern "C" void fn_802A245C(void* pObj);
extern "C" void fn_802A0320(void* pObj, int arg);
extern "C" void* spInstance__13RPSndAudioMgr;
extern "C" void fn_8029E62C(void* pObj, int flag);
extern "C" void fn_8029EA94(void* pObj);
extern "C" int fn_8028ED30(void* pObj);
extern "C" int fn_8028EAFC();
extern "C" int fn_80294590(void* pObj);
extern "C" void __destroy_arr(void* pArray, void (*pDtor)(void*), int size,
                              int count);
extern "C" void fn_8029047C(void* pObj);
extern "C" void fn_802A20EC(void* pObj);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);
extern "C" void __dl__FPv(void* pObj);

// Declarations of data defined in other units
extern "C" {
void* lbl_804BF8D0;
void* lbl_804BF850;
void* lbl_804BF860;
void* lbl_804BF870;
void* lbl_804BF8C4;
}

/**
 * @brief Player entry of the player manager
 */
struct GolPlayerEntry {
    // total size: 0xCC
    u8 pad_0x00[0x3B];  // offset 0x0, size 0x3B
    u8 field_0x3B;     // offset 0x3B, size 0x1
    u8 pad_0x3C[0x90];  // offset 0x3C, size 0x90
};

/**
 * @brief Player manager, up to its player count
 */
struct Unk802A25EC {
    // total size: 0x33C
    GolPlayerEntry players[4]; // offset 0x0, size 0x330
    u8 pad_0x330[0x8];          // offset 0x330, size 0x8
    s32 mPlayerCount;          // offset 0x338, size 0x4
};

/**
 * @brief Player manager, up to the field used by the timer function
 */
struct Unk802A2210 {
    // total size: 0x4F8
    u8 pad_0x00[0x4F4];  // offset 0x0, size 0x4F4
    s32 mTimer;         // offset 0x4F4, size 0x4
};

/**
 * @brief Player manager with the pointers used by the update functions
 */
struct Unk802A2798 {
    // total size: 0x340
    u8 pad_0x00[0x334];   // offset 0x0, size 0x334
    void* mpCurrent;     // offset 0x334, size 0x4
    u8 pad_0x338[0x4];    // offset 0x338, size 0x4
    u8 field_0x33C;      // offset 0x33C, size 0x1
    u8 field_0x33D;      // offset 0x33D, size 0x1
    u8 pad_0x33E[0x6];    // offset 0x33E, size 0x6
    u8 field_0x344;      // offset 0x344, size 0x1
};

/**
 * @brief Object with a vtable handled by the destroy function
 */
class Unk804BF8D0 {
public:
    virtual void v0(int arg);
};

/**
 * @brief Sound object handled by the audio manager
 */
class UnkSound {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(int arg);
};

/**
 * @brief Clears the flag and stops the system sound of the audio manager
 *
 * @param pObj Object
 */
extern "C" void fn_802A221C(void* pObj) {
    void* pSound;

    *(u8*)((u8*)pObj + 0x4F0) = 0;

    pSound = *(void**)((u8*)spInstance__13RPSndAudioMgr + 0x92C);

    if (pSound != NULL) {
        if (pSound != NULL) {
            ((UnkSound*)pSound)->v4(0x3C);
        }
    }
}

/**
 * @brief Starts the update of the current player
 *
 * @param pObj Object
 * @param arg Update argument
 */
extern "C" void fn_802A30F8(void* pObj, int arg) {
    int mode = *(int*)((u8*)lbl_804BF8C4 + 0x94);

    if ((u32)(mode - 9) <= 3 && arg == 0) {
        fn_802A245C(pObj);
    }

    fn_802A0320(*(void**)((u8*)pObj + 0x334), arg);

    *(u8*)((u8*)pObj + 0x33C) = 1;
    *(s32*)((u8*)pObj + 0x340) = 0;
    *(s32*)((u8*)pObj + 0x4F4) = 0;

    if (arg == 0) {
        *(u8*)((u8*)pObj + 0x344) = 0;
    }
}

/**
 * @brief Sets the player manager timer
 *
 * @param pObj Object
 */
extern "C" void fn_802A2210(Unk802A2210* pObj) {
    pObj->mTimer = 30;
}

/**
 * @brief Forwards the current player to another function
 */
extern "C" void fn_802A230C() {
    fn_8029E684(*(void**)((u8*)lbl_804BF8D0 + 0x334));
}

/**
 * @brief Tests whether every player is visible
 *
 * @param pObj Object
 */
extern "C" int fn_802A25EC(Unk802A25EC* pObj) {
    int ret = 1;

    for (int i = 0; i < pObj->mPlayerCount; i++) {
        if (pObj->players[i].field_0x3B == 0) {
            ret = 0;
        }
    }

    return ret;
}

/**
 * @brief Hides or finalizes the current player
 *
 * @param pObj Object
 */
extern "C" void fn_802A2798(Unk802A2798* pObj) {
    if (pObj->field_0x33D != 0) {
        fn_8029E62C(pObj->mpCurrent, 0);
    }

    fn_8029EA94(pObj->mpCurrent);
}

/**
 * @brief Tests whether the match is in a state that needs an update
 */
extern "C" int fn_802A2710() {
    if (fn_8028ED30(lbl_804BF860)) {
        return 1;
    }

    if (fn_8028EAFC()) {
        return 1;
    }

    if (*(u8*)((u8*)lbl_804BF850 + 0x11) != 0) {
        return 1;
    }

    if (fn_80294590(lbl_804BF870)) {
        return 1;
    }

    return *(u8*)((u8*)lbl_804BF8D0 + 0x344) == 0;
}

/**
 * @brief Destroys the player manager and optionally frees it
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802A3374(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __destroy_arr((u8*)pObj + 0x35C, fn_8029047C, 0xC, 0x21);
        __destroy_arr((u8*)pObj + 0x4, fn_802A20EC, 0xCC, 4);

        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys the player manager singleton
 */
extern "C" void fn_802A3408() {
    if (lbl_804BF8D0 != NULL) {
        ((Unk804BF8D0*)lbl_804BF8D0)->v0(1);
    }

    lbl_804BF8D0 = NULL;
}

extern "C" int fn_8029CB74(void* pObj);
extern "C" int fn_8029CB14();

/**
 * @brief Updates the visible flag of the player manager
 *
 * @param pObj Object
 */
extern "C" void fn_802A2250(u8* pObj) {
    if (fn_8029CB74(pObj) == 0) {
        *(u8*)(pObj + 0x4F0) = 0;
    } else if (*(void**)(pObj + 0x334) != pObj + 4 ||
               *(s32*)(*(u8**)(pObj + 0x334) + 0x78) != 1) {
        *(u8*)(pObj + 0x4F0) = 0;
    } else {
        u8* p = pObj;

        for (s32 i = *(s32*)(pObj + 0x338); i > 0; i--) {
            if (*(u8*)(p + 0x3C) == 0) {
                *(u8*)(pObj + 0x4F0) = 0;
                return;
            }

            p += 0xCC;
        }

        if (fn_8029CB14() != 0) {
            *(u8*)(pObj + 0x4F0) = 0;
        } else {
            *(u8*)(pObj + 0x4F0) = 1;
        }
    }
}

extern "C" int fn_8029D3AC();
extern "C" int fn_801F93FC(void* pMgr);
extern "C" int fn_8029CB1C();
extern "C" void fn_802A08A0(void* pEntry, s32 index);
extern "C" void fn_802A2318(u8* pObj, s32 arg);
extern "C" void* lbl_804BF740;

/**
 * @brief Initializes the current player and the player entries
 *
 * @param pObj Object
 */
extern "C" void fn_802A3178(u8* pObj) {
    *(void**)(pObj + 0x334) = pObj + 4;

    if (fn_8029D3AC() != 0) {
        *(void**)(pObj + 0x334) =
            (u8*)*(void**)(pObj + 0x334) + fn_801F93FC(lbl_804BF740) * 0xCC;
    } else if ((u32)(*(s32*)((u8*)lbl_804BF8C4 + 0x94) - 9) <= 3) {
        fn_802A2318(pObj, fn_8029CB1C());
        *(void**)(pObj + 0x334) = pObj + *(s32*)(pObj + 0x34C) * 0xCC + 4;
    }

    *(u8*)(pObj + 0x33C) = 0;
    *(u8*)(pObj + 0x33D) = 0;
    *(s32*)(pObj + 0x348) = 0;

    u8* p = pObj + 4;
    for (s32 i = 0; i < 4; i++) {
        fn_802A08A0(p, i);
        p += 0xCC;
    }

    *(u8*)(pObj + 0x4F0) = 0;
}

extern "C" void* lbl_804BF948;
extern "C" void* lbl_804BF868;
extern "C" void* lbl_804BF900;
extern "C" s32 fn_80290FA0(void* pObj);
extern "C" s32 fn_8029256C(void* pObj);
extern "C" void fn_802BB458(void* pObj);
extern "C" void fn_8029E6D8(void* pObj);
extern "C" int fn_8029CB14();

extern "C" void fn_802A2620(u8* pObj) {
    u8* p = *(u8**)(pObj + 0x334);
    u8* q = *(u8**)((u8*)lbl_804BF948 + 0xBC);

    *(u8*)(q + 0x38) = 0.0f != *(f32*)(p + 0x74);

    u16 mode = *(u16*)(*(u8**)(pObj + 0x334) + 0x6C);
    *(u8*)(q + 0x68) = mode == 6 || mode == 10 || mode == 11;

    fn_8029E6D8(*(void**)(pObj + 0x334));
    fn_802BB458(q);
    *(f32*)(q + 0x4C) = (f32)(s32)fn_80290FA0(lbl_804BF868);
    *(s32*)(q + 0x3C) = *(s32*)((u8*)lbl_804BF900 + 0x1C);
    u32 isClear = fn_8029256C(lbl_804BF868) == 0;
    *(u8*)(q + 0xCC) = isClear;

    if (fn_8029CB14() != 0) {
        *(u8*)(q + 0x38) = 1;
    }
}

extern "C" void fn_802A0B94(void* pObj);
extern "C" u32 createModel__20RPGolResourceManagerFPCcQ220RPGolResourceManager8EArchive(
    const char* pName, int archive);
extern "C" void fn_802908E8(void* pObj, u16 model, const char* pName, int a4,
                            int a5, int a6, int a7, int a8, int a9);
extern "C" void fn_80290588(void* pObj, u16 model, int a3, const char* pName,
                            int a5);
extern "C" void fn_802B240C();
extern "C" char lbl_8038E668[];

/**
 * @brief Creates the models of the player manager
 */
extern "C" void fn_802A3254(u8* pObj) {
    u8* p = pObj + 4;
    for (s32 i = 0; i < 4; i++) {
        fn_802A0B94(p);
        p += 0xCC;
    }

    u32 model =
        createModel__20RPGolResourceManagerFPCcQ220RPGolResourceManager8EArchive(
            lbl_8038E668, 0);

    for (s32 i = 0; i < 3; i++) {
        fn_802908E8(*(u8**)(pObj + 0x4E8) + i * 0x50, (u16)model,
                    lbl_8038E668 + 0x13, 0, 0, 1, 0, 0, 1);

        u8* pModel = *(u8**)(*(u8**)(pObj + 0x4E8) + i * 0x50 + 4);
        u8* pRes = *(u8**)(pModel + 0x30);
        u32* pFlags = *(u32**)pRes;
        *(u16*)((u8*)pFlags + 0x36) = 0xC4;
        *pFlags |= 0x10;
    }

    fn_802908E8(*(u8**)(pObj + 0x4EC), (u16)model, lbl_8038E668 + 0x20, 0, 0, 1,
                0, 0, 1);
    fn_80290588(*(u8**)(pObj + 0x4EC), (u16)model, 1, lbl_8038E668 + 0x20, 1);

    fn_802B240C();
}
