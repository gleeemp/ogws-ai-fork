#include <types.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytWipeReplay.h>
#include <Pack/RPGraphics/RPGrpCaptureTexture.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RPUtlState.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPGraphics/RPGrpTexture.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPUtility/RPUtlDohMath.h>
#include <nw4r/math.h>
#include <nw4r/ut/ut_Color.h>
#include <egg/gfxe/eggDrawGX.h>
#include <egg/gfxe/eggScreen.h>
#include <egg/gfxe/eggTextureBuffer.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPGraphics/RPGrpLightManager.h>
#include <Pack/RPKernel/RPSysHomeMenuMgr.h>
#include <revolution/GX.h>
#include <revolution/MTX.h>

// Declarations of functions defined in other units
struct WipeObj;

class RPSysEffect;
extern "C" void fn_801F3314(WipeObj* pObj);

// Declarations of data defined in other units
extern "C" {
}

/**
 * @brief Interface of the object linked from a wipe object at 0x48
 */
class WipeModel { // fabricated: the real class is not identified
public:
    virtual void vf08() = 0;                   // at 0x8
    virtual void vf0C() = 0;                   // at 0xC
    virtual void vf10() = 0;                   // at 0x10
    virtual void vf14() = 0;                   // at 0x14
    virtual void vf18() = 0;                   // at 0x18
    virtual void vf1C() = 0;                   // at 0x1C
    virtual void SetVisible(bool visible) = 0; // at 0x20
};

/**
 * @brief Common members of the wipe layout objects
 */
struct WipeObj {
    // total size: 0x5C
    u8 pad_0x00[0x4];   // offset 0x0, size 0x4
    RPUtlStateBase<EWipeState> mState; // at 0x4
    u8 pad_0x20[0x4];   // offset 0x20, size 0x4
    s16 field_0x24;    // offset 0x24, size 0x2
    s8 field_0x26;     // offset 0x26, size 0x1
    u8 pad_0x27[0x5];   // offset 0x27, size 0x5
    union {
        struct {
            void* field_0x2C; // offset 0x2C, size 0x4
            f32 field_0x30;   // offset 0x30, size 0x4
        };
        struct {
            s16 field_0x2C16;   // offset 0x2C, size 0x2
            RPSportsWipeId mId; // at 0x2E
            u8 pad_0x32[2];     // offset 0x32, size 0x2
        };
    };
    f32 field_0x34;    // offset 0x34, size 0x4
    union {
        void* mpModels[2]; // at 0x38
        struct {
            s32 field_0x38; // offset 0x38, size 0x4
            s32 field_0x3C; // offset 0x3C, size 0x4
        };
        struct {
            u8 pad_0x38[0x6]; // offset 0x38, size 0x6
            u8 field_0x3E;    // offset 0x3E, size 0x1
            u8 field_0x3F;    // offset 0x3F, size 0x1
        };
        struct {
            u8 pad_0x38b[0x4]; // offset 0x38, size 0x4
            u16 field_0x3C16;  // offset 0x3C, size 0x2
        };
        struct {
            u8 pad_0x38c[0x7];  // offset 0x38, size 0x7
            s8 mViewIndices[2]; // at 0x3F
        };
        struct {
            u8 pad_0x38d[0x8]; // offset 0x38, size 0x8
            u8 field_0x40;     // offset 0x40, size 0x1
        };
        u8 pad_0x41[3]; // at 0x41
    };
    s32 field_0x44;    // offset 0x44, size 0x4
    union {
        WipeModel* field_0x48;  // offset 0x48, size 0x4
        RPSysEffect* mpEffect;  // at 0x48
    };
    u8 pad_0x4C[0x8];   // offset 0x4C, size 0x8
    union {
        struct {
            f32 field_0x54; // offset 0x54, size 0x4
            s32 field_0x58; // offset 0x58, size 0x4
        };
        struct {
            RPGrpScreen* mppScreens[2]; // at 0x54
        };
    };
    union {
        RPSysEffect* mppEffects[6];       // at 0x5C
        RPGrpModel* mppModels[2][10][8]; // at 0x5C
    };
};

/**
 * @brief Entry of the wipe layout table
 */
struct WipeEntry {
    u8 pad_0x00[0x4];  // at 0x0
    void* field_0x04;  // at 0x4
    u8 field_0x08;    // at 0x8
    u8 pad_0x09[0xF];  // at 0x9
};

/**
 * @brief Fields captured by the wipe layout, as two groups of two
 */
struct WipeCapture {
    u8 pad_0x00[0x3F];   // at 0x0
    s8 field_0x3F[1];    // at 0x3F
    u8 pad_0x40[0x4];    // at 0x40
    void* field_0x44[1]; // at 0x44
};

/**
 * @brief Object linked from a wipe object at 0x2C
 */
struct WipeTarget {
    u8 pad_0x00[0x8]; // at 0x0
    u16 field_0x08;  // at 0x8
};

// Extern Data
extern RPGrpView* spCurrentView__13RPGrpRenderer;

extern s32 lbl_804BDC0C;
extern u8 lbl_804BF615;
extern u8 lbl_804C2044;
extern u8 lbl_804C2045;
extern u8 lbl_804C2046;
extern u8 lbl_804C2047;
extern "C" void fn_801F3780(WipeReplayObj* pObj);
extern s32 sTVMode__Q23EGG6Screen;
extern u16 sTVModeWidths__Q23EGG6Screen;
extern const f32 lbl_804C2050;

/**
 * @brief Gets the entry at an index of the wipe object's layout table
 *
 * @param pObj Object
 * @param index Entry index, -1 when the object points at no entry
 */
static inline void* GetWipeEntry(WipeObj* pObj, s16 index) {
    return index != -1 ? ((WipeEntry*)*(void**)pObj)[index].field_0x04 : NULL;
}

/**
 * @brief Gets the entry the wipe object currently points at
 *
 * @param pObj Object
 */
static inline void* GetWipeEntry(WipeObj* pObj) {
    return GetWipeEntry(pObj, pObj->field_0x24);
}

// ---------------------------------------------------------------------------
// fn_801F2430 / fn_801F27E8: wipe model setup (attempts, not matched yet)
// ---------------------------------------------------------------------------

extern "C" {
extern void* spInstance__20RPSysResourceManager;
extern void* spCurrent__20RPGrpModelResManager;

extern void** lbl_804BDCE0[2];
extern char* const lbl_804BDCF0;
extern char* lbl_804BDCF8[2];

extern const u16 lbl_804C2048[2];
extern const u32 lbl_80387E88[];

extern char* lbl_803C2AC0[2][10];
extern u8 lbl_803C2B10[];

extern void* GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
    void* pArchive, const char* pName, u32* pSize);
extern u32 CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(
    void* pSelf, s32 type, void* pBinary, u32 arg);
extern void* Construct__10RPGrpModelFUsPCcUcUlUl(u16 handle, const char* pName,
                                                 u8 viewNo, u32 typeOption,
                                                 u32 bufferOption);
extern void CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(void* pAnm,
                                                                  s32 anm, u16 num);
extern bool HasFile__20RPGrpModelResManagerCFQ220RPGrpModelResManager4TypeUsPCc(
    void* pSelf, u32 type, u16 handle, const char* pName);
}

extern char* const lbl_803C29F8[];
extern char* lbl_803C2A40[];
extern "C" int sprintf(char* pBuf, const char* pFormat, ...);
extern const char* lbl_803C2B20[];
extern "C" u32 lbl_803C29D4[];

// ---------------------------------------------------------------------------
// fn_801F3780 / fn_801F3D5C: wipe layout update and construction
// ---------------------------------------------------------------------------

extern u16 sTVModeHeights__Q23EGG6Screen;
extern char* lbl_804BDCC0[2];
extern char* lbl_804BDCC8[2];
extern char* lbl_804BDCD0[2];
extern char* lbl_803C29E0[];

/**
 * @brief Updates the wipe layout's screen, model and effects
 *
 * @param pObj Object
 */
/**
 * @brief Sets one local axis of a matrix from a base vector
 */
static void MTX34SetBaseInline(nw4r::math::MTX34* pMtx, int axis,
                               const nw4r::math::VEC3* pBase) {
    if (pBase != NULL) {
        pMtx->m[0][axis] = pBase->x;
        pMtx->m[1][axis] = pBase->y;
        pMtx->m[2][axis] = pBase->z;
    }
}

// Declarations of functions defined in other units
extern const u16 lbl_804C2040[2];

// Slot ranges of the two kinds of state object, one entry per value of the
// first entry's type byte
static const s16 sFirstSlotA[6] = {4, 0, 8, 12, 15, 0};

static const s16 sLastSlotA[6] = {7, -1, 11, 14, 17, 0};
static const s16 sFirstSlotB[6] = {0, 0, 0, 0, 0, 0};
static const s16 sLastSlotB[6] = {-1, -1, -1, 1, -1, 0};
extern void* spCurrent__13RPGrpRenderer;
extern void* spCurrentScreen__13RPGrpRenderer;
extern void* spInstance__16RPSysHomeMenuMgr;
struct UnkSub;

/**
 * @brief Data before the vtable of the objects driven by this unit
 */
class UnkSubVtBase {
public:
    u8 pad_00[0x28]; // at 0x0
};

/**
 * @brief Virtual interface of the objects driven by this unit (vtable at 0x28)
 */
class UnkSubVt : public UnkSubVtBase {
public:
    virtual void unk08();               // at 0x8
    virtual void unk0C();               // at 0xC
    virtual void unk10();               // at 0x10
    virtual void unk14();               // at 0x14
    virtual void unk18();               // at 0x18
    virtual void unk1C(u8 idx, s32 arg); // at 0x1C
    virtual void unk20();               // at 0x20
    virtual s32 unk24(s32 arg);         // at 0x24
    virtual void unk28(s32 arg);        // at 0x28
};

/**
 * @brief State of the objects driven by this unit
 */
enum EUnkSubState {
    EUnkSubState_None = -1,
    EUnkSubState_Idle,
    EUnkSubState_Active,
};

/**
 * @brief Pair of values given to fn_801F4D44 for each side
 */
struct UnkPair {
    s32 mValues[2]; // at 0x0
};

/**
 * @brief State object driven by this unit
 */
struct UnkSub {
    s32 m00;            // at 0x0
    RPUtlStateBase<EUnkSubState> mState; // at 0x4
    u8 pad_20[4];       // at 0x20
    s16 m24;            // at 0x24
    s8 m26;             // at 0x26
    void* mpVtbl;       // at 0x28
    s16 m2C;            // at 0x2C
    u8 m2E;             // at 0x2E
    u8 m2F;             // at 0x2F
    union {
        struct {
            u8 m30;         // at 0x30
            u8 m31;         // at 0x31
            u8 pad_32[2];   // at 0x32
        };
        f32 m30f;           // at 0x30
    };
    f32 m34;            // at 0x34
    u8 pad_38[7];       // at 0x38
    u8 m3F;             // at 0x3F
    u8 m40;             // at 0x40
    s8 m41;             // at 0x41
    u8 pad_42[2];       // at 0x42
    union {
        struct {
            u32 m44; // at 0x44
            u32 m48; // at 0x48
            u32 m4C; // at 0x4C
            u32 m50; // at 0x50
            u32 m54; // at 0x54
            u32 m58; // at 0x58
        };
        struct {
            s32 mOut; // at 0x44
            s32 mIn;  // at 0x48
        } mPair[2];
        struct {
            u32 pad_44[2];           // at 0x44
            RPGrpScreen* mppIn[2];   // at 0x4C
            RPGrpScreen* mppOut[2];  // at 0x54
        };
    };
};

/**
 * @brief Interface of the wipe objects held in the slots (vtable at 0x28)
 */
class Unk801F44C4Wipe : public UnkSubVtBase {
public:
    virtual void unk08();                                  // at 0x8
    virtual void unk0C();                                  // at 0xC
    virtual void unk10();                                  // at 0x10
    virtual void unk14();                                  // at 0x14
    virtual void unk18(u8 idx, s32 arg, const u8* pColor); // at 0x18
    virtual void unk1C(u8 idx, u8 arg);                    // at 0x1C
};

/**
 * @brief One view of the object, with the objects currently running on it
 */
struct UnkEntry {
    RPGrpView* mpView;     // at 0x0
    u8 m04;                // at 0x4
    u8 m05;                // at 0x5
    u8 pad_06[2];          // at 0x6
    RPGrpCamera* mp08;     // at 0x8
    RPGrpScreen* mpScreen; // at 0xC
    u16 m10;               // at 0x10
    s16 m12;               // at 0x12
    s16 m14;               // at 0x14
    u8 pad_16[2];          // at 0x16
};

/**
 * @brief Object driven by this unit
 */
struct Unk801F44C4 {
    union {
        Unk801F44C4* mpEntries; // at 0x0 (object holding the views)
        struct {
            u8 m00;               // at 0x0 (type, selects the slot ranges)
            u8 m01;               // at 0x1 (next id to replace)
            u8 m02;               // at 0x2
            u8 m03;               // at 0x3
            UnkEntry mEntries[3]; // at 0x4
        };
        struct {
            u8 pad_00[0x20]; // at 0x0
            void* mpVtbl20;  // at 0x20
            s16 m24;         // at 0x24
            s8 m26;          // at 0x26
            void* mpVtbl28;  // at 0x28
            s16 m2C;         // at 0x2C
            u8 m2E;          // at 0x2E
            u8 m2F;          // at 0x2F
            u8 m30;          // at 0x30
            u8 m31;          // at 0x31
            u8 pad_32[2];    // at 0x32
            f32 m34;         // at 0x34
            UnkSub* mp38;    // at 0x38
            union {
                EGG::Screen* mpScreen; // at 0x3C
                struct {
                    u8 pad_3C[2]; // at 0x3C
                    u8 m3E;       // at 0x3E
                    u8 pad_3F;    // at 0x3F
                } mPtrView;
            };
            u8 m40;       // at 0x40
            s8 m41;       // at 0x41
            u8 pad_42[2]; // at 0x42
            s32 m44;      // at 0x44
        } mView;
    };
    UnkSub* mp4C;    // at 0x4C
    UnkSub* mp50;    // at 0x50
    union {
        RPSportsWipePanel* mp54; // at 0x54
        WipeReplayObj* mpReplay; // at 0x54 (same object, its concrete view)
    };
    UnkSub* mp58[3]; // at 0x58
    u32 unk64[15];   // at 0x64 (words fn_801F67CC clears; usage unknown)
    UnkSub* mpA0[2]; // at 0xA0
    UnkSub* mpA8;    // at 0xA8
    s32 mAC;         // at 0xAC
    u8 mB0;          // at 0xB0
    u8 pad_B1[3];    // at 0xB1
    void* mpB4;      // at 0xB4
};

// Names of the model, colour animation and character animation resources
static const char* sReplayModelNames[3] = {
    "G3D/wipe_replay.brres",
    "G3D/bwg_strike_model.brres",
    "G3D/bwg_strike_model.brres",
};

static const char* sReplayColorNames[3] = {
    "wipe_replay",
    "strike0",
    "strike1",
};

static const char* sReplayChrNames[3] = {
    "wipe_replay",
    "strike",
    "strike",
};

extern u8 lbl_803C2C68[];
extern u8 lbl_803C2D08[];
extern const char lbl_80387EA0[];

// Declarations of functions defined in other units
extern "C" void* fn_801ADE90(RPGrpModelManager* pManager, u8 index);

// Declarations of functions defined in other units
extern void* spCurrent__17RPGrpModelManager;

extern "C" void fn_801AE1B4(void* pManager, u32 index, u32 p1, u32 p2,
                            u32 p3, u32 p4);

extern "C" void fn_801AF628(void* pRenderer, u8 viewNo, RPGrpCamera* pCamera,
                           RPGrpScreen* pScreen);

// fabricated
static inline void ResetScreen(EGG::Screen* pScreen, f32 width, f32 height) {
    pScreen->SetPositionX(0.0f);
    pScreen->SetPositionY(0.0f);
    pScreen->SetSizeX(width);
    pScreen->SetSizeY(height);
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
}

// fabricated
static inline bool IsBusy(const RPSportsWipeState* p) {
    return p->mState.mState == 1 || p->mState.mNextState == 1;
}

// fabricated
static inline s32 IsShown(const RPSportsWipeState* p) {
    s32 flag = 0;
    if (!IsBusy(p)) {
        if (p->mUnk26 == 1) {
            flag = 1;
        }
    }
    return flag;
}

/**
 * @brief Finds the slot that holds an id, or gives the id the next slot
 *
 * @param pObj Object
 * @param id Slot id
 * @return Slot index
 */
// fabricated
static inline u8 GetEntryIndex(Unk801F44C4* pObj, u32 id) {
    for (s32 i = 0; i < 3; i++) {
        if (id == pObj->mEntries[i].m05) {
            return i;
        }
    }

    s32 index = pObj->m01;
    pObj->mEntries[index].m05 = id;
    pObj->m01 = (pObj->m01 + 1) % 3;
    return index;
}

// fabricated
static inline void AttachViews(WipeReplayObj* pSub, u8 viewA, u8 viewB) {
    pSub->field_0x3F = viewA;
    pSub->field_0x40 = viewB;

    for (s32 i = 0; i < 2; i++) {
        pSub->mpOut[i] = RPGrpRenderer::GetCurrent()
                              ->GetView(static_cast<u8>(*(&pSub->field_0x3F + i)))
                              ->AttachScreen(pSub->mpScreen[i]);

        pSub->mpScreen[i]->SetFovy(pSub->mpOut[i]->GetFovy());
        pSub->mpScreen[i]->SetNearZ(pSub->mpOut[i]->GetNearZ());
        pSub->mpScreen[i]->SetFarZ(pSub->mpOut[i]->GetFarZ());
    }
}

/**
 * @brief Gets the state object of one slot
 */
static inline RPSportsWipeRoundObj* GetState(Unk801F44C4* pObj, s16 slot) {
    return (RPSportsWipeRoundObj*)pObj->mpA0[slot];
}

// fabricated
static inline bool IsVisible(const RPSportsWipeState* pObj) {
    s32 index = pObj->mUnk24;
    if (index >= 0) {
        const RPSportsWipeEntry* pEntry = pObj->mpEntries + index;
        return pEntry->mUnk8 == lbl_804BF615;
    }
    return false;
}

class Unk801F469C : public RPSportsWipePanel {
public:
    Unk801F469C(RPSportsWipeEntry* pEntries);

    virtual void Reset(); // at 0xC
    virtual void Draw();  // at 0x14
    virtual void unk24(); // at 0x24
    virtual void unk28(); // at 0x28

    s16 mUnk2C;                     // at 0x2C
    u8 mId[4];                      // at 0x2E (colour blended with the wipe)
    char unk32[0x34 - 0x32];         // at 0x32
    f32 mUnk34;                     // at 0x34 (blend of mId towards 255.0f)
    RPGrpCaptureTexture* mpCapture; // at 0x38 (texture the draw pass shows)
    RPGrpScreen* mpScreen;          // at 0x3C (screen the texture was captured from)
};

// The screen and its capture texture are part of construction: retail skips
// both when the allocation fails
inline Unk801F469C::Unk801F469C(RPSportsWipeEntry* pEntries)
    : RPSportsWipePanel(pEntries) {
    mpScreen = new RPGrpScreen(RPGrpScreen::GetRootScreen());
    mpCapture = new RPGrpCaptureTexture(mpScreen, GX_TF_RGB565, 0);
}

// fabricated
static inline f32 Blend(f32 rate, f32 from, f32 to) {
    return from * (1.0f - rate) + to * rate;
}

extern "C" void fn_801F6A3C() {}

extern "C" void* fn_801F69FC(void* pMem, s32 flag) {
    if (pMem != NULL && flag > 0) {
        ::operator delete(pMem);
    }
    return pMem;
}

extern "C" void* fn_801F69BC(void* pMem, s32 flag) {
    if (pMem != NULL && flag > 0) {
        ::operator delete(pMem);
    }
    return pMem;
}

extern "C" void* fn_801F697C(void* pMem, s32 flag) {
    if (pMem != NULL && flag > 0) {
        ::operator delete(pMem);
    }
    return pMem;
}

extern "C" s32 fn_801F6974() {
    return 0;
}

extern "C" void* fn_801F6934(void* pMem, s32 flag) {
    if (pMem != NULL && flag > 0) {
        ::operator delete(pMem);
    }
    return pMem;
}

extern "C" void fn_801F6930() {}

extern "C" void* fn_801F68F0(void* pMem, s32 flag) {
    if (pMem != NULL && flag > 0) {
        ::operator delete(pMem);
    }
    return pMem;
}

extern "C" void fn_801F68EC() {}

extern "C" void* fn_801F68AC(void* pMem, s32 flag) {
    if (pMem != NULL && flag > 0) {
        ::operator delete(pMem);
    }
    return pMem;
}

extern "C" void fn_801F68A8() {}

/**
 * @brief Initialises the object of this unit
 */
extern "C" Unk801F44C4* fn_801F67CC(Unk801F44C4* pObj, u8 arg) {
    pObj->m00 = arg;
    s16 neg = -1;
    pObj->m02 = 0;
    pObj->mp4C = NULL;
    pObj->mp50 = NULL;
    pObj->mp54 = NULL;
    pObj->mpA8 = NULL;
    pObj->mAC = 0;
    pObj->mpB4 = NULL;
    for (int i = 0; i < 3; i++) {
        pObj->mEntries[i].m04 = 0;
        pObj->mEntries[i].m05 = 0;
        pObj->mEntries[i].mp08 = NULL;
        pObj->mEntries[i].mpScreen = NULL;
        pObj->mEntries[i].mpView = NULL;
        pObj->mEntries[i].m10 = 0;
        pObj->mEntries[i].m12 = neg;
        pObj->mEntries[i].m14 = neg;
    }
    pObj->mp58[0] = NULL;
    pObj->mp58[1] = NULL;
    pObj->mp58[2] = NULL;
    pObj->unk64[0] = 0;
    pObj->unk64[1] = 0;
    pObj->unk64[2] = 0;
    pObj->unk64[3] = 0;
    pObj->unk64[4] = 0;
    pObj->unk64[5] = 0;
    pObj->unk64[6] = 0;
    pObj->unk64[7] = 0;
    pObj->unk64[8] = 0;
    pObj->unk64[9] = 0;
    pObj->unk64[10] = 0;
    pObj->unk64[11] = 0;
    pObj->unk64[12] = 0;
    pObj->unk64[13] = 0;
    pObj->unk64[14] = 0;
    pObj->mpA0[0] = NULL;
    pObj->mpA0[1] = NULL;
    return pObj;
}

extern "C" void fn_801F67C8() {}

/**
 * @brief Sets up one camera and screen per entry and gives each its view
 *
 * @param pObj Object
 * @param arg1 First entry's view index
 * @param arg2 Second entry's view index
 * @param arg3 Third entry's view index
 */
extern "C" void fn_801F6680(Unk801F44C4* pObj, u8 arg1, u8 arg2, u8 arg3) {
    pObj->mEntries[0].m04 = arg1;
    pObj->mEntries[1].m04 = arg2;
    pObj->mEntries[2].m04 = arg3;

    if (arg1 < arg2 && arg1 < arg3) {
        pObj->m02 = arg1;
    } else if (arg2 < arg1 && arg2 < arg3) {
        pObj->m02 = arg2;
    } else {
        pObj->m02 = arg3;
    }

    fn_801AE1B4(spCurrent__17RPGrpModelManager, 7, 0, 3, 0, 0);

    for (s32 i = 0; i < 3; i++) {
        pObj->mEntries[i].m05 = 0;
        pObj->mEntries[i].mp08 = new RPGrpCamera();

        RPGrpScreen* pScreen = new RPGrpScreen();

        pObj->mEntries[i].mpScreen = pScreen;
        fn_801AF628(spCurrent__13RPGrpRenderer, pObj->mEntries[i].m04, pObj->mEntries[i].mp08,
                    pScreen);

        RPGrpView* pView =
            ((RPGrpRenderer*)spCurrent__13RPGrpRenderer)->GetView(pObj->mEntries[i].m04);
        pObj->mEntries[i].mpView = pView;
        pObj->mEntries[i].mpView->SetDrawScene(7);
        pObj->mEntries[i].mpView->SetFlags(RPGrpView::EFlag_FillBufferTexture);
        pObj->mEntries[i].m10 = 0;
    }
}

/**
 * @brief Builds the wipe objects of this layout screen
 *
 * @param pObj Object
 */
extern "C" void fn_801F63CC(Unk801F44C4* pObj) {
    RPGrpModelResManager* pMgr = RPGrpModelResManager::GetCurrent();
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        RPSysResourceManager::instance()->GetStaticCommonArchive(),
        lbl_80387EA0 + 0x602, NULL);
    RPGrpHandle handle = pMgr->CreateData(
        RPGrpModelResManager::Type_ResFile, pFile, 0);

    RPGrpLightManager* pLightMgr =
        (RPGrpLightManager*)fn_801ADE90(RPGrpModelManager::GetCurrent(), 7);

    pLightMgr->LoadScnLight(handle, lbl_80387EA0 + 0x617, 0.0f, -1);

    Unk801F469C* pCapture = new Unk801F469C((RPSportsWipeEntry*)pObj);

    pObj->mp4C = (UnkSub*)pCapture;

    {
        RPSportsWipeReplayObj* pReplay =
            new RPSportsWipeReplayObj((RPSportsWipeEntry*)pObj);

        pObj->mp50 = (UnkSub*)pReplay;
    }

    if (pObj->m00 == 3 || pObj->m00 == 0) {
        pObj->mpReplay = new WipeReplayObj((RPSportsWipeEntry*)pObj);
    }

    {
        for (s32 i = sFirstSlotA[pObj->m00]; i <= sLastSlotA[pObj->m00]; i++) {
            pObj->mp58[i] = (UnkSub*)new RPSportsWipeEffectObj(
                (RPSportsWipeEntry*)pObj, i);
        }

        for (s32 i = 0; i <= 3; i++) {
            pObj->mp58[i] = (UnkSub*)new RPSportsWipeEffectObj(
                (RPSportsWipeEntry*)pObj, i);
        }

        for (s32 i = sFirstSlotB[pObj->m00]; i <= sLastSlotB[pObj->m00]; i++) {
            pObj->mpA0[i] = (UnkSub*)new RPSportsWipeRoundObj(
                (RPSportsWipeEntry*)pObj, i);
        }
    }

    if (pObj->m00 == 0) {
        pObj->mpA8 =
            (UnkSub*)new RPSportsWipeNumberObj((RPSportsWipeEntry*)pObj);
    }
}

/**
 * @brief Resets the screens and state objects of this unit
 */
extern "C" void fn_801F60F4(Unk801F44C4* pObj) {
    for (int i = 0; i < 3; i++) {
        pObj->mEntries[i].m05 = 0;
        pObj->mEntries[i].mp08->Identity();

        ResetScreen((EGG::Screen*)pObj->mEntries[i].mpScreen, (f32)EGG::Screen::GetSizeXMax(), (f32)EGG::Screen::GetSizeYMax());

        pObj->mEntries[i].mpView->ClearFlags(RPGrpView::EFlag_SysCalc);
        pObj->mEntries[i].m10 = 0;
    }

    ((Unk801F44C4Wipe*)pObj->mp4C)->unk0C();
    ((Unk801F44C4Wipe*)pObj->mp50)->unk0C();
    if (pObj->mp54 != NULL) {
        pObj->mp54->Reset();
    }

    {
        s32 i;

        for (i = sFirstSlotA[pObj->m00]; i <= sLastSlotA[pObj->m00]; i++) {
            ((Unk801F44C4Wipe*)pObj->mp58[i])->unk0C();
        }

        for (i = 0; i <= 3; i++) {
            ((Unk801F44C4Wipe*)pObj->mp58[i])->unk0C();
        }

        for (i = sFirstSlotB[pObj->m00]; i <= sLastSlotB[pObj->m00]; i++) {
            ((Unk801F44C4Wipe*)pObj->mpA0[i])->unk0C();
        }
    }

    if (pObj->mpA8 != NULL) {
        ((Unk801F44C4Wipe*)pObj->mpA8)->unk0C();
    }

    pObj->m01 = 0;
    pObj->mAC = 0;
    pObj->mB0 = 0;
}

/**
 * @brief Updates the screens of the three entries
 */
extern "C" void fn_801F5C00(Unk801F44C4* pObj) {
    for (int i = 0; i < 3; i++) {
        UnkEntry* pEntry = &pObj->mEntries[i];

        if (pEntry->m10 != 0) {
            RPGrpView* pView =
                ((RPGrpRenderer*)spCurrent__13RPGrpRenderer)->GetView(pEntry->m05);

            pEntry->mpScreen->CopyFromAnother(*pView->GetEnableScreen());
            pEntry->mpScreen->SetNearZ(1.0f);
            pEntry->mpScreen->SetFovy(45.0f);
            pEntry->mpScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);

            if (pEntry->m10 & 1) {
                pEntry->mpScreen->SetFovy(45.0f);

                {
                    UnkSub* pSub = pObj->mp4C;
                    s32 busy = pSub->mState.mState == EUnkSubState_Active || pSub->mState.mNextState == EUnkSubState_Active;
                    if (busy == 0) {
                        pEntry->m10 &= ~1;
                    }
                }
            }

            if (pEntry->m10 & 2) {
                pEntry->mpScreen->SetFovy(45.0f);

                {
                    UnkSub* pSub = pObj->mp50;
                    s32 busy = pSub->mState.mState == EUnkSubState_Active || pSub->mState.mNextState == EUnkSubState_Active;
                    if (busy == 0) {
                        pEntry->m10 &= ~2;
                    }
                }
            }

            if (pEntry->m10 & 4) {
                pEntry->mpScreen->SetFovy(45.0f);

                {
                    RPSportsWipeState* pSub = pObj->mp54;
                    s32 flag = IsShown(pSub);

                    if (flag != 0) {
                        pEntry->m10 &= ~4;
                    }
                }
            }

            if (pEntry->m10 & 8) {
                UnkSub* pSub = pObj->mp58[pEntry->m12];
                s32 busy = pSub->mState.mState == EUnkSubState_Active || pSub->mState.mNextState == EUnkSubState_Active;
                if (busy == 0) {
                    pEntry->m10 &= ~8;
                    pEntry->m12 = -1;
                }
            }

            if (pEntry->m10 & 0x10) {
                UnkSub* pSub = pObj->mpA0[pEntry->m14];
                s32 busy = pSub->mState.mState == EUnkSubState_Active || pSub->mState.mNextState == EUnkSubState_Active;
                if (busy == 0) {
                    pEntry->m10 &= ~0x10;
                    pEntry->m14 = -1;
                }
            }

            if (pEntry->m10 & 0x20) {
                UnkSub* pSub = pObj->mpA8;
                s32 busy = pSub->mState.mState == EUnkSubState_Active || pSub->mState.mNextState == EUnkSubState_Active;
                if (busy == 0) {
                    pEntry->m10 &= ~0x20;
                }
            }
        } else {
            pEntry->mpView->ClearFlags(RPGrpView::EFlag_SysCalc);
        }
    }

    ((Unk801F44C4Wipe*)pObj->mp4C)->unk10();
    ((Unk801F44C4Wipe*)pObj->mp50)->unk10();
    if (pObj->mp54 != NULL) {
        pObj->mp54->Calc();
    }

    {
        s32 i;

        for (i = sFirstSlotA[pObj->m00]; i <= sLastSlotA[pObj->m00]; i++) {
            ((Unk801F44C4Wipe*)pObj->mp58[i])->unk10();
        }

        for (i = 0; i <= 3; i++) {
            ((Unk801F44C4Wipe*)pObj->mp58[i])->unk10();
        }

        for (i = sFirstSlotB[pObj->m00]; i <= sLastSlotB[pObj->m00]; i++) {
            ((Unk801F44C4Wipe*)pObj->mpA0[i])->unk10();
        }
    }

    if (pObj->mpA8 != NULL) {
        ((Unk801F44C4Wipe*)pObj->mpA8)->unk10();
    }
}

/**
 * @brief Draws or captures based on the global state
 */
extern "C" void fn_801F5724(Unk801F44C4* pObj) {
    ((Unk801F44C4Wipe*)pObj->mp4C)->unk14();
    ((Unk801F44C4Wipe*)pObj->mp50)->unk14();
    if (pObj->mp54 != NULL) {
        pObj->mp54->Draw();
    }

    s32 state = lbl_804BDC0C;

    if (state == 1) {
        s32 i;

        for (i = sFirstSlotA[pObj->m00]; i <= sLastSlotA[pObj->m00]; i++) {
            ((UnkSubVt*)pObj->mp58[i])->unk18();
        }

        for (i = 0; i <= 3; i++) {
            ((UnkSubVt*)pObj->mp58[i])->unk18();
        }

        for (i = sFirstSlotB[pObj->m00]; i <= sLastSlotB[pObj->m00]; i++) {
            ((UnkSubVt*)pObj->mpA0[i])->unk18();
        }

        if (pObj->mpA8 != NULL) {
            ((UnkSubVt*)pObj->mpA8)->unk18();
        }
    } else if (state == 0) {
        if (((RPSysHomeMenuMgr*)spInstance__16RPSysHomeMenuMgr)->isActive()) {
            if (pObj->mB0 == 0) {
                pObj->mAC = 0;

                RPGrpView* pView;

                for (int i = 0; i < 0x1F; i++) {
                    pView = ((RPGrpRenderer*)spCurrent__13RPGrpRenderer)->GetView((u8)i);

                    if (pView != NULL && pView->IsSysCalc()) {
                        pObj->mAC |= 1 << i;
                    }
                }
                return;
            }

            RPGrpView* pView;

            for (int i = 0; i < 0x1F; i++) {
                pView = ((RPGrpRenderer*)spCurrent__13RPGrpRenderer)->GetView((u8)i);

                if (pView != NULL && (pObj->mAC & (1 << i)) != 0) {
                    pView->ClearFlags(RPGrpView::EFlag_SysCalc);
                }
            }
            return;
        }

        if (pObj->mB0 != 0) {
            pObj->mB0 = 0;
            ((EGG::TextureBuffer*)pObj->mpB4)->free();
            pObj->mpB4 = NULL;
        }
    } else if (lbl_804BF615 == 0x1F) {
        if (state == 2) {
            if (((RPSysHomeMenuMgr*)spInstance__16RPSysHomeMenuMgr)->isActive()) {
                EGG::Screen* pScreen = (EGG::Screen*)spCurrentScreen__13RPGrpRenderer;

                if (pObj->mB0 == 0) {
                    pObj->mB0 = 1;

                    const EGG::Screen::DataEfb& data = pScreen->GetDataEfb();
                    EGG::TextureBuffer* pTex;

                    pTex = EGG::TextureBuffer::alloc((u16)data.vp.width,
                                                     (u16)data.vp.height, GX_TF_RGBA8);
                    pObj->mpB4 = pTex;
                    pTex->capture((u16)data.vp.x, (u16)data.vp.y, false, -1);
                    return;
                }

                {
                    EGG::Screen screen(*pScreen);
                    nw4r::math::MTX34 mtx;

                    screen.SetNearZ(0.0f);
                    screen.SetFarZ(1.0f);
                    screen.SetCanvasMode(EGG::Frustum::CANVAS_LU);
                    screen.SetProjectionType(EGG::Frustum::PROJ_ORTHO);
                    screen.EGG::Screen::SetProjectionGX();
                    EGG::DrawGX::BeginDrawScreen(true, true, true);
                    GXInvalidateTexAll();
                    ((EGG::TextureBuffer*)pObj->mpB4)->load(GX_TEXMAP0);
                    PSMTXScale(mtx, (f32)pScreen->GetWidth(), (f32)pScreen->GetHeight(), 1.0f);
                    EGG::DrawGX::DrawScreenTexture(mtx, EGG::DrawGX::WHITE);
                    return;
                }
            }
        } else if (state == 3) {
            if (pObj->mB0 != 0) {
                RPGrpView* pView;

                for (int i = 0; i < 0x1F; i++) {
                    pView = ((RPGrpRenderer*)spCurrent__13RPGrpRenderer)->GetView((u8)i);

                    if (pView != NULL && (pObj->mAC & (1 << i)) != 0) {
                        pView->SetFlags(RPGrpView::EFlag_SysCalc);
                    }
                }
            }
        }
    }
}

/**
 * @brief Sets a flag of the state object of a slot
 */
extern "C" void fn_801F5634(Unk801F44C4* pObj, u8 id, s32 value,
                            const u8* pColor) {
    u8 index = GetEntryIndex(pObj, id);
    ((Unk801F44C4Wipe*)pObj->mp4C)->unk18(index, lbl_804C2040[value], pColor);
    UnkEntry* pEntry = &pObj->mEntries[index];
    pEntry->m10 |= 1;
    pEntry->mpView->SetFlags(RPGrpView::EFlag_SysCalc);
}

extern "C" s32 fn_801F560C(Unk801F44C4* pObj) {
    UnkSub* pSub = pObj->mp4C;

    return pSub->mState.mState != EUnkSubState_Active && pSub->mState.mNextState != EUnkSubState_Active;
}

/**
 * @brief Sets a flag of the state object of a slot
 */
extern "C" void fn_801F5524(Unk801F44C4* pObj, u8 id, u32 value) {
    u8 index = GetEntryIndex(pObj, id);
    ((Unk801F44C4Wipe*)pObj->mp50)->unk1C(index, value);

    UnkEntry* pEntry = &pObj->mEntries[index];
    pEntry->m10 |= 2;
    pEntry->mpView->SetFlags(RPGrpView::EFlag_SysCalc);
}

extern "C" s32 fn_801F54FC(Unk801F44C4* pObj) {
    UnkSub* pSub = pObj->mp50;

    return pSub->mState.mState != EUnkSubState_Active && pSub->mState.mNextState != EUnkSubState_Active;
}

/**
 * @brief Tests whether the state object of the slot is busy
 */
extern "C" s32 fn_801F54B8(Unk801F44C4* pObj) {
    s32 busy;
    UnkSub* pSub = pObj->mp50;
    s32 result = 0;
    busy = 0;

    if (pSub->mState.mState == EUnkSubState_Active || pSub->mState.mNextState == EUnkSubState_Active) {
        busy = 1;
    }
    if (busy != 0 && *(u8*)&pSub->m44 != 0) {
        result = 1;
    }
    return result;
}

/**
 * @brief Starts the wipe of a slot and copies the screen projection
 *
 * @param pObj Object
 * @param id Slot id
 * @param viewA Index of the first view
 * @param viewB Index of the second view
 */
extern "C" void fn_801F5298(Unk801F44C4* pObj, u8 id, u8 viewA, u8 viewB) {
    UnkEntry* pEntry;
    u8 index = GetEntryIndex(pObj, id);

    pObj->mp54->unk1C(index, 0);

    AttachViews(pObj->mpReplay, viewA, viewB);

    pEntry = &pObj->mEntries[index];
    pEntry->m10 |= 4;
    pEntry->mpView->SetFlags(RPGrpView::EFlag_SysCalc);
}

extern "C" void fn_801F5248(Unk801F44C4* pObj) {
    for (int i = 0; i < 3; i++) {
        if ((pObj->mEntries[i].m10 |= 4) != 0) {
            pObj->mp54->unk1C(i, 1);
            return;
        }
    }
}

/**
 * @brief Gets the player of the state object
 */
extern "C" u8 fn_801F5240(Unk801F44C4* pObj) {
    return pObj->mView.mPtrView.m3E;
}

/**
 * @brief Starts the wipe of a slot and plays the game-set fanfare
 *
 * @param pObj Object
 * @param id Slot id
 * @param result Game result (0 win, 1 lose, 2 tie)
 * @param playSound Whether to play the fanfare
 * @param frame1 First frame value
 * @param frame2 Second frame value
 */
extern "C" void fn_801F5014(Unk801F44C4* pObj, u8 id, u32 result,
                            s32 playSound, f32 frame1, f32 frame2) {
    UnkSub* pSub;

    u8 index = GetEntryIndex(pObj, id);

    pSub = pObj->mp58[result];

    pSub->m24 = index;
    pSub->m30f = frame1;
    pSub->m34 = frame2;
    pSub->mState.Reset(EUnkSubState_Active);

    pObj->mEntries[index].m10 |= 8;
    pObj->mEntries[index].m12 = result;
    pObj->mEntries[index].mpView->SetFlags(RPGrpView::EFlag_SysCalc);

    if (playSound == 0) {
        return;
    }

    if (pObj->m00 == 1 || pObj->m00 == 0 ||
        pObj->m00 == 3) {
        switch (result) {
        case 0: {
            const char* pSe = lbl_80387EA0 + 0x5C5;
            RPSndAudioMgr::instance()->startSystemSe(pSe);
            break;
        }
        case 1: {
            const char* pSe = lbl_80387EA0 + 0x5D9;
            RPSndAudioMgr::instance()->startSystemSe(pSe);
            break;
        }
        case 2: {
            const char* pSe = lbl_80387EA0 + 0x5EE;
            RPSndAudioMgr::instance()->startSystemSe(pSe);
            break;
        }
        }
    }
}

/**
 * @brief Sets a flag of the state object of a slot
 */
extern "C" void fn_801F4FF8(Unk801F44C4* pObj, u32 index) {
    pObj->mp58[index]->m40 |= 1;
}

/**
 * @brief Sets a flag of the state object of a slot
 */
extern "C" void fn_801F4FDC(Unk801F44C4* pObj, u32 index) {
    pObj->mp58[index]->m40 |= 2;
}

/**
 * @brief Tests whether the state object of a slot is busy
 */
extern "C" s32 fn_801F4FA8(Unk801F44C4* pObj, u32 index) {
    UnkSub* pSub = pObj->mp58[index];
    s32 result = 0;

    if (pSub->mState.mState != EUnkSubState_Active) {
        if (pSub->mState.mNextState != EUnkSubState_Active) {
            result = 1;
        }
    }
    return result;
}

/**
 * @brief Binds a controller to one of the three entries and fills the state
 * object of one slot
 *
 * @param pObj Object
 * @param padId Controller the game assigned this player
 * @param slot Slot whose state object is filled
 * @param tableIndex Entry of the state object's table to copy
 * @param field30 Stored at 0x30 of the state object
 * @param field34 Stored at 0x34 of the state object
 */
extern "C" void fn_801F4EB0(Unk801F44C4* pObj, u8 padId, s16 slot,
                            s32 tableIndex, f32 field30, f32 field34) {
    u8 index = GetEntryIndex(pObj, padId);

    RPSportsWipeRoundObj* pState = GetState(pObj, slot);

    pState->mpModel = pState->mppModels[(u16)tableIndex];
    pState->mUnk24 = (s16)index;
    pState->mPos.x = field30;
    pState->mPos.y = field34;
    pState->mState.Reset(EWipeState_Active);

    pObj->mEntries[index].m10 |= 0x10;
    pObj->mEntries[index].m14 = slot;
    pObj->mEntries[index].mpView->SetFlags(RPGrpView::EFlag_SysCalc);
}

/**
 * @brief Tests whether the state object of a slot is busy
 */
extern "C" s32 fn_801F4E7C(Unk801F44C4* pObj, u32 index) {
    UnkSub* pSub = pObj->mpA0[index];
    s32 result = 0;

    if (pSub->mState.mState != EUnkSubState_Active) {
        if (pSub->mState.mNextState != EUnkSubState_Active) {
            result = 1;
        }
    }
    return result;
}

/**
 * @brief Binds a controller to one of the three entries of this object, then
 * fills the state object from the two player records
 *
 * @param pObj Object
 * @param padId Controller the game assigned this player
 * @param pIn Record of the player who joins
 * @param pOut Record already bound to the entry
 * @param arg4 Stored at 0x58 of the state object
 * @param field30 Stored at 0x30 of the state object
 * @param field34 Stored at 0x34 of the state object
 */
extern "C" void fn_801F4D44(Unk801F44C4* pObj, u8 padId, UnkPair* pIn,
                            UnkPair* pOut, s32 arg4, f32 field30, f32 field34) {
    u8 index = GetEntryIndex(pObj, padId);

    UnkSub* pState = pObj->mpA8;

    pState->m24 = index;
    pState->m30f = field30;
    pState->m34 = field34;
    pState->mState.Reset(EUnkSubState_Active);
    pState->m41 = -1;
    for (s32 i = 0; i < 2; i++) {
        pState->mPair[i].mIn = pIn->mValues[i];
        pState->mPair[i].mOut = pOut->mValues[i];

        if (pOut->mValues[i] != pIn->mValues[i]) {
            pState->m41 = i;
        }
    }

    pState->m58 = arg4;

    pObj->mEntries[index].m10 |= 0x20;
    pObj->mEntries[index].mpView->SetFlags(RPGrpView::EFlag_SysCalc);
}

/**
 * @brief Clears a flag of the state object
 */
extern "C" void fn_801F4D34(Unk801F44C4* pObj) {
    pObj->mpA8->m58 = 0;
}

/**
 * @brief Resets the state of the state object
 */
extern "C" void fn_801F4D00(UnkSub* pSub) {
    pSub->mState.Reset(EUnkSubState_Idle);
    pSub->m24 = -1;
    pSub->m26 = -1;
}

/**
 * @brief Advances the state of the state object
 */
extern "C" void fn_801F4C88(UnkSub* pSub) {
    pSub->mState.Calc(1.0f);
}

/**
 * @brief Initialises the state object
 */
extern "C" void fn_801F4C14(UnkSub* pSub) {
    RPSportsWipeId id;

    pSub->mState.Reset(EUnkSubState_Idle);
    pSub->m24 = -1;
    pSub->m26 = -1;
    pSub->m2C = 0;
    id.mData[0] = lbl_804C2044;
    id.mData[1] = lbl_804C2045;
    id.mData[2] = lbl_804C2046;
    id.mData[3] = lbl_804C2047;
    *(RPSportsWipeId*)&pSub->m2E = id;
    pSub->m34 = 0.0f;
}

/**
 * @brief Advances the state object by one frame
 */
extern "C" void fn_801F4A98(UnkSub* pSub) {
    pSub->mState.Calc(1.0f);
    s32 frame = (s32)pSub->mState.mTimer;

    switch (pSub->mState.mState) {
    case 0:
        if (frame == 0) {
            pSub->m34 = 0.0f;
        }
        ((UnkSubVt*)pSub)->unk28(frame);
        return;
    case 1:
        if (pSub->m2C > 0) {
            pSub->m34 = (f32)frame / (f32)pSub->m2C;
        }
        if (((UnkSubVt*)pSub)->unk24(frame) != 0 ||
            (pSub->m2C >= 0 && pSub->m2C <= frame)) {
            pSub->mState.mNextState = EUnkSubState_Idle;
        }
        return;
    }
}

/**
 * @brief Starts the state object on an entry with an explicit colour
 */
extern "C" void fn_801F4A34(UnkSub* pSub, s16 entry, s16 duration, const u8* pColor) {
    pSub->mState.mNextState = EUnkSubState_None;
    pSub->mState.mState = EUnkSubState_None;
    u8 r = pColor[0];
    u8 g = pColor[1];
    u8 b = pColor[2];
    u8 a = pColor[3];
    pSub->m24 = entry;
    pSub->m26 = -1;
    pSub->m2C = duration;
    pSub->m2E = r;
    pSub->m2F = g;
    pSub->m30 = b;
    pSub->m31 = a;
    pSub->mState.Reset(EUnkSubState_Active);
}

/**
 * @brief Starts the state object on an entry
 */
extern "C" void fn_801F49F8(UnkSub* pSub, s16 entry, s8 player) {
    pSub->m24 = entry;
    pSub->m26 = player;
    pSub->m2C = -1;
    pSub->mState.Reset(EUnkSubState_Active);
}

/**
 * @brief Initialises the state object
 */
extern "C" void fn_801F4984(UnkSub* pSub) {
    pSub->mState.Reset(EUnkSubState_Idle);
    pSub->m24 = -1;
    pSub->m26 = -1;
    pSub->m2C = 0;

    RPSportsWipeId id;

    id.mData[0] = lbl_804C2044;
    id.mData[1] = lbl_804C2045;
    id.mData[2] = lbl_804C2046;
    id.mData[3] = lbl_804C2047;
    *(RPSportsWipeId*)&pSub->m2E = id;
    pSub->m34 = 0.0f;
}

/**
 * @brief Copies a screen into the screen of the current entry
 */
extern "C" s32 fn_801F4944(Unk801F44C4* pObj) {
    pObj->mView.mpScreen->CopyFromAnother(
        *pObj->mpEntries->mEntries[pObj->mView.m24].mpScreen);
    return 0;
}

/**
 * @brief Draws the captured wipe texture over the screen it was taken from
 *
 * @param pObj Wipe object
 */
extern "C" void fn_801F469C(Unk801F469C* pObj) {
    if (pObj->mState.mState == 0) {
        return;
    }

    if (!IsVisible(pObj)) {
        return;
    }

    if (lbl_804BDC0C != 3) {
        return;
    }

    if (pObj->mState.mState == 1 && (s32)pObj->mState.mTimer == 0) {
        pObj->mpCapture->Capture(-1);
        return;
    }

    RPGrpTexture texture(pObj->mpCapture);

    GXLoadTexObj(&texture.GetTexObj(), GX_TEXMAP0);

    nw4r::math::VEC2 pos(-pObj->mpScreen->GetWidth() / 2.0f,
                        -pObj->mpScreen->GetHeight() / 2.0f);
    nw4r::math::VEC3 world;
    RPGrpView* pView =
        pObj->mUnk24 != -1 ? pObj->mpEntries[pObj->mUnk24].mpView : NULL;

    pView->GetScreenToWorld(&world, pos);

    nw4r::math::MTX34 mtx;

    PSMTXScale(mtx, (f32)pObj->mpScreen->GetWidth(),
               (f32)pObj->mpScreen->GetHeight(), 1.0f);
    PSMTXTransApply(mtx, mtx, world.x, world.y, world.z);

    EGG::DrawGX::BeginDrawScreen(false, true, true);

    GXColor color;
    f32 r = pObj->mId[0];
    f32 g = pObj->mId[1];
    f32 b = pObj->mId[2];
    f32 blend = pObj->mUnk34;
    color.r = Blend(blend, 255.0f, r);
    color.g = Blend(blend, 255.0f, g);
    color.b = Blend(blend, 255.0f, b);
    color.a = Blend(blend, 255.0f, 0.0f);

    EGG::DrawGX::DrawDL(EGG::DrawGX::DL_SCREEN_TEXTURE, mtx, color);
}

/**
 * @brief Constructs the wipe replay object and its three models
 *
 * @param pEntries Entry table
 */
RPSportsWipeReplayObj::RPSportsWipeReplayObj(RPSportsWipeEntry* pEntries)
    : RPSportsWipePanel(pEntries) {
    RPGrpModelAnm* pAnm;
    RPGrpHandle handle;
    s32 i;

    mUnk44 = 0;

    for (i = 0; i < 3; i++) {
        EGG::Archive* pArchive =
            i == 0 ? RPSysResourceManager::instance()->GetStaticCommonArchive()
                   : RPSysResourceManager::instance()->GetStaticLocalArchive();
        RPGrpModelResManager* pMgr = RPGrpModelResManager::GetCurrent();
        void* pFile = RPSysResourceManager::GetFileFromArchive(
            pArchive, sReplayModelNames[i], NULL);

        handle = pMgr->CreateData(
            RPGrpModelResManager::Type_ResFile, pFile);
        mppModels[i] =
            RPGrpModel::Construct(handle, sReplayChrNames[i], 3, 0, 0);
        mppModels[i]->SetDrawScene(7);
        pAnm = mppModels[i]->GetModelAnm();

        pAnm->CreateBuffer(RPGrpModelAnm::Anm_Chr, 1);
        pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Chr, 0, handle,
                                sReplayColorNames[i]);
        pAnm->CreateBuffer(RPGrpModelAnm::Anm_Clr, 1);
        pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Clr, 0, handle,
                                sReplayChrNames[i]);
        pAnm->CreateBuffer(RPGrpModelAnm::Anm_TexSrt, 1);
        pAnm->RegistFromResFile(RPGrpModelAnm::Anm_TexSrt, 0, handle,
                                sReplayChrNames[i]);
    }
}

/**
 * @brief Resets the fields of this wipe layout
 *
 * @param pObj Object
 */
extern "C" void fn_801F444C(RPSportsWipeReplayObj* pObj) {
    RPSportsWipeId id;

    pObj->mState.Reset(EWipeState_Idle);
    pObj->mUnk24 = -1;
    pObj->mUnk26 = -1;
    pObj->mUnk2C = 0;
    id.mData[0] = lbl_804C2044;
    id.mData[1] = lbl_804C2045;
    id.mData[2] = lbl_804C2046;
    id.mData[3] = lbl_804C2047;
    pObj->mId = id;
    pObj->mUnk34 = 0.0f;
    pObj->mUnk44 = 0;
}

extern "C" bool fn_801F4104(RPSportsWipePairObj* pObj, s32 arg) {
    RPGrpModel* pModel = pObj->mpModels[pObj->mUnk26];
    RPGrpModelAnm* pAnm = pModel->GetModelAnm();

    if (arg == 0) {
        const char* pName = lbl_80387EA0 + 0x5AC;
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        if (!(pMgr->isFanfareDisabled() && pName[7] == 'B' && pName[8] == 'G' &&
              pName[9] == 'M')) {
            ((RPSndAudioMgrVt*)pMgr)->V45((u8*)pMgr->getSystemSeHandle(),
                                          pName);
        }
        pAnm->Start(RPGrpModelAnm::Anm_Chr, 0, 0.0f);
        pAnm->Start(RPGrpModelAnm::Anm_Clr, 0, 0.0f);
        pAnm->Start(RPGrpModelAnm::Anm_TexSrt, 0, 0.0f);
    } else {
        pAnm->SetFrame(RPGrpModelAnm::Anm_Chr, 0, (f32)arg);
        pAnm->SetFrame(RPGrpModelAnm::Anm_Clr, 0, (f32)arg);
        pAnm->SetFrame(RPGrpModelAnm::Anm_TexSrt, 0, (f32)arg);
    }

    if (pObj->mUnk26 == 0) {
        pObj->mFinished = (arg == 0x4B);
    } else {
        pObj->mFinished = (arg == pAnm->GetNumFrame(RPGrpModelAnm::Anm_Chr, 0));
    }

    nw4r::math::MTX34 mtx;
    PSMTXTrans(mtx, 0.0f, 0.0f, -23.0f);

    if (pObj->mpModels[pObj->mUnk26]->GetScnObj() != NULL) {
        pObj->mpModels[pObj->mUnk26]->GetScnObj()->SetMtx(
            nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }
    pObj->mpModels[pObj->mUnk26]->Calc();
    pObj->mpModels[pObj->mUnk26]->Entry();

    if (arg == 0 && lbl_803C29D4[pObj->mUnk26] != 0) {
        RPSysEffect effect(lbl_80387EA0 + 0x54, 7, 0);
        effect.create();
        effect.setMtx(mtx);
        effect.update();
    }

    f32 numFrame = (f32)pAnm->GetNumFrame(RPGrpModelAnm::Anm_Chr, 0);
    return pAnm->GetFrame(RPGrpModelAnm::Anm_Chr, 0) >= numFrame;
}

/**
 * @brief Updates the wipe target flags for the current entry
 *
 * @param pObj Object
 */
extern "C" void fn_801F4070(WipeObj* pObj) {
    WipeTarget* pTarget;
    s32 index;
    s32 flag;

    if (pObj->mState.mState != EWipeState_Active) {
        return;
    }
    if (lbl_804BDC0C != 1) {
        return;
    }

    pTarget = *(WipeTarget**)((u8*)pObj + 0x38 + pObj->field_0x26 * 4);
    if ((pTarget->field_0x08 & 2) == 0) {
        return;
    }

    index = pObj->field_0x24;
    if (index >= 0) {
        WipeEntry* pEntry = (WipeEntry*)*(u8**)pObj + index;
        flag = pEntry->field_0x08 == lbl_804BF615;
    } else {
        flag = 0;
    }
    if (flag != 0) {
        pTarget->field_0x08 |= 1;
        return;
    }
    pTarget->field_0x08 &= ~1;
}

extern "C" void* fn_801F4030(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Constructs a wipe layout object
 *
 * @param pEntries Layout entry table
 */
WipeReplayObj::WipeReplayObj(RPSportsWipeEntry* pEntries)
    : RPSportsWipePanel(pEntries) {
    mpModel = NULL;
    mNumFrame = 0;

    int isBoxing = *(u8*)pEntries != 0;
    RPGrpHandle handle = RPGrpModelResManager::GetCurrent()->CreateData(
        RPGrpModelResManager::Type_ResFile,
        RPSysResourceManager::GetFileFromArchive(
            RP_GET_INSTANCE(RPSysResourceManager)->GetStaticCommonArchive(),
            lbl_804BDCC0[isBoxing]));

    mpModel = RPGrpModel::Construct(handle, (const char*)lbl_80387EA0 + 0x5A1, 3, 0, 0);
    mpModel->SetDrawScene(7);

    RPGrpModelAnm* pAnm = mpModel->GetModelAnm();
    pAnm->CreateBuffer(RPGrpModelAnm::Anm_Chr, 1);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Chr, 0, handle,
                            lbl_804BDCC8[isBoxing]);
    mNumFrame = pAnm->GetNumFrame(RPGrpModelAnm::Anm_Chr, 0);

    for (int i = 0; i < 2; i++) {
        mpScreen[i] =
            new RPGrpScreen(0.0f, 0.0f, EGG::Screen::GetSizeYMax(),
                            EGG::Screen::GetSizeYMax(), NULL,
                            EGG::Screen::CANVAS_CC);
        mpScreen[i]->SetProjectionAbsolute();

        mpCapture[i] = new RPGrpCaptureTexture(mpScreen[i], (GXTexFmt)4, 0);
        mpCapture[i]->SetEfbFlags(7);

        mpModel->ReplaceTexture(lbl_804BDCD0[i], RPGrpTexture(mpCapture[i]), false);
    }

    for (int i = 0; i < 2; i++) {
        mpOut[i] = NULL;
        (&field_0x3F)[i] = -1;
    }

    for (int i = 0; i < 6; i++) {
        mpEffect[i] = new RPSysEffect(lbl_803C29E0[i], 7, 0);
    }
}

// TODO(fork): 96.49% scheduling: retail zeroes the loop counter before it
// copies the object into the walking base, this body the other way round.
/**
 * @brief Resets the wipe and detaches the screens it showed
 */
void WipeReplayObj::Reset() {
    RPSportsWipeId id;

    mState.Reset(EWipeState_Idle);
    mUnk24 = -1;
    mUnk26 = -1;
    mUnk2C = 0;
    id.mData[0] = lbl_804C2044;
    id.mData[1] = lbl_804C2045;
    id.mData[2] = lbl_804C2046;
    id.mData[3] = lbl_804C2047;
    mId = id;
    mUnk34 = 0.0f;
    field_0x3E = 0;

    for (int i = 0; i < 2; i++) {
        if (mpOut[i] != NULL) {
            RPGrpRenderer::GetCurrent()
                ->GetView(static_cast<u8>((&field_0x3F)[i]))
                ->AttachScreen(mpOut[i]);
            mpOut[i] = NULL;
            (&field_0x3F)[i] = -1;
        }
    }
}

/**
 * @brief Advances the wipe layout's animation and screen state by one frame
 *
 * @param pObj Object
 * @param arg Frame index
 * @return Whether the wipe reached its last frame
 */
extern "C" s32 fn_801F3A64(WipeObj* pObj, s32 arg) {
    RPGrpModel* pModel = (RPGrpModel*)pObj->mpModels[0];
    RPGrpModelAnm* pAnm = pModel->GetModelAnm();
    s32 i;
    s32 frame;
    s32 result;

    if (pObj->field_0x26 == 0) {
        frame = arg;
    } else {
        frame = pObj->field_0x3C16 - arg;
    }

    if (arg == 0) {
        pAnm->Start(RPGrpModelAnm::Anm_Chr, 0, 0.0f);

        switch (pObj->field_0x26) {
        case 1: {
            for (i = 0; i < 2; i++) {
                RPGrpRenderer::GetCurrent()
                    ->GetView((u8)pObj->mViewIndices[i])
                    ->AttachScreen(pObj->mppScreens[i]);
                pObj->mppScreens[i] = NULL;
                pObj->mViewIndices[i] = -1;
            }

            for (s32 j = 0; j < 6; j++) {
                pObj->mppEffects[j]->forceKill();
            }
            break;
        }
        case 0: {
            RPGrpRenderer::GetCurrent()
                ->GetView(pObj->field_0x3F)
                ->SetFlags(RPGrpView::EFlag_SysCalc);
            RPGrpRenderer::GetCurrent()
                ->GetView(pObj->field_0x40)
                ->SetFlags(RPGrpView::EFlag_SysCalc);
            break;
        }
        }
    }

    if (pObj->field_0x26 == 0 && frame == 0x13) {
        for (s32 j = 5; j >= 0; j--) {
            pObj->mppEffects[j]->create();
        }
    }

    pAnm->SetFrame(RPGrpModelAnm::Anm_Chr, 0, (f32)frame);

    result = 0;
    if (arg >= (s32)pObj->field_0x3C16) {
        result = 1;

        switch (pObj->field_0x26) {
        case 0: {
            pObj->field_0x3E = 1;
            break;
        }
        case 1: {
            break;
        }
        }
    }

    fn_801F3780((WipeReplayObj*)pObj);

    return result;
}

/**
 * @brief Refreshes the wipe state and runs the layout update when enabled
 *
 * @param pObj Object
 * @param arg Flag
 */
extern "C" void fn_801F3A34(WipeObj* pObj, s32 arg) {
    if (arg == 0 && pObj->field_0x26 == 1) {
        pObj->field_0x3E = 0;
    }
    if (pObj->field_0x3E == 0) {
        return;
    }
    fn_801F3780((WipeReplayObj*)pObj);
}

// TODO(fork): 98.73% registers: the const scale fixes the earlier load order;
// the matrix tail still loads scale.y one block early (retail reads it after
// the mtx[0][3]/[1][3] stores) and colours the mtx stores f1 where retail uses
// f0; the rest of the function is the target's. MTX34SetBase is inlined.
extern "C" void fn_801F3780(WipeReplayObj* pObj) {
    nw4r::math::MTX34 mtx;
    const nw4r::math::VEC3 scale(
        (f32)(&sTVModeWidths__Q23EGG6Screen)[1] / 42.0f,
        (f32)(&sTVModeHeights__Q23EGG6Screen)[1] / 24.0f,
        lbl_804C2050);
    nw4r::math::VEC3 worldPos;
    f32 zero = 0.0f;
    nw4r::math::VEC2 pos(zero, zero);

    s32 index = pObj->mUnk24;
    RPGrpView* pView = index != -1
                           ? pObj->mpEntries[index].mpView
                           : NULL;
    pView->GetScreenToWorld(&worldPos, pos);

    PSMTXTrans(mtx, worldPos.x, worldPos.y, worldPos.z);

    pObj->mpModel->SetBaseScale(scale.x, scale.y, scale.z);

    nw4r::g3d::ScnObj* pScnObj = pObj->mpModel->GetScnObj();
    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }
    pObj->mpModel->Calc();
    pObj->mpModel->Entry();

    const nw4r::math::MTX34* pMtxA = pObj->mpModel
                                        ->GetWorldMtx(pObj->mpModel
                                                          ->GetJointIndex(lbl_80387EA0 + 0x58F));
    const nw4r::math::MTX34* pMtxB = pObj->mpModel
                                        ->GetWorldMtx(pObj->mpModel
                                                          ->GetJointIndex(lbl_80387EA0 + 0x597));

    nw4r::math::VEC3 dir(pMtxA->m[0][3] - pMtxB->m[0][3],
                        pMtxA->m[1][3] - pMtxB->m[1][3],
                        pMtxA->m[2][3] - pMtxB->m[2][3]);

    MTX34SetBaseInline(&pObj->mMtx, 1,
                       nw4r::math::VEC3Normalize(&dir, &dir));
    MTX34SetBaseInline(&pObj->mMtx, 2,
                       &RPUtlDohMath::AXIS_ZP);
    RPUtlDohMath::MTX34Normalize(&pObj->mMtx,
                                &pObj->mMtx,
                                RPUtlDohMath::AxisOrder_ZY);

    pObj->mMtx.m[0][3] = mtx.m[0][3];
    pObj->mMtx.m[1][3] = mtx.m[1][3];
    pObj->mMtx.m[2][3] = mtx.m[2][3];

    pObj->mScale.z = scale.y;
    pObj->mScale.y = scale.y;
    pObj->mScale.x = scale.y;

    for (s32 i = 0; i < 6; i++) {
        pObj->mpEffect[i]->setMtx(pObj->mMtx);
        pObj->mpEffect[i]->setScale(pObj->mScale);
        pObj->mpEffect[i]->update();
    }
}

/**
 * @brief Runs the capture pass of this wipe layout
 *
 * @param pObj Object
 */
extern "C" void fn_801F3680(RPSportsWipeCaptureObj* pObj) {
    RPGrpModel* pModel;
    s32 index;
    s32 flag;
    s32 i;

    if (pObj->mState.mState == 0 && pObj->mUnk3E == 0) {
        return;
    }

    if (lbl_804BDC0C == 1) {
        index = pObj->mUnk24;
        if (index >= 0) {
            RPSportsWipeEntry* pEntry = pObj->mpEntries + index;
            flag = pEntry->mUnk8 == lbl_804BF615;
        } else {
            flag = 0;
        }
        pModel = pObj->mpModel;
        if (flag != 0) {
            pModel->mFlags |= 1;
            return;
        }
        pModel->mFlags &= ~1;
        return;
    }
    if (lbl_804BDC0C == 3) {
        for (i = 0; i < 2; i++) {
            s8 state = pObj->mUnk3F[i];

            if (state == lbl_804BF615) {
                pObj->mppCapture[i]->Capture(-1);
            }
        }
    }
}

extern "C" void fn_801F3640(WipeObj* pObj) {
    pObj->mState.Reset(EWipeState_Idle);
    pObj->field_0x24 = -1;
    pObj->field_0x26 = -1;
    pObj->field_0x34 = 0.0f;
    pObj->field_0x30 = 0.0f;
    pObj->field_0x40 = 0;
}

extern "C" s32 fn_801F3638() {
    return 0;
}

// TODO(fork): the state machine matches; the virtual interface and the wipe entry
// types are reconstructed.
extern "C" void fn_801F3314(WipeObj* pObj) {
    pObj->mState.Calc(1.0f);

    switch (pObj->mState.mState) {
    case 1:
        if ((u32)pObj->mState.mTimer == 0) {
            pObj->field_0x38 = 0;
            for (s32 i = 0; i <= 5; i++) {
                RPGrpModelAnm* pAnm = ((RPGrpModel*)pObj->field_0x2C)->GetModelAnm();
                if (*(u16*)((u8*)pAnm + 0x2 + i * 2) != 0) { // mAnmNum[i], protected
                    pAnm->Start((RPGrpModelAnm::Anm)i, 0, 0.0f);
                }
            }
        }
        if (pObj->field_0x38 >= pObj->field_0x3C || (pObj->field_0x40 & 2) != 0) {
            pObj->mState.mNextState = EWipeState_Idle;
            break;
        }
        if (pObj->field_0x2C == NULL) {
            break;
        }
        for (s32 i = 0; i <= 5; i++) {
            RPGrpModelAnm* pAnm = ((RPGrpModel*)pObj->field_0x2C)->GetModelAnm();
            if (*(u16*)((u8*)pAnm + 0x2 + i * 2) != 0) { // mAnmNum[i], protected
                pAnm->SetFrame((RPGrpModelAnm::Anm)i, 0, (f32)pObj->field_0x38);
            }
        }
        if (((RPSportsWipeObj*)pObj)->unk20() != 0) {
            pObj->field_0x38 = (pObj->field_0x38 + 1) % pObj->field_0x3C;
        } else if ((pObj->field_0x40 & 1) == 0 ||
                   pObj->field_0x38 < MIN(pObj->field_0x3C - 1, 0x1E)) {
            pObj->field_0x38 += 1;
        }
        {
            nw4r::math::VEC3 vec;
            RPGrpView* pView = (RPGrpView*)GetWipeEntry(pObj);

            pView->GetScreenToWorld(&vec, *(nw4r::math::VEC2*)&pObj->field_0x30);

            nw4r::math::MTX34 mtx;
            PSMTXTrans(mtx, vec.x, vec.y, vec.z);

            f32 scale = ((RPSportsWipeObj*)pObj)->GetScale();
            ((RPGrpModel*)pObj->field_0x2C)->SetBaseScale(scale, scale, scale);
            if (((RPGrpModel*)pObj->field_0x2C)->GetScnObj() != NULL) {
                ((RPGrpModel*)pObj->field_0x2C)->GetScnObj()->SetMtx(
                    nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
            }
            ((RPGrpModel*)pObj->field_0x2C)->Calc();
            ((RPGrpModel*)pObj->field_0x2C)->Entry();
            pObj->field_0x40 &= ~1;
        }
        break;
    case 0:
        if ((u32)pObj->mState.mTimer == 0) {
            pObj->field_0x24 = -1;
        }
        break;
    }

    pObj->field_0x40 &= ~2;
}

/**
 * @brief Sets the wipe model's panel flag when the current view is the wipe's own
 *
 * @param pObj Object
 */
extern "C" void fn_801F3274(RPSportsWipeObj* pObj) {
    s32 found;
    RPGrpModel* pModel = pObj->mpModel;
    s16 index;
    RPGrpView* pView;

    if (pModel == NULL) {
        return;
    }
    if ((pModel->mFlags & 2) == 0) {
        return;
    }

    index = pObj->mUnk24;
    found = 0;
    if (index != -1) {
        pView = pObj->mpEntries[index].mpView;
    } else {
        pView = NULL;
    }
    if (pView != NULL) {
        if (index != -1) {
            pView = pObj->mpEntries[index].mpView;
        } else {
            pView = NULL;
        }
        if (spCurrentView__13RPGrpRenderer == pView) {
            found = 1;
        }
    }
    if (found != 0) {
        pModel->mFlags |= 1;
        return;
    }
    pModel->mFlags &= ~1;
}

/**
 * @brief Computes the scaled size of a wipe pane for the current TV mode
 *
 * @param pObj Object
 */
extern "C" f32 fn_801F31C4(WipeObj* pObj) {
    f32 scale;
    f32 tvRatio;
    f32 ratio;
    u16 width;
    s32 index;
    u8* pPane;
    u8* pScale;
    f32 value;

    scale = 22.0f;

    if (sTVMode__Q23EGG6Screen == 1) {
        tvRatio = 0.625f;
    } else {
        tvRatio = 0.25f;
    }

    width = (&sTVModeWidths__Q23EGG6Screen)[sTVMode__Q23EGG6Screen];

    index = pObj->field_0x24;
    if (index != -1) {
        pPane = (u8*)((WipeEntry*)*(u8**)pObj)[index].field_0x04;
    } else {
        pPane = NULL;
    }

    pScale = *(u8**)(pPane + 0x10);
    value = *(f32*)(pScale + 0x08);
    ratio = (f32)(u16)value / (f32)width;

    return (tvRatio * (lbl_804C2050 - ratio) + lbl_804C2050 * ratio) * scale;
}

/**
 * @brief Builds the effect side of a wipe object
 *
 * @param pEntries Layout entry table
 * @param mode Effect mode
 */
RPSportsWipeEffectObj::RPSportsWipeEffectObj(RPSportsWipeEntry* pEntries,
                                             s32 mode)
    : RPSportsWipeObj(pEntries) {
    char buf[0x100];
    RPGrpModelAnm* pAnm;
    RPGrpHandle handle;
    s32 i;

    mUnk44 = mode;
    mpEffect = NULL;

    char* const& rName = lbl_803C29F8[mode];
    sprintf(buf, lbl_80387EA0 + 0x57A, rName);
    if (rName != NULL) {
        handle = RPGrpModelResManager::GetCurrent()->CreateData(
            RPGrpModelResManager::Type_ResFile,
            RPSysResourceManager::GetFileFromArchive(
                RP_GET_INSTANCE(RPSysResourceManager)->GetStaticLocalArchive(),
                buf, NULL));

        mpModel = RPGrpModel::Construct(handle, lbl_803C2A40[mode], 3, 0, 0);
        mpModel->SetDrawScene(7);
        pAnm = mpModel->GetModelAnm();
        for (i = 0; i <= 5; i++) {
            if (RPGrpModelResManager::GetCurrent()->HasFile(
                    (RPGrpModelResManager::Type)lbl_80387E88[i], handle,
                    lbl_803C2A40[mode])) {
                pAnm->CreateBuffer((RPGrpModelAnm::Anm)i, 1);
                pAnm->RegistFromResFile((RPGrpModelAnm::Anm)i, 0, handle,
                                        lbl_803C2A40[mode]);
                s32 n = pAnm->GetNumFrame((RPGrpModelAnm::Anm)i, 0);
                if (mUnk3C > n) {
                    n = mUnk3C;
                }
                mUnk3C = n;
            }
        }
    }

    if (mUnk44 == 0) {
        mpEffect = new RPSysEffect(lbl_80387EA0 + 0x587, 7, 0);
    }
}

extern "C" void fn_801F2F74(WipeObj* pObj) {
    pObj->mState.Reset(EWipeState_Idle);
    pObj->field_0x24 = -1;
    pObj->field_0x26 = -1;
    pObj->field_0x34 = 0.0f;
    pObj->field_0x30 = 0.0f;
    pObj->field_0x40 = 0;
}

/**
 * @brief Creates the effect of the wipe's replay point
 *
 * @param pObj Object
 */
extern "C" void fn_801F2BE8(WipeObj* pObj) {
    fn_801F3314(pObj);

    switch (pObj->mState.mState) {
    case EWipeState_Active:
        switch (pObj->field_0x44) {
        case 0: {
            if ((u32)pObj->mState.mTimer != 0) {
                break;
            }

            pObj->mpEffect->create();
            RPSysEffect* pEffect = pObj->mpEffect;

            const nw4r::math::MTX34* pMtx = ((RPGrpModel*)pObj->field_0x2C)
                                                ->GetScnObj()
                                                ->GetMtxPtr(nw4r::g3d::ScnObj::MTX_LOCAL);
            nw4r::math::VEC3 vec;
            vec.x = pMtx->_03;
            vec.y = pMtx->_13;
            vec.z = pMtx->_23;

            pEffect->setPos(vec);
            pEffect->setScale(((RPGrpModel*)pObj->field_0x2C)->GetBaseScale());
            pObj->mpEffect->update();
            break;
        }
        case 6: {
            if ((u32)pObj->mState.mTimer != 0) {
                break;
            }

            RPSysEffect effect(lbl_80387EA0 + 0x534, 7, 0);
            effect.create();

            const nw4r::math::MTX34* pMtx = ((RPGrpModel*)pObj->field_0x2C)
                                                ->GetScnObj()
                                                ->GetMtxPtr(nw4r::g3d::ScnObj::MTX_LOCAL);
            nw4r::math::VEC3 vec;
            vec.x = pMtx->_03;
            vec.y = pMtx->_13;
            vec.z = pMtx->_23;

            RPSysEffect* pEffect = &effect;
            pEffect->setPos(vec);
            pEffect->setScale(((RPGrpModel*)pObj->field_0x2C)->GetBaseScale());
            effect.update();
            break;
        }
        case 7: {
            if ((u32)pObj->mState.mTimer != 0) {
                break;
            }

            RPSysEffect effect(lbl_80387EA0 + 0x546, 7, 0);
            effect.create();

            const nw4r::math::MTX34* pMtx = ((RPGrpModel*)pObj->field_0x2C)
                                                ->GetScnObj()
                                                ->GetMtxPtr(nw4r::g3d::ScnObj::MTX_LOCAL);
            nw4r::math::VEC3 vec;
            vec.x = pMtx->_03;
            vec.y = pMtx->_13;
            vec.z = pMtx->_23;

            RPSysEffect* pEffect = &effect;
            pEffect->setPos(vec);
            pEffect->setScale(((RPGrpModel*)pObj->field_0x2C)->GetBaseScale());
            effect.update();
            break;
        }
        case 14: {
            if ((u32)pObj->mState.mTimer != 0x1F) {
                break;
            }

            RPSysEffect effect(lbl_80387EA0 + 0x558, 7, 0);
            effect.create();

            const nw4r::math::MTX34* pMtx = ((RPGrpModel*)pObj->field_0x2C)
                                                ->GetScnObj()
                                                ->GetMtxPtr(nw4r::g3d::ScnObj::MTX_LOCAL);
            nw4r::math::VEC3 vec;
            vec.x = pMtx->_03;
            vec.y = pMtx->_13;
            vec.z = pMtx->_23;

            RPSysEffect* pEffect = &effect;
            pEffect->setPos(vec);
            pEffect->setScale(((RPGrpModel*)pObj->field_0x2C)->GetBaseScale());
            effect.update();
            break;
        }
        case 16: {
            if ((u32)pObj->mState.mTimer != 0) {
                break;
            }

            RPSysEffect effect(lbl_80387EA0 + 0x569, 7, 0);
            effect.create();

            const nw4r::math::MTX34* pMtx = ((RPGrpModel*)pObj->field_0x2C)
                                                ->GetScnObj()
                                                ->GetMtxPtr(nw4r::g3d::ScnObj::MTX_LOCAL);
            nw4r::math::VEC3 vec;
            vec.x = pMtx->_03;
            vec.y = pMtx->_13;
            vec.z = pMtx->_23;

            RPSysEffect* pEffect = &effect;
            pEffect->setPos(vec);
            pEffect->setScale(((RPGrpModel*)pObj->field_0x2C)->GetBaseScale());
            effect.update();
            break;
        }
        default:
            break;
        }
        break;
    }
}

/**
 * @brief Computes the size of a wipe pane, blended by its fill ratio
 *
 * @param pObj Object
 */
extern "C" f32 fn_801F2B30(WipeObj* pObj) {
    f32 scale;
    f32 tvRatio;
    f32 limit;
    f32 ratio;
    u16 width;
    s32 index;
    u8* pPane;
    u8* pScale;
    f32 value;

    limit = lbl_804C2050;
    scale = 22.0f;

    if (sTVMode__Q23EGG6Screen == 1) {
        tvRatio = 0.625f;
    } else {
        tvRatio = 0.25f;
    }

    width = (&sTVModeWidths__Q23EGG6Screen)[sTVMode__Q23EGG6Screen];

    index = pObj->field_0x24;
    if (index != -1) {
        pPane = (u8*)((WipeEntry*)*(u8**)pObj)[index].field_0x04;
    } else {
        pPane = NULL;
    }

    pScale = *(u8**)(pPane + 0x10);
    value = *(f32*)(pScale + 0x08);
    ratio = (f32)(u16)value / (f32)width;

    return limit * (scale * (tvRatio * (lbl_804C2050 - ratio) + lbl_804C2050 * ratio));
}

extern "C" s32 fn_801F2B1C(WipeObj* pObj) {
    return pObj->field_0x44 - 3 == 0;
}

/**
 * @brief Updates the wipe target and the visibility of the object's model
 *
 * @param pObj Object
 */
extern "C" void fn_801F29E8(WipeObj* pObj) {
    s32 found;
    WipeTarget* pTarget = (WipeTarget*)pObj->field_0x2C;
    s16 index;

    if (pTarget != NULL && (pTarget->field_0x08 & 2) != 0) {
        index = pObj->field_0x24;
        found = GetWipeEntry(pObj, index) != NULL &&
                spCurrentView__13RPGrpRenderer == GetWipeEntry(pObj, index);
        if (found != 0) {
            pTarget->field_0x08 |= 1;
        } else {
            pTarget->field_0x08 &= ~1;
        }
    }
    if (pObj->mState.mState == EWipeState_Active && pObj->field_0x44 == 0) {
        index = pObj->field_0x24;
        found = GetWipeEntry(pObj, index) != NULL &&
                spCurrentView__13RPGrpRenderer == GetWipeEntry(pObj, index);
        pObj->field_0x48->SetVisible(found == 0);
    }
}

RPSportsWipeRoundObj::RPSportsWipeRoundObj(RPSportsWipeEntry* pEntries,
                                           s32 mode)
    : RPSportsWipeObj(pEntries) {
    static const char* sModelFiles[] = {"G3D/box_round_model.brres",
                                        "G3D/box_count10.brres"};
    static const char* sAnmNames[] = {"round", "count10"};

    void* pFile;
    RPGrpModelAnm* pAnm;
    RPGrpHandle handle;
    s32 i;
    s32 j;

    mUnk44 = mode;
    mppModels = NULL;

    if (sModelFiles[mode] != NULL) {
        mppModels = new RPGrpModel*[lbl_804C2048[mode]];
        RPGrpModelResManager* pMgr = RPGrpModelResManager::GetCurrent();
        pFile = RPSysResourceManager::GetFileFromArchive(
            RP_GET_INSTANCE(RPSysResourceManager)->GetStaticLocalArchive(),
            sModelFiles[mode], NULL);
        handle = pMgr->CreateData(
            RPGrpModelResManager::Type_ResFile, pFile, 0);

        for (i = 0; i < lbl_804C2048[mUnk44]; i++) {
            mppModels[i] = RPGrpModel::Construct(
                handle, (const char*)lbl_804BDCE0[mode][i], 3, 0, 0);
            mppModels[i]->SetDrawScene(7);
            pAnm = mppModels[i]->GetModelAnm();
            for (j = 0; j <= 5; j++) {
                if (RPGrpModelResManager::GetCurrent()->HasFile(
                        (RPGrpModelResManager::Type)lbl_80387E88[j], handle,
                        sAnmNames[mode])) {
                    pAnm->CreateBuffer((RPGrpModelAnm::Anm)j, 1);
                    pAnm->RegistFromResFile((RPGrpModelAnm::Anm)j, 0, handle,
                                            sAnmNames[mode]);
                    s32 n = pAnm->GetNumFrame((RPGrpModelAnm::Anm)j, 0);
                    if (mUnk3C > n) {
                        n = mUnk3C;
                    }
                    mUnk3C = n;
                }
            }
        }
    }
}

extern "C" void fn_801F27A8(WipeObj* pObj) {
    pObj->mState.Reset(EWipeState_Idle);
    pObj->field_0x24 = -1;
    pObj->field_0x26 = -1;
    pObj->field_0x34 = 0.0f;
    pObj->field_0x30 = 0.0f;
    pObj->field_0x40 = 0;
}

extern "C" void fn_801F27A4(WipeObj* pObj) {
    fn_801F3314(pObj);
}

extern "C" void* fn_801F2724(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_801F26E4(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

RPSportsWipeNumberObj::RPSportsWipeNumberObj(RPSportsWipeEntry* pEntries)
    : RPSportsWipeObj(pEntries) {
    void* pFile;
    RPGrpModel* pModel;
    RPGrpHandle handle;
    s32 anmIdx;
    s32 outer;
    s32 mid;
    s32 inner;
    RPGrpModelAnm* pAnm;
    s32 i;

    mUnk41 = 0;

    RPGrpModelResManager* pMgr = RPGrpModelResManager::GetCurrent();
    pFile = RPSysResourceManager::GetFileFromArchive(
        RP_GET_INSTANCE(RPSysResourceManager)->GetStaticLocalArchive(),
        lbl_804BDCF0, NULL);
    handle = pMgr->CreateData(RPGrpModelResManager::Type_ResFile, pFile, 0);
    pModel = RPGrpModel::Construct(handle, lbl_80387EA0 + 0x52A, 3, 0, 0);
    mpModel = pModel;
    pModel->SetDrawScene(7);
    mpModel
        ->GetModelAnm()
        ->CreateBuffer((RPGrpModelAnm::Anm)0, 2);
    for (anmIdx = 0; anmIdx < 2; anmIdx++) {
        mpModel
            ->GetModelAnm()
            ->RegistFromResFile((RPGrpModelAnm::Anm)0, (u8)anmIdx, handle,
                                lbl_804BDCF8[anmIdx]);
    }
    mpModel
        ->GetModelAnm()
        ->CreateBuffer((RPGrpModelAnm::Anm)1, 1);
    mpModel
        ->GetModelAnm()
        ->RegistFromResFile((RPGrpModelAnm::Anm)1, 0, handle,
                            lbl_80387EA0 + 0x52A);

    for (outer = 0; outer < 2; outer++) {
        for (mid = 0; mid < 10; mid++) {
            for (inner = 0; inner < 8; inner++) {
                pModel = RPGrpModel::Construct(
                    handle, lbl_803C2AC0[outer][mid], 3, 0,
                    0x108);
                mppModels[outer][mid][inner] = pModel;
                pModel->SetDrawScene(7);
                pAnm = pModel->GetModelAnm();
                pAnm->CreateBuffer((RPGrpModelAnm::Anm)1, 3);
                for (i = 0; i < 3; i++) {
                    pAnm->RegistFromResFile((RPGrpModelAnm::Anm)1, (u8)i,
                                            handle,
                                            ((char**)lbl_803C2B10)[i]);
                    s32 n = pAnm->GetNumFrame((RPGrpModelAnm::Anm)1, (u8)i);
                    if (mUnk3C > n) {
                        n = mUnk3C;
                    }
                    mUnk3C = n;
                }
            }
        }
    }
    mUnk3C = 0x50;
}

/**
 * @brief Resets the wipe object's state
 *
 * @param pObj Wipe object
 */
extern "C" void fn_801F23E8(WipeObj* pObj) {
    pObj->mState.Reset(EWipeState_Idle);
    pObj->field_0x24 = -1;
    pObj->field_0x26 = -1;
    pObj->field_0x34 = 0.0f;
    pObj->field_0x30 = 0.0f;
    pObj->field_0x40 = 0;
    pObj->field_0x58 = 0;
    pObj->field_0x54 = 0.0f;
}

/**
 * @brief Advances the wipe replay layout by one frame
 *
 * @param pObj Object
 */
// TODO(fork): 95.16% registers: the state update, the switch dispatch and both update
// loops are complete and the frame matches retail's 0x130. Retail holds the object in
// r19, this body in r18, so every callee-saved register above it is named one lower;
// the same allocation shows in three other places. Retail loads mUnk4 twice (once for
// the switch value, once for the copy into mUnkC) and loads mUnk4 before mUnkC in the
// state test. In both update loops retail derives the slot address from index
// counters (i*24, j*12 and i*6, j*3) and adds them per branch, this body walks one
// pointer through the same loop. Reading the slot's model before its index is the one
// change that helped (94.66 -> 94.87%). Measured and rejected: i declared inside both
// loops, 94.51%; the countdown slot index as a selected expression, the flag as bool
// instead of BOOL, the timer and the special index/frame locals in retail's order and
// the mirrored state test, each one no better on the differing instructions.
extern "C" void fn_801F1D4C(RPSportsWipeNumberObj* pObj) {
    s32 i = 0;

    pObj->mState.Calc(1.0f);

    switch (pObj->mState.mState) {
    case 1: {
        if (pObj->mUnk54 >= (f32)pObj->mUnk3C) {
            pObj->mState.mNextState = EWipeState_Idle;
            return;
        }
        if ((u32)pObj->mState.mTimer == 0) {
            pObj->mUnk54 = 0.0f;
            for (s32 i = 0; i < 2; i++) {
                for (s32 j = 0; j < 2; j++) {
                    if (j == 0 || (j == 1 && pObj->mUnk41 == i)) {
                        s32 count = pObj->mCounts[i][j];
                        s32 decade = count / 10;
                        s32 digit = count - decade * 10;
                        if (decade > 0) {
                            pObj->mppSlots[i][j][0] = NULL;
                            pObj->mppSlots[i][j][1] =
                                pObj->mppModels[1][digit][i * 4 + j * 2];
                            pObj->mppSlots[i][j][2] =
                                pObj->mppModels[1][decade][i * 4 + j * 2 + 1];
                            s32 slotIdx = 1;
                            if (i == 0) {
                                slotIdx = 2;
                            }
                            pObj->mppSlots[i][j][slotIdx]->unk4 = 0;
                        } else {
                            pObj->mppSlots[i][j][0] =
                                pObj->mppModels[0][digit][i * 4 + j * 2];
                            pObj->mppSlots[i][j][1] = NULL;
                            pObj->mppSlots[i][j][2] = NULL;
                        }
                        for (s32 k = 0; k < 3; k++) {
                            RPGrpModel* pModel = pObj->mppSlots[i][j][k];
                            if (pModel != NULL) {
                                for (s32 n = 0; n < 3; n++) {
                                    pModel->GetModelAnm()->Cancel(
                                        RPGrpModelAnm::Anm_Clr, (u8)n);
                                }
                                if (pObj->mUnk41 == i) {
                                    if (j == 0) {
                                        pModel->GetModelAnm()->Start(
                                            RPGrpModelAnm::Anm_Clr, 2, 0.0f);
                                    } else {
                                        pModel->GetModelAnm()->Start(
                                            RPGrpModelAnm::Anm_Clr, 1, 0.0f);
                                    }
                                } else {
                                    pModel->GetModelAnm()->Start(
                                        RPGrpModelAnm::Anm_Clr, 0, 0.0f);
                                }
                            }
                        }
                    } else {
                        pObj->mppSlots[i][j][0] = NULL;
                        pObj->mppSlots[i][j][1] = NULL;
                        pObj->mppSlots[i][j][2] = NULL;
                    }
                }
            }
            if (pObj->mUnk41 == 0) {
                pObj->mpModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_Chr, 0,
                                                    0.0f);
            } else if (pObj->mUnk41 == 1) {
                pObj->mpModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_Chr, 1,
                                                    0.0f);
            } else {
                pObj->mpModel->GetModelAnm()->Cancel(RPGrpModelAnm::Anm_Chr, 0);
                pObj->mpModel->GetModelAnm()->Cancel(RPGrpModelAnm::Anm_Chr, 1);
            }
            pObj->mpModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_Clr, 0, 0.0f);
        }

        s32 timer = pObj->mUnk58;
        BOOL inRange;
        if (timer >= 0) {
            inRange = 1;
            if ((u32)pObj->mState.mTimer >= 0x44 &&
                (u32)(timer + 0x44) > (u32)pObj->mState.mTimer) {
                inRange = 0;
            }
        } else {
            inRange = (u32)pObj->mState.mTimer <= 0x44;
        }
        if (timer > 0) {
            pObj->mUnk58 = pObj->mUnk58 - 1;
        }

        RPGrpView* pView;
        s32 index = pObj->mUnk24;
        if (index != -1) {
            pView = pObj->mpEntries[index].mpView;
        } else {
            pView = NULL;
        }
        nw4r::math::VEC3 worldPos;
        pView->GetScreenToWorld(&worldPos, pObj->mPos);
        nw4r::math::MTX34 mtx;
        PSMTXTrans(mtx, worldPos.x, worldPos.y, worldPos.z);

        f32 scale = ((RPSportsWipeObj*)pObj)->GetScale();
        pObj->mpModel->SetBaseScale(scale, scale, scale);
        nw4r::g3d::ScnObj* pScnObj = pObj->mpModel->GetScnObj();
        if (pScnObj != NULL) {
            pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
        }
        if (inRange != 0) {
            pObj->mUnk54 += 1.0f;
            pObj->mpModel->UpdateFrame();
        }
        pObj->mpModel->Calc();
        pObj->mpModel->Entry();

        s32 specialIdx = -1;
        if (pObj->mUnk41 == 0) {
            specialIdx = 3;
        }
        if (pObj->mUnk41 == 1) {
            specialIdx = 9;
        }
        f32 specialFrame = 34.0f;
        for (; i < 2; i++) {
            for (s32 j = 0; j < 2; j++) {
                for (s32 k = 0; k < 3; k++) {
                    RPGrpModel* pModel = pObj->mppSlots[i][j][k];
                    s32 slot = i * 6 + j * 3 + k;
                    const nw4r::math::MTX34* pMtx =
                        pObj->mpModel->GetWorldMtx(
                            pObj->mpModel->GetJointIndex(lbl_803C2B20[slot]));
                    if (slot == specialIdx && specialFrame == pObj->mUnk54) {
                        RPSysEffect effect(lbl_80387EA0 + 0x51A, 7, 0);
                        effect.create();
                        effect.setMtx(*pMtx);
                        effect.update();
                    }
                    if (pModel != NULL) {
                        nw4r::g3d::ScnObj* pSlotScn = pModel->GetScnObj();
                        if (pSlotScn != NULL) {
                            pSlotScn->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, pMtx);
                        }
                        if (inRange != 0) {
                            pModel->UpdateFrame();
                        }
                        pModel->Calc();
                        pModel->Entry();
                    }
                }
            }
        }
        break;
    }
    case 0:
        if ((u32)pObj->mState.mTimer == 0) {
            pObj->mUnk24 = -1;
            pObj->mUnk54 = 0.0f;
        }
        break;
    }
}

// ---------------------------------------------------------------------------
// Data definitions for symbols of this unit not referenced by any code
// (reviewed from the data_gen.py draft; the referenced data stays extern)
// ---------------------------------------------------------------------------

// .data: name tables for the round/count wipe modes
static char* lbl_803C2A88[4] = {"round1", "round2", "final_round", NULL};
static char* lbl_803C2A98[10] = {"count10_1", "count10_2", "count10_3",
                                 "count10_4", "count10_5", "count10_6",
                                 "count10_7", "count10_8", "count10_9",
                                 "count10_10"};

// .sdata: name tables
static char* lbl_804BDCD8[2] = {"G3D/box_round_model.brres",
                                "G3D/box_count10.brres"};
static char* lbl_804BDCE8[2] = {"round", "count10"};

// .data: gap of 20 zero bytes between the jump table and the first vtable
__declspec(section ".data") static u32 gap_08_803C2B94_data[5] = {0, 0, 0, 0, 0};
