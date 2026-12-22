// Behaviour-equivalent tier: updates the tennis scene each frame. While the scene is in state 0x7B it resets the
// two sub-objects, passes the four values of the table at lbl_804A6000 to fn_80220C80 and starts the audio sound
// unless one is already playing. Afterwards it handles the scene-change and display requests, and either changes
// scene or ends the fade.
#include <types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

#include <nw4r/snd.h>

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
extern "C" bool isSceneDisplay__10RPSysSceneCFv(void* pObj);
extern "C" void changeSceneAfterFade__17RPSysSceneCreatorFlb(void* pObj,
                                                            s32 scene, bool fade);

// Extern Data
extern void* lbl_804BF768;
extern void* lbl_804BF730;
extern void* spInstance__13RPSndAudioMgr;
extern void* spInstance__17RPSysSceneCreator;
extern u32 lbl_804A6000[];

/**
 * @brief Object at lbl_804BF768->field_0x14
 */
struct Unk802383B4At14 {
    u8 pad_00[0x18]; // at 0x0
    void* field_18;  // at 0x18
    void* field_1C;  // at 0x1C
};

/**
 * @brief Object at lbl_804BF768->field_0x30
 */
struct Unk802383B4At30 {
    u8 pad_00[0x18]; // at 0x0
    void* field_18;  // at 0x18
};

/**
 * @brief Scene context, as seen by this unit
 */
struct Unk802383B4Ctx {
    u8 pad_00[0x14];           // at 0x0
    Unk802383B4At14* field_14; // at 0x14
    void* field_18;            // at 0x18
    u8 pad_1C[0x8];            // at 0x1C
    void* field_24;            // at 0x24
    u8 pad_28[0x8];            // at 0x28
    Unk802383B4At30* field_30; // at 0x30
};

/**
 * @brief Sound sink at spInstance__13RPSndAudioMgr->field_0x924
 */
struct Unk802383B4Sink {
    u8 pad_00[0x78]; // at 0x0
    u32 field_78;    // at 0x78
};

/**
 * @brief Audio manager, as seen by this unit
 */
struct Unk802383B4Audio {
    u8 pad_000[0x924];          // at 0x0
    Unk802383B4Sink* field_924; // at 0x924
    u8 pad_928[0x48];           // at 0x928
    u8 field_970;               // at 0x970
};

/**
 * @brief Object at lbl_804BF768->field_0x30->field_0x18
 */
struct Unk802383B4Scene {
    u8 pad_000[0x2D0]; // at 0x0
    s32 field_2D0;     // at 0x2D0
    s32 field_2D4;     // at 0x2D4
};

/**
 * @brief Updates the tennis scene
 */
extern "C" void fn_802383B4(void) {
    Unk802383B4Ctx* pCtx = (Unk802383B4Ctx*)lbl_804BF768;
    void* p30 = pCtx->field_30;
    void* p18 = pCtx->field_18;
    Unk802383B4Scene* pScene = (Unk802383B4Scene*)(*(void**)((u8*)p30 + 0x18));

    if (fn_802341BC(pCtx->field_24, 0x7B) != 0) {
        fn_80231E30(pCtx->field_14, 0);
        fn_802321A0(pCtx->field_14, 1);
        fn_802287E4(pCtx->field_14->field_18, 1, 1);
        fn_802287E4(pCtx->field_14->field_1C, 1, 1);

        for (s32 i = 3; i >= 0; i--) {
            s32 value = lbl_804A6000[i];
            fn_80220C80(p18, i, value, value != 0, 4);
        }

        fn_80220A2C(p18, 4);

        Unk802383B4Audio* pAudio = (Unk802383B4Audio*)spInstance__13RPSndAudioMgr;
        Unk802383B4Sink* pSink = pAudio->field_924;

        if (pSink == NULL || pSink->field_78 != 0x40) {
            if (pAudio->field_970 == 0) {
                if (pSink != NULL) {
                    ((nw4r::snd::detail::BasicSound*)pSink)->Stop(0);
                }

                *(u32*)(pAudio->pad_928 + 0x18) = OSGetTick();
                *(u32*)(pAudio->pad_928 + 0x1C) = 0;
                ((RPSndAudioMgrVt*)pAudio)->V44((u8*)pAudio + 0x924, 0x40);
            }
        }
    }

    if (fn_80234204(pCtx->field_24, 0x7D, 1) != 0) {
        return;
    }

    if (fn_802341BC(pCtx->field_24, 0x84) != 0) {
        fn_802441B8(pScene);
    }

    if (pScene->field_2D0 < 0) {
        if (fn_80233EE8(pCtx->field_24, 0x1400, 0) != 0) {
            if (isSceneDisplay__10RPSysSceneCFv(lbl_804BF730)) {
                fn_802449D4(pScene, 7);
            }
        }
    }

    if (fn_80234160(pCtx->field_24, 0x8F) != 0) {
        if ((pScene->field_2D4 >> 31) != 0) {
            return;
        }
        fn_80234130(pCtx->field_24, 0x8F, 0);
    }

    if (pScene->field_2D4 == 7) {
        changeSceneAfterFade__17RPSysSceneCreatorFlb(spInstance__17RPSysSceneCreator, 9, false);
    } else {
        fn_80220F40(p18);
        fn_80234128(pCtx->field_24, 1);
    }
}
