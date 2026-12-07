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
    virtual void mUnk1C(); // at 0x1C
    virtual void mUnk20(bool flag); // at 0x20
    virtual void mUnk24(); // at 0x24
    virtual void mUnk28(); // at 0x28
    virtual void mUnk2C(); // at 0x2C
    virtual void mUnk30(); // at 0x30
    virtual void mUnk34(); // at 0x34
    virtual void mUnk38(); // at 0x38
    virtual void mUnk3C(); // at 0x3C
    virtual void mUnk40(); // at 0x40
    virtual void mUnk44(); // at 0x44
    virtual void mUnk48(); // at 0x48
    virtual void mUnk4C(); // at 0x4C
    virtual void mUnk50(); // at 0x50
    virtual void mUnk54(); // at 0x54
    virtual void mUnk58(); // at 0x58
    virtual void mUnk5C(); // at 0x5C
    virtual void mUnk60(); // at 0x60
    virtual void mUnk64(); // at 0x64
    virtual void mUnk68(); // at 0x68
    virtual void mUnk6C(); // at 0x6C
    virtual void mUnk70(); // at 0x70
    virtual void mUnk74(); // at 0x74
    virtual void mUnk78(Vec* pVec); // at 0x78
    virtual void mUnk7C(Vec* pVec); // at 0x7C
    virtual void mUnk80(); // at 0x80
    virtual void mUnk84(); // at 0x84
    virtual void mUnk88(); // at 0x88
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
    u8 pad_5C[4];                       // at 0x5C
    f32 mUnk60;                         // at 0x60
    f32 mUnk64;                         // at 0x64
    f32 mUnk68;                         // at 0x68
    Unk80312BA8Obj** mppObjs;           // at 0x6C
    Unk80312BA8Obj** mppObjs2;          // at 0x70
};

// Extern Functions
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pStub, int freeFlag);
extern "C" void __dt__18IRPSysHostIOSocketFv(void* pSocket, int freeFlag);

extern f32 lbl_804C5A50;
extern f32 lbl_804C5A5C;
extern f32 lbl_804C5AB8;
extern f32 lbl_804C5ABC;
extern const char* lbl_804C5A30;
extern const char* lbl_804C5A34;
extern const char* lbl_804C5A38;
extern const char* lbl_804C5A3C;
extern const char* lbl_804C5A40;
extern const char* lbl_804C5A44;
extern const char* lbl_804C5A48;
extern const char* lbl_804C5A4C;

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
            ::operator delete(pObj);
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
            ::operator delete(pObj);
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
 * @brief Updates the effects held by the specified object
 *
 * @param pObj Object to update
 */
// TODO(fork): 95.51% scheduling: every instruction matches; mwcc emits both loop-invariant
// lfs (scale0, scale1) after the callee-save stores, retail weaves them between stw r31 and stw r30.
extern "C" void fn_80312BA8(Unk80312BA8* pObj) {
    f32 scale1;
    f32 scale0;
    Vec vec0;
    Vec vec1;

    scale0 = lbl_804C5AB8;
    scale1 = lbl_804C5ABC;

    for (u8 i = 0; i < 2; i++) {
        if (i == 0) {
            f32 scale = scale0 * pObj->mUnk54;

            vec0.x = scale;
            vec0.y = scale;
            vec0.z = scale;

            pObj->mppObjs2[i]->mUnk78(&vec0);
        } else {
            f32 scale = scale1 * pObj->mUnk54;

            vec1.x = scale;
            vec1.y = scale;
            vec1.z = scale;

            pObj->mppObjs2[i]->mUnk78(&vec1);
        }

        if (i == 0) {
            pObj->mppObjs2[i]->mUnk7C((Vec*)&pObj->mUnk38);
        } else {
            pObj->mppObjs2[i]->mUnk7C((Vec*)&pObj->mUnk60);
        }

        pObj->mppObjs2[i]->mUnk20(pObj->mUnk34 == 0);
        pObj->mppObjs2[i]->mUnk88();
    }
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
    pObj->mppObjs = (Unk80312BA8Obj**)::operator new[](0x8);
    pObj->mppObjs2 = (Unk80312BA8Obj**)::operator new[](0x8);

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
