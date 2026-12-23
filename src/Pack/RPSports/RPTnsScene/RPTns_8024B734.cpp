#include <Pack/RPSports/RPTnsScene.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8021A5E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024B734.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023E50C.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysKokeshiLocation.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/RPKernel/RPSysKokeshiOverloadInfo.h>
#include <Pack/RPKernel/RPSysMiddleDB.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024846C.h>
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
extern "C" void fn_8024B8DC(Unk8024C010* pObj, nw4r::math::_VEC3* pAccel);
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
extern "C" void fn_8022775C(Unk803C4230* pObj, RPGrpModel* pModelA,
                            RPGrpModel* pModelB, RPGrpModel* pModelC);
extern "C" Unk803C4230* fn_80227778(Unk803C4230* pObj,
                                    const RPSysKokeshiGenInfo* pGenInfo,
                                    Unk803C4230Owner* pOwner);
extern "C" void* fn_802491A8(Unk8024846C* pObj);
extern "C" void fn_80248D00(Unk8024846C* pObj, s32 arg);
extern "C" void fn_80248EBC(Unk8024846C* pObj, f32 value);
extern "C" void fn_80249024(Unk8024846C* pObj, s32 arg);
extern "C" void* fn_801F9390(void* pMgr, s32 id);
extern "C" f32 fn_801F7F18(void* pPlayer);
extern "C" int fn_801BE0FC(nw4r::math::VEC2* pOut,
                           const nw4r::math::VEC2* pIn);

// Extern Data
extern void* lbl_803C4F20[];
extern void* lbl_803C4F10[];
extern void* lbl_803C4F58[];
extern Unk802356E4At770* lbl_804BF770;
extern void* lbl_804BF740;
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
extern const char lbl_8038C878[];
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

    fn_8024B8DC(pObj, pAccel);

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
 * @brief Feeds one acceleration sample into the aim filter of the object
 *
 * @param pObj Object to update
 * @param pAccel Acceleration sample
 */
// TODO(fork): 97.79% scheduling: the prologue stores of the callee-saved registers
// and the load of the first sample are ordered differently; the rest matches.
extern "C" void fn_8024B8DC(Unk8024C010* pObj, nw4r::math::_VEC3* pAccel) {
    f32 z;
    f32 y;
    f32 x;
    x = pAccel->x;
    y = pAccel->y;
    z = pAccel->z;
    f32* pDest = pObj->mpUnk440C;
    pDest[0] = x;
    pDest[1] = y;
    pDest[2] = z;
    f32* pEntry = pObj->mpUnk440C;

    nw4r::math::VEC2 in;
    nw4r::math::VEC2 out;
    in.x = x;
    in.y = y;

    bool hit;
    f32 angle;
    if (fn_801BE0FC(&out, &in) == 0) {
        hit = false;
    } else {
        if (out.y > 1.0f) {
            out.y = 1.0f;
        } else if (out.y < -1.0f) {
            out.y = -1.0f;
        }
        angle = (f32)asin((f64)out.y);
        if (out.x <= 0.0f) {
            if (out.y >= 0.0f) {
                angle = 3.1415927f - angle;
            } else {
                angle = -3.1415927f - angle;
            }
        }
        hit = true;
    }

    if (hit) {
        pObj->mpUnk440C[3] = angle;
    } else {
        pObj->mpUnk440C[3] = 0.0f;
    }

    f32* pCur = pObj->mpUnk440C;
    if (pCur != pObj->mUnk40C) {
        f32 deltaAngle = pCur[3] - pCur[-1];
        if (deltaAngle > 3.1415927f) {
            deltaAngle -= 6.2831855f;
        } else if (deltaAngle < -3.1415927f) {
            deltaAngle += 6.2831855f;
        }

        f32 lenSqCur = pEntry[0] * pEntry[0] + pEntry[1] * pEntry[1];
        f32 lenCur = lenSqCur <= 0.0f
                         ? 0.0f
                         : lenSqCur * nw4r::math::FrSqrt(lenSqCur);

        f32 lenSqPrev =
            pCur[-4] * pCur[-4] + pCur[-3] * pCur[-3];
        f32 lenPrev = lenSqPrev <= 0.0f
                          ? 0.0f
                          : lenSqPrev * nw4r::math::FrSqrt(lenSqPrev);

        f32 sinAngle = nw4r::math::SinFIdx(40.743664f * deltaAngle);
        f32 cross = lenCur * lenPrev;
        f32 area = cross * sinAngle * 0.5f;

        if (area >= 0.0f) {
            pObj->mUnk4458 += area;
        } else {
            pObj->mUnk445C -= area;
        }

        pObj->mUnk4420 += nw4r::math::FAbs(area);
        pObj->mUnk4424 += deltaAngle;
        if (pObj->mUnk4424 < pObj->mUnk4428) {
            pObj->mUnk4428 = pObj->mUnk4424;
        } else if (pObj->mUnk4424 > pObj->mUnk442C) {
            pObj->mUnk442C = pObj->mUnk4424;
        }

        f32 minValue = pObj->mUnk4428;
        f32 maxValue = pObj->mUnk442C;
        pObj->mUnk4430 = maxValue - minValue;

        f32 diffX = pEntry[0] - pCur[-4];
        f32 diffY = pEntry[1] - pCur[-3];
        f32 dist = nw4r::math::FSqrt(diffX * diffX + diffY * diffY);

        s32 i = 5;
        do {
            if (dist > pObj->mUnk4440[i]) {
                for (s32 j = 0; j < i; j++) {
                    pObj->mUnk4440[j] = pObj->mUnk4440[j + 1];
                }
                pObj->mUnk4440[i] = dist;
                break;
            }
        } while (--i >= 0);

        f32 value;
        f32 sum = 0.0f;
        i = 5;
        do {
            value = pObj->mUnk4440[i];
            sum += value <= 0.0f ? 0.0f : value * nw4r::math::FrSqrt(value);
        } while (--i >= 0);
        pObj->mUnk4434 = sum / 6.0f;
    }

    pObj->mpUnk440C += 4;
    if (pObj->mpUnk440C > &pObj->mUnk40C[0xFFC]) {
        pObj->mpUnk440C = &pObj->mUnk40C[0xFFC];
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
// TODO(fork): 90.79% registers: base construction through placement new adds the two
// null-check instructions retail lacks; the group loop's compare branch also differs.
extern "C" Unk8024C010* fn_8024C010(Unk8024C010* pObj, void* pOwner) {
    new ((RP_DEBUG_STUB_2*)pObj) RP_DEBUG_STUB_2;
    *(void**)pObj = lbl_803C4F10;

    pObj->mpUnk4 = (Unk803C3CA8*)pOwner;
    pObj->mUnk4428 = 0.0f;
    pObj->mUnk442C = 0.0f;

    f32* pValue = &pObj->mValues[0xFF];
    do {
        *pValue-- = 0.0f;
    } while (pValue >= pObj->mValues);

    pObj->mpCursor = pObj->mValues;

    f32* pGroup = &pObj->mUnk40C[0xFFC];
    do {
        pGroup[0] = lbl_804A4770[0];
        pGroup[1] = lbl_804A4770[1];
        pGroup[2] = lbl_804A4770[2];
        pGroup[3] = 0.0f;
        pGroup -= 4;
    } while (pGroup != pObj->mUnk40C - 4);

    pObj->mpUnk440C = pObj->mUnk40C;
    pObj->mUnk4410 = 0;
    pObj->mUnk4414 = 0;
    pObj->mUnk4418 = 0.0f;
    pObj->mUnk441C = 0.0f;
    pObj->mUnk4420 = 0.0f;
    pObj->mUnk4424 = 0.0f;
    pObj->mUnk4428 = 0.0f;
    pObj->mUnk442C = 0.0f;
    pObj->mUnk4430 = 0.0f;
    pObj->mUnk4434 = 0.0f;
    pObj->mUnk4438 = 0.0f;
    pObj->mUnk443C = 2;

    s32 i = 5;
    do {
        pObj->mUnk4440[i] = 0.0f;
    } while (--i >= 0);

    pObj->mUnk4458 = 0.0f;
    pObj->mUnk445C = 0.0f;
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
// TODO(fork): 99.5% registers: only the order of the loop's induction-variable setup and
// decrements differs; the body and the constructor inlining match.
extern "C" void fn_8024C804(Unk803C4F48* pObj) {
    for (s32 i = 3; i >= 0; i--) {
        RPSysKokeshiOverloadInfo info(RPSysKokeshiManager::ClothesType_Favorite);

        pObj->mpGrid[i][0]->mpUnk04 = lbl_804BF768->mppSndObject[i + 1];
        fn_8022750C(pObj->mpGrid[i][0], &info);

        if (pObj->mpUnk78[i] != NULL) {
            pObj->mpUnk78[i]->LoadResource();
        }
    }

    RPSysKokeshiOverloadInfo info(RPSysKokeshiManager::ClothesType_Favorite);

    pObj->mpUnk54[8]->mpUnk04 = lbl_804BF768->mppSndObject[1];
    fn_8022750C(pObj->mpUnk54[8], &info);

    if (pObj->mpUnk8C[8] != NULL) {
        pObj->mpUnk8C[8]->LoadResource();
    }
}

// TODO(fork): 93.32% inlining: the local overload-info constructor calls its out-of-line constructor where retail inlines the vtable and clothes stores
/**
 * @brief Loads the models and icons of the effect slots
 *
 * @param pObj Object to update
 */
extern "C" void fn_8024C914(Unk803C4F48* pObj) {
    RPSysResourceManager* pResourceManager =
        RP_GET_INSTANCE(RPSysResourceManager);
    EGG::Archive* pKokeshiArchive = pResourceManager->GetKokeshiArchive();

    void* pFile = RPUtlGameResourceMgr::instance()->getFile(lbl_8038C878, 0);
    RPGrpModelResManager* pModelResManager = RPGrpModelResManager::GetCurrent();
    RPGrpHandle fileHandle = pModelResManager->CreateData(
        RPGrpModelResManager::Type_ResFile, pFile, 0);
    void* pMdlRes = pModelResManager->GetPtr(
        RPGrpModelResManager::Type_ResMdl, fileHandle, 0);
    RPGrpHandle headHandle = pModelResManager->CreateData(
        RPGrpModelResManager::Type_ResMdl, pMdlRes, 0);

    const char* pBodyName = RP_GET_INSTANCE(RPSysKokeshiManager)
                                ->GetBodyManager()
                                ->GetBodyFileName(2, RFLSex_Male);
    pFile = RPSysResourceManager::GetFileFromArchive(pKokeshiArchive,
                                                     pBodyName, 0);
    fileHandle = pModelResManager->CreateData(
        RPGrpModelResManager::Type_ResFile, pFile, 0);
    pMdlRes = pModelResManager->GetPtr(RPGrpModelResManager::Type_ResMdl,
                                       fileHandle, 0);
    RPGrpHandle bodyHandle = pModelResManager->CreateData(
        RPGrpModelResManager::Type_ResMdl, pMdlRes, 0);

    const char* pHandName =
        RP_GET_INSTANCE(RPSysKokeshiManager)->GetHandFileName(1);
    pFile = RPSysResourceManager::GetFileFromArchive(pKokeshiArchive,
                                                     pHandName, 0);
    fileHandle = pModelResManager->CreateData(
        RPGrpModelResManager::Type_ResFile, pFile, 0);
    pMdlRes = pModelResManager->GetPtr(RPGrpModelResManager::Type_ResMdl,
                                       fileHandle, 0);
    RPGrpHandle handHandle = pModelResManager->CreateData(
        RPGrpModelResManager::Type_ResMdl, pMdlRes, 0);

    for (s32 i = 4; i >= 0; i--) {
        for (s32 j = 3; j >= 0; j--) {
            if (i == 4) {
                RPGrpModel* pHead = RPGrpModel::Construct(headHandle, 2, 0,
                                                          0x100);
                RPGrpModel* pBody = RPGrpModel::Construct(bodyHandle, 2, 0,
                                                          0x100);
                RPGrpModel* pHand = RPGrpModel::Construct(handHandle, 2, 0,
                                                          0x100);

                RP_GET_INSTANCE(RPSysKokeshiManager)
                    ->SetMatTevColorEffect(pHead, 0, 0x46, 0x46, 0x5A);
                RP_GET_INSTANCE(RPSysKokeshiManager)
                    ->SetMatTevColorEffect(pBody, 0, 0x46, 0x46, 0x5A);
                RP_GET_INSTANCE(RPSysKokeshiManager)
                    ->SetMatTevColorEffect(pHand, 0, 0x46, 0x46, 0x5A);

                pObj->mpGrid[i][j]->mpUnk04 =
                    lbl_804BF768->mppSndObject[j + 1];
                fn_8022775C(pObj->mpGrid[i][j], pHead, pBody, pHand);
                fn_8022750C(pObj->mpGrid[i][j], NULL);
            } else {
                RPSysKokeshiOverloadInfo info;
                info.SetClothesType(RPSysKokeshiManager::ClothesType_P4);

                pObj->mpGrid[i][j]->mpUnk04 =
                    lbl_804BF768->mppSndObject[j + 1];
                fn_8022750C(pObj->mpGrid[i][j], &info);
            }
        }

        if (pObj->mpUnk78[i] != NULL) {
            pObj->mpUnk78[i]->LoadResource();
        }

        if (pObj->mpUnkB0[i] != NULL) {
            pObj->mpUnkB0[i]->LoadResource();
        }
    }

    for (s32 i = 8; i >= 0; i--) {
        RPSysKokeshiOverloadInfo info;
        info.SetClothesType(RPSysKokeshiManager::ClothesType_P4);

        pObj->mpUnk54[i]->mpUnk04 = lbl_804BF768->mppSndObject[1];
        fn_8022750C(pObj->mpUnk54[i], &info);

        if (pObj->mpUnk8C[i] != NULL) {
            pObj->mpUnk8C[i]->LoadResource();
        }

        if (pObj->mpUnkC4[i] != NULL) {
            pObj->mpUnkC4[i]->LoadResource();
        }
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
extern nw4r::math::VEC3 lbl_804A6400[];
extern nw4r::math::MTX33 lbl_804A63B8[];
extern const f32 lbl_804C322C;
extern const f32 lbl_804C3228;

/**
 * @brief Initializes the object from the shared tables
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_8024DEA0(Unk803C4F58* pObj) {
    pObj->mUnk60 = 0;
    s32 index = pObj->mUnk60;

    nw4r::math::VEC3* pVec = &lbl_804A6400[index];
    nw4r::math::MTX33* pEntry = &lbl_804A63B8[index];

    pObj->mPos.x = pVec->x;
    pObj->mPos.y = pVec->y;
    pObj->mPos.z = pVec->z;

    *(Unk8023E50CMtx*)&pObj->mRot = *(Unk8023E50CMtx*)pEntry;
    pObj->mUnk64 = index;
    pObj->mUnk38 = 30.0f;
}


/**
 * @brief Resets the state of the object and averages the window of samples it follows
 *
 * @param pObj Object to reset
 */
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
        f32 sum = pObj->mUnk4418;
        pObj->mUnk4418 = sum + *p++;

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
// TODO(fork): 83.94% registers: the table copy matches; the flip block's negation
// rounding and load/store schedule differ from retail's.
extern "C" void fn_8024DD80(Unk803C4F58* pObj) {
    s32 index = pObj->mUnk60;

    nw4r::math::VEC3* pVec = &lbl_804A6400[index];
    nw4r::math::MTX33* pEntry = &lbl_804A63B8[index];

    pObj->mPos.x = pVec->x;
    pObj->mPos.y = pVec->y;
    pObj->mPos.z = pVec->z;
    *(Unk8023E50CMtx*)&pObj->mRot = *(Unk8023E50CMtx*)pEntry;

    fn_801BD924(&pObj->mRot, &pObj->mRot);

    if (pObj->mUnk64 == 1) {
        f32 a = pObj->mRot._00;
        f32 c = pObj->mRot._02;
        f32 d = pObj->mRot._10;
        f32 e = pObj->mRot._12;
        f32 g = pObj->mRot._22;
        f32 t = (-e) * c + d * (-a);

        pObj->mPos.z = -pObj->mPos.z;
        pObj->mRot._22 = -g;
        pObj->mRot._00 = -a;
        pObj->mRot._10 = d - 2.0f * ((-a) * t);
        pObj->mRot._12 = (-e) - 2.0f * (c * t);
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
 * @brief Builds the effect slots, the icons and the trial objects
 *
 * @param pObj Object to build
 */
extern "C" void fn_8024CF30(Unk803C4F48* pObj) {
    for (s32 i = 4; i >= 0; i--) {
        Unk8024846C* pRecord = (Unk8024846C*)::operator new(0x38);
        if (pRecord != NULL) {
            pRecord = (Unk8024846C*)fn_802491A8(pRecord);
        }
        pObj->mpUnkE8[i] = pRecord;
    }

    Unk8024846C* pFallbackRecord = (Unk8024846C*)::operator new(0x38);
    if (pFallbackRecord != NULL) {
        pFallbackRecord = (Unk8024846C*)fn_802491A8(pFallbackRecord);
    }
    pObj->mpUnkFC[8] = pFallbackRecord;

    RPSysKokeshiGenInfo genInfo;
    genInfo.SetIconWidth(128);
    genInfo.SetIconHeight(128);
    genInfo.SetIconMipMap(true);
    genInfo.SetIconBGType(RFLIconBG_Direct);
    genInfo.SetIconView(RPSysKokeshiManager::IconView_Front);
    genInfo.SetGenType(RPSysKokeshiManager::GenType_Player);
    genInfo.SetPlayerNo(0);

    pObj->mpUnk78[0] = new RPSysKokeshiIcon(&genInfo);
    genInfo.SetPlayerNo(1);
    pObj->mpUnk78[1] = new RPSysKokeshiIcon(&genInfo);
    genInfo.SetPlayerNo(2);
    pObj->mpUnk78[2] = new RPSysKokeshiIcon(&genInfo);
    genInfo.SetPlayerNo(3);
    pObj->mpUnk78[3] = new RPSysKokeshiIcon(&genInfo);

    RPSysMiddleDB* pMiddleDB = lbl_804BF730->mpUnk90->mpMiddleDB;
    RPSysKokeshiLocation location;
    location.SetDataSource(RFLDataSource_Middle);
    location.SetMiddleDB(pMiddleDB);
    genInfo.SetLocation(location);
    genInfo.SetGenType(RPSysKokeshiManager::GenType_Friend);

    fn_801F8E04(lbl_804BF730->mpUnk90);
    fn_80248D00(pObj->mpUnkFC[8], 0);
    pMiddleDB->SetCurrentIndex(pObj->mpUnkFC[8]->field_0x2C);
    pObj->mpUnk8C[8] = new RPSysKokeshiIcon(&genInfo);

    for (s32 i = 3; i >= 0; i--) {
        genInfo = pObj->mpUnk78[i]->GetGenInfo();
        genInfo.SetGenType(RPSysKokeshiManager::GenType_Direct);
        genInfo.SetBodyType(2);
        genInfo.SetHandType(RPSysKokeshiManager::HandType_Sphere);
        genInfo.SetExpressionFlag(0x21);
        genInfo.SetResolution((RFLResolution)0xE0);
        genInfo.SetViewNo(2);

        Unk803C4230* pTrial = (Unk803C4230*)::operator new(0x164);
        if (pTrial != NULL) {
            pTrial = fn_80227778(
                pTrial, &genInfo, (Unk803C4230Owner*)pObj->mpUnkE8[i]);
        }
        pObj->mpGrid[i][0] = pTrial;
    }

    genInfo = pObj->mpUnk8C[8]->GetGenInfo();
    genInfo.SetGenType(RPSysKokeshiManager::GenType_Direct);
    genInfo.SetBodyType(2);
    genInfo.SetHandType(RPSysKokeshiManager::HandType_Sphere);
    genInfo.SetExpressionFlag(0x21);
    genInfo.SetResolution((RFLResolution)0xE0);
    genInfo.SetViewNo(2);

    Unk803C4230* pFallback = (Unk803C4230*)::operator new(0x164);
    if (pFallback != NULL) {
        pFallback = fn_80227778(pFallback, &genInfo,
                                (Unk803C4230Owner*)pObj->mpUnkFC[8]);
    }
    pObj->mpUnk54[8] = pFallback;
}

/**
 * @brief Builds the records, icons and trial objects of the effect slots
 *
 * @param pObj Object to build
 */
// TODO(fork): 92.79% registers: mwcc allocates twelve callee-saved registers
// (frame 0x170) where retail uses fifteen (0x180), and strength-reduces both
// slot stores through one pointer; the decoded body is otherwise complete.
extern "C" void fn_8024D358(Unk803C4F48* pObj) {
    for (s32 i = 4; i >= 0; i--) {
        Unk8024846C* pRecord = (Unk8024846C*)::operator new(0x38);
        if (pRecord != NULL) {
            pRecord = (Unk8024846C*)fn_802491A8(pRecord);
        }
        pObj->mpUnkE8[i] = pRecord;
    }

    for (s32 i = 8; i >= 0; i--) {
        Unk8024846C* pRecord = (Unk8024846C*)::operator new(0x38);
        if (pRecord != NULL) {
            pRecord = (Unk8024846C*)fn_802491A8(pRecord);
        }
        pObj->mpUnkFC[i] = pRecord;
    }

    RPSysKokeshiGenInfo genInfo;
    genInfo.SetIconWidth(128);
    genInfo.SetIconHeight(128);
    genInfo.SetIconMipMap(true);
    genInfo.SetIconBGType(RFLIconBG_Direct);
    genInfo.SetIconView(RPSysKokeshiManager::IconView_Front);
    genInfo.SetGenType(RPSysKokeshiManager::GenType_Player);

    RPSysKokeshiGenInfo genInfo2 = genInfo;
    genInfo2.SetIconEdge(true);
    genInfo2.SetIconEdgeWidth(6);

    for (s32 i = 0; i < 4; i++) {
        genInfo.SetPlayerNo(i);
        pObj->mpUnk78[i] = new RPSysKokeshiIcon(&genInfo);

        genInfo2.SetPlayerNo(i);
        genInfo2.SetIconEdgeColor(RPSysLayout::getPlayerColor(i));
        genInfo2.SetIconBGColor(RPSysLayout::getPlayerColor(i));
        pObj->mpUnkB0[i] = new RPSysKokeshiIcon(&genInfo2);
    }

    pObj->mpUnk78[4] = NULL;
    pObj->mpUnkB0[4] = NULL;

    RPSysMiddleDB* pMiddleDB = lbl_804BF730->mpUnk90->mpMiddleDB;
    RPSysKokeshiLocation location;
    location.SetDataSource(RFLDataSource_Middle);
    location.SetMiddleDB(pMiddleDB);
    genInfo.SetLocation(location);
    genInfo.SetGenType(RPSysKokeshiManager::GenType_Friend);
    genInfo2.SetLocation(location);
    genInfo2.SetGenType(RPSysKokeshiManager::GenType_Friend);

    s32 numPlayers = fn_801F8E04(lbl_804BF730->mpUnk90);

    genInfo2.SetIconEdgeColor(RPSysLayout::getCpuColor());
    genInfo2.SetIconBGColor(RPSysLayout::getCpuColor());

    s32 slotA[9];
    s32 slotB[9];

    for (s32 i = 0; i < 4; i++) {
        Unk8024846C* pRecord = pObj->mpUnkFC[i];
        Unk8024846C* pRecord2 = pObj->mpUnkFC[i + 4];

        if (i < lbl_804BF770->mUnk24) {
            void* pPlayer = fn_801F9390(lbl_804BF740, i);
            fn_80248EBC(pRecord, fn_801F7F18(pPlayer));
            slotA[i * 2] = (s32)pRecord->field_0x2C;
            s32 start = (s32)pRecord->field_0x28;
            slotB[i * 2] = start;
            s32 index = fn_8024CE14(pObj, start, slotB, i * 2 + 1);
            slotB[i * 2 + 1] = index;
            fn_80248D00(pRecord2, index);
            slotA[i * 2 + 1] = (s32)pRecord2->field_0x2C;
        } else {
            s32 indexA = fn_8024CCBC(pObj, slotA, i * 2);
            slotA[i * 2] = indexA;
            fn_80249024(pRecord, indexA);
            s32 start = (s32)pRecord->field_0x28;
            slotB[i * 2] = start;
            s32 index = fn_8024CE14(pObj, start, slotB, i * 2 + 1);
            slotB[i * 2 + 1] = index;
            fn_80248D00(pRecord2, index);
            slotA[i * 2 + 1] = (s32)pRecord2->field_0x2C;
        }

        pMiddleDB->SetCurrentIndex((u16)slotA[i * 2]);
        pObj->mpUnk8C[i] = new RPSysKokeshiIcon(&genInfo);
        pMiddleDB->SetCurrentIndex((u16)slotA[i * 2]);
        pObj->mpUnkC4[i] = new RPSysKokeshiIcon(&genInfo2);
        pMiddleDB->SetCurrentIndex((u16)slotA[i * 2 + 1]);
        pObj->mpUnk8C[i + 4] = new RPSysKokeshiIcon(&genInfo);
        pMiddleDB->SetCurrentIndex((u16)slotA[i * 2 + 1]);
        pObj->mpUnkC4[i + 4] = new RPSysKokeshiIcon(&genInfo2);
    }

    s32 maxIndex = 0;
    s32 i = 7;
    do {
        s32 index = (s32)pObj->mpUnkFC[i]->field_0x28;
        if (index > maxIndex) {
            maxIndex = index;
        }
    } while (--i >= 0);

    s32 fallbackIndex = numPlayers - 1;
    if (maxIndex == numPlayers - 1) {
        fallbackIndex = numPlayers - 2;
        while (true) {
            bool found = false;
            s32 i = 7;
            do {
                if ((s32)pObj->mpUnkFC[i]->field_0x28 == fallbackIndex) {
                    found = true;
                    break;
                }
            } while (--i >= 0);
            if (!found) {
                break;
            }
            fallbackIndex--;
            if (fallbackIndex <= 0) {
                break;
            }
        }
    } else if (maxIndex != numPlayers - 2) {
        lbl_804BF678 = lbl_804BF678 * 0x41C64E6D + 0x3039;
        if ((lbl_804BF67C & 1) != 0) {
            lbl_804BF67C ^= 0x11020;
        }
        lbl_804BF67C >>= 1;
        s32 random = (s32)((lbl_804BF678 ^ lbl_804BF67C) >> 1);
        fallbackIndex =
            maxIndex + random % (numPlayers - 1 - maxIndex) + 1;
    }

    fn_80248D00(pObj->mpUnkFC[8], fallbackIndex);
    s32 fallbackSlot = (s32)pObj->mpUnkFC[8]->field_0x2C;
    pMiddleDB->SetCurrentIndex((u16)fallbackSlot);
    pObj->mpUnk8C[8] = new RPSysKokeshiIcon(&genInfo);
    pMiddleDB->SetCurrentIndex((u16)fallbackSlot);
    pObj->mpUnkC4[8] = new RPSysKokeshiIcon(&genInfo2);

    for (s32 i = 4; i >= 0; i--) {
        if (i == 4) {
            for (s32 j = 3; j >= 0; j--) {
                Unk803C4230* pTrial = (Unk803C4230*)::operator new(0x164);
                if (pTrial != NULL) {
                    pTrial = fn_80227778(
                        pTrial, NULL, (Unk803C4230Owner*)pObj->mpUnkE8[i]);
                }
                pObj->mpGrid[i][j] = pTrial;
                pTrial->mUnkB4 = 0.0f;
                pTrial->mUnkB8 = 1;
            }
        } else {
            genInfo = pObj->mpUnk78[i]->GetGenInfo();
            genInfo.SetGenType(RPSysKokeshiManager::GenType_Direct);
            genInfo.SetBodyType(2);
            genInfo.SetHandType(RPSysKokeshiManager::HandType_Sphere);
            genInfo.SetExpressionFlag(0x21);
            genInfo.SetResolution((RFLResolution)0xE0);
            genInfo.SetViewNo(2);

            for (s32 j = 3; j >= 0; j--) {
                Unk803C4230* pTrial = (Unk803C4230*)::operator new(0x164);
                if (pTrial != NULL) {
                    pTrial = fn_80227778(
                        pTrial, &genInfo,
                        (Unk803C4230Owner*)pObj->mpUnkE8[i]);
                }
                pObj->mpGrid[i][j] = pTrial;
            }
        }
    }

    for (s32 i = 8; i >= 0; i--) {
        genInfo = pObj->mpUnk8C[i]->GetGenInfo();
        genInfo.SetGenType(RPSysKokeshiManager::GenType_Direct);
        genInfo.SetBodyType(2);
        genInfo.SetHandType(RPSysKokeshiManager::HandType_Sphere);
        genInfo.SetExpressionFlag(0x21);
        genInfo.SetResolution((RFLResolution)0xE0);
        genInfo.SetViewNo(2);

        Unk803C4230* pTrial = (Unk803C4230*)::operator new(0x164);
        if (pTrial != NULL) {
            pTrial = fn_80227778(pTrial, &genInfo,
                                 (Unk803C4230Owner*)pObj->mpUnkFC[i]);
        }
        pObj->mpUnk54[i] = pTrial;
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
