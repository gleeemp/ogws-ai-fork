#include <types.h>

#include <revolution/GX/GXTypes.h>

// Extern Functions
extern "C" void fn_80272908(void* pObj);
extern "C" void fn_80265498(void* pObj);
extern "C" void fn_80289FCC(void* pObj);
extern "C" void fn_8028A21C(void* pObj);
extern "C" void fn_802729E4(void* pObj);
extern "C" void fn_80272A5C(void* pObj);
extern "C" void fn_8025749C(void* pStack, void* pArg);
extern "C" void* fn_80268A30(void* pObj);
extern "C" void fn_80268894(void* pObj, void* pArg);
extern "C" void* fn_8026DB18(void* pObj, void* pArg);
extern "C" void* fn_8026CEA0(void* pObj);
extern "C" void* fn_8026563C(void* pObj);
extern "C" void fn_802655A0(void* pObj, void* pArg);
extern "C" void* fn_8028A030(void* pObj);
extern "C" void fn_80289FE8(void* pObj, void* pArg);
extern "C" void* fn_8028A28C(void* pObj);
extern "C" void fn_8028A244(void* pObj, void* pArg);
extern "C" void fn_802512FC(void* pObj, void* pArg);
extern "C" void fn_80251104(void* pObj, void* pArg);
extern "C" void fn_80250F60(void* pObj, void* pArg);
extern "C" void fn_8026DFB0(void* pObj, void* pArg);
extern "C" void fn_80250C64(void* pObj, void* pArg);
extern "C" void* fn_80254340(void* pObj);
extern "C" void* fn_8027FB5C(void* pObj);
extern "C" void fn_802848E0(void* pObj);
extern "C" void fn_80257738(void* pObj, int arg);
extern "C" void* fn_8027BE40(void* pObj);
extern "C" void* fn_802759E4(void* pObj);
extern "C" void* fn_8027D300(void* pObj);
extern "C" void fn_8027CBC4(void* pObj, int idx, void* pArg);
extern "C" void fn_8027CBB4(void* pObj, int idx, void* pArg);
extern "C" void* fn_8027DC80(void* pObj);
extern "C" void* fn_8027508C(void* pObj, u32 arg);
extern "C" void fn_80274EDC(void* pObj, void* pArg);
extern "C" void* fn_8028C3F4(void* pObj);
extern "C" void* fn_8028BAD8(void* pObj);
extern "C" void fn_80257794(void* pObj, int idx, void* pArg);
extern "C" void fn_80257784(void* pObj, int idx, void* pArg);
extern "C" void fn_80256890(void* pObj);
extern "C" u32 fn_801F841C(u32 handle);
extern "C" u32 fn_801F9390(void* pObj, int idx);
extern "C" void fn_801BFE4C(void* pNode);
extern "C" s32 fn_80271EE8(void* pObj);
extern "C" void fn_802577A4(void* pObj);
extern "C" u32 fn_801C1444(void* pModel);
extern "C" u32 fn_801C143C(void* pModel);
extern "C" GXColor GetFavoriteColor__11RPSysAvatarCFv(void* pAvatar);
extern "C" void SetMatColor__19RPSysKokeshiManagerFP10RPGrpModel8_GXColor8_GXColor(
    void* pMgr, void* pModel, GXColor color1, GXColor color2);

// Extern Data
extern "C" void* spInstance__19RPSysKokeshiManager;
extern "C" void* lbl_804BF740;
extern "C" void* lbl_804BF840;
extern "C" f32 lbl_804C32C4;
extern "C" f32 lbl_804C32B8;
extern "C" u32 lbl_803C5260[];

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
 * @brief Object with a virtual table after a non-virtual base
 */
struct UnkBBase {
    u8 pad_00[0x28]; // at 0x0
};

/**
 * @brief Object whose virtual table sits at 0x28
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
};

/**
 * @brief Model handled by this unit
 */
struct UnkModel {
    u8 pad_00[0x9C];  // at 0x0
    u32 field9C;      // at 0x9C
    GXColor colorA0;  // at 0xA0
    u8 pad_A4[0x4];   // at 0xA4
    u32 handleA8;     // at 0xA8
};


/**
 * @brief Object created by fn_80252374 at 0x118
 */
struct Unk118 {
    u8 pad000[0xF0];     // at 0x0
    void* fieldF0;       // at 0xF0
    u8 pad0F4[0x180 - 0xF4]; // at 0xF4
    u32 field180;        // at 0x180
};

/**
 * @brief Object created by fn_80252374 at 0x12C and 0x130
 */
struct Unk12C {
    u8 pad00[0x4];       // at 0x0
    void* field04;       // at 0x4
    u8 pad08[0x10 - 0x8]; // at 0x8
    void* field10;       // at 0x10
    u8 pad14[0x34 - 0x14]; // at 0x14
    u32 field34;         // at 0x34
    u8 pad38[0x44 - 0x38]; // at 0x38
    void* field44;       // at 0x44
    u8 pad48[0x4];       // at 0x48
    u8 field4C;          // at 0x4C
};

/**
 * @brief Object created by fn_80252374 at 0x12C or 0x130, 0x88 bytes
 */
struct Unk88 {
    u8 pad00[0x44];      // at 0x0
    void* field44;       // at 0x44
};

/**
 * @brief Object created by fn_80252374 at 0x2B0
 */
struct Unk2B0 {
    u8 pad00[0x48];      // at 0x0
    void* field48;       // at 0x48
};

/**
 * @brief Object created by fn_80252374 at 0x2B4
 */
struct Unk2B4 {
    u8 pad00[0x3C];      // at 0x0
    void* field3C;       // at 0x3C
};

/**
 * @brief Object created by fn_80252374 at 0x2BC
 */
struct Unk2BC {
    u32 field00;         // at 0x0
    u8 pad04[0x10];      // at 0x4
    u32 field14;         // at 0x14
    f32 field18;         // at 0x18
    u8 pad1C[0x8];       // at 0x1C
    u32 field24;         // at 0x24
    void* field28;       // at 0x28
};

/**
 * @brief Object with the virtual interface used by fn_80252374
 */
struct UnkVirtual {
    virtual void v0(); // at 0x8
    virtual void v1(); // at 0xC
    virtual void v2(); // at 0x10
    virtual void v3(); // at 0x14
};

/**
 * @brief Object whose virtual table sits at 0x28
 */
struct UnkVirtual28 {
    u8 pad00[0x28];    // at 0x0
    virtual void v0(); // at 0x8
    virtual void v1(); // at 0xC
    virtual void v2(); // at 0x10
    virtual void v3(); // at 0x14
    virtual void v4(void* pArg); // at 0x18
};

/**
 * @brief Object at 0x128
 */
struct Unk94 {
    u8 pad00[0x18]; // at 0x0
    f32 field18;    // at 0x18
    f32 field1C;    // at 0x1C
    f32 field20;    // at 0x20
};

/**
 * @brief Object at 0x27C
 */
struct Unk30 {
    u8 pad00[0x14]; // at 0x0
    void* field14;  // at 0x14
};

/**
 * @brief Object at 0x284
 */
struct Unk80 {
    u8 pad00[0x7C]; // at 0x0
    void* field7C;  // at 0x7C
};

/**
 * @brief Object at 0x2A0 and 0x2A4
 */
struct Unk2A0 {
    u8 pad00[0x34]; // at 0x0
    void* field34;  // at 0x34
    u8 pad38[0x4];  // at 0x38
    void* field3C;  // at 0x3C
};

/**
 * @brief Object handled by this unit
 */
struct Unk802519F4 {
    u8 pad_000[0x100]; // at 0x0
    void* mp100;       // at 0x100
    u8 pad_104[0x4];   // at 0x104
    u32 field108;      // at 0x108
    u8 pad_10C[0x4];   // at 0x10C
    void* mp110;       // at 0x110
    void* mp114;       // at 0x114
    Unk118* mp118;     // at 0x118
    u8 pad_11C[0xC];   // at 0x11C
    void* mp128;       // at 0x128
    Unk12C* mp12C;     // at 0x12C
    Unk12C* mp130;     // at 0x130
    u8 pad_134[0x278 - 0x134]; // at 0x134
    void* mp278;       // at 0x278
    void* mp27C;       // at 0x27C
    void* mp280;       // at 0x280
    void* mp284;       // at 0x284
    void* mp288;       // at 0x288
    void* mp28C;       // at 0x28C
    void* mp290;       // at 0x290
    void* mp294;       // at 0x294
    void* mp298[2];    // at 0x298
    void* mp2A0;       // at 0x2A0
    void* mp2A4;       // at 0x2A4
    void* mp2A8;       // at 0x2A8
    void* mp2AC;       // at 0x2AC
    Unk2B0* mp2B0;     // at 0x2B0
    Unk2B4* mp2B4;     // at 0x2B4
    void* mp2B8;       // at 0x2B8
    Unk2BC* mp2BC;     // at 0x2BC
};

/**
 * @brief Resets the objects handled by this unit
 *
 * @param pObj Object
 */
extern "C" void fn_802519F4(Unk802519F4* pObj) {
    int i;

    fn_80272908(pObj);

    ((UnkA*)pObj->mp128)->VF_14();

    for (i = 0; i < 2; i++) {
        UnkB* pB = (UnkB*)(i == 0 ? pObj->mp2A0 : pObj->mp2A4);

        for (int j = 0; j < 9; j++) {
            pB->VF_2C();
            pB = (UnkB*)((u8*)pB + 0x4F0);
        }
    }

    for (i = 0; i < 2; i++) {
        ((UnkB*)pObj->mp298[i])->VF_2C();
    }

    ((UnkA*)pObj->mp280)->VF_14();
    ((UnkA*)pObj->mp284)->VF_14();
    ((UnkA*)pObj->mp27C)->VF_14();
    ((UnkA*)pObj->mp290)->VF_14();
    ((UnkA*)pObj->mp288)->VF_14();
    ((UnkA*)pObj->mp28C)->VF_14();
    ((UnkA*)pObj->mp294)->VF_14();
    ((UnkA*)pObj->mp2BC)->VF_14();

    for (i = 0; i < 2; i++) {
        UnkB* pB = (UnkB*)(i == 0 ? pObj->mp2A8 : pObj->mp2AC);

        for (int j = 0; j < 9; j++) {
            pB->VF_2C();
            pB = (UnkB*)((u8*)pB + 0x414);
        }
    }

    fn_80265498(pObj->mp2B0);
    fn_80289FCC(pObj->mp2B4);
    fn_8028A21C(pObj->mp2B8);
}

/**
 * @brief Updates the material colors of one kokeshi model
 *
 * @param pModel Model
 * @param color Color of the avatar
 */
static inline void UpdateKokeshi(UnkModel* pModel, GXColor color) {
    GXColor modelColor = pModel->colorA0;

    if (pModel->handleA8 != 0) {
        SetMatColor__19RPSysKokeshiManagerFP10RPGrpModel8_GXColor8_GXColor(
            spInstance__19RPSysKokeshiManager, (void*)pModel->handleA8, color,
            modelColor);
    }

    if (fn_801C1444(pModel) != 0) {
        SetMatColor__19RPSysKokeshiManagerFP10RPGrpModel8_GXColor8_GXColor(
            spInstance__19RPSysKokeshiManager, (void*)fn_801C1444(pModel), color,
            modelColor);
    }

    if (fn_801C143C(pModel) != 0) {
        SetMatColor__19RPSysKokeshiManagerFP10RPGrpModel8_GXColor8_GXColor(
            spInstance__19RPSysKokeshiManager, (void*)fn_801C143C(pModel), color,
            modelColor);
    }
}

/**
 * @brief Updates the colors of the kokeshi models
 *
 * @param pObj Object
 */
extern "C" void fn_80251BC8(Unk802519F4* pObj) {
    int i;
    int j;
    u32 vals[2];
    GXColor color1;
    GXColor color2;

    fn_802729E4(pObj);

    ((UnkA*)pObj->mp128)->VF_10();

    for (i = 0; i < 2; i++) {
        UnkB* pB = (UnkB*)(i == 0 ? pObj->mp2A0 : pObj->mp2A4);

        for (j = 0; j < 9; j++) {
            pB->VF_28();
            pB = (UnkB*)((u8*)pB + 0x4F0);
        }
    }

    for (i = 0; i < 2; i++) {
        ((UnkB*)pObj->mp298[i])->VF_28();
    }

    ((UnkA*)pObj->mp280)->VF_10();
    ((UnkA*)pObj->mp284)->VF_10();
    ((UnkA*)pObj->mp27C)->VF_10();

    vals[0] = (*(u32*)(*(u8**)((u8*)pObj->mp2A0 + 0x40) + 0x9C) >> 18) & 0xF;
    vals[1] = (*(u32*)(*(u8**)((u8*)pObj->mp2A4 + 0x40) + 0x9C) >> 18) & 0xF;

    for (i = 0; i < 2; i++) {
        UnkB* pB = (UnkB*)(i == 0 ? pObj->mp2A8 : pObj->mp2AC);

        for (j = 0; j < 9; j++) {
            *(u32*)((u8*)pB + 0x110) = vals[i];
            pB->VF_28();
            pB = (UnkB*)((u8*)pB + 0x414);
        }
    }

    color1 = GetFavoriteColor__11RPSysAvatarCFv(
        *(void**)((u8*)pObj->mp2A0 + 0x40));
    color2 = GetFavoriteColor__11RPSysAvatarCFv(
        *(void**)((u8*)pObj->mp2A4 + 0x40));

    GXColor matColor1 = color1;
    GXColor matColor2 = color2;

    for (i = 0; i < 9; i++) {
        UpdateKokeshi(*(UnkModel**)((u8*)pObj->mp2A8 + i * 0x414 + 0x40),
                      matColor1);
    }

    for (i = 0; i < 9; i++) {
        UpdateKokeshi(*(UnkModel**)((u8*)pObj->mp2AC + i * 0x414 + 0x40),
                      matColor2);
    }

    for (i = 0; i < 9; i++) {
        UpdateKokeshi(*(UnkModel**)((u8*)pObj->mp2A0 + i * 0x4F0 + 0x40),
                      matColor1);
    }

    for (i = 0; i < 9; i++) {
        UpdateKokeshi(*(UnkModel**)((u8*)pObj->mp2A4 + i * 0x4F0 + 0x40),
                      matColor2);
    }

    UpdateKokeshi(*(UnkModel**)((u8*)pObj->mp298[0] + 0x40), matColor1);
    UpdateKokeshi(*(UnkModel**)((u8*)pObj->mp298[1] + 0x40), matColor2);

    ((UnkA*)pObj->mp288)->VF_10();
    ((UnkA*)pObj->mp28C)->VF_10();
    ((UnkA*)pObj->mp294)->VF_10();
    ((UnkA*)pObj->mp290)->VF_10();

    if (fn_80271EE8(pObj) != 0) {
        fn_802577A4(*(void**)pObj->mp100);
    }
}

/**
 * @brief Constructs the object
 *
 * @param pObj Object
 * @param pArg Argument object
 */
extern "C" void fn_80252374(Unk802519F4* pObj, u8* pArg) {
    int i;
    u8 stackObj[0x1C];
    void* p;
    void* pInner = *(void**)pArg;
    Unk118* p118;

    fn_80272A5C(pObj);

    fn_8025749C(stackObj, pInner);

    p118 = (Unk118*)::operator new(0x18C);
    if (p118 != NULL) {
        p118 = (Unk118*)fn_80268A30(p118);
    }
    pObj->mp118 = p118;
    fn_80268894(pObj->mp118, stackObj);
    pObj->mp118->fieldF0 = pObj;

    void* pMgr = lbl_804BF740;
    u32 h0 = fn_801F9390(pMgr, 0);
    u32 h1 = fn_801F9390(pMgr, 1);

    if (fn_80271EE8(pObj) != 0) {
        if ((pObj->mp12C = (Unk12C*)::operator new(0x50)) != NULL) {
            pObj->mp12C = (Unk12C*)fn_8026DB18(pObj->mp12C, pObj->mp110);
        }
        pObj->mp12C->field4C = (u8)fn_801F841C(h0);

        if ((pObj->mp130 = (Unk12C*)::operator new(0x50)) != NULL) {
            pObj->mp130 = (Unk12C*)fn_8026DB18(pObj->mp130, pObj->mp114);
        }
        pObj->mp130->field4C = (u8)fn_801F841C(h1);
    } else {
        Unk12C** pp12C = &pObj->mp12C;

        for (i = 0; i < 2; i++) {
            if (pArg[i * 8 + 0x1C + 6] != 0) {
                Unk88* p88 = (Unk88*)::operator new(0x88);
                if (p88 != NULL) {
                    p88 = (Unk88*)fn_8026CEA0(p88);
                }
                *pp12C = (Unk12C*)p88;
                p88->field44 = pObj->mp118;
            } else {
                if ((*pp12C = (Unk12C*)::operator new(0x50)) != NULL) {
                    *pp12C = (Unk12C*)fn_8026DB18(*pp12C, pObj->mp110);
                }
                (*pp12C)->field4C = (u8)fn_801F841C(h0);
            }
            pp12C++;
        }
    }

    pObj->mp12C->field04 = pArg;
    pObj->mp12C->field34 = 0;
    pObj->mp130->field04 = pArg;
    pObj->mp130->field34 = 1;

    pObj->mp2B0 = (Unk2B0*)::operator new(0xE0);
    if (pObj->mp2B0 != NULL) {
        pObj->mp2B0 = (Unk2B0*)fn_8026563C(pObj->mp2B0);
    }
    fn_802655A0(pObj->mp2B0, pInner);
    pObj->mp2B0->field48 = pObj->mp118;

    pObj->mp2B4 = (Unk2B4*)::operator new(0x40);
    if (pObj->mp2B4 != NULL) {
        pObj->mp2B4 = (Unk2B4*)fn_8028A030(pObj->mp2B4);
    }
    pObj->mp2B4->field3C = pObj;
    fn_80289FE8(pObj->mp2B4, pInner);

    p = ::operator new(0x44);
    if (p != NULL) {
        p = fn_8028A28C(p);
    }
    pObj->mp2B8 = p;
    fn_8028A244(pObj->mp2B8, pInner);

    fn_802512FC(pObj, pArg);
    fn_80251104(pObj, pArg);
    fn_80250F60(pObj, pArg);

    fn_8026DFB0(pObj->mp12C, pObj->mp298[0]);
    pObj->mp12C->field10 = pObj->mp298[1];
    fn_8026DFB0(pObj->mp130, pObj->mp298[1]);
    pObj->mp130->field10 = pObj->mp298[0];

    fn_80250C64(pObj, pArg);

    pObj->mp128 = (void*)::operator new(0x94);
    if (pObj->mp128 != NULL) {
        pObj->mp128 = fn_80254340(pObj->mp128);
    }
    ((UnkVirtual*)pObj->mp128)->v1();
    ((Unk94*)pObj->mp128)->field18 = lbl_804C32C4;
    ((Unk94*)pObj->mp128)->field1C = lbl_804C32C4;
    ((Unk94*)pObj->mp128)->field20 = lbl_804C32C4;

    pObj->mp278 = (void*)::operator new(0x1F4);
    if (pObj->mp278 != NULL) {
        pObj->mp278 = fn_8027FB5C(pObj->mp278);
    }
    ((UnkVirtual28*)pObj->mp278)->v4(pObj);

    if (fn_80271EE8(pObj) != 0) {
        fn_802848E0(lbl_804BF840);
        fn_80257738(pInner, 0);
    } else {
        fn_80257738(pInner, 1);
    }

    pObj->mp288 = (void*)::operator new(0x30);
    if (pObj->mp288 != NULL) {
        pObj->mp288 = fn_8027BE40(pObj->mp288);
    }
    ((UnkVirtual*)pObj->mp288)->v1();

    pObj->mp27C = (void*)::operator new(0x30);
    if (pObj->mp27C != NULL) {
        pObj->mp27C = fn_802759E4(pObj->mp27C);
    }
    ((UnkVirtual*)pObj->mp27C)->v1();
    ((Unk30*)pObj->mp27C)->field14 = pObj->mp288;

    pObj->mp28C = (void*)::operator new(0x58);
    if (pObj->mp28C != NULL) {
        pObj->mp28C = fn_8027D300(pObj->mp28C);
    }
    fn_8027CBC4(pObj->mp28C, 0, ((Unk2A0*)pObj->mp2A0)->field3C);
    fn_8027CBC4(pObj->mp28C, 1, ((Unk2A0*)pObj->mp2A4)->field3C);
    fn_8027CBB4(pObj->mp28C, 0, ((Unk2A0*)pObj->mp2A0)->field34);
    fn_8027CBB4(pObj->mp28C, 1, ((Unk2A0*)pObj->mp2A4)->field34);
    ((UnkVirtual*)pObj->mp28C)->v1();

    pObj->mp284 = (void*)::operator new(0x80);
    if (pObj->mp284 != NULL) {
        pObj->mp284 = fn_8027DC80(pObj->mp284);
    }
    ((UnkVirtual*)pObj->mp284)->v1();
    ((Unk80*)pObj->mp284)->field7C = pObj->mp28C;

    pObj->mp280 = (void*)::operator new(0x3C);
    if (pObj->mp280 != NULL) {
        pObj->mp280 = fn_8027508C(pObj->mp280, pObj->mp118->field180);
    }
    ((UnkVirtual*)pObj->mp280)->v1();
    fn_80274EDC(pObj->mp280, pObj->mp28C);

    pObj->mp294 = (void*)::operator new(0x3C);
    if (pObj->mp294 != NULL) {
        pObj->mp294 = fn_8028C3F4(pObj->mp294);
    }
    ((UnkVirtual*)pObj->mp294)->v1();

    pObj->mp290 = (void*)::operator new(0x3C);
    if (pObj->mp290 != NULL) {
        pObj->mp290 = fn_8028BAD8(pObj->mp290);
    }
    ((UnkVirtual*)pObj->mp290)->v1();

    fn_80257794(pInner, 0, ((Unk2A0*)pObj->mp2A0)->field3C);
    fn_80257794(pInner, 1, ((Unk2A0*)pObj->mp2A4)->field3C);
    fn_80257784(pInner, 0, ((Unk2A0*)pObj->mp2A0)->field34);
    fn_80257784(pInner, 1, ((Unk2A0*)pObj->mp2A4)->field34);
    fn_80256890(pInner);

    Unk2BC* pBC = (Unk2BC*)::operator new(0x2C);
    if (pBC != NULL) {
        fn_801BFE4C(pBC);
        pBC->field00 = (u32)lbl_803C5260;
        pBC->field14 = 0;
        pBC->field18 = lbl_804C32B8;
        pBC->field24 = 0;
        pBC->field28 = NULL;
    }
    pObj->mp2BC = pBC;
    pBC->field28 = pObj;
    pBC->field24 = pObj->field108;
}
