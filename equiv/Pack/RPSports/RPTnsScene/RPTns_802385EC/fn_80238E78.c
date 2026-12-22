// Behaviour-equivalent tier: the tennis match's per-frame sound and event handling.
// It reacts to four events the match manager reports (0x88, 0x8B, 0xA0, 0xAC):
// a sound effect, a marker the sound manager has to accept, the players' and the
// scene's animation state, and the match object's own reset.
#include <Pack/RPSports/RPTnsScene/RPTns_802385EC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80233BF4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023E50C.h>

/**
 * @brief Object the manager points at with 0x188, as RPTns_802385EC.cpp sees it
 */
struct Unk80238D2COther {
    char unk00[0x4];        // at 0x0
    s32 mUnk04;             // at 0x4 (match state: 1 or 3)
    char unk08[0x38 - 0x8]; // at 0x8
    void* mpUnk38;          // at 0x38
    void* mpUnk3C;          // at 0x3C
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
extern Unk802356E4At770* lbl_804BF770;
extern Unk804BF730* lbl_804BF730;

extern "C" s32 fn_802341BC(void* pObj, s32 code);
extern "C" s32 fn_80234160(void* pObj, s32 code);
extern "C" void fn_80234130(void* pObj, s32 code, s32 arg, void* pArg);
extern "C" void fn_80234128(void* pObj, s32 code);
extern "C" s32 fn_801F8748(void* pObj);
extern "C" void fn_801F8890(void* pObj, s32 arg);
extern "C" void fn_80246F90(void* pObj);
extern "C" void fn_802474F4(void* pObj);
extern "C" void fn_80247450(void* pObj, void* pArg);
extern "C" void fn_80216DB8(void* pObj);
extern "C" void fn_802209F4(void* pObj, s32 arg);

/**
 * @brief Reacts to the match manager's events with sound and state changes
 */
extern "C" void fn_80238E78(void) {
    Unk804BF768* pCtx = lbl_804BF768;
    Unk80238D2CMgr* pMgr = (Unk80238D2CMgr*)pCtx->mpUnk24;
    Unk80238D2COther* pOther = (Unk80238D2COther*)pMgr->mpUnk188;
    void* pChain = pCtx->mpUnk18;
    Unk802356E4At770* p770 = lbl_804BF770;
    Unk80233BF4Sub* pSub = (Unk80233BF4Sub*)pCtx->mpUnk30;

    if (fn_802341BC(pMgr, 0x88) != 0) {
        fn_801F8890(lbl_804BF730->mpUnk70, 0x44);
    }

    if (fn_80234160(pMgr, 0x8B) != 0) {
        s32 result = fn_801F8748(lbl_804BF730->mpUnk70);

        if (result != 0) {
            return;
        }

        fn_80234130(pMgr, 0x8B, result, pCtx);
    }

    if (fn_802341BC(pMgr, 0xA0) != 0) {
        if (p770->mUnk1C != 0) {
            fn_802474F4(pSub->mpUnk20);
            fn_80247450(pSub->mpUnk20, pOther->mpUnk3C);
        } else {
            fn_80246F90(pSub->mpUnk1C);
        }
    }

    if (fn_802341BC(pMgr, 0xAC) != 0) {
        fn_80216DB8(pOther);
        fn_802209F4(pChain, 4);
        fn_80234128(pMgr, 0x1A);
    }
}
