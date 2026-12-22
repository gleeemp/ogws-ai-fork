// Behaviour-equivalent tier: the tennis scene's per-frame manager update.
// Clean C from the disassembly; the harness decides, the build does not link it.
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80235CD0.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023EF24.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023F968.h>
#include <types.h>

/**
 * @brief Scene root at context + 0x18, as this function reads it
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. The
 * four sound actors at 0x1E8 are the objects fn_8023EF1C writes, and
 * fn_802209F4 walks the same object.
 */
class TnsSceneRoot {
public:
    char unk00[0x1E8];           // at 0x0
    Unk8023EF24* mppActor[4];    // at 0x1E8
};

/**
 * @brief Tennis scene context at lbl_804BF768, as this function reads it
 *
 * TODO(fork): placeholder view; the 0x14 node and the 0x30 widget are the
 * headers' Unk803C4658 and Unk803C4B30, the 0x24 object is the manager the
 * scene functions take, and 0x18 is the root above.
 */
class TnsSceneContext {
public:
    char unk00[0x14];       // at 0x0
    Unk803C4658* mpNode;    // at 0x14
    TnsSceneRoot* mpRoot;   // at 0x18
    char unk1C[0x8];        // at 0x1C
    void* mpMgr;            // at 0x24
    char unk28[0x8];        // at 0x28
    Unk803C4B30* mpWidget;  // at 0x30
};

extern "C" TnsSceneContext* lbl_804BF768;   // tennis scene context
extern "C" Unk80235CD0System* lbl_804BF730; // Sports Pack system

extern "C" u8 lbl_804C2B5C;
extern "C" u8 lbl_804C2B5D;
extern "C" u8 lbl_804C2B5E;
extern "C" u8 lbl_804C2B5F;

extern "C" bool fn_802341BC(void* pObject, s32 id);
extern "C" int fn_80234204(void* pObject, s32 id, s32 value);
extern "C" void fn_80234128(void* pObject, s32 id);
extern "C" void fn_802321A0(void* pObject, s32 value);
extern "C" bool fn_802340D4(void* pObject);
extern "C" void fn_80244198(void* pObject);
extern "C" void fn_80228798(void* pObject);
extern "C" void fn_80231E30(void* pObject, s32 value);
extern "C" void fn_802287E4(void* pObject, s32 value, s32 flag);
extern "C" void fn_802209F4(TnsSceneRoot* pObject, u32 mask);
extern "C" void fn_801F5634(void* pObject, int a, int b, void* pColor);

extern "C" void fn_80237CB0(void) {
    TnsSceneContext* pCtx = lbl_804BF768;
    void* pMgr = pCtx->mpMgr;
    TnsSceneRoot* pRoot = pCtx->mpRoot;
    void* pSound = pCtx->mpWidget->mUnk18;

    if (fn_802341BC(pMgr, 0x187)) {
        void* pCursor = lbl_804BF730->mpUnk6C;
        u8 color[4];

        color[0] = lbl_804C2B5C;
        color[1] = lbl_804C2B5D;
        color[2] = lbl_804C2B5E;
        color[3] = lbl_804C2B5F;
        fn_801F5634(pCursor, 7, 1, color);
    }

    if (fn_80234204(pMgr, 0x188, 1) != 0) {
        return;
    }

    if (fn_802341BC(pMgr, 0x195)) {
        fn_802321A0(pCtx->mpNode, 0);

        for (s32 i = 3; i >= 0; i--) {
            pRoot->mppActor[i]->mState = 1;
        }
    }

    if (fn_80234204(pMgr, 0x197, 0x1E) != 0) {
        return;
    }

    if (fn_802341BC(pMgr, 0x1A8)) {
        fn_80244198(pSound);

        s32 id = fn_802340D4(pMgr);
        if (id != 0) {
            fn_80228798(pCtx->mpNode->mpUnk18);
            fn_80228798(pCtx->mpNode->mpUnk1C);
        }
        fn_80231E30(pCtx->mpNode, id);
    }

    if (pCtx->mpNode->mUnk20 != 0) {
        if (fn_80234204(pMgr, 0x1AB, 0) != 0) {
            return;
        }
    }

    if (fn_802341BC(pMgr, 0x1C0)) {
        RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x30);

        fn_802287E4(pCtx->mpNode->mpUnk18, 0, 1);
        fn_802287E4(pCtx->mpNode->mpUnk1C, 0, 1);

        pCtx->mpNode->mpUnk18->mpActor->mUnk74 |= 2;
        pCtx->mpNode->mpUnk1C->mpActor->mUnk74 |= 2;

        fn_802209F4(pRoot, 4);
        fn_80234128(pMgr, 6);
    }
}
