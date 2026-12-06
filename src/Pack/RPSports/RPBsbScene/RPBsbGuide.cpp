#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>

// Extern Functions
extern "C" void* __nwa__FUl(u32 size);
extern "C" void fn_801C46AC(void* pObj);
extern "C" void __dl__FPv(void* pObj);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int flag);

// Extern Data
extern f32 lbl_804C3E30;
extern f32 lbl_804C3E64;
extern f32 lbl_804C3E50;
extern u8 lbl_803C7628[];

/**
 * @brief Object operated on by fn_8028C3F4
 */
struct Unk8028C3F4 {
    void* unk00;    // at 0x00
    u8 pad04[0x28]; // at 0x04
    f32 unk2C;      // at 0x2C
    s32 unk30;      // at 0x30
    s32 unk34;      // at 0x34
    u8 unk38;       // at 0x38
    u8 unk39;       // at 0x39
};

/**
 * @brief Object operated on by the update functions of this unit
 */
struct Unk8028D720 {
    u8 pad00[0x4];   // at 0x00
    RPSysLayout* unk04; // at 0x04
    u8 pad08[0x18];  // at 0x08
    s32 unk20;       // at 0x20
    u8 unk24;        // at 0x24
    u8 pad25[0x3];   // at 0x25
    u8 unk28;        // at 0x28
    s32 unk2C;       // at 0x2C
};

/**
 * @brief Pane object whose flag byte at 0xB7 is cleared by fn_8028D738
 */
struct Unk8028D738Pane {
    u8 pad00[0xB7]; // at 0x00
    u8 unkB7;       // at 0xB7
};

/**
 * @brief Sub-object operated on by fn_8028D738
 */
struct Unk8028D738Sub {
    Unk8028D738Pane* unk00; // at 0x00
    Unk8028D738Pane* unk04; // at 0x04
    Unk8028D738Pane* unk08; // at 0x08
    Unk8028D738Pane* unk0C; // at 0x0C
    Unk8028D738Pane* unk10; // at 0x10
    Unk8028D738Pane* unk14; // at 0x14
    Unk8028D738Pane* unk18; // at 0x18
};

/**
 * @brief Object operated on by fn_8028D738
 */
struct Unk8028D738 {
    u8 pad00[0xC];         // at 0x00
    Unk8028D738Sub* unk0C; // at 0x0C
    u8 pad10[0x14];        // at 0x10
    s32 unk24;             // at 0x24
    u8 unk28;              // at 0x28
    u8 unk29;              // at 0x29
    u8 pad2A[0x2];         // at 0x2A
    f32 unk2C;             // at 0x2C
    f32 unk30;             // at 0x30
};

/**
 * @brief Object operated on by fn_8028DD94
 */
struct Unk8028DD94 {
    u8 pad00[0x20]; // at 0x00
    s32 unk20;      // at 0x20
    u8 unk24;       // at 0x24
    u8 pad25[0x3];  // at 0x25
    s32 unk28;      // at 0x28
    s32 unk2C;      // at 0x2C
};

/**
 * @brief Object operated on by the allocation functions of this unit
 */
struct Unk8028D940 {
    u8 pad00[0x8]; // at 0x00
    void* unk08;   // at 0x08
    void* unk0C;   // at 0x0C
    void* unk10;   // at 0x10
};

/**
 * @brief Constructor
 *
 * @param pObj Object to construct
 */
extern "C" Unk8028C3F4* fn_8028C3F4(Unk8028C3F4* pObj) {
    fn_801C46AC(pObj);
    pObj->unk2C = lbl_804C3E30;
    pObj->unk00 = lbl_803C7628;
    pObj->unk30 = 0;
    pObj->unk34 = 0;
    pObj->unk38 = 0;
    pObj->unk39 = 1;
    return pObj;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_8028CC88() {}

/**
 * @brief Resets the object and its panes
 */
extern "C" void fn_8028D738(Unk8028D738* pObj) {
    f32 b;
    f32 a;

    a = lbl_804C3E64;
    b = lbl_804C3E50;
    pObj->unk2C = a;
    pObj->unk28 = 0;
    pObj->unk29 = 0;
    pObj->unk24 = 0;
    pObj->unk30 = b;
    pObj->unk0C->unk00->unkB7 &= ~1;
    pObj->unk0C->unk04->unkB7 &= ~1;
    pObj->unk0C->unk08->unkB7 &= ~1;
    pObj->unk0C->unk0C->unkB7 &= ~1;
    pObj->unk0C->unk10->unkB7 &= ~1;
    pObj->unk0C->unk14->unkB7 &= ~1;
    pObj->unk0C->unk18->unkB7 &= ~1;
}

/**
 * @brief Draws the layout when the flag at 0x28 is set
 */
extern "C" void fn_8028D720(Unk8028D720* pObj) {
    if (pObj->unk28) {
        pObj->unk04->draw();
    }
}

/**
 * @brief Allocates the buffers of the object
 */
extern "C" void fn_8028D940(Unk8028D940* pObj) {
    pObj->unk08 = __nwa__FUl(0x20);
    pObj->unk0C = __nwa__FUl(0x1C);
    pObj->unk10 = __nwa__FUl(0x14);
}

/**
 * @brief Deleting destructor
 *
 * @param pObj Object
 * @param freeFlag Delete flag
 * @return Object
 */
extern "C" void* fn_8028D98C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }
        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Draws the layout when the flag at 0x24 is set
 */
extern "C" void fn_8028DD7C(Unk8028D720* pObj) {
    if (pObj->unk24) {
        pObj->unk04->draw();
    }
}

/**
 * @brief Resets the state of the object
 */
extern "C" void fn_8028DD94(Unk8028DD94* pObj) {
    pObj->unk28 = -1;
    pObj->unk24 = 0;
    pObj->unk20 = 0;
    pObj->unk2C = 0;
}

/**
 * @brief Allocates the buffers of the object
 */
extern "C" void fn_8028DECC(Unk8028D940* pObj) {
    pObj->unk08 = __nwa__FUl(4);
    pObj->unk0C = __nwa__FUl(4);
    pObj->unk10 = __nwa__FUl(0);
}

/**
 * @brief Deleting destructor
 *
 * @param pObj Object
 * @param freeFlag Delete flag
 * @return Object
 */
extern "C" void* fn_8028DF18(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }
        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }
    return pObj;
}
