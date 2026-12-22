#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSports/RPSportsCommon/Unk801CBB00.h>
#include <Pack/RPSports/RPSportsCommon/Unk80206A70.h>
#include <Pack/RPSports/RPSportsCommon/Unk80206B6C.h>
#include <Pack/RPSports/RPSportsCommon/Unk803C34B8.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPKernel/RPSysStringUtility.h>

/**
 * @brief Object operated on by this unit
 */
struct Unk80206A10 {
    // total size: 0xC
    RPSysLayout* pLayout; // offset 0x0, size 0x4
    u8 pad_04[0x8 - 0x4];  // offset 0x4, size 0x4
    u8 field_0x8;         // offset 0x8, size 0x1
};

/**
 * @brief Object formatted by fn_802068A4
 */
struct Unk802068A4 {
    u8 pad_00[0x4];    // offset 0x0
    s32 field_0x4;     // offset 0x4
    s32 field_0x8;     // offset 0x8
    s32 field_0xC;     // offset 0xC
    s32 entries[1];    // offset 0x10
};

// Extern Data
extern "C" f32 lbl_804C21F8;

// Extern Functions
extern "C" f32 fn_8020634C(f32 value);

/**
 * @brief Formats one entry of the object's value table into a string
 *
 * @param pObj Object
 * @param index Entry index
 * @param[out] pBuffer String buffer
 * @param maxLen Buffer length
 * @param fullSize Whether to use full-width characters
 *
 * @return Whether the value is a singular noun
 */
extern "C" bool fn_802068A4(Unk802068A4* pObj, int index, wchar_t* pBuffer,
                            u32 maxLen, bool fullSize) {
    s32 value = pObj->entries[index];
    bool singular;

    if (pObj->field_0x4 == 2 && pObj->field_0x8 == 0 && pObj->field_0xC == 1) {
        f32 f = 0.01f * (f32)value;
        RPSysProjectLocal* pLocal = RPSysProjectLocal::instance();
        if (pLocal != NULL &&
            pLocal->getRegion() == RPSysProjectLocal::ERegion_NTSC_U) {
            if (300.0f == f) {
                f = 1000.0f;
            } else if (pLocal != NULL &&
                       pLocal->getRegion() == RPSysProjectLocal::ERegion_NTSC_U) {
                f = 3.28084f * f;
            }
        }
        singular = (s32)RPSysStringUtility::IsSingular(f);
        RPSysStringUtility::GetStringHalfSizeNumber(
            f, 4, 1, pBuffer, maxLen, false,
            RPSysStringUtility::FillType_HalfWidth);
    } else {
        singular = (s32)RPSysStringUtility::IsSingular(value);
        if (fullSize) {
            RPSysStringUtility::GetStringHalfSizeNumber(value, pBuffer, maxLen,
                                                       false);
        } else {
            RPSysStringUtility::GetStringFullSizeNumber(value, pBuffer, maxLen,
                                                       false);
        }
    }

    return singular;
}

/**
 * @brief Stores a value in an array
 */
extern "C" void fn_80206A10(Unk80206A70* pObj, int index, u32 value)
    DECOMP_DONT_INLINE {
    pObj->mKey.mUnkC[index] = value;
}

/**
 * @brief Loads a value from an array
 */
extern "C" u32 fn_80206A20(Unk80206A70* pObj, int index) {
    return pObj->mKey.mUnkC[index];
}

/**
 * @brief Clears a flag
 */
extern "C" void fn_80206B24(Unk80206B6C* pObj) {
    pObj->mUnk08 = 0;
}

/**
 * @brief Sets a flag
 */
extern "C" void fn_80206B30(Unk80206B6C* pObj) {
    pObj->mUnk08 = 1;
}

/**
 * @brief Draws the layout when the flag is set
 */
extern "C" void fn_80206B3C(Unk80206B6C* pObj) {
    if (pObj->mUnk08) {
        pObj->mpLayout->draw();
    }
}

/**
 * @brief Clears the first word of an object
 */
extern "C" void fn_80206C9C(u8* pObj) {
    *(u32*)pObj = 0;
}

// Extern Data
extern "C" u32 lbl_803C34D8[];

/**
 * @brief Constructor
 */
extern "C" void fn_80206A70(Unk80206A70* pObj, u32 arg10, u32 arg14) {
    pObj->mpVtbl = lbl_803C34D8;
    pObj->mKey.mUnk0 = 5;
    pObj->mKey.mUnk4 = 3;
    pObj->mKey.mUnk8 = 3;
    pObj->mKey.mUnk18 = 0;
    pObj->mKey.mUnk1C = 0;
    pObj->mKey.mUnkC[2] = 0;
    pObj->mKey.mUnkC[0] = arg10;
    pObj->mKey.mUnkC[1] = arg14;
}

/**
 * @brief Constructor
 */
extern "C" void fn_80206AAC(Unk80206A70* pObj, u32 arg10) {
    pObj->mpVtbl = lbl_803C34D8;
    pObj->mKey.mUnk0 = 5;
    pObj->mKey.mUnk4 = 3;
    pObj->mKey.mUnk8 = 3;
    pObj->mKey.mUnk18 = 0;
    pObj->mKey.mUnk1C = 0;
    pObj->mKey.mUnkC[1] = 0;
    pObj->mKey.mUnkC[2] = 0;
    pObj->mKey.mUnkC[0] = arg10;
}

/**
 * @brief Constructor
 */
extern "C" void fn_80206AE8(Unk80206A70* pObj) {
    pObj->mpVtbl = lbl_803C34D8;
    pObj->mKey.mUnk0 = 5;
    pObj->mKey.mUnk4 = 3;
    pObj->mKey.mUnk8 = 3;
    pObj->mKey.mUnk18 = 0;
    pObj->mKey.mUnk1C = 0;
    pObj->mKey.mUnkC[0] = 0;
    pObj->mKey.mUnkC[1] = 0;
    pObj->mKey.mUnkC[2] = 0;
}

/**
 * @brief Calculates the layout when the flag is set
 */
extern "C" void fn_80206B54(Unk80206B6C* pObj) {
    if (pObj->mUnk08) {
        pObj->mpLayout->calc();
    }
}

// Extern Data
extern "C" f32 lbl_804C21F8;

// Extern Functions

/**
 * @brief Tests whether a value is 6
 */
extern "C" bool fn_80205E84(Unk803C34B8* pObj) {
    return pObj->mUnk04 == 6;
}

/**
 * @brief Creates this object's resource accessor
 */
extern "C" void fn_80206318(Unk803C34B8* pObj) {
    pObj->mpAccessor = RPSysLytResAccessor::create(NULL);
}

/**
 * @brief Scales a value for the NTSC-U region
 */
extern "C" f32 fn_8020634C(f32 value) {
    RPSysProjectLocal* pLocal = RPSysProjectLocal::instance();
    if (pLocal == NULL) {
        return value;
    }
    if (pLocal->getRegion() != RPSysProjectLocal::ERegion_NTSC_U) {
        return value;
    }
    return 3.28084f * value;
}

/**
 * @brief Frees an object when the flag is set
 */
extern "C" void* fn_80206A30(void* pBlock, int freeFlag)
    DECOMP_DONT_INLINE {
    if (pBlock != NULL && freeFlag > 0) {
        ::operator delete(pBlock);
    }
    return pBlock;
}

// Extern Data
extern "C" const char* lbl_803C34A8[];
extern "C" u32 lbl_8038A2F0[];
extern "C" u8 lbl_8038A308[];
extern "C" const char* lbl_803C3490[];
extern "C" char* lbl_804BDD58;
extern "C" char* lbl_804BDD5C;

// Extern Functions
extern "C" void fn_801CB574(void* pObj, u32 value);
extern "C" void fn_801CB57C(void* pObj, s32 index, u32 value);
extern "C" void fn_801CBA0C(void* pObj, RPSysLayout* pLayout);
extern "C" void fn_801CE404(void* pObj, u32 key, void* pValue);
extern "C" void* fn_801CBB00(void* pObj);
extern "C" void* fn_801CE528(void* pObj);

// Extern Functions
extern "C" nw4r::lyt::Pane* fn_801CB564(void* pObj);
extern "C" nw4r::math::VEC2 fn_801D01F0(void* pButton);
extern "C" s32 fn_801D0120(s32 index);
extern "C" void fn_801CE31C(void* pObj, s32 key, s32 arg1,
                           RPSysLayout* pLayout);
extern "C" s32 fn_801CE040(void* pObj, s32 key);

// Extern Data
extern "C" u32 lbl_8038A200[];
extern "C" u32 lbl_8038A278[];
extern "C" const u32 lbl_804C21D8[2];

// TODO(fork): 65.59% registers: prologue keeps one fewer callee-saved register and the sound-call stack slots are ordered differently
/**
 * @brief Runs this object's replay state machine
 *
 * @param pObj Object
 */
extern "C" void fn_80205D10(Unk803C34B8* pObj) {
    if (pObj->mUnk04 != 5) {
        return;
    }

    if (pObj->mUnk28 == 4) {
        if (--pObj->mUnk38 < 0) {
            pObj->mUnk04 = 6;
        }
    } else if (pObj->mUnk28 == 3) {
        if (pObj->mUnk38 < 0) {
            pObj->mUnk28 = 1;
        } else {
            pObj->mUnk38--;
        }
    } else if ((RPSysCoreController::getActiveController()
                    ->getCoreStatus()
                    ->trig &
                EGG::cCORE_BUTTON_A) != 0) {
        nw4r::math::VEC2 pos = fn_801D01F0(fn_801CB564(pObj->mpUnk34));
        RPSndAudioMgr::instance()->startPointCursorSe(
            (const char*)(lbl_8038A308 + 0xA2), pos, 0.5f,
            fn_801D0120(
                RPSysCoreController::getActiveController()->getPlayerNo()));

        nw4r::math::VEC2 pos2 = fn_801D01F0(fn_801CB564(pObj->mpUnk34));
        RPSndAudioMgr::instance()->startPointCursorSe(
            (const char*)(lbl_8038A308 + 0xBD), pos2, 0.5f,
            fn_801D0120(
                RPSysCoreController::getActiveController()->getPlayerNo()));

        pObj->mUnk28 = 4;
        fn_801CE31C(pObj->mpUnk30, 0, 3, pObj->mpLayout);
        pObj->mUnk38 = fn_801CE040(pObj->mpUnk30, 0);
    }
}

// TODO(fork): 76.13% registers: the first text box load is scheduled late and the start-frame store is dropped
/**
 * @brief Sets up this object's replay text boxes and binds its animation
 *
 * @param pObj Object
 * @param index Player index
 */
extern "C" void fn_80205E98(Unk803C34B8* pObj, s32 index) {
    pObj->mpUnk54->SetVisible(true);

    RPSysLytTextBox* pTextBox =
        pObj->mpLayout->findTextBox(lbl_803C34A8[0]);
    pObj->mpUnk14 = pTextBox;
    pTextBox->setMessage(pObj->mpMessage74, lbl_8038A200[index * 2],
                         lbl_8038A200[index * 2 + 1], 0);

    pTextBox = pObj->mpLayout->findTextBox(lbl_803C34A8[1]);
    pObj->mpUnk18 = pTextBox;
    pTextBox->setMessage(pObj->mpMessage74, lbl_8038A278[index * 2],
                         lbl_8038A278[index * 2 + 1], 0);

    pTextBox = pObj->mpLayout->findTextBox(lbl_803C34A8[2]);
    pObj->mpUnk1C = pTextBox;
    pTextBox->setMessage(pObj->mpMessage74, lbl_804C21D8[0],
                         lbl_804C21D8[1], 0);

    RPSysLytAnmObj* pAnm = pObj->mpUnk10;
    pObj->mUnk28 = 3;
    pObj->mUnk04 = 5;
    pObj->mUnk5C = -5000.0f;
    pObj->mUnk4C = 0;
    pObj->mUnk4D = 1;
    pObj->mUnk24 = -1;
    pObj->mUnk08 = 2;

    pObj->mpLayout->unbindAnmObj(pAnm);

    pAnm->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pAnm->resetFrame();
    pAnm->setFrame((f32)index);
    pAnm->stop();

    RPSysLayout::bindAnmObjToPane(pAnm, pObj->mpUnk0C, true);
}

/**
 * @brief Sets up a message on this object's text box
 */
// TODO(fork): 77.24% scheduling: retail computes the entry offset before storing the text box and delays the message load
extern "C" void fn_80206030(Unk803C34B8* pObj, u32 index) {
    RPSysLytTextBox* pTextBox = pObj->mpLayout->findTextBox(lbl_803C34A8[3]);
    pObj->mpUnk20 = pTextBox;
    pTextBox->setMessage(pObj->mpMessage74, lbl_8038A2F0[index * 2],
                         lbl_8038A2F0[index * 2 + 1], 0);
}

/**
 * @brief Scene object referenced by this unit's object
 */
// Unk801CBB00 is declared in <Pack/RPSports/RPSportsCommon/Unk801CBB00.h>

/**
 * @brief Object operated on by this unit
 */
// Unk803C34B8 is declared in <Pack/RPSports/RPSportsCommon/Unk803C34B8.h>

/**
 * @brief Binds this object's animation to its layout panes
 */
extern "C" void fn_802060A4(Unk803C34B8* pObj) {
    RPSysLayout* pLayout = pObj->mpLayout;
    nw4r::lyt::Pane* pPane =
        pLayout->findPane((const char*)(lbl_8038A308 + 0x97));
    fn_801CB574(pObj->mpUnk34, (u32)pPane);
    pObj->mpUnk34->mUnk30 = 0;
    pObj->mpUnk34->mUnkB4 = 0;
    pObj->mpUnk34->mUnkB5 = 0;
    fn_801CE404(pObj->mpUnk30, 0, pObj->mpUnk34);
    nw4r::lyt::Pane* pPane2 = pLayout->findPane(lbl_803C3490[4]);
    pObj->mpUnk0C = pPane2;
    RPSysLayout::bindAnmObjToPane(pObj->mpUnk10, pPane2, true);
    pObj->mUnk28 = 0;
    pObj->mUnk4C = 1;
    pObj->mUnk4D = 0;
    pObj->mpUnk54 =
        pObj->mpLayout->findPane((const char*)(lbl_8038A308 + 0xD8));
    pObj->mUnk04 = 3;
    fn_801CBA0C(pObj->mpUnk34, pObj->mpLayout);
}

/**
 * @brief Creates this object's layout, table and scene
 */
extern "C" void fn_80206190(Unk803C34B8* pObj, EGG::Archive* pArchive) {
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, (const char*)(lbl_8038A308 + 0xE1), 0);
    pObj->mpAccessor->mountArchive(pFile, NULL);
    RPSysLayout* pLayout = RPSysLayout::create(
        NULL, pObj->mpAccessor, (const char*)(lbl_8038A308 + 0xEE));
    pObj->mpLayout = pLayout;
    void* pTable = ::operator new(0x324);
    if (pTable != NULL) {
        pTable = fn_801CE528(pTable);
    }
    pObj->mpUnk30 = pTable;
    void* pScene = ::operator new(0xBC);
    if (pScene != NULL) {
        pScene = fn_801CBB00(pScene);
    }
    pObj->mpUnk34 = (Unk801CBB00*)pScene;
    RPSysLytAnmObj* pAnmObj =
        pLayout->createAnmObj(NULL, pObj->mpAccessor, lbl_804BDD58);
    fn_801CB57C(pObj->mpUnk34, 3, (u32)pAnmObj);
    pAnmObj = pLayout->createAnmObj(NULL, pObj->mpAccessor, lbl_804BDD58);
    fn_801CB57C(pObj->mpUnk34, 0, (u32)pAnmObj);
    pObj->mpUnk10 =
        pLayout->createAnmObj(NULL, pObj->mpAccessor, lbl_804BDD5C);
    void* pRes = RPSysResourceManager::GetMessageResource(
        (const char*)(lbl_8038A308 + 0x100));
    pObj->mpMessage74 = new RPSysMessage(pRes, NULL);
    pRes = RPSysResourceManager::GetMessageResource(
        (const char*)(lbl_8038A308 + 0x113));
    pObj->mpMessage70 = new RPSysMessage(pRes, NULL);
    pObj->mpAnmObj = pObj->mpLayout->createAnmObj(
        NULL, pObj->mpAccessor, (const char*)(lbl_8038A308 + 0x126));
}

// TODO(fork): 89.54% registers: frame is 0x30 instead of 0x40; retail keeps the redundant pB key copy
/**
 * @brief Compares an entry against another and writes the chosen one out
 */
extern "C" s32 fn_80206670(Unk80206A70* pA, Unk80206A70* pB,
                           Unk80206A70* pOut) {
    Unk80206A70::Key tmp = pB->mKey;
    tmp.mUnk0 = pA->mKey.mUnk0;
    tmp.mUnk4 = pA->mKey.mUnk4;
    tmp.mUnk8 = pA->mKey.mUnk8;
    s32 result = 0;
    switch ((s32)pA->mKey.mUnk0) {
    case 1:
    case 3:
    case 4:
        if ((s32)pA->mKey.mUnkC[0] < (s32)tmp.mUnkC[0]) {
            result = 1;
        }
        break;
    case 0:
        if ((s32)pA->mKey.mUnk4 == 0 && (s32)pA->mKey.mUnk8 == 0) {
            if ((s32)pA->mKey.mUnkC[0] < (s32)tmp.mUnkC[0]) {
                result = 1;
            } else if ((s32)pA->mKey.mUnkC[0] == (s32)tmp.mUnkC[0] &&
                       (s32)pA->mKey.mUnkC[1] < (s32)tmp.mUnkC[1]) {
                result = 1;
            }
        } else if ((s32)pA->mKey.mUnkC[0] < (s32)tmp.mUnkC[0]) {
            result = 1;
        }
        break;
    case 2:
        if ((s32)pA->mKey.mUnk4 == 2 ||
            ((s32)pA->mKey.mUnk4 == 0 && (s32)pA->mKey.mUnk8 == 1)) {
            if ((s32)pA->mKey.mUnkC[0] > (s32)tmp.mUnkC[0]) {
                result = 1;
            }
        } else if ((s32)pA->mKey.mUnk4 == 0 && (s32)pA->mKey.mUnk8 == 0) {
            if ((s32)pA->mKey.mUnkC[0] < (s32)tmp.mUnkC[0]) {
                result = 1;
            } else if ((s32)pA->mKey.mUnkC[0] == (s32)tmp.mUnkC[0] &&
                       (s32)pA->mKey.mUnkC[1] < (s32)tmp.mUnkC[1]) {
                result = 1;
            }
        } else if ((s32)pA->mKey.mUnkC[0] < (s32)tmp.mUnkC[0]) {
            result = 1;
        }
        break;
    default:
        if ((s32)pA->mKey.mUnkC[0] < (s32)tmp.mUnkC[0]) {
            result = 1;
        }
        break;
    }
    if (result != 0) {
        pOut->mKey = tmp;
    } else {
        pOut->mKey = pA->mKey;
    }
    return result;
}

// TODO(fork): 81.96% registers: copy loop schedule and callee-saved allocation differ; frame and loops match
/**
 * @brief Copies an entry array sorted by the comparison above
 */
extern "C" void fn_80206370(Unk80206A70* pSrc, Unk80206A70* pDst, s32 count) {
    Unk80206A70* pSrcEnt = pSrc;
    Unk80206A70* pDstEnt = pDst;
    s32 i = 0;
    do {
        pDstEnt->mKey.mUnk0 = pSrcEnt->mKey.mUnk0;
        pDstEnt->mKey.mUnk4 = pSrcEnt->mKey.mUnk4;
        pDstEnt->mKey.mUnk8 = pSrcEnt->mKey.mUnk8;
        pDstEnt->mKey.mUnkC[0] = pSrcEnt->mKey.mUnkC[0];
        pDstEnt->mKey.mUnkC[1] = pSrcEnt->mKey.mUnkC[1];
        pDstEnt->mKey.mUnkC[2] = pSrcEnt->mKey.mUnkC[2];
        pDstEnt->mKey.mUnk18 = pSrcEnt->mKey.mUnk18;
        pDstEnt->mKey.mUnk1C = pSrcEnt->mKey.mUnk1C;
        pSrcEnt++;
        pDstEnt++;
        i++;
    } while (i < count);
    if (count == 1) {
        return;
    }
    Unk80206A70 tmp;
    fn_80206AE8(&tmp);
    Unk80206A70* pCur = pDst;
    for (s32 j = 0; j < count - 1; j++) {
        Unk80206A70* pEntry = pCur + 1;
        u32* pF4 = &pEntry->mKey.mUnk0;
        u32* pF8 = &pEntry->mKey.mUnk4;
        u32* pFC = &pEntry->mKey.mUnk8;
        u32* pF10 = &pEntry->mKey.mUnkC[0];
        s32* pF1C = &pEntry->mKey.mUnk18;
        u32* pF20 = &pEntry->mKey.mUnk1C;
        for (s32 k = j + 1; k < count; k++) {
            if (fn_80206670(pCur, pEntry, &tmp) != 0) {
                for (s32 m = k; m > j + 1; m--) {
                    pDst[m].mKey.mUnk0 = pDst[m - 1].mKey.mUnk0;
                    pDst[m].mKey.mUnk4 = pDst[m - 1].mKey.mUnk4;
                    pDst[m].mKey.mUnk8 = pDst[m - 1].mKey.mUnk8;
                    pDst[m].mKey.mUnkC[0] = pDst[m - 1].mKey.mUnkC[0];
                    pDst[m].mKey.mUnkC[1] = pDst[m - 1].mKey.mUnkC[1];
                    pDst[m].mKey.mUnkC[2] = pDst[m - 1].mKey.mUnkC[2];
                    pDst[m].mKey.mUnk18 = pDst[m - 1].mKey.mUnk18;
                    pDst[m].mKey.mUnk1C = pDst[m - 1].mKey.mUnk1C;
                }
                *pF4 = pCur->mKey.mUnk0;
                *pF8 = pCur->mKey.mUnk4;
                *pFC = pCur->mKey.mUnk8;
                pF10[0] = pCur->mKey.mUnkC[0];
                pF10[1] = pCur->mKey.mUnkC[1];
                pF10[2] = pCur->mKey.mUnkC[2];
                *pF1C = pCur->mKey.mUnk18;
                *pF20 = pCur->mKey.mUnk1C;
                pCur->mKey.mUnk0 = tmp.mKey.mUnk0;
                pCur->mKey.mUnk4 = tmp.mKey.mUnk4;
                pCur->mKey.mUnk8 = tmp.mKey.mUnk8;
                pCur->mKey.mUnkC[0] = tmp.mKey.mUnkC[0];
                pCur->mKey.mUnkC[1] = tmp.mKey.mUnkC[1];
                pCur->mKey.mUnkC[2] = tmp.mKey.mUnkC[2];
                pCur->mKey.mUnk18 = tmp.mKey.mUnk18;
                pCur->mKey.mUnk1C = tmp.mKey.mUnk1C;
            }
            pEntry++;
        }
        pCur++;
    }
    pDst[0].mKey.mUnk18 = 0;
    for (s32 n = 1; n < count; n++) {
        if (fn_80206670(&pDst[n], &pDst[n - 1], &tmp) != 0) {
            pDst[n].mKey.mUnk18 = n;
        } else {
            pDst[n].mKey.mUnk18 = pDst[n - 1].mKey.mUnk18;
        }
    }
}

/**
 * @brief Binds this object's animation to the layout
 */
extern "C" void fn_80206B6C(Unk80206B6C* pObj) {
    pObj->mpLayout->reset();
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mpLayout->bindAnmObj(pObj->mpAnmObj);
    RPSysLytAnmObj* pAnmObj = pObj->mpAnmObj;
    pAnmObj->restart();
    pObj->mUnk08 = 0;
}

// Extern Data
extern "C" u8 lbl_8038A450[];

/**
 * @brief Creates this object's layout and text box
 */
extern "C" void fn_80206BEC(Unk80206B6C* pObj, EGG::Archive* pArchive,
                           RPSysMessage* pMessage) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, (const char*)lbl_8038A450, NULL);
    pAccessor->mountArchive(pFile, NULL);
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor,
                                        (const char*)(lbl_8038A450 + 0xB));
    pObj->mpAnmObj = pObj->mpLayout->createAnmObj(
        NULL, pAccessor, (const char*)(lbl_8038A450 + 0x1B));
    RPSysLytTextBox* pTextBox =
        pObj->mpLayout->findTextBox((const char*)(lbl_8038A450 + 0x34));
    pTextBox->setMessage(pMessage, 0x65CC, 0, 0);
}

/**
 * @brief Owner of the key-frame table read by fn_80206CA8
 */
struct Unk80206CA8Src {
    s32 field_0x0;        // offset 0x0
    s32 field_0x4;        // offset 0x4
    Unk80206A70 entries[1]; // offset 0x8
};

/**
 * @brief Builds one key-frame entry, with a special case for the final entry
 *
 * @param[out] pOut Entry to write
 * @param pSrc Owner of the entry table
 * @param index Entry index
 */
extern "C" void fn_80206CA8(Unk80206A70* pOut, Unk80206CA8Src* pSrc,
                           s32 index) {
    RPSysProjectLocal* pLocal;

    if (pSrc->field_0x0 == 0 && pSrc->field_0x4 == 0 && index == 4 &&
        (pLocal = RPSysProjectLocal::instance()) != NULL &&
        pLocal->getRegion() == RPSysProjectLocal::ERegion_NTSC_U) {
        Unk80206A70 key;
        key.mpVtbl = lbl_803C34D8;
        key.mKey = pSrc->entries[index].mKey;
        fn_80206A10(&key, 1, 0x1612);
        pOut->mpVtbl = lbl_803C34D8;
        pOut->mKey = key.mKey;
        fn_80206A30(&key, -1);
    } else {
        pOut->mpVtbl = lbl_803C34D8;
        pOut->mKey = pSrc->entries[index].mKey;
    }
}
