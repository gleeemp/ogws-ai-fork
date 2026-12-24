#include <Pack/RPSports/RPBsbScene/RPBsb_80264194.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80265870.h>
#include <Pack/RPSports/RPBsbScene/RPBsbEnvironment.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80274BA8.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80275710.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8027B7A0.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8027D3EC.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80287E04.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8028BFD0.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGame.h>
#include <Pack/RPSports/RPBsbScene/RPBsbVsGame.h>
#include <types.h>

#include <revolution/GX/GXTypes.h>

// Extern Functions
extern "C" void fn_80265498(void* pObj);
extern "C" void fn_80289FCC(void* pObj);
extern "C" void fn_8028A21C(void* pObj);
extern "C" void fn_8025749C(void* pStack, void* pArg);
extern "C" void fn_80268894(void* pObj, void* pArg);
extern "C" void* fn_8026DB18(void* pObj, void* pArg);
extern "C" void* fn_8026CEA0(void* pObj);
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
extern "C" void fn_80257738(void* pObj, int arg);
extern "C" void* fn_8027BE40(void* pObj);
extern "C" void* fn_8027D300(void* pObj);
extern "C" void fn_8027CBC4(void* pObj, int idx, void* pArg);
extern "C" void fn_8027CBB4(void* pObj, int idx, void* pArg);
extern "C" void* fn_8027DC80(void* pObj);
extern "C" void fn_80274EDC(void* pObj, void* pArg);
extern "C" void* fn_8028C3F4(void* pObj);
extern "C" void* fn_8028BAD8(void* pObj);
extern "C" void fn_80257794(void* pObj, int idx, void* pArg);
extern "C" void fn_80257784(void* pObj, int idx, void* pArg);
extern "C" void fn_80256890(void* pObj);
extern "C" u32 fn_801F841C(u32 handle);
extern "C" u32 fn_801F9390(void* pObj, int idx);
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
extern RPBsbEnvironment* lbl_804BF840;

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
 * @brief Timer panel object whose vtable sits at lbl_803C5260
 *
 * TODO(fork): placeholder name, taken from the vtable's address. fn_80252374
 * builds it, stores its owner at 0x28 and the word at 0x24; fn_802519F4 resets
 * it through the base interface.
 */
class Unk803C5260 : public Unk803C17F8 {
public:
    Unk803C5260() : mUnk14(0), mUnk18(0.0f), mUnk24(0), mpOwner(NULL) {}

    u32 mUnk14;              // at 0x14
    f32 mUnk18;              // at 0x18
    char unk1C[0x24 - 0x1C]; // at 0x1C
    u32 mUnk24;              // at 0x24
    void* mpOwner;           // at 0x28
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
    Unk12C* mp12C[2];  // at 0x12C
    u8 pad_134[0x278 - 0x134]; // at 0x134
    void* mp278;            // at 0x278
    Unk803C66F8* mp27C;     // at 0x27C
    void* mp280;            // at 0x280
    Unk803C6BE8* mp284;     // at 0x284
    Unk8027B9C0Obj* mp288;  // at 0x288
    Unk8027C2F0Obj* mp28C;  // at 0x28C
    void* mp290;            // at 0x290
    Unk8028C39C* mp294;     // at 0x294
    void* mp298[2];    // at 0x298
    void* mp2A0;       // at 0x2A0
    void* mp2A4;       // at 0x2A4
    void* mp2A8;       // at 0x2A8
    void* mp2AC;       // at 0x2AC
    Unk2B0* mp2B0;          // at 0x2B0
    Unk803C7548* mp2B4;     // at 0x2B4
    Unk803C7560* mp2B8;     // at 0x2B8
    Unk803C5260* mp2BC;     // at 0x2BC
};

/**
 * @brief Updates the material colors of one kokeshi model
 *
 * @param pMgr Kokeshi manager
 * @param pModel Model
 * @param color Color of the avatar
 */
static inline void UpdateKokeshi(void* pMgr, UnkModel* pModel, GXColor color) {
    GXColor modelColor = pModel->colorA0;

    if (pModel->handleA8 != 0) {
        SetMatColor__19RPSysKokeshiManagerFP10RPGrpModel8_GXColor8_GXColor(
            pMgr, (void*)pModel->handleA8, color,
            modelColor);
    }

    if (fn_801C1444(pModel) != 0) {
        SetMatColor__19RPSysKokeshiManagerFP10RPGrpModel8_GXColor8_GXColor(
            pMgr, (void*)fn_801C1444(pModel), color,
            modelColor);
    }

    if (fn_801C143C(pModel) != 0) {
        SetMatColor__19RPSysKokeshiManagerFP10RPGrpModel8_GXColor8_GXColor(
            pMgr, (void*)fn_801C143C(pModel), color,
            modelColor);
    }
}

/**
 * @brief Constructs the object
 *
 * @param pObj Object
 * @param pArg Argument object
 */
// TODO(fork): 99.81% registers: the timer panel now comes from its class and
// lands in r30 as retail has it; the kokeshi manager pointer and the flag
// walker of the else branch still swap r27/r28, and our vtable symbol is
// __vt__11Unk803C5260 where retail's data symbol is still labelled lbl_803C5260
extern "C" void fn_80252374(Unk802519F4* pObj, u8* pArg) {
    ((RPBsbGame*)pObj)->RPBsbGame::VF_0x18((RPBsbTimer*)pArg);

    void* pInner = *(void**)pArg;
    nw4r::math::VEC3 pos;
    fn_8025749C(&pos, pInner);

    Unk118* p118 = (Unk118*)new RPBsbUmpire();
    pObj->mp118 = p118;
    fn_80268894(pObj->mp118, &pos);
    pObj->mp118->fieldF0 = pObj;

    void* pMgr = lbl_804BF740;
    u8* pFlags;
    u32 h0 = fn_801F9390(pMgr, 0);
    u32 h1 = fn_801F9390(pMgr, 1);

    if (fn_80271EE8(pObj) != 0) {
        Unk12C* p12C = (Unk12C*)::operator new(0x50);
        if (p12C != NULL) {
            p12C = (Unk12C*)fn_8026DB18(p12C, pObj->mp110);
        }
        pObj->mp12C[0] = p12C;
        pObj->mp12C[0]->field4C = (u8)fn_801F841C(h0);

        Unk12C* p130 = (Unk12C*)::operator new(0x50);
        if (p130 != NULL) {
            p130 = (Unk12C*)fn_8026DB18(p130, pObj->mp114);
        }
        pObj->mp12C[1] = p130;
        pObj->mp12C[1]->field4C = (u8)fn_801F841C(h1);
    } else {
        pFlags = pArg + 0x1C;

        for (int i = 0; i < 2; i++) {
            if (pFlags[6] != 0) {
                Unk88* p88 = (Unk88*)::operator new(0x88);
                if (p88 != NULL) {
                    p88 = (Unk88*)fn_8026CEA0(p88);
                }
                pObj->mp12C[i] = (Unk12C*)p88;
                p88->field44 = pObj->mp118;
            } else {
                Unk12C* pC = (Unk12C*)::operator new(0x50);
                if (pC != NULL) {
                    pC = (Unk12C*)fn_8026DB18(pC, pObj->mp110);
                }
                pObj->mp12C[i] = pC;
                pObj->mp12C[i]->field4C = (u8)fn_801F841C(h0);
            }
            pFlags += 8;
        }
    }

    pObj->mp12C[0]->field04 = pArg;
    pObj->mp12C[0]->field34 = 0;
    pObj->mp12C[1]->field04 = pArg;
    pObj->mp12C[1]->field34 = 1;

    pObj->mp2B0 = (Unk2B0*)new RPBsbFielders();
    fn_802655A0(pObj->mp2B0, pInner);
    pObj->mp2B0->field48 = pObj->mp118;

    pObj->mp2B4 = new Unk803C7548();
    pObj->mp2B4->mpUnk3C = pObj;
    fn_80289FE8(pObj->mp2B4, pInner);

    pObj->mp2B8 = new Unk803C7560();
    fn_8028A244(pObj->mp2B8, pInner);

    fn_802512FC(pObj, pArg);
    fn_80251104(pObj, pArg);
    fn_80250F60(pObj, pArg);

    fn_8026DFB0(pObj->mp12C[0], pObj->mp298[0]);
    pObj->mp12C[0]->field10 = pObj->mp298[1];
    fn_8026DFB0(pObj->mp12C[1], pObj->mp298[1]);
    pObj->mp12C[1]->field10 = pObj->mp298[0];

    fn_80250C64(pObj, pArg);

    void* p128 = ::operator new(0x94);
    if (p128 != NULL) {
        p128 = fn_80254340(p128);
    }
    pObj->mp128 = p128;
    ((UnkVirtual*)p128)->v1();

    Unk94* pUnk94 = (Unk94*)pObj->mp128;
    pUnk94->field18 = 1.0f;
    pUnk94->field1C = 1.0f;
    pUnk94->field20 = 1.0f;

    void* p278 = ::operator new(0x1F4);
    if (p278 != NULL) {
        p278 = fn_8027FB5C(p278);
    }
    pObj->mp278 = p278;
    ((UnkVirtual28*)p278)->v4(pObj);

    if (fn_80271EE8(pObj) != 0) {
        lbl_804BF840->resetScreens();
        fn_80257738(pInner, 0);
    } else {
        fn_80257738(pInner, 1);
    }

    pObj->mp288 = new Unk8027B9C0Obj();
    pObj->mp288->create();

    pObj->mp27C = new Unk803C66F8();
    pObj->mp27C->create();
    pObj->mp27C->mpUnk14 = pObj->mp288;

    pObj->mp28C = new Unk8027C2F0Obj();
    fn_8027CBC4(pObj->mp28C, 0, ((Unk2A0*)pObj->mp2A0)->field3C);
    fn_8027CBC4(pObj->mp28C, 1, ((Unk2A0*)pObj->mp2A4)->field3C);
    fn_8027CBB4(pObj->mp28C, 0, ((Unk2A0*)pObj->mp2A0)->field34);
    fn_8027CBB4(pObj->mp28C, 1, ((Unk2A0*)pObj->mp2A4)->field34);
    pObj->mp28C->create();

    pObj->mp284 = new Unk803C6BE8();
    pObj->mp284->create();
    pObj->mp284->mpLyt = pObj->mp28C;

    RPBsbTimerGroup* p280 =
        new RPBsbTimerGroup((RPBsbTimerGroupMgr*)pObj->mp118->field180);
    pObj->mp280 = p280;
    p280->create();
    fn_80274EDC(pObj->mp280, pObj->mp28C);

    pObj->mp294 = new Unk8028C39C();
    pObj->mp294->create();

    void* p290 = ::operator new(0x3C);
    if (p290 != NULL) {
        p290 = fn_8028BAD8(p290);
    }
    pObj->mp290 = p290;
    ((UnkVirtual*)p290)->v1();

    fn_80257794(pInner, 0, ((Unk2A0*)pObj->mp2A0)->field3C);
    fn_80257794(pInner, 1, ((Unk2A0*)pObj->mp2A4)->field3C);
    fn_80257784(pInner, 0, ((Unk2A0*)pObj->mp2A0)->field34);
    fn_80257784(pInner, 1, ((Unk2A0*)pObj->mp2A4)->field34);
    fn_80256890(pInner);

    pObj->mp2BC = new Unk803C5260();
    pObj->mp2BC->mpOwner = pObj;
    pObj->mp2BC->mUnk24 = pObj->field108;
}

/**
 * @brief Updates the colors of the kokeshi models
 *
 * @param pObj Object
 */
// TODO(fork): 99.81% registers: the instruction flow, loops and colour calls all
// match retail; only the stack slots of the inlined helper's colour temporaries
// are interleaved where retail groups the colour locals first, and the byte
// copies still spend spare registers.
extern "C" void fn_80251BC8(Unk802519F4* pObj) {
    u32 vals[2];
    UnkB* pB;
    GXColor matColors[2];

    ((RPBsbGame*)pObj)->RPBsbGame::VF_0x1C();

    ((UnkA*)pObj->mp128)->VF_10();

    for (int i = 0; i < 2; i++) {
        pB = (UnkB*)(i == 0 ? pObj->mp2A0 : pObj->mp2A4);

        for (int j = 0; j < 9; j++) {
            pB->VF_28();
            pB = (UnkB*)((u8*)pB + 0x4F0);
        }
    }

    for (int i = 0; i < 2; i++) {
        ((UnkB*)pObj->mp298[i])->VF_28();
    }

    ((UnkA*)pObj->mp280)->VF_10();
    ((UnkA*)pObj->mp284)->VF_10();
    ((UnkA*)pObj->mp27C)->VF_10();

    vals[0] = (*(u32*)(*(u8**)((u8*)pObj->mp2A0 + 0x40) + 0x9C) >> 18) & 0xF;
    vals[1] = (*(u32*)(*(u8**)((u8*)pObj->mp2A4 + 0x40) + 0x9C) >> 18) & 0xF;

    for (int i = 0; i < 2; i++) {
        pB = (UnkB*)(i == 0 ? pObj->mp2A8 : pObj->mp2AC);

        for (int j = 0; j < 9; j++) {
            *(u32*)((u8*)pB + 0x110) = vals[i];
            pB->VF_28();
            pB = (UnkB*)((u8*)pB + 0x414);
        }
    }

    matColors[0] = GetFavoriteColor__11RPSysAvatarCFv(
        *(void**)((u8*)pObj->mp2A0 + 0x40));
    matColors[1] = GetFavoriteColor__11RPSysAvatarCFv(
        *(void**)((u8*)pObj->mp2A4 + 0x40));

    for (int i = 0; i < 9; i++) {
        UpdateKokeshi(spInstance__19RPSysKokeshiManager,
                      *(UnkModel**)((u8*)pObj->mp2A8 + i * 0x414 + 0x40),
                      matColors[0]);
    }

    for (int i = 0; i < 9; i++) {
        UpdateKokeshi(spInstance__19RPSysKokeshiManager,
                      *(UnkModel**)((u8*)pObj->mp2AC + i * 0x414 + 0x40),
                      matColors[1]);
    }

    for (int i = 0; i < 9; i++) {
        UpdateKokeshi(spInstance__19RPSysKokeshiManager,
                      *(UnkModel**)((u8*)pObj->mp2A0 + i * 0x4F0 + 0x40),
                      matColors[0]);
    }

    for (int i = 0; i < 9; i++) {
        UpdateKokeshi(spInstance__19RPSysKokeshiManager,
                      *(UnkModel**)((u8*)pObj->mp2A4 + i * 0x4F0 + 0x40),
                      matColors[1]);
    }

    UpdateKokeshi(spInstance__19RPSysKokeshiManager,
                  *(UnkModel**)((u8*)pObj->mp298[0] + 0x40), matColors[0]);
    UpdateKokeshi(spInstance__19RPSysKokeshiManager,
                  *(UnkModel**)((u8*)pObj->mp298[1] + 0x40), matColors[1]);

    ((UnkA*)pObj->mp288)->VF_10();
    ((UnkA*)pObj->mp28C)->VF_10();
    ((UnkA*)pObj->mp294)->VF_10();
    ((UnkA*)pObj->mp290)->VF_10();

    if (fn_80271EE8(pObj) != 0) {
        fn_802577A4(*(void**)pObj->mp100);
    }
}

/**
 * @brief Resets the objects handled by this unit
 *
 * @param pObj Object
 */
// TODO(fork): 99.44% registers: only the three loop counters differ, retail
// holding r29/r30/r31 where ours has r30/r31/r29; six sweeps of the loop forms,
// the counter scopes and a shared nine-element inline all came out worse
extern "C" void fn_802519F4(Unk802519F4* pObj) {
    int i;

    ((RPBsbGame*)pObj)->RPBsbGame::VF_0x20();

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
    pObj->mp2BC->reset();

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
