// Behaviour-equivalent tier: the tennis match's per-frame match-state update.
// While the match timer runs it handles the countdown events, updates the
// players and scene, and signals the event manager. Otherwise it handles the
// end-of-match events, stops the stream sound, and passes the timer value to
// the static memory manager.
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802385EC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80233BF4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023E50C.h>

/**
 * @brief Pair of objects reached through the context's pointers at 0x14 and
 *        0x28
 */
struct Unk80238A18At50 {
    char unk00[0x50];                 // at 0x0
    struct Unk80238A18At50b* mpUnk50; // at 0x50
};

struct Unk80238A18At50b {
    char unk00[0x70]; // at 0x0
    s32 mUnk70;       // at 0x70
};

struct Unk80238A18At14 {
    char unk00[0x18];         // at 0x0
    Unk80238A18At50* mpUnk18; // at 0x18
};

struct Unk80238A18At28 {
    char unk00[0x30];         // at 0x0
    void* mpUnk30;            // at 0x30
    char unk34[0x44 - 0x34];  // at 0x34
    void* mpUnk44;            // at 0x44
};

/**
 * @brief Object the manager points at with 0x188, as fn_80238A18 sees it
 */
struct Unk80238A18Other {
    char unk00[0x3C];        // at 0x0
    s32 mUnk3C;              // at 0x3C
    char unk40[0x48 - 0x40]; // at 0x40
    f32 mUnk48;              // at 0x48
};

/**
 * @brief Event manager the context holds at 0x24
 */
struct Unk80238D2CMgr {
    char unk000[0x188]; // at 0x0
    void* mpUnk188;     // at 0x188
};

/**
 * @brief Object at lbl_804BF730, as RPTns_802385EC.cpp sees it
 */
struct Unk804BF730 {
    char unk00[0x6C]; // at 0x0
    void* mpUnk6C;    // at 0x6C
    void* mpUnk70;    // at 0x70
};

extern Unk804BF768* lbl_804BF768;
extern Unk804BF730* lbl_804BF730;
extern void* lbl_804BF708;
extern u8 lbl_804C2B90;
extern u8 lbl_804C2B91;
extern u8 lbl_804C2B92;
extern u8 lbl_804C2B93;
extern f32 lbl_804C2B94;
extern f32 lbl_804C2B98;
extern f32 lbl_804C2B9C;

extern "C" s32 fn_80234204(void* pObj, s32 code, s32 arg);
extern "C" s32 fn_802341BC(void* pObj, s32 code);
extern "C" void fn_80234128(void* pObj, s32 code);
extern "C" void fn_80216DB8(void* pObj);
extern "C" void fn_80232A20(void* pObj);
extern "C" void fn_80240074(void* pObj);
extern "C" void fn_802287E4(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_801F8750(void* pObj);
extern "C" void fn_802474E4(void* pObj);
extern "C" void fn_801F5634(void* pObj, s32 arg1, s32 arg2, u8* pArg,
                            u8 a, u8 b, u8 c);
extern "C" void fn_801E746C(void* pObj, u16 value);
extern "C" void fn_801E7440(void* pObj);

/**
 * @brief Reacts to the match's timer and end-of-match events
 */
extern "C" void fn_80238A18(void) {
    Unk804BF768* pCtx = lbl_804BF768;
    Unk80238D2CMgr* pMgr = (Unk80238D2CMgr*)pCtx->mpUnk24;
    Unk80238A18Other* pOther = (Unk80238A18Other*)pMgr->mpUnk188;
    Unk80238A18At28* pAt28 = (Unk80238A18At28*)pCtx->mpUnk28;
    Unk80238A18At14* pAt14 = (Unk80238A18At14*)pCtx->mpUnk14;
    Unk80233BF4Sub* pSub = (Unk80233BF4Sub*)pCtx->mpUnk30;

    if (pOther->mUnk3C > 0) {
        if (fn_80234204(pCtx->mpUnk24, 0x129, 0x78) == 0) {
            if (fn_802341BC(pCtx->mpUnk24, 0x12F) != 0) {
                u8 sp8[4];
                sp8[0] = lbl_804C2B90;
                sp8[1] = lbl_804C2B91;
                sp8[2] = lbl_804C2B92;
                sp8[3] = lbl_804C2B93;
                fn_801F5634(lbl_804BF730->mpUnk6C, 7, 0, sp8, lbl_804C2B92,
                            lbl_804C2B91, lbl_804C2B90);
            }

            if (fn_80234204(pCtx->mpUnk24, 0x130, 1) == 0) {
                fn_80216DB8(pOther);
                fn_80232A20(pAt28->mpUnk30);
                fn_80232A20(pAt28->mpUnk44);
                fn_80240074(pSub->mpUnk08);
                fn_80240074(pSub->mpUnk0C);
                fn_802287E4(pAt14->mpUnk18, 0, 0);
                pAt14->mpUnk18->mpUnk50->mUnk70 = 0;
                fn_80234128(pCtx->mpUnk24, 0x1A);
            }
        }
    } else if (fn_80234204(pCtx->mpUnk24, 0x14B, 0x3C) == 0) {
        if (fn_802341BC(pCtx->mpUnk24, 0x155) != 0) {
            fn_801F8750(lbl_804BF730->mpUnk70);
            RPSndAudioMgr::instance()->stopStream(5);
        }

        if (fn_80234204(pCtx->mpUnk24, 0x15A, 0xB4) == 0) {
            if (fn_802341BC(pCtx->mpUnk24, 0x161) != 0) {
                fn_802474E4(pSub->mpUnk20);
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
