#include <Pack/types_pack.h>

// Extern Functions
class DummyPathBase {
public:
    u32 unk0;
    u32 unk4;
};
class DummyPath : public DummyPathBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
};
extern "C" void* fn_802A0CA8(u8* pObj);
extern "C" void fn_80206AE8(void* pObj);
extern "C" void fn_80206A10(void* pObj, int arg1, u32 arg2);
extern "C" void fn_80206A30(void* pObj, int arg1);
extern "C" void fn_801F9150(void* pObj, void* pArg, int arg2);
extern "C" void fn_801EE838(void* pObj);
extern "C" void fn_801E746C(void* pObj, u32 arg1);
extern "C" void fn_801E7440(void* pObj);
extern "C" void* GetDrawPathManager__17RPGrpModelManagerCFUc(void* pObj, u8 arg1);
extern "C" int fn_801F8748(void* pObj);
extern "C" void fn_801F8750(void* pObj);
extern "C" void fn_801F8890(void* pObj);
extern "C" void fn_801FBE84(void* pObj);
extern "C" void fn_801FBEB4(void* pObj);
extern "C" void fn_801F560C(void* pObj);
extern "C" void fn_801F5634(void* pObj, int arg1, int arg2, void* pArg);
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);

// Extern Data
extern "C" u8* lbl_804BF708;
extern "C" u8* lbl_804BF740;
extern "C" struct RPGolStateScene* lbl_804BF730;
extern "C" u8* lbl_804BF850;
extern "C" u8* lbl_804BF8D0;
extern "C" u8* spCurrent__17RPGrpModelManager;
// Data (retail's .sdata2: the step scale, then the four bytes fn_802AB144 copies)
// TODO(fork): retail's pool object is two floats; only the first is read.
extern "C" const f32 lbl_804C44B0[2] = {0.01f, 0.0f};
// TODO(fork): read-only pool bytes the unit loads one by one; declaring them
// `const` lets MWCC fold the loads away (fn_802AB144 0x84 -> 0x72 bytes).
extern "C" {
DECL_SECTION(".sdata2") u8 lbl_804C44B8 = 0xFF;
DECL_SECTION(".sdata2") u8 lbl_804C44B9 = 0xFF;
DECL_SECTION(".sdata2") u8 lbl_804C44BA = 0xFF;
DECL_SECTION(".sdata2") u8 lbl_804C44BB = 0xFF;
}

//! Progress through the steps of a state, as the functions below read it
struct RPGolStateSteps {
    char unk00[0x4]; // at 0x0
    u32 mCheck;      // at 0x4 (step the next check is for)
    u32 mStep;       // at 0x8 (step the state is at)
    u8 mIsStart;     // at 0xC (the step has not run yet)
    s32 mCount;      // at 0x10 (frames left in the step)
};

//! Scene object, as this unit reads it
struct RPGolStateScene {
    char unk00[0x6C]; // at 0x0
    u8* mpUnk6C;      // at 0x6C
    u8* mpUnk70;      // at 0x70
    u8* mpUnk74;      // at 0x74
};

/**
 * @brief Destroys an object and optionally frees it
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" u8* fn_802AB32C(u8* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Resets the stream
 */
extern "C" void fn_802AB318(RPGolStateSteps* pObj) {
    pObj->mStep = 0;
    pObj->mIsStart = 1;
}

/**
 * @brief Resets the stream position
 */
extern "C" void fn_802AB30C(RPGolStateSteps* pObj) {
    pObj->mCheck = 0;
}

/**
 * @brief Tests whether the stream is empty
 */
extern "C" u32 fn_802AB2F4(RPGolStateSteps* pObj) {
    return pObj->mCheck == pObj->mStep;
}

/**
 * @brief Tests whether the stream is empty
 */
extern "C" u32 fn_802AB2D4(RPGolStateSteps* pObj) {
    u32 pos = pObj->mCheck;

    pObj->mCheck = pos + 1;

    return pObj->mStep - pos == 0;
}

/**
 * @brief Advances the stream position
 */
extern "C" u32 fn_802AB2B8(RPGolStateSteps* pObj) {
    pObj->mStep = pObj->mStep + 1;
    pObj->mIsStart = 1;

    return 1;
}

//! Tests whether the state is at the step the next check is for
static inline u32 IsCurrentStep(RPGolStateSteps* pObj) {
    return pObj->mCheck++ == pObj->mStep;
}

/**
 * @brief Reads one entry from a bit stream
 *
 * @param pObj Stream object
 * @param arg1 Argument
 * @param arg2 Argument
 */
extern "C" u32 fn_802AB230(RPGolStateSteps* pObj, u32 arg1, u32 arg2) {
    u32 result;

    if (!IsCurrentStep(pObj)) {
        result = 0;
    } else {
        if (pObj->mIsStart != 0) {
            pObj->mCount = arg1;
            pObj->mIsStart = 0;
        }

        s32 count = pObj->mCount - 1;
        pObj->mCount = count;
        if (count < 0) {
            pObj->mStep = pObj->mStep + 1;
            pObj->mIsStart = 1;
            result = 0;
        } else {
            if (arg2 != 0) {
                pObj->mCount = -1;
            }
            result = 1;
        }
    }

    return result;
}

/**
 * @brief Reads one entry from a bit stream
 *
 * @param pObj Stream object
 * @param arg1 Argument
 * @param arg2 Argument
 */
extern "C" u32 fn_802AB198(RPGolStateSteps* pObj, u32 arg1, u32 arg2) {
    u32 result;

    if (!IsCurrentStep(pObj)) {
        result = 0;
    } else {
        if (pObj->mIsStart != 0) {
            pObj->mIsStart = 0;
            pObj->mCount = 0x7FFFFFFF;
        }

        s32 count = pObj->mCount - 1;
        pObj->mCount = count;
        if (count < 0 || arg1 == 0) {
            pObj->mStep = pObj->mStep + 1;
            pObj->mIsStart = 1;
            result = 0;
        } else {
            if (arg2 != 0) {
                pObj->mCount = -1;
            }
            result = 1;
        }
    }

    return result;
}

/**
 * @brief Sets a 2D vector on a state object
 */
extern "C" void fn_802AB144() {
    u8 vec[4];
    u8* p = lbl_804BF730->mpUnk6C;

    vec[0] = lbl_804C44B8;
    vec[1] = lbl_804C44B9;
    vec[2] = lbl_804C44BA;
    vec[3] = lbl_804C44BB;
    fn_801F5634(p, 2, 0, vec);
}

/**
 * @brief Forwards to a state object
 */
extern "C" void fn_802AB138() {
    fn_801F560C(lbl_804BF730->mpUnk6C);
}

/**
 * @brief Forwards to a state object
 */
extern "C" void fn_802AB12C() {
    fn_801FBEB4(lbl_804BF730->mpUnk74);
}

/**
 * @brief Forwards to a state object
 */
extern "C" void fn_802AB120() {
    fn_801FBE84(lbl_804BF730->mpUnk74);
}

/**
 * @brief Forwards to a state object
 */
extern "C" void fn_802AB114() {
    fn_801F8890(lbl_804BF730->mpUnk70);
}

/**
 * @brief Tests whether a state value is zero
 */
extern "C" u32 fn_802AB0E4() {
    return fn_801F8748(lbl_804BF730->mpUnk70) == 0;
}

/**
 * @brief Forwards to a state object
 */
extern "C" void fn_802AB0D8() {
    fn_801F8750(lbl_804BF730->mpUnk70);
}

/**
 * @brief Tests whether a state value is zero
 */
extern "C" u32 fn_802AB0A8() {
    return fn_801F8748(lbl_804BF730->mpUnk70) == 0;
}

/**
 * @brief Tests a flag of the current scene object
 */
extern "C" u32 fn_802AB078() {
    u8* pObj = (u8*)fn_802A0CA8(*(u8**)(lbl_804BF8D0 + 0x334));

    return (*(u32*)(pObj + 0x18) >> 11) & 1;
}

/**
 * @brief Sets up the draw path and plays the scene's animation
 *
 * @param pObj Object
 * @param arg1 Argument
 * @param arg2 Argument
 * @param arg3 Argument
 */
extern "C" void fn_802AAF88(u8*, u32 arg1, u32 arg2, u32 arg3) {
    u8* pGol = lbl_804BF708;
    u8 sp[0x28];

    *(u8*)(lbl_804BF850 + 0x10) = 1;
    *(u8*)(lbl_804BF850 + 0x11) = 1;
    u8* pMgr = (u8*)GetDrawPathManager__17RPGrpModelManagerCFUc(spCurrent__17RPGrpModelManager, 0);
    u8* pPath = *(u8**)(pMgr + 0x24);
    ((DummyPath*)pPath)->v2();
    if (*(s32*)(pGol + 0x8) != 1) {
        fn_80206AE8(sp);
        fn_80206A10(sp, 0, arg2);
        fn_80206A10(sp, 1, arg3);
        fn_801F9150(lbl_804BF740, sp, -1);
        fn_801EE838(lbl_804BF730);
        fn_80206A30(sp, -1);
    } else {
        fn_801E746C(pGol, arg1 & 0xFFFF);
        fn_801E7440(pGol);
    }
}
