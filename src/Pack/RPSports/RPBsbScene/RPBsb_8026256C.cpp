#include <Pack/types_pack.h>

#include <nw4r/math.h>

// Extern Functions
extern "C" int fn_80288ABC(void* pObj);
extern "C" int fn_80288AC4(void* pObj);
extern "C" int fn_80288ACC(void* pObj);
extern "C" void fn_80288AD4(void* pObj);
extern "C" void fn_80288ADC(void* pObj);
extern "C" void fn_80288B4C(void* pObj);
extern "C" void fn_80288BBC(void* pObj);
extern "C" void fn_80288BC4(void* pObj);
extern "C" void fn_80288BCC(void* pObj);
extern "C" void fn_80288DD8(void* pObj);

// Extern Data
extern const f32 lbl_804C3660;
extern const f32 lbl_804C3680;
extern nw4r::math::VEC3 lbl_804A7134[];
extern nw4r::math::VEC3 lbl_804A714C[];

/**
 * @brief Sub-object updated by this unit
 */
class BsbSubObject {
public:
    virtual void vf08(); // at 0x8
    virtual void vf0C(); // at 0xC
    virtual void vf10(); // at 0x10
    virtual void vf14(); // at 0x14
    virtual void vf18(); // at 0x18
};

/**
 * @brief Object handled by this unit
 */
struct Unk8026256C {
    u8 pad_00[0x230];   // at 0x0
    u8* pObj_0x230;     // at 0x230
    u8 pad_234[0x24];   // at 0x234
    u8* pObj_0x258;     // at 0x258
    f32 vec_0x25C[12];  // at 0x25C
    f32 vec_0x28C[12];  // at 0x28C
    f32 vec_0x2BC[12];  // at 0x2BC
    f32 vec_0x2EC[12];  // at 0x2EC
    f32 vec_0x31C[12];  // at 0x31C
    f32 vec_0x34C[12];  // at 0x34C
    f32 vec_0x37C[16];  // at 0x37C
};

/**
 * @brief Initializes the object
 *
 * @param pObj Object
 * @param arg Whether to use the alternative placement
 */
extern "C" void fn_8026256C(Unk8026256C* pObj, int arg) {
    (void)pObj;
    (void)arg;
}

/**
 * @brief Copies the vectors to the target object and updates it
 *
 * @param pObj Object
 */
extern "C" void fn_80262714(Unk8026256C* pObj) {
    u8* pSub = pObj->pObj_0x258;

    *(f32*)(pSub + 0x8) = pObj->vec_0x25C[0];
    *(f32*)(pSub + 0xC) = pObj->vec_0x25C[1];
    *(f32*)(pSub + 0x10) = pObj->vec_0x25C[2];
    *(f32*)(pSub + 0x14) = pObj->vec_0x25C[3];
    *(f32*)(pSub + 0x18) = pObj->vec_0x25C[4];
    *(f32*)(pSub + 0x1C) = pObj->vec_0x25C[5];
    *(f32*)(pSub + 0x20) = pObj->vec_0x25C[6];
    *(f32*)(pSub + 0x24) = pObj->vec_0x25C[7];
    *(f32*)(pSub + 0x28) = pObj->vec_0x25C[8];
    *(f32*)(pSub + 0x2C) = pObj->vec_0x25C[9];
    *(f32*)(pSub + 0x30) = pObj->vec_0x25C[10];
    *(f32*)(pSub + 0x34) = pObj->vec_0x25C[11];

    ((BsbSubObject*)pObj->pObj_0x258)->vf18();
}

/**
 * @brief Tests whether the height difference is below the threshold
 *
 * @param pObj Object
 */
extern "C" bool fn_8026278C(Unk8026256C* pObj) {
    return *(f32*)((u8*)pObj + 0x278) - *(f32*)((u8*)pObj + 0x98) <
           lbl_804C3680;
}

/**
 * @brief Draws the shadow volume of the object
 *
 * @param pObj Object
 */
extern "C" void fn_802627AC(Unk8026256C* pObj) {
    (void)pObj;
}

/**
 * @brief Tests whether the sound object is in a playing state
 *
 * @param pObj Object
 */
extern "C" int fn_802628DC(Unk8026256C* pObj) {
    int result = 0;

    if (fn_80288ACC(pObj->pObj_0x230)) {
        result = 1;
    } else if (fn_80288AC4(pObj->pObj_0x230)) {
        result = 1;
    }

    return result;
}

/**
 * @brief Tests whether the sound object is in any active state
 *
 * @param pObj Object
 */
extern "C" int fn_80262930(Unk8026256C* pObj) {
    if (fn_80288ACC(pObj->pObj_0x230) || fn_80288AC4(pObj->pObj_0x230) ||
        fn_80288ABC(pObj->pObj_0x230)) {
        return 1;
    }
    return 0;
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_80262994(Unk8026256C* pObj) {
    fn_80288DD8(pObj->pObj_0x230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_8026299C(Unk8026256C* pObj) {
    fn_80288AD4(pObj->pObj_0x230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802629A4(Unk8026256C* pObj) {
    fn_80288ADC(pObj->pObj_0x230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802629AC(Unk8026256C* pObj) {
    fn_80288B4C(pObj->pObj_0x230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802629B4(Unk8026256C* pObj) {
    fn_80288BBC(pObj->pObj_0x230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802629BC(Unk8026256C* pObj) {
    fn_80288BC4(pObj->pObj_0x230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802629C4(Unk8026256C* pObj) {
    fn_80288BCC(pObj->pObj_0x230);
}

/**
 * @brief Tests whether the state is in the valid range
 *
 * @param pObj Object
 */
extern "C" bool fn_802629CC(Unk8026256C* pObj) {
    s32 state = *(s32*)((u8*)pObj + 0x114);

    if (state >= 1 && state <= 6) {
        return true;
    } else {
        return false;
    }
}
