#include <types.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsLytWipeReplay.h>

#include <Pack/RPGraphics/RPGrpCaptureTexture.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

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
    s32 field_0x04;    // offset 0x4, size 0x4
    s32 field_0x08;    // offset 0x8, size 0x4
    s32 field_0x0C;    // offset 0xC, size 0x4
    s32 field_0x10;    // offset 0x10, size 0x4
    f32 field_0x14;    // offset 0x14, size 0x4
    f32 field_0x18;    // offset 0x18, size 0x4
    s32 field_0x1C;    // offset 0x1C, size 0x4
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
    WipeModel* field_0x48; // offset 0x48, size 0x4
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
    RPSysEffect* mppEffects[6]; // at 0x5C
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
extern const f32 lbl_804C204C;

/**
 * @brief Updates the wipe target flags for the current entry
 *
 * @param pObj Object
 */
extern "C" void fn_801F4070(WipeObj* pObj) {
    WipeTarget* pTarget;
    s32 index;
    s32 flag;

    if (pObj->field_0x04 != 1) {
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
    f32 value = lbl_804C204C;
    RPSportsWipeId id;
    s32 i;

    pObj->field_0x10 = -1;
    pObj->field_0x0C = -1;
    pObj->field_0x18 = value;
    pObj->field_0x14 = value;
    pObj->field_0x1C = 0;
    pObj->field_0x08 = 0;
    pObj->field_0x04 = 0;
    pObj->field_0x24 = -1;
    pObj->field_0x26 = -1;
    pObj->field_0x2C16 = 0;
    id.mData[0] = lbl_804C2044;
    id.mData[1] = lbl_804C2045;
    id.mData[2] = lbl_804C2046;
    id.mData[3] = lbl_804C2047;
    pObj->mId = id;
    pObj->field_0x34 = value;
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
    pObj->field_0x10 = -1;
    pObj->field_0x0C = -1;
    pObj->field_0x18 = 0.0f;
    pObj->field_0x14 = 0.0f;
    pObj->field_0x1C = 0;
    pObj->field_0x08 = 0;
    pObj->field_0x04 = 0;
    pObj->field_0x24 = -1;
    pObj->field_0x26 = -1;
    pObj->field_0x34 = 0.0f;
    pObj->field_0x30 = 0.0f;
    pObj->field_0x40 = 0;
    pObj->field_0x58 = 0;
    pObj->field_0x54 = 0.0f;
}

extern "C" void fn_801F27A8(WipeObj* pObj) {
    pObj->field_0x10 = -1;
    pObj->field_0x0C = -1;
    pObj->field_0x18 = 0.0f;
    pObj->field_0x14 = 0.0f;
    pObj->field_0x1C = 0;
    pObj->field_0x08 = 0;
    pObj->field_0x04 = 0;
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
extern const f32 lbl_804C2060;
extern const f32 lbl_804C2064;
extern const f32 lbl_804C2068;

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
    if (pObj->field_0x04 == 1 && pObj->field_0x44 == 0) {
        index = pObj->field_0x24;
        found = GetWipeEntry(pObj, index) != NULL &&
                spCurrentView__13RPGrpRenderer == GetWipeEntry(pObj, index);
        pObj->field_0x48->SetVisible(found == 0);
    }
}

// TODO(fork): 95.98% registers: retail loads the 1.0f constant twice, once for the outer
// product before the sTVMode load and once for the blend, so the source read it once early;
// that body matches byte for byte after the sTVMode load and gets f6/f4/f5 for the three
// hoisted constants when 1.0f is declared after 22.0f and tvRatio, but the compiler then
// schedules the sTVMode load first. One load came out of asking for it only in the blend.
extern "C" f32 fn_801F2B30(WipeObj* pObj) {
    f32 scale = lbl_804C2060;
    f32 tvRatio;
    f32 ratio;
    u16 width;
    s32 index;
    u8* pPane;
    u8* pScale;
    f32 value;

    if (sTVMode__Q23EGG6Screen == 1) {
        tvRatio = lbl_804C2064;
    } else {
        tvRatio = lbl_804C2068;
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

    scale = lbl_804C2060;

    if (sTVMode__Q23EGG6Screen == 1) {
        tvRatio = lbl_804C2064;
    } else {
        tvRatio = lbl_804C2068;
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
    pObj->field_0x10 = -1;
    pObj->field_0x0C = -1;
    pObj->field_0x18 = 0.0f;
    pObj->field_0x14 = 0.0f;
    pObj->field_0x1C = 0;
    pObj->field_0x08 = 0;
    pObj->field_0x04 = 0;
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
    pObj->field_0x10 = -1;
    pObj->field_0x0C = -1;
    pObj->field_0x18 = 0.0f;
    pObj->field_0x14 = 0.0f;
    pObj->field_0x1C = 0;
    pObj->field_0x08 = 0;
    pObj->field_0x04 = 0;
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

extern void* lbl_804BDCD8[2];
extern void** lbl_804BDCE0[2];
extern char* lbl_804BDCE8[2];
extern char* lbl_804BDCF0;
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

// TODO(fork): 86.05% registers: the init stores and the callee-saved register
// allocation still differ; the model and animation calls use the real classes.
extern "C" void* fn_801F27E8(RPSportsWipeObj* pObj, RPSportsWipeEntry* pEntries,
                             s32 mode) {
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
    pObj->mUnk18 = lbl_804C204C;
    pObj->mUnk14 = lbl_804C204C;
    pObj->mUnk1C = 0;
    pObj->mUnk24 = -1;
    pObj->mUnk26 = -1;
    pObj->mpModel = NULL;
    pObj->mUnk3C = 0;
    pObj->mUnk40 = 0;
    pObj->mpVtbl = lbl_803C2BCC;
    pObj->mUnk44 = mode;
    pObj->mppModels = NULL;

    if (lbl_804BDCD8[mode] != NULL) {
        pObj->mppModels = new RPGrpModel*[lbl_804C2048[mode]];
        pFile = RPSysResourceManager::GetFileFromArchive(
            RP_GET_INSTANCE(RPSysResourceManager)->GetStaticLocalArchive(),
            (const char*)lbl_804BDCD8[mode], NULL);
        handle = RPGrpModelResManager::GetCurrent()->CreateData(
            RPGrpModelResManager::Type_ResFile, pFile, 0);

        for (i = 0; i < lbl_804C2048[pObj->mUnk44]; i++) {
            pObj->mppModels[i] = RPGrpModel::Construct(
                handle, (const char*)lbl_804BDCE0[mode][i], 3, 0, 0);
            pObj->mppModels[i]->SetDrawScene(7);
            pAnm = pObj->mppModels[i]->GetModelAnm();
            for (j = 0; j <= 5; j++) {
                if (RPGrpModelResManager::GetCurrent()->HasFile(
                        (RPGrpModelResManager::Type)lbl_80387E88[j], handle,
                        lbl_804BDCE8[mode])) {
                    pAnm->CreateBuffer((RPGrpModelAnm::Anm)j, 1);
                    pAnm->RegistFromResFile((RPGrpModelAnm::Anm)j, 0, handle,
                                            lbl_804BDCE8[mode]);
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

// TODO(fork): 88.01% registers: the init stores and the 2x10x8 model loop's
// register allocation still differ; the model and animation calls use the real
// classes and the model name table is indexed as the 2D array it is.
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
    u8 anmIdx;

    *(void**)(p + 0x28) = lbl_803C2CF0;
    *(void**)p = arg1;
    *(void**)(p + 0x20) = lbl_803C2D08;
    *(s32*)(p + 0x08) = -1;
    *(s32*)(p + 0x10) = -1;
    *(s32*)(p + 0x0C) = -1;
    *(s32*)(p + 0x04) = -1;
    *(f32*)(p + 0x18) = lbl_804C204C;
    *(f32*)(p + 0x14) = lbl_804C204C;
    *(s32*)(p + 0x1C) = 0;
    *(s16*)(p + 0x24) = -1;
    *(s8*)(p + 0x26) = -1;
    *(void**)(p + 0x2C) = NULL;
    *(s32*)(p + 0x3C) = 0;
    *(u8*)(p + 0x40) = 0;
    *(void**)(p + 0x28) = lbl_803C2BA8;
    *(u8*)(p + 0x41) = 0;

    pFile = RPSysResourceManager::GetFileFromArchive(
        RP_GET_INSTANCE(RPSysResourceManager)->GetStaticLocalArchive(),
        lbl_804BDCF0, NULL);
    handle = RPGrpModelResManager::GetCurrent()->CreateData(
        RPGrpModelResManager::Type_ResFile, pFile, 0);
    pModel = RPGrpModel::Construct(handle, lbl_80387EA0 + 0x52A, 3, 0, 0);
    *(RPGrpModel**)(p + 0x2C) = pModel;
    pModel->SetDrawScene(7);
    ((RPGrpModel*)*(void**)(p + 0x2C))
        ->GetModelAnm()
        ->CreateBuffer((RPGrpModelAnm::Anm)0, 2);
    for (anmIdx = 0; anmIdx < 2; anmIdx++) {
        ((RPGrpModel*)*(void**)(p + 0x2C))
            ->GetModelAnm()
            ->RegistFromResFile((RPGrpModelAnm::Anm)0, anmIdx, handle,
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
                *(RPGrpModel**)(p + 0x5C + outer * 0x140 + mid * 0x20 +
                                inner * 4) = pModel;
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

// TODO(fork): first draft from the disassembly; the effect blocks and the member
// effect calls are reconstructed, the remaining diff is registers and types.
extern "C" void fn_801F2BE8(WipeObj* pObj) {
    fn_801F3314(pObj);
    if (pObj->field_0x04 != 1) {
        return;
    }

    nw4r::math::VEC3 vec;
    u8* pTarget = (u8*)pObj->field_0x2C;
    f32* pMtx = (f32*)(*(u8**)(pTarget + 0x40) + 8);
    vec.x = pMtx[4];
    vec.y = pMtx[8];
    vec.z = pMtx[12];

    switch (pObj->field_0x44) {
    case 0: {
        if ((u32)pObj->field_0x14 != 0) {
            break;
        }
        RPSysEffect* pEff = (RPSysEffect*)pObj->field_0x48;
        pEff->create();
        pEff->setPos(vec);
        pEff->setScale(*(nw4r::math::VEC3*)(pTarget + 0x20));
        pEff->update();
        break;
    }
    case 6: {
        if ((u32)pObj->field_0x14 != 0) {
            break;
        }
        RPSysEffect effect(lbl_80387EA0 + 0x534, 7, 0);
        effect.create();
        effect.setPos(vec);
        effect.setScale(*(nw4r::math::VEC3*)(pTarget + 0x20));
        effect.update();
        break;
    }
    case 7: {
        if ((u32)pObj->field_0x14 != 0) {
            break;
        }
        RPSysEffect effect(lbl_80387EA0 + 0x546, 7, 0);
        effect.create();
        effect.setPos(vec);
        effect.setScale(*(nw4r::math::VEC3*)(pTarget + 0x20));
        effect.update();
        break;
    }
    case 14: {
        if ((u32)pObj->field_0x14 != 0x1F) {
            break;
        }
        RPSysEffect effect(lbl_80387EA0 + 0x558, 7, 0);
        effect.create();
        effect.setPos(vec);
        effect.setScale(*(nw4r::math::VEC3*)(pTarget + 0x20));
        effect.update();
        break;
    }
    case 16: {
        if ((u32)pObj->field_0x14 != 0) {
            break;
        }
        RPSysEffect effect(lbl_80387EA0 + 0x569, 7, 0);
        effect.create();
        effect.setPos(vec);
        effect.setScale(*(nw4r::math::VEC3*)(pTarget + 0x20));
        effect.update();
        break;
    }
    default:
        break;
    }
}

extern char* lbl_803C29F8[];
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
// TODO(fork): 90.02% registers: the model and animation setup is written
// through the declared API; the register allocation is not settled yet.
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
    pObj->mUnk18 = lbl_804C204C;
    pObj->mUnk14 = lbl_804C204C;
    pObj->mUnk1C = 0;
    pObj->mUnk24 = -1;
    pObj->mUnk26 = -1;
    pObj->mpModel = NULL;
    pObj->mUnk3C = 0;
    pObj->mUnk40 = 0;
    pObj->mpVtbl = lbl_803C2BF0;
    pObj->mppModels = NULL;

    sprintf(buf, lbl_80387EA0 + 0x57A, lbl_803C29F8[mode]);
    if (lbl_803C29F8[mode] != NULL) {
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
// TODO(fork): 94.51% registers: the mode-1 slot pointer induction variables and the
// 17-register allocation are not matched; the state update and both update loops
// are complete.
extern "C" void fn_801F1D4C(WipeReplayLayout* pObj) {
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
        for (s32 i = 0; i < 2; i++) {
            for (s32 j = 0; j < 2; j++) {
                for (s32 k = 0; k < 3; k++) {
                    s32 slot = i * 6 + j * 3 + k;
                    RPGrpModel* pModel = pObj->mppSlots[i][j][k];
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

// TODO(fork): 97.25% registers: the state machine matches; retail reloads field_0x04
// once at the switch dispatch (we reuse the store's load), loads field_0x04 before
// field_0x0C in the state test (we do the reverse) and keeps the counter clamp's max in
// r0 (ours r5, addi where retail has subi). The virtual interface and the wipe entry
// types are reconstructed.
extern "C" void fn_801F3314(WipeObj* pObj) {
    s32 state = pObj->field_0x08;

    pObj->field_0x18 = pObj->field_0x14;
    if (state != -1) {
        if (state != pObj->field_0x04) {
            pObj->field_0x0C = pObj->field_0x04;
            pObj->field_0x04 = state;
        }
        pObj->field_0x08 = -1;
    }

    if (pObj->field_0x04 != pObj->field_0x0C) {
        f32 zero = lbl_804C204C;
        pObj->field_0x10 = pObj->field_0x0C;
        pObj->field_0x18 = zero;
        pObj->field_0x14 = zero;
        pObj->field_0x1C = 0;
    } else {
        pObj->field_0x14 += lbl_804C2050;
    }

    pObj->field_0x0C = pObj->field_0x04;

    switch (pObj->field_0x04) {
    case 1:
        if ((u32)pObj->field_0x14 == 0) {
            pObj->field_0x38 = 0;
            for (s32 i = 0; i <= 5; i++) {
                RPGrpModelAnm* pAnm = ((RPGrpModel*)pObj->field_0x2C)->GetModelAnm();
                if (*(u16*)((u8*)pAnm + 0x2 + i * 2) != 0) { // mAnmNum[i], protected
                    pAnm->Start((RPGrpModelAnm::Anm)i, 0, lbl_804C204C);
                }
            }
        }
        if (pObj->field_0x38 >= pObj->field_0x3C || (pObj->field_0x40 & 2) != 0) {
            pObj->field_0x08 = 0;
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
        } else if ((pObj->field_0x40 & 1) != 0) {
            s32 frame = pObj->field_0x38;
            s32 last = pObj->field_0x3C;
            s32 max = 0x1E;
            last -= 1;
            if (last < 0x1E) {
                max = last;
            }
            if (frame < max) {
                pObj->field_0x38 += 1;
            }
        } else {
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
        if ((u32)pObj->field_0x14 == 0) {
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
        pAnm->Start(RPGrpModelAnm::Anm_Chr, 0, lbl_804C204C);
        pAnm->Start(RPGrpModelAnm::Anm_Clr, 0, lbl_804C204C);
        pAnm->Start(RPGrpModelAnm::Anm_TexSrt, 0, lbl_804C204C);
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
    PSMTXTrans(mtx, lbl_804C204C, lbl_804C204C, -23.0f);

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
extern const f32 lbl_804C2078;
extern const f32 lbl_804C207C;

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

// TODO(fork): 97.57% registers: the matrix tail loads scale.y one block early
// (retail reads it after the mtx[0][3]/[1][3] stores) and colours the mtx
// stores f1 where retail uses f0; the rest of the function is the target's.
// MTX34SetBase is inlined.
extern "C" void fn_801F3780(WipeObj* pObj) {
    u8* p = (u8*)pObj;
    nw4r::math::MTX34 mtx;
    nw4r::math::VEC3 scale(
        (f32)(&sTVModeWidths__Q23EGG6Screen)[1] / lbl_804C207C,
        (f32)(&sTVModeHeights__Q23EGG6Screen)[1] / lbl_804C2078,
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
// TODO(fork): 99.62% registers: the attach loop now keeps retail's two induction
// pointers; retail colours its counters one register lower and writes the invalid
// view index as -1 where this body narrows it to 0xff.
extern "C" s32 fn_801F3A64(WipeObj* pObj, s32 arg) {
    RPGrpModel* pModel = (RPGrpModel*)pObj->mpModels[0];
    RPGrpModelAnm* pAnm = pModel->GetModelAnm();
    s32 frame;
    s32 result;
    s32 i;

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

            for (i = 0; i < 6; i++) {
                pObj->mppEffects[i]->forceKill();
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
        for (i = 5; i >= 0; i--) {
            pObj->mppEffects[i]->create();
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
 * @brief Replay wipe object as its constructor lays it out
 */
struct WipeReplayObj { // fabricated: the real class is not identified
    u8* mpId;                          // at 0x0
    s32 field_0x04;                    // at 0x4
    s32 field_0x08;                    // at 0x8
    s32 field_0x0C;                    // at 0xC
    s32 field_0x10;                    // at 0x10
    f32 field_0x14;                    // at 0x14
    f32 field_0x18;                    // at 0x18
    s32 field_0x1C;                    // at 0x1C
    void* field_0x20;                  // at 0x20
    s16 field_0x24;                    // at 0x24
    s8 field_0x26;                     // at 0x26
    void* field_0x28;                  // at 0x28
    u8 pad_0x2C[0x38 - 0x2C];          // at 0x2C
    RPGrpModel* mpModel;               // at 0x38
    s16 mNumFrame;                     // at 0x3C
    s8 field_0x3E;                     // at 0x3E
    s8 field_0x3F;                     // at 0x3F
    s8 field_0x40;                     // at 0x40
    RPGrpCaptureTexture* mpCapture[2]; // at 0x44
    RPGrpScreen* mpScreen[2];          // at 0x4C
    s32 field_0x54;                    // at 0x54
    s32 field_0x58;                    // at 0x58
    RPSysEffect* mpEffect[6];          // at 0x5C

    WipeReplayObj(u8* pData);
};

/**
 * @brief Constructs a wipe layout object
 *
 * @param pObj Object
 * @param pData Layout data
 */
// TODO(fork): 92.11% registers: the init store pair is ordered the other way
// and the screen-loop base stays in a register; the rest is FPR/GPR allocation.
WipeReplayObj::WipeReplayObj(u8* pData) {
    mpId = pData;
    field_0x20 = lbl_803C2D08;
    field_0x08 = -1;
    field_0x10 = -1;
    field_0x0C = -1;
    field_0x04 = -1;
    field_0x18 = 0.0f;
    field_0x14 = 0.0f;
    field_0x1C = 0;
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
        mpScreen[i] =
            new RPGrpScreen(0.0f, 0.0f, EGG::Screen::GetSizeYMax(),
                            EGG::Screen::GetSizeYMax(), NULL,
                            EGG::Screen::CANVAS_CC);
        mpScreen[i]->SetProjectionAbsolute();

        mpCapture[i] = new RPGrpCaptureTexture(mpScreen[i], (GXTexFmt)4, 0);
        mpCapture[i]->SetEfbFlags(7);

        mpModel->ReplaceTexture(lbl_804BDCD0[i], RPGrpTexture(mpCapture[i]), false);
    }

    field_0x54 = 0;
    field_0x3F = -1;
    field_0x58 = 0;
    field_0x40 = -1;

    for (int i = 0; i < 6; i++) {
        mpEffect[i] = new RPSysEffect(lbl_803C29E0[i], 7, 0);
    }
}
