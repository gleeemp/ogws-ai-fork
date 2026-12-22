#include <Pack/RPSports/RPTnsScene.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8021A5E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024B734.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/RPKernel/RPSysKokeshiOverloadInfo.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80225530.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <egg/core.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <nw4r/lyt/lyt_pane.h>

// Extern Functions
extern "C" void fn_802400A4(void* pObj);
extern "C" void fn_80228540(void* pObj);
extern "C" void fn_8024C804(Unk803C4F48* pObj);
extern "C" void fn_80249068(void* pObj, u32 index, void* pArg);
extern "C" void fn_8024CF30(Unk803C4F48* pObj);
extern "C" void fn_8024D358(Unk803C4F48* pObj);
extern "C" void fn_8024B8DC(void* pObj);
extern "C" void fn_8021A110(void* pObj, s32 index);
extern "C" s32 fn_801F8E04(void* pMgr);
extern "C" void fn_8024BD18(Unk8024C010* pObj);
extern "C" void fn_80219F5C(void* pObj);
extern "C" void fn_8021A3A4(Unk803C3CA8* pObj);
extern "C" void fn_801BD924(void* pA, void* pB);
extern u32 lbl_804BF678;
extern u32 lbl_804BF67C;
extern "C" void fn_8024C914(Unk803C4F48* pObj);
extern "C" void fn_8022750C(Unk803C4230* pObj,
                            const RPSysKokeshiOverloadInfo* pOverloadInfo);

// Extern Data
extern void* lbl_803C4F20[];
extern void* lbl_803C4F58[];
extern Unk802356E4At770* lbl_804BF770;
extern const f32 lbl_804C3210;
extern const f32 lbl_804C31DC;
extern const f32 lbl_804C31E0;
extern const f32 lbl_804C31C8;
extern const f32 lbl_804C31D0;
extern "C" f32 lbl_804A4770[];
extern const f32 lbl_804C31CC;
extern const f32 lbl_804C31F8;
extern const f32 lbl_804C31F4;
extern u8 lbl_8038C820[];
extern const char* lbl_804C3200;
extern const char* lbl_804C3208;
extern const char* lbl_804C320C;

/**
 * @brief Object with a virtual release function
 */
class UnkVirtObject {
public:
    virtual void v0();
    virtual void v1(); // at 0x8
    virtual void v2();
    virtual void v3(); // at 0xC
};

/**
 * @brief Alternates the object between its two states on the timers of each phase
 *
 * @param pObj Object to update
 */
extern "C" void fn_8024B734(Unk8024C010* pObj, nw4r::math::_VEC3* pAccel) {
    (void)pAccel; // unused

    fn_8024B8DC(pObj);

    f32 phaseA = lbl_804C31DC;
    f32 phaseB = phaseA;

    if (pObj->mUnk446C == 0) {
        phaseB = phaseA * lbl_804C31E0;
    } else if (pObj->mUnk446C == 1) {
        phaseA = phaseA * lbl_804C31E0;
    }

    switch (pObj->mUnk443C) {
    case 2:
        if (pObj->mUnk4458 >= phaseA) {
            pObj->mUnk443C = 0;

            if (pObj->mUnk4470 == 0) {
                fn_8021A110(pObj->mpUnk4, 0);
            }

            pObj->mUnk445C = 0.0f;
        }

        if (pObj->mUnk445C >= phaseB) {
            pObj->mUnk443C = 1;

            if (pObj->mUnk4470 == 0) {
                fn_8021A110(pObj->mpUnk4, 1);
            }

            pObj->mUnk4458 = 0.0f;
        }
        break;

    case 0:
        if (pObj->mUnk445C >= phaseB && pObj->mUnk445C >= 0.5f * pObj->mUnk4458) {
            pObj->mUnk443C = 1;

            if (pObj->mUnk4470 == 0) {
                fn_8021A110(pObj->mpUnk4, 1);
            }

            pObj->mUnk4458 = 0.0f;
        }
        break;

    case 1:
        if (pObj->mUnk4458 >= phaseA && pObj->mUnk4458 >= 0.5f * pObj->mUnk445C) {
            pObj->mUnk443C = 0;

            if (pObj->mUnk4470 == 0) {
                fn_8021A110(pObj->mpUnk4, 0);
            }

            pObj->mUnk445C = 0.0f;
        }
        break;
    }
}

/**
 * @brief Destructor
 */
Unk8024C010::~Unk8024C010() {}

/**
 * @brief Builds the field object of an actor and returns it
 *
 * @param pObj Memory for the object
 * @param pOwner The actor the object belongs to
 */
// TODO(fork): 77.49% registers: placement new emits a null check retail lacks (0x134 against 0x12C);
// the ring clears compile to counter loops where retail compares pointers.
extern "C" Unk8024C010* fn_8024C010(Unk8024C010* pObj, void* pOwner) {
    new (pObj) Unk8024C010();

    f32 zero = 0.0f;

    pObj->mpUnk4 = (Unk803C3CA8*)pOwner;
    pObj->mUnk4428 = zero;
    pObj->mUnk442C = zero;

    s32 i = 0xFF;
    do {
        pObj->mValues[i] = zero;
    } while (--i >= 0);

    pObj->mpCursor = pObj->mValues;

    i = 0x3FF;
    do {
        f32* pGroup = &pObj->mUnk40C[i * 4];
        pGroup[0] = lbl_804A4770[0];
        pGroup[1] = lbl_804A4770[1];
        pGroup[2] = lbl_804A4770[2];
        pGroup[3] = zero;
    } while (--i >= 0);

    pObj->mpUnk440C = pObj->mUnk40C;
    pObj->mUnk4410 = 0;
    pObj->mUnk4414 = 0;
    pObj->mUnk4418 = zero;
    pObj->mUnk441C = zero;
    pObj->mUnk4420 = zero;
    pObj->mUnk4424 = zero;
    pObj->mUnk4428 = zero;
    pObj->mUnk442C = zero;
    pObj->mUnk4430 = zero;
    pObj->mUnk4434 = zero;
    pObj->mUnk4438 = zero;
    pObj->mUnk443C = 2;

    i = 5;
    do {
        pObj->mUnk4440[i] = zero;
    } while (--i >= 0);

    pObj->mUnk4458 = zero;
    pObj->mUnk445C = zero;
    pObj->mUnk4460 = 1;
    pObj->mUnk4464 = 1;
    pObj->mUnk446C = 0;
    pObj->mUnk4468 = 0;
    pObj->mUnk4470 = 0;

    return pObj;
}

/**
 * @brief Clears the first flag bit of the object
 *
 * @param pObj Object to update
 */
extern "C" void fn_8024C194(Unk803C4F20* pObj) {
    pObj->mFlags &= ~1;
}

/**
 * @brief Sets the first flag bit of the object
 *
 * @param pObj Object to update
 */
extern "C" void fn_8024C1A4(Unk803C4F20* pObj) {
    pObj->mFlags |= 1;
}

/**
 * @brief Draws the layout of the object when the second flag is set
 *
 * @param pObj Object to draw
 */
extern "C" void fn_8024C1B4(Unk803C4F20* pObj) {
    if ((pObj->mFlags & 2) != 0) {
        pObj->mpLayout->draw();
    }
}



/**
 * @brief Builds the layout and the panes of the object from the game archive
 *
 * @param pObj Object to build
 */
extern "C" void fn_8024C2D0(Unk803C4F20* pObj) {
    s32 j;
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create();
    const char* pAnmName;
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        RPUtlGameResourceMgr::instance()->getArchive(1), (const char*)lbl_8038C820 + 0x39);

    pAccessor->mountArchive(pFile);

    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, (const char*)lbl_8038C820 + 0x44);

    s32 i = 0;
    pAnmName = lbl_804C3200;
    do {
        pObj->mpAnmObj[i] = pObj->mpLayout->createAnmObj(NULL, pAccessor, pAnmName);
    } while (--i >= 0);

    const char* paneNames[2] = {lbl_804C3208, lbl_804C320C};

    for (j = 1; j >= 0; j--) {
        pObj->mpPanes[j] = pObj->mpLayout->findPane(paneNames[j]);
    }
}

/**
 * @brief Constructs the object of this unit
 *
 * @param pObj Object to construct
 * @return Constructed object
 */
extern "C" void* fn_8024C3B0(Unk803C4F20* pObj) {
    fn_802400A4(pObj);

    pObj->mFlags = 0;
    *(void**)pObj = lbl_803C4F20;

    return pObj;
}

/**
 * @brief Destructor
 */
Unk803C4F20::~Unk803C4F20() {}

/**
 * @brief Gets an element of a pointer array
 *
 * @param pObj Object to read
 * @param index Element index
 * @return Element, or the fallback pointer
 */
extern "C" void* fn_8024C450(Unk803C4F48* pObj, int index) {
    void* p = pObj->mpUnkC4[index];

    if (p != NULL) {
        return p;
    }

    return pObj->mpUnkC4[8];
}

/**
 * @brief Gets an element of a pointer array
 */
extern "C" void* fn_8024C474(Unk803C4F48* pObj, int index) {
    return pObj->mpUnkB0[index];
}

/**
 * @brief Gets an element of a pointer array
 */
extern "C" void* fn_8024C484(Unk803C4F48* pObj, int index) {
    void* p = pObj->mpUnk8C[index];

    if (p != NULL) {
        return p;
    }

    return pObj->mpUnk8C[8];
}

/**
 * @brief Gets an element of a pointer array
 */
extern "C" void* fn_8024C4A8(Unk803C4F48* pObj, int index) {
    return pObj->mpUnk78[index];
}

/**
 * @brief Gets an element of a pointer array
 */
extern "C" void* fn_8024C4B8(Unk803C4F48* pObj, int index) {
    void* p = pObj->mpUnkFC[index];

    if (p != NULL) {
        return p;
    }

    return pObj->mpUnkFC[8];
}

/**
 * @brief Gets an element of a pointer array
 */
extern "C" void* fn_8024C4DC(Unk803C4F48* pObj, int index) {
    return pObj->mpUnkE8[index];
}

/**
 * @brief Gets an element of a pointer array
 */
extern "C" void* fn_8024C4EC(Unk803C4F48* pObj, int index) {
    void* p = pObj->mpUnk54[index];

    if (p != NULL) {
        return p;
    }

    return pObj->mpUnk54[8];
}

/**
 * @brief Gets an element of a two-dimensional pointer array
 */
struct Unk8024C510 {
    void* mUnk0;        // at 0x0
    void* mArray[4][4]; // at 0x4
};

extern "C" void* fn_8024C510(Unk8024C510* pObj, int row, int column) {
    void* p = pObj->mArray[row][column];

    if (p != NULL) {
        return p;
    }

    return pObj->mArray[0][0];
}
/**
 * @brief One entry group of the object: eight pointers and the fallback an empty slot uses
 */
struct Unk8024C53CGroup {
    void* mpEntries[8]; // at 0x0
    void* mpFallback;   // at 0x20
};

/**
 * @brief Entry reachable from one of the object's groups
 */
struct Unk8024C53CEntry {
    char unk00[0x28]; // at 0x0
    s32 mIndex;       // at 0x28
};

/**
 * @brief Record the object builds for one entry
 */
struct Unk8024C53COut {
    void* mpA; // at 0x0
    void* mpB; // at 0x4
    void* mpC; // at 0x8
    void* mpD; // at 0xC
};

/**
 * @brief Object whose four entry groups fn_8024C53C reads
 */
struct Unk8024C53CObject {
    char unk00[0x54];         // at 0x0
    Unk8024C53CGroup mGroupA; // at 0x54
    char unk78[0x8C - 0x78];  // at 0x78
    Unk8024C53CGroup mGroupB; // at 0x8C
    char unkB0[0xC4 - 0xB0];  // at 0xB0
    Unk8024C53CGroup mGroupC; // at 0xC4
    char unkE8[0xFC - 0xE8];  // at 0xE8
    Unk8024C53CGroup mGroupD; // at 0xFC
};

/**
 * @brief Builds the record of the entry that follows the one at an index
 *
 * @param pObj Object to read
 * @param pOut Record the four groups fill
 * @param index Index of the entry the search starts from
 */
extern "C" void fn_8024C53C(Unk8024C53CObject* pObj, Unk8024C53COut* pOut, s32 index) {
    s32 count = fn_801F8E04(lbl_804BF730->mpUnk90);

    void* pSlot = pObj->mGroupD.mpEntries[index];
    Unk8024C53CEntry* pEntry = (Unk8024C53CEntry*)(pSlot != NULL ? pSlot : pObj->mGroupD.mpFallback);

    if (pEntry == NULL) {
        pOut->mpA = pObj->mGroupA.mpFallback;
        pOut->mpB = pObj->mGroupD.mpFallback;
        pOut->mpC = pObj->mGroupB.mpFallback;
        pOut->mpD = pObj->mGroupC.mpFallback;
        return;
    }

    s32 target = pEntry->mIndex + 1;
    if (target >= count) {
        target = count - 2;
    }

    s32 i = 7;
    do {
        pSlot = pObj->mGroupD.mpEntries[i];
        pEntry = (Unk8024C53CEntry*)(pSlot != NULL ? pSlot : pObj->mGroupD.mpFallback);

        if (pEntry == NULL) {
            pOut->mpA = pObj->mGroupA.mpFallback;
            pOut->mpB = pObj->mGroupD.mpFallback;
            pOut->mpC = pObj->mGroupB.mpFallback;
            pOut->mpD = pObj->mGroupC.mpFallback;
            return;
        }

        if (target == pEntry->mIndex) {
            pSlot = pObj->mGroupA.mpEntries[i];
            pOut->mpA = pSlot != NULL ? pSlot : pObj->mGroupA.mpFallback;
            pSlot = pObj->mGroupD.mpEntries[i];
            pOut->mpB = pSlot != NULL ? pSlot : pObj->mGroupD.mpFallback;
            pSlot = pObj->mGroupB.mpEntries[i];
            pOut->mpC = pSlot != NULL ? pSlot : pObj->mGroupB.mpFallback;
            pSlot = pObj->mGroupC.mpEntries[i];
            pOut->mpD = pSlot != NULL ? pSlot : pObj->mGroupC.mpFallback;
            return;
        }
    } while (--i >= 0);

    pSlot = pObj->mGroupA.mpEntries[index];
    pOut->mpA = pSlot != NULL ? pSlot : pObj->mGroupA.mpFallback;
    pSlot = pObj->mGroupD.mpEntries[index];
    pOut->mpB = pSlot != NULL ? pSlot : pObj->mGroupD.mpFallback;
    pSlot = pObj->mGroupB.mpEntries[index];
    pOut->mpC = pSlot != NULL ? pSlot : pObj->mGroupB.mpFallback;
    pSlot = pObj->mGroupC.mpEntries[index];
    pOut->mpD = pSlot != NULL ? pSlot : pObj->mGroupC.mpFallback;
}

/**
 * @brief Loads the models and icons of the four player slots
 *
 * @param pObj Object to update
 */
// TODO(fork): 78.99% inlining: the local overload-info objects call their out-of-line
// constructor and add a null check; retail inlines the constructor and stores the vtable directly.
extern "C" void fn_8024C804(Unk803C4F48* pObj) {
    for (s32 i = 3; i >= 0; i--) {
        RPSysKokeshiOverloadInfo info;
        info.SetClothesType(RPSysKokeshiManager::ClothesType_P4);

        Unk803C4230* pGrid = pObj->mpGrid[i][0];
        pGrid->mpUnk04 = lbl_804BF768->mppSndObject[i + 1];
        fn_8022750C(pGrid, &info);

        if (pObj->mpUnk78[i] != NULL) {
            pObj->mpUnk78[i]->LoadResource();
        }
    }

    RPSysKokeshiOverloadInfo info;
    info.SetClothesType(RPSysKokeshiManager::ClothesType_P4);

    Unk803C4230* pFallback = pObj->mpUnk54[8];
    pFallback->mpUnk04 = lbl_804BF768->mppSndObject[1];
    fn_8022750C(pFallback, &info);

    if (pObj->mpUnk8C[8] != NULL) {
        pObj->mpUnk8C[8]->LoadResource();
    }
}

/**
 * @brief Selects and runs one of the update functions
 *
 * @param pObj Object to update
 */
extern "C" void fn_8024CCA4(Unk803C4F48* pObj) {
    if (lbl_804BF770->mUnk8 == 0) {
        fn_8024C914(pObj);
    } else {
        fn_8024C804(pObj);
    }
}

/**
 * @brief Destructor
 */
Unk803C4F48::~Unk803C4F48() {}

/**
 * @brief Empty stub
 */
extern "C" void fn_8024DD74(void) {}

/**
 * @brief Stores a value in the object
 */
extern "C" void fn_8024DD78(Unk803C4F58* pObj, u32 value) {
    pObj->mUnk60 = value;
}

/**
 * @brief Constructs the object of this unit
 */
extern "C" void* fn_8024DF34(Unk803C4F58* pObj) {
    fn_80228540(pObj);

    *(void**)pObj = lbl_803C4F58;

    return pObj;
}

/**
 * @brief Destructor
 */
Unk803C4F58::~Unk803C4F58() {}

/**
 * @brief Updates the flags of the object and recalculates its layout
 *
 * @param pObj Object to update
 */
extern "C" void fn_8024C1CC(Unk803C4F20* pObj) {
    if ((pObj->mFlags & 1) != 0) {
        if ((pObj->mFlags & 2) == 0) {
            pObj->mFlags |= 2;
            pObj->mpPanes[0]->SetVisible(true);
        }
    } else {
        if ((pObj->mFlags & 2) == 0) {
            return;
        }

        if ((pObj->mFlags & 2) != 0) {
            pObj->mFlags &= ~2;
            pObj->mpPanes[0]->SetVisible(false);
        }
    }

    pObj->mpLayout->calc();
}

/**
 * @brief Resets the layout animation of the object
 *
 * @param pObj Object to reset
 */
extern "C" void fn_8024C230(Unk803C4F20* pObj) {
    RPSysLytAnmObj* pAnmObj;

    pObj->mFlags = 0;
    pObj->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[0], pObj->mpPanes[1], true);

    pAnmObj = pObj->mpAnmObj[0];

    pAnmObj->mFrameCtrl.mFrame = (f32)pAnmObj->mFrameCtrl.mStartFrame;
    pAnmObj->mFrameCtrl.mFlags = 0;
    pAnmObj->mFrameCtrl.mIsEnabled = 1;
    pObj->mpAnmObj[0]->mFrameCtrl.mUpdateRate = lbl_804C3210;
    pObj->mpPanes[0]->SetVisible(false);
}

// Extern Data
struct Vec3 {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

/**
 * @brief Second table entry of fn_8024DEA0
 */
union TblBEntry {
    u32 mWords[9];   // at 0x0
    f32 mFloats[9];  // at 0x0
};

/**
 * @brief Object initialized by fn_8024DEA0
 */
struct Unk8024DEA0 {
    u8 pad_00[0x8]; // at 0x0
    Vec3 mVec;      // at 0x8
    TblBEntry mEntry; // at 0x14
    f32 field_0x38; // at 0x38
    u8 pad_3C[0x24]; // at 0x3C
    s32 field_0x60; // at 0x60
    s32 field_0x64; // at 0x64
};

extern Vec3 lbl_804A6400[];
extern TblBEntry lbl_804A63B8[];
extern const f32 lbl_804C322C;
extern const f32 lbl_804C3228;

/**
 * @brief Initializes the object from the shared tables
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_8024DEA0(Unk8024DEA0* pObj) {
    s32 index;
    Vec3* pVec;

    pObj->field_0x60 = 0;
    index = pObj->field_0x60;
    pVec = &lbl_804A6400[index];

    pObj->mVec = *pVec;
    pObj->mEntry = lbl_804A63B8[index];
    pObj->field_0x64 = index;
    pObj->field_0x38 = 30.0f;
}


/**
 * @brief Resets the state of the object and averages the window of samples it follows
 *
 * @param pObj Object to reset
 */
// TODO(fork): 99.83% registers: one instruction left, the sample load of the averaging loop. Retail
// loads the sample into f0 and the sum into f1; this body has the two swapped.
extern "C" void fn_8024BD18(Unk8024C010* pObj) {
    f32* pEnd;
    f32* p;
    s32 i;

    pObj->mpUnk440C = pObj->mUnk40C;
    pObj->mUnk441C = 0.0f;
    pObj->mUnk4420 = 0.0f;
    pObj->mUnk4458 = 0.0f;
    pObj->mUnk445C = 0.0f;
    pObj->mUnk4460 = 1;
    pObj->mUnk4464 = 1;
    pObj->mUnk4424 = 0.0f;
    pObj->mUnk4428 = 0.0f;
    pObj->mUnk442C = 0.0f;
    pObj->mUnk4430 = 0.0f;
    pObj->mUnk4434 = 0.0f;
    pObj->mUnk443C = 2;
    pObj->mUnk4470 = 0;

    i = 5;
    do {
        pObj->mUnk4440[i] = 0.0f;
    } while (--i >= 0);

    pEnd = pObj->mpCursor;
    pEnd -= 10;

    if (pEnd < pObj->mValues) {
        pEnd += 0x100;
    }

    p = pEnd - 30;

    if (p < pObj->mValues) {
        p += 0x100;
    }

    pObj->mUnk4418 = 0.0f;

    while (p != pEnd) {
        pObj->mUnk4418 = *p++ + pObj->mUnk4418;

        if (p == pObj->mValues + 0x100) {
            p = pObj->mValues;
        }
    }

    pObj->mUnk4418 /= 30.0f;
    pObj->mUnk446C = pObj->mUnk4468;

    fn_8021A3A4(pObj->mpUnk4);
}

/**
 * @brief Feeds one acceleration sample of a controller into the object
 *
 * @param pObj Object to update
 * @param pAccel Acceleration sample of the controller
 */
extern "C" void fn_8024BE00(Unk8024C010* pObj, nw4r::math::_VEC3* pAccel) {
    f32 mag = PSVECMag((const Vec*)pAccel);
    bool hit;

    if (mag > lbl_804C31D0) {
        pObj->mUnk4438 = pAccel->z / mag;
    } else {
        pObj->mUnk4438 = lbl_804C31D0;
    }

    if (pObj->mUnk4438 > lbl_804C31C8) {
        pObj->mUnk4438 = lbl_804C31C8;
    } else if (pObj->mUnk4438 < lbl_804C31CC) {
        pObj->mUnk4438 = lbl_804C31CC;
    }

    *pObj->mpCursor = pObj->mUnk4438;

    if (++pObj->mpCursor > &pObj->mValues[0xFF]) {
        pObj->mpCursor = pObj->mValues;
    }

    hit = pAccel->z > lbl_804C31F8;

    if (pObj->mUnk4410 != 0) {
        if (hit) {
            pObj->mUnk4414 = 0;
            fn_8024B734(pObj, pAccel);
        } else if (++pObj->mUnk4414 > 10) {
            pObj->mUnk4410 = 0;
            pObj->mUnk4470 = 0;
            fn_80219F5C(pObj->mpUnk4);
        } else {
            fn_8024B734(pObj, pAccel);
        }
    } else if (hit) {
        pObj->mUnk4410 = 1;
        pObj->mUnk4414 = 0;
        fn_8024BD18(pObj);
        fn_8024B734(pObj, pAccel);
    }
}

/**
 * @brief Reloads the object from the shared tables and mirrors it when it is flipped
 *
 * @param pObj Object to update
 */
// TODO(fork): 72.46% registers: retail loads the table row with an update-form lfsux
// and schedules the flip-branch arithmetic in a different order.
extern "C" void fn_8024DD80(Unk8024DEA0* pObj) {
    s32 index;
    Vec3* pVec;

    index = pObj->field_0x60;
    pVec = &lbl_804A6400[index];
    pObj->mVec = *pVec;
    pObj->mEntry = lbl_804A63B8[index];

    fn_801BD924(&pObj->mEntry, &pObj->mEntry);

    if (pObj->field_0x64 == 1) {
        f32 a = pObj->mEntry.mFloats[0];
        f32 c = pObj->mEntry.mFloats[2];
        f32 d = pObj->mEntry.mFloats[3];
        f32 e = pObj->mEntry.mFloats[5];
        f32 g = pObj->mEntry.mFloats[8];
        f32 t = (-e) * c + d * (-a);

        pObj->mVec.z = -pObj->mVec.z;
        pObj->mEntry.mFloats[8] = -g;
        pObj->mEntry.mFloats[0] = -a;
        pObj->mEntry.mFloats[3] = d - 2.0f * ((-a) * t);
        pObj->mEntry.mFloats[5] = (-e) - 2.0f * (c * t);
    }
}

/**
 * @brief Tests whether an index is already taken in a slot array
 *
 * @param pSlots Slots to search
 * @param count Number of slots
 * @param index Index to look for
 */
static inline bool IsUsed(const s32* pSlots, s32 count, s32 index) {
    const s32* pEnd = pSlots + count;

    for (const s32* p = pSlots; p < pEnd; p++) {
        if (index == *p) {
            return true;
        }
    }

    return false;
}

/**
 * @brief Finds an unused slot of an array, starting the search at a random index
 *
 * @param pOwner Object the slots belong to
 * @param pSlots Slots to search
 * @param count Number of slots
 * @return Index of a free slot, or 0 when every slot is taken
 */
// TODO(fork): 58.8% other: the two-phase probe (up to n, then down from the start) does not
// reproduce retail's nested loops yet.
extern "C" s32 fn_8024CCBC(void* pOwner, s32* pSlots, s32 count) {
    (void)pOwner; // unused

    s32 n = fn_801F8E04(lbl_804BF730->mpUnk90);
    s32 start;
    s32 index;

    lbl_804BF678 = lbl_804BF678 * 1103515245 + 12345;

    if ((lbl_804BF67C & 1) != 0) {
        lbl_804BF67C ^= 0x11020;
    }

    lbl_804BF67C >>= 1;
    s32 random = (lbl_804BF678 ^ lbl_804BF67C) >> 1;
    start = random % n;
    index = start;

    while (IsUsed(pSlots, count, index)) {
        if (++index < n) {
            continue;
        }

        index = start - 1;

        if (index < 0) {
            return 0;
        }

        while (IsUsed(pSlots, count, index)) {
            if (--index < 0) {
                return 0;
            }
        }

        return index;
    }

    return index;
}

/**
 * @brief Finds an unused slot of an array, starting the search at a given index
 *
 * @param pOwner Object the slots belong to
 * @param index Index the search starts from
 * @param pSlots Slots to search
 * @param count Number of slots
 * @return Index of a free slot, or 0 when every slot is taken
 */
// TODO(fork): 58.6% registers: retail keeps the forward candidate in r6 and the ring bound in r5;
// every declaration order swept gives the pair the other way round.
extern "C" s32 fn_8024CE14(void* pOwner, s32 start, s32* pSlots, s32 count) {
    (void)pOwner; // unused

    s32 n = fn_801F8E04(lbl_804BF730->mpUnk90);
    s32 index = start;

    while (IsUsed(pSlots, count, index)) {
        if (++index < n) {
            continue;
        }

        index = start - 1;

        if (index < 0) {
            return 0;
        }

        while (IsUsed(pSlots, count, index)) {
            if (--index < 0) {
                return 0;
            }
        }

        return index;
    }

    return index;
}

/**
 * @brief Feeds the recent acceleration samples of a controller to the object
 *
 * @param pObj Object to update
 * @param controller Controller index
 * @param value Value stored in the object
 */
extern "C" void fn_8024BF58(Unk8024C010* pObj, int controller, u32 value) {
    if (--pObj->mUnk4470 < 0) {
        pObj->mUnk4470 = 0;
    }

    pObj->mUnk4468 = value;

    s32 readLength = EGG::CoreControllerMgr::instance()
                         ->getNthController(controller)
                         ->getReadLength();

    while (--readLength >= 0) {
        nw4r::math::_VEC3 accel = EGG::CoreControllerMgr::instance()
                                      ->getNthController(controller)
                                      ->getCoreStatus(readLength)
                                      ->getAccel();
        fn_8024BE00(pObj, &accel);
    }
}

/**
 * @brief Constructor
 */
Unk803C4F48::Unk803C4F48() {
    s32 i = 4;
    do {
        s32 j = 3;
        do {
            mpGrid[i][j] = NULL;
        } while (--j >= 0);

        mpUnk78[i] = NULL;
        mpUnkB0[i] = NULL;
        mpUnkE8[i] = NULL;
    } while (--i >= 0);

    s32 k = 8;
    do {
        mpUnk54[k] = NULL;
        mpUnk8C[k] = NULL;
        mpUnkC4[k] = NULL;
        mpUnkFC[k] = NULL;
    } while (--k >= 0);

    if (lbl_804BF770->mUnk8 == 0) {
        fn_8024D358(this);
    } else {
        fn_8024CF30(this);
    }
}

/**
 * @brief Releases the effect objects owned by this object
 *
 * @param p Object to release
 */
// TODO(fork): 99.00% registers: retail keeps the grid row base in r30 and the element cursor in r31.
extern "C" void fn_8024C728(u8* p) {
    fn_80249068(*(void**)(p + 0xE8), 0, *(void**)(p + 0x78));
    fn_80249068(*(void**)(p + 0xEC), 1, *(void**)(p + 0x7C));
    fn_80249068(*(void**)(p + 0xF0), 2, *(void**)(p + 0x80));
    fn_80249068(*(void**)(p + 0xF4), 3, *(void**)(p + 0x84));

    for (s32 i = 4; i >= 0; i--) {
        for (s32 j = 3; j >= 0; j--) {
            UnkVirtObject* pObj = *(UnkVirtObject**)(p + i * 0x10 + j * 4 + 4);

            if (pObj != NULL) {
                pObj->v1();
            }
        }
    }

    for (s32 i = 8; i >= 0; i--) {
        UnkVirtObject* pObj = *(UnkVirtObject**)(p + i * 4 + 0x54);

        if (pObj != NULL) {
            pObj->v1();
        }
    }
}
