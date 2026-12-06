#include <revolution/MTX/mtx.h>
#include <types.h>

#include <Pack/RPKernel/RPSysEffectBase.h>

/**
 * @brief Object held by the tables of this unit
 */
class Unk80312BA8Obj {
public:
    //! The 8 bytes before the first entry hold the type information
    virtual void mUnk00(); // at 0x8
    virtual void mUnk04(); // at 0xC
    virtual void mUnk08(); // at 0x10
    virtual void mUnk0C(); // at 0x14
    virtual void mUnk18(); // at 0x18
};

/**
 * @brief Object handled by this unit
 */
struct Unk80312BA8 {
    u8 pad_00[0x34];                    // at 0x0
    u8 mUnk34;                          // at 0x34
    f32 mUnk38;                         // at 0x38
    f32 mUnk3C;                         // at 0x3C
    f32 mUnk40;                         // at 0x40
    f32 mUnk44;                         // at 0x44
    f32 mUnk48;                         // at 0x48
    f32 mUnk4C;                         // at 0x4C
    u8 mUnk50;                          // at 0x50
    f32 mUnk54;                         // at 0x54
    s32 mUnk58;                         // at 0x58
    u8 pad_5C[0x10];                    // at 0x5C
    Unk80312BA8Obj** mppObjs;           // at 0x6C
    Unk80312BA8Obj** mppObjs2;          // at 0x70
};

// Extern Functions
extern "C" void __dl__FPv(void* pMem);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pStub, int freeFlag);
extern "C" void __dt__18IRPSysHostIOSocketFv(void* pSocket, int freeFlag);

extern f32 lbl_804C5A50;
extern f32 lbl_804C5A5C;
extern const char* lbl_804C5A30;
extern const char* lbl_804C5A34;
extern const char* lbl_804C5A38;
extern const char* lbl_804C5A3C;
extern const char* lbl_804C5A40;
extern const char* lbl_804C5A44;
extern const char* lbl_804C5A48;
extern const char* lbl_804C5A4C;
extern "C" void* __nw__FUl(u32 size);
extern "C" void* __nwa__FUl(u32 size);

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_80312F60(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_80312FB8(void* pObj, int freeFlag) DECOMP_DONT_INLINE;
extern "C" void* fn_80312FB8(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__18IRPSysHostIOSocketFv((u8*)pObj + 0x4, 0);

        __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys and optionally frees the object preceding the specified one
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_80313020(void* pObj, int freeFlag) DECOMP_DONT_INLINE;
extern "C" void* fn_80313020(void* pObj, int freeFlag) {
    return fn_80312FB8((u8*)pObj - 4, freeFlag);
}

/**
 * @brief Resets the state of the specified object
 */
extern "C" void fn_80312D0C(Unk80312BA8* pObj) {
    f32 scale = lbl_804C5A50;
    f32 size = lbl_804C5A5C;

    pObj->mUnk38 = size;
    pObj->mUnk3C = size;
    pObj->mUnk40 = size;
    pObj->mUnk44 = size;
    pObj->mUnk48 = size;
    pObj->mUnk4C = size;
    pObj->mUnk50 = 0xFF;
    pObj->mUnk58 = 2;
    pObj->mUnk54 = scale;
    pObj->mUnk34 = 0;

    PSMTXIdentity(*(Mtx*)((u8*)pObj + 0x4));

    for (u8 i = 0; i < 2; i++) {
        pObj->mppObjs[i]->mUnk18();
    }
}

/**
 * @brief Creates the effects held by the specified object
 *
 * @param pObj Object to fill
 * @param drawGroup Drawing group of the effects
 * @param kind Which set of effects to create
 */
extern "C" void fn_80312DAC(Unk80312BA8* pObj, u32 drawGroup, int kind) {
    pObj->mppObjs = (Unk80312BA8Obj**)__nwa__FUl(0x8);
    pObj->mppObjs2 = (Unk80312BA8Obj**)__nwa__FUl(0x8);

    if (kind == 1) {
        const char* names0[2] = {lbl_804C5A30, lbl_804C5A34};

        for (int i = 0; i < 2; i++) {
            pObj->mppObjs[i] = (Unk80312BA8Obj*)new RPSysEffect(
                names0[i], drawGroup, 0);
        }

        const char* names1[2] = {lbl_804C5A38, lbl_804C5A3C};

        for (int i = 0; i < 2; i++) {
            pObj->mppObjs2[i] = (Unk80312BA8Obj*)new RPSysEffect(
                names1[i], drawGroup, 0);
        }
    } else {
        const char* names2[2] = {lbl_804C5A40, lbl_804C5A44};

        for (int i = 0; i < 2; i++) {
            pObj->mppObjs[i] = (Unk80312BA8Obj*)new RPSysEffect(
                names2[i], drawGroup, 0);
        }

        const char* names3[2] = {lbl_804C5A48, lbl_804C5A4C};

        for (int i = 0; i < 2; i++) {
            pObj->mppObjs2[i] = (Unk80312BA8Obj*)new RPSysEffect(
                names3[i], drawGroup, 0);
        }
    }
}
