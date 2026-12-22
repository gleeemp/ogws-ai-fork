// Behaviour-equivalent tier: updates the tennis match's player and sound state.
// It releases the scene's sound and marker objects, switches the player state
// for match state 1 or ends it for state 3, and either signals the event
// manager or hands the sound manager a fresh handle.
#include <Pack/RPSports/RPTnsScene/RPTns_802385EC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80233BF4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023E50C.h>

/**
 * @brief Chained objects reached through the context's pointer at 0x18
 */
struct Unk80238D2CChainC {
    char unk00[0x4]; // at 0x0
    void* mpUnk04;   // at 0x4
};

struct Unk80238D2CChainB {
    char unk00[0x38];           // at 0x0
    Unk80238D2CChainC* mpUnk38; // at 0x38
};

struct Unk80238D2CChainA {
    char unk00[0x4];            // at 0x0
    Unk80238D2CChainB* mpUnk04; // at 0x4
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
 * @brief Object the manager points at with 0x188, as RPTns_802385EC.cpp sees it
 */
struct Unk80238D2COther {
    char unk00[0x4];          // at 0x0
    s32 mUnk04;               // at 0x4 (match state: 1 or 3)
    char unk08[0x38 - 0x8];   // at 0x8
    void* mpUnk38;            // at 0x38
    void* mpUnk3C;            // at 0x3C
};

/**
 * @brief Event manager the context holds at 0x24
 */
struct Unk80238D2CMgr {
    char unk000[0x188]; // at 0x0
    Unk80238D2COther* mpUnk188; // at 0x188
};

extern Unk804BF768* lbl_804BF768;
extern Unk802356E4At770* lbl_804BF770;
extern void* lbl_804BF740;

extern "C" s32 fn_8022C5C0(void* pObj);
extern "C" void fn_80246EEC(void* pObj, void* pArg);
extern "C" void fn_80247450(void* pObj, void* pArg);
extern "C" void fn_80240FE0(void* pObj);
extern "C" void fn_80241044(void* pObj, void* pArg, s32 arg);
extern "C" void fn_80234128(void* pObj, s32 code);
extern "C" void fn_80206AE8(void* pObj, void* pArg);
extern "C" void fn_80206A10(void* pObj, s32 arg, void* pArg);
extern "C" void fn_801F9150(void* p1, void* p2, void* p3);
extern "C" void fn_80206A30(void* pObj, s32 arg);

/**
 * @brief Updates the match's player and sound state
 */
extern "C" void fn_80238D2C(void) {
    u8 sp8[0x20];
    Unk804BF768* pCtx = lbl_804BF768;
    Unk80233BF4Sub* pSub = (Unk80233BF4Sub*)pCtx->mpUnk30;
    Unk80238D2CMgr* pMgr = (Unk80238D2CMgr*)pCtx->mpUnk24;
    Unk80238D2COther* pOther = pMgr->mpUnk188;
    Unk80238D2CChainA* pChain = (Unk80238D2CChainA*)pCtx->mpUnk18;
    void* p8 = pSub->mpUnk08;

    if (pSub->mpUnk1C != 0) {
        fn_80246EEC(pSub->mpUnk1C, pOther->mpUnk38);
    }

    if (pSub->mpUnk20 != 0) {
        fn_80247450(pSub->mpUnk20, pOther->mpUnk3C);
    }

    if (pOther->mUnk04 == 1) {
        Unk80238D2CRes* pRes = (Unk80238D2CRes*)fn_8022C5C0(pCtx->mpUnk1C);

        if (pRes != NULL && pRes->mUnk1C4 == 1) {
            fn_80240FE0(p8);
        } else {
            fn_80241044(p8, pChain->mpUnk04, 0);
        }
    }

    if (pOther->mUnk04 == 3) {
        fn_80240FE0(p8);

        if (lbl_804BF770->mUnk1C != 0) {
            fn_80234128(lbl_804BF768->mpUnk24, 0x1C);
        } else {
            Unk80238D2CChainC* pHandle = pChain->mpUnk04->mpUnk38;
            void* p4 = pHandle->mpUnk04;

            fn_80206AE8(sp8, pHandle);
            fn_80206A10(sp8, 0, pOther->mpUnk38);
            fn_801F9150(lbl_804BF740, sp8, p4);
            fn_80234128(lbl_804BF768->mpUnk24, 0x1B);
            fn_80206A30(sp8, -1);
        }
    }
}
