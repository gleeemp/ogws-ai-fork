#include <Pack/RPSports/RPTnsScene/RPTnsRandom.h>
#include <Pack/RPGraphics/RPGrpModelRecord.h>
#include <Pack/RPSports/RPTnsScene.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802178E0.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022C4A4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <egg/core/eggController.h>

#include <nw4r/snd.h>

// TODO(fork): R13 kept in fn_8022E39C alone: it is the deleting destructor of
// the class whose vtable is lbl_803C4438, and that vtable has ten more slots
// this unit does not name, so the class cannot be declared whole yet.
extern "C" void* __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int freeFlag);

// CodeWarrior runtime routine, as this unit calls it
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 size, u32 count);

// TODO(fork): R13 kept for fn_8022D0EC: a base constructor has no C++ spelling
// outside its class's own body, `new (p) T` adds a null check (see
// RPTns_802178E0.cpp), and fn_8022D0EC is called by symbol from other units, so
// it cannot become the class's own constructor.
extern "C" {
void __ct__15RP_DEBUG_STUB_2Fv(void* pObj);
}

// Forward declarations
struct Unk8022C4A4Loop;

// Declarations of functions defined in other units
extern "C" Unk8022C4A4Slot* fn_80224948(Unk8022C4A4Slot* pSlot);
extern "C" TListNode* fn_8022D49C(TListNode* pNode);
extern "C" void fn_80217328(void* pObj);
extern "C" void* fn_8021BD48(void* pObj);
extern "C" s32 fn_8021CAD4(void* pObj);
extern "C" void fn_80219CD8(void* pObj);
extern "C" void fn_80220A60(void* pObj, void* pArg, void* pArg2);
extern "C" s32 fn_8021C4BC(void* pObj, f32 value);
extern "C" void fn_8021C9D4(void* pObj, s32 arg);
extern "C" void fn_80222D6C(void* pObj);
extern "C" void fn_80222E48(void* pObj);
extern "C" void fn_80222E98(void* pObj, void* pOther);
extern "C" void fn_802231CC(void* pObj);
extern "C" void fn_80223598(void* pObj);
extern "C" void fn_80224174(void* pObj);
extern "C" void fn_80224188(void* pObj);
extern "C" void fn_80224364(void* pObj);
extern "C" void fn_80224520(void* pObj);
extern "C" void fn_80224774(void* pObj);
extern "C" void fn_80224874(void* pObj);
extern "C" void fn_8022C4C8(Unk8022C4A4Loop* pObj);
extern "C" void fn_8022D590(void* pObj, s32 arg);
extern "C" void fn_80224778(void* pObj);
extern "C" void fn_8022E3F8(Unk8022E534* pObj, const nw4r::math::VEC3* pAccel);

// Declarations of data defined in other units
extern "C" float lbl_804A6068[3];
extern void* lbl_803C4438[];
extern void* lbl_804BF768;

// Declarations of data defined in other units
extern void* lbl_803C43E4[];
extern "C" Unk802356E4At770* lbl_804BF770;

// Roll state and the constants fn_8022D950 uses
extern "C" Unk803C4418Entry* lbl_804BDDF0;
extern "C" const f32 lbl_804C1A20;

// Declarations of functions defined in other units (fn_8022D950's tail)
extern "C" void fn_8021D26C(void* p, void* pOut, const void* pIn);
extern "C" void fn_80224030(void* pObj, const Vec* pVec, void* pArg);
extern "C" void fn_802232F0(void* pObj, f32 value);

// Floats initialized by fn_8022E310

/**
 * @brief Object operated on by this unit
 */
class Unk8022C4A4 : public RP_DEBUG_STUB_2 {
public:
    virtual void v0(); // at 0x0C
};

/**
 * @brief Head of the chain walked by fn_8022C5C0
 */
struct Unk8022C5C0Head {
    u8 pad_00[0x8];
    struct Unk8022C5C0Mid* mpMid; // offset 0x8, size 0x4
};

/**
 * @brief Middle of the chain walked by fn_8022C5C0
 */
struct Unk8022C5C0Mid {
    u8 pad_00[0xC];
    struct Unk8022C5C0Entry* mpEntry; // offset 0xC, size 0x4
};

/**
 * @brief Entry of the chain walked by fn_8022C5C0
 */
struct Unk8022C5C0Entry {
    u8 pad_00[0xC];
    struct Unk8022C5C0Value* mpValue; // offset 0xC, size 0x4
};

/**
 * @brief Value returned by fn_8022C5C0
 */
struct Unk8022C5C0Value {
    struct Unk8022C5C0Value* mpValue; // offset 0x0, size 0x4
};

/**
 * @brief List walked by this unit, including its cursor
 */
struct Unk8022C4A4List {
    u8 pad_00[0xC];
    void* mpHead;     // offset 0xC, size 0x4
    u8 pad_10[0x10];
    void* mpCursor20; // offset 0x20, size 0x4
    void* mpCursor24; // offset 0x24, size 0x4
};

/**
 * @brief Array and list held by this unit
 */
struct Unk8022C4A4Array {
    u8 pad_00[0x4];
    Unk8022C708Obj** mpEntries;  // offset 0x4, size 0x4
    u8 pad_08[0x4];
    Unk8022C4A4List* mpList;      // offset 0xC, size 0x4
};

/**
 * @brief Object operated on by the loop functions of this unit
 */
struct Unk8022C4A4Loop {
    u8 pad_00[0x4];
    s32 mCount;                 // offset 0x4, size 0x4
    Unk8022C4A4Array* mpArray;   // offset 0x8, size 0x4
};

/**
 * @brief Initializes the floats of this unit
 */
extern "C" void fn_8022C4A4() {
    lbl_804A6068[0] = -5.0f;
    lbl_804A6068[1] = 0.0f;
    lbl_804A6068[2] = 100.0f;
}

/**
 * @brief Gets an entry of the object's array
 *
 * @param pObj Object
 * @param i Entry number
 */
// fabricated
static inline Unk8022C708Obj* GetEntry(Unk8022C4A4Loop* pObj, s32 i) {
    return pObj->mpArray->mpEntries[i];
}

/**
 * @brief Calls every slot of the array, then pairs the active ones
 *
 * @param pObj Object
 */
extern "C" void fn_8022C4C8(Unk8022C4A4Loop* pObj) {
    s32 i;

    i = pObj->mCount - 1;
    do {
        fn_80222E48(GetEntry(pObj, i));
    } while (--i >= 0);

    i = pObj->mCount - 1;
    do {
        Unk8022C708Obj* pSlot = GetEntry(pObj, i);
        if (pSlot->mUnk1B0 != 0 && pSlot->mUnk1C4 == 4) {
            s32 j = i - 1;
            do {
                if (GetEntry(pObj, j)->mUnk1B0 != 0 &&
                    GetEntry(pObj, j)->mUnk1C4 == 4) {
                    fn_80222E98(pSlot, GetEntry(pObj, j));
                }
            } while (--j >= 0);
        }
    } while (--i >= 1);

    i = pObj->mCount - 1;
    do {
        fn_80222D6C(GetEntry(pObj, i));
    } while (--i >= 0);
}

/**
 * @brief Reads a value out of the chain of this unit
 */
extern "C" void* fn_8022C5C0(Unk8022C5C0Head* pObj) {
    Unk8022C5C0Value* pValue = pObj->mpMid->mpEntry->mpValue;

    if (pValue != NULL) {
        return pValue->mpValue->mpValue;
    }

    return NULL;
}

/**
 * @brief Creates the model record of one slot
 *
 * @param pSlot Slot
 * @param frames Number of frames
 * @param pModel Owner model
 */
extern "C" void fn_8022D028(Unk8022C4A4Slot* pSlot, u16 frames, RPGrpModel* pModel) {
    RPGrpModelRecord* pRecord = new RPGrpModelRecord(frames, pModel);
    pSlot->mpModelRecord = pRecord;
    pRecord->Clear();
}

/**
 * @brief Puts the slot in its waiting mode once its state has run ahead
 */
extern "C" void fn_8022D790(Unk8022C4A4Slot* pSlot) {
    Unk8022C4A4Sub* pSub;
    Unk8022C4A4State* pState = pSlot->mpState;
    pSub = pState->mpSub;

    if (pSub == NULL) {
        fn_8022D590(pSlot, 0);
    } else if (pSlot->mCounter > 0) {
        if (pSub->mUnk1BC < 0.0f && pSub->mUnk0C < pSlot->mUnk18) {
            fn_8021C9D4(pState, 2);
            pSlot->mCounter = 0;
        }
    }
}

/**
 * @brief Constructor
 */
extern "C" void* fn_8022E310(Unk803C4438* pObj) {
    fn_80219CD8(pObj);

    pObj->mpVtbl = lbl_803C4438;

    pObj->mUnk34 = 0.0f;
    pObj->mUnk38 = 1.0f;
    pObj->mUnk3C = 0.0f;
    pObj->mUnk40 = 1.0f;
    pObj->mUnk48 = 0.0f;
    pObj->mUnk4C = 0.3f;
    pObj->mUnk50 = 0.0f;
    pObj->mUnk54 = 1.0f;
    pObj->mUnk5C = 1.0f;
    pObj->mUnk60 = 1.0f;
    pObj->mUnk64 = 0.5f;
    pObj->mUnk68 = 1.0f;
    pObj->mUnk70 = 0.3f;
    pObj->mUnk74 = 1.0f;
    pObj->mUnk78 = 0.0f;
    pObj->mUnk7C = 0.5f;

    return pObj;
}

/**
 * @brief Constructs one node of a node array
 */
extern "C" TListNode* fn_8022D49C(TListNode* pNode) {
    pNode->mpValue = new u32;
    pNode->mpNext = NULL;
    pNode->mpPrev = NULL;

    return pNode;
}

/**
 * @brief The slot container built by fn_8022D0EC (vtable lbl_803C43D8)
 *
 * Its constructor builds the slot array and the two node lists the scene
 * walks; the binary has no separate constructor symbol, so it is defined
 * here in the class body and inlined into fn_8022D0EC.
 */
class Unk803C43D8 : public RP_DEBUG_STUB_2 {
public:
    Unk803C43D8(s32 count) {
        mCount = count;
        mpArray = new Unk8022C4A4Slot*[mCount];

        s32 i = mCount - 1;
        do {
            Unk8022C4A4Slot* pEntry = new Unk8022C4A4Slot;

            if (pEntry != NULL) {
                pEntry = fn_80224948(pEntry);
            }

            mpArray[i] = pEntry;
        } while (--i >= 0);

        mpListA = new TListNodeList(mCount);

        mpListB = new TListNodeList(mCount);

        mpListA->Reset();

        mpListB->Reset();

        s32 j = mCount - 1;
        TListNode* pFreeNode;
        Unk8022C4A4Slot* pEntry;
        TListNodeList* pList;
        do {
            pList = mpListB;
            pFreeNode = pList->mpFreeNode;
            pEntry = mpArray[j];

            if (pFreeNode != NULL) {
                pList->mpFreeNode = pFreeNode->mpNext;
            }

            if (pFreeNode != NULL) {
                *pFreeNode->mpValue = (u32)pEntry;
                pFreeNode->mpNext = pList->mHead.mpNext;
                pFreeNode->mpPrev = &pList->mHead;

                if (pList->mHead.mpNext != NULL) {
                    pList->mHead.mpNext->mpPrev = pFreeNode;
                }

                pList->mHead.mpNext = pFreeNode;
            }
        } while (--j >= 0);
    }

    virtual ~Unk803C43D8(); // at 0x8

    Unk8022C4A4Slot** mpArray; // at 0x4
    s32 mCount;                // at 0x8
    TListNodeList* mpListA;    // at 0xC
    TListNodeList* mpListB;    // at 0x10
};

/**
 * @brief Destructor
 */
Unk803C43D8::~Unk803C43D8() {}

/**
 * @brief Destructor
 */
Unk803C43E4::~Unk803C43E4() {}

/**
 * @brief Counts down and calls the state handler when it reaches zero
 */
extern "C" void fn_8022D924(Unk8022C4A4Slot* pSlot) {
    if (pSlot->mpState->mState == 1) {
        if (--pSlot->mCounter == 0) {
            fn_8022D590(pSlot, 1);
        }
    }
}

/**
 * @brief Sound object fn_8022D950 drives, as this unit sees it
 *
 * TODO(fork): placeholder; the full class lives in RPTns_80222B40.cpp. This
 * copy carries the level at 0xC the roll clamps by and the flags at 0x1C8
 * whose bit 1 fn_8022D950 sets.
 */
struct Unk80222B40 {
    u8 unk00[0xC - 0x0];      // at 0x0
    f32 mUnkC;                // at 0xC
    u8 unk10[0x1C8 - 0x10];   // at 0x10
    u32 flags;                // at 0x1C8
};

/**
 * @brief Rolls this widget's sound and starts it at the rolled position
 */
extern "C" void fn_8022D950(Unk803C4438* pThis, Unk80222B40* pSnd) {
    pThis->mUnk08 = RPTnsRandom::getF32();

    f32 scale = pSnd->mUnkC / 29.0f;
    if (scale > 1.0f) {
        scale = 1.0f;
    } else if (scale < 0.0f) {
        scale = 0.0f;
    }

    f32 roll = pThis->mUnk58 * (lbl_804BDDF0->mUnk0C - lbl_804BDDF0->mUnk08) +
               lbl_804BDDF0->mUnk08;

    f32 pan;
    if (RPTnsRandom::getF32() <= 0.3f) {
        if ((RPTnsRandom::getS32() & 1) != 0) {
            pan = pThis->mUnk6C;
        } else {
            pan = -pThis->mUnk6C;
        }

        roll *= 0.5f;
    } else {
        pan = 0.0f;
    }

    f32 fShare = (12.0f - pThis->mUnk1C) / 12.0f;
    if (fShare < 0.0f) {
        fShare = 0.0f;
    } else if (fShare > 1.0f) {
        fShare = 1.0f;
    }
    f32 fHi = roll * fShare + pThis->mUnk1C;

    f32 fShare2 = (pThis->mUnk1C + 12.0f) / 12.0f;
    if (fShare2 < 0.0f) {
        fShare2 = 0.0f;
    } else if (fShare2 > 1.0f) {
        fShare2 = 1.0f;
    }
    f32 fLo = pThis->mUnk1C - roll * fShare2;

    if (fHi > 12.0f) {
        fHi = 12.0f;
    }
    if (fLo < -12.0f) {
        fLo = -12.0f;
    }

    f32 fRolled = (fHi - fLo) * RPTnsRandom::getF32() + fLo;
    pThis->mUnk1C = fRolled;
    f32 fAngle = fRolled * lbl_804C1A20;

    Vec vec;
    if (((Unk8022C4A4RollCtx*)((Unk8022C4A4Roll*)((Unk804BF768*)lbl_804BF768)
                 ->mpUnk24)
             ->mpUnk1A0)
            ->mUnkC == 0) {
        vec.x = -nw4r::math::SinRad(fAngle);
    } else {
        vec.x = nw4r::math::SinRad(fAngle);
    }
    vec.z = -nw4r::math::CosRad(fAngle);

    vec.y = -0.652f * scale + 0.415f;
    f32 fRange = 1.7f * scale + 0.36f;
    vec.x *= fRange;
    vec.z *= fRange;

    fn_8021D26C(pThis->mpUnk04, &vec, &vec);
    fn_80224030(pSnd, &vec, pThis->mpUnk04);
    fn_802232F0(pSnd, pan);

    if (lbl_804BDDF0->mUnk00 == 0) {
        pThis->mUnk28++;
    }

    fn_8022D590(pThis, 0);
    pSnd->flags |= 2;
}

/**
 * @brief Calls the base handler unless the slot's state is in mode 2
 */
extern "C" void fn_8022E93C(Unk8022C4A4Slot* pSlot) {
    Unk8022C4A4State* pState;

    if (fn_8021CAD4(pSlot->mpState) != 0) {
        pState = (Unk8022C4A4State*)fn_8021BD48(pSlot->mpState);
        if (pState != NULL && pState->mMode == 2) {
            return;
        }
    }

    fn_80217328(pSlot);
}

/**
 * @brief Calls the first virtual function of the object
 */
extern "C" void fn_8022E100(Unk8022C4A4* pObj) {
    pObj->v0();
}

/**
 * @brief Clamps t into [start, end] and returns the position as a 0..1 ratio
 */
static inline f32 getRatio(f32 t, const f32& start, const f32& end) {
    f32 r;
    f32 range = end - start;

    if (0.0f == range) {
        if (t > start) {
            r = 1.0f;
        } else {
            r = 0.0f;
        }
    } else {
        r = (t - start) / range;

        if (r >= 1.0f) {
            r = 1.0f;
        } else if (r < 0.0f) {
            r = 0.0f;
        }
    }

    return r;
}

/**
 * @brief Initializes the animation ranges and blends the four tracked values
 */
extern "C" void fn_8022E110(Unk803C4438* pObj) {
    pObj->mUnk18 = 19.0f;
    pObj->mUnk1C = 0.0f;
    pObj->mUnk14 = 150;
    pObj->mUnk24 = 0.22f;
    pObj->mUnk28 = 0;
    pObj->mUnk2C = 0;
    pObj->mUnk20 = 0.0f;

    f32 ratio30 = getRatio(pObj->mUnk20, pObj->mUnk34, pObj->mUnk38);
    pObj->mUnk30 = ratio30 * (pObj->mUnk40 - pObj->mUnk3C) + pObj->mUnk3C;
    f32 ratio44 = getRatio(pObj->mUnk20, pObj->mUnk48, pObj->mUnk4C);
    pObj->mUnk44 = ratio44 * (pObj->mUnk54 - pObj->mUnk50) + pObj->mUnk50;
    f32 ratio58 = getRatio(pObj->mUnk20, pObj->mUnk5C, pObj->mUnk60);
    pObj->mUnk58 = ratio58 * (pObj->mUnk68 - pObj->mUnk64) + pObj->mUnk64;
    f32 ratio6C = getRatio(pObj->mUnk20, pObj->mUnk70, pObj->mUnk74);
    pObj->mUnk6C = ratio6C * (pObj->mUnk7C - pObj->mUnk78) + pObj->mUnk78;

    fn_8022D590(pObj, 0);
}

/**
 * @brief Advances the cursor of the list and returns the next node
 *
 * @param pList List
 */
static inline void* cursorNext(Unk8022C4A4List* pList) {
    void* pLink = pList->mpCursor24;

    if (pLink == NULL) {
        return NULL;
    }

    pList->mpCursor20 = pLink;
    pList->mpCursor24 = *(void**)((u8*)pLink + 0x4);

    return *(void**)*(void**)pLink;
}

/**
 * @brief Calls the nodes of the list of this unit
 */
extern "C" void fn_8022CA70(Unk8022C4A4Loop* pObj) {
    void* pNode;
    Unk8022C4A4List* pList = pObj->mpArray->mpList;

    pList->mpCursor20 = NULL;
    pList->mpCursor24 = pList->mpHead;

    while ((pNode = cursorNext(pObj->mpArray->mpList)) != NULL) {
        fn_80223598(pNode);
    }
}

/**
 * @brief Calls the nodes of the list of this unit
 */
extern "C" void fn_8022CC68(Unk8022C4A4Loop* pObj) {
    void* pNode;
    Unk8022C4A4List* pList = pObj->mpArray->mpList;

    pList->mpCursor20 = NULL;
    pList->mpCursor24 = pList->mpHead;

    while ((pNode = cursorNext(pObj->mpArray->mpList)) != NULL) {
        fn_80224520(pNode);
    }

    fn_8022C4C8(pObj);
}

/**
 * @brief Calls the nodes of the list of this unit
 */
extern "C" void fn_8022CCF0(Unk8022C4A4Loop* pObj) {
    void* pNode;
    Unk8022C4A4List* pList = pObj->mpArray->mpList;

    pList->mpCursor20 = NULL;
    pList->mpCursor24 = pList->mpHead;

    while ((pNode = cursorNext(pObj->mpArray->mpList)) != NULL) {
        fn_80224774(pNode);
    }
}

/**
 * @brief Calls the nodes of the list, then each array entry, of this unit
 */
extern "C" void fn_8022CBB0(Unk8022C4A4Loop* pObj) {
    void* pNode;
    Unk8022C4A4List* pList = pObj->mpArray->mpList;
    s32 i;

    pList->mpCursor20 = NULL;
    pList->mpCursor24 = pList->mpHead;

    while ((pNode = cursorNext(pObj->mpArray->mpList)) != NULL) {
        fn_80224364(pNode);
    }

    i = pObj->mCount - 1;
    do {
        fn_80224188(pObj->mpArray->mpEntries[i]);
    } while (--i >= 0);
}

/**
 * @brief Calls each array entry of this unit from the last one
 */
extern "C" void fn_8022CAF0(Unk8022C4A4Loop* pObj) {
    s32 i = pObj->mCount - 1;

    do {
        fn_802231CC(pObj->mpArray->mpEntries[i]);
    } while (--i >= 0);
}

/**
 * @brief Calls each array entry of this unit from the last one
 */
extern "C" void fn_8022CB50(Unk8022C4A4Loop* pObj) {
    s32 i = pObj->mCount - 1;

    do {
        fn_80224174(pObj->mpArray->mpEntries[i]);
    } while (--i >= 0);
}

/**
 * @brief Calls each array entry of this unit from the last one
 */
extern "C" void fn_8022D08C(Unk8022C4A4Loop* pObj) {
    s32 i = pObj->mCount - 1;

    do {
        fn_80224874(pObj->mpArray->mpEntries[i]);
    } while (--i >= 0);
}

/**
 * @brief Constructor
 */
extern "C" Unk803C43E4* fn_8022D0EC(Unk803C43E4* pThis) {
    // RULE-EXCEPTION: R13, retail calls the base constructor directly with no
    // null check; a base constructor has no C++ spelling outside its class's
    // own body and placement new adds one (see RPTns_802178E0.cpp).
    __ct__15RP_DEBUG_STUB_2Fv(pThis);
    *(void**)pThis = lbl_803C43E4;

    switch (lbl_804BF770->mUnk8) {
    case 0:
        pThis->mCount = 50;
        break;
    default:
        pThis->mCount = 50;
        break;
    }

    pThis->mpContainer = new Unk803C43D8(pThis->mCount);

    s32 k = pThis->mCount - 1;
    do {
        pThis->mpContainer->mpArray[k]->mpOwner = pThis;
    } while (--k >= 0);

    pThis->mUnkC = 1.25f;
    pThis->mUnk10 = pThis->mUnkC * pThis->mUnkC;
    pThis->mUnk14 = 2.5f;
    pThis->mUnk18 = pThis->mUnk14 * pThis->mUnk14;
    pThis->mUnk24 = 0;
    pThis->mUnk1C = 2.0f * NW4R_MATH_PI * pThis->mUnkC / 360.0f;
    pThis->mUnk20 = 360.0f / (2.0f * NW4R_MATH_PI * pThis->mUnkC);

    return pThis;
}

/**
 * @brief Deleting destructor
 */
extern "C" void* fn_8022E39C(void* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

// TODO(fork): 98.00% registers: all 50 instructions are the target's; the only difference is
// which volatile FPR holds each of the three temporaries - retail keeps the ring's zero in f2, the
// pair value in f1 and the tail's zero in f0, this compiler rotates the three. It cannot be
// spelled as Unk803C4468::Unk803C4468() yet: the class's 0x44C of members are unnamed, and the
// vtable store needs the address of lbl_803C4468 (an array here), which a real constructor would
// emit for itself, so the offsets stay as scaffolding.
// Retry: eleven compiles more - the tail's zero declared at the loop or first, both zeros at
// the top, one shared zero for all three sites, a chained store in the ring, the middle block on the
// tail's zero - all keep this rotation, and the one shared zero costs a load.
extern "C" u8 lbl_803C4468[];
extern f32 lbl_804BF670[2];

/**
 * @brief Constructor, beyond the base stub
 */
extern "C" void* fn_8022E81C(void* pObj) {
    f32* p;
    s32 i;

    __ct__15RP_DEBUG_STUB_2Fv(pObj);
    const f32 zero = 0.0f;
    p = (f32*)((u8*)pObj + 0x3FC);
    *(void**)pObj = lbl_803C4468;

    do {
        p[0] = zero;
        p[1] = zero;
        p -= 2;
    } while ((u32)p >= (u32)((u8*)pObj + 0x4));

    *(void**)((u8*)pObj + 0x404) = (u8*)pObj + 0x4;
    const f32 zero2 = 0.0f;
    *(f32*)((u8*)pObj + 0x408) = lbl_804BF670[0];
    *(f32*)((u8*)pObj + 0x40C) = lbl_804BF670[1];
    *(f32*)((u8*)pObj + 0x410) = lbl_804BF670[0];
    *(f32*)((u8*)pObj + 0x414) = lbl_804BF670[1];
    *(f32*)((u8*)pObj + 0x41C) = zero;
    *(f32*)((u8*)pObj + 0x418) = zero;
    *(f32*)((u8*)pObj + 0x420) = lbl_804BF670[0];
    *(f32*)((u8*)pObj + 0x424) = lbl_804BF670[1];
    *(s32*)((u8*)pObj + 0x428) = 0;
    *(s32*)((u8*)pObj + 0x42C) = 0;

    p = (f32*)((u8*)pObj + 0x14);
    i = 5;
    do {
        *(f32*)((u8*)p + 0x434) = zero2;
        p -= 1;
    } while (--i >= 0);
    *(f32*)((u8*)pObj + 0x430) = zero2;

    return pObj;
}

/**
 * @brief Destructor
 */
Unk803C4468::~Unk803C4468() {}

/**
 * @brief Holder of the two node lists and the array they serve
 */
struct Unk8022C5E8Holder {
    u8 pad_00[0x4];
    TListNode** mpEntries;    // at 0x4
    s32 mCount;               // at 0x8
    TListNodeList* mpList;    // at 0xC
    TListNodeList* mpQueue;   // at 0x10
};

/**
 * @brief Object operated on by fn_8022CD70
 */
struct Unk8022C5E8Obj {
    u8 pad_00[0x4];
    s32 mCount;                  // at 0x4
    Unk8022C5E8Holder* mpHolder; // at 0x8
};

/**
 * @brief Refills the queue of the object from its array and releases the entries
 */
extern "C" void fn_8022CD70(Unk8022C5E8Obj* pObj) {
    Unk8022C5E8Holder* pHolder = pObj->mpHolder;
    {
        TListNodeList* pList = pHolder->mpList;

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->field_0x1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        TListNode* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->field_0x20 = 0;
        pList->field_0x24 = 0;
    }

    {
        TListNodeList* pList = pHolder->mpQueue;

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->field_0x1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        TListNode* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->field_0x20 = 0;
        pList->field_0x24 = 0;
    }

    TListNodeList* pList;
    TListNode* pEntry;
    TListNode* pFreeNode;
    s32 offset;
    s32 i = pHolder->mCount - 1;
    offset = i * 4;
    do {
        pList = pHolder->mpQueue;
        pFreeNode = pList->mpFreeNode;
        pEntry = *(TListNode**)((u8*)pHolder->mpEntries + offset);

        if (pFreeNode != NULL) {
            pList->mpFreeNode = pFreeNode->mpNext;
        }

        if (pFreeNode != NULL) {
            *pFreeNode->mpValue = (u32)pEntry;
            pFreeNode->mpNext = pList->mHead.mpNext;
            pFreeNode->mpPrev = &pList->mHead;

            if (pList->mHead.mpNext != NULL) {
                pList->mHead.mpNext->mpPrev = pFreeNode;
            }

            pList->mHead.mpNext = pFreeNode;
        }

        i--;
        offset -= 4;
    } while (i >= 0);

    s32 j = pObj->mCount - 1;
    do {
        fn_80224778(pObj->mpHolder->mpEntries[j]);
    } while (--j >= 0);
}

/**
 * @brief Refills the queue of the object from its array and releases the entries
 */
extern "C" void fn_8022CECC(Unk8022C5E8Obj* pObj) {
    Unk8022C5E8Holder* pHolder = pObj->mpHolder;
    {
        TListNodeList* pList = pHolder->mpList;

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->field_0x1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        TListNode* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->field_0x20 = 0;
        pList->field_0x24 = 0;
    }

    {
        TListNodeList* pList = pHolder->mpQueue;

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->field_0x1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        TListNode* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->field_0x20 = 0;
        pList->field_0x24 = 0;
    }

    TListNodeList* pList;
    TListNode* pEntry;
    TListNode* pFreeNode;
    s32 offset;
    s32 i = pHolder->mCount - 1;
    offset = i * 4;
    do {
        pList = pHolder->mpQueue;
        pFreeNode = pList->mpFreeNode;
        pEntry = *(TListNode**)((u8*)pHolder->mpEntries + offset);

        if (pFreeNode != NULL) {
            pList->mpFreeNode = pFreeNode->mpNext;
        }

        if (pFreeNode != NULL) {
            *pFreeNode->mpValue = (u32)pEntry;
            pFreeNode->mpNext = pList->mHead.mpNext;
            pFreeNode->mpPrev = &pList->mHead;

            if (pList->mHead.mpNext != NULL) {
                pList->mHead.mpNext->mpPrev = pFreeNode;
            }

            pList->mHead.mpNext = pFreeNode;
        }

        i--;
        offset -= 4;
    } while (i >= 0);

    s32 j = pObj->mCount - 1;
    do {
        fn_80224778(pObj->mpHolder->mpEntries[j]);
    } while (--j >= 0);
}

extern "C" void fn_8022E534(Unk8022E534* pObj, int chan) {
    int saved = pObj->mUnk428;
    pObj->mUnk428 = 0;

    int count = EGG::CoreControllerMgr::instance()
                    ->getNthController(chan)
                    ->getReadLength();
    while (--count >= 0) {
        nw4r::math::VEC3 accel = EGG::CoreControllerMgr::instance()
                                    ->getNthController(chan)
                                    ->getCoreStatus(count)
                                    ->getAccel();
        fn_8022E3F8(pObj, &accel);
    }

    int changed = 0;
    if (saved == 0 && pObj->mUnk428 != 0) {
        changed = 1;
    }
    pObj->mUnk42C = changed;

    if (changed != 0) {
        int i = 5;

        do {
            pObj->mValues[i] = 0.0f;
        } while (--i >= 0);

        Unk8022E534Point* pPoint = pObj->mpUnk404;

        for (;;) {
            Unk8022E534Point* pNext = pPoint + 1;
            if (pNext > &pObj->mPoints[127]) {
                pNext = &pObj->mPoints[0];
            }
            if (pNext == pObj->mpUnk404) {
                break;
            }

            f32 dx = pPoint->x - pNext->x;
            f32 dy = pPoint->y - pNext->y;
            f32 dist = nw4r::math::FSqrt(dx * dx + dy * dy);

            int j = 5;
            do {
                if (dist > pObj->mValues[j]) {
                    for (int k = 0; k < j; k++) {
                        pObj->mValues[k] = pObj->mValues[k + 1];
                    }
                    pObj->mValues[j] = dist;
                    break;
                }
            } while (--j >= 0);

            pPoint = pNext;
        }

        f32 sum = 0.0f;
        i = 5;
        do {
            sum += nw4r::math::FSqrt(pObj->mValues[i]);
        } while (--i >= 0);
        pObj->mUnk430 = sum / 6.0f;
    }
}

extern "C" int fn_801BE0FC(nw4r::math::VEC2* pOut,
                           const nw4r::math::VEC2* pIn);

/**
 * @brief Smooths one accelerometer sample and updates the swing estimate
 *
 * @param pObj Object
 * @param pAccel Accelerometer sample
 */
extern "C" void fn_8022E3F8(Unk8022E534* pObj, const nw4r::math::VEC3* pAccel) {
    pObj->mpUnk404->x = pAccel->x;
    pObj->mpUnk404->y = pAccel->y;
    pObj->mpUnk404++;
    if (pObj->mpUnk404 > &pObj->mPoints[127]) {
        pObj->mpUnk404 = pObj->mPoints;
    }

    pObj->mUnk410 = 0.015f * (pAccel->x - pObj->mUnk408);
    pObj->mUnk414 = 0.015f * (pAccel->y - pObj->mUnk40C);
    pObj->mUnk408 = pObj->mUnk408 + pObj->mUnk410;
    pObj->mUnk40C = pObj->mUnk40C + pObj->mUnk414;

    if (fn_801BE0FC((nw4r::math::VEC2*)&pObj->mUnk420,
                    (nw4r::math::VEC2*)&pObj->mUnk408) == 0) {
        pObj->mUnk420 = 0.0f;
        pObj->mUnk424 = -1.0f;
    }

    pObj->mUnk418 *= 0.98f;
    pObj->mUnk41C *= 0.98f;

    f32 dot = pObj->mUnk410 * pObj->mUnk420 + pObj->mUnk414 * pObj->mUnk424;

    if (dot >= 0.0f) {
        pObj->mUnk418 += dot;
    } else {
        pObj->mUnk41C -= dot;
        if (pObj->mUnk41C > pObj->mUnk418) {
            pObj->mUnk41C = pObj->mUnk418;
        }
    }

    if (pObj->mUnk41C > 0.15f) {
        pObj->mUnk428 = 1;
    }
}

/**
 * @brief Gives pTarget back to the pool
 *
 * @param pObj Object owning the pool
 * @param pTarget Entry
 */
extern "C" void fn_8022C5E8(Unk8022C708* pObj, Unk8022C708Obj* pTarget) {
    pTarget->mUnk1B0 = 0;
    fn_80220A60(((Unk804BF768*)lbl_804BF768)->mpUnk18, pTarget, NULL);
    pObj->mpArray->Release(pTarget);
}

/**
 * @brief Takes the head object of the ready list, or picks and recycles one
 *
 * @param pThis Object owning the two lists
 */
extern "C" void* fn_8022C708(Unk8022C708* pThis) {
    Unk8022C708Obj* pObj = pThis->mpArray->Acquire();

    if (pObj == NULL) {
        Unk8022C708Obj* pEntry;

        pThis->mpArray->mpActiveList->Rewind();

        while ((pEntry = pThis->mpArray->mpActiveList->Next()) != NULL) {
            if (pObj == NULL || (pEntry->mUnk1C4 == 4 && pEntry->mUnk1D8 < 0.1f &&
                                 pEntry->mUnk10 < pObj->mUnk10)) {
                pObj = pEntry;
            }
        }

        if (pObj == NULL) {
            return NULL;
        }

        fn_8022C5E8(pThis, pObj);
        pObj = pThis->mpArray->Acquire();
    }

    fn_80224778(pObj);
    pObj->mUnk1B0 = 1;
    return pObj;
}

/**
 * @brief Picks this update's duration bonus: 1 on count 10, 2 from count 15
 * (which restarts the count), else 0
 */
static inline s32 getRollMode(Unk803C4438* pThis) {
    if (lbl_804BDDF0->mUnk00 == 0) {
        if (pThis->mUnk28 <= 10) {
            if (pThis->mUnk28 < 10) {
                return 0;
            }
            return 1;
        }
        if (pThis->mUnk28 < 15) {
            return 0;
        }
        pThis->mUnk28 = 0;
        return 2;
    }
    return 0;
}

/**
 * @brief Advances one animation mode of this widget
 *
 * @param arg Mode: 0 updates, 1 counts the animation down, 2 restarts it
 */
extern "C" void fn_8022D590(void* pObj, s32 arg) {
    Unk803C4438* pThis = (Unk803C4438*)pObj;
    s32 mode;

    switch (arg) {
    case 0:
        pThis->mUnk10 = (s32)(80.0f * (1.0f - pThis->mUnk30)) + 70;
        mode = getRollMode(pThis);

        switch (mode) {
        case 1:
            pThis->mUnk2C = 1;
            pThis->mUnk10 += 100;
            break;
        case 2:
            pThis->mUnk2C = 1;
            pThis->mUnk10 += 40;
            break;
        }

        pThis->mUnk10 -= pThis->mUnk14;
        if (pThis->mUnk10 < 1) {
            pThis->mUnk10 = 1;
        }
        break;
    case 1:
        if (pThis->mUnk2C != 0) {
            if (*(u32*)((u8*)pThis->mpUnk04 + 0xC0) & 1) {
                RPSndAudioMgr* pSnd = RPSndAudioMgr::instance();
                if (pSnd->isFanfareDisabled()) {
                    const char* pLabel =
                        pSnd->getSoundArchive().GetSoundLabelString(0x31);
                    if (pLabel[7] == 'B' && pLabel[8] == 'G' &&
                        pLabel[9] == 'M') {
                        goto skipSe;
                    }
                }
                ((RPSndAudioMgrVt*)pSnd)->V44(
                    (u8*)pSnd->getSystemSeHandle(), (u32)0x31);
            }
        skipSe:
            pThis->mUnk2C = 0;
        }

        pThis->mUnk20 += lbl_804BDDF0->mUnk04;
        if (pThis->mUnk20 > 1.0f) {
            pThis->mUnk20 = 1.0f;
        }
        break;
    case 2:
        pThis->mUnk14 = 0;
        pThis->mUnk10 = 50;
        break;
    }

    pThis->mUnk0C = arg;
}

extern "C" f32 lbl_804A6078[];
extern "C" void* fn_8021CAB4(void* pObj);
extern "C" nw4r::math::VEC3* fn_8021CB54(void* pObj);

typedef void (Unk803C4438::*Unk8022DD0CCallback)();
extern "C" Unk8022DD0CCallback lbl_803C43F0[];

// 0x8022DD0C
extern "C" void fn_8022DD0C(Unk803C4438* pThis) {
    f32 ratio30 = getRatio(pThis->mUnk20, pThis->mUnk34, pThis->mUnk38);
    pThis->mUnk30 = ratio30 * (pThis->mUnk40 - pThis->mUnk3C) + pThis->mUnk3C;

    f32 ratio44 = getRatio(pThis->mUnk20, pThis->mUnk48, pThis->mUnk4C);
    pThis->mUnk44 = ratio44 * (pThis->mUnk54 - pThis->mUnk50) + pThis->mUnk50;

    f32 ratio58 = getRatio(pThis->mUnk20, pThis->mUnk5C, pThis->mUnk60);
    pThis->mUnk58 = ratio58 * (pThis->mUnk68 - pThis->mUnk64) + pThis->mUnk64;

    f32 ratio6C = getRatio(pThis->mUnk20, pThis->mUnk70, pThis->mUnk74);
    pThis->mUnk6C = ratio6C * (pThis->mUnk7C - pThis->mUnk78) + pThis->mUnk78;

    pThis->mUnk14++;
    (pThis->*lbl_803C43F0[pThis->mUnk0C])();
}

/**
 * @brief Interpolates the widget's segment positions from its progress
 */
extern "C" void fn_8022DF20(Unk803C4438* pThis) {
    pThis->mUnk20 *= 0.5f;

    f32 ratio30 = getRatio(pThis->mUnk20, pThis->mUnk34, pThis->mUnk38);
    pThis->mUnk30 = ratio30 * (pThis->mUnk40 - pThis->mUnk3C) + pThis->mUnk3C;

    f32 ratio44 = getRatio(pThis->mUnk20, pThis->mUnk48, pThis->mUnk4C);
    pThis->mUnk44 = ratio44 * (pThis->mUnk54 - pThis->mUnk50) + pThis->mUnk50;

    f32 ratio58 = getRatio(pThis->mUnk20, pThis->mUnk5C, pThis->mUnk60);
    pThis->mUnk58 = ratio58 * (pThis->mUnk68 - pThis->mUnk64) + pThis->mUnk64;

    f32 ratio6C = getRatio(pThis->mUnk20, pThis->mUnk70, pThis->mUnk74);
    pThis->mUnk6C = ratio6C * (pThis->mUnk7C - pThis->mUnk78) + pThis->mUnk78;
}

/**
 * @brief Wanders the widget's value at +0x24 and re-reads its sound object
 *
 * @param pThis Object
 */
// TODO(fork): 89.19% registers: all 68 instructions are the target's; the clamp's
// lo takes f2 where retail takes f6, and the constant load order differs.
extern "C" void fn_8022D814(Unk803C4438* pThis) {
    f32 min;
    f32 hi = (1.0f - 0.22f) * pThis->mUnk44 + 0.22f;
    f32 value = pThis->mUnk24;
    f32 lo = (0.075f - 0.22f) * pThis->mUnk44 + 0.22f;

    min = value - 0.15f;
    if (min < lo) {
        min = lo;
    }

    f32 max = value;
    max += 0.15f;
    if (max > hi) {
        max = hi;
    }

    f32 val = (max - min) * RPTnsRandom::getF32() + min;
    pThis->mUnk24 = val;

    if (fn_8021C4BC(pThis->mpUnk04, 0.6f * val) != 0) {
        fn_8022D590(pThis, 2);
        pThis->mUnk18 = 12.0f * pThis->mUnk24 + 7.0f;
    }
}

/**
 * @brief Resets the trail to the marker position and blends the head entry
 *
 * @param pThis Scene object
 */
extern "C" void fn_8022E998(Unk803C38F8* pThis) {
    pThis->mUnk300 = 1;

    TrailEntry* pEntry = pThis->mpTrail;
    nw4r::math::VEC3 vec = *(nw4r::math::VEC3*)pEntry;
    nw4r::math::VEC3 tmp;

    nw4r::math::VEC3Sub(&tmp, ((const nw4r::math::VEC3*)lbl_804A6078) + 4, &vec);
    nw4r::math::VEC3Scale(&tmp, &tmp, pThis->mpSound->mUnkB4);
    nw4r::math::VEC3Add(&tmp, &tmp, &vec);

    TrailEntry* pIter = &pThis->mTrail[31];
    do {
        pIter->x = tmp.x;
        pIter->y = tmp.y;
        pIter->z = tmp.z;
        pIter->w = 0.0f;
        pIter->state = 3;
    } while (--pIter >= pThis->mTrail);

    pThis->mTrail[31].x = ((const nw4r::math::VEC3*)lbl_804A6078)[5].x;
    pThis->mTrail[31].y = ((const nw4r::math::VEC3*)lbl_804A6078)[5].y;
    pThis->mTrail[31].z = ((const nw4r::math::VEC3*)lbl_804A6078)[5].z;
    pThis->mpTrail = pThis->mTrail;

    if (fn_8021CAD4(pThis->mpSound) != 0) {
        nw4r::math::VEC3* pVec =
            fn_8021CB54((RPTnsSndObject*)fn_8021CAB4(pThis->mpSound));

        tmp = ((const nw4r::math::VEC3*)lbl_804A6078)[5];
        if (pVec->x >= 0.0f) {
            tmp.x = 0.7f * (-54.625f - pVec->x) + pVec->x;
        } else {
            tmp.x = 0.7f * (54.625f - pVec->x) + pVec->x;
        }

        if (nw4r::math::FAbs(pVec->x) >= 40.0f) {
            f32 factor = (nw4r::math::FAbs(pVec->x) - 40.0f) / 20.0f;
            if (factor > 1.0f) {
                factor = 1.0f;
            }
            tmp.z += 60.0f * factor;
        }

        nw4r::math::VEC3Sub(&tmp, &tmp, &vec);
        nw4r::math::VEC3Scale(&tmp, &tmp, pThis->mpSound->mUnkB4);
        nw4r::math::VEC3Add((nw4r::math::VEC3*)&pThis->mTrail[31], &tmp, &vec);
    }
}
