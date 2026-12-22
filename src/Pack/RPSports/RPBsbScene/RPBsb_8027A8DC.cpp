#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsbResults.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

#include <revolution/MTX/vec.h>

#include <Pack/RPSystem.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80272A5C.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8027A8DC.h>
#include <Pack/RPUtility/RPUtlObject.h>

// Called from the adjustor thunks, never inlined there
struct Unk8027A8DC;
extern "C" void fn_8027AAE0(Unk8027A8DC* pObj) DECOMP_DONT_INLINE;
extern "C" s32 fn_8027AB24(Unk8027A8DC* pObj) DECOMP_DONT_INLINE;
extern "C" s32 fn_8027AB94(Unk8027A8DC* pObj) DECOMP_DONT_INLINE;
extern "C" s32 fn_8027ACB0(Unk8027A8DC* pObj) DECOMP_DONT_INLINE;
extern "C" void fn_8027ACE0(Unk8027A8DC* pObj) DECOMP_DONT_INLINE;
extern "C" void fn_8027AD74(Unk8027A8DC* pObj) DECOMP_DONT_INLINE;
extern "C" void fn_8027B26C() DECOMP_DONT_INLINE;

// Declarations of data defined in other units
extern "C" u8 lbl_804A4830[];
extern "C" s32 lbl_804BDC0C;
extern "C" u8 lbl_804BF615;

extern RPBsbInputMode* lbl_804BF708;

// Declarations of functions defined in other units
extern "C" void fn_801BFD20(void* pNode);
extern "C" void fn_801C48F4(void* pObj, void* pNode);
extern "C" void fn_801C4914(void* pObj);
extern "C" void fn_80260084(MotionObj* pObj);

extern "C" void fn_802600D8(MotionObj* pObj);
extern "C" void fn_801EE838(void* pObj);
extern "C" void fn_801E746C(void* pObj, u16 value);
extern "C" void fn_801E7440(void* pObj);


// Declarations of data defined in other units
nw4r::math::VEC3 lbl_804A8708;
extern void* lbl_804BF740;
extern RPUtlObjectData* lbl_804BF694;

extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 elemSize, u32 count);
extern "C" s32 fn_801F93C4(void* pLayout, s32 index);
extern "C" void fn_80260150(void* pObj);
extern "C" void fn_80260110(void* pObj);
extern "C" void* fn_80258134(void* pObj);
extern "C" void* fn_8025291C(void* pObj);
extern "C" void* fn_8026FF28(void* pObj);
extern "C" void* fn_80281424(void* pObj);
extern "C" void* fn_80283210(void* pObj);

/**
 * @brief Sets up this unit's objects
 *
 * @param pObj Object to set up
 */
extern "C" void fn_8027AD74(Unk8027A8DC* pObj) {
    pObj->mp8C->unk20();
    pObj->mp88->unk1C();

    pObj->mp90 = new RPUtlDohGraphSun(2);
    pObj->mp90->LoadResource();
    pObj->mp90->GetNode(0)->mViewNo = 2;

    Vec out;
    Vec vec;
    vec.x = 1200.0f;
    vec.y = 1800.0f;
    vec.z = 1700.0f;
    PSVECNormalize(&vec, &out);
}

/**
 * @brief Resets this unit's objects
 *
 * @param pObj Object to reset
 */
extern "C" void fn_8027ACE0(Unk8027A8DC* pObj) {
    pObj->mp8C->unk24();
    pObj->mp88->unk20();
    pObj->mp90->Reset();

    for (int i = 0; i < 2; i++) {
        fn_802600D8(&pObj->mp84[i]);
    }

    fn_801C4914(pObj);
}

/**
 * @brief Calls a virtual function of the object itself
 *
 * @param pObj Object to use
 * @return Always 0
 */
extern "C" s32 fn_8027ACB0(Unk8027A8DC* pObj) {
    pObj->unk0C();
    return 0;
}

/**
 * @brief Dispatches controller input to this unit's objects
 *
 * @param pObj Object to update
 * @return Always 0
 */
extern "C" s32 fn_8027AB94(Unk8027A8DC* pObj) {
    u8 controller = lbl_804BF615;

    if (controller == lbl_804A4830[0x10] || controller == lbl_804A4830[0x11]) {
        switch (lbl_804BDC0C) {
        case 1:
            pObj->mp88->unk2C();
            break;
        case 2:
            pObj->mp88->unk30();
            break;
        case 3:
            if (controller == lbl_804A4830[0x11]) {
                pObj->mp8C->unk30();
            }
            break;
        case 6:
            pObj->mp88->unk34();
            break;
        case 7:
            pObj->mp88->unk38();
            break;
        case 9:
            pObj->mp88->unk3C();
            break;
        }
    }

    pObj->mp90->DrawDone();
    return 0;
}

/**
 * @brief Checks the controller and starts the sound of this scene
 *
 * @param pObj Object to update
 * @return Always 0
 */
extern "C" s32 fn_8027AB24(Unk8027A8DC* pObj) {
    u8 controller = lbl_804BF615;

    if (controller != lbl_804A4830[0x12] &&
        (controller == lbl_804A4830[0x10] ||
         controller == lbl_804A4830[0x11]) &&
        lbl_804BDC0C == 6) {
        pObj->mp88->unk44();
    }

    return 0;
}

/**
 * @brief Hides this unit's objects
 *
 * @param pObj Object to hide
 */
extern "C" void fn_8027AAE0(Unk8027A8DC* pObj) {
    pObj->mp88->unk48();
    fn_801BFD20(&pObj->mNode);
}

/**
 * @brief Passes the node at 0x40 to another function
 *
 * @param pObj Object to pass
 */
extern "C" void fn_8027AAD8(Unk8027A8DC* pObj) {
    fn_801C48F4(pObj, (u8*)pObj + 0x40);
}

/**
 * @brief Unused
 */
extern "C" void fn_8027AAD4() {}

/**
 * @brief Updates this unit's objects
 *
 * @param pObj Object to update
 */
extern "C" void fn_8027A9E8(Unk8027A8DC* pObj) {
    f32 value = pObj->mUnk80;

    for (int i = 0, offset = 0; i < 2; i++, offset += 0x10) {
        fn_80260084((MotionObj*)((u8*)pObj->mp84 + offset));
    }

    s32 result = pObj->mp88->unk24(value);
    pObj->mp8C->unk28();

    if (result != 0) {
        fn_801C48F4(pObj, (u8*)pObj + 0x60);
    }

    pObj->mp88->unk28();
    pObj->mp8C->unk2C();
    pObj->mp90->Calc(lbl_804A8708);
}

/**
 * @brief Advances this scene's state machine
 *
 * @param pObj Object to update
 */
extern "C" void fn_8027A93C(Unk8027A8DC* pObj) {
    RPBsbInputMode* pSys = lbl_804BF708;
    switch (pSys->mMode) {
    case 2:
        RPSysSceneCreator::instance()->changeSceneAfterFade(8, false);
        break;
    case 0:
        pObj->mp88->unk50();
        fn_801EE838(lbl_804BF730);
        break;
    case 1: {
        u32 value = pObj->mp88->unk4C();
        fn_801E746C(pSys, (u16)value);
        fn_801E7440(pSys);
        break;
    }
    }
}

/**
 * @brief Releases this unit's objects
 *
 * @param pObj Object to release
 */
extern "C" void fn_8027A8DC(Unk8027A8DC* pObj) {
    pObj->mp88->unk28();
    pObj->mp8C->unk2C();
    pObj->mp90->Calc(lbl_804A8708);
}

/**
 * @brief Object of this unit that extends the node
 *
 * TODO(fork): placeholder name, taken from the destructor's address.
 */
class Unk8027AFC4 : public Unk801C4994, public Unk803C17F8 {
public:
    virtual ~Unk8027AFC4(); // at 0x8
};

/**
 * @brief Destructor
 */
Unk8027AFC4::~Unk8027AFC4() {}

//! Pointer to a virtual function of the scene object
typedef void (Unk8027A8DC::*Unk8027A8DCPmf)();

// fabricated: bundles the two member function pointers one callback block gets
struct Unk8027A8DCCallbackPair {
    Unk8027A8DCPmf mpUpdate;
    Unk8027A8DCPmf mpCallback;
};

extern "C" Unk8027A8DCPmf __ptmf_null;
extern "C" u8 lbl_803C6AA0[];
extern "C" u8 lbl_803C6B0C[];
extern "C" void fn_801C4994(void* pObj);
extern "C" void fn_801BFE4C(void* pObj);

/**
 * @brief Constructs the scene object and its two callback blocks
 *
 * @param pObj Object to construct
 */
// TODO(fork): 91.98% scheduling: the callback pmf spills and the saved registers are laid out
// differently (retail keeps one pmf word in r28); the stores themselves agree.
extern "C" void fn_8027B020(Unk8027A8DC* pObj) {
    fn_801C4994(pObj);
    fn_801BFE4C(&pObj->mNode);

    // RULE-EXCEPTION: R4, the vtable pointers are the compiler's implicit members
    *(void**)((u8*)pObj + 0x28) = lbl_803C6AA0;
    *(void**)((u8*)pObj + 0x2C) = lbl_803C6AA0 + 0x18;

    Unk8027B20C* pCallback0 = &pObj->mCallback0;
    Unk8027B20C* pCallback1 = &pObj->mCallback1;

    pCallback0->mpVTable = lbl_803C6B0C;
    pCallback0->mpObj = NULL;
    pCallback0->mpCallback = __ptmf_null;
    pCallback0->mpUpdate = __ptmf_null;

    pCallback1->mpVTable = lbl_803C6B0C;
    pCallback1->mpObj = NULL;
    pCallback1->mpCallback = __ptmf_null;
    pCallback1->mpUpdate = __ptmf_null;

    pObj->mUnk80 = 1.0f;
    pObj->mp84 = NULL;
    pObj->mp88 = NULL;
    pObj->mp8C = NULL;
    pObj->mp90 = NULL;

    {
        Unk8027A8DCCallbackPair pair;
        pair.mpUpdate = &Unk8027A8DC::unk60;
        pair.mpCallback = &Unk8027A8DC::unk5C;
        pCallback0->mpObj = pObj;
        pCallback0->mpCallback = pair.mpCallback;
        pCallback0->mpUpdate = pair.mpUpdate;
    }
    {
        Unk8027A8DCCallbackPair pair;
        pair.mpUpdate = &Unk8027A8DC::unk68;
        pair.mpCallback = &Unk8027A8DC::unk64;
        pCallback1->mpObj = pObj;
        pCallback1->mpCallback = pair.mpCallback;
        pCallback1->mpUpdate = pair.mpUpdate;
    }
}

/**
 * @brief Builds one of the game objects this scene drives
 *
 * The four game objects have their own classes (Unk8024F1FCGame in
 * RPBsb_8024F1FC.h, Unk803C6148 in RPBsb_8026D800.h, the range board of
 * RPBsbRangeBoard.h and Unk803C6FF0 in RPBsbRangeBoardData.h); the scene
 * reaches them through the slots and members their tables share, declared by
 * Unk8027A8DCGame. Each helper is the constructor fn_XXXXXXXX of one of them,
 * which no decompiled unit owns yet, called after operator new as the
 * constructor would be.
 */
static inline Unk8027A8DCController* New80258134() {
    Unk8027A8DCController* pObj = (Unk8027A8DCController*)::operator new(0x84);
    if (pObj != NULL) {
        pObj = (Unk8027A8DCController*)fn_80258134(pObj);
    }
    return pObj;
}

//! The 0x2C0-byte game object of game mode 0 (Unk8024F1FCGame)
static inline Unk8027A8DCGame* New8025291C() {
    Unk8027A8DCGame* pObj = (Unk8027A8DCGame*)::operator new(0x2C0);
    if (pObj != NULL) {
        pObj = (Unk8027A8DCGame*)fn_8025291C(pObj);
    }
    return pObj;
}

//! The 0x238-byte game object of game mode 1 (Unk803C6148)
static inline Unk8027A8DCGame* New8026FF28() {
    Unk8027A8DCGame* pObj = (Unk8027A8DCGame*)::operator new(0x238);
    if (pObj != NULL) {
        pObj = (Unk8027A8DCGame*)fn_8026FF28(pObj);
    }
    return pObj;
}

//! The 0x1E8-byte game object of game mode 2 (the range board)
static inline Unk8027A8DCGame* New80281424() {
    Unk8027A8DCGame* pObj = (Unk8027A8DCGame*)::operator new(0x1E8);
    if (pObj != NULL) {
        pObj = (Unk8027A8DCGame*)fn_80281424(pObj);
    }
    return pObj;
}

//! The 0x290-byte game object of game mode 3 (Unk803C6FF0)
static inline Unk8027A8DCGame* New80283210() {
    Unk8027A8DCGame* pObj = (Unk8027A8DCGame*)::operator new(0x290);
    if (pObj != NULL) {
        pObj = (Unk8027A8DCGame*)fn_80283210(pObj);
    }
    return pObj;
}

/**
 * @brief Builds the scene object from the given argument
 *
 * @param pThis Object to build
 * @param pArg Argument (the input object of the scene)
 */
extern "C" void fn_8027AE18(Unk8027A8DC* pThis, RPBsbTimer* pArg) {
    pThis->mp84 = (MotionObj*)__construct_new_array(new u8[0x30],
                                                    (void*)fn_80260150,
                                                    (void*)fn_80260110,
                                                    sizeof(MotionObj), 2);

    for (s32 i = 0; i < 2; i++) {
        pThis->mp84[i].mChannel = fn_801F93C4(lbl_804BF740, i);
    }

    pThis->mp8C = New80258134();
    pThis->mp8C->unk10();

    pArg->mpUnk04 = pThis->mp84;
    pArg->mpUnk00 = pThis->mp8C;

    switch (pArg->mUnk10) {
    case 0:
        pThis->mp88 = New8025291C();
        break;
    case 1:
        pThis->mp88 = New8026FF28();
        break;
    case 2:
        pThis->mp88 = New80281424();
        break;
    case 3:
        pThis->mp88 = New80283210();
        break;
    default:
        pThis->mp88 = New8026FF28();
        break;
    }

    pThis->mp88->unk18(pArg);
    pThis->mp88->mpUnk140 = lbl_804BF694;
}

/**
 * @brief Initializes the object's terrain vectors
 */
extern "C" void fn_8027B270() {
    lbl_804A8708.x = 1200.0f;
    lbl_804A8708.y = 1800.0f;
    lbl_804A8708.z = 1700.0f;
}

/**
 * @brief Runs the first member function pointer
 */
extern "C" void fn_8027B20C(Unk8027B20C* pObj) {
    (pObj->mpObj->*pObj->mpCallback)();
}

/**
 * @brief Runs the second member function pointer
 */
extern "C" void fn_8027B23C(Unk8027B20C* pObj) {
    (pObj->mpObj->*pObj->mpUpdate)();
}

/**
 * @brief Clears the object's handles
 */
extern "C" void fn_8027B2D4(Unk8027B300* pObj) {
    pObj->mpAnm0->mFrameCtrl.mIsEnabled = 0;
    pObj->mpAnm1->mFrameCtrl.mIsEnabled = 0;
    pObj->mpAnm2->mFrameCtrl.mIsEnabled = 0;
    pObj->mpAnm3->mFrameCtrl.mIsEnabled = 0;
    pObj->mInitialized = 0;
}

/**
 * @brief Deleting destructor
 */
extern "C" void* fn_8027B1CC(Unk8027B20C* pObj, int flags) {
    if (pObj != NULL && flags > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Unused
 */
extern "C" void fn_8027B26C() {}

// Adjustor thunks into the virtual table of the object at -0x2C
extern "C" void fn_8027B294(u8* pObj) { fn_8027AAE0((Unk8027A8DC*)(pObj - 0x2C)); }
extern "C" void fn_8027B29C(u8* pObj) { fn_8027AB24((Unk8027A8DC*)(pObj - 0x2C)); }
extern "C" void fn_8027B2A4(u8* pObj) { fn_8027AB94((Unk8027A8DC*)(pObj - 0x2C)); }
extern "C" void fn_8027B2AC(u8* pObj) { fn_8027ACB0((Unk8027A8DC*)(pObj - 0x2C)); }
extern "C" void fn_8027B2B4(u8* pObj) { fn_8027ACE0((Unk8027A8DC*)(pObj - 0x2C)); }
extern "C" void fn_8027B2BC(u8* pObj) { fn_8027AD74((Unk8027A8DC*)(pObj - 0x2C)); }
extern "C" void fn_8027B2C4(u8* pObj) {
    void (*fn)(u8*) = (void (*)(u8*))fn_8027B26C;
    fn(pObj - 0x2C);
}
