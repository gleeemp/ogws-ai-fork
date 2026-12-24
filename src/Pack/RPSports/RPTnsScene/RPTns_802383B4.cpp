#include <Pack/types_pack.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80234488.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSystem/RPSysScene.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

// Extern Functions
extern "C" void fn_80231E30(void* pObj, s32 arg);
extern "C" void fn_802321A0(void* pObj, s32 arg);
extern "C" void fn_802287E4(void* pObj, s32 a, s32 b);
extern "C" void fn_80220C80(void* pObj, s32 a, s32 b, s32 c, s32 d);
extern "C" void fn_80220A2C(void* pObj, s32 arg);
extern "C" u32 OSGetTick(void);
extern "C" s32 fn_80233EE8(void* pObj, s32 a, s32 b);
extern "C" s32 fn_802341BC(void* pObj, s32 a);
extern "C" s32 fn_80234160(void* pObj, s32 a);
extern "C" s32 fn_80234204(void* pObj, s32 a, s32 b);
extern "C" void fn_80234130(void* pObj, s32 a, s32 b);
extern "C" void fn_80234128(void* pObj, s32 a);
extern "C" void fn_802441B8(void* pObj);
extern "C" void fn_802449D4(void* pObj, s32 arg);
extern "C" void fn_80220F40(void* pObj);

/**
 * @brief Object at lbl_804BF768->mpUnk14
 */
struct Unk802383B4At14 {
    char unk00[0x18]; // at 0x0
    void* mpUnk18;    // at 0x18
    void* mpUnk1C;    // at 0x1C
};

/**
 * @brief Object at lbl_804BF768->mpUnk30
 */
struct Unk802383B4At30 {
    char unk00[0x18]; // at 0x0
    void* mpUnk18;    // at 0x18
};

/**
 * @brief Scene context, as seen by this unit
 *
 * TODO(fork): placeholder; the same object is Unk804BF768 in the other
 * tennis units' headers (one layout, several copies while they are split).
 */
struct Unk802383B4Ctx {
    char unk00[0x14];         // at 0x0
    Unk802383B4At14* mpUnk14; // at 0x14
    void* mpUnk18;            // at 0x18
    char unk1C[0x24 - 0x1C];  // at 0x1C
    void* mpUnk24;            // at 0x24
    char unk28[0x30 - 0x28];  // at 0x28
    Unk802383B4At30* mpUnk30; // at 0x30
};

/**
 * @brief Object at lbl_804BF768->mpUnk30->mpUnk18
 */
struct Unk802383B4Scene {
    char unk000[0x2D0]; // at 0x0
    s32 mUnk2D0;        // at 0x2D0
    s32 mUnk2D4;        // at 0x2D4
};

// Extern Data
extern Unk802383B4Ctx* lbl_804BF768;
extern RPSysScene* lbl_804BF730;
extern u32 lbl_804A6000[];

/**
 * @brief Updates the tennis scene
 */
void Unk803C4888::unk0C() {
    Unk802383B4Ctx* pCtx = lbl_804BF768;
    Unk802383B4At30* p30 = pCtx->mpUnk30;
    void* p18 = pCtx->mpUnk18;
    Unk802383B4Scene* pScene = (Unk802383B4Scene*)p30->mpUnk18;

    if (fn_802341BC(pCtx->mpUnk24, 0x7B) != 0) {
        fn_80231E30(pCtx->mpUnk14, 0);
        fn_802321A0(pCtx->mpUnk14, 1);
        fn_802287E4(pCtx->mpUnk14->mpUnk18, 1, 1);
        fn_802287E4(pCtx->mpUnk14->mpUnk1C, 1, 1);

        for (s32 i = 3; i >= 0; i--) {
            s32 value = lbl_804A6000[i];
            fn_80220C80(p18, i, value, value != 0, 4);
        }

        fn_80220A2C(p18, 4);

        RPSndAudioMgr::instance()->startStreamUnsigned(0x40);
    }

    if (fn_80234204(lbl_804BF768->mpUnk24, 0x7D, 1) != 0) {
        return;
    }

    if (fn_802341BC(lbl_804BF768->mpUnk24, 0x84) != 0) {
        fn_802441B8(pScene);
    }

    if (pScene->mUnk2D0 < 0) {
        if (fn_80233EE8(pCtx->mpUnk24, 0x1400, 0) != 0) {
            if (lbl_804BF730->isSceneDisplay()) {
                fn_802449D4(pScene, 7);
            }
        }
    }

    if (fn_80234160(lbl_804BF768->mpUnk24, 0x8F) != 0) {
        s32 neg = (u32)pScene->mUnk2D4 >> 31;
        if (neg != 0) {
            return;
        }
        fn_80234130(lbl_804BF768->mpUnk24, 0x8F, neg);
    }

    if (pScene->mUnk2D4 == 7) {
        RPSysSceneCreator::instance()->changeSceneAfterFade(9, false);
    } else {
        fn_80220F40(p18);
        fn_80234128(lbl_804BF768->mpUnk24, 1);
    }
}
