// Behaviour-equivalent tier: the scene's per-frame update - the sub-objects'
// calculate calls, the fade-in progress, and the render state's brightness.
#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>

// Extern Functions
extern "C" void fn_801FB8D8(void* pObj);
extern "C" void fn_801F5C00(void* pObj);
extern "C" void fn_801F8B34(void* pObj);
extern "C" void fn_801FBEE4(void* pObj);
extern "C" void fn_801FCDD4(void* pObj);
extern "C" void fn_801F062C(void* pObj);
extern "C" void fn_80202D34(void* pObj);
extern "C" void fn_80200600(void* pObj);
extern "C" void fn_80206B54(void* pObj);
extern "C" void fn_801FFA20(void* pObj);
extern "C" void fn_80214318(void* pObj);
extern "C" void fn_801D1AC0(void* pObj);

// Extern Data
extern "C" void* lbl_804BF760;
extern "C" void* spCurrent__13RPGrpRenderer;

/**
 * @brief View of the renderer state down to the brightness byte
 */
struct Unk801EE974Sub18 {
    u8 pad_00[0x10]; // at 0x0
    s8 unk10;        // at 0x10
};

struct Unk801EE974Sub84 {
    u8 pad_00[0x18];           // at 0x0
    Unk801EE974Sub18* mpUnk18; // at 0x18
};

struct Unk801EE974Renderer {
    u8 pad_00[0x84];           // at 0x0
    Unk801EE974Sub84* mpUnk84; // at 0x84
};

/**
 * @brief Updates this scene: its sub-objects, the fade-in progress and the
 * brightness of the render state
 *
 * @param pScene Scene to update
 */
extern "C" void fn_801EE974(RPSportsBaseScene* pScene) {
    fn_801FB8D8(pScene->unk94);
    fn_801F5C00(pScene->mpUnk6C);
    fn_801F8B34(pScene->unk70);
    if (pScene->unk74 != NULL) {
        fn_801FBEE4(pScene->unk74);
    }
    if (pScene->unk78 != NULL) {
        fn_801FCDD4(pScene->unk78);
    }
    if (pScene->unk68 != NULL) {
        fn_801F062C(pScene->unk68);
    }
    if (pScene->unk80 != NULL) {
        fn_80202D34(pScene->unk80);
    }
    if (pScene->unk84 != NULL) {
        fn_80200600(pScene->unk84);
    }
    fn_80206B54(pScene->unk88);
    fn_801FFA20(pScene->unk7C);

    if (pScene->unk4C != 0) {
        f32 fade = pScene->unk50 + 0.05f;
        pScene->unk50 = fade;
        if (fade > 1.0f) {
            pScene->unk50 = 1.0f;
        }
    } else {
        pScene->unk50 = 0.0f;
    }

    Unk801EE974Renderer* pRenderer = (Unk801EE974Renderer*)spCurrent__13RPGrpRenderer;
    pRenderer->mpUnk84->mpUnk18->unk10 = (s8)(255.0f * pScene->unk50);

    fn_80214318(lbl_804BF760);
    fn_801D1AC0(pScene->unk98);
    pScene->unk5C = 0;
}
