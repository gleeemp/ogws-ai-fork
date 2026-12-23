#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802385EC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022C4A4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80233BF4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>

/**
 * @brief Object whose mode word fn_80238920 updates
 */
struct Unk80238920Arg {
    char unk00[0xBC]; // at 0x0
    s32 unkBC;        // at 0xBC
};

/**
 * @brief Object at lbl_804BF730, as seen by this unit
 *
 * TODO(fork): placeholder; RPSports_801EE354 keeps the same object as
 * Unk801EE354 and forwards the pointer at 0x94 of it.
 */
struct Unk804BF730 {
    char unk00[0x6C]; // at 0x0
    void* mpUnk6C;    // at 0x6C
    void* mpUnk70;    // at 0x70
};

extern Unk804BF768* lbl_804BF768;
extern Unk804BF730* lbl_804BF730;

// Declarations of functions defined in other units
extern "C" void fn_80216EA8(void* pObj);
extern "C" s32 fn_80234204(void* pObj, s32 code, s32 arg);
extern "C" s32 fn_802341BC(void* pObj, s32 code);
extern "C" void fn_80234128(void* pObj, s32 code);
extern "C" s32 fn_80234160(void* pObj, s32 code);
extern "C" void fn_80234130(void* pObj, s32 code, s32 arg, void* pArg);
extern "C" void fn_801F8750(void* pObj);
extern "C" s32 fn_801F8748(void* pObj);
extern "C" void fn_801F8890(void* pObj, s32 arg);
extern "C" void fn_801EE838(void* pObj);
extern "C" void fn_80246F80(void* pObj);
extern "C" void fn_80246F90(void* pObj);
extern "C" void fn_802474E4(void* pObj);
extern "C" void fn_802474F4(void* pObj);
extern "C" void fn_80246EEC(void* pObj, void* pArg);
extern "C" void fn_80247450(void* pObj, void* pArg);
extern "C" void* fn_8022C5C0(void* pObj);
extern "C" void fn_80240FE0(void* pObj);
extern "C" void fn_80241044(void* pObj, void* pArg, s32 arg);
extern "C" void fn_80206AE8(void* pObj, void* pArg);
extern "C" void fn_80206A10(void* pObj, s32 arg, void* pArg);
extern "C" void fn_80206A30(void* pObj, s32 arg);
extern "C" void fn_801F9150(void* p1, void* p2, void* p3);
extern "C" void fn_80232A20(void* pObj);
extern "C" void fn_80240074(void* pObj);
extern "C" void fn_802287E4(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_80216DB8(void* pObj);
extern "C" void fn_802209F4(void* pObj, s32 arg);
extern "C" void fn_801F5634(void* pObj, s32 arg1, s32 arg2, u8* pArg,
                            u8 a, u8 b, u8 c);
extern "C" void fn_801E746C(void* pObj, u16 value);
extern "C" void fn_801E7440(void* pObj);
extern "C" void fn_80216B98(void* pObj, void* pArg, s32 arg, s32 arg2);
extern "C" void fn_80216C9C(void* pObj, void* pArg, s32 arg);
extern "C" void fn_8023C74C(void* pObj);
extern "C" void fn_8023C760(void* pObj);

// Declarations of data defined in other units
extern "C" u8 lbl_803C48D0[];
extern Unk802356E4At770* lbl_804BF770;
extern void* lbl_804BF740;
extern void* lbl_804BF708;
extern u8 lbl_804C2B90;
extern u8 lbl_804C2B91;
extern u8 lbl_804C2B92;
extern u8 lbl_804C2B93;
extern f32 lbl_804C2B94;
extern f32 lbl_804C2B98;
extern f32 lbl_804C2B9C;

/**
 * @brief Chained objects reached through the context's pointer at 0x18
 */
struct Unk80238D2CChainC {
    char unk00[0x4]; // at 0x0
    void* mpUnk04;   // at 0x4
};

struct Unk80238D2CChainB {
    char unk00[0x38];             // at 0x0
    Unk80238D2CChainC* mpUnk38;   // at 0x38
};

struct Unk80238D2CChainA {
    char unk00[0x4];             // at 0x0
    Unk80238D2CChainB* mpUnk04;  // at 0x4
};

/**
 * @brief Object returned by fn_8022C5C0
 *
 * TODO(fork): placeholder; only the word at 0x1C4 is read here.
 */
struct Unk80238D2CRes {
    char unk000[0x1C4]; // at 0x0
    s32 mUnk1C4;        // at 0x1C4
};

/**
 * @brief Object the manager below points at with 0x188, while the match runs
 */
struct Unk80238D2COther {
    char unk00[0x4];  // at 0x0
    s32 mUnk04;       // at 0x4 (match state: 1 or 3)
    char unk08[0x38 - 0x8]; // at 0x8
    void* mpUnk38;    // at 0x38
    void* mpUnk3C;    // at 0x3C
};

/**
 * @brief Event manager the context holds at 0x24
 */
struct Unk80238D2CMgr {
    char unk000[0x188]; // at 0x0
    void* mpUnk188;     // at 0x188
};

/**
 * @brief Pair of objects reached through the context's pointers at 0x14 and
 *        0x28
 */
struct Unk80238A18At50 {
    char unk00[0x50];                // at 0x0
    struct Unk80238A18At50b* mpUnk50; // at 0x50
};

struct Unk80238A18At50b {
    char unk00[0x70]; // at 0x0
    s32 mUnk70;       // at 0x70
};

struct Unk80238A18At14 {
    char unk00[0x18];               // at 0x0
    Unk80238A18At50* mpUnk18;       // at 0x18
};

struct Unk80238A18At30 {
    char unk00[0x18]; // at 0x0
    s32 mUnk18;       // at 0x18
};

struct Unk80238A18At28 {
    char unk00[0x30]; // at 0x0
    Unk80238A18At30* mpUnk30; // at 0x30
    char unk34[0x44 - 0x34]; // at 0x34
    void* mpUnk44;    // at 0x44
};

/**
 * @brief Object the manager points at with 0x188, as fn_80238A18 sees it
 *
 * TODO(fork): the word at 0x3C is a count that this function compares with
 * zero, while fn_80238D2C passes it on as a pointer: the two units read
 * different objects through 0x188, so both views stand until one is proven.
 */
struct Unk80238A18Other {
    char unk00[0x3C]; // at 0x0
    s32 mUnk3C;       // at 0x3C
    char unk40[0x48 - 0x40]; // at 0x40
    f32 mUnk48;       // at 0x48
};

/**
 * @brief Updates the match's sound and marker state
 */
// TODO(fork): 99.49% registers: pCtx/p770 sit in r31/r28 where retail has r28/r31; the rest matches.
extern "C" void fn_80238E78(void) {
    Unk804BF768* pCtx = lbl_804BF768;
    Unk80238D2CMgr* pMgr = (Unk80238D2CMgr*)pCtx->mpUnk24;
    Unk80238D2COther* pOther = (Unk80238D2COther*)pMgr->mpUnk188;
    Unk80238D2CChainA* pChain = (Unk80238D2CChainA*)pCtx->mpUnk18;
    Unk802356E4At770* p770 = lbl_804BF770;

    if (fn_802341BC(pMgr, 0x88) != 0) {
        fn_801F8890(lbl_804BF730->mpUnk70, 0x44);
    }

    if (fn_80234160(lbl_804BF768->mpUnk24, 0x8B) != 0) {
        s32 ret = fn_801F8748(lbl_804BF730->mpUnk70);

        if (ret != 0) {
            return;
        }

        fn_80234130(lbl_804BF768->mpUnk24, 0x8B, ret, lbl_804BF768);
    }

    if (fn_802341BC(lbl_804BF768->mpUnk24, 0xA0) != 0) {
        if (p770->mUnk1C != 0) {
            fn_802474F4(((Unk80233BF4Sub*)pCtx->mpUnk30)->mpUnk20);
            fn_80247450(((Unk80233BF4Sub*)pCtx->mpUnk30)->mpUnk20,
                        pOther->mpUnk3C);
        } else {
            fn_80246F90(((Unk80233BF4Sub*)pCtx->mpUnk30)->mpUnk1C);
        }
    }

    if (fn_802341BC(lbl_804BF768->mpUnk24, 0xAC) != 0) {
        fn_80216DB8(pOther);
        fn_802209F4(pChain, 4);
        fn_80234128(lbl_804BF768->mpUnk24, 0x1A);
    }
}

/**
 * @brief Updates the match's player and sound state
 */
// TODO(fork): 98.92% registers: instruction stream matches retail; pCtx/pOther/p8 sit in r31/r30/r29 where
// retail has r29/r31/r30, and three declaration orders did not break the allocator's tie.
extern "C" void fn_80238D2C(void) {
    u8 sp8[0x20];
    Unk804BF768* pCtx = lbl_804BF768;
    Unk80233BF4Sub* pSub = (Unk80233BF4Sub*)pCtx->mpUnk30;
    Unk80238D2COther* pOther =
        (Unk80238D2COther*)((Unk80238D2CMgr*)pCtx->mpUnk24)->mpUnk188;
    void* p8 = pSub->mpUnk08;

    if (pSub->mpUnk1C != 0) {
        fn_80246EEC(pSub->mpUnk1C, pOther->mpUnk38);
    }

    if (((Unk80233BF4Sub*)pCtx->mpUnk30)->mpUnk20 != 0) {
        fn_80247450(((Unk80233BF4Sub*)pCtx->mpUnk30)->mpUnk20, pOther->mpUnk3C);
    }

    if (pOther->mUnk04 == 1) {
        Unk80238D2CRes* pRes = (Unk80238D2CRes*)fn_8022C5C0(pCtx->mpUnk1C);

        if (pRes != NULL && pRes->mUnk1C4 == 1) {
            fn_80240FE0(p8);
        } else {
            fn_80241044(p8, ((Unk80238D2CChainA*)lbl_804BF768->mpUnk18)->mpUnk04,
                        0);
        }
    }

    if (pOther->mUnk04 == 3) {
        fn_80240FE0(p8);

        if (lbl_804BF770->mUnk1C != 0) {
            fn_80234128(lbl_804BF768->mpUnk24, 0x1C);
        } else {
            Unk80238D2CChainC* pChain =
                ((Unk80238D2CChainA*)pCtx->mpUnk18)->mpUnk04->mpUnk38;
            void* p4 = pChain->mpUnk04;

            fn_80206AE8(sp8, pChain);
            fn_80206A10(sp8, 0, pOther->mpUnk38);
            fn_801F9150(lbl_804BF740, sp8, p4);
            fn_80234128(lbl_804BF768->mpUnk24, 0x1B);
            fn_80206A30(sp8, -1);
        }
    }
}

/**
 * @brief Reacts to scene events: plays sounds and finishes the match
 */
extern "C" void fn_80238C50(void) {
    Unk804BF768* pCtx = lbl_804BF768;

    if (fn_80234204(lbl_804BF768->mpUnk24, 0xFC, 0x3C) == 0) {
        if (fn_802341BC(lbl_804BF768->mpUnk24, 0x106) != 0) {
            fn_801F8750(lbl_804BF730->mpUnk70);

            RPSndAudioMgr::instance()->stopStream(5);
        }

        if (fn_80234204(lbl_804BF768->mpUnk24, 0x109, 0xB4) == 0) {
            if (fn_802341BC(lbl_804BF768->mpUnk24, 0x116) != 0) {
                fn_80246F80(((Unk80233BF4Sub*)pCtx->mpUnk30)->mpUnk1C);
                fn_801EE838(lbl_804BF730);
                pCtx->mUnk10 = 1;
            }
        }
    }
}

/**
 * @brief Reacts to scene events: sound effects, player state and the timer
 */
extern "C" void fn_80238A18(void) {
    Unk804BF768* pCtx = lbl_804BF768;
    Unk80238A18Other* pOther =
        (Unk80238A18Other*)((Unk80238D2CMgr*)lbl_804BF768->mpUnk24)->mpUnk188;

    if (pOther->mUnk3C > 0) {
        if (fn_80234204(lbl_804BF768->mpUnk24, 0x129, 0x78) == 0) {
            if (fn_802341BC(lbl_804BF768->mpUnk24, 0x12F) != 0) {
                u8 sp8[4];
                sp8[0] = lbl_804C2B90;
                sp8[1] = lbl_804C2B91;
                sp8[2] = lbl_804C2B92;
                sp8[3] = lbl_804C2B93;
                fn_801F5634(lbl_804BF730->mpUnk6C, 7, 0, sp8, lbl_804C2B92,
                            lbl_804C2B91, lbl_804C2B90);
            }
            if (fn_80234204(lbl_804BF768->mpUnk24, 0x130, 1) == 0) {
                fn_80216DB8(pOther);
                fn_80232A20(((Unk80238A18At28*)pCtx->mpUnk28)->mpUnk30);
                fn_80232A20(((Unk80238A18At28*)pCtx->mpUnk28)->mpUnk44);
                fn_80240074(((Unk80233BF4Sub*)pCtx->mpUnk30)->mpUnk08);
                fn_80240074(((Unk80233BF4Sub*)pCtx->mpUnk30)->mpUnk0C);
                fn_802287E4(((Unk80238A18At14*)pCtx->mpUnk14)->mpUnk18, 0, 0);
                ((Unk80238A18At14*)pCtx->mpUnk14)->mpUnk18->mpUnk50->mUnk70 = 0;
                fn_80234128(lbl_804BF768->mpUnk24, 0x1A);
            }
        }
    } else if (fn_80234204(lbl_804BF768->mpUnk24, 0x14B, 0x3C) == 0) {
        if (fn_802341BC(lbl_804BF768->mpUnk24, 0x155) != 0) {
            fn_801F8750(lbl_804BF730->mpUnk70);

            RPSndAudioMgr::instance()->stopStream(5);
        }
        if (fn_80234204(lbl_804BF768->mpUnk24, 0x15A, 0xB4) == 0) {
            if (fn_802341BC(lbl_804BF768->mpUnk24, 0x161) != 0) {
                fn_802474E4(((Unk80233BF4Sub*)pCtx->mpUnk30)->mpUnk20);
            }

            f32 value = pOther->mUnk48 * lbl_804C2B94;
            void* pSingleton = lbl_804BF708;
            s32 rounded;

            if (value >= lbl_804C2B9C) {
                rounded = (s32)(value + lbl_804C2B98);
            } else {
                rounded = (s32)(value - lbl_804C2B98);
            }

            fn_801E746C(pSingleton, (u16)rounded);
            fn_801E7440(pSingleton);
        }
    }
}

/**
 * @brief Destructor
 */
Unk803C48D0::~Unk803C48D0() {}

/**
 * @brief Constructs the object and installs its vtable
 *
 * TODO(fork): kept as a free function: the base constructor it runs is
 * fn_80216EA8, an unnamed symbol several units call by number, so the class's
 * own constructor would not emit that call.
 */
extern "C" Unk803C48D0* fn_80238980(Unk803C48D0* pSelf) {
    fn_80216EA8(pSelf);
    *(void***)pSelf = (void**)lbl_803C48D0;

    return pSelf;
}

/**
 * @brief Clears the match's counters
 */
extern "C" void fn_8023895C(Unk803C48D0* pSelf) {
    pSelf->mUnk38 = 0;
    pSelf->mUnk3C = 10;
    pSelf->mUnk40 = 0;
    pSelf->mUnk44 = 0;
    pSelf->mUnk48 = 0.0f;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80238958(void) {}

/**
 * @brief Resets the match to its starting state
 */
extern "C" void fn_80238944(Unk803C48D0* pSelf) {
    pSelf->mState = 1;
    pSelf->mUnk10 = 0;
}

/**
 * @brief Leaves the match in state 2, or does nothing in state 1
 *
 * @param pArg Object whose mode word changes
 * @param mode Event that fired
 */
extern "C" void fn_80238920(Unk803C48D0* pSelf, Unk80238920Arg* pArg,
                            int mode) {
    switch (mode) {
    case 0:
        pArg->unkBC = 2;
        pSelf->mState = 2;
        break;
    case 1:
        break;
    }
}

/**
 * @brief Updates the training result state on the given event
 *
 * @param pSelf Match object
 * @param pArg Player slot object
 * @param event Event that fired
 */
extern "C" void fn_802385EC(Unk803C48D0* pSelf, Unk8022C708Obj* pArg,
                            s32 event) {
    if (pSelf->mState == 3) {
        return;
    }
    if (pArg->mUnk1C4 == 4) {
        return;
    }

    switch (event) {
    case 2:
        if (pSelf->mState != 2) {
            break;
        }
        fn_80216C9C(pSelf, pArg, 6);
        if (pArg->mUnk10 > 0.0f) {
            fn_80216B98(pSelf, pArg, 2, 0xA0);
        }
        break;
    case 5:
        if (pSelf->mState == 2 && pArg->mUnk10 < 0.0f) {
            fn_80216C9C(pSelf, pArg, 6);
        }
        break;
    case 6:
        if (pSelf->mState != 3) {
            pSelf->mState = 3;
            RPSndAudioMgr::instance()->startSystemSe(0x3Fu);
            fn_8023C74C(((Unk80238A18At28*)lbl_804BF768->mpUnk28)->mpUnk44);
            ((Unk80238A18At28*)lbl_804BF768->mpUnk28)->mpUnk30->mUnk18 = 1;
            pSelf->mUnk40++;
            pSelf->mUnk44++;
            if (lbl_804BF770->mUnk1C == 0) {
                RPSndAudioMgr::instance()->startSystemSe(
                    "SE_TR_Common_Sports_Training_NotGood");
            }
        }
        break;
    case 11:
        if (lbl_804BF770->mUnk1C != 0) {
            if (pSelf->mState == 3) {
                break;
            }
            pSelf->mUnk38++;
            s32 count = pSelf->mUnk40 + 1;
            f32 scale = 0.1f;
            f32 base = 0.9f;
            base *= base;
            if (count > 2) {
                if (count >= 9) {
                    scale = 0.1f * base;
                } else {
                    s32 remaining = 9 - count;
                    scale = 0.1f *
                            (base + ((1.0f - base) * (f32)remaining) / 7.0f);
                }
            }

            f32 rate = pArg->mUnk1D8 / 0.5f;
            if (rate > 1.0f) {
                rate = 1.0f;
            }

            pSelf->mUnk40 = 0;
            pSelf->mUnk48 += scale * rate;
            pSelf->mUnk3C--;
            if (pSelf->mUnk3C <= 0) {
                f32 fade = (f32)(10 - pSelf->mUnk44) / 10.0f;
                if (fade < 0.0f) {
                    fade = 0.0f;
                }
                pSelf->mUnk3C = 0;
                pSelf->mState = 3;
                pSelf->mUnk48 *= fade * fade;
                break;
            }
        } else {
            pSelf->mUnk38++;
            if (pSelf->mUnk38 > 999) {
                pSelf->mUnk38 = 999;
            }
        }
        fn_8023C760(((Unk80238A18At28*)lbl_804BF768->mpUnk28)->mpUnk44);
        break;
    case 12:
        pSelf->mUnk40++;
        break;
    default:
        break;
    }
}
