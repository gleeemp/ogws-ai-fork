// Behaviour-equivalent tier: constructor of the sports menu Kokeshi avatar manager. It builds the
// host I/O socket base, stores the two vtables, initializes the menu state and colors, creates the
// camera and the screen with its fixed field of view, attaches them to the renderer view, allocates
// the per-source model and value tables, fills the two official/default model lists from the Mii
// databases, and creates the controller manager with this object's callback.
#include <types.h>

#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPKernel/IRPSysHostIOSocket.h>
#include <Pack/RPKernel/IRPSysKokeshiCtrlDataCallback.h>
#include <Pack/RPKernel/RPSysKokeshiCtrlMgr.h>
#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIterater.h>
#include <Pack/RPKernel/RPSysKokeshiLocation.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/RPSports/RPSportsCommon/RPSysKokeshiHead.h>

#include <RVLFaceLib.h>

/**
 * @brief Sports menu Kokeshi avatar manager
 */
struct RPSysMenuKokeshiMgr {
    u8* mpVtable;               // at 0x0
    u8* mpCallbackVtable;       // at 0x4
    u8 pad_0x8[0x48 - 0x8];     // at 0x8
    u8 mField48;                // at 0x48
    u8 pad_0x49[3];             // at 0x49
    u32 mAlpha;                 // at 0x4C
    u8 mField50;                // at 0x50
    u8 mScreen;                 // at 0x51
    u8 mSource;                 // at 0x52
    u8 mCount[6];               // at 0x53
    u8 mColor[4];               // at 0x59
    u8 pad_0x5D[3];             // at 0x5D
    f32 mField60;               // at 0x60
    f32 mField64;               // at 0x64
    RPGrpCamera* mpCamera;      // at 0x68
    struct {
        u32* mpFirst;           // at 0x0
        u32* mpSecond;          // at 0x4
    } mArrays[6];               // at 0x6C
    u8** mModels[6];            // at 0x9C
    RPSysKokeshiCtrlMgr* mpCtrl; // at 0xB4
};

extern "C" {
extern u8 lbl_803C20E4[];
extern const s32 lbl_80384F30[6];
// Tail of lbl_80384F30's six-entry count table; its last two counts sit at 0x80384F40, which
// the harness lays out in its own 16-byte slot (a 24-byte constant is cut at 16 bytes).
// fabricated
extern const s32 lbl_80384F40[4];
extern u8 lbl_80384F70[];
extern s32 lbl_804C1DF0;
extern s32 lbl_804C1DF4;
void __ct__18IRPSysHostIOSocketFPCce(void* pThis, const char* pName, ...);
void fn_801AF628(RPGrpRenderer* pRenderer, u8 viewNo, RPGrpCamera* pCamera,
                 RPGrpScreen* pScreen);
}

/**
 * @brief Constructor
 *
 * @param pThis Object
 * @param screen Renderer view index
 * @param source Lightmap draw scene
 */
extern "C" RPSysMenuKokeshiMgr* fn_801DA48C(RPSysMenuKokeshiMgr* pThis,
                                            u8 screen, u8 source) {
    __ct__18IRPSysHostIOSocketFPCce(pThis, (const char*)lbl_80384F70 + 0x3A);
    pThis->mpVtable = lbl_803C20E4;
    pThis->mpCallbackVtable = lbl_803C20E4 + 0x14;

    pThis->mField48 = 0;
    pThis->mAlpha = 0;
    pThis->mField50 = 0;
    pThis->mScreen = screen;
    pThis->mSource = source;
    pThis->mColor[0] = 0x82;
    pThis->mColor[1] = 0x8C;
    pThis->mColor[2] = 0x96;
    pThis->mColor[3] = 0;

    pThis->mpCamera = new RPGrpCamera;
    pThis->mpCamera->mCameraType = RPGrpCamera::ECameraType_LookAt;

    RPGrpScreen* pScreen = new RPGrpScreen;
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    pScreen->SetFovy(5.0f);
    pScreen->mFlags |= 7;

    fn_801AF628(RPGrpRenderer::GetCurrent(), pThis->mScreen, pThis->mpCamera,
                pScreen);

    RPGrpView* pView = RPGrpRenderer::GetCurrent()->GetView(pThis->mScreen);
    pView->SetDrawScene(pThis->mSource);
    pView->SetFlags(RPGrpView::EFlag_FillBufferTexture);

    for (int i = 0; i < 6; i++) {
        pThis->mCount[i] = 0;
    }

    s32 counts[6];
    for (int i = 0; i < 4; i++) {
        counts[i] = lbl_80384F30[i];
    }
    counts[4] = lbl_80384F40[0];
    counts[5] = lbl_80384F40[1];

    for (int i = 0; i < 6; i++) {
        pThis->mArrays[i].mpFirst = new u32[counts[i]];
        pThis->mArrays[i].mpSecond = new u32[counts[i]];
    }

    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < counts[i]; j++) {
            pThis->mArrays[i].mpFirst[j] = 0;
            pThis->mArrays[i].mpSecond[j] = 0;
        }
    }

    for (int i = 0; i < 6; i++) {
        pThis->mModels[i] = new u8*[counts[i]];
    }

    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < counts[i]; j++) {
            pThis->mModels[i][j] = NULL;
        }
    }

    s32 sources[2];
    sources[0] = lbl_804C1DF0;
    sources[1] = lbl_804C1DF4;

    for (int i = 0; i < 2; i++) {
        RPSysKokeshiIterater iterater((RFLDataSource)sources[i]);
        RPSysKokeshiLocation location;
        location.SetDataSource((RFLDataSource)sources[i]);

        RPSysKokeshiGenInfo genInfo;
        genInfo.SetGenType(RPSysKokeshiManager::GenType_Direct);
        genInfo.SetBodyType(9);

        for (int j = 0; j < 100; j++) {
            if (!iterater.Update()) {
                break;
            }
            location.SetIndex(iterater.GetIndex());
            genInfo.SetLocation(location);
            pThis->mModels[i][j] = (u8*)new Unk803C20A0(&genInfo);
            pThis->mCount[i]++;
        }
    }

    IRPSysKokeshiCtrlDataCallback* pCallback =
        pThis != NULL
            ? (IRPSysKokeshiCtrlDataCallback*)((u8*)pThis + 4)
            : NULL;
    pThis->mpCtrl = new RPSysKokeshiCtrlMgr(pCallback,
                                            EGG::Heap::getCurrentHeap(),
                                            0x100000);

    return pThis;
}
