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
extern "C" void fn_80222E98(void* pObj);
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
extern "C" const f32 lbl_804C2988;
extern "C" const f32 lbl_804C298C;
extern "C" const f32 lbl_804C2990;
extern "C" const f32 lbl_804C2994;
extern "C" const f32 lbl_804C2998;
extern "C" const f32 lbl_804C299C;

// Declarations of data defined in other units
extern "C" float lbl_804A6068[3];
extern void* lbl_803C4438[];
extern void* lbl_804BF768;

// Declarations of data defined in other units
extern void* lbl_803C43E4[];
extern "C" const f32 lbl_804C2914;
extern "C" const f32 lbl_804C2918;
extern "C" const f32 lbl_804C291C;
extern "C" const f32 lbl_804C2920;
extern "C" Unk802356E4At770* lbl_804BF770;

// Roll state and the constants fn_8022D950 uses
extern "C" u32 lbl_804BF678;
extern "C" u32 lbl_804BF67C;
extern "C" Unk803C4418Entry* lbl_804BDDF0;
extern "C" const f32 lbl_804C2928;
extern "C" const f32 lbl_804C2938;
extern "C" const f32 lbl_804C293C;
extern "C" const f32 lbl_804C2940;
extern "C" const f32 lbl_804C2944;
extern "C" const f32 lbl_804C2984;
extern "C" const f32 lbl_804C2948;
extern "C" const f32 lbl_804C294C;
extern "C" const f32 lbl_804C2950;
extern "C" const f32 lbl_804C2954;
extern "C" const f32 lbl_804C2958;
extern "C" const f32 lbl_804C295C;
extern "C" const f32 lbl_804C2960;
extern "C" const f32 lbl_804C2964;
extern "C" const f32 lbl_804C2968;
extern "C" const f32 lbl_804C296C;
extern "C" const f32 lbl_804C2970;
extern "C" const f32 lbl_804C2974;
extern "C" const f32 lbl_804C2978;
extern "C" const f32 lbl_804C297C;
extern "C" const f32 lbl_804C2980;
extern "C" const f32 lbl_804C1A20;

// Declarations of functions defined in other units (fn_8022D950's tail)
extern "C" void fn_8021D26C(void* p, void* pOut, const void* pIn);
extern "C" void fn_80224030(void* pObj, const Vec* pVec, void* pArg);
extern "C" void fn_802232F0(void* pObj, f32 value);

// Floats initialized by fn_8022E310
static const float kE310A = 1.0f;
static const float kE310B = 2.0f;
static const float kE310C = 3.0f;
static const float kE310D = 4.0f;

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
    lbl_804A6068[0] = 1.0f;
    lbl_804A6068[1] = 2.0f;
    lbl_804A6068[2] = 3.0f;
}

// TODO(fork): 97.66% registers: all 62 instructions and the frame match, and the
// slot kept across the inner call is a plain local; retail colours i, j, the two
// walking offsets and that slot as 27/28/29/30, this source as 27/29/30/27.
/**
 * @brief Calls every slot of the array, then pairs the active ones
 *
 * @param pObj Object
 */
extern "C" void fn_8022C4C8(Unk8022C4A4Loop* pObj) {
    Unk8022C708Obj* pSlot;
    s32 i;
    s32 j;

    i = pObj->mCount - 1;
    do {
        fn_80222E48(pObj->mpArray->mpEntries[i]);
    } while (--i >= 0);

    i = pObj->mCount - 1;
    do {
        pSlot = pObj->mpArray->mpEntries[i];
        if (pSlot->mUnk1B0 != 0 && pSlot->mUnk1C4 == 4) {
            j = i - 1;
            do {
                if (pObj->mpArray->mpEntries[j]->mUnk1B0 != 0 &&
                    pObj->mpArray->mpEntries[j]->mUnk1C4 == 4) {
                    fn_80222E98(pSlot);
                }
            } while (--j >= 0);
        }
    } while (--i >= 1);

    i = pObj->mCount - 1;
    do {
        fn_80222D6C(pObj->mpArray->mpEntries[i]);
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

    pObj->mUnk34 = kE310B;
    pObj->mUnk38 = kE310A;
    pObj->mUnk3C = kE310B;
    pObj->mUnk40 = kE310A;
    pObj->mUnk48 = kE310B;
    pObj->mUnk4C = kE310C;
    pObj->mUnk50 = kE310B;
    pObj->mUnk54 = kE310A;
    pObj->mUnk5C = kE310A;
    pObj->mUnk60 = kE310A;
    pObj->mUnk64 = kE310D;
    pObj->mUnk68 = kE310A;
    pObj->mUnk70 = kE310C;
    pObj->mUnk74 = kE310A;
    pObj->mUnk78 = kE310B;
    pObj->mUnk7C = kE310D;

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
    u32 seed = lbl_804BF678;
    u32 x = lbl_804BF67C;
    u32 y;
    u32 r;
    s32 v;
    u32 x2;
    u32 seed2;
    u32 y2;
    u32 r2;
    s32 v2;
    u32 seed4;
    u32 x4;
    u32 y4;
    u32 r4;
    s32 v4;
    f32 t2;
    f32 t4;
    seed = seed * 0x41C64E6D + 0x3039;
    lbl_804BF678 = seed;
    if ((x & 1) != 0) {
        x ^= 0x11020;
    }
    y = x >> 1;
    r = seed ^ y;
    lbl_804BF67C = y;
    v = (r >> 1) & 0x7FFF;
    pThis->mUnk08 = (f32)v / lbl_804C2928;

    f32 scale = pSnd->mUnkC / lbl_804C2960;
    if (scale > lbl_804C293C) {
        scale = lbl_804C293C;
    } else if (scale < lbl_804C2940) {
        scale = lbl_804C2940;
    }

    f32 roll = pThis->mUnk58 * (lbl_804BDDF0->mUnk0C - lbl_804BDDF0->mUnk08) +
               lbl_804BDDF0->mUnk08;

    x2 = lbl_804BF67C;
    seed2 = lbl_804BF678 * 0x41C64E6D + 0x3039;
    lbl_804BF678 = seed2;
    if ((x2 & 1) != 0) {
        x2 ^= 0x11020;
    }
    y2 = x2 >> 1;
    r2 = seed2 ^ y2;
    lbl_804BF67C = y2;
    v2 = (r2 >> 1) & 0x7FFF;
    t2 = (f32)v2 / lbl_804C2928;

    f32 pan;
    if (t2 <= lbl_804C2964) {
        u32 seed3 = lbl_804BF678 * 0x41C64E6D + 0x3039;
        lbl_804BF678 = seed3;
        u32 x3 = lbl_804BF67C;
        if ((x3 & 1) != 0) {
            x3 ^= 0x11020;
        }
        u32 y3 = x3 >> 1;
        u32 r3 = seed3 ^ y3;
        lbl_804BF67C = y3;

        if (((r3 >> 1) & 1) != 0) {
            pan = pThis->mUnk6C;
        } else {
            pan = -pThis->mUnk6C;
        }

        roll *= lbl_804C2968;
    } else {
        pan = lbl_804C2940;
    }

    f32 fDown = lbl_804C295C - pThis->mUnk1C;
    f32 fShare = fDown / lbl_804C295C;
    if (fShare < lbl_804C2940) {
        fShare = lbl_804C2940;
    } else if (fShare > lbl_804C293C) {
        fShare = lbl_804C293C;
    }
    f32 fHi = roll * fShare + pThis->mUnk1C;

    f32 fUp = pThis->mUnk1C + lbl_804C295C;
    f32 fShare2 = fUp / lbl_804C295C;
    if (fShare2 < lbl_804C2940) {
        fShare2 = lbl_804C2940;
    } else if (fShare2 > lbl_804C293C) {
        fShare2 = lbl_804C293C;
    }
    f32 fLo = pThis->mUnk1C - roll * fShare2;

    if (fHi > lbl_804C2940) {
        fHi = lbl_804C2940;
    }
    if (fLo < lbl_804C296C) {
        fLo = lbl_804C296C;
    }

    seed4 = lbl_804BF678 * 0x41C64E6D + 0x3039;
    lbl_804BF678 = seed4;
    x4 = lbl_804BF67C;
    if ((x4 & 1) != 0) {
        x4 ^= 0x11020;
    }
    y4 = x4 >> 1;
    r4 = seed4 ^ y4;
    lbl_804BF67C = y4;
    v4 = (r4 >> 1) & 0x7FFF;
    t4 = (f32)v4 / lbl_804C2928;

    f32 fRolled = (fHi - fLo) * t4 + fLo;
    pThis->mUnk1C = fRolled;
    f32 fAngle = fRolled * lbl_804C1A20;

    Vec vec;
    if (((Unk8022C4A4RollCtx*)((Unk8022C4A4Roll*)((Unk804BF768*)lbl_804BF768)
                 ->mpUnk24)
             ->mpUnk1A0)
            ->mUnkC == 0) {
        vec.x = -nw4r::math::SinFIdx(lbl_804C2970 * fAngle);
    } else {
        vec.x = nw4r::math::SinFIdx(lbl_804C2970 * fAngle);
    }
    f32 c = -nw4r::math::CosFIdx(lbl_804C2970 * fAngle);

    f32 fRange = lbl_804C2980 * scale + lbl_804C297C;

    vec.x = vec.x * fRange;
    vec.y = lbl_804C2978 * scale + lbl_804C2974;
    vec.z = c * fRange;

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
static inline f32 getRatio(f32 t, f32 start, f32 end) {
    f32 r;
    f32 range = end - start;

    if (lbl_804C2940 == range) {
        if (t > start) {
            r = lbl_804C293C;
        } else {
            r = lbl_804C2940;
        }
    } else {
        r = (t - start) / range;

        if (r >= lbl_804C293C) {
            r = lbl_804C293C;
        } else if (r < lbl_804C2940) {
            r = lbl_804C2940;
        }
    }

    return r;
}

// TODO(fork): 96.48% registers: all 128 instructions match in opcode and referent, only the FPR
// colouring differs (retail keeps start in f0 and the ratio in f5, ours start and ratio in f3).
// Swept in batch 1108: helper declaration order, helper parameter order, delta-first blend,
// named ratio and shift temps - every one equal or worse.
/**
 * @brief Initializes the animation ranges and blends the four tracked values
 */
extern "C" void fn_8022E110(Unk803C4438* pObj) {
    pObj->mUnk18 = lbl_804C2984;
    pObj->mUnk1C = lbl_804C2940;
    pObj->mUnk14 = 150;
    pObj->mUnk24 = lbl_804C2944;
    pObj->mUnk28 = 0;
    pObj->mUnk2C = 0;
    pObj->mUnk20 = lbl_804C2940;

    pObj->mUnk30 = pObj->mUnk3C + getRatio(pObj->mUnk20, pObj->mUnk34, pObj->mUnk38) * (pObj->mUnk40 - pObj->mUnk3C);
    pObj->mUnk44 = pObj->mUnk50 + getRatio(pObj->mUnk20, pObj->mUnk48, pObj->mUnk4C) * (pObj->mUnk54 - pObj->mUnk50);
    pObj->mUnk58 = pObj->mUnk64 + getRatio(pObj->mUnk20, pObj->mUnk5C, pObj->mUnk60) * (pObj->mUnk68 - pObj->mUnk64);
    pObj->mUnk6C = pObj->mUnk78 + getRatio(pObj->mUnk20, pObj->mUnk70, pObj->mUnk74) * (pObj->mUnk7C - pObj->mUnk78);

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

    pThis->mUnkC = lbl_804C2914;
    pThis->mUnk10 = lbl_804C2914 * lbl_804C2914;
    pThis->mUnk14 = lbl_804C2918;
    pThis->mUnk18 = lbl_804C2918 * lbl_804C2918;
    pThis->mUnk24 = 0;
    pThis->mUnk1C = lbl_804C291C * lbl_804C2914 / lbl_804C2920;
    pThis->mUnk20 = lbl_804C2920 / (lbl_804C291C * lbl_804C2914);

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

// TODO(fork): 98.02% registers: all 186 instructions are the target's; pObj and the
// sample counter land in r29/r30 the other way round, and the y/x sample loads swap.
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
        Unk8022E534Point* pEnd = &pObj->mPoints[127];

        for (;;) {
            Unk8022E534Point* pNext = pPoint + 1;
            if (pNext > pEnd) {
                pNext = &pObj->mPoints[0];
            }
            if (pNext == pObj->mpUnk404) {
                break;
            }

            f32 dy = pPoint->y - pNext->y;
            f32 dx = pPoint->x - pNext->x;
            f32 dist = nw4r::math::FSqrt(dy * dy + dx * dx);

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
        pObj->mUnk430 = sum / lbl_804C299C;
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

    pObj->mUnk410 = lbl_804C2988 * (pAccel->x - pObj->mUnk408);
    pObj->mUnk414 = lbl_804C2988 * (pAccel->y - pObj->mUnk40C);
    pObj->mUnk408 = pObj->mUnk408 + pObj->mUnk410;
    pObj->mUnk40C = pObj->mUnk40C + pObj->mUnk414;

    if (fn_801BE0FC((nw4r::math::VEC2*)&pObj->mUnk420,
                    (nw4r::math::VEC2*)&pObj->mUnk408) == 0) {
        pObj->mUnk420 = lbl_804C298C;
        pObj->mUnk424 = lbl_804C2990;
    }

    pObj->mUnk418 *= lbl_804C2994;
    pObj->mUnk41C *= lbl_804C2994;

    f32 dot = pObj->mUnk410 * pObj->mUnk420 + pObj->mUnk414 * pObj->mUnk424;

    if (dot >= lbl_804C298C) {
        pObj->mUnk418 += dot;
    } else {
        pObj->mUnk41C -= dot;
        if (pObj->mUnk41C > pObj->mUnk418) {
            pObj->mUnk41C = pObj->mUnk418;
        }
    }

    if (pObj->mUnk41C > lbl_804C2998) {
        pObj->mUnk428 = 1;
    }
}

/**
 * @brief Takes the node holding pTarget out of the list, and says whether it was there
 *
 * TODO(fork): retail has this body inlined; its flag comes back in a register.
 */
static inline int releaseNode(TListNodeList* pList, TListNode* pNode,
                             Unk8022C708Obj* pTarget) {
    while (pNode != NULL) {
        if ((Unk8022C708Obj*)*pNode->mpValue == pTarget) {
            if (pNode->mpNext != NULL) {
                pNode->mpNext->mpPrev = pNode->mpPrev;
            }
            if (pNode->mpPrev != NULL) {
                pNode->mpPrev->mpNext = pNode->mpNext;
            }
            if (pNode == (TListNode*)pList->field_0x24) {
                pList->field_0x24 = (u32)((TListNode*)pList->field_0x24)->mpNext;
            }
            pNode->mpNext = pList->mpFreeNode;
            pList->mpFreeNode = pNode;
            return 1;
        }
        pNode = pNode->mpNext;
    }

    return 0;
}

// TODO(fork): 98.96% registers: the loop is the file's releaseNode helper, whose inlined
// return value retail keeps in r3, but MWCC then numbers the three pointers r6, r5, r4
// where retail has pHolder r4, pList r5, pNode r6.
/**
 * @brief Hands pTarget back to the queue once its node is out of the list
 */
extern "C" void fn_8022C5E8(Unk8022C5E8Obj* pObj, Unk8022C708Obj* pTarget) {
    TListNode* pNode;
    TListNodeList* pList;
    Unk8022C5E8Holder* pHolder;
    TListNodeList* pQueue;
    TListNode* pFree;

    pTarget->mUnk1B0 = 0;
    fn_80220A60(((Unk804BF768*)lbl_804BF768)->mpUnk18, pTarget, NULL);

    pHolder = pObj->mpHolder;
    pList = pHolder->mpList;
    pNode = pList->mHead.mpNext;

    if (releaseNode(pList, pNode, pTarget)) {
        pQueue = pHolder->mpQueue;
        pFree = pQueue->mpFreeNode;

        if (pFree != NULL) {
            pQueue->mpFreeNode = pFree->mpNext;
        }
        if (pFree != NULL) {
            *pFree->mpValue = (u32)pTarget;
            pFree->mpNext = pQueue->mHead.mpNext;
            pFree->mpPrev = &pQueue->mHead;
            if (pQueue->mHead.mpNext != NULL) {
                pQueue->mHead.mpNext->mpPrev = pFree;
            }
            pQueue->mHead.mpNext = pFree;
        }
    }
}

// TODO(fork): 68.71% registers: frame 0x20 vs 0x10 and callee-saved allocation differ.
extern "C" void* fn_8022C708(Unk8022C708* pThis) {
    Unk8022C708Array* pArray = pThis->mpArray;
    TListNodeList* pListB = pArray->mpListB;
    TListNode* pNode = pListB->mHead.mpNext;
    u32 value = pNode != NULL ? *pNode->mpValue : 0;

    if (pNode != NULL) {
        if (pNode->mpNext != NULL) {
            pNode->mpNext->mpPrev = pNode->mpPrev;
        }
        if (pNode->mpPrev != NULL) {
            pNode->mpPrev->mpNext = pNode->mpNext;
        }
        if ((TListNode*)pListB->field_0x24 == pNode) {
            pListB->field_0x24 = (u32)pNode->mpNext;
        }
        pNode->mpNext = pListB->mpFreeNode;
        pListB->mpFreeNode = pNode;
    }

    if (value != 0) {
        TListNodeList* pListA = pArray->mpListA;
        TListNode* pNodeA = pListA->mHead.mpNext;

        if (pNodeA != NULL) {
            if (pNodeA->mpNext != NULL) {
                pNodeA->mpNext->mpPrev = pNodeA->mpPrev;
            }
            if (pNodeA->mpPrev != NULL) {
                pNodeA->mpPrev->mpNext = pNodeA->mpNext;
            }
            if ((TListNode*)pListA->field_0x24 == pNodeA) {
                pListA->field_0x24 = (u32)pNodeA->mpNext;
            }
        }

        if (pNodeA != NULL) {
            *pNodeA->mpValue = value;
            pNodeA->mpNext = pListA->mHead.mpNext;
            pNodeA->mpPrev = &pListA->mHead;
            if (pListA->mHead.mpNext != NULL) {
                pListA->mHead.mpNext->mpPrev = pNodeA;
            }
            pListA->mHead.mpNext = pNodeA;
        }
    }

    if (value != 0) {
        goto finish;
    }

    {
        TListNodeList* pListA = pArray->mpListA;
        Unk8022C708Obj* pBest = NULL;

        pListA->field_0x20 = 0;
        pListA->field_0x24 = (u32)pListA->mHead.mpNext;

        for (;;) {
            TListNode* pEntry = (TListNode*)pListA->field_0x24;
            Unk8022C708Obj* pObj;

            if (pEntry == NULL) {
                pObj = NULL;
            } else {
                pListA->field_0x20 = (u32)pEntry;
                pListA->field_0x24 = (u32)pEntry->mpNext;
                pObj = (Unk8022C708Obj*)*pEntry->mpValue;
            }

            if (pObj == NULL) {
                break;
            }

            if (pBest == NULL ||
                (pObj->mUnk1C4 == 4 && pObj->mUnk1D8 < 0.0f &&
                 pObj->mUnk10 < pBest->mUnk10)) {
                pBest = pObj;
            }
        }

        if (pBest == NULL) {
            return NULL;
        }

        pBest->mUnk1B0 = 0;
        fn_80220A60(pArray->mpUnk18, pBest, NULL);

        pNode = pListA->mHead.mpNext;
        while (pNode != NULL) {
            if ((Unk8022C708Obj*)*pNode->mpValue == pBest) {
                if (pNode->mpNext != NULL) {
                    pNode->mpNext->mpPrev = pNode->mpPrev;
                }
                if (pNode->mpPrev != NULL) {
                    pNode->mpPrev->mpNext = pNode->mpNext;
                }
                if ((TListNode*)pListA->field_0x24 == pNode) {
                    pListA->field_0x24 = (u32)pNode->mpNext;
                }
                pNode->mpNext = pListA->mpFreeNode;
                pListA->mpFreeNode = pNode;
                break;
            }
            pNode = pNode->mpNext;
        }

        if (pNode != NULL) {
            pListB = pArray->mpListB;
            TListNode* pFree = pListB->mpFreeNode;

            if (pFree != NULL) {
                pListB->mpFreeNode = pFree->mpNext;
            }
            if (pFree != NULL) {
                *pFree->mpValue = (u32)pBest;
                pFree->mpNext = pListB->mHead.mpNext;
                pFree->mpPrev = &pListB->mHead;
                if (pListB->mHead.mpNext != NULL) {
                    pListB->mHead.mpNext->mpPrev = pFree;
                }
                pListB->mHead.mpNext = pFree;
            }
        }

        pListB = pArray->mpListB;
        pNode = pListB->mHead.mpNext;
        value = pNode != NULL ? *pNode->mpValue : 0;

        if (pNode != NULL) {
            if (pNode->mpNext != NULL) {
                pNode->mpNext->mpPrev = pNode->mpPrev;
            }
            if (pNode->mpPrev != NULL) {
                pNode->mpPrev->mpNext = pNode->mpNext;
            }
            if ((TListNode*)pListB->field_0x24 == pNode) {
                pListB->field_0x24 = (u32)pNode->mpNext;
            }
            pNode->mpNext = pListB->mpFreeNode;
            pListB->mpFreeNode = pNode;
        }

        if (value != 0) {
            pListA = pArray->mpListA;
            TListNode* pFree = pListA->mpFreeNode;

            if (pFree != NULL) {
                pListA->mpFreeNode = pFree->mpNext;
            }
            if (pFree != NULL) {
                *pFree->mpValue = value;
                pFree->mpNext = pListA->mHead.mpNext;
                pFree->mpPrev = &pListA->mHead;
                if (pListA->mHead.mpNext != NULL) {
                    pListA->mHead.mpNext->mpPrev = pFree;
                }
                pListA->mHead.mpNext = pFree;
            }
        }
    }

finish:
    fn_80224778((void*)value);
    ((Unk8022C708Obj*)value)->mUnk1B0 = 1;
    return (void*)value;
}

// TODO(fork): 86.44% registers: the mode selection is branch-folded where retail
// keeps compare branches, and the FPR colouring of the countdown differs.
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
        pThis->mUnk10 = (s32)(lbl_804C2938 * (lbl_804C293C - pThis->mUnk30)) + 70;
        mode = 0;

        if (lbl_804BDDF0->mUnk00 == 0) {
            if (pThis->mUnk28 > 10) {
                if (pThis->mUnk28 >= 15) {
                    pThis->mUnk28 = 0;
                    mode = 2;
                }
            } else if (pThis->mUnk28 == 10) {
                mode = 1;
            }
        }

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
            RPSndAudioMgr* pSnd = RPSndAudioMgr::instance();

            if (*(u32*)((u8*)pThis->mpUnk04 + 0xC0) & 1) {
                bool isBgm = false;

                if (!pSnd->isFanfareDisabled()) {
                    const char* pLabel =
                        pSnd->getSoundArchive().GetSoundLabelString(0x31);
                    isBgm = pLabel[7] == 'B' && pLabel[8] == 'G' &&
                            pLabel[9] == 'M';
                }

                if (!isBgm) {
                    ((RPSndAudioMgrVt*)pSnd)->V44(
                        (u8*)pSnd->getSystemSeHandle(), (u32)0x31);
                }
            }

            pThis->mUnk2C = 0;
        }

        pThis->mUnk20 += lbl_804BDDF0->mUnk04;
        if (pThis->mUnk20 > lbl_804C293C) {
            pThis->mUnk20 = lbl_804C293C;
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

/**
 * @brief Normalises a value inside a range and clamps it to [0, 1]
 *
 * @param value Value to normalise
 * @param low Low end of the range
 * @param high High end of the range
 * @return Normalised value
 */
static inline f32 CalcRollRatio(f32 value, f32 low, f32 high) {
    f32 ratio;
    f32 range = high - low;

    if (lbl_804C2940 == range) {
        if (value > low) {
            ratio = lbl_804C293C;
        } else {
            ratio = lbl_804C2940;
        }
    } else {
        ratio = (value - low) / range;

        if (ratio >= lbl_804C293C) {
            ratio = lbl_804C293C;
        } else if (ratio < lbl_804C2940) {
            ratio = lbl_804C2940;
        }
    }

    return ratio;
}

// TODO(fork): 96.62% registers: all 133 instructions are the target's; only the
// FPR colouring of the clamp's operands differs.
// 0x8022DD0C
extern "C" void fn_8022DD0C(Unk803C4438* pThis) {
    f32 ratio = CalcRollRatio(pThis->mUnk20, pThis->mUnk34, pThis->mUnk38);
    pThis->mUnk30 = pThis->mUnk3C + ratio * (pThis->mUnk40 - pThis->mUnk3C);

    ratio = CalcRollRatio(pThis->mUnk20, pThis->mUnk48, pThis->mUnk4C);
    pThis->mUnk44 = pThis->mUnk50 + ratio * (pThis->mUnk54 - pThis->mUnk50);

    ratio = CalcRollRatio(pThis->mUnk20, pThis->mUnk5C, pThis->mUnk60);
    pThis->mUnk58 = pThis->mUnk64 + ratio * (pThis->mUnk68 - pThis->mUnk64);

    ratio = CalcRollRatio(pThis->mUnk20, pThis->mUnk70, pThis->mUnk74);
    pThis->mUnk6C = pThis->mUnk78 + ratio * (pThis->mUnk7C - pThis->mUnk78);

    pThis->mUnk14++;
    (pThis->*lbl_803C43F0[pThis->mUnk0C])();
}

/**
 * @brief Interpolates the widget's segment positions from its progress
 */
// TODO(fork): 95.92% registers: all 120 instructions are the target's; only the
// FPR colouring of the clamp's operands differs.
extern "C" void fn_8022DF20(Unk803C4438* pThis) {
    pThis->mUnk20 *= 0.5f;

    f32 ratio = CalcRollRatio(pThis->mUnk20, pThis->mUnk34, pThis->mUnk38);
    pThis->mUnk30 = pThis->mUnk3C + ratio * (pThis->mUnk40 - pThis->mUnk3C);

    ratio = CalcRollRatio(pThis->mUnk20, pThis->mUnk48, pThis->mUnk4C);
    pThis->mUnk44 = pThis->mUnk50 + ratio * (pThis->mUnk54 - pThis->mUnk50);

    ratio = CalcRollRatio(pThis->mUnk20, pThis->mUnk5C, pThis->mUnk60);
    pThis->mUnk58 = pThis->mUnk64 + ratio * (pThis->mUnk68 - pThis->mUnk64);

    ratio = CalcRollRatio(pThis->mUnk20, pThis->mUnk70, pThis->mUnk74);
    pThis->mUnk6C = pThis->mUnk78 + ratio * (pThis->mUnk7C - pThis->mUnk78);
}

/**
 * @brief Wanders the widget's value at +0x24 and re-reads its sound object
 *
 * @param pThis Object
 */
// TODO(fork): 89.19% registers: all 68 instructions are the target's; the clamp's
// lo takes f2 where retail takes f6, and the constant load order differs.
extern "C" void fn_8022D814(Unk803C4438* pThis) {
    f32 unk44 = pThis->mUnk44;
    f32 unk24 = pThis->mUnk24;

    f32 lo = lbl_804C294C * unk44 + lbl_804C2944;
    f32 hi = lbl_804C2948 * unk44 + lbl_804C2944;

    f32 min = unk24 - lbl_804C2950;
    if (min < lo) {
        min = lo;
    }

    f32 max = unk24 + lbl_804C2950;
    if (max > hi) {
        max = hi;
    }

    u32 seed = lbl_804BF678;
    u32 x = lbl_804BF67C;

    seed = seed * 0x41C64E6D + 0x3039;
    lbl_804BF678 = seed;
    if ((x & 1) != 0) {
        x ^= 0x11020;
    }
    u32 y = x >> 1;
    lbl_804BF67C = y;
    s32 v = (s32)((seed ^ y) >> 1) & 0x7FFF;

    f32 t = (f32)v / lbl_804C2928;
    f32 val = min + (max - min) * t;
    pThis->mUnk24 = val;

    if (fn_8021C4BC(pThis->mpUnk04, lbl_804C2954 * val) != 0) {
        fn_8022D590(pThis, 2);
        pThis->mUnk18 = lbl_804C295C * pThis->mUnk24 + lbl_804C2958;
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
