#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

/**
 * @brief Interface object whose visibility is toggled by this unit
 */
struct Unk802BDEECObject {
    // total size: 0xB8
    u8 pad_0x00[0xB7];  // at 0x0
    u8 field_0xB7;      // at 0xB7
};

/**
 * @brief Player entry of the layout of the golf scene
 */
struct Unk802BDEECEntry {
    // total size: 0x24
    Unk802BDEECObject* pObject;  // at 0x0
    u8 pad_0x04[0x20];           // at 0x4
};

/**
 * @brief Layout of the golf scene
 * @details Holds the layouts of the players and of the interface.
 */
struct Unk802BDEDC {
    // total size: 0x2F8
    u8 pad_0x00[0xC];           // at 0x0
    RPSysLayout* pLayout;       // at 0xC
    void* pField_0x10;          // at 0x10
    u8 pad_0x14[0x38];          // at 0x14
    Unk802BDEECEntry mEntries[16];  // at 0x4C
    u8 pad_0x28C[0x14];         // at 0x28C
    Unk802BDEECObject* pField_0x2A0;  // at 0x2A0
    Unk802BDEECObject* pField_0x2A4;  // at 0x2A4
    u8 pad_0x2A8[0x4C];         // at 0x2A8
    u8 field_0x2F4;             // at 0x2F4
    u8 field_0x2F5;             // at 0x2F5
    u8 field_0x2F6;             // at 0x2F6
};

/**
 * @brief Tests whether the layout of the object has been created
 *
 * @param pObj Object
 */
extern "C" BOOL fn_802BDEDC(Unk802BDEDC* pObj) {
    return pObj->pField_0x10 == NULL;
}

/**
 * @brief Hides the interface objects of the scene and draws the layout
 *
 * @param pObj Object
 */
extern "C" void fn_802BDFE0(Unk802BDEDC* pObj) {
    if (pObj->field_0x2F5 == 0) {
        return;
    }

    Unk802BDEECObject* pPlayer = pObj->mEntries[pObj->field_0x2F4].pObject;

    pPlayer->field_0xB7 &= ~1;
    pObj->pField_0x2A4->field_0xB7 &= ~1;
    pObj->pField_0x2A0->field_0xB7 &= ~1;

    pObj->pLayout->draw();
}


//! Virtual table of the interface objects
class Unk802BDEECVtbl {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void* p);
};

/**
 * @brief Shows the interface objects of the current player and the panels
 *
 * @param pObj Object
 */
extern "C" void fn_802BDEEC(Unk802BDEDC* pObj) {
    if (pObj->field_0x2F5 == 0) {
        return;
    }

    if (pObj->field_0x2F6 != 0) {
        pObj->mEntries[pObj->field_0x2F4].pObject->field_0xB7 =
            (pObj->mEntries[pObj->field_0x2F4].pObject->field_0xB7 & 0xFE) | 1;
        ((Unk802BDEECVtbl*)pObj->mEntries[pObj->field_0x2F4].pObject)
            ->v3(*(void**)((u8*)pObj->pLayout + 0x1C));
    }

    if (*(u8*)((u8*)pObj + 0x2B0) != 0) {
        pObj->pField_0x2A4->field_0xB7 = (pObj->pField_0x2A4->field_0xB7 & 0xFE) | 1;
        ((Unk802BDEECVtbl*)pObj->pField_0x2A4)->v3(*(void**)((u8*)pObj->pLayout + 0x1C));
        pObj->pField_0x2A0->field_0xB7 = (pObj->pField_0x2A0->field_0xB7 & 0xFE) | 1;
        ((Unk802BDEECVtbl*)pObj->pField_0x2A0)->v3(*(void**)((u8*)pObj->pLayout + 0x1C));
    }
}

/**
 * @brief Resets the layout and clears the per-player state
 *
 * @param pObj Object
 */
extern "C" void fn_802BEE50(Unk802BDEDC* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();

    pObj->pField_0x10 = NULL;
    for (u32 i = 0; i < 10; i++) {
        *(s32*)((u8*)pObj + 0xB8 + i * 0x34) = -1;
    }
    pObj->field_0x2F4 = 0;

    pObj->pLayout->calc();

    *(u8*)((u8*)pObj + 0x2B0) = 1;
}
