#include <types.h>

#include <nw4r/math.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80272A5C.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPUtility/RPUtlVec3.h>
#include <Pack/RPUtility/RPUtlObject.h>

class RPBsbObject;

typedef void (RPBsbObject::*RPBsbCallback)();

/**
 * @brief Object that owns a target and three of its member function pointers
 *
 * Metrowerks stores a member function pointer in twelve bytes, so the three of
 * them follow each other from 0x8 with no padding between them.
 */
class RPBsbObject {
public:
    char unk00[0x4];       // at 0x0
    RPBsbObject* mOwner;   // at 0x4
    RPBsbCallback mCall0;  // at 0x8
    RPBsbCallback mCall1;  // at 0x14
    RPBsbCallback mCall2;  // at 0x20
};

class Unk8026F108;

typedef void (Unk8026F108::*Unk80278CC0Callback)();

/**
 * @brief One of the sequence object's states (0x20 bytes)
 *
 * The table at 0x0 is the state's dispatch table, the owner at 0x4 the object
 * that runs it, and the two callbacks at 0x8 and 0x14 its actions.
 *
 * TODO(fork): placeholder name; the table entries are still unnamed.
 */
struct Unk80278CC0State {
    void* mpVtbl;                  // at 0x0
    Unk8026F108* mpOwner;          // at 0x4
    Unk80278CC0Callback mpCallback; // at 0x8
    Unk80278CC0Callback mpUpdate;   // at 0x14
};

/**
 * @brief The two callbacks one state gets, as the table at 0x74 holds them
 */
struct Unk80278CC0CallbackPair {
    Unk80278CC0Callback mpUpdate;   // at 0x0
    Unk80278CC0Callback mpCallback; // at 0xC
};

// Extern Functions
extern "C" void fn_801C4994(void* pObj);
extern "C" void fn_801BFE4C(void* pObj);
extern "C" u8 lbl_803C68E8[];
extern "C" u8 lbl_803C69B0[];
extern "C" u8 lbl_803C1A4C[];
extern "C" f32 lbl_804BE4FC;
extern "C" u8 jumptable_803C6720[];
extern "C" Unk80278CC0Callback __ptmf_null;
extern "C" u8 lbl_804A7D00[];
extern "C" void fn_8027895C(u8* p);
extern "C" void fn_80278964(u8* p);
extern "C" void fn_8027896C(u8* p);
extern "C" void fn_80278C98(u8* p);
extern "C" void fn_80278CB8(u8* p);
extern "C" void fn_80278CBC(u8* p);
extern "C" void* fn_801F9390(void* pMgr, int index);
extern "C" s32 fn_801F8470(void* pPad);
extern "C" s32 fn_801F8494(void* pPad);
extern "C" s32 fn_801F9410(void* pMgr);
extern "C" RPBsbInputMode* lbl_804BF708;
extern "C" void* lbl_804BF740;

/**
 * @brief The sequence object (Unk8026F108) as the class that destroys its shots
 *
 * TODO(fork): placeholder name; merge with Unk8026F108 when that is a class.
 */
class Unk80278CC0 : public Unk801C4994, public Unk803C17F8 {
public:
    virtual ~Unk80278CC0(); // at 0x8

    char unk40[0x31C - 0x40]; // at 0x40
    Unk8026E440 mUnk31C;      // at 0x31C
    Unk8026E440 mUnk354;      // at 0x354
};

/**
 * @brief Destructor
 */
Unk80278CC0::~Unk80278CC0() {}

/**
 * @brief Constructs the sequence object at the scene object's 0x108
 *
 * TODO(fork): 72.79% scheduling: the prologue keeps fewer callee-saved
 * registers than retail's, and the member init below still uses offsets.
 */
extern "C" void fn_80278D34(u8* pThis, void* arg1, nw4r::math::VEC3* pVec, void* arg3) {
    Unk80278CC0State* pStates;
    Unk80278CC0CallbackPair* pPairs;
    f32 x, y, z;

    fn_801C4994(pThis);
    fn_801BFE4C(pThis + 0x2C);
    *(u8**)(pThis + 0x28) = lbl_803C68E8;
    *(u8**)(pThis + 0x2C) = lbl_803C68E8 + 0x18;

    pStates = (Unk80278CC0State*)(pThis + 0x40);
// BEGIN fn_80278D34
    pStates[0].mpVtbl = lbl_803C69B0;
    pStates[0].mpOwner = NULL;
    pStates[0].mpCallback = __ptmf_null;
    pStates[0].mpUpdate = __ptmf_null;
    pStates[1].mpVtbl = lbl_803C69B0;
    pStates[1].mpOwner = NULL;
    pStates[1].mpCallback = __ptmf_null;
    pStates[1].mpUpdate = __ptmf_null;
    pStates[2].mpVtbl = lbl_803C69B0;
    pStates[2].mpOwner = NULL;
    pStates[2].mpCallback = __ptmf_null;
    pStates[2].mpUpdate = __ptmf_null;
    pStates[3].mpVtbl = lbl_803C69B0;
    pStates[3].mpOwner = NULL;
    pStates[3].mpCallback = __ptmf_null;
    pStates[3].mpUpdate = __ptmf_null;
    pStates[4].mpVtbl = lbl_803C69B0;
    pStates[4].mpOwner = NULL;
    pStates[4].mpCallback = __ptmf_null;
    pStates[4].mpUpdate = __ptmf_null;
    pStates[5].mpVtbl = lbl_803C69B0;
    pStates[5].mpOwner = NULL;
    pStates[5].mpCallback = __ptmf_null;
    pStates[5].mpUpdate = __ptmf_null;
    pStates[6].mpVtbl = lbl_803C69B0;
    pStates[6].mpOwner = NULL;
    pStates[6].mpCallback = __ptmf_null;
    pStates[6].mpUpdate = __ptmf_null;
    pStates[7].mpVtbl = lbl_803C69B0;
    pStates[7].mpOwner = NULL;
    pStates[7].mpCallback = __ptmf_null;
    pStates[7].mpUpdate = __ptmf_null;
    pStates[8].mpVtbl = lbl_803C69B0;
    pStates[8].mpOwner = NULL;
    pStates[8].mpCallback = __ptmf_null;
    pStates[8].mpUpdate = __ptmf_null;
    pStates[9].mpVtbl = lbl_803C69B0;
    pStates[9].mpOwner = NULL;
    pStates[9].mpCallback = __ptmf_null;
    pStates[9].mpUpdate = __ptmf_null;
    pStates[10].mpVtbl = lbl_803C69B0;
    pStates[10].mpOwner = NULL;
    pStates[10].mpCallback = __ptmf_null;
    pStates[10].mpUpdate = __ptmf_null;
    pStates[11].mpVtbl = lbl_803C69B0;
    pStates[11].mpOwner = NULL;
    pStates[11].mpCallback = __ptmf_null;
    pStates[11].mpUpdate = __ptmf_null;
    // @bug state 12's table pointer is written twice
    pStates[12].mpVtbl = lbl_803C1A4C;
    pStates[12].mpVtbl = lbl_803C69B0;
    pStates[12].mpOwner = NULL;
    pStates[12].mpCallback = __ptmf_null;
    pStates[12].mpUpdate = __ptmf_null;
    pStates[13].mpVtbl = lbl_803C69B0;
    pStates[13].mpOwner = NULL;
    pStates[13].mpCallback = __ptmf_null;
    pStates[13].mpUpdate = __ptmf_null;
// END fn_80278D34

    *(void**)(pThis + 0x200) = arg3;
    *(s32*)(pThis + 0x204) = 0;
    *(s32*)(pThis + 0x208) = 0;
    *(u8*)(pThis + 0x20C) = 0;
    *(u8*)(pThis + 0x20D) = 0;
    *(u8*)(pThis + 0x20E) = 0;
    *(u8*)(pThis + 0x20F) = 0;
    *(f32*)(pThis + 0x214) = 1.0f;
    *(void**)(pThis + 0x26C) = arg1;
    *(s32*)(pThis + 0x270) = 0;
    *(s32*)(pThis + 0x274) = 0;
    *(s32*)(pThis + 0x278) = 0;
    *(s32*)(pThis + 0x27C) = 0;
    *(s32*)(pThis + 0x280) = 0;
    x = pVec->x;
    y = pVec->y;
    z = pVec->z;
    *(f32*)(pThis + 0x290) = x;
    *(f32*)(pThis + 0x294) = y;
    *(f32*)(pThis + 0x298) = z;
    *(u8*)(pThis + 0x2A8) = 1;
    *(s32*)(pThis + 0x2AC) = 0;
    *(f32*)(pThis + 0x2B0) = 0.0f;
    *(f32*)(pThis + 0x2F0) = 0.0f;
    *(f32*)(pThis + 0x2F4) = 0.0f;
    *(f32*)(pThis + 0x2F8) = 0.0f;
    *(f32*)(pThis + 0x2FC) = 0.0f;
    *(f32*)(pThis + 0x300) = 0.0f;
    *(f32*)(pThis + 0x304) = 0.0f;
    new (pThis + 0x31C) Unk8026E440();
    new (pThis + 0x354) Unk8026E440();
    *(s32*)(pThis + 0x3B0) = 0;
    *(f32*)(pThis + 0x38C) = 0.0f;
    *(f32*)(pThis + 0x390) = 0.0f;
    *(f32*)(pThis + 0x394) = 0.0f;
    *(f32*)(pThis + 0x398) = 0.0f;
    *(f32*)(pThis + 0x39C) = 0.0f;
    *(f32*)(pThis + 0x3A0) = 0.0f;
    *(u8*)(pThis + 0x20C) = 0;
    *(s32*)(pThis + 0x208) = 0;
    *(f32*)(pThis + 0x3AC) = lbl_804BE4FC;

    pPairs = (Unk80278CC0CallbackPair*)(jumptable_803C6720 + 0x74);
// BEGIN fn_80278D34 pass 2
    {
        Unk80278CC0CallbackPair pair;
        pair.mpUpdate = pPairs[0].mpUpdate;
        pair.mpCallback = pPairs[0].mpCallback;
        pStates[0].mpOwner = (Unk8026F108*)pThis;
        pStates[0].mpCallback = pair.mpCallback;
        pStates[0].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80278CC0CallbackPair pair;
        pair.mpUpdate = pPairs[1].mpUpdate;
        pair.mpCallback = pPairs[1].mpCallback;
        pStates[1].mpOwner = (Unk8026F108*)pThis;
        pStates[1].mpCallback = pair.mpCallback;
        pStates[1].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80278CC0CallbackPair pair;
        pair.mpUpdate = pPairs[2].mpUpdate;
        pair.mpCallback = pPairs[2].mpCallback;
        pStates[2].mpOwner = (Unk8026F108*)pThis;
        pStates[2].mpCallback = pair.mpCallback;
        pStates[2].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80278CC0CallbackPair pair;
        pair.mpUpdate = pPairs[3].mpUpdate;
        pair.mpCallback = pPairs[3].mpCallback;
        pStates[3].mpOwner = (Unk8026F108*)pThis;
        pStates[3].mpCallback = pair.mpCallback;
        pStates[3].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80278CC0CallbackPair pair;
        pair.mpUpdate = pPairs[4].mpUpdate;
        pair.mpCallback = pPairs[4].mpCallback;
        pStates[4].mpOwner = (Unk8026F108*)pThis;
        pStates[4].mpCallback = pair.mpCallback;
        pStates[4].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80278CC0CallbackPair pair;
        pair.mpUpdate = pPairs[5].mpUpdate;
        pair.mpCallback = pPairs[5].mpCallback;
        pStates[5].mpOwner = (Unk8026F108*)pThis;
        pStates[5].mpCallback = pair.mpCallback;
        pStates[5].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80278CC0CallbackPair pair;
        pair.mpUpdate = pPairs[6].mpUpdate;
        pair.mpCallback = pPairs[6].mpCallback;
        pStates[6].mpOwner = (Unk8026F108*)pThis;
        pStates[6].mpCallback = pair.mpCallback;
        pStates[6].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80278CC0CallbackPair pair;
        pair.mpUpdate = pPairs[7].mpUpdate;
        pair.mpCallback = pPairs[7].mpCallback;
        pStates[7].mpOwner = (Unk8026F108*)pThis;
        pStates[7].mpCallback = pair.mpCallback;
        pStates[7].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80278CC0CallbackPair pair;
        pair.mpUpdate = pPairs[8].mpUpdate;
        pair.mpCallback = pPairs[8].mpCallback;
        pStates[8].mpOwner = (Unk8026F108*)pThis;
        pStates[8].mpCallback = pair.mpCallback;
        pStates[8].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80278CC0CallbackPair pair;
        pair.mpUpdate = pPairs[9].mpUpdate;
        pair.mpCallback = pPairs[9].mpCallback;
        pStates[9].mpOwner = (Unk8026F108*)pThis;
        pStates[9].mpCallback = pair.mpCallback;
        pStates[9].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80278CC0CallbackPair pair;
        pair.mpUpdate = pPairs[10].mpUpdate;
        pair.mpCallback = pPairs[10].mpCallback;
        pStates[10].mpOwner = (Unk8026F108*)pThis;
        pStates[10].mpCallback = pair.mpCallback;
        pStates[10].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80278CC0CallbackPair pair;
        pair.mpUpdate = pPairs[11].mpUpdate;
        pair.mpCallback = pPairs[11].mpCallback;
        pStates[11].mpOwner = (Unk8026F108*)pThis;
        pStates[11].mpCallback = pair.mpCallback;
        pStates[11].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80278CC0CallbackPair pair;
        pair.mpUpdate = pPairs[12].mpUpdate;
        pair.mpCallback = pPairs[12].mpCallback;
        pStates[12].mpOwner = (Unk8026F108*)pThis;
        pStates[12].mpCallback = pair.mpCallback;
        pStates[12].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80278CC0CallbackPair pair;
        pair.mpUpdate = pPairs[13].mpUpdate;
        pair.mpCallback = pPairs[13].mpCallback;
        pStates[13].mpOwner = (Unk8026F108*)pThis;
        pStates[13].mpCallback = pair.mpCallback;
        pStates[13].mpUpdate = pair.mpUpdate;
    }
// END fn_80278D34 pass 2
}

/**
 * @brief Releases the object when it has a positive size
 */
extern "C" void* fn_80279620(void* pBlock, s32 size) {
    if (pBlock != NULL && size > 0) {
        ::operator delete(pBlock);
    }

    return pBlock;
}

/**
 * @brief Runs the first callback
 */
extern "C" void fn_80279660(RPBsbObject* pThis) {
    (pThis->mOwner->*pThis->mCall0)();
}

/**
 * @brief Runs the second callback
 */
extern "C" void fn_80279690(RPBsbObject* pThis) {
    (pThis->mOwner->*pThis->mCall1)();
}

//! Camera shots of the scene; the last one ends the table
Unk8026E440 lbl_804A7EB0[36] = {
    Unk8026E440(0, RPUtlVec3(-19.7f, 11.0f, -22.5f),
                RPUtlVec3(483.9f, -57.7f, 483.5f), 39.0f),
    Unk8026E440(1, RPUtlVec3(-20.2f, 18.6f, -22.0f),
                RPUtlVec3(461.1f, -201.8f, 462.0f), 39.5f),
    Unk8026E440(2, RPUtlVec3(-24.2f, 14.9f, -21.6f),
                RPUtlVec3(509.2f, -111.3f, 440.8f), 32.5f),
    Unk8026E440(3, RPUtlVec3(-20.5f, 9.5f, -24.0f),
                RPUtlVec3(492.0f, -15.3f, 477.0f), 36.5f),
    Unk8026E440(4, RPUtlVec3(-20.5f, 18.2f, -20.5f),
                RPUtlVec3(469.7f, -165.8f, 469.7f), 39.0f),
    Unk8026E440(5, RPUtlVec3(-19.7f, 11.0f, -22.5f),
                RPUtlVec3(483.9f, -57.7f, 483.5f), 62.4f),
    Unk8026E440(6, RPUtlVec3(300.1f, 14.9f, 248.7f),
                RPUtlVec3(-261.2f, -1.8f, -197.4f), 4.5f),
    Unk8026E440(7, RPUtlVec3(159.1f, 14.6f, 144.3f),
                RPUtlVec3(-385.3f, -18.1f, -321.5f), 22.0f),
    Unk8026E440(8, RPUtlVec3(321.2f, 19.6f, 280.9f),
                RPUtlVec3(-223.7f, -3.4f, -184.9f), 3.5f),
    Unk8026E440(9, RPUtlVec3(188.8f, 14.6f, 166.0f),
                RPUtlVec3(-364.9f, -5.6f, -289.4f), 12.5f),
    Unk8026E440(10, RPUtlVec3(154.0f, 8.6f, 137.6f),
                RPUtlVec3(-424.2f, 42.4f, -285.6f), 19.8f),
    Unk8026E440(11, RPUtlVec3(140.4f, 16.0f, 127.7f),
                RPUtlVec3(-408.0f, -84.8f, -323.4f), 35.5f),
    Unk8026E440(12, RPUtlVec3(-59.8f, 73.0f, -59.8f),
                RPUtlVec3(400.0f, -223.3f, 400.0f), 39.0f),
    Unk8026E440(14, RPUtlVec3(-46.3f, 112.4f, -46.3f),
                RPUtlVec3(362.1f, -308.3f, 362.1f), 54.0f),
    Unk8026E440(13, RPUtlVec3(-92.0f, 83.4f, -92.0f),
                RPUtlVec3(375.2f, -188.9f, 375.2f), 44.0f),
    Unk8026E440(20, RPUtlVec3(-120.0f, 126.0f, -120.0f),
                RPUtlVec3(345.5f, -153.5f, 345.5f), 39.0f),
    Unk8026E440(19, RPUtlVec3(-24.9f, 3.4f, 14.5f),
                RPUtlVec3(8.6f, 8.5f, -6.8f), 29.0f),
    Unk8026E440(15, RPUtlVec3(89.1f, 9.4f, 100.7f),
                RPUtlVec3(753.4f, 69.2f, 364.2f), 56.0f),
    Unk8026E440(16, RPUtlVec3(88.7f, 9.2f, 102.6f),
                RPUtlVec3(756.0f, 71.7f, 357.6f), 55.5f),
    Unk8026E440(17, RPUtlVec3(11.7f, 4.6f, 11.7f),
                RPUtlVec3(-227.6f, 114.3f, -655.4f), 66.0f),
    Unk8026E440(18, RPUtlVec3(3.8f, 5.0f, 21.9f),
                RPUtlVec3(-397.1f, 99.3f, -565.2f), 64.5f),
    Unk8026E440(21, RPUtlVec3(-112.7f, 89.0f, 171.5f),
                RPUtlVec3(589.5f, -37.4f, 98.9f), 21.0f),
    Unk8026E440(22, RPUtlVec3(112.7f, 89.0f, -171.5f),
                RPUtlVec3(589.5f, -37.4f, 98.9f), 21.0f),
    Unk8026E440(23, RPUtlVec3(106.0f, 104.6f, 871.9f),
                RPUtlVec3(-74.8f, 35.5f, 181.3f), 23.5f),
    Unk8026E440(24, RPUtlVec3(8.4f, 4.2f, 16.5f),
                RPUtlVec3(7.4f, 6.8f, -23.3f), 57.1f),
    Unk8026E440(25, RPUtlVec3(-211.0f, 129.0f, -211.0f),
                RPUtlVec3(290.0f, 26.5f, 290.0f), 39.0f),
    Unk8026E440(26, RPUtlVec3(-71.0f, 71.0f, -71.0f),
                RPUtlVec3(395.0f, -207.8f, 395.0f), 39.0f),
    Unk8026E440(27, RPUtlVec3(104.0f, 7.6f, 91.9f),
                RPUtlVec3(305.8f, 136.5f, 768.0f), 62.0f),
    Unk8026E440(28, RPUtlVec3(103.2f, 17.4f, 92.6f),
                RPUtlVec3(340.6f, -252.7f, 713.1f), 62.0f),
    Unk8026E440(29, RPUtlVec3(13.9f, 4.0f, 10.4f),
                RPUtlVec3(-268.1f, 123.3f, -638.1f), 62.0f),
    Unk8026E440(30, RPUtlVec3(13.1f, 15.0f, 8.7f),
                RPUtlVec3(-245.2f, -292.5f, -585.5f), 62.0f),
    Unk8026E440(31, RPUtlVec3(-223.3f, 145.0f, -223.3f),
                RPUtlVec3(275.0f, 11.6f, 275.0f), 39.0f),
    Unk8026E440(32, RPUtlVec3(293.0f, 335.0f, 293.0f),
                RPUtlVec3(775.0f, 111.2f, 775.0f), 39.0f),
    Unk8026E440(33, RPUtlVec3(42.8f, 7.2f, 42.8f),
                RPUtlVec3(530.5f, 298.3f, 530.5f), 59.0f),
    Unk8026E440(34, RPUtlVec3(-10.2f, 7.2f, -10.2f),
                RPUtlVec3(477.5f, 298.3f, 477.5f), 59.0f),
    Unk8026E440(-1, RPUtlVec3(0.0f, 0.0f, 0.0f),
                RPUtlVec3(0.0f, 0.0f, 0.0f), 0.0f),
};

// Static vectors of the unit
RPUtlVec3 lbl_804A869C(-50.0f, 0.0f, -50.0f);
RPUtlVec3 lbl_804A86B4(500.0f, 700.0f, 500.0f);
RPUtlVec3 lbl_804A86CC(106.0f, 104.6f, 871.9f);
RPUtlVec3 lbl_804A86E4(-74.8f, 35.5f, 181.3f);

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8027A38C(u8* p) {
    fn_8027895C(p - 0x2c);
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8027A394(u8* p) {
    fn_80278964(p - 0x2c);
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8027A39C(u8* p) {
    fn_8027896C(p - 0x2c);
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8027A3A4(u8* p) {
    fn_80278C98(p - 0x2c);
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8027A3AC(u8* p) {
    fn_80278CB8(p - 0x2c);
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8027A3B4(u8* p) {
    fn_80278CBC(p - 0x2c);
}

/**
 * @brief Configures the timer object from the session's input state
 */
extern "C" void fn_8027A3C4(void* /* unused */, RPBsbTimer* pTimer) {
    s32 state;
    void* pMgr;
    s32 mode;

    pMgr = lbl_804BF740;
    if (lbl_804BF708 != NULL) {
        state = lbl_804BF708->mMode;
        mode = lbl_804BF708->mUnk0C;
        pTimer->mUnk20 = fn_801F8470(fn_801F9390(pMgr, 0));
        pTimer->mUnk21 = fn_801F8494(fn_801F9390(pMgr, 0));
        pTimer->mUnk28 = fn_801F8470(fn_801F9390(pMgr, 1));
        pTimer->mUnk29 = fn_801F8494(fn_801F9390(pMgr, 1));
        switch (state) {
        case 2:
            pTimer->mUnk10 = 0;
            if (fn_801F9410(pMgr) <= 1) {
                pTimer->mUnk22 = 0;
                pTimer->mUnk14 = 1;
                pTimer->mUnk2A = 1;
                return;
            }
            pTimer->mUnk14 = 0;
            pTimer->mUnk22 = 0;
            pTimer->mUnk2A = 0;
            break;
        case 0:
        case 1:
            switch (mode) {
            case 0:
                pTimer->mUnk10 = 1;
                break;
            case 1:
                pTimer->mUnk10 = 3;
                break;
            case 2:
                pTimer->mUnk10 = 2;
                break;
            default:
                pTimer->mUnk10 = 1;
                break;
            }
            break;
        }
    }
}
