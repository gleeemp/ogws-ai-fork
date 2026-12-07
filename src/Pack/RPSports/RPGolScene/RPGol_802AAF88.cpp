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
extern "C" u8* lbl_804BF730;
extern "C" u8* lbl_804BF850;
extern "C" u8* lbl_804BF8D0;
extern "C" u8* spCurrent__17RPGrpModelManager;
extern "C" u8 lbl_804C44B8;
extern "C" u8 lbl_804C44B9;
extern "C" u8 lbl_804C44BA;
extern "C" u8 lbl_804C44BB;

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

/**
 * @brief Tests a flag of the current scene object
 */
extern "C" u32 fn_802AB078() {
    u8* pObj = (u8*)fn_802A0CA8(*(u8**)(lbl_804BF8D0 + 0x334));

    return (*(u32*)(pObj + 0x18) >> 11) & 1;
}

/**
 * @brief Tests whether a state value is zero
 */
extern "C" u32 fn_802AB0A8() {
    return fn_801F8748(*(u8**)(lbl_804BF730 + 0x70)) == 0;
}

/**
 * @brief Forwards to a state object
 */
extern "C" void fn_802AB0D8() {
    fn_801F8750(*(u8**)(lbl_804BF730 + 0x70));
}

/**
 * @brief Tests whether a state value is zero
 */
extern "C" u32 fn_802AB0E4() {
    return fn_801F8748(*(u8**)(lbl_804BF730 + 0x70)) == 0;
}

/**
 * @brief Forwards to a state object
 */
extern "C" void fn_802AB114() {
    fn_801F8890(*(u8**)(lbl_804BF730 + 0x70));
}

/**
 * @brief Forwards to a state object
 */
extern "C" void fn_802AB120() {
    fn_801FBE84(*(u8**)(lbl_804BF730 + 0x74));
}

/**
 * @brief Forwards to a state object
 */
extern "C" void fn_802AB12C() {
    fn_801FBEB4(*(u8**)(lbl_804BF730 + 0x74));
}

/**
 * @brief Forwards to a state object
 */
extern "C" void fn_802AB138() {
    fn_801F560C(*(u8**)(lbl_804BF730 + 0x6C));
}

/**
 * @brief Sets a 2D vector on a state object
 */
extern "C" void fn_802AB144() {
    u8 vec[4];

    vec[0] = lbl_804C44B8;
    vec[1] = lbl_804C44B9;
    vec[2] = lbl_804C44BA;
    vec[3] = lbl_804C44BB;
    fn_801F5634(*(u8**)(lbl_804BF730 + 0x6C), 2, 0, vec);
}

/**
 * @brief Reads one entry from a bit stream
 *
 * @param pObj Stream object
 * @param arg1 Argument
 * @param arg2 Argument
 */
// TODO(fork): 99.08% registers: retail keeps pos + 1 in r6 and the end
// index in r0, ours swaps the two.
extern "C" u32 fn_802AB198(u8* pObj, u32 arg1, u32 arg2) {
    u32 result;
    u32 pos = *(u32*)(pObj + 0x4);
    u32 empty = *(u32*)(pObj + 0x8) - pos == 0;

    *(u32*)(pObj + 0x4) = pos + 1;
    if (empty) {
        result = 0;
    } else {
        if (*(u8*)(pObj + 0xC) != 0) {
            *(u8*)(pObj + 0xC) = 0;
            *(u32*)(pObj + 0x10) = 0x7FFFFFFF;
        }

        s32 count = *(u32*)(pObj + 0x10) - 1;
        *(u32*)(pObj + 0x10) = count;
        if (count < 0 || arg1 == 0) {
            *(u32*)(pObj + 0x8) = *(u32*)(pObj + 0x8) + 1;
            *(u8*)(pObj + 0xC) = 1;
            result = 0;
        } else {
            if (arg2 != 0) {
                *(u32*)(pObj + 0x10) = -1;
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
extern "C" u32 fn_802AB230(u8* pObj, u32 arg1, u32 arg2) {
    u32 result;
    u32 pos = *(u32*)(pObj + 0x4);
    u32 end = *(u32*)(pObj + 0x8);

    *(u32*)(pObj + 0x4) = pos + 1;
    if (end - pos == 0) {
        result = 0;
    } else {
        if (*(u8*)(pObj + 0xC) != 0) {
            *(u32*)(pObj + 0x10) = arg1;
            *(u8*)(pObj + 0xC) = 0;
        }

        s32 count = *(u32*)(pObj + 0x10) - 1;
        *(u32*)(pObj + 0x10) = count;
        if (count < 0) {
            *(u32*)(pObj + 0x8) = end + 1;
            *(u8*)(pObj + 0xC) = 1;
            result = 0;
        } else {
            if (arg2 != 0) {
                *(u32*)(pObj + 0x10) = -1;
            }
            result = 1;
        }
    }

    return result;
}

/**
 * @brief Advances the stream position
 */
extern "C" u32 fn_802AB2B8(u8* pObj) {
    *(u32*)(pObj + 0x8) = *(u32*)(pObj + 0x8) + 1;
    *(u8*)(pObj + 0xC) = 1;

    return 1;
}

/**
 * @brief Tests whether the stream is empty
 */
extern "C" u32 fn_802AB2D4(u8* pObj) {
    u32 pos = *(u32*)(pObj + 0x4);

    *(u32*)(pObj + 0x4) = pos + 1;

    return *(u32*)(pObj + 0x8) - pos == 0;
}

/**
 * @brief Tests whether the stream is empty
 */
extern "C" u32 fn_802AB2F4(u8* pObj) {
    return *(u32*)(pObj + 0x4) == *(u32*)(pObj + 0x8);
}

/**
 * @brief Resets the stream position
 */
extern "C" void fn_802AB30C(u8* pObj) {
    *(u32*)(pObj + 0x4) = 0;
}

/**
 * @brief Resets the stream
 */
extern "C" void fn_802AB318(u8* pObj) {
    *(u32*)(pObj + 0x8) = 0;
    *(u8*)(pObj + 0xC) = 1;
}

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
