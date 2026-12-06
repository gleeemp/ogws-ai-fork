#include <Pack/RPSports/RPGolScene.h>

// Declarations of functions defined in other units
extern "C" void fn_8028F9FC(void* pObj, void* pArg);

// Extern Data
extern void* lbl_804BF900;

/**
 * @brief Animation object used by this unit
 * @details The vptr of the class sits after its data members, so the first
 * vtable entry is at 0x68 and the calls of this unit use entries up to 0x54.
 */
class Unk802B08E8Draw {
public:
    u8 pad_00[0x68]; // at 0x0

    virtual void VF_0x08();                             // at 0x8
    virtual void VF_0x0C();                             // at 0xC
    virtual void VF_0x10();                             // at 0x10
    virtual void VF_0x14();                             // at 0x14
    virtual void VF_0x18();                             // at 0x18
    virtual void VF_0x1C(u32 arg0, u8 arg1, u32 arg2);  // at 0x1C
    virtual void VF_0x20();                             // at 0x20
    virtual void VF_0x24();                             // at 0x24
    virtual void VF_0x28();                             // at 0x28
    virtual void VF_0x2C();                             // at 0x2C
    virtual void VF_0x30();                             // at 0x30
    virtual void VF_0x34();                             // at 0x34
    virtual void VF_0x38();                             // at 0x38
    virtual void VF_0x3C();                             // at 0x3C
    virtual void VF_0x40();                             // at 0x40
    virtual void VF_0x44();                             // at 0x44
    virtual void VF_0x48();                             // at 0x48
    virtual void VF_0x4C();                             // at 0x4C
    virtual void VF_0x50();                             // at 0x50
    virtual void VF_0x54(u32 arg0, u16 arg1, f32 arg2); // at 0x54
};

/**
 * @brief Object holding the animation objects of the scene
 */
struct Unk802B08E8Holder {
    u8 pad_00[0x2C];        // at 0x0
    Unk802B08E8Draw* pDraw; // at 0x2C
};

/**
 * @brief Middle object of the chain this unit walks to reach the animations
 */
struct Unk802B08E8Middle {
    u8 pad_00[0x4];                 // at 0x0
    Unk802B08E8Holder* pHolder;     // at 0x4
};

/**
 * @brief Scene object handled by this unit
 */
struct Unk802B08A0 {
    u8 pad_00[0xBC];           // at 0x0
    Unk802B08E8Middle* pUnk_0xBC; // at 0xBC
    u8 pad_C0[0x4];            // at 0xC0
    void* pUnk_0xC4;           // at 0xC4
};

/**
 * @brief State object of the golf match
 */
struct Unk802B0DD0State {
    u8 pad_00[0x1C];  // at 0x0
    s32 field_0x1C;   // at 0x1C
};

/**
 * @brief Sets the visibility flag of both objects of the scene
 *
 * @param pObj Scene object
 * @param pArg Flag to set
 */
extern "C" void fn_802B08A0(Unk802B08A0* pObj, void* pArg) {
    fn_8028F9FC(pObj->pUnk_0xBC, pArg);
    fn_8028F9FC(pObj->pUnk_0xC4, pArg);
}

/**
 * @brief Stops the six animations of the scene object
 *
 * @param pObj Scene object
 */
extern "C" void fn_802B08E8(Unk802B08A0* pObj) {
    Unk802B08E8Draw* pDraw = pObj->pUnk_0xBC->pHolder->pDraw;

    for (u32 i = 0; i < 6; i++) {
        pDraw->VF_0x1C(0, i, 0);
    }
}

/**
 * @brief Plays the three animations of one camera of the match
 *
 * @param pObj Scene object
 * @param frame Frame to play from
 */
extern "C" void fn_802B0DD0(Unk802B08A0* pObj, f32 frame) {
    u32 base = (((Unk802B0DD0State*)lbl_804BF900)->field_0x1C == 3) ? 6 : 0;
    Unk802B08E8Draw* pDraw = pObj->pUnk_0xBC->pHolder->pDraw;

    pDraw->VF_0x54(0, base, frame);
    pDraw->VF_0x54(0, base + 1, frame);
    pDraw->VF_0x54(0, base + 2, frame);
}
