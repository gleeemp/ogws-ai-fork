#include <types.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsLytWipeReplay.h>

#include <Pack/RPGraphics/RPGrpCaptureTexture.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RPUtlState.h>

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

extern "C" void fn_801F3780(WipeObj* pObj);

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
    fn_801F3780(pObj);
}

// TODO(fork): 96.49% scheduling: the reset block, the four-byte id copy through the stack,
// the detach loop and its registers all match; left is one pair of independent setup moves
// in the loop preheader - retail zeroes the counter before it copies the object pointer,
// this body the other way round. Every loop form and declaration order tried here keeps the
// order. The 0x3F byte is signed, which is what lets retail store -1 into it through the one
// register it already holds; the index is then read as a byte, hence the cast.
/**
 * @brief Resets every field of this wipe object and detaches the screens it showed
 *
 * @param pObj Object
 */
extern "C" void fn_801F3C78(WipeObj* pObj) {
    RPSportsWipeId id;
    s32 i;

    pObj->mState.Reset(EWipeState_Idle);
    pObj->field_0x24 = -1;
    pObj->field_0x26 = -1;
    pObj->field_0x2C16 = 0;
    id.mData[0] = lbl_804C2044;
    id.mData[1] = lbl_804C2045;
    id.mData[2] = lbl_804C2046;
    id.mData[3] = lbl_804C2047;
    pObj->mId = id;
    pObj->field_0x34 = 0.0f;
    pObj->field_0x3E = 0;

    for (i = 0; i < 2; i++) {
        if (pObj->mppScreens[i] != NULL) {
            RPGrpRenderer::GetCurrent()
                ->GetView((u8)pObj->mViewIndices[i])
                ->AttachScreen(pObj->mppScreens[i]);
            pObj->mppScreens[i] = NULL;
            pObj->mViewIndices[i] = -1;
        }
    }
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

extern "C" void* fn_801F26E4(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_801F2724(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_801F2764(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void fn_801F27A4(WipeObj* pObj) {
    fn_801F3314(pObj);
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

extern "C" void fn_801F27A8(WipeObj* pObj) {
    pObj->mState.Reset(EWipeState_Idle);
    pObj->field_0x24 = -1;
    pObj->field_0x26 = -1;
    pObj->field_0x34 = 0.0f;
    pObj->field_0x30 = 0.0f;
    pObj->field_0x40 = 0;
}

extern "C" s32 fn_801F2B1C(WipeObj* pObj) {
    return pObj->field_0x44 - 3 == 0;
}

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

// TODO(fork): 95.87% registers: retail loads the 1.0 constant twice, once hoisted to the
// top for the outer product (f6) and once for the blend (f0), and this compiler keeps a
// single load for both uses. A literal `1.0f * expr` folds into `22.0f * expr` and loses a
// multiply, and a named local for the factor reloads it at every use, so the outer factor
// stays the shared constant and only the extra load and its product are missing.
extern "C" f32 fn_801F2B30(WipeObj* pObj) {
    f32 scale = 22.0f;
    f32 tvRatio;
    f32 ratio;
    u16 width;
    s32 index;
    u8* pPane;
    u8* pScale;
    f32 value;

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

    return lbl_804C2050 * (scale * (tvRatio * (lbl_804C2050 - ratio) + lbl_804C2050 * ratio));
}

// TODO(fork): 95.45% scheduling: all 44 instructions are the target's, only the first two swap -
// retail loads the scale constant into f4 before it reads sTVMode, this compiler reads sTVMode
// first. Seven shapes (declaration, plain statement, statement after the branch, blended into a
// local, both product orders, a tvMode local) all emit the same pair, as fn_801F2B30 does.
// Retry: five more - the mode read into a local, the scale assigned after the branch, and the
// mode local declared last - still put the mode read first, so the pair is the compiler's tie-break.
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
extern "C" void fn_801F2F74(WipeObj* pObj) {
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

extern "C" void fn_801F3640(WipeObj* pObj) {
    pObj->mState.Reset(EWipeState_Idle);
    pObj->field_0x24 = -1;
    pObj->field_0x26 = -1;
    pObj->field_0x34 = 0.0f;
    pObj->field_0x30 = 0.0f;
    pObj->field_0x40 = 0;
}

extern "C" void* fn_801F4030(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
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

    if (pObj->mUnk4 == 0 && pObj->mUnk3E == 0) {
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

/**
 * @brief Resets the fields of this wipe layout
 *
 * @param pObj Object
 */
extern "C" void fn_801F444C(RPSportsWipeReplayObj* pObj) {
    RPSportsWipeId id;

    pObj->mUnk10 = -1;
    pObj->mUnkC = -1;
    pObj->mUnk18 = 0.0f;
    pObj->mUnk14 = 0.0f;
    pObj->mUnk1C = 0;
    pObj->mUnk8 = 0;
    pObj->mUnk4 = 0;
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
extern u8 lbl_803C2BA8[];
extern u8 lbl_803C2BCC[];
extern u8 lbl_803C2CF0[];
extern u8 lbl_803C2D08[];

extern char lbl_80387EA0[];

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

extern "C" void* fn_801F27E8(RPSportsWipeObj* pObj, RPSportsWipeEntry* pEntries,
                             s32 mode) {
    static const char* sModelFiles[] = {"G3D/box_round_model.brres",
                                        "G3D/box_count10.brres"};
    static const char* sAnmNames[] = {"round", "count10"};

    void* pFile;
    RPGrpModelAnm* pAnm;
    RPGrpHandle handle;
    s32 i;
    s32 j;

    pObj->mpEntries = pEntries;
    pObj->mpUnk20 = lbl_803C2D08;
    pObj->mUnk8 = -1;
    pObj->mUnk10 = -1;
    pObj->mUnkC = -1;
    pObj->mUnk4 = -1;
    pObj->mUnk18 = 0.0f;
    pObj->mUnk14 = 0.0f;
    pObj->mUnk1C = 0;
    pObj->mUnk24 = -1;
    pObj->mUnk26 = -1;
    pObj->mpModel = NULL;
    pObj->mUnk3C = 0;
    pObj->mUnk40 = 0;
    pObj->mpVtbl = lbl_803C2BCC;
    pObj->mUnk44 = mode;
    pObj->mppModels = NULL;

    if (sModelFiles[mode] != NULL) {
        pObj->mppModels = new RPGrpModel*[lbl_804C2048[mode]];
        RPGrpModelResManager* pMgr = RPGrpModelResManager::GetCurrent();
        pFile = RPSysResourceManager::GetFileFromArchive(
            RP_GET_INSTANCE(RPSysResourceManager)->GetStaticLocalArchive(),
            sModelFiles[mode], NULL);
        handle = pMgr->CreateData(
            RPGrpModelResManager::Type_ResFile, pFile, 0);

        for (i = 0; i < lbl_804C2048[pObj->mUnk44]; i++) {
            pObj->mppModels[i] = RPGrpModel::Construct(
                handle, (const char*)lbl_804BDCE0[mode][i], 3, 0, 0);
            pObj->mppModels[i]->SetDrawScene(7);
            pAnm = pObj->mppModels[i]->GetModelAnm();
            for (j = 0; j <= 5; j++) {
                if (RPGrpModelResManager::GetCurrent()->HasFile(
                        (RPGrpModelResManager::Type)lbl_80387E88[j], handle,
                        sAnmNames[mode])) {
                    pAnm->CreateBuffer((RPGrpModelAnm::Anm)j, 1);
                    pAnm->RegistFromResFile((RPGrpModelAnm::Anm)j, 0, handle,
                                            sAnmNames[mode]);
                    s32 n = pAnm->GetNumFrame((RPGrpModelAnm::Anm)j, 0);
                    if (pObj->mUnk3C > n) {
                        n = pObj->mUnk3C;
                    }
                    pObj->mUnk3C = n;
                }
            }
        }
    }
    return pObj;
}

// TODO(fork): 96.62% registers: the cast grouping gives retail's outer and mid
// offsets, but the inner index still becomes a walking pointer and the base
// folds the 0x5C member offset, so the loop is two instructions short; the
// model and animation calls use the real classes and the name table stays the
// 2D array.
extern "C" void* fn_801F2430(WipeObj* pObj, void* arg1) {
    u8* p = (u8*)pObj;
    void* pFile;
    RPGrpModel* pModel;
    RPGrpModelAnm* pAnm;
    RPGrpHandle handle;
    s32 outer;
    s32 mid;
    s32 inner;
    s32 i;
    s32 anmIdx;

    *(void**)(p + 0x28) = lbl_803C2CF0;
    *(void**)p = arg1;
    *(void**)(p + 0x20) = lbl_803C2D08;
    *(s32*)(p + 0x08) = -1;
    *(s32*)(p + 0x10) = -1;
    *(s32*)(p + 0x0C) = -1;
    *(s32*)(p + 0x04) = -1;
    *(f32*)(p + 0x18) = 0.0f;
    *(f32*)(p + 0x14) = 0.0f;
    *(s32*)(p + 0x1C) = 0;
    *(s16*)(p + 0x24) = -1;
    *(s8*)(p + 0x26) = -1;
    *(void**)(p + 0x2C) = NULL;
    *(s32*)(p + 0x3C) = 0;
    *(u8*)(p + 0x40) = 0;
    *(void**)(p + 0x28) = lbl_803C2BA8;
    *(u8*)(p + 0x41) = 0;

    RPGrpModelResManager* pMgr = RPGrpModelResManager::GetCurrent();
    pFile = RPSysResourceManager::GetFileFromArchive(
        RP_GET_INSTANCE(RPSysResourceManager)->GetStaticLocalArchive(),
        lbl_804BDCF0, NULL);
    handle = pMgr->CreateData(RPGrpModelResManager::Type_ResFile, pFile, 0);
    pModel = RPGrpModel::Construct(handle, lbl_80387EA0 + 0x52A, 3, 0, 0);
    *(RPGrpModel**)(p + 0x2C) = pModel;
    pModel->SetDrawScene(7);
    ((RPGrpModel*)*(void**)(p + 0x2C))
        ->GetModelAnm()
        ->CreateBuffer((RPGrpModelAnm::Anm)0, 2);
    for (anmIdx = 0; anmIdx < 2; anmIdx++) {
        ((RPGrpModel*)*(void**)(p + 0x2C))
            ->GetModelAnm()
            ->RegistFromResFile((RPGrpModelAnm::Anm)0, (u8)anmIdx, handle,
                                lbl_804BDCF8[anmIdx]);
    }
    ((RPGrpModel*)*(void**)(p + 0x2C))
        ->GetModelAnm()
        ->CreateBuffer((RPGrpModelAnm::Anm)1, 1);
    ((RPGrpModel*)*(void**)(p + 0x2C))
        ->GetModelAnm()
        ->RegistFromResFile((RPGrpModelAnm::Anm)1, 0, handle,
                            lbl_80387EA0 + 0x52A);

    for (outer = 0; outer < 2; outer++) {
        for (mid = 0; mid < 10; mid++) {
            for (inner = 0; inner < 8; inner++) {
                pModel = RPGrpModel::Construct(
                    handle, lbl_803C2AC0[outer][mid], 3, 0,
                    0x108);
                *(RPGrpModel**)((u8*)pObj + 0x5C + outer * 0x140 +
                                (mid * 0x20 + inner * 4)) = pModel;
                pModel->SetDrawScene(7);
                pAnm = pModel->GetModelAnm();
                pAnm->CreateBuffer((RPGrpModelAnm::Anm)1, 3);
                for (i = 0; i < 3; i++) {
                    pAnm->RegistFromResFile((RPGrpModelAnm::Anm)1, (u8)i,
                                            handle,
                                            ((char**)lbl_803C2B10)[i]);
                    s32 n = pAnm->GetNumFrame((RPGrpModelAnm::Anm)1, (u8)i);
                    if (*(s32*)(p + 0x3C) > n) {
                        n = *(s32*)(p + 0x3C);
                    }
                    *(s32*)(p + 0x3C) = n;
                }
            }
        }
    }
    *(s32*)(p + 0x3C) = 0x50;
    return pObj;
}

#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPGraphics/RPGrpCaptureTexture.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPGraphics/RPGrpTexture.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

extern "C" char lbl_80387EA0[];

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

extern char* const lbl_803C29F8[];
extern char* lbl_803C2A40[];
extern u8 lbl_803C2BF0[];

extern "C" int sprintf(char* pBuf, const char* pFormat, ...);

/**
 * @brief Builds the effect side of a wipe object
 *
 * @param pObj Object
 * @param pEntries Layout entry table
 * @param mode Effect mode
 */
// TODO(fork): 98.45% registers: the null check reads the name through
// mUnk44, so its index is recomputed (lwz/slwi) where retail reuses the mode
// index it already has in r31; the rest of the body is the target's.
extern "C" void* fn_801F2FB4(RPSportsWipeObj* pObj,
                            RPSportsWipeEntry* pEntries, s32 mode) {
    char buf[0x100];
    RPGrpModelAnm* pAnm;
    RPGrpHandle handle;
    s32 i;

    pObj->mpVtbl = lbl_803C2CF0;
    pObj->mUnk44 = mode;
    pObj->mpEntries = pEntries;
    pObj->mpUnk20 = lbl_803C2D08;
    pObj->mUnk8 = -1;
    pObj->mUnk10 = -1;
    pObj->mUnkC = -1;
    pObj->mUnk4 = -1;
    pObj->mUnk18 = 0.0f;
    pObj->mUnk14 = 0.0f;
    pObj->mUnk1C = 0;
    pObj->mUnk24 = -1;
    pObj->mUnk26 = -1;
    pObj->mpModel = NULL;
    pObj->mUnk3C = 0;
    pObj->mUnk40 = 0;
    pObj->mpVtbl = lbl_803C2BF0;
    pObj->mppModels = NULL;

    sprintf(buf, lbl_80387EA0 + 0x57A, lbl_803C29F8[mode]);
    if (lbl_803C29F8[pObj->mUnk44] != NULL) {
        handle = RPGrpModelResManager::GetCurrent()->CreateData(
            RPGrpModelResManager::Type_ResFile,
            RPSysResourceManager::GetFileFromArchive(
                RP_GET_INSTANCE(RPSysResourceManager)->GetStaticLocalArchive(),
                buf, NULL));

        pObj->mpModel = RPGrpModel::Construct(handle, lbl_803C2A40[mode], 3, 0, 0);
        pObj->mpModel->SetDrawScene(7);
        pAnm = pObj->mpModel->GetModelAnm();
        for (i = 0; i <= 5; i++) {
            if (RPGrpModelResManager::GetCurrent()->HasFile(
                    (RPGrpModelResManager::Type)lbl_80387E88[i], handle,
                    lbl_803C2A40[mode])) {
                pAnm->CreateBuffer((RPGrpModelAnm::Anm)i, 1);
                pAnm->RegistFromResFile((RPGrpModelAnm::Anm)i, 0, handle,
                                        lbl_803C2A40[mode]);
                s32 n = pAnm->GetNumFrame((RPGrpModelAnm::Anm)i, 0);
                if (pObj->mUnk3C > n) {
                    n = pObj->mUnk3C;
                }
                pObj->mUnk3C = n;
            }
        }
    }

    if (pObj->mUnk44 == 0) {
        pObj->mpEffect = new RPSysEffect(lbl_80387EA0 + 0x587, 7, 0);
    }
    return pObj;
}

/**
 * @brief Head of the wipe object: its virtual interface
 */
class WipeObjVt { // fabricated: the real class is not identified
public:
    u8 pad_0x00[0x28]; // the WipeObj data before the vptr

    virtual void vf08(); // at 0x8
    virtual void vf0C(); // at 0xC
    virtual void vf10(); // at 0x10
    virtual void vf14(); // at 0x14
    virtual void vf18(); // at 0x18
    virtual f32 vf1C();  // at 0x1C
    virtual s32 vf20();  // at 0x20
};

/**
 * @brief Wipe replay layout object played by fn_801F1D4C
 */
extern const char* lbl_803C2B20[];

struct WipeReplayLayout : RPSportsWipeState { // fabricated: the real class is not identified
    void* mpVtbl;                          // at 0x28
    RPGrpModel* mpModel;                   // at 0x2C
    nw4r::math::VEC2 mPos;                 // at 0x30
    s32 mUnk38;                            // at 0x38
    s32 mUnk3C;                            // at 0x3C
    u8 mUnk40;                             // at 0x40
    s8 mUnk41;                             // at 0x41
    char unk42[2];                         // at 0x42
    s32 mCounts[2][2];                     // at 0x44
    f32 mUnk54;                            // at 0x54
    s32 mUnk58;                            // at 0x58
    RPGrpModel* mppModels[2][10][8];       // at 0x5C
    RPGrpModel* mppSlots[2][2][3];         // at 0x2DC
};

/**
 * @brief Advances the wipe replay layout by one frame
 *
 * @param pObj Object
 */
// TODO(fork): 94.87% registers: the state update, the switch dispatch and both update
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
extern "C" void fn_801F1D4C(WipeReplayLayout* pObj) {
    s32 i = 0;
    s32 state = pObj->mUnk8;

    pObj->mUnk18 = pObj->mUnk14;
    if (state != -1) {
        if (state != pObj->mUnk4) {
            pObj->mUnkC = pObj->mUnk4;
            pObj->mUnk4 = state;
        }
        pObj->mUnk8 = -1;
    }

    if (pObj->mUnk4 != pObj->mUnkC) {
        pObj->mUnk10 = pObj->mUnkC;
        pObj->mUnk18 = 0.0f;
        pObj->mUnk14 = 0.0f;
        pObj->mUnk1C = 0;
    } else {
        pObj->mUnk14 += 1.0f;
    }

    pObj->mUnkC = pObj->mUnk4;
    switch (pObj->mUnk4) {
    case 1: {
        if (pObj->mUnk54 >= (f32)pObj->mUnk3C) {
            pObj->mUnk8 = 0;
            return;
        }
        if ((u32)pObj->mUnk14 == 0) {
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
            if ((u32)pObj->mUnk14 >= 0x44 &&
                (u32)(timer + 0x44) > (u32)pObj->mUnk14) {
                inRange = 0;
            }
        } else {
            inRange = (u32)pObj->mUnk14 <= 0x44;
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

        f32 scale = ((WipeObjVt*)pObj)->vf1C();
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
        if ((u32)pObj->mUnk14 == 0) {
            pObj->mUnk24 = -1;
            pObj->mUnk54 = 0.0f;
        }
        break;
    }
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
        if (((WipeObjVt*)pObj)->vf20() != 0) {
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

            f32 scale = ((WipeObjVt*)pObj)->vf1C();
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

extern "C" u32 lbl_803C29D4[];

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

// ---------------------------------------------------------------------------
// fn_801F3780 / fn_801F3D5C: wipe layout update and construction
// ---------------------------------------------------------------------------

extern u16 sTVModeHeights__Q23EGG6Screen;

extern char* lbl_804BDCC0[2];
extern char* lbl_804BDCC8[2];
extern char* lbl_804BDCD0[2];
extern char* lbl_803C29E0[];
extern u8 lbl_803C2C38[];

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

// TODO(fork): 98.73% registers: the const scale fixes the earlier load order;
// the matrix tail still loads scale.y one block early (retail reads it after
// the mtx[0][3]/[1][3] stores) and colours the mtx stores f1 where retail uses
// f0; the rest of the function is the target's. MTX34SetBase is inlined.
extern "C" void fn_801F3780(WipeObj* pObj) {
    u8* p = (u8*)pObj;
    nw4r::math::MTX34 mtx;
    const nw4r::math::VEC3 scale(
        (f32)(&sTVModeWidths__Q23EGG6Screen)[1] / 42.0f,
        (f32)(&sTVModeHeights__Q23EGG6Screen)[1] / 24.0f,
        lbl_804C2050);
    nw4r::math::VEC3 worldPos;
    f32 zero = 0.0f;
    nw4r::math::VEC2 pos(zero, zero);

    s32 index = pObj->field_0x24;
    RPGrpView* pView = index != -1
                           ? (RPGrpView*)((WipeEntry*)*(void**)p)[index].field_0x04
                           : NULL;
    pView->GetScreenToWorld(&worldPos, pos);

    PSMTXTrans(mtx, worldPos.x, worldPos.y, worldPos.z);

    ((RPGrpModel*)pObj->mpModels[0])->SetBaseScale(scale.x, scale.y, scale.z);

    nw4r::g3d::ScnObj* pScnObj = ((RPGrpModel*)pObj->mpModels[0])->GetScnObj();
    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }
    ((RPGrpModel*)pObj->mpModels[0])->Calc();
    ((RPGrpModel*)pObj->mpModels[0])->Entry();

    const nw4r::math::MTX34* pMtxA = ((RPGrpModel*)pObj->mpModels[0])
                                        ->GetWorldMtx(((RPGrpModel*)pObj->mpModels[0])
                                                          ->GetJointIndex(lbl_80387EA0 + 0x58F));
    const nw4r::math::MTX34* pMtxB = ((RPGrpModel*)pObj->mpModels[0])
                                        ->GetWorldMtx(((RPGrpModel*)pObj->mpModels[0])
                                                          ->GetJointIndex(lbl_80387EA0 + 0x597));

    nw4r::math::VEC3 dir(pMtxA->m[0][3] - pMtxB->m[0][3],
                        pMtxA->m[1][3] - pMtxB->m[1][3],
                        pMtxA->m[2][3] - pMtxB->m[2][3]);

    MTX34SetBaseInline((nw4r::math::MTX34*)(p + 0x74), 1,
                       nw4r::math::VEC3Normalize(&dir, &dir));
    MTX34SetBaseInline((nw4r::math::MTX34*)(p + 0x74), 2,
                       &RPUtlDohMath::AXIS_ZP);
    RPUtlDohMath::MTX34Normalize((nw4r::math::MTX34*)(p + 0x74),
                                (nw4r::math::MTX34*)(p + 0x74),
                                RPUtlDohMath::AxisOrder_ZY);

    ((nw4r::math::MTX34*)(p + 0x74))->m[0][3] = mtx.m[0][3];
    ((nw4r::math::MTX34*)(p + 0x74))->m[1][3] = mtx.m[1][3];
    ((nw4r::math::MTX34*)(p + 0x74))->m[2][3] = mtx.m[2][3];

    ((nw4r::math::VEC3*)(p + 0xA4))->z = scale.y;
    ((nw4r::math::VEC3*)(p + 0xA4))->y = scale.y;
    ((nw4r::math::VEC3*)(p + 0xA4))->x = scale.y;

    for (s32 i = 0; i < 6; i++) {
        pObj->mppEffects[i]->setMtx(*(nw4r::math::MTX34*)(p + 0x74));
        pObj->mppEffects[i]->setScale(*(nw4r::math::VEC3*)(p + 0xA4));
        pObj->mppEffects[i]->update();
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

    fn_801F3780(pObj);

    return result;
}

/**
 * @brief Constructs a wipe layout object
 *
 * @param pObj Object
 * @param pData Layout data
 */
// TODO(fork): 96.20% registers: the offset-indexed capture and effect writes
// match retail's layout, but the screen write keeps a walking pointer and the
// init pair plus one saved-register shift remain; the init source order was
// already the target's.
WipeReplayObj::WipeReplayObj(u8* pData) {
    mpId = pData;
    field_0x20 = lbl_803C2D08;
    mState.Clear();
    field_0x24 = -1;
    field_0x26 = -1;
    field_0x28 = lbl_803C2C38;
    mpModel = NULL;
    mNumFrame = 0;

    int isBoxing = *pData != 0;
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
        (*(RPGrpScreen**)((u8*)this + 0x4C + i * 4)) =
            new RPGrpScreen(0.0f, 0.0f, EGG::Screen::GetSizeYMax(),
                            EGG::Screen::GetSizeYMax(), NULL,
                            EGG::Screen::CANVAS_CC);
        (*(RPGrpScreen**)((u8*)this + 0x4C + i * 4))->SetProjectionAbsolute();

        (*(RPGrpCaptureTexture**)((u8*)this + i * 4 + 0x44)) = new RPGrpCaptureTexture((*(RPGrpScreen**)((u8*)this + 0x4C + i * 4)), (GXTexFmt)4, 0);
        (*(RPGrpCaptureTexture**)((u8*)this + i * 4 + 0x44))->SetEfbFlags(7);

        mpModel->ReplaceTexture(lbl_804BDCD0[i], RPGrpTexture((*(RPGrpCaptureTexture**)((u8*)this + i * 4 + 0x44))), false);
    }

    field_0x54 = 0;
    field_0x3F = -1;
    field_0x58 = 0;
    field_0x40 = -1;

    for (int i = 0; i < 6; i++) {
        (*(RPSysEffect**)((u8*)this + i * 4 + 0x5C)) = new RPSysEffect(lbl_803C29E0[i], 7, 0);
    }
}
