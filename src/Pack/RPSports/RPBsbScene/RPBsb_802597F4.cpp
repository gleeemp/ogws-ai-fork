#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <revolution/MTX/vec.h>
#include <types.h>
#include <Pack/RPSports/RPBsbScene/RPBsbSoundObj.h>

/**
 * @brief Object operated on by this unit
 */
struct Unk802597F4 {
    u8 unk00[0x3C - 0x0]; // at 0x0
    f32 mUnk3C;           // at 0x3C
    f32 mUnk40;           // at 0x40
    u8 unk44[0x48 - 0x44]; // at 0x44
    void* mpUnk48;        // at 0x48
    u8 unk4C[0x5C - 0x4C]; // at 0x4C
    RPBsbSoundObject* mpSound5C; // at 0x5C
    void* mpSound60;      // at 0x60
    RPBsbFieldData2* mpData2; // at 0x64
};

/**
 * @brief Value compared against the threshold above
 */
struct Unk80259BFC {
    u8 unk00[0x8 - 0x0]; // at 0x0
    f32 mUnk08;     // at 0x8
};

// Extern Functions
// TODO(fork): R13 kept, and R4 in the two functions below: lbl_803C54D8 is one
// 0x48-byte table. Its first six words are the object's own group (the
// destructor at 0x8, then fn_801C492C, fn_801C4B74 and fn_801C4B78) and are
// stored at 0x28; its last twelve are the debug stub section's group, stored at
// 0x2C (the adjustor thunk fn_80259BB4 at 0x8, then fn_802597F4, fn_802597F0,
// fn_80259688, fn_8025967C, fn_80258A74, fn_802589C8, fn_802587F8 and
// fn_802587F4). Declaring the object as a class re-emits the table from this
// unit and those eleven slots are functions of other units, defined under their
// fn_ names, so neither the class body nor a typed member can carry the two
// vtable pointers without changing retail's table; the 0x28 bytes of the base
// at 0x0 (constructor fn_801C4994) are unknown as well.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pStub, int freeFlag);
extern "C" void fn_801C4994(void* pObj);
// TODO(fork): R13 kept; see above.
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(void* pStub);
extern "C" void* fn_8026EC9C(void* pObj);

// Extern Data
extern "C" u8 lbl_803C54D8[];

/**
 * @brief Initializes the object's sound and animation objects
 *
 * @param pObj Object
 */
extern "C" void fn_802597F4(Unk802597F4* pObj) {
    void* pUnk48 = ::operator new(0x18);
    if (pUnk48 != NULL) {
        pUnk48 = fn_8026EC9C(pUnk48);
    }
    pObj->mpUnk48 = pUnk48;

    pObj->mpSound5C = (RPBsbSoundObject*)new RPBsbSoundObj4();
    pObj->mpSound60 = new RPBsbFieldSoundActorObj();
    pObj->mpData2 = new RPBsbFieldData2();
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_80259A50(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_1Fv((u8*)pObj + 0x2C, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Constructs the object
 *
 * @param pObj Object
 */
extern "C" u8* fn_80259AAC(u8* pObj) {
    fn_801C4994(pObj);
    __ct__15RP_DEBUG_STUB_1Fv(pObj + 0x2C);

    u32 vt = (u32)lbl_803C54D8;
    f32 zero = 0.0f;
    f32 one = 1.0f;

    *(u32*)(pObj + 0x28) = vt;
    *(u32*)(pObj + 0x2C) = vt + 0x18;
    *(u32*)(pObj + 0x30) = 0;
    *(u32*)(pObj + 0x34) = 1;
    *(u32*)(pObj + 0x38) = 0;
    *(u32*)(pObj + 0x3C) = 0;
    *(u32*)(pObj + 0x40) = 0;
    *(u32*)(pObj + 0x44) = 0;
    *(u32*)(pObj + 0x48) = 0;
    *(u32*)(pObj + 0x4C) = 0;
    *(u32*)(pObj + 0x50) = 0;
    *(u32*)(pObj + 0x54) = 0;
    *(u32*)(pObj + 0x58) = 0;
    *(u32*)(pObj + 0x5C) = 0;
    *(u32*)(pObj + 0x60) = 0;
    *(u32*)(pObj + 0x64) = 0;
    *(u32*)(pObj + 0x68) = 0;
    *(u32*)(pObj + 0x6C) = -1;
    *(u8*)(pObj + 0xF4) = 1;
    *(u8*)(pObj + 0xF5) = 0;
    *(u8*)(pObj + 0xF6) = 0;
    *(u8*)(pObj + 0xF7) = 2;
    *(u32*)(pObj + 0xF8) = 0;
    *(u32*)(pObj + 0xFC) = 0;
    *(u32*)(pObj + 0x100) = 0;
    *(u32*)(pObj + 0x104) = 0;
    *(u32*)(pObj + 0x108) = 0;
    *(u32*)(pObj + 0x10C) = 0;
    *(u32*)(pObj + 0x110) = 0;
    *(u32*)(pObj + 0x114) = 0;
    *(f32*)(pObj + 0x118) = one;
    *(u32*)(pObj + 0x11C) = 0;
    *(f32*)(pObj + 0x120) = zero;
    *(u8*)(pObj + 0x124) = 0;
    *(f32*)(pObj + 0x128) = zero;
    *(f32*)(pObj + 0x12C) = zero;
    *(f32*)(pObj + 0x130) = zero;
    *(f32*)(pObj + 0x134) = zero;
    *(f32*)(pObj + 0x138) = zero;
    *(f32*)(pObj + 0x13C) = zero;
    *(f32*)(pObj + 0x140) = zero;
    *(f32*)(pObj + 0x144) = one;
    *(u8*)(pObj + 0x154) = 0;

    return pObj;
}

/**
 * @brief Checks the magnitude of the specified vector against the threshold
 *        of this object
 *
 * @param pObj Object holding the threshold
 * @param pVec Vector to measure
 * @return Whether the magnitude is below the threshold
 */
extern "C" void* fn_80259BB4(void* pObj, int freeFlag) {
    void* (*fn)(void*, int) = fn_80259A50;
    return fn((u8*)pObj - 0x2C, freeFlag);
}

extern "C" BOOL fn_80259BBC(Unk802597F4* pObj, Vec* pVec) {
    return PSVECMag(pVec) < pObj->mUnk40;
}

/**
 * @brief Checks the value of the specified object against the threshold of
 *        this object
 *
 * @param pObj Object holding the threshold
 * @param pValue Object holding the value
 * @return Whether the value is below the threshold
 */
extern "C" BOOL fn_80259BFC(Unk802597F4* pObj, Unk80259BFC* pValue) {
    return pValue->mUnk08 < pObj->mUnk3C;
}
