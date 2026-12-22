// Behaviour-equivalent tier: refreshes the kokeshi materials of the batting
// scene. It settles the avatar bodies and the score objects, reads each
// avatar's favourite colour, then pushes that colour and the models' own
// colours to the kokeshi manager for every model in the scene.
#include <types.h>

#include <revolution/GX/GXTypes.h>

extern "C" void fn_802729E4(void* pObj);
extern "C" s32 fn_80271EE8(void* pObj);
extern "C" void fn_802577A4(void* pObj);
extern "C" u32 fn_801C1444(void* pModel);
extern "C" u32 fn_801C143C(void* pModel);
extern "C" GXColor GetFavoriteColor__11RPSysAvatarCFv(void* pAvatar);
extern "C" void SetMatColor__19RPSysKokeshiManagerFP10RPGrpModel8_GXColor8_GXColor(
    void* pMgr, void* pModel, GXColor color1, GXColor color2);

// Extern Data
extern "C" void* spInstance__19RPSysKokeshiManager;

/**
 * @brief Object with a virtual table at the start
 */
struct UnkA {
    virtual void VF_08(); // at 0x8
    virtual void VF_0C(); // at 0xC
    virtual void VF_10(); // at 0x10
    virtual void VF_14(); // at 0x14
};

/**
 * @brief Object whose virtual table sits at 0x28
 */
struct UnkBBase {
    u8 pad_00[0x28]; // at 0x0
};

/**
 * @brief Kokeshi element: the avatar's model at 0x40 and a per-element value at 0x110
 */
struct UnkB : UnkBBase {
    virtual void VF_08(); // at 0x8
    virtual void VF_0C(); // at 0xC
    virtual void VF_10(); // at 0x10
    virtual void VF_14(); // at 0x14
    virtual void VF_18(); // at 0x18
    virtual void VF_1C(); // at 0x1C
    virtual void VF_20(); // at 0x20
    virtual void VF_24(); // at 0x24
    virtual void VF_28(); // at 0x28
    virtual void VF_2C(); // at 0x2C

    u8 pad_2C[0x40 - 0x2C]; // at 0x2C
    struct UnkModel* pModel; // at 0x40
    u8 pad_44[0x110 - 0x44]; // at 0x44
    u32 field110;            // at 0x110
};

/**
 * @brief Model handled by the kokeshi manager
 */
struct UnkModel {
    u8 pad_00[0x9C];  // at 0x0
    u32 field9C;      // at 0x9C
    GXColor colorA0;  // at 0xA0
    u8 pad_A4[0x4];   // at 0xA4
    u32 handleA8;     // at 0xA8
};

/**
 * @brief Holds the pointer that fn_802577A4 is given
 */
struct Unk100 {
    void* field00; // at 0x0
};

/**
 * @brief Object handled by this unit
 */
struct Unk802519F4 {
    u8 pad_000[0x100];         // at 0x0
    Unk100* mp100;             // at 0x100
    u8 pad_104[0x128 - 0x104]; // at 0x104
    UnkA* mp128;               // at 0x128
    u8 pad_12C[0x27C - 0x12C]; // at 0x12C
    UnkA* mp27C;               // at 0x27C
    UnkA* mp280;               // at 0x280
    UnkA* mp284;               // at 0x284
    UnkA* mp288;               // at 0x288
    UnkA* mp28C;               // at 0x28C
    UnkA* mp290;               // at 0x290
    UnkA* mp294;               // at 0x294
    UnkB* mp298[2];            // at 0x298
    UnkB* mp2A0;               // at 0x2A0
    UnkB* mp2A4;               // at 0x2A4
    UnkB* mp2A8;               // at 0x2A8
    UnkB* mp2AC;               // at 0x2AC
    u8 pad_2B0[0x2BC - 0x2B0]; // at 0x2B0
    UnkA* mp2BC;               // at 0x2BC
};

/**
 * @brief Stride between the kokeshi rows of the first pair (0x4F0 bytes)
 */
static const u32 kStrideWide = 0x4F0;

/**
 * @brief Stride between the kokeshi rows of the second pair (0x414 bytes)
 */
static const u32 kStrideNarrow = 0x414;

/**
 * @brief Updates the material colours of one kokeshi model
 *
 * @param pModel Model
 * @param color Colour of the avatar
 */
static void UpdateKokeshi(UnkModel* pModel, GXColor color) {
    GXColor modelColor = pModel->colorA0;

    if (pModel->handleA8 != 0) {
        SetMatColor__19RPSysKokeshiManagerFP10RPGrpModel8_GXColor8_GXColor(
            spInstance__19RPSysKokeshiManager, (void*)pModel->handleA8, color,
            modelColor);
    }

    if (fn_801C1444(pModel) != 0) {
        SetMatColor__19RPSysKokeshiManagerFP10RPGrpModel8_GXColor8_GXColor(
            spInstance__19RPSysKokeshiManager, (void*)fn_801C1444(pModel),
            color, modelColor);
    }

    if (fn_801C143C(pModel) != 0) {
        SetMatColor__19RPSysKokeshiManagerFP10RPGrpModel8_GXColor8_GXColor(
            spInstance__19RPSysKokeshiManager, (void*)fn_801C143C(pModel),
            color, modelColor);
    }
}

/**
 * @brief Updates the colours of every model in one row of nine
 *
 * @param pFirst First element of the row
 * @param stride Byte distance from one element to the next
 * @param color Colour of the avatar
 */
static void UpdateRow(UnkB* pFirst, u32 stride, GXColor color) {
    UnkB* pB = pFirst;

    for (int i = 0; i < 9; i++) {
        UpdateKokeshi(pB->pModel, color);
        pB = (UnkB*)((u8*)pB + stride);
    }
}

/**
 * @brief Updates the colors of the kokeshi models
 *
 * @param pObj Object
 */
extern "C" void fn_80251BC8(Unk802519F4* pObj) {
    u32 vals[2];
    GXColor color1;
    GXColor color2;

    fn_802729E4(pObj);

    pObj->mp128->VF_10();

    for (int row = 0; row < 2; row++) {
        UnkB* pB = (row == 0) ? pObj->mp2A0 : pObj->mp2A4;

        for (int j = 0; j < 9; j++) {
            pB->VF_28();
            pB = (UnkB*)((u8*)pB + kStrideWide);
        }
    }

    for (int i = 0; i < 2; i++) {
        pObj->mp298[i]->VF_28();
    }

    pObj->mp280->VF_10();
    pObj->mp284->VF_10();
    pObj->mp27C->VF_10();

    vals[0] = (pObj->mp2A0->pModel->field9C >> 18) & 0xF;
    vals[1] = (pObj->mp2A4->pModel->field9C >> 18) & 0xF;

    for (int row = 0; row < 2; row++) {
        UnkB* pB = (row == 0) ? pObj->mp2A8 : pObj->mp2AC;

        for (int j = 0; j < 9; j++) {
            pB->field110 = vals[row];
            pB->VF_28();
            pB = (UnkB*)((u8*)pB + kStrideNarrow);
        }
    }

    color1 = GetFavoriteColor__11RPSysAvatarCFv(pObj->mp2A0->pModel);
    color2 = GetFavoriteColor__11RPSysAvatarCFv(pObj->mp2A4->pModel);

    UpdateRow(pObj->mp2A8, kStrideNarrow, color1);
    UpdateRow(pObj->mp2AC, kStrideNarrow, color2);
    UpdateRow(pObj->mp2A0, kStrideWide, color1);
    UpdateRow(pObj->mp2A4, kStrideWide, color2);

    UpdateKokeshi(pObj->mp298[0]->pModel, color1);
    UpdateKokeshi(pObj->mp298[1]->pModel, color2);

    pObj->mp288->VF_10();
    pObj->mp28C->VF_10();
    pObj->mp294->VF_10();
    pObj->mp290->VF_10();

    if (fn_80271EE8(pObj) != 0) {
        fn_802577A4(pObj->mp100->field00);
    }
}
