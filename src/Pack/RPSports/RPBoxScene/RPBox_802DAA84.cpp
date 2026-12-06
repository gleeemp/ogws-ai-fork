#include <Pack/RPSports/RPBoxScene.h>

// Extern Functions
extern "C" void fn_802D0C84(void* pObj, int arg);
extern "C" void fn_802DFFE4(void* pObj, void* pArg);

/**
 * @brief Scene object handled by this unit
 */
struct Unk802DAA84 {
    u8 pad_00[0xE0]; // at 0x0
    u8* field_0xE0;  // at 0xE0
    u8* field_0xE4;  // at 0xE4
    u8* field_0xE8;  // at 0xE8
    u8* field_0xEC;  // at 0xEC
    u8* field_0xF0;  // at 0xF0
    u8* field_0xF4;  // at 0xF4
};

/**
 * @brief Computes the scale of the object from both of its models
 *
 * @param pObj Scene object
 */
extern "C" f32 fn_802DBC14(Unk802DAA84* pObj) {
    return *(f32*)(pObj->field_0xF4 + 0x190) * *(f32*)(pObj->field_0xF0 + 0x190);
}

/**
 * @brief Prepares the scene object for the next view
 *
 * @param pObj Scene object
 * @param pArg Second preparation parameter
 */
extern "C" void fn_802DBE4C(Unk802DAA84* pObj, void* pArg) {
    fn_802D0C84(pObj->field_0xEC, 1);
    fn_802D0C84(pObj->field_0xE8, 1);

    u8* pE0 = pObj->field_0xE0;
    f32 scale = *(f32*)(pE0 + 0x148);
    u8* pEffect = *(u8**)(pE0 + 0x270);

    *(s32*)(pEffect + 0x4) = 1;
    *(f32*)(pEffect + 0x44) = scale;

    if ((*(u8*)(pEffect + 0x0) & 1) == 0) {
        *(f32*)(pEffect + 0x1C) = scale;
        *(f32*)(pEffect + 0x18) = scale;
        *(f32*)(pEffect + 0x14) = scale;
    }

    u8* pEffect2 = *(u8**)(pE0 + 0x270);

    *(s32*)(pEffect2 + 0x60) = 0;
    *(u16*)(*(u8**)(pEffect2 + 0x40) + 0x8) = 0;

    fn_802DFFE4(pArg, pObj);
}

/**
 * @brief Calls the per-frame update of every object of the scene object
 *
 * @param pObj Scene object
 */
/**
 * @brief Model whose vtable pointer sits at 0x144
 */
struct Unk802DC1C4Base {
    u8 pad_00[0x144]; // at 0x0
};
struct Unk802DC1C4Model : Unk802DC1C4Base {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
};

extern "C" void fn_802DC1C4(Unk802DAA84* pObj) {
    for (s32 i = 0; i < 2; i++) {
        ((Unk802DC1C4Model*)((u8**)pObj)[0xE8 / 4 + i])->V11();
    }

    for (s32 i = 0; i < 2; i++) {
        ((Unk802DC1C4Model*)((u8**)pObj)[0xF0 / 4 + i])->V11();
    }

    ((Unk802DC1C4Model*)pObj->field_0xE0)->V11();
    ((Unk802DC1C4Model*)pObj->field_0xE4)->V11();
}
