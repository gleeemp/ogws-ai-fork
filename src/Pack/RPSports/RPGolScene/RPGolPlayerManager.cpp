#include <types.h>

#include <egg/gfxe/eggDrawGX.h>
#include <nw4r/math.h>
#include <revolution/MTX/vec.h>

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
    u8 pad_0x00[0x4];   // offset 0x0, size 0x4
    u8 field_0x04;     // offset 0x4, size 0x1
    u8 pad_0x05[0x36];  // offset 0x5, size 0x36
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

extern "C" s32 fn_8029CC54(s32 arg0, s32 arg1);

extern "C" void fn_802A2318(u8* pObj, s32 count) {
    u8* p;

    if (count == 0) {
        p = pObj;
        for (s32 i = 0; i < *(s32*)(pObj + 0x338); i++) {
            *(s32*)(p + 0x34C) = i;
            p += 4;
        }
        return;
    }

    s32 rank = count - 1;
    fn_802A2318(pObj, rank);

    s32 order[4];
    for (s32 i = 0; i < *(s32*)(pObj + 0x338); i++) {
        order[i] = fn_8029CC54(rank, i);
    }

    s32 result[4];
    for (s32 n = 0; n < *(s32*)(pObj + 0x338); n++) {
        s32 min = 0x3E7;
        s32 minIdx;

        p = pObj;
        for (s32 i = 0; i < *(s32*)(pObj + 0x338); i++) {
            s32 idx = *(s32*)(p + 0x34C);
            if (order[idx] < min) {
                min = order[idx];
                minIdx = idx;
            }
            p += 4;
        }

        result[n] = minIdx;
        order[minIdx] = 0x3E7;
    }

    p = pObj;
    for (s32 i = 0; i < *(s32*)(pObj + 0x338); i++) {
        *(s32*)(p + 0x34C) = result[i];
        p += 4;
    }
}

extern "C" u32 fn_80292294(void* pObj);
extern "C" void* lbl_804BF868;

/**
 * @brief Picks the player entry closest to the camera
 *
 * @param pArg Object
 */
extern "C" void fn_802A245C(void* pArg) {
    u8* pObj = (u8*)pArg;
    s32 count = *(s32*)(pObj + 0x338);

    *(u8**)(pObj + 0x334) = pObj + count * 0xCC + 4;

    s32 i;
    f32 best = 1.1754944e-38f;
    s32 flag = 1;

    for (i = 0; i < *(s32*)(pObj + 0x338); i++) {
        u8* pEntry = pObj + *(s32*)(pObj + i * 4 + 0x34C) * 0xCC;
        u8* p = pEntry + 4;

        if (*(u8*)(pEntry + 0x3B) != 0) {
            continue;
        }

        if (*(u32*)(p + 0x78) == 0) {
            *(u8**)(pObj + 0x334) = p;
            break;
        }

        f32 len = nw4r::math::FSqrt(
            PSVECSquareDistance((const Vec*)(p + 0x60),
                                (const Vec*)fn_80292294(lbl_804BF868)));

        u32 mode = *(u16*)(p + 0x6E) + 0xFFFA;
        s32 active = 0;
        if ((u16)mode <= 5 && ((1 << mode) & 0x31) != 0) {
            active = 1;
        }

        bool stolen = flag == 0 && active != 0;
        bool lost = flag != 0 && active == 0;

        if ((len > best && !stolen) || lost) {
            best = len;
            *(u8**)(pObj + 0x334) = p;

            if (active == 0) {
                flag = 0;
            }
        }
    }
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
            ::operator delete(pObj);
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

/**
 * @brief Draws the line of the current player entry
 *
 * @param pObj Object
 */
extern "C" void fn_802A27E0(u8* pObj) {
    if (*(u8*)(pObj + 0x33C) == 0) {
        return;
    }

    bool draw = false;
    bool near = false;
    bool active = false;
    u8* p = *(u8**)(pObj + 0x334);
    u32 mode = *(u16*)(p + 0x6C) + 0xFFFA;

    if ((u16)mode <= 5 && ((1 << mode) & 0x31) != 0) {
        active = true;
    }
    if (active) {
        bool ne = 0.0f != *(f32*)(p + 0x74);
        if (!ne) {
            near = true;
        }
    }
    if (near) {
        if (*(u8*)(pObj + 0x33D) != 0) {
            draw = true;
        }
    }

    if (draw) {
        EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR,
                                  EGG::DrawGX::ZMODE_XLU);

        GXColor color = {0x20, 0x40, 0xFF, 0x6E};
        EGG::DrawGX::DrawLineStrip((const nw4r::math::VEC3*)(pObj + 0x35C),
                                  0x21, color, 0x12);
    }
}

extern "C" u8* fn_802A0CA8(void* pObj);
extern "C" void* lbl_804BF890;
extern "C" int fn_8029EA9C(void* pObj);
extern "C" void fn_8029ED2C(void* pObj, u32 a, u32 b);
extern "C" void fn_802912AC(void* pObj);
extern "C" void fn_8028EE0C();
extern "C" void fn_802A9BC8(void* pObj, int flag);
extern "C" void fn_802A8850(void* pObj);
extern "C" void fn_8028E098(void* pObj);
extern "C" void fn_80291294(void* pObj);
extern "C" void fn_8028EDF8();
extern "C" void fn_8028E0A4(void* pObj);
extern "C" int fn_8029EB80(void* pObj, int flag);
extern "C" void fn_8029E63C(void* pObj);
extern "C" int fn_8029EC30(void* pObj);
extern "C" void fn_8029EAC0(void* pObj);
extern "C" void fn_80297868(void* pMgr, u32 id);
extern "C" void fn_802A8FE4(void* pObj, u16 mode, f32 value, int a, int b);
extern "C" void fn_802A0318(void* pObj);
extern "C" void fn_8029EACC(void* pObj);

// TODO(fork): 97.56% registers: the (v >> 1) & 1 extract encodes as one form
// where retail uses extrwi's mask, and the 0x340 tail block still loads its
// bool one instruction later than retail.
/**
 * @brief Updates the current player entry
 *
 * @param pObj Object
 */
extern "C" void fn_802A28DC(u8* pObj) {
    u8* pCtx = fn_802A0CA8((*(u8**)(pObj + 0x334)));
    u8* pSnd = *(u8**)((u8*)lbl_804BF890 + 0x6B4);

    if (*(u8*)(pObj + 0x33C) != 0) {
        u32 v = *(u32*)(pCtx + 0x14);
        u32 flagA = v & 1;
        u32 flagB = (v >> 1) & 1;

        if (*(u8*)(pObj + 0x33D) != 0) {
            if (fn_8029EA9C((*(u8**)(pObj + 0x334))) != 0) {
                bool ne = 0.0f != *(f32*)((*(u8**)(pObj + 0x334)) + 0x74);

                if (!ne) {
                    fn_8029ED2C((*(u8**)(pObj + 0x334)), flagA, flagB);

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

                    u32 mode = *(u16*)((*(u8**)(pObj + 0x334)) + 0x6C) + 0xFFFA;
                    bool inList = (u16)mode <= 5 && ((1 << mode) & 0x31) != 0;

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
                (*(u32*)(pCtx + 0x14) & 0x800) && fn_8029EB80((*(u8**)(pObj + 0x334)), 1)) {
                fn_8028E098(lbl_804BF850);
                fn_80291294(lbl_804BF868);
                fn_8028EDF8();
                *(s32*)(pObj + 0x340) += 1;
            } else {
                fn_8028E0A4(lbl_804BF850);
                fn_8029EB80((*(u8**)(pObj + 0x334)), 0);
                *(s32*)(pObj + 0x340) = 0;
            }
        } else if (*(u8*)(pObj + 0x4F0) != 0 && fn_8029EA9C((*(u8**)(pObj + 0x334))) != 0) {
            fn_8029ED2C((*(u8**)(pObj + 0x334)), flagA, flagB);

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
        fn_8029EB80((*(u8**)(pObj + 0x334)), 0);
        *(s32*)(pObj + 0x340) = 0;
    }

    if (*(s32*)(pObj + 0x340) > 0 && *(s32*)(pObj + 0x340) < 8) {
        fn_8029E63C((*(u8**)(pObj + 0x334)));
    }

    if (fn_8029EC30((*(u8**)(pObj + 0x334))) != 0 && *(u8*)(pObj + 0x33D) != 0) {
        if (*(s32*)(pObj + 0x340) > 0x14) {
            u8* pEntry = *(u8**)(pObj + 0x334);
            fn_8029EAC0(pEntry);
            fn_80297868(pSnd, *(u32*)(pEntry + 0x8C));

            *(u8*)(pObj + 0x33C) = 0;
            *(u8*)(pObj + 0x33D) = 0;

            pEntry = *(u8**)(pObj + 0x334);
            f32 value = *(f32*)(*(u8**)(pEntry + 0x8C) + 0xC);
            fn_802A8FE4(lbl_804BF900, *(u16*)(pEntry + 0x6C), value, 0, 0);
            fn_802A0318((*(u8**)(pObj + 0x334)));
        } else {
            u8* pEntry = *(u8**)(pObj + 0x334);
            u16 mode = *(u16*)(pEntry + 0x6C);
            u32 mode2 = mode + 0xFFFA;
            bool active = (u16)mode2 <= 5 && ((1 << mode2) & 0x31) != 0;

            bool playing = active || mode == 9;

            if (playing && *(s32*)((u8*)lbl_804BF900 + 0x1C) == 3) {
                f32 value = *(f32*)(*(u8**)(pEntry + 0x8C) + 0xC);
                fn_802A8FE4(lbl_804BF900, *(u16*)(pEntry + 0x6C), value, 1, 0);
            }

            *(s32*)(pObj + 0x348) += 1;
        }
    }

    fn_8029EACC((*(u8**)(pObj + 0x334)));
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

extern "C" f32 fn_8029792C();
extern "C" void fn_8029F41C(void* pObj);
extern "C" void fn_80290580(void* pObj);
extern "C" void fn_802904BC(void* pObj);
extern "C" void fn_802902CC(void* pObj);
extern "C" void fn_802B23BC();
extern "C" void fn_80290DA4(void* pObj);
extern "C" void* lbl_804BF908;
extern "C" f32 lbl_8038E658[];

/**
 * @brief Non-virtual base of the object whose virtual is called at the end of fn_802A2CB4
 */
struct Unk802A2CB4Base {
    // total size: 0x68
    u8 pad_0x00[0x68]; // offset 0x0, size 0x68
};

/**
 * @brief Object whose virtual is called at the end of fn_802A2CB4
 */
class Unk802A2CB4Obj : public Unk802A2CB4Base {
public:
    virtual void VF_0x08(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
    virtual void VF_0x10(); // at 0x10
    virtual void VF_0x14(); // at 0x14
    virtual void VF_0x18(); // at 0x18
    virtual void VF_0x1C(); // at 0x1C
    virtual void VF_0x20(); // at 0x20
    virtual void VF_0x24(); // at 0x24
    virtual void VF_0x28(); // at 0x28
    virtual void VF_0x2C(); // at 0x2C
    virtual void VF_0x30(); // at 0x30
    virtual void VF_0x34(); // at 0x34
    virtual void VF_0x38(); // at 0x38
    virtual void VF_0x3C(); // at 0x3C
    virtual void VF_0x40(); // at 0x40
    virtual void VF_0x44(); // at 0x44
    virtual void VF_0x48(); // at 0x48
    virtual void VF_0x4C(); // at 0x4C
    virtual void VF_0x50(); // at 0x50
    virtual void VF_0x54(); // at 0x54
    virtual f32 VF_0x58(int arg0, int arg1); // at 0x58
};

/**
 * @brief Draws the player's trail when the current player is active
 *
 * @param pObj Object
 */
extern "C" void fn_802A2CB4(u8* pObj) {
    fn_8029F41C(*(void**)(pObj + 0x334));
    fn_80290580(*(void**)(pObj + 0x4EC));

    bool draw = false;
    bool near = false;
    bool active = false;
    u8* p = *(u8**)(pObj + 0x334);
    u32 mode = *(u16*)(p + 0x6C) + 0xFFFA;

    if ((u16)mode <= 5 && ((1 << mode) & 0x31) != 0) {
        active = true;
    }
    if (active) {
        bool ne = 0.0f != *(f32*)(p + 0x74);
        if (!ne) {
            near = true;
        }
    }
    if (near) {
        if (*(u8*)(pObj + 0x33D) != 0) {
            draw = true;
        }
    }

    if (!draw) {
        return;
    }

    for (s32 i = 0; i < 3; i++) {
        Vec vScale = {lbl_8038E658[i], lbl_8038E658[i], lbl_8038E658[i]};

        *(Vec*)(*(u8**)(pObj + 0x4E8) + i * 0x50 + 0x3C) = vScale;

        s32 idx = (i + 1) * 8;
        Vec pos = *(Vec*)(pObj + 0x35C + idx * 0xC);
        pos.y = (lbl_8038E658[i] - 1.0f) * fn_8029792C() + pos.y;
        *(Vec*)(*(u8**)(*(u8**)(pObj + 0x4E8) + i * 0x50 + 0x4C)) = pos;

        fn_802904BC(*(u8**)(pObj + 0x4E8) + i * 0x50);
        fn_802902CC(*(u8**)(pObj + 0x4E8) + i * 0x50);
    }

    Vec vScale2;
    vScale2.x = vScale2.y = vScale2.z = 3.5f;
    *(Vec*)(*(u8**)(pObj + 0x4EC) + 0x3C) = vScale2;

    Vec pos2 = *(Vec*)(pObj + 0x4DC);
    pos2.y = 6.0f * fn_8029792C() + pos2.y;
    *(Vec*)(*(u8**)(*(u8**)(pObj + 0x4EC) + 0x4C)) = pos2;

    fn_802904BC(*(u8**)(pObj + 0x4EC));
    fn_802902CC(*(u8**)(pObj + 0x4EC));

    Unk802A2CB4Obj* pSub = *(Unk802A2CB4Obj**)(*(u8**)(*(u8**)(pObj + 0x4EC) + 4) + 0x2C);
    if (pSub->VF_0x58(1, 0) == 0.0f) {
        fn_802B23BC();
        fn_80290DA4(lbl_804BF868);
    }
}

extern "C" void fn_8029F484(void* pObj);
extern "C" f32 fn_802A98D8();
extern "C" void fn_802A39E0(nw4r::math::VEC2* pOut, const Vec* pIn);
extern "C" int fn_802A3DE4(void* pObj, nw4r::math::VEC2* pA,
                           nw4r::math::VEC2* pB, int arg3, int arg4, int arg5);

/**
 * @brief Updates the player's trail points
 *
 * @param pObj Object
 */
extern "C" void fn_802A2F14(u8* pObj) {
    fn_8029F484(*(void**)(pObj + 0x334));

    if (*(u8*)(pObj + 0x33C) == 0) {
        return;
    }

    bool draw = false;
    bool near = false;
    bool active = false;
    u8* p = *(u8**)(pObj + 0x334);
    u32 mode = *(u16*)(p + 0x6C) + 0xFFFA;

    if ((u16)mode <= 5 && ((1 << mode) & 0x31) != 0) {
        active = true;
    }
    if (active) {
        bool ne = 0.0f != *(f32*)(p + 0x74);
        if (!ne) {
            near = true;
        }
    }
    if (near) {
        if (*(u8*)(pObj + 0x33D) != 0) {
            draw = true;
        }
    }

    if (!draw) {
        return;
    }

    f32 a = *(f32*)(p + 0x40);
    f32 b = *(f32*)(p + 0x44);
    f32 scale = fn_802A98D8() * 0.25f;
    scale *= 0.125f;
    f32 ofsX = a * scale;
    f32 ofsZ = b * scale;

    *(f32*)(pObj + 0x35C) = *(f32*)(p + 0x54);
    *(f32*)(pObj + 0x360) = *(f32*)(p + 0x58);
    *(f32*)(pObj + 0x364) = *(f32*)(p + 0x5C);

    for (s32 i = 1; i < 0x21; i++) {
        u8* q = pObj + 0x35C + (i - 1) * 0xC;

        *(f32*)(q + 0x0) += ofsX;
        *(f32*)(q + 0x8) += ofsZ;

        nw4r::math::VEC2 v3;
        nw4r::math::VEC2 v2;
        fn_802A39E0(&v2, (Vec*)(q + 0xC));

        if (fn_802A3DE4(lbl_804BF908, &v2, &v3, 0, 0, 0) != 0) {
            *(f32*)(q + 0x10) = v3.y + fn_8029792C();
        } else {
            *(f32*)(q + 0x10) = *(f32*)(q + 0x4);
        }

    }
}

extern "C" void* __nw__FUl(u32 size);
extern "C" void* __nwa__FUl(u32 size);
extern "C" void __construct_array(void* pArray, void* pCtor, void* pDtor,
                                  u32 elemSize, u32 count);
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                      u32 elemSize, u32 count);
extern "C" void fn_802A0CB8();
extern "C" void fn_8029AF9C();
extern "C" void fn_802A0B9C(void* pEntry, s32 index);
extern "C" void fn_802B25D0();
extern "C" void* fn_80290A48(void* pObj);
extern "C" void fn_80290AE4();
extern "C" s32 fn_801F9410(void* pMgr);
extern "C" u8 lbl_803C7DD0[];
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(void* pObj);

/**
 * @brief Creates the player manager singleton
 */
extern "C" void fn_802A344C() {
    u8* p = (u8*)__nw__FUl(0x4F8);

    if (p != NULL) {
        __ct__15RP_DEBUG_STUB_1Fv(p);
        *(u32**)p = (u32*)lbl_803C7DD0;

        __construct_array(p + 4, (void*)fn_802A0CB8, (void*)fn_802A20EC, 0xCC,
                          4);
        __construct_array(p + 0x35C, (void*)fn_8029AF9C, (void*)fn_8029047C,
                          0xC, 0x21);

        s32 i = 0;
        u32 ofs = 0;
        for (; i < 4; i++) {
            fn_802A0B9C(p + ofs + 4, i);
            ofs += 0xCC;
        }

        fn_802B25D0();

        *(void**)(p + 0x4E8) =
            __construct_new_array(__nwa__FUl(0x100), (void*)fn_80290A48,
                                  (void*)fn_80290AE4, 0x50, 3);

        void* q = __nw__FUl(0x50);
        if (q != NULL) {
            q = fn_80290A48(q);
        }
        *(void**)(p + 0x4EC) = q;

        *(s32*)(p + 0x338) = fn_801F9410(lbl_804BF740);
    }

    lbl_804BF8D0 = p;
}
