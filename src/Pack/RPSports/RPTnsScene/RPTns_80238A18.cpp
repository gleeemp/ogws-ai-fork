#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802385EC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022C4A4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80233BF4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80234488.h>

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
extern Unk802356E4At770* lbl_804BF770;
extern void* lbl_804BF740;
extern void* lbl_804BF708;
extern u8 lbl_804C2B90;
extern u8 lbl_804C2B91;
extern u8 lbl_804C2B92;
extern u8 lbl_804C2B93;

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
// TODO(fork): 99.49% registers: only the two global-pointer temporaries differ, pCtx/p770 in
// r31/r28 where retail keeps them in r28/r31. Declaration order, const and reference forms and
// differing unit flags all leave that one swap; the const-reference and accessor forms that put
// p770 in r31 rotate the other three locals instead. The colouring trace shows pCtx's load
// temporary always taking the top register; the one shape that reaches 100% fetches pCtx, pOther,
// pChain and p770 through four calls with p770's first, which invents three single-use accessors
// that nothing in the binary or the headers supports, so it is not kept (an earlier attempt).
void Unk803C4920::unk0C() {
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

// fabricated: inline getter hypotheses for the sound pointers
static inline Unk804BF768* GetCtx() { return lbl_804BF768; }
static inline Unk80238D2COther* GetOther(Unk804BF768* pCtx) { return (Unk80238D2COther*)((Unk80238D2CMgr*)pCtx->mpUnk24)->mpUnk188; }
static inline void* GetP8(Unk80233BF4Sub* pSub) { return pSub->mpUnk08; }
static inline void* GetP4(Unk80238D2CChainC* pChain) { return pChain->mpUnk04; }

/**
 * @brief Updates the match's player and sound state
 */
void Unk803C4910::unk0C() {
    u8 sp8[0x20];
    Unk804BF768* pCtx = GetCtx();
    Unk80233BF4Sub* pSub = (Unk80233BF4Sub*)pCtx->mpUnk30;
    Unk80238D2COther* pOther = GetOther(pCtx);
    void* p8 = GetP8(pSub);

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
            void* p4 = GetP4(pChain);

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
void Unk803C4900::unk0C() {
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
void Unk803C48F0::unk0C() {
    Unk804BF768* pCtx = lbl_804BF768;
    Unk80238A18Other* pOther =
        (Unk80238A18Other*)((Unk80238D2CMgr*)lbl_804BF768->mpUnk24)->mpUnk188;

    if (pOther->mUnk3C > 0) {
        if (fn_80234204(lbl_804BF768->mpUnk24, 0x129, 0x78) == 0) {
            if (fn_802341BC(lbl_804BF768->mpUnk24, 0x12F) != 0) {
                void* p6C = lbl_804BF730->mpUnk6C;
                u8 sp8[4];
                sp8[0] = lbl_804C2B90;
                sp8[1] = lbl_804C2B91;
                sp8[2] = lbl_804C2B92;
                sp8[3] = lbl_804C2B93;
                fn_801F5634(p6C, 7, 0, sp8, lbl_804C2B92,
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

            f32 raw = pOther->mUnk48;
            f32 value = raw * 1000.0f;
            void* pSingleton = lbl_804BF708;
            s32 rounded;

            if (value >= 0.0f) {
                rounded = (s32)(value + 0.5f);
            } else {
                rounded = (s32)(value - 0.5f);
            }

            fn_801E746C(pSingleton, (u16)rounded);
            fn_801E7440(pSingleton);
        }
    }
}
