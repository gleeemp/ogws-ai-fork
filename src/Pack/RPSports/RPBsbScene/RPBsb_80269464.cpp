#include <Pack/types_pack.h>
#include <revolution/MTX.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPKernel/RPSysKokeshiOverloadInfo.h>
#include <Pack/RPKernel/RPSysEffectBase.h>

// Extern Functions
extern "C" void fn_801C48F4(void* pObj, void* pArg);
extern "C" void fn_801C4900(void* pObj, void* pArg);
extern "C" void fn_8025892C(void* pObj, void* pArg);
extern "C" void fn_8026EA24(void* pObj, int mode, f32 f1, f32 f2);
extern "C" void fn_8026E8EC(void* pObj, int mode, f32 f1, f32 f2);
extern "C" void fn_802631E4(void* pObj);
extern "C" void fn_801C4914(void* pObj);
extern "C" void fn_802734E0(void* pObj, int mode, f32 f1, u32 arg);
extern "C" f32 fn_80254A5C(void* pObj);
extern "C" f32 lbl_804BE214;
extern "C" f32 lbl_804BE210;
extern "C" f32 lbl_804C36F8;
extern "C" f32 lbl_804C36FC;
extern "C" f32 lbl_804C370C;
extern "C" f32 lbl_804BE238;
extern "C" f32 lbl_804BE218;
extern "C" f32 lbl_804BE21C;
extern "C" f32 lbl_804BE228;
extern "C" f32 lbl_804BE22C;
extern "C" f32 lbl_804C3700;
extern "C" f32 lbl_804C3704;
extern "C" f32 lbl_804C3708;
extern "C" u8 lbl_804A7484[];
extern "C" u8 lbl_804A7478[];
extern "C" s8 lbl_804BF7EC;
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pArg);
extern "C" void fn_801BEA7C();
extern "C" void fn_801BF308(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" void fn_80258978(void* pOut, void* pObj);
extern "C" void fn_80254AEC(void* pObj, void* pVec);
extern "C" void fn_802597F4(void* pObj);
extern "C" void fn_802592A4(void* pObj, RPSysKokeshiGenInfo* pGenInfo);
extern "C" void fn_80258838(void* pObj);
extern "C" void fn_8025967C(void* pObj);
extern "C" void fn_80258CF8(void* pObj, f32 arg);
extern "C" void fn_80259164(void* pObj, void* pVec, void* pArg);
extern "C" void fn_802590E0(void* pObj, f32 arg);
extern "C" void fn_80262EDC(void* pObj);
extern "C" void fn_802587FC(void* pSelf, u16* pOut);
extern "C" void fn_801C14EC(RPSysKokeshi* pObj, const RPSysKokeshiOverloadInfo* pOverloadInfo);
extern "C" void fn_801C144C(RPSysKokeshi* pObj);
extern "C" void fn_80263548(void* pObj);
extern "C" u32 fn_8026EC18(void* pObj, const void* pName);
extern "C" u16 fn_802597B0(void* pObj);
extern "C" void fn_80259784(void* pObj, u32 arg0, void* pArg1, u16 arg2);
extern "C" u8 lbl_804A749C[];
extern "C" u8 lbl_804A7490[];
extern "C" s8 lbl_804BF7ED;
extern "C" char lbl_8038CD60[];
extern "C" void* lbl_803C5D58[];
extern "C" f32 lbl_804BE224;
extern "C" f32 lbl_804BE230;
extern "C" f32 lbl_804BE234;
extern "C" void fn_80258A74(void* pObj);
extern "C" void fn_80262714(void* pObj);
extern "C" void fn_802587B8(void* pObj);
extern "C" void fn_80258768(void* pObj);
extern "C" void fn_80258978(void* pOut, void* pObj);

/**
 * @brief Virtual object with every vtable slot used by this unit
 */
struct UnkVt {
    virtual void VF_08();  // at 0x8
    virtual void VF_0C();  // at 0xC
    virtual void VF_10();  // at 0x10
    virtual void VF_14();  // at 0x14
    virtual void VF_18();  // at 0x18
    virtual void VF_1C();  // at 0x1C
    virtual void VF_20(u32 arg);  // at 0x20
    virtual void VF_24();  // at 0x24
    virtual void VF_28();  // at 0x28
    virtual void VF_2C(f32 arg);  // at 0x2C
    virtual void VF_30();  // at 0x30
    virtual void VF_34();  // at 0x34
    virtual void VF_38();  // at 0x38
    virtual void VF_3C();  // at 0x3C
    virtual void VF_40();  // at 0x40
    virtual void VF_44();  // at 0x44
    virtual void VF_48();  // at 0x48
    virtual f32 VF_4C();   // at 0x4C
    virtual void VF_50();  // at 0x50
    virtual void VF_54();  // at 0x54
    virtual void VF_58();  // at 0x58
    virtual void VF_5C();  // at 0x5C
    virtual void VF_60(void* pArg);  // at 0x60
    virtual void VF_64(f32 arg);  // at 0x64
    virtual void VF_68(f32 arg);  // at 0x68
    virtual void VF_6C();  // at 0x6C
    virtual void VF_70();  // at 0x70
    virtual void VF_74();  // at 0x74
    virtual void VF_78();  // at 0x78
    virtual void VF_7C();  // at 0x7C
    virtual void VF_80(void* pArg);  // at 0x80
    virtual void VF_84();  // at 0x84
    virtual void VF_88();  // at 0x88
};

/**
 * @brief Two-component float vector
 */
struct UnkVec2 {
    f32 x; // at 0x0
    f32 y; // at 0x4
};

/**
 * @brief Virtual object whose table pointer sits at 0x78
 */
struct UnkVt78 {
    u8 pad_00[0x78]; // at 0x0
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
    virtual void VF_30(); // at 0x30
    virtual void VF_34(); // at 0x34
    virtual void VF_38(); // at 0x38
    virtual void VF_3C(); // at 0x3C
    virtual void VF_40(); // at 0x40
    virtual void VF_44(); // at 0x44
    virtual void VF_48(void* pArg); // at 0x48
};

/**
 * @brief Sub-object allocated by the constructor at 0x258
 */
class Unk80269C80Sub {
public:
    Unk80269C80Sub();

private:
    u8 mData[0x38];
};

/**
 * @brief Sub-object allocated by the constructor at 0x250
 */
class Unk80269C80Helper {
public:
    Unk80269C80Helper(RPSysEffect* pEffect);

private:
    u8 mData[0x20];
};

/**
 * @brief Accessor for the protected animation member of the model
 */
class RPGrpModelAccessor : public RPGrpModel {
public:
    static RPGrpModelAnm* GetModelAnm(RPGrpModel* pModel) {
        return pModel->*(&RPGrpModelAccessor::mpModelAnm);
    }
};

/**
 * @brief Virtual view of the object whose table pointer sits at 0x28
 */
struct UnkVt28Base {
    u8 pad_00[0x28]; // at 0x0
};

struct UnkVt28 : UnkVt28Base {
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
    virtual void VF_30(); // at 0x30
    virtual void VF_34(); // at 0x34
    virtual void VF_38(); // at 0x38
    virtual void VF_3C(); // at 0x3C
    virtual void VF_40(); // at 0x40
    virtual void VF_44(); // at 0x44
    virtual void VF_48(); // at 0x48
    virtual void VF_4C(); // at 0x4C
    virtual void VF_50(); // at 0x50
    virtual void VF_54(); // at 0x54
    virtual void VF_58(); // at 0x58
    virtual void VF_5C(); // at 0x5C
    virtual void VF_60(); // at 0x60
    virtual void VF_64(f32 arg); // at 0x64
    virtual void VF_68(f32 arg); // at 0x68
};

/**
 * @brief Object handled by this unit
 */
struct Unk80269464 {
    u8 pad_00[0x28]; // at 0x0
    UnkVt mVt;       // at 0x28
    u8 pad_44[0x1C]; // at 0x2C
    void* mp48;      // at 0x48
    u8 pad_4C[0x4];  // at 0x4C
    UnkVt* mp50;     // at 0x50
    u8* mp54;        // at 0x54
    u8 pad_58[0x4];  // at 0x58
    UnkVt78* mp5C;   // at 0x5C
    u8 pad_60[0x1C]; // at 0x60
    u8* mp7C;        // at 0x7C
    u8 pad_80[0x74]; // at 0x80
    u8 mF4;          // at 0xF4
    u8 pad_F5[0x1];  // at 0xF5
    u8 mF6;          // at 0xF6
    u32 mF8;         // at 0xF8
    u32 mFC;         // at 0xFC
    u32 m100;        // at 0x100
    u8 pad_104[0x4]; // at 0x104
    u32 m108;        // at 0x108
    u32 m10C;        // at 0x10C
    u8 pad_110[0x8]; // at 0x110
    f32 m118;        // at 0x118
    u32 m11C;        // at 0x11C
    f32 m120;        // at 0x120
    u8 m124;         // at 0x124
    u8 pad_125[0x93]; // at 0x125
    u8 m1B8[0x24];   // at 0x1B8
    u8 m1DC[0x64];   // at 0x1DC
    UnkVt* mp240;    // at 0x240
    u8 pad_244[0xC]; // at 0x244
    void* mp250;     // at 0x250
    u8 pad_254[0x4]; // at 0x254
    void* mp258;     // at 0x258
    u8 pad_25C[0x1A0]; // at 0x25C
    u8 m3FC;         // at 0x3FC
    u8 pad_3FD[0x17]; // at 0x3FD
    u8 m414[0x20];   // at 0x414
    u8 m434[0x20];   // at 0x434
    u8 m454[0x20];   // at 0x454
    u8 m474;         // at 0x474
    u8 m475;         // at 0x475
    u8 pad_476[0x2]; // at 0x476
    f32 m478;        // at 0x478
    u8 pad_47C[0x8]; // at 0x47C
    u8 m484;         // at 0x484
    u8 m485;         // at 0x485
    u8 pad_486[0x2]; // at 0x486
    f32 m488;        // at 0x488
    u8 pad_48C[0x4]; // at 0x48C
    UnkVt* mp490;    // at 0x490
    f32 m494;        // at 0x494
};

/**
 * @brief Resets some state and updates the effect
 *
 * @param pObj Object
 */
extern "C" void fn_80269464(Unk80269464* pObj) {
    pObj->m124 = 1;
    pObj->m120 = lbl_804C36F8;

    if (pObj->mF6 != 0) {
        pObj->mp490->VF_10();
    }
}

/**
 * @brief Tail-calls fn_801C48F4 with the object and its member
 *
 * @param pObj Object
 */
extern "C" void fn_802696A4(Unk80269464* pObj) {
    fn_801C48F4(pObj, pObj->m414);
}

/**
 * @brief Tail-calls fn_801C4900 with the object and its member
 *
 * @param pObj Object
 */
extern "C" void fn_802696AC(Unk80269464* pObj) {
    fn_801C4900(pObj, pObj->m414);
}

extern "C" u32 fn_802696B4() {
    return 0;
}

extern "C" u32 fn_802696BC() {
    return 0;
}

extern "C" u32 fn_802696C4() {
    return 0;
}

extern "C" u32 fn_802696CC() {
    return 0;
}

extern "C" u32 fn_802696D4() {
    return 0;
}

extern "C" void fn_802696DC() {}

/**
 * @brief Updates the state of the object for this frame
 *
 * @param pObj Object
 */
extern "C" void fn_802696E0(Unk80269464* pObj) {
    Vec out;

    fn_80258A74(pObj);
    ((UnkVt28*)pObj)->VF_3C();
    ((UnkVt28*)pObj)->VF_40();
    fn_80262714(pObj);

    if (pObj->mF4 != 0) {
        ((UnkVt*)pObj->mp258)->VF_1C();
        fn_802587B8(pObj);
        fn_80258768(pObj);
    }

    pObj->mp240->VF_80(pObj->m1DC);
    pObj->mp240->VF_88();

    if (pObj->mF6 != 0) {
        if (pObj->mF4 != 0) {
            pObj->mp490->VF_20(0);
        } else {
            pObj->mp490->VF_20(1);
        }

        f32 f = pObj->mp50->VF_4C();
        f = lbl_804BE230 + f * (lbl_804BE234 - lbl_804BE230);
        UnkVec2 v;
        v.x = lbl_804BE224;
        v.y = lbl_804BE224;
        pObj->mp490->VF_60(&v);
        pObj->mp490->VF_2C(f);
        pObj->mp490->VF_80(pObj->m1DC);
        pObj->mp490->VF_88();
    }

    fn_80258978(&out, pObj);
    ((UnkVt78*)pObj->mp5C)->VF_48(&out);
}

/**
 * @brief Updates the effect state
 *
 * @param pObj Object
 */
extern "C" void fn_80269AA0(Unk80269464* pObj) {
    if (pObj->mF6 != 0) {
        pObj->mp490->VF_18();
    }
}

/**
 * @brief Resets a member and calls fn_8025892C
 *
 * @param pObj Object
 */
extern "C" void fn_80269AC4(Unk80269464* pObj) {
    fn_8025892C(pObj, pObj->m1B8);
    pObj->m3FC = 0;
}

/**
 * @brief Tail-calls fn_801C48F4 with the object and its member
 *
 * @param pObj Object
 */
extern "C" void fn_80269AFC(Unk80269464* pObj) {
    fn_801C48F4(pObj, pObj->m414);
}

/**
 * @brief Reinitializes the object state
 *
 * @param pObj Object
 */
extern "C" void fn_80269B04(Unk80269464* pObj) {
    fn_802631E4(pObj);
    fn_801C4914(pObj);

    f32 val494;
    f32 val120;
    f32 val478;

    val478 = lbl_804BE210;
    val120 = lbl_804C36F8;
    val494 = lbl_804C370C;

    pObj->m478 = val478;
    pObj->m120 = val120;
    pObj->m494 = val494;
    pObj->m3FC = 0;
    pObj->m484 = 0;
    pObj->m485 = 0;
    pObj->m474 = 1;
    pObj->m475 = 0;
}

/**
 * @brief Starts or stops the effect depending on a flag
 *
 * @param pObj Object
 */
// TODO(fork): 94.74% registers: the 18 code instructions match; retail also keeps an
// unreachable trailing `blr` epilogue that this compiler prunes for an if/else whose
// branches both tail-call.
extern "C" void fn_802695C8(Unk80269464* pObj) {
    pObj->m484 = 1;
    pObj->m11C = 0;

    if (pObj->m475 != 0) {
        fn_8026EA24(pObj->mp48, 1, lbl_804BE214, pObj->m488);
    } else {
        fn_8026EA24(pObj->mp48, 0, lbl_804BE214, pObj->m488);
    }
}

/**
 * @brief Resets the effect and updates it
 *
 * @param pObj Object
 */
extern "C" void fn_80269614(Unk80269464* pObj) {
    pObj->m124 = 0;
    ((f32*)pObj->mp48)[3] = lbl_804C36FC;
    fn_8026E8EC(pObj->mp48, 2, lbl_804BE238, lbl_804C36F8);

    if (pObj->mF6 != 0) {
        if (pObj->mp50->VF_4C() > lbl_804C36F8) {
            pObj->mp490->VF_0C();
        }
    }
}

/**
 * @brief Advances the pane's animation state
 *
 * @param pObj Object
 */
extern "C" void fn_80269498(Unk80269464* pObj) {
    f32 value = ((f32*)pObj->mp48)[4];
    f32 limit;

    if (pObj->m475 != 0) {
        limit = lbl_804BE21C;
    } else {
        limit = lbl_804BE218;
    }

    switch (pObj->m11C) {
    case 0:
        if (value >= lbl_804BE22C) {
            pObj->mp54[0xC] = 1;
        }
        if (value >= lbl_804BE228) {
            f32 scale = lbl_804C36FC;
            fn_802734E0(pObj->mp5C, 2, scale, pObj->m108);
            fn_802734E0(pObj->mp5C, 3, scale, pObj->m108);
            pObj->m11C++;
        }
        break;
    case 1:
        if (value >= limit) {
            pObj->m485 = 1;
            f32 scale = fn_80254A5C(*(void**)(pObj->mp54 + 8));
            fn_802734E0(pObj->mp5C, 8, scale, pObj->m108);
            fn_802734E0(pObj->mp5C, 9, scale, pObj->m108);
            fn_801C48F4(pObj, pObj->m454);
        }
        break;
    }
}

/**
 * @brief Starts the pane's swing with a direction taken from the object
 *
 * @param pObj Object
 * @param mode Swing mode
 */
extern "C" void fn_802699BC(Unk80269464* pObj, u8 mode) {
    pObj->m475 = mode;
    u32 value = pObj->m10C;
    u8* pInner = *(u8**)(pObj->mp54 + 8);

    pInner[0xA8] = 1;
    *(u32*)(pInner + 0xC0) = value;

    Vec dir;
    fn_80258978(&dir, pObj);
    if (!lbl_804BF7EC) {
        *(f32*)(lbl_804A7484 + 0x0) = lbl_804C3700;
        *(f32*)(lbl_804A7484 + 0x4) = lbl_804C3704;
        *(f32*)(lbl_804A7484 + 0x8) = lbl_804C3708;
        __register_global_object(lbl_804A7484, (void*)fn_801BEA7C, lbl_804A7478);
        lbl_804BF7EC = 1;
    }

    Vec out;
    fn_801BF308(&out, &dir, (Vec*)lbl_804A7484);
    fn_80254AEC(pInner, &out);
    pObj->mp54[0xC] = 0;
    fn_801C48F4(pObj, pObj->m434);
    pObj->m478 = lbl_804BE210;
}

/**
 * @brief Runs the swing motion for this frame
 *
 * @param pObj Object
 * @param arg Frame delta or speed
 */
extern "C" void fn_802698A8(Unk80269464* pObj, f32 arg) {
    if (pObj->m474 != 0) {
        pObj->m118 = arg;
        fn_8025967C(pObj);
        pObj->m484 = 0;
        pObj->m485 = 0;
        ((UnkVt28*)pObj)->VF_0C();
        fn_80258CF8(pObj, arg);
        if (!lbl_804BF7ED) {
            *(f32*)(lbl_804A749C + 0x0) = lbl_804C36FC;
            *(f32*)(lbl_804A749C + 0x4) = lbl_804C36FC;
            *(f32*)(lbl_804A749C + 0x8) = lbl_804C36FC;
            __register_global_object(lbl_804A749C, (void*)fn_801BEA7C, lbl_804A7490);
            lbl_804BF7ED = 1;
        }
        fn_80259164(pObj, lbl_804A749C, (u8*)pObj + 0x7C);
        fn_802590E0(pObj, arg);
        ((UnkVt28*)pObj)->VF_64(arg);
        ((UnkVt28*)pObj)->VF_68(lbl_804C36FC);
    } else {
        fn_80262EDC(pObj);
    }
}

/**
 * @brief Sets up the body model and its animation buffers
 *
 * @param pObj Object
 */
extern "C" void fn_80269B6C(Unk80269464* pObj) {
    u8* pSelf = (u8*)pObj;

    RPSysKokeshiOverloadInfo info;
    fn_802587FC(pSelf, (u16*)&info);
    fn_801C14EC(*(RPSysKokeshi**)(pSelf + 0x40), &info);
    fn_801C144C(*(RPSysKokeshi**)(pSelf + 0x40));
    fn_80263548(pSelf);
    *(u32*)(pSelf + 0x100) = fn_8026EC18(*(void**)(pSelf + 0x48), lbl_8038CD60 + 0x28);
    *(u32*)(pSelf + 0xF8) = fn_8026EC18(*(void**)(pSelf + 0x48), lbl_8038CD60 + 0x2E);
    *(u32*)(pSelf + 0xFC) = fn_8026EC18(*(void**)(pSelf + 0x48), lbl_8038CD60 + 0x36);

    RPGrpModel* pModel = *(RPGrpModel**)(*(u8**)(pSelf + 0x40) + 0xA8);
    RPGrpModelAccessor::GetModelAnm(pModel)->CreateBuffer(RPGrpModelAnm::Anm_Chr, 3);

    u16 num = fn_802597B0(pSelf);
    fn_80259784(pSelf, 0, lbl_803C5D58[0], num);
    fn_80259784(pSelf, 1, lbl_803C5D58[1], num);
    fn_80259784(pSelf, 2, lbl_803C5D58[2], num);
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 */
extern "C" void fn_80269C80(Unk80269464* pObj) {
    u8* pSelf = (u8*)pObj;

    fn_802597F4(pSelf);

    RPSysKokeshiGenInfo genInfo;
    fn_802592A4(pSelf, &genInfo);
    genInfo.SetBodyType(3);
    genInfo.SetHandType(1);
    genInfo.SetResolution((RFLResolution)0xE0);
    genInfo.SetExpressionFlag(0x21);

    *(RPSysKokeshi**)(pSelf + 0x40) = new RPSysKokeshi(&genInfo);
    fn_80258838(pSelf);
    *(Unk80269C80Sub**)(pSelf + 0x258) = new Unk80269C80Sub();
    *(RPSysEffect**)(pSelf + 0x240) = new RPSysEffect(lbl_8038CD60 + 0x3E, 0, 0);
    *(Unk80269C80Helper**)(pSelf + 0x250) =
        new Unk80269C80Helper(*(RPSysEffect**)(pSelf + 0x240));
    *(RPSysEffect**)(pSelf + 0x490) = new RPSysEffect(lbl_8038CD60 + 0x4E, 0, 0);
}
