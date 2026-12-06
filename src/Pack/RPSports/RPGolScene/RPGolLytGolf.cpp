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
/**
 * @brief Entry of the per-player control set of the golf layout
 */
struct Unk802BEEB0Entry {
    // total size: 0x34
    nw4r::lyt::Pane* field_0x00;     // at 0x0
    nw4r::lyt::Pane* field_0x04;     // at 0x4
    nw4r::lyt::Pane* field_0x08;     // at 0x8
    nw4r::lyt::Pane* field_0x0C;     // at 0xC
    nw4r::lyt::Pane* field_0x10;     // at 0x10
    nw4r::lyt::Pane* field_0x14;     // at 0x14
    RPSysLytAnmObj* field_0x18;      // at 0x18
    RPSysLytAnmObj* field_0x1C;      // at 0x1C
    RPSysLytAnmObj* field_0x20;      // at 0x20
    RPSysLytAnmObj* field_0x24;      // at 0x24
    RPSysLytAnmObj* field_0x28;      // at 0x28
    RPSysLytAnmObj* field_0x2C;      // at 0x2C
    u8 pad_0x30[0x4];                // at 0x30
};

/**
 * @brief Object operated on by the golf layout unit
 */
struct Unk802BEEB0 {
    // total size: 0x500
    u8 pad_0x0[0x4];                // at 0x0
    u8 field_04;                    // at 0x4
    u8 pad_0x8[0x4];                // at 0x8
    RPSysLayout* pLayout;           // at 0xC
    u8 pad_0x10[0x4];               // at 0x10
    RPSysLytAnmObj* field_0x14;      // at 0x14
    RPSysLytAnmObj* field_0x18;      // at 0x18
    RPSysLytAnmObj* field_0x1C;      // at 0x1C
    RPSysLytAnmObj* field_0x20;      // at 0x20
    RPSysLytAnmObj* field_0x24;      // at 0x24
    RPSysLytAnmObj* field_0x28;      // at 0x28
    RPSysLytAnmObj* field_0x2C;      // at 0x2C
    RPSysLytAnmObj* field_0x30;      // at 0x30
    RPSysLytAnmObj* field_0x34;      // at 0x34
    RPSysLytAnmObj* field_0x38;      // at 0x38
    RPSysLytAnmObj* field_0x3C;      // at 0x3C
    RPSysLytAnmObj* field_0x40;      // at 0x40
    nw4r::lyt::Pane* field_0x44;     // at 0x44
    nw4r::lyt::Pane* field_0x48;     // at 0x48
    nw4r::lyt::Pane* field_0x4C;     // at 0x4C
    nw4r::lyt::Pane* field_0x50;     // at 0x50
    RPSysLytTextBox* field_0x54;     // at 0x54
    RPSysLytTextBox* field_0x58;     // at 0x58
    nw4r::lyt::Pane* field_0x5C;     // at 0x5C
    RPSysLytAnmObj* field_0x60;      // at 0x60
    RPSysLytAnmObj* field_0x64;      // at 0x64
    nw4r::lyt::Pane* field_0x68;     // at 0x68
    nw4r::lyt::Pane* field_0x6C;     // at 0x6C
    nw4r::lyt::Pane* field_0x70;     // at 0x70
    nw4r::lyt::Pane* field_0x74;     // at 0x74
    RPSysLytTextBox* field_0x78;     // at 0x78
    RPSysLytTextBox* field_0x7C;     // at 0x7C
    nw4r::lyt::Pane* field_0x80;     // at 0x80
    RPSysLytAnmObj* field_0x84;      // at 0x84
    Unk802BEEB0Entry entries[10];    // at 0x88
    nw4r::lyt::Pane* field_0x290;    // at 0x290
    nw4r::lyt::Pane* field_0x294;    // at 0x294
    nw4r::lyt::Pane* field_0x298;    // at 0x298
    nw4r::lyt::Pane* field_0x29C;    // at 0x29C
    nw4r::lyt::Pane* field_0x2A0;    // at 0x2A0
    nw4r::lyt::Pane* field_0x2A4;    // at 0x2A4
    u8 pad_0x2A8[0x4];               // at 0x2A8
    nw4r::lyt::Pane* field_0x2AC;    // at 0x2AC
    u8 pad_0x2B0[0x4];               // at 0x2B0
    nw4r::lyt::Pane* field_0x2B4;    // at 0x2B4
    u8 pad_0x2B8[0x4];               // at 0x2B8
    nw4r::lyt::Pane* field_0x2BC;    // at 0x2BC
    u8 pad_0x2C0[0x4];               // at 0x2C0
    nw4r::lyt::Pane* field_0x2C4;    // at 0x2C4
    nw4r::lyt::Pane* field_0x2C8;    // at 0x2C8
    RPSysLytTextBox* field_0x2CC;    // at 0x2CC
    RPSysLytTextBox* field_0x2D0;    // at 0x2D0
    RPSysLytTextBox* field_0x2D4;    // at 0x2D4
    RPSysLytTextBox* field_0x2D8;    // at 0x2D8
    RPSysLytTextBox* field_0x2DC;    // at 0x2DC
    RPSysLytTextBox* field_0x2E0;    // at 0x2E0
    RPSysLytTextBox* field_0x2E4;    // at 0x2E4
    RPSysLytTextBox* field_0x2E8;    // at 0x2E8
    RPSysLytTextBox* field_0x2EC;    // at 0x2EC
    RPSysMessage* pMessage;          // at 0x2F0
    u8 pad_0x2F4[0x20C];             // at 0x2F4
};

// Extern Data
extern "C" const char lbl_8038F058[];

/**
 * @brief Creates the golf layout and binds its animations, panes and text
 *
 * @param pObj Object
 * @param pAccessor Layout resource accessor
 * @param pMessage Message object
 */
extern "C" void fn_802BEED0(Unk802BEEB0* pObj,
                            RPSysLytResAccessor* pAccessor,
                            RPSysMessage* pMessage) {
    char buf[0x40];

    pObj->pMessage = pMessage;
    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038F058);
    pObj->field_0x14 = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                          lbl_8038F058 + 0xE);
    pObj->field_0x18 = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                          lbl_8038F058 + 0x22);
    pObj->field_0x1C = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                          lbl_8038F058 + 0x37);
    pObj->field_0x20 = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                          lbl_8038F058 + 0x50);
    pObj->field_0x24 = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                          lbl_8038F058 + 0x68);
    pObj->field_0x28 = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                          lbl_8038F058 + 0x84);
    pObj->field_0x2C = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                          lbl_8038F058 + 0x9D);
    pObj->field_0x30 = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                          lbl_8038F058 + 0xB8);
    pObj->field_0x34 = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                          lbl_8038F058 + 0xD4);
    pObj->field_0x38 = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                          lbl_8038F058 + 0xEA);
    pObj->field_0x3C = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                          lbl_8038F058 + 0x105);
    pObj->field_0x50 = pObj->pLayout->findPane(lbl_8038F058 + 0x121);
    pObj->field_0x44 = pObj->pLayout->findPane(lbl_8038F058 + 0x12B);
    pObj->field_0x40 = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                          lbl_8038F058 + 0x139);
    pObj->field_0x48 = pObj->pLayout->findPane(lbl_8038F058 + 0x152);
    pObj->field_0x54 = pObj->pLayout->findTextBox(lbl_8038F058 + 0x161);
    pObj->field_0x58 = pObj->pLayout->findTextBox(lbl_8038F058 + 0x16B);
    pObj->field_0x4C = pObj->pLayout->findPane(lbl_8038F058 + 0x175);
    pObj->field_0x5C = pObj->pLayout->findPane(lbl_8038F058 + 0x185);
    pObj->field_0x60 = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                          lbl_8038F058 + 0x18F);
    pObj->field_0x74 = pObj->pLayout->findPane(lbl_8038F058 + 0x1A9);
    pObj->field_0x68 = pObj->pLayout->findPane(lbl_8038F058 + 0x1B3);
    pObj->field_0x64 = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                          lbl_8038F058 + 0x139);
    pObj->field_0x6C = pObj->pLayout->findPane(lbl_8038F058 + 0x1C1);
    pObj->field_0x78 = pObj->pLayout->findTextBox(lbl_8038F058 + 0x1D0);
    pObj->field_0x7C = pObj->pLayout->findTextBox(lbl_8038F058 + 0x1DA);
    pObj->field_0x70 = pObj->pLayout->findPane(lbl_8038F058 + 0x1E4);
    pObj->field_0x80 = pObj->pLayout->findPane(lbl_8038F058 + 0x1F4);
    pObj->field_0x84 = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                          lbl_8038F058 + 0x18F);
    pObj->field_0x290 = pObj->pLayout->findPane(lbl_8038F058 + 0x1FE);
    pObj->field_0x294 = pObj->pLayout->findPane(lbl_8038F058 + 0x20E);
    pObj->field_0x298 = pObj->pLayout->findPane(lbl_8038F058 + 0x21D);

    for (int i = 0; i < 10; i++) {
        sprintf(buf, lbl_8038F058 + 0x22D, i);
        pObj->entries[i].field_0x00 = pObj->pLayout->findPane(buf);
        sprintf(buf, lbl_8038F058 + 0x239, i);
        pObj->entries[i].field_0x04 = pObj->pLayout->findPane(buf);
        sprintf(buf, lbl_8038F058 + 0x249, i);
        pObj->entries[i].field_0x08 = pObj->pLayout->findPane(buf);
        sprintf(buf, lbl_8038F058 + 0x258, i);
        pObj->entries[i].field_0x0C = pObj->pLayout->findPane(buf);
        sprintf(buf, lbl_8038F058 + 0x265, i);
        pObj->entries[i].field_0x10 = pObj->pLayout->findPane(buf);
        sprintf(buf, lbl_8038F058 + 0x22D, i);
        pObj->entries[i].field_0x14 = pObj->entries[i].field_0x00;

        pObj->entries[i].field_0x18 = pObj->pLayout->createAnmObj(
            NULL, pAccessor, lbl_8038F058 + 0x273);
        pObj->entries[i].field_0x1C = pObj->pLayout->createAnmObj(
            NULL, pAccessor, lbl_8038F058 + 0x289);
        pObj->entries[i].field_0x20 = pObj->pLayout->createAnmObj(
            NULL, pAccessor, lbl_8038F058 + 0x2A3);
        pObj->entries[i].field_0x24 = pObj->pLayout->createAnmObj(
            NULL, pAccessor, lbl_8038F058 + 0x2BC);
        pObj->entries[i].field_0x28 = pObj->pLayout->createAnmObj(
            NULL, pAccessor, lbl_8038F058 + 0x2D7);
        pObj->entries[i].field_0x2C = pObj->pLayout->createAnmObj(
            NULL, pAccessor, lbl_8038F058 + 0x2F3);
    }

    pObj->field_0x29C = pObj->pLayout->findPane(lbl_8038F058 + 0x30D);
    pObj->field_0x2A0 = pObj->pLayout->findPane(lbl_8038F058 + 0x31B);
    pObj->field_0x2A4 = pObj->pLayout->findPane(lbl_8038F058 + 0x326);
    pObj->field_0x2AC = pObj->pLayout->findPane(lbl_8038F058 + 0x333);
    pObj->field_0x2CC = pObj->pLayout->findTextBox(lbl_8038F058 + 0x33D);
    pObj->field_0x2D0 = pObj->pLayout->findTextBox(lbl_8038F058 + 0x348);
    pObj->field_0x2D4 = pObj->pLayout->findTextBox(lbl_8038F058 + 0x353);
    pObj->field_0x2D8 = pObj->pLayout->findTextBox(lbl_8038F058 + 0x35E);
    pObj->field_0x2DC = pObj->pLayout->findTextBox(lbl_8038F058 + 0x369);
    pObj->field_0x2E0 = pObj->pLayout->findTextBox(lbl_8038F058 + 0x374);
    pObj->field_0x2E4 = pObj->pLayout->findTextBox(lbl_8038F058 + 0x37D);
    pObj->field_0x2E8 = pObj->pLayout->findTextBox(lbl_8038F058 + 0x386);
    pObj->field_0x2EC = pObj->pLayout->findTextBox(lbl_8038F058 + 0x390);
    pObj->field_0x2B4 = pObj->pLayout->findPane(lbl_8038F058 + 0x39A);
    pObj->field_0x2C4 = pObj->pLayout->findPane(lbl_8038F058 + 0x3A7);
    pObj->field_0x2C8 = pObj->pLayout->findPane(lbl_8038F058 + 0x3B2);
    pObj->field_0x2BC = pObj->pLayout->findPane(lbl_8038F058 + 0x3BC);

    pObj->pLayout->findTextBox(lbl_8038F058 + 0x3C9)
        ->setMessage(pMessage, 0x5A5C, 1, 0);
    pObj->pLayout->findTextBox(lbl_8038F058 + 0x3D6)
        ->setMessage(pMessage, 0x5A5C, 1, 0);
    pObj->pLayout->findTextBox(lbl_8038F058 + 0x3E3)
        ->setMessage(pMessage, 0x5BCC, 0, 0);
    pObj->pLayout->findTextBox(lbl_8038F058 + 0x3ED)
        ->setMessage(pMessage, 0x5BCC, 0, 0);
    pObj->pLayout->findTextBox(lbl_8038F058 + 0x3F7)
        ->setMessage(pMessage, 0x5BCD, 0, 0);
    pObj->pLayout->findTextBox(lbl_8038F058 + 0x400)
        ->setMessage(pMessage, 0x5BCD, 0, 0);
}

