#include <egg/audio/eggAudioFxMgr.h>
#include <egg/prim/eggAssert.h>
#include <nw4r/snd/snd_AxManager.h>
#include <Pack/RPAudio/RPSndFxSetup.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPBowScene/RPBowScene.h>
#include <Pack/RPSports/RPBowScene/RPBowSceneObjects.h>
#include <Pack/RPSports/RPSportsCommon/Unk803C3860.h>
#include <Pack/RPSports/RPBowScene/RPBow_Entry.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>
#include <MSL/new>
#include <Pack/types_pack.h>

// Functions in this unit keep their retail symbol names until the classes
// they belong to are reconstructed.

// Declarations of functions defined in other units
extern "C" void __construct_array(void* pArray, void* pCtor, void* pDtor, u32 elemSize, u32 count);
extern "C" void* lbl_803CA1E0[];
extern "C" void __destroy_arr(void* pArray, void* pFunc, u32 size, u32 count);
extern "C" void* __dt__18IRPSysHostIOSocketFv(void* pSocket, int freeFlag);
extern "C" void* __dt__Q23EGG8DisposerFv(void* pDisposer, int freeFlag);

//! @brief Destructor (array element, no base class)
extern "C" void* fn_803154C4(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

//! @brief Destructor (array element, no base class)
extern "C" void* fn_80315520(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

//! @brief Destructor
extern "C" void* fn_803152F4(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __destroy_arr((u8*)pObj + 0xDB8, (void*)fn_803154C4, 0x108, 0xF);
        __destroy_arr((u8*)pObj + 0x20, (void*)fn_80315520, 0xE8, 0xF);
        __dt__18IRPSysHostIOSocketFv(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

//! @brief Destructor
UnkA20::~UnkA20() {}

/**
 * @brief Destructor
 */
Unk803CA1C8::~Unk803CA1C8() {}

/**
 * @brief Destructor
 */
Unk803CA21C::~Unk803CA21C() {}

/**
 * @brief Destructor
 */
Unk803CA230::~Unk803CA230() {}

/**
 * @brief Destructor
 */
Unk803CA260::~Unk803CA260() {}

//! @brief Destructor
extern "C" void* fn_803156DC(void* pObj, int freeFlag) DECOMP_DONT_INLINE;
extern "C" void* fn_803156DC(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__18IRPSysHostIOSocketFv((u8*)pObj + 4, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Destructor
 */
Unk803CA2A8::~Unk803CA2A8() {}

//! @brief Destructor
extern "C" void* fn_80315790(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Destructor
 */
Unk803CA2D0::~Unk803CA2D0() {}

/**
 * @brief Destructor
 */
RPBowScene::~RPBowScene() {}

//! @brief Destructor
extern "C" void* fn_8031591C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__Q23EGG8DisposerFv(pObj, 0);
        }
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

//! @brief Initializes a range
extern "C" void fn_80315504(f32* pObj) {
    pObj[0x24] = 1.1920929e-07f;
    pObj[0x25] = 1.1920929e-07f;
    pObj[0x26] = 0.0f;
    pObj[0x27] = 0.0f;
}

//! @brief Initializes a range
extern "C" void fn_80315560(f32* pObj) {
    pObj[4] = 1.1920929e-07f;
    pObj[5] = 1.1920929e-07f;
    pObj[6] = 0.0f;
    pObj[7] = 0.0f;
}

inline Bowling::RPBowBase::RPBowBase() {
    __construct_array((u8*)this + 0x20, (void*)fn_80315560, (void*)fn_80315520, 0xE8, 0xF);
    __construct_array((u8*)this + 0xDB8, (void*)fn_80315504, (void*)fn_803154C4, 0x108, 0xF);
    f32* pFields = (f32*)((u8*)this + 0x1F88);
    pFields[0] = 1.1920929e-7f;
    pFields[1] = 1.1920929e-7f;
    pFields[2] = 0.0f;
    pFields[3] = 0.0f;
    PinStatus* pStatus = (PinStatus*)((u8*)this + 0x2000);
    pStatus->pinBits[0] = pStatus->pinBits[1] = pStatus->pinBits[2] = pStatus->pinBits[3] = -1;
    pStatus->pinCount = 10;
}

inline Bowling::Unk803CA770::Unk803CA770() {
    pinStatus.pinBits[0] = pinStatus.pinBits[1] = pinStatus.pinBits[2] = pinStatus.pinBits[3] = -1;
    pinStatus.pinCount = 10;
}

inline Bowling::LaneContext::LaneContext() {}

inline Unk803CA1E0::Unk803CA1E0() {
    vtable = lbl_803CA1E0;
}

//! @brief Getter
extern "C" u32 fn_8031589C(u8* pObj) { return *(u32*)(pObj + 0x34); }

//! @brief Getter
extern "C" u32 fn_803158A4(u8* pObj) { return *(u32*)(pObj + 0x10); }

//! @brief Getter
extern "C" u8 fn_803158AC(u8* pObj) { return pObj[0x1C]; }

//! @brief Getter
extern "C" u8 fn_803158B4(u8* pObj) { return pObj[0x1D]; }

//! @brief Getter
extern "C" u32 fn_803158BC(u8* pObj) { return *(u32*)(pObj + 0x20); }

//! @brief Getter
extern "C" u32 fn_803158C4(u8* pObj) { return *(u32*)(pObj + 4); }

//! @brief Getter
extern "C" u32 fn_803158CC(u8* pObj) { return *(u32*)(pObj + 0x3D8); }

//! @brief Getter
extern "C" u8 fn_803158D4(u8* pObj) { return pObj[0x3D0]; }

//! @brief Getter
extern "C" u8 fn_803158DC(u8* pObj) { return pObj[0x3D1]; }

//! @brief Getter
extern "C" u32 fn_803158E4(u8* pObj) { return *(u32*)(pObj + 0x3D4); }

//! @brief Getter
extern "C" u32 fn_803158EC(u8* pObj) { return *(u32*)(pObj + 4); }

//! @brief Getter
extern "C" u32 fn_803158F4(u8* pObj) { return *(u32*)(pObj + 0xD8); }

//! @brief Getter
extern "C" void* fn_803158FC(void*, void* pValue) { return pValue; }

//! @brief Getter
extern "C" void* fn_80315904() { return NULL; }

//! @brief Getter
extern "C" void* fn_8031590C() { return NULL; }

//! @brief Getter
extern "C" void* fn_80315914() { return NULL; }

//! @brief Adjustor thunk
extern "C" void* fn_80315988(void* pObj, int freeFlag) { return fn_803156DC((u8*)pObj - 4, freeFlag); }

u8 lbl_804BF9A4;

//! @brief Setter
extern "C" void fn_80315990(u8 value) { lbl_804BF9A4 = value; }

class IUnkVirtual {
public:
    virtual void Unk(int value);
};

extern "C" void fn_80320E60();
extern "C" void fn_801C4874();
extern "C" void fn_80350098();

//! @brief Leaves the scene: tears down the owned object and switches audio
extern "C" void fn_803140B4(RPBowScene* pScene) {
    if (pScene->unkPtr_0xDC != NULL) {
        ((IUnkVirtual*)pScene->unkPtr_0xDC)->Unk(1);
    }
    fn_80320E60();
    fn_801C4874();
    fn_80350098();
    RPSndAudioMgr::instance()->changeScene();
}

// Declarations of functions defined in other units
extern "C" void fn_8031EB70(void* pObj);
extern "C" void fn_8031C078(void* pObj);
extern "C" void fn_80316A7C(void* pObj);
extern "C" void fn_803305D8(void* pObj);
extern "C" void fn_80348810(void* pObj);
extern "C" void fn_8034FA68(void* pObj);
extern void* lbl_804BFA00;

namespace Bowling {
void fn_80327330(LaneContext* pCtx, PinStatus* pStatus);
void ResetPinSetterState(LaneContext* pCtx, u8 state);
void fn_803277B4(LaneContext* pCtx);
} // namespace Bowling

//! @brief Resets the lane managers and their pin state
extern "C" void fn_80313E68(RPBowScene* pScene) {
    fn_8031EB70(pScene->unkPtr_0xE4);
    fn_8031C078(pScene->unkPtr_0xEC);
    fn_80316A7C(pScene->unkPtr_0xF4);
    fn_803305D8(pScene->unkPtr_0xF8);

    if (Bowling::LaneContext* pLane1 = pScene->unkLaneCtx_0xA8) {
        Bowling::PinStatus status;
        status.pinBits[0] = status.pinBits[1] = status.pinBits[2] = status.pinBits[3] = -1;
        status.pinCount = 10;
        Bowling::fn_80327330(pLane1, &status);
        Bowling::ResetPinSetterState(pScene->unkLaneCtx_0xA8, 0);
        Bowling::fn_803277B4(pScene->unkLaneCtx_0xA8);
    }

    if (Bowling::LaneContext* pLane2 = pScene->unkLaneCtx_0xAC) {
        Bowling::PinStatus status;
        status.pinBits[0] = status.pinBits[1] = status.pinBits[2] = status.pinBits[3] = -1;
        status.pinCount = 10;
        Bowling::fn_80327330(pLane2, &status);
        Bowling::ResetPinSetterState(pScene->unkLaneCtx_0xAC, 0);
        Bowling::fn_803277B4(pScene->unkLaneCtx_0xAC);
    }

    if (pScene->mpLanes != NULL) {
        pScene->mpLanes->ResetLanePinsAndAnimations();
        pScene->mpLanes->InitializeBallManagerLanes();
    }

    fn_80348810(pScene->unkPtr_0xF0);
    fn_8034FA68(lbl_804BFA00);
}

class IUnk0xB4 {
public:
    virtual void Unk(int arg1, u8 arg2, u8* pArg3, u8 arg4, int arg5, int arg6, u8 arg7);
};

class IUnk0x120 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
};

class IUnk0x120V1 {
public:
    virtual void V0();
    virtual void V1();
};

extern u8 lbl_804BF998;

//! @brief Selects the active game object for a mode and drives it
extern "C" void fn_80313CCC(RPBowScene* pScene, int mode) {
    pScene->unk_0x118 = mode;
    if (pScene->unkPtr_0x120 != NULL) {
        ((IUnk0x120*)pScene->unkPtr_0x120)->V3();
        fn_80313E68(pScene);
        pScene->unkPtr_0x120 = NULL;
    }

    if (mode == 0) {
        pScene->unkPtr_0x120 = pScene->unkPtr_0xB4;
        ((IUnk0xB4*)pScene->unkPtr_0xB4)
            ->Unk(pScene->unk_0x124, pScene->unk_0x128, pScene->unk_0x10C,
                  pScene->unk_0x110, pScene->unk_0x12C, pScene->unk_0x130, pScene->unk_0x138);
    }
    if (mode == 1) {
        pScene->unkPtr_0x120 = pScene->unkPtr_0xB8;
        ((IUnk0xB4*)pScene->unkPtr_0xB8)
            ->Unk(pScene->unk_0x124, pScene->unk_0x128, pScene->unk_0x10C,
                  pScene->unk_0x110, pScene->unk_0x12C, pScene->unk_0x130, pScene->unk_0x138);
    }
    if (mode == 2) {
        pScene->unkPtr_0x120 = pScene->unkPtr_0xBC;
        ((IUnk0xB4*)pScene->unkPtr_0xBC)
            ->Unk(pScene->unk_0x124, pScene->unk_0x128, pScene->unk_0x10C,
                  pScene->unk_0x110, pScene->unk_0x12C, pScene->unk_0x130, pScene->unk_0x138);
    }
    if (mode == 3) {
        pScene->unkPtr_0x120 = pScene->unkPtr_0xC0;
        ((IUnk0xB4*)pScene->unkPtr_0xC0)
            ->Unk(pScene->unk_0x124, pScene->unk_0x128, pScene->unk_0x10C,
                  pScene->unk_0x110, pScene->unk_0x12C, pScene->unk_0x130, pScene->unk_0x138);
    }
    if (mode == 4) {
        pScene->unkPtr_0x120 = pScene->unkPtr_0xC4;
        ((IUnk0xB4*)pScene->unkPtr_0xC4)
            ->Unk(pScene->unk_0x124, pScene->unk_0x128, pScene->unk_0x10C,
                  pScene->unk_0x110, pScene->unk_0x12C, pScene->unk_0x130, pScene->unk_0x138);
    }

    lbl_804BF998 = pScene->unk_0x112;
}

// ---- fn_80313F60 ----

/**
 * @brief Mode object read by fn_80313F60
 */
struct Unk80313F60Mode {
    u8 pad_00[0x8]; // at 0x00
    s32 unk08;      // at 0x08
    s32 unk0C;      // at 0x0C
};

extern Unk80313F60Mode* lbl_804BF708;
extern void* lbl_804BF740;
extern "C" int fn_801F9410(void* pObj);
extern "C" void* fn_801F9390(void* pLayout, int index);
extern "C" int fn_801F8494(void* pMgr);

//! @brief Prepares the scene object selected by the pad and mode
extern "C" void fn_80313F60(RPBowScene* pScene) {
    fn_80313E68(pScene);
    pScene->unkPtr_0x120 = NULL;
    pScene->unk_0xE8 = 3.4f;
    pScene->unk_0x11C = 0;

    if (lbl_804BF740 != NULL) {
        pScene->unk_0x124 = fn_801F9410(lbl_804BF740);

        if (pScene->unk_0x124 < 1) {
            pScene->unk_0x124 = 1;
        }
    }

    for (int i = 0; i < 4; i++) {
        void* pPad = fn_801F9390(lbl_804BF740, i);

        if (pPad != NULL) {
            pScene->unk_0x10C[i] = (fn_801F8494(pPad) == 0) ? 1 : 0;
        }
    }

    if (lbl_804BF708 != NULL) {
        switch (lbl_804BF708->unk08) {
        case 0:
        case 1:
            pScene->unk_0x124 = 1;

            if (lbl_804BF708->unk08 == 0) {
                pScene->unk_0x138 = 1;
            } else {
                pScene->unk_0x138 = 0;
            }

            switch (lbl_804BF708->unk0C) {
            case 0:
                fn_80313CCC(pScene, 3);
                break;
            case 1:
                fn_80313CCC(pScene, 1);
                break;
            case 2:
                fn_80313CCC(pScene, 2);
                break;
            }
            break;
        default:
            fn_80313CCC(pScene, 0);
            break;
        }
    }
}

/**
 * @brief Configures the audio effects of the object's audio manager
 *
 * @param pObj Object
 * @param arg Effect set index
 */
extern "C" void fn_803153C0(Unk80214E40Obj* pObj, s32 arg) {
    switch (arg) {
    case 0: {
        RPSndAudioMgr* pAudio = pObj->mpAudioMgr;

        EGG::TAudioSound3DMgr<WPAD_MAX_CONTROLLERS>::TAudioSound3DMgrArg
            sndArg;
        sndArg.maxPrioReduction = 0x20;
        sndArg.interiorSize = 600.0f;
        sndArg.maxVolumeDistance = 0.0f;
        sndArg.unitDistance = 50.0f;
        pAudio->setParam3D(&sndArg);

        const nw4r::snd::FxReverbHi::ReverbHiParam* pReverb =
            EGG::AudioFxMgr::getDefaultFxReverbHi();

        pAudio = pObj->mpAudioMgr;
        if (nw4r::snd::detail::AxManager::GetInstance().GetOutputMode() ==
            nw4r::snd::OUTPUT_MODE_DPL2) {
            pAudio->setFxReverbHiDpl2(
                nw4r::snd::AUX_A,
                (const nw4r::snd::FxReverbHiDpl2::ReverbHiDpl2Param*)pReverb);
        } else {
            pAudio->setFxReverbHi(nw4r::snd::AUX_A, pReverb);
        }
        EGG::AudioFxMgr& rFx = *pObj->mpAudioMgr;
        const nw4r::snd::FxChorus::ChorusParam* pChorus =
            EGG::AudioFxMgr::getDefaultFxChorus();
        rFx.setFxChorus(nw4r::snd::AUX_B, pChorus);
        break;
    }
    default:
        return;
    }
}

/**
 * @brief Sound hook allocated at RPBowScene::unkPtr_0xD0
 */
class BowSceneSndHookBase : public Unk803C3860 {
public:
    BowSceneSndHookBase() {
        field_0x14 = RPSndAudioMgr::instance();
        field_0x10 = -1;
    }

    s32 field_0x10;               // at 0x10
    RPSndAudioMgr* field_0x14;    // at 0x14
};

class BowSceneSndHook : public BowSceneSndHookBase {
public:
    virtual ~BowSceneSndHook() {}

    virtual void vf0C(s32 arg) {
        fn_803153C0((Unk80214E40Obj*)this, arg);
    }
};

// ---- fn_80313028 / fn_803136E8 / fn_80314104 / fn_803144E0 (partial drafts) ----

extern "C" int fn_801CEA94();
extern "C" u32 fn_801CEA8C();
extern "C" void fn_8034F710(void* pTex, u8 a, int value);
extern void* lbl_804BFA00;
extern "C" void fn_80347B58(void* pPad);
extern "C" void* getNthController__Q23EGG17CoreControllerMgrFi(void* pMgr, int index);
extern "C" void* sInstance__Q23EGG17CoreControllerMgr;
extern "C" void fn_80320E00(void* pObj);
extern "C" void* fn_80320D9C(void* pObj, const char* pName);
extern "C" void fn_80320EA4();

extern "C" void fn_801C38B8(const char* pStr, int arg1, f32 x, f32 y, f32 scale, int arg5);
extern "C" int sprintf(char* pBuf, const char* pFmt, ...);
extern const char* lbl_80392190[];
struct MenuEntryTable {
    const char* p[17];
};
extern char lbl_803921D4[];
extern void* lbl_804BF6C0;
extern "C" void* memcpy(void* pDst, const void* pSrc, u32 size);
extern "C" void fn_801C482C(void* pObj, int a, int b);
extern "C" void fn_801C4830(void* pObj);

class IUnk0x120Menu {
public:
    virtual void V0(u8 a, int b);
    virtual void V1(u8 a, int b);
    virtual void V2(u8 a, int b);
};

// Debug menu drawing: retail walks a 17-entry name table and prints one row per lane/player.
extern "C" void fn_80313028(RPBowScene* pScene) {
    char bufA[0x20];
    char bufB[0x20];
    MenuEntryTable names;

    void* pTexMgr = lbl_804BFA00;
    int value = fn_801CEA94();
    fn_8034F710(pTexMgr, (u8)fn_801CEA8C(), value);
    if (fn_801CEA94() == 2) {
        fn_801CEA8C();
    }

    if (pScene->unk_0x118 == -1) {
        names = *(MenuEntryTable*)lbl_80392190;

        if ((fn_801CEA8C() & 0xFF) == 4 && fn_801CEA94() == 3) {
            int y = 100;

            for (int i = 0; i < 17; i++) {
                if ((i == 0 && pScene->mpLanes == NULL) ||
                    (i == 1 && pScene->unkLaneCtx_0xA8 == NULL) ||
                    (i == 2 && pScene->unkLaneCtx_0xAC == NULL) ||
                    (i == 3 && pScene->unkLaneCtx_0xAC == NULL)) {
                    fn_801C38B8(lbl_803921D4 + 0xE9, -1, 100.0f, (f32)y, 1.0f, 0);
                } else {
                    fn_801C38B8(names.p[i], -1, 100.0f, (f32)y, 1.0f, 0);
                }

                if (i == pScene->unk_0x11C) {
                    fn_801C38B8(lbl_803921D4 + 0xF5, -1, 75.0f, (f32)y, 1.0f, 0);
                }

                if (i >= 0xC && i <= 0xF) {
                    if (pScene->unk_0x10C[i - 0xC] != 0) {
                        fn_801C38B8(lbl_803921D4 + 0xF7, -1, 300.0f, (f32)y, 1.0f, 0);
                    } else {
                        fn_801C38B8(lbl_803921D4 + 0xFA, -1, 300.0f, (f32)y, 1.0f, 0);
                    }
                }

                if (i == 5) {
                    if (pScene->unk_0x12C == -1) {
                        fn_801C38B8(lbl_803921D4 + 0xFD, -1, 300.0f, (f32)y, 1.0f, 0);
                    } else {
                        sprintf(bufA, lbl_803921D4 + 0x10A, pScene->unk_0x12C + 1);
                        fn_801C38B8(bufA, -1, 300.0f, (f32)y, 1.0f, 0);
                    }
                }

                if (i == 0xA) {
                    if (pScene->unk_0x130 == -1) {
                        fn_801C38B8(lbl_803921D4 + 0x10F, -1, 300.0f, (f32)y, 1.0f, 0);
                    } else {
                        sprintf(bufB, lbl_803921D4 + 0x13A, pScene->unk_0x130 + 1);
                        fn_801C38B8(bufB, -1, 300.0f, (f32)y, 1.0f, 0);
                    }
                }

                if (i == 8) {
                    if (pScene->unk_0x128 != 0) {
                        fn_801C38B8(lbl_803921D4 + 0x15F, -1, 300.0f, (f32)y, 1.0f, 0);
                    } else {
                        fn_801C38B8(lbl_803921D4 + 0x164, -1, 300.0f, (f32)y, 1.0f, 0);
                    }
                }

                if (i == 9) {
                    if (pScene->unk_0x110 != 0) {
                        fn_801C38B8(lbl_803921D4 + 0x169, -1, 300.0f, (f32)y, 1.0f, 0);
                    } else {
                        fn_801C38B8(lbl_803921D4 + 0x164, -1, 300.0f, (f32)y, 1.0f, 0);
                    }
                }

                if (i == 0xB) {
                    if (pScene->unk_0x111 != 0) {
                        fn_801C38B8(lbl_803921D4 + 0x15F, -1, 350.0f, (f32)y, 1.0f, 0);
                    } else {
                        fn_801C38B8(lbl_803921D4 + 0x164, -1, 350.0f, (f32)y, 1.0f, 0);
                    }
                }

                if (i == 7) {
                    if (pScene->unk_0x124 == 1) {
                        fn_801C38B8(lbl_803921D4 + 0x184, -1, 300.0f, (f32)y, 1.0f, 0);
                    }
                    if (pScene->unk_0x124 == 2) {
                        fn_801C38B8(lbl_803921D4 + 0x189, -1, 300.0f, (f32)y, 1.0f, 0);
                    }
                    if (pScene->unk_0x124 == 3) {
                        fn_801C38B8(lbl_803921D4 + 0x18E, -1, 300.0f, (f32)y, 1.0f, 0);
                    }
                    if (pScene->unk_0x124 == 4) {
                        fn_801C38B8(lbl_803921D4 + 0x193, -1, 300.0f, (f32)y, 1.0f, 0);
                    }
                }

                if (i == 6) {
                    if (pScene->unk_0x138 != 0) {
                        fn_801C38B8(lbl_803921D4 + 0x198, -1, 300.0f, (f32)y, 1.0f, 0);
                    } else {
                        fn_801C38B8(lbl_803921D4 + 0x1A5, -1, 300.0f, (f32)y, 1.0f, 0);
                    }
                }

                if (i == 0x10) {
                    if (pScene->unk_0x112 != 0) {
                        fn_801C38B8(lbl_803921D4 + 0x15F, -1, 300.0f, (f32)y, 1.0f, 0);
                    } else {
                        fn_801C38B8(lbl_803921D4 + 0x164, -1, 300.0f, (f32)y, 1.0f, 0);
                    }
                }

                y += 0x14;
                if (i == 4) {
                    y += 0xA;
                }
            }
        }
    }

    if (pScene->unkPtr_0x120 != NULL) {
        ((IUnk0x120Menu*)pScene->unkPtr_0x120)->V2((u8)fn_801CEA8C(), fn_801CEA94());
    }

    if (fn_801CEA94() == 3) {
        fn_801CEA8C();
    }
    if ((fn_801CEA8C() & 0xFF) == 4 && fn_801CEA94() == 3) {
        if (pScene->unk_0xD9 != 0) {
            fn_801C482C(lbl_804BF6C0, 0x78, 0x1E);
        }
        fn_801C4830(lbl_804BF6C0);
    }
}

extern "C" void fn_8034F984(void* pObj);

struct Unk30Bytes {
    u32 unk_00[12];
};

static inline void SetAudioListenerMatrix(RPSndAudioMgr* pMgr, Unk30Bytes* pSrc) {
    if (*(s32*)((u8*)pMgr + 0x850) > 0) {
        EGG_ASSERT_LINE(107, *(s32*)((u8*)pMgr + 0x850) > 0);
        *(Unk30Bytes*)((u8*)pMgr + 0x758) = *pSrc;
    }
}

// TODO(fork): 99.23% registers: the 0x100+unk_0x11C flag byte is a u8 destination, so its `(x == 0)` store
// keeps a truncating `rlwinm` where retail has a bare `srwi` (the bool fields at 0x110/0x128 now agree); retail
// also carries two extra dead instructions before the 0x758 copy (an unreachable `system_halt` assert block).
// Menu input: retail reads the controller buttons per frame and steps the menu index.
extern "C" void fn_803136E8(RPBowScene* pScene) {
    fn_80347B58(pScene->unkPtr_0x114);

    switch (pScene->unk_0x118) {
    case -1:
        if (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x8) {
            pScene->unk_0x11C--;
        }
        if (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x4) {
            pScene->unk_0x11C++;
        }
        if (pScene->unk_0x11C < 0) {
            pScene->unk_0x11C = 0x10;
        }
        if (pScene->unk_0x11C > 0x10) {
            pScene->unk_0x11C = 0;
        }
        if (pScene->unk_0x11C < 5 &&
            (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x800)) {
            fn_80313CCC(pScene, pScene->unk_0x11C);
        }
        if (pScene->unk_0x11C >= 0xC && pScene->unk_0x11C <= 0xF) {
            if ((*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x800) ||
                (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x1) ||
                (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x2)) {
                bool v = (((u8*)pScene)[0x100 + pScene->unk_0x11C] == 0);
                ((u8*)pScene)[0x100 + pScene->unk_0x11C] = v;
            }
        }
        if (pScene->unk_0x11C == 8) {
            if ((*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x800) ||
                (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x1) ||
                (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x2)) {
                bool v_unk_0x128 = (pScene->unk_0x128 == 0);
                pScene->unk_0x128 = v_unk_0x128;
            }
        }
        if (pScene->unk_0x11C == 9) {
            if ((*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x800) ||
                (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x1) ||
                (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x2)) {
                bool v_unk_0x110 = (pScene->unk_0x110 == 0);
                pScene->unk_0x110 = v_unk_0x110;
            }
        }
        if (pScene->unk_0x11C == 0xB) {
            if ((*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x800) ||
                (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x1) ||
                (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x2)) {
                bool v_unk_0x111 = (pScene->unk_0x111 == 0);
                pScene->unk_0x111 = v_unk_0x111;
            }
        }
        if (pScene->unk_0x11C == 7) {
            if ((*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x800) ||
                (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x2)) {
                if (++pScene->unk_0x124 > 4) {
                    pScene->unk_0x124 = 1;
                }
            }
            if (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x1) {
                if (--pScene->unk_0x124 < 1) {
                    pScene->unk_0x124 = 4;
                }
            }
        }
        if (pScene->unk_0x11C == 5) {
            if ((*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x800) ||
                (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x2)) {
                if (++pScene->unk_0x12C > 0x13) {
                    pScene->unk_0x12C = -1;
                }
            }
            if (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x1) {
                pScene->unk_0x12C--;
                if (pScene->unk_0x12C < -1) {
                    pScene->unk_0x12C = 0x13;
                }
            }
        }
        if (pScene->unk_0x11C == 0xA) {
            if ((*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x800) ||
                (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x2)) {
                if (++pScene->unk_0x130 > 0x1D) {
                    pScene->unk_0x130 = -1;
                }
            }
            if (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x1) {
                pScene->unk_0x130--;
                if (pScene->unk_0x12C < -1) {
                    pScene->unk_0x130 = 0x13;
                }
            }
        }
        if (pScene->unk_0x11C == 6) {
            if ((*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x800) ||
                (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x1) ||
                (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x2)) {
                bool v_unk_0x138 = (pScene->unk_0x138 == 0);
                pScene->unk_0x138 = v_unk_0x138;
            }
        }
        if (pScene->unk_0x11C == 0x10) {
            if ((*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x800) ||
                (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x1) ||
                (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18) & 0x2)) {
                bool v_unk_0x112 = (pScene->unk_0x112 == 0);
                pScene->unk_0x112 = v_unk_0x112;
            }
        }
        break;
    }

    if (pScene->unkPtr_0x120 != NULL) {
        for (int i = 0; i < pScene->unk_0x134; i++) {
            ((IUnk0x120V1*)pScene->unkPtr_0x120)->V1();
        }
    }

    *(u8*)((u8*)pScene->unkPtr_0xA0 + 0x499) = pScene->unk_0x111;

    getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 3);

    SetAudioListenerMatrix(RPSndAudioMgr::instance(), (Unk30Bytes*)pScene->unkPtr_0xEC);

    fn_8034F984(lbl_804BFA00);
}

// Declarations for fn_80314104
extern "C" void* lbl_804BF9A8;
extern "C" void CreateLightTexture__19RPSysKokeshiManagerFUc(u8 value);
extern "C" void fn_801DAABC(void* pObj, void* pArg);
extern "C" void fn_80341390(void* pMgr, void* pRes);
extern "C" void* fn_801C4790(void* pObj, int a, int b, int c);
extern "C" void fn_801C478C(void* pObj, int a, const char* pName, void* pArg, int b);
extern "C" u32 fn_80340C34(void* pLane);
extern "C" void fn_80316C7C(void* pObj);
extern "C" void* fn_801ADE90(void* pMgr, u8 index);
extern "C" void fn_801DABE8(void* pA, void* pB);
extern "C" void SetupBallManagerLaneObjects__Q27Bowling22RPBowGlobalLaneManagerFPvPv(void* pMgr, void* a, void* b);
extern "C" void fn_803295D0__7BowlingFPQ27Bowling11LaneBvhDataPvPv(void* pLane, void* a, void* b);
extern "C" void fn_8032F2B8(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
extern "C" void fn_803380DC(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
extern "C" void fn_80346440(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
extern "C" void fn_8034C8D4(void*, void*, void*, void*, void*, void*, void*);
extern "C" void fn_8034D094();
extern "C" void fn_8034FAF4(void* pLyt, void* pAccessor, void* pArg, void* pUnk);
extern "C" void fn_80330824(void* pObj, void* value);

// Scene resource creation: retail builds screens, lights, effects, lane objects and sound archives.
extern "C" void fn_80314104(RPBowScene* pScene) {
    fn_80320E00(lbl_804BF9A8);

    RPGrpModelManager* pModelMgr = RPGrpModelManager::GetCurrent();
    CreateLightTexture__19RPSysKokeshiManagerFUc(0);

    void* pBmp = fn_80320D9C(lbl_804BF9A8, lbl_803921D4 + 0x1AE);
    RPGrpDrawPathManager* pPathMgr = pModelMgr->GetDrawPathManager(0);
    fn_801DAABC(*(void**)((u8*)*(void**)((u8*)pPathMgr + 0x18) + 0xC), pBmp);

    fn_80341390(pScene->unkPtr_0xC8, fn_80320D9C(lbl_804BF9A8, lbl_803921D4 + 0x1C9));
    fn_80341390(pScene->unkPtr_0xCC, fn_80320D9C(lbl_804BF9A8, lbl_803921D4 + 0x1DF));

    void* pNew = ::operator new(4);
    if (pNew != NULL) {
        pNew = fn_801C4790(pNew, 3, 0x1090, 0x4000);
    }
    pScene->unkPtr_0xDC = pNew;
    fn_801C478C(pNew, 0, lbl_803921D4 + 0x1ED, *(void**)((u8*)lbl_804BF9A8 + 4), 0x2BE4);

    void* pLaneRes1 = pScene->unkPtr_0xC8->pRes;
    fn_801C478C(pScene->unkPtr_0xDC, 1, lbl_803921D4 + 0x1C9, pLaneRes1,
                (u32)fn_80340C34(pScene->unkPtr_0xC8));
    void* pLaneRes2 = pScene->unkPtr_0xCC->pRes;
    fn_801C478C(pScene->unkPtr_0xDC, 2, lbl_803921D4 + 0x1DF, pLaneRes2,
                (u32)fn_80340C34(pScene->unkPtr_0xCC));

    void* pBreff = fn_80320D9C(lbl_804BF9A8, lbl_803921D4 + 0x200);
    void* pBreft = fn_80320D9C(lbl_804BF9A8, lbl_803921D4 + 0x21C);
    pScene->getEffectCreator()->setEffectResource(pBreff, pBreft);

    fn_80316C7C(pScene->unkPtr_0xF4);
    fn_801DABE8(fn_801ADE90(pModelMgr, 0), fn_80320D9C(lbl_804BF9A8, lbl_803921D4 + 0x238));

    RPSndAudioMgr::instance()->attachArchive(lbl_803921D4 + 0x257, false, NULL);

    RPSndAudioMgr::instance()->loadGroup(0u, NULL, 0);

    void* pCol = fn_80320D9C(lbl_804BF9A8, lbl_803921D4 + 0x26A);
    void* pCol2 = fn_80320D9C(lbl_804BF9A8, lbl_803921D4 + 0x27C);
    if (pScene->mpLanes != NULL) {
        SetupBallManagerLaneObjects__Q27Bowling22RPBowGlobalLaneManagerFPvPv(pScene->mpLanes, pCol, pCol2);
    }
    if (pScene->unkLaneCtx_0xA8 != NULL) {
        fn_803295D0__7BowlingFPQ27Bowling11LaneBvhDataPvPv(*(void**)((u8*)pScene->unkLaneCtx_0xA8 + 8), pCol, pCol2);
    }
    if (pScene->unkLaneCtx_0xAC != NULL) {
        fn_803295D0__7BowlingFPQ27Bowling11LaneBvhDataPvPv(*(void**)((u8*)pScene->unkLaneCtx_0xAC + 8), pCol, pCol2);
    }

    fn_8032F2B8(pScene->unkPtr_0xB4, pScene, pScene->unkPtr_0x114, pScene->unkPtr_0xF4, pScene->unkPtr_0xF8,
                *(void**)((u8*)pScene->unkPtr_0xF4 + 8), pScene->unkPtr_0xEC, pScene->unkPtr_0xFC,
                pScene->unkPtr_0xA0, pScene->mpLanes, pScene->unkPtr_0xE4, pScene->unkPtr_0xB0);
    fn_803380DC(pScene->unkPtr_0xB8, pScene, pScene->unkPtr_0x114, pScene->unkPtr_0xF4, pScene->unkPtr_0xF8,
                *(void**)((u8*)pScene->unkPtr_0xF4 + 8), pScene->unkPtr_0xEC, pScene->unkPtr_0x100,
                pScene->unkPtr_0xA0, pScene->unkLaneCtx_0xA8, pScene->unkPtr_0xE4);
    fn_80346440(pScene->unkPtr_0xBC, pScene, pScene->unkPtr_0x114, pScene->unkPtr_0xF4, pScene->unkPtr_0xF8,
                *(void**)((u8*)pScene->unkPtr_0xF4 + 8), pScene->unkPtr_0xEC, pScene->unkPtr_0x104,
                pScene->unkPtr_0xA0, pScene->unkLaneCtx_0xAC, pScene->unkPtr_0xE4, pScene->unkPtr_0xC8, (void*)1);
    fn_80346440(pScene->unkPtr_0xC0, pScene, pScene->unkPtr_0x114, pScene->unkPtr_0xF4, pScene->unkPtr_0xF8,
                *(void**)((u8*)pScene->unkPtr_0xF4 + 8), pScene->unkPtr_0xEC, pScene->unkPtr_0x108,
                pScene->unkPtr_0xA0, pScene->unkLaneCtx_0xAC, pScene->unkPtr_0xE4, pScene->unkPtr_0xCC, (void*)0);

    fn_8034C8D4(pScene->unkPtr_0xC4, pScene->unkPtr_0xF4, pScene->unkPtr_0xF0, pScene->unkPtr_0xEC,
                *(void**)((u8*)pScene->unkPtr_0xEC + 0x178), *(void**)((u8*)pScene->unkPtr_0xF4 + 8),
                pScene->unkLaneCtx_0xA8);
    fn_8034D094();

    void* pMsgRes = RPSysResourceManager::GetMessageResource(lbl_803921D4 + 0x291);
    pScene->unkPtr_0xE0 = new RPSysMessage(pMsgRes, NULL);
    fn_8034FAF4(lbl_804BFA00, *(void**)((u8*)lbl_804BF9A8 + 0xC),
                RPSysResourceManager::instance()->mpStaticLocalArchive, pScene->unkPtr_0xE0);
    fn_80330824(pScene->unkPtr_0xF8, pScene->unkPtr_0xE0);
}

// ---- fn_803144E0: RPBowScene constructor (0xE14 bytes) ----

extern "C" void fn_80348858(void* pObj);
extern "C" void fn_8031C0D4(void* pCamera, void* pScreen, void* pObj);
extern "C" void fn_8034FBE8(void* pMgr, int a, int b, void* pScreen, int c, int d, int e);
extern "C" void fn_801AE1B4(void* pMgr, int a, int b, int c, int d, int e);
extern "C" void fn_803500DC();
extern "C" void fn_801AF58C(void* pRenderer, u32 index, void* pObj);
extern "C" void fn_801AF628(void* pRenderer, u8 index, void* pObj, void* pScreen);
extern "C" void fn_801AF454(void* pRenderer);
extern "C" void fn_8031EBC8(void* pObj, void* pArg);
extern "C" void fn_80318EB0(void* pObj, void* pScene, int a, int b);
extern "C" void fn_8033082C(void* pObj);
extern "C" void fn_80323228(void* pObj);
extern "C" void fn_8032B3AC(void* pObj);
extern "C" void fn_801C48B8();
extern "C" void fn_801C4828(void* pObj, void* pArg);
extern "C" void fn_80327E50();
extern "C" void fn_80330EBC(void* pLanes, void* pArg);
extern "C" void fn_8033AC68(void* pLaneCtx, void* pArg);
extern "C" void fn_80342D60(void* pLaneCtx, void* pArg);
extern "C" void fn_80347CF8(void* pObj);

/**
 * @brief Constructor
 *
 * Builds the screens, the renderer objects, the lane managers and the scene
 * sub-objects, then initializes the menu fields.
 */
// TODO(fork): 97.98% scheduling: the isWide test folds to one unsigned range
// compare, and Unk803CA770 misses the trailing pointer-range check before its
// pinStatus initialization.
extern "C" void fn_803144E0(RPBowScene* pScene) {
    bool isWide = false;
    if (lbl_804BF708 != NULL &&
        (lbl_804BF708->unk08 == 0 || lbl_804BF708->unk08 == 1)) {
        isWide = true;
    }

    fn_80320EA4();

    RPGrpScreen* pScreen1 = new RPGrpScreen();
    RPGrpScreen* pScreen2 = new RPGrpScreen();
    RPGrpScreen* pScreen3 = new RPGrpScreen();
    RPGrpScreen* pScreen4 = new RPGrpScreen(
        0.0f, 0.0f, (f32)EGG::Screen::GetSizeXMax(),
        (f32)(u16)((u32)EGG::Screen::GetSizeYMax() >> 1),
        NULL, EGG::Frustum::CANVAS_LU);
    pScreen3->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    pScreen4->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    pScene->unkPtr_0xF0 = new Unk803CA1C8();
    fn_80348858(pScene->unkPtr_0xF0);

    pScene->unkPtr_0xEC = new Unk803CA2C0();
    fn_8031C0D4(pScene->unkPtr_0xEC, pScreen1, pScene->unkPtr_0xF0);

    RPGrpModelResManager::GetCurrent()->CreateResourceList(0x400);
    RPGrpModelManager* pModelMgr = RPGrpModelManager::GetCurrent();
    fn_803500DC();
    fn_8034FBE8(lbl_804BFA00, 2, 4, pScreen4, 0, 0x1B, 3);
    fn_801AE1B4(pModelMgr, 0, 7, 1, 0, 0);
    fn_801AE1B4(pModelMgr, 1, 0, 1, 0, 0);

    fn_801AF58C(*(void**)((u8*)pScene + 0x2C), 0, pScreen4);
    fn_801AF628(*(void**)((u8*)pScene + 0x2C), 1, pScene->unkPtr_0xEC, pScreen1);
    fn_801AF58C(*(void**)((u8*)pScene + 0x2C), 2, pScreen3);
    fn_801AF58C(*(void**)((u8*)pScene + 0x2C), 3, pScreen3);
    fn_801AF58C(*(void**)((u8*)pScene + 0x2C), 4, pScreen2);
    fn_801AF58C(*(void**)((u8*)pScene + 0x2C), 0x1B, pScreen3);
    fn_801AF454(*(void**)((u8*)pScene + 0x2C));
    *(u8*)(*(u32*)((u8*)*(void**)((u8*)pScene + 0x2C) + 0x18) + 1) = 0;
    *(u8*)(*(u32*)((u8*)*(void**)((u8*)pScene + 0x2C) + 0x1C) + 1) = 1;

    pScene->unk_0xD8 = 0;
    pScene->unkPtr_0xD4 = ::operator new(1);

    pScene->unkPtr_0xE4 = new Unk803CA2D0();
    fn_8031EBC8(pScene->unkPtr_0xE4, pScene->unkPtr_0xD4);

    int arg = 1;
    if (lbl_804BF740 != NULL) {
        arg = fn_801F9410(lbl_804BF740);
        if (arg < 1) {
            arg = 1;
        }
    }

    pScene->unkPtr_0xF4 = new Unk803CA2A8();
    fn_80318EB0(pScene->unkPtr_0xF4, pScene, isWide ? 0 : 1, arg);

    pScene->unkPtr_0xF8 = ::operator new(0x84);
    fn_8033082C(pScene->unkPtr_0xF8);

    pScene->unkPtr_0xA0 = new Unk803CA260();
    fn_80323228(pScene->unkPtr_0xA0);

    pScene->unkPtr_0xFC = new Unk803CA274();
    pScene->unkPtr_0x100 = new Unk803CA200();
    pScene->unkPtr_0x104 = new Unk803CA1E0();
    pScene->unkPtr_0x108 = new Unk803CA1E0();

    fn_8032B3AC(pScene->unkPtr_0xFC);

    pScene->unk_0xD9 = 0;
    fn_801C48B8();
    fn_801C4828(lbl_804BF6C0, pScreen2);

    pScene->mpLanes = NULL;
    pScene->unkLaneCtx_0xA8 = NULL;
    pScene->unkLaneCtx_0xAC = NULL;
    fn_80327E50();

    if (!isWide) {
        pScene->mpLanes = (Bowling::RPBowGlobalLaneManager*)new Unk803CA230();
        fn_80330EBC(pScene->mpLanes, pScene->unkPtr_0xF4);
    } else {
        pScene->unkLaneCtx_0xA8 = (Bowling::LaneContext*)new Bowling::Unk803CA770();
        fn_8033AC68(pScene->unkLaneCtx_0xA8, *(void**)((u8*)pScene->unkPtr_0xF4 + 0xA4));

        pScene->unkLaneCtx_0xAC = new (::operator new(0x2104)) Bowling::LaneContext();
        fn_80342D60(pScene->unkLaneCtx_0xAC, *(void**)((u8*)pScene->unkPtr_0xF4 + 0xA4));
    }

    Unk803CA21C* pManagerContext = new Unk803CA21C();
    pScene->unkPtr_0xB0 = pManagerContext;
    ((Bowling::RPBowManagerContext*)pManagerContext)->Initialize();

    for (int i = 0; i < 2; i++) {
        ((void**)pScene)[0x32 + i] = ::operator new(0x18);
    }

    pScene->unkPtr_0xB4 = new Unk803CA6B0();
    pScene->unkPtr_0xB8 = new Unk803CA758();
    pScene->unkPtr_0xBC = new Unk803CA248();
    pScene->unkPtr_0xC0 = new Unk803CA880();
    pScene->unkPtr_0xC4 = new Unk803CA910();

    pScene->unk_0x10C[0] = 1;
    pScene->unk_0x10C[1] = 0;
    pScene->unk_0x10C[2] = 1;
    pScene->unk_0x10C[3] = 0;
    pScene->unk_0x124 = 1;
    pScene->unk_0x128 = false;
    pScene->unk_0x110 = false;
    pScene->unk_0x111 = true;
    pScene->unk_0x138 = true;
    pScene->unk_0x12C = -1;
    pScene->unk_0x130 = -1;
    pScene->unk_0x134 = 1;
    pScene->unk_0x112 = false;

    pScene->unkPtr_0x114 = ::operator new(0x1C);
    fn_80347CF8(pScene->unkPtr_0x114);

    RPSndAudioMgr::instance()->configureMiniGame(2);

    Unk803C3860* pHook = new BowSceneSndHook();
    pScene->unkPtr_0xD0 = pHook;
    pHook->vf0C(0);
}
