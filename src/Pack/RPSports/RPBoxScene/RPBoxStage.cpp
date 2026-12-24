#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpCaptureTexture.h>
#include <Pack/RPGraphics/RPGrpDrawPathBloom.h>
#include <Pack/RPGraphics/RPGrpDrawPathLightMap.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpFogManager.h>
#include <Pack/RPGraphics/RPGrpLightManager.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPGraphics/RPGrpModelScene.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPUtility/RPUtlDohMath.h>
#include <Pack/RPSports/RPBoxScene/RPBox_80306A8C.h>
#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>
#include <Pack/RPSports/RPBoxScene/RPBoxCurve.h>
#include <Pack/RPSports/RPBoxScene/RPBoxPunch.h>
#include <Pack/RPSports/RPBoxScene/RPBoxGlovePriv.h>
#include <Pack/RPSports/RPBoxScene/RPBoxMainGame.h>
#include <Pack/RPSports/RPBoxScene/RPBoxStage.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802DAA84.h>
#include <Pack/types_pack.h>
#include <egg/gfx.h>
#include <nw4r/ut.h>

// Extern Functions
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize, u32 count);
extern "C" void __construct_array(void* pArray, void* pCtor, void* pDtor, u32 elemSize, u32 count);
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);
extern "C" void fn_802D907C(void* p);
extern "C" void fn_802D930C(void* p);
extern "C" s32 fn_801C0FF4(void* pArg, void* pData, f32 value);
extern "C" void fn_801C01C8(void* pArg, void* pData, f32 value);
extern "C" void fn_802DF174(Unk802E0C58Obj* pObj);
extern "C" f32 fn_802CACB8(void* pObj);
extern "C" void fn_801C2A20(void* p);
extern "C" void fn_802ECAC8(void* p);

// Extern Data
extern u8 lbl_803C9100[];
extern u8 lbl_803C9168[];

extern u8 lbl_803C8DD0[];
extern u8 lbl_803C9058[];
extern u8 lbl_803C9064[];
extern u8 lbl_803C9070[];

// TODO(fork): placeholder names; nothing in this unit reads the curves by name
static RPBoxCurve sCurve0(0.0f, 0.0f, 3.0f, 1.0f, 1.0f, 0.0f);
static RPBoxCurve sCurve1(0.0f, 0.0f, 3.0f, 1.0f, 1.0f, 0.0f);
static RPBoxCurve sCurve2(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
static RPBoxCurve sCurve3(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
static RPBoxCurve sCurve4(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.5f);
static RPBoxCurve sCurve5(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
static RPBoxCurve sCurve6(0.0f, 0.0f, 3.0f, 1.0f, 1.0f, 0.5f);
static RPBoxCurve sCurve7(0.0f, 0.0f, 4.0f, 1.0f, 1.0f, -4.0f);
static RPBoxCurve sCurve8(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
static RPBoxCurve sCurve9(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
static RPBoxCurve sCurve10(0.0f, 0.0f, 4.0f, 1.0f, 1.0f, -4.0f);

/**
 * @brief Object built by fn_802DDF2C and initialized by fn_802DD558
 */
struct Unk802DDF2C {
    void* vtable0; // at 0x0
    u8 pad04[0xC]; // at 0x4
    void* vtable10; // at 0x10
    s32 unk14; // at 0x14
    bool unk18; // at 0x18
    u8 pad19[0x37]; // at 0x19
    s32 unk50; // at 0x50
    s32 unk54; // at 0x54
    s32 unk58; // at 0x58
    s32 unk5C; // at 0x5C
    f32 unk60; // at 0x60
    f32 unk64; // at 0x64
    s32 unk68; // at 0x68
    void* unk6C; // at 0x6C
    u8 pad70[4]; // at 0x70
    s32 unk74; // at 0x74
    s32 unk78; // at 0x78
    s32 unk7C; // at 0x7C
    s32 unk80; // at 0x80
    f32 unk84; // at 0x84
    f32 unk88; // at 0x88
    s32 unk8C; // at 0x8C
    void* unk90; // at 0x90
    s32 unk94; // at 0x94
    s32 unk98; // at 0x98
    s32 unk9C; // at 0x9C
    s32 unkA0; // at 0xA0
    f32 unkA4; // at 0xA4
    f32 unkA8; // at 0xA8
    s32 unkAC; // at 0xAC
    void* unkB0; // at 0xB0
    void* unkB4; // at 0xB4
    void* unkB8; // at 0xB8
    void* unkBC; // at 0xBC
    void* unkC0; // at 0xC0
    void* unkC4; // at 0xC4
    void* unkC8; // at 0xC8
    void* unkCC; // at 0xCC
    void* unkD0; // at 0xD0
    void* unkD4; // at 0xD4
    void* unkD8; // at 0xD8
    void* unkDC; // at 0xDC
    void* unkE0; // at 0xE0
    void* unkE4; // at 0xE4
    void* unkE8[2]; // at 0xE8
    void* unkF0[2]; // at 0xF0
    void* unkF8; // at 0xF8
    u8 padFC[0xC0]; // at 0xFC
    u16 unk1BC; // at 0x1BC
    u16 unk1BE; // at 0x1BE
    f32 unk1C0; // at 0x1C0
    f32 unk1C4; // at 0x1C4
    f32 unk1C8; // at 0x1C8
    f32 unk1CC; // at 0x1CC
    f32 unk1D0; // at 0x1D0
    f32 unk1D4; // at 0x1D4
    f32 unk1D8; // at 0x1D8
    f32 unk1DC; // at 0x1DC
    f32 unk1E0; // at 0x1E0
    u8 pad1E4[0x8]; // at 0x1E4
    f32 unk1EC; // at 0x1EC
    f32 unk1F0; // at 0x1F0
    f32 unk1F4; // at 0x1F4
    u16 unk1F8; // at 0x1F8
    u8 pad1FA[0x2]; // at 0x1FA
    f32 unk1FC; // at 0x1FC
    f32 unk200; // at 0x200
    f32 unk204; // at 0x204
    f32 unk208; // at 0x208
    f32 unk20C; // at 0x20C
    f32 unk210; // at 0x210
    f32 unk214; // at 0x214
    f32 unk218; // at 0x218
    u8 pad21C[0x4]; // at 0x21C
    f32 unk220; // at 0x220
    f32 unk224; // at 0x224
    f32 unk228; // at 0x228
    u8 pad22C[0x8]; // at 0x22C
    f32 unk234; // at 0x234
    f32 unk238; // at 0x238
    f32 unk23C; // at 0x23C
    f32 unk240; // at 0x240
    f32 unk244; // at 0x244
    u32 unk248; // at 0x248
    u32 unk24C; // at 0x24C
    u32 unk250; // at 0x250
    f32 unk254; // at 0x254
    f32 unk258; // at 0x258
    f32 unk25C; // at 0x25C
    f32 unk260; // at 0x260
    f32 unk264; // at 0x264
    f32 unk268; // at 0x268
    f32 unk26C; // at 0x26C
    f32 unk270; // at 0x270
    f32 unk274; // at 0x274
    u8 pad278[0x4]; // at 0x278
    f32 unk27C; // at 0x27C
    f32 unk280; // at 0x280
    f32 unk284; // at 0x284
    f32 unk288; // at 0x288
    f32 unk28C; // at 0x28C
    f32 unk290; // at 0x290
    f32 unk294; // at 0x294
    f32 unk298; // at 0x298
    f32 unk29C; // at 0x29C
    f32 unk2A0; // at 0x2A0
    f32 unk2A4; // at 0x2A4
    f32 unk2A8; // at 0x2A8
    f32 unk2AC; // at 0x2AC
    f32 unk2B0; // at 0x2B0
    f32 unk2B4; // at 0x2B4
    f32 unk2B8; // at 0x2B8
    f32 unk2BC; // at 0x2BC
    f32 unk2C0; // at 0x2C0
    f32 unk2C4; // at 0x2C4
    f32 unk2C8; // at 0x2C8
    f32 unk2CC; // at 0x2CC
    f32 unk2D0; // at 0x2D0
    f32 unk2D4; // at 0x2D4
    f32 unk2D8; // at 0x2D8
    f32 unk2DC; // at 0x2DC
    f32 unk2E0; // at 0x2E0
    f32 unk2E4; // at 0x2E4
    f32 unk2E8; // at 0x2E8
    f32 unk2EC; // at 0x2EC
    f32 unk2F0; // at 0x2F0
    f32 unk2F4; // at 0x2F4
    f32 unk2F8; // at 0x2F8
    f32 unk2FC; // at 0x2FC
    f32 unk300; // at 0x300
    f32 unk304; // at 0x304
    f32 unk308; // at 0x308
    f32 unk30C; // at 0x30C
    f32 unk310; // at 0x310
    f32 unk314; // at 0x314
    f32 unk318; // at 0x318
    f32 unk31C; // at 0x31C
    f32 unk320; // at 0x320
    f32 unk324; // at 0x324
    f32 unk328; // at 0x328
    f32 unk32C; // at 0x32C
    f32 unk330; // at 0x330
    f32 unk334; // at 0x334
    f32 unk338; // at 0x338
    f32 unk33C; // at 0x33C
    f32 unk340; // at 0x340
    f32 unk344; // at 0x344
    f32 unk348; // at 0x348
    f32 unk34C; // at 0x34C
    f32 unk350; // at 0x350
    f32 unk354; // at 0x354
    f32 unk358; // at 0x358
    f32 unk35C; // at 0x35C
    f32 unk360; // at 0x360
    f32 unk364; // at 0x364
    f32 unk368; // at 0x368
    f32 unk36C; // at 0x36C
    f32 unk370; // at 0x370
    u16 unk374; // at 0x374
    u8 pad376[0x2]; // at 0x376
    f32 unk378; // at 0x378
    f32 unk37C; // at 0x37C
    f32 unk380; // at 0x380
    f32 unk384; // at 0x384
    f32 unk388; // at 0x388
    f32 unk38C; // at 0x38C
    f32 unk390; // at 0x390
    f32 unk394; // at 0x394
    f32 unk398; // at 0x398
    f32 unk39C; // at 0x39C
    f32 unk3A0; // at 0x3A0
    f32 unk3A4; // at 0x3A4
    f32 unk3A8; // at 0x3A8
    u16 unk3AC; // at 0x3AC
    u8 pad3AE[0x2]; // at 0x3AE
    f32 unk3B0; // at 0x3B0
    f32 unk3B4; // at 0x3B4
    f32 unk3B8; // at 0x3B8
    f32 unk3BC; // at 0x3BC
    f32 unk3C0; // at 0x3C0
};

struct Unk802DD558Alloc {
    void* unk0; // at 0x0
    s32 unk4; // at 0x4
    s32 unk8; // at 0x8
    s32 unkC; // at 0xC
    s32 unk10; // at 0x10
    f32 unk14; // at 0x14
    f32 unk18; // at 0x18
    s32 unk1C; // at 0x1C
    void* unk20; // at 0x20
    s32 unk24; // at 0x24
    s32 unk28; // at 0x28
    s32 unk2C; // at 0x2C
    s32 unk30; // at 0x30
    f32 unk34; // at 0x34
    f32 unk38; // at 0x38
    s32 unk3C; // at 0x3C
    void* unk40; // at 0x40
    u8 pad44[0x20]; // at 0x44
    void* unk64; // at 0x64
    u8 pad68[0x90]; // at 0x68
    void* unkF8; // at 0xF8
    u8 padFC[0x44]; // at 0xFC
    void* unk140; // at 0x140
    void* unk144; // at 0x144
    u8 pad148[0x158]; // at 0x148
    void* unk2A0; // at 0x2A0
    u8 pad2A4[0xc8]; // at 0x2A4
    void* unk36C; // at 0x36C
    u8 pad370[0xa4]; // at 0x370
    s32 unk414; // at 0x414
    s32 unk418; // at 0x418
    s32 unk41C; // at 0x41C
    s32 unk420; // at 0x420
    f32 unk424; // at 0x424
    f32 unk428; // at 0x428
    s32 unk42C; // at 0x42C
    void* unk430; // at 0x430
};

//! A three-float tuning record of lbl_8038FBC8
struct RPBoxTuningVec {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

//! The mixed tuning record lbl_8038FBC8 holds at 0x148
struct RPBoxTuningHead {
    f32 unk00; // at 0x0
    u32 unk04; // at 0x4
    u32 unk08; // at 0x8
    u32 unk0C; // at 0xC
    f32 unk10; // at 0x10
    f32 unk14; // at 0x14
    f32 unk18; // at 0x18
    f32 unk1C; // at 0x1C
};

// TODO(fork): only the tuning records the stage initialization copies are typed
struct Unk8038FBC8Data {
    u8 pad000[0x148]; // at 0x0
    RPBoxTuningHead unk148; // at 0x148
    RPBoxTuningVec unk168[16]; // at 0x168
};

extern Unk8038FBC8Data lbl_8038FBC8;
extern u8 lbl_803C8E14[];
extern u8 lbl_803C8E20[];
extern u8 lbl_803C8E2C[];
extern u8 lbl_803C8EE0[];
extern u8 lbl_803C8F70[];
extern u8 lbl_803C8F80[];
extern u8 lbl_803C8FF0[];
extern u8 lbl_803C9040[];
extern u8 lbl_803C904C[];
extern u8 lbl_803C90A0[];

extern "C" void* fn_802F6C20(void*, void*);
extern "C" void* fn_80303B9C(void*, void*);
extern "C" void* fn_80304604(void*);
extern "C" void* fn_803048C4(void*);
extern "C" void* fn_802D4E64(void*, void*, s32);
extern "C" void* fn_803021B4(void*, void*, s32);
extern "C" void fn_802E58DC();
extern "C" void fn_802D6DEC(void*);
extern "C" void fn_802D8598(void*);
extern "C" void fn_802D4CB8(void*);
extern "C" void fn_80301F0C(void*);

/**
 * @brief Initializes the object and its sub-objects
 *
 * @param pObj Object to initialize
 * @param arg1 Unknown flag value
 * @return The initialized object
 */
// TODO(fork): 94.29% scheduling: the long run of independent stores is ordered otherwise
extern "C" Unk802DDF2C* fn_802DDF2C(Unk802DDF2C* pObj, s32 arg1) {
    fn_801C2A20(pObj);

    f32 zero = 0.0f;

    pObj->vtable0 = (void*)lbl_803C8DD0;
    pObj->vtable10 = (void*)(lbl_803C8DD0 + 0x28);
    pObj->unk14 = arg1;
    pObj->unk18 = false;
    pObj->unk6C = (void*)lbl_803C9070;
    pObj->unk54 = -1;
    pObj->unk5C = -1;
    pObj->unk58 = -1;
    pObj->unk50 = -1;
    pObj->unk64 = zero;
    pObj->unk60 = zero;
    pObj->unk68 = 0;
    pObj->unk90 = (void*)lbl_803C9064;
    pObj->unk78 = -1;
    pObj->unk80 = -1;
    pObj->unk7C = -1;
    pObj->unk74 = -1;
    pObj->unk88 = zero;
    pObj->unk84 = zero;
    pObj->unk8C = 0;
    pObj->unkB0 = (void*)lbl_803C9058;
    pObj->unk98 = -1;
    pObj->unkA0 = -1;
    pObj->unk9C = -1;
    pObj->unk94 = -1;
    pObj->unkA8 = zero;
    pObj->unkA4 = zero;
    pObj->unkAC = 0;
    pObj->unkB8 = 0;
    pObj->unkC0 = 0;
    pObj->unkC4 = 0;
    pObj->unkC8 = 0;
    pObj->unkCC = 0;
    pObj->unkD4 = 0;
    pObj->unkD8 = 0;
    pObj->unkE0 = 0;
    pObj->unkE4 = 0;

    if (arg1 == 0) {
        pObj->unk18 = false;
    } else {
        pObj->unk18 = true;
    }

    return pObj;
}

/**
 * @brief Object of the functions of this unit
 */
struct Unk802DD558 {
    u8 pad00[0x18];  // at 0x00
    f32 unk18;       // at 0x18
    f32 unk1C;       // at 0x1C
    union {
        u32 unk20; // at 0x20
        f32 flt20; // at 0x20
    };
    f32 unk24;       // at 0x24
    f32 unk28;       // at 0x28
    f32 unk2C;       // at 0x2C
    f32 unk30;       // at 0x30
    f32 unk34;       // at 0x34
    f32 unk38;       // at 0x38
    u8 pad3C[0x4];   // at 0x3C
    void* unk40;     // at 0x40
    u8 pad44[0x1C];  // at 0x44
    u32 unk60;       // at 0x60
    u8 unk64;        // at 0x64
    u8 pad65[0x23];  // at 0x65
    u32 unk88;       // at 0x88
    void* unk8C;     // at 0x8C
    void* arr90[5];  // at 0x90
    u8 padA4[0x4];   // at 0xA4
    u8 unkA8;        // at 0xA8
};

/**
 * @brief Object built by fn_802E0C58
 */
struct Unk802E0C58 {
    void* vtable;    // at 0x0
    u8 pad04[0x14];  // at 0x4
    u32 unk18;       // at 0x18
    u32 unk1C;       // at 0x1c
    u32 unk20;       // at 0x20
    u32 unk24;       // at 0x24
    u32 unk28;       // at 0x28
    u32 unk2C;       // at 0x2c
    u32 unk30;       // at 0x30
    u32 unk34;       // at 0x34
    u8 pad38[0x70];  // at 0x38
    u8 unkA8;        // at 0xa8
    u32 unkAC;       // at 0xac
    u32 unkB0;       // at 0xb0
    u32 unkB4;       // at 0xb4
    u32 unkB8;       // at 0xb8
    f32 unkBC;       // at 0xbc
    f32 unkC0;       // at 0xc0
    u32 unkC4;       // at 0xc4
    void* unkC8;     // at 0xc8
};

/**
 * @brief Chain of globals read by fn_802E0364
 */
struct Unk802E0364_Src {
    u8 pad00[0x138]; // at 0x00
    f32 unk138;      // at 0x138
};

struct Unk802E0364_State {
    s32 unk0;               // at 0x0
    char unk4[0x1C - 0x4];  // at 0x4
    s32 unk1C;              // at 0x1C
};

struct Unk802E0364_Mid {
    u8 pad00[0x414];              // at 0x00
    Unk802E0364_Src* unkSlots[2]; // at 0x414
};

struct Unk802E0364_Glb {
    u8 pad00[0x9C];           // at 0x00
    Unk802E0364_Mid* unk9C;   // at 0x9C
    char unkA0[0xAC - 0xA0];  // at 0xA0
    Unk802E0364_State* unkAC; // at 0xAC
    Unk802E0364_State* unkB0; // at 0xB0
    char unkB4[0xDC - 0xB4];  // at 0xB4
    RPGrpScreen* mpScreen;    // at 0xDC
    char unkE0[0xFC - 0xE0];  // at 0xE0
    s32 unkFC;                // at 0xFC
};

/**
 * @brief Entry allocated by fn_802DF11C
 */
struct Unk802DF11C_Entry {
    u32 unk0;   // at 0x0
    u16 unk4;   // at 0x4
    u8 unk6;    // at 0x6
    u8 pad7[1]; // at 0x7
    u16 unk8;   // at 0x8
    u8 padA[2]; // at 0xA
    u32 unkC;   // at 0xC
};

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE044(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE084(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE0C4(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Empty function
 */
extern "C" void fn_802DE104() {}

/**
 * @brief Empty function
 */
extern "C" void fn_802DE108() {}

/**
 * @brief Empty function
 */
extern "C" void fn_802DE10C() {}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE110(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE150(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Returns null
 */
extern "C" void* fn_802DE190() {
    return NULL;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE198(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Empty function
 */
extern "C" void fn_802DE1D8() {}

/**
 * @brief Returns null
 */
extern "C" void* fn_802DE1DC() {
    return NULL;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE1E4(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE224(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Returns one
 */
extern "C" int fn_802DE264() {
    return 1;
}

/**
 * @brief Returns one
 */
extern "C" int fn_802DE26C() {
    return 1;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE274(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE2B4(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Returns two
 */
extern "C" int fn_802DE2F4() {
    return 2;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE2FC(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Calls fn_802D907C on the base object
 */
extern "C" void fn_802DE624(void* p) {
    fn_802D907C((u8*)p - 0x10);
}

/**
 * @brief Calls fn_802D930C on the base object
 */
extern "C" void fn_802DE62C(void* p) {
    fn_802D930C((u8*)p - 0x10);
}

extern "C" void* fn_802DDED0(void* pObj, int freeFlag);

/**
 * @brief Calls fn_802DDED0 on the base object
 */
extern "C" void* fn_802DE634(void* p, int freeFlag) {
    void* (*pDtor)(void*, int) = fn_802DDED0;
    return pDtor((u8*)p - 0x10, freeFlag);
}

/**
 * @brief Rebuilds the nine matrices of a pair's model from its control points
 */
// TODO(fork): 96.69% registers: the FPR map around the two virtual calls and
// the k multiply still differs
void RPBoxStagePair::EditWorldMtx(RPGrpModel* pModel) {
    if (pModel == mpModels[0]) {
        f32 scale = -1.0f;
        nw4r::math::VEC3 axisZ;

        f32 z = scale * mAxisZ.z;
        f32 y = scale * mAxisZ.y;
        f32 x = scale * mAxisZ.x;
        axisZ.x = x;
        axisZ.y = y;
        axisZ.z = z;

        for (u16 i = 0; i < 9; i++) {
            nw4r::math::MTX34* pMtx = pModel->ReferWorldMtx(i);

            if (i < 8) {
                nw4r::math::VEC3 diff;
                nw4r::math::VEC3* pDiff = nw4r::math::VEC3Sub(
                    &diff, &mEntries[i + 1].mPos,
                    &mEntries[i].mPos);

                pDiff = nw4r::math::VEC3Normalize(pDiff, pDiff);
                if (pDiff != NULL) {
                    pMtx->m[0][0] = pDiff->x;
                    pMtx->m[1][0] = pDiff->y;
                    pMtx->m[2][0] = pDiff->z;
                }
                if (&axisZ != NULL) {
                    pMtx->m[0][2] = axisZ.x;
                    pMtx->m[1][2] = axisZ.y;
                    pMtx->m[2][2] = axisZ.z;
                }
                RPUtlDohMath::MTX34Normalize(pMtx, pMtx, RPUtlDohMath::AxisOrder_XZ);
            }

            pMtx->m[0][3] = mEntries[i].mPos.x;
            pMtx->m[1][3] = mEntries[i].mPos.y;
            pMtx->m[2][3] = mEntries[i].mPos.z;
        }
        return;
    }

    if (pModel == mpModels[1]) {
        f32 one = 8.5f;

        for (u16 i = 0; i < 9; i++) {
            nw4r::math::MTX34* pDst = pModel->ReferWorldMtx(i);
            const nw4r::math::MTX34* pSrc = mpModels[0]->GetWorldMtx(i);

            if (i != 0 && i < 8) {
                PSMTXCopy(pSrc->m, pDst->m);
                if (&RPUtlDohMath::AXIS_YP != NULL) {
                    pDst->m[0][1] = RPUtlDohMath::AXIS_YP.x;
                    pDst->m[1][1] = RPUtlDohMath::AXIS_YP.y;
                    pDst->m[2][1] = RPUtlDohMath::AXIS_YP.z;
                }
                RPUtlDohMath::MTX34Normalize(pDst, pDst, RPUtlDohMath::AxisOrder_YX);
            } else {
                pDst->m[0][3] = pSrc->m[0][3];
                pDst->m[2][3] = pSrc->m[2][3];
            }
            pDst->m[1][3] = one;
        }
    }
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * TODO(fork): R13 kept: `RPBoxStage::~RPBoxStage() {}` emits 0x58 bytes
 * against retail's 0x5C (retail guards the base stub's destructor with a
 * second null check no plain destructor body produces), and naming it as the
 * class destructor would move the mangled name onto fn_802DE634, the
 * this-adjusting thunk that calls it and can only name the symbol.
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802DDED0(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

extern "C" void* fn_802CA910(const char* pName);

extern const u8 lbl_8038FF40[];
extern const u16 lbl_804C53D0;

/**
 * @brief Builds the object's entries and models
 */
RPBoxStagePair::RPBoxStagePair(u8 index) : mIndex(index) {
    static const char* sNames[] = {"box_rope", "box_rope_kage"};

    RPGrpModelResManager* pResMgr = RPGrpModelResManager::GetCurrent();
    RPGrpHandle handle = pResMgr->CreateData(
        RPGrpModelResManager::Type_ResFile,
        fn_802CA910((const char*)lbl_8038FF40 + 0x186), 0);

    for (int i = 0; i < 2; i++) {
        mpModels[i] = RPGrpModel::Construct(handle, sNames[i], 3, 0, 0);
        mpModels[i]->CreateRecord(lbl_804C53D0);
    }
}

extern const u8 lbl_8038FF00[];
extern const u8 lbl_8038FF10[];

extern f32 lbl_804BDC2C;
extern f32 lbl_804BDC30;
extern const u8 lbl_8038FE88[];
extern const u8 lbl_8038FE94[];

/**
 * @brief Rebuilds the control points and matrix rows of the stage
 *
 * @param p Stage object
 */
// TODO(fork): 99.65% registers: six fmadds in the tail loop have their
// multiply operands swapped (k first where retail has the component first)
extern "C" void fn_802DEB34(RPBoxStagePair* pPair) {
    nw4r::math::VEC3 vecs[9];
    int i;

    for (i = 0; i < 9; i++) {
        vecs[i] = RPUtlDohMath::VEC3_ZERO;
    }

    for (i = 0; i < 8; i++) {
        nw4r::math::VEC3 diff;

        pPair->mEntries[i].mMax.z = 0.0f;
        pPair->mEntries[i].mMax.y = 0.0f;
        pPair->mEntries[i].mMax.x = 0.0f;
        pPair->mEntries[i].mMin.z = 0.0f;
        pPair->mEntries[i].mMin.y = 0.0f;
        pPair->mEntries[i].mMin.x = 0.0f;

        nw4r::math::VEC3Sub(&diff, &pPair->mEntries[i].mPos,
                            &pPair->mEntries[i + 1].mPos);

        if (pPair->mIndex == 0 || pPair->mIndex == 2) {
            diff.x = 0.0f;
        } else {
            diff.z = 0.0f;
        }

        nw4r::math::VEC3 norm;
        norm.x = diff.x * ((f32*)lbl_8038FE88)[0];
        norm.y = diff.y * ((f32*)lbl_8038FE88)[1];
        norm.z = diff.z * ((f32*)lbl_8038FE88)[2];

        nw4r::math::VEC3 scaled;
        for (int j = 0; j < 2; j++) {
            nw4r::math::VEC3Scale(&scaled, &norm,
                                  j == 0 ? -1.0f : 1.0f);
            nw4r::math::VEC3Add(&vecs[i + j], &vecs[i + j], &scaled);
        }
    }

    for (i = 1; i < 8; i++) {
        pPair->mEntries[i].mUnk0C.x *= ((f32*)lbl_8038FE94)[0];
        pPair->mEntries[i].mUnk0C.y *= ((f32*)lbl_8038FE94)[1];
        pPair->mEntries[i].mUnk0C.z *= ((f32*)lbl_8038FE94)[2];

        f32 k = lbl_804BDC2C * lbl_804BDC30;
        pPair->mEntries[i].mUnk0C.x =
            vecs[i].x * k + pPair->mEntries[i].mUnk0C.x;
        pPair->mEntries[i].mUnk0C.y =
            vecs[i].y * k + pPair->mEntries[i].mUnk0C.y;
        pPair->mEntries[i].mUnk0C.z =
            vecs[i].z * k + pPair->mEntries[i].mUnk0C.z;

        k = lbl_804BDC2C * lbl_804BDC30;
        pPair->mEntries[i].mPos.x += pPair->mEntries[i].mUnk0C.x * k;
        pPair->mEntries[i].mPos.y += pPair->mEntries[i].mUnk0C.y * k;
        pPair->mEntries[i].mPos.z += pPair->mEntries[i].mUnk0C.z * k;
    }
}

/**
 * @brief Entry written by fn_802DEDDC
 */
struct Unk802DEDDC_Entry {
    f32 unk00; // at 0x0
    f32 unk04; // at 0x4
    f32 unk08; // at 0x8
    f32 unk0C; // at 0xC
    f32 unk10; // at 0x10
    f32 unk14; // at 0x14
    f32 unk18; // at 0x18
    f32 unk1C; // at 0x1C
    f32 unk20; // at 0x20
    f32 unk24; // at 0x24
    f32 unk28; // at 0x28
    f32 unk2C; // at 0x2C
};

/**
 * @brief Model seen through fn_802DEDDC
 */
struct Unk802DEDDC_Model {
    u8 pad00[2];   // at 0x00
    u8 unk2;       // at 0x2
    u8 pad3[0x3D]; // at 0x3
    void* unk40;   // at 0x40
    void* unk44;   // at 0x44
};

/**
 * @brief Object updated by fn_802DEDDC
 */
struct Unk802DEDDC_Obj {
    u8 pad0[4];                   // at 0x0
    u8 unk4;                      // at 0x4
    u8 pad5[3];                   // at 0x5
    Unk802DEDDC_Model* models[2]; // at 0x8
    Unk802DEDDC_Entry entries[9]; // at 0x10
    f32 unk1C0;                   // at 0x1C0
    f32 unk1C4;                   // at 0x1C4
    f32 unk1C8;                   // at 0x1C8
    nw4r::math::VEC3 unk1CC;       // at 0x1CC
};

/**
 * @brief Updates the object's matrix and entries from the models
 */
extern "C" void fn_802DEDDC(Unk802DEDDC_Obj* pObj) {
    Mtx mtx;
    PSMTXRotRad(mtx, 0x79, 0.017453292f * ((f32*)lbl_8038FF00)[pObj->unk4]);

    s32 idx = pObj->unk4;
    nw4r::math::VEC3* pBase = (nw4r::math::VEC3*)lbl_8038FF10;
    PSMTXTransApply(mtx, mtx, pBase[idx].x, pBase[idx].y, pBase[idx].z);

    pObj->unk1C0 = mtx[0][0];
    pObj->unk1C4 = mtx[1][0];
    pObj->unk1C8 = mtx[2][0];
    pObj->unk1CC.x = mtx[0][2];
    pObj->unk1CC.y = mtx[1][2];
    pObj->unk1CC.z = mtx[2][2];
    pObj->unk1CC *= -1.0f;

    for (int i = 0; i < 2; i++) {
        pObj->models[i]->unk2 = 0;

        nw4r::g3d::ScnObj* pScnObj =
            (nw4r::g3d::ScnObj*) * (void**)((u8*)pObj->models[i]->unk40 + 0x8);

        if (pScnObj != NULL) {
            pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL,
                            (nw4r::math::MTX34*)mtx);
        }

        ((RPGrpModel*)pObj->models[i])->SetCallback(NULL);
        ((RPGrpModel*)pObj->models[i])->Calc();
        ((RPGrpModel*)pObj->models[i])->SetCallback((IRPGrpModelCallback*)pObj);
    }

    f32 value = 0.0f;

    for (int i = 0; i < 9; i++) {
        const nw4r::math::MTX34* pMtx =
            ((RPGrpModel*)pObj->models[0])->GetWorldMtx((u8)i);

        pObj->entries[i].unk00 = pMtx->m[0][3];
        pObj->entries[i].unk04 = pMtx->m[1][3];
        pObj->entries[i].unk08 = pMtx->m[2][3];
        pObj->entries[i].unk0C = RPUtlDohMath::VEC3_ZERO.x;
        pObj->entries[i].unk10 = RPUtlDohMath::VEC3_ZERO.y;
        pObj->entries[i].unk14 = RPUtlDohMath::VEC3_ZERO.z;
        pObj->entries[i].unk2C = value;
        pObj->entries[i].unk28 = value;
        pObj->entries[i].unk24 = value;
        pObj->entries[i].unk20 = value;
        pObj->entries[i].unk1C = value;
        pObj->entries[i].unk18 = value;
    }
}

/**
 * @brief Destructor
 */
RPBoxStageEntry::~RPBoxStageEntry() {}

/**
 * @brief Clears the floating-point fields of the object
 */
RPBoxStageEntry::RPBoxStageEntry() {
    f32 value = 0.0f;

    mMax.z = value;
    mMax.y = value;
    mMax.x = value;
    mMin.z = value;
    mMin.y = value;
    mMin.x = value;
}

/**
 * @brief Empty function
 */
extern "C" void fn_802DF0F0() {}

/**
 * @brief Resets the object
 */
extern "C" void fn_802DF0F4(Unk802DD558* pObj) {
    f32 value = 0.0f;

    pObj->unk20 = 0;
    pObj->unk38 = value;
    pObj->unk34 = value;
    pObj->unk30 = value;
    pObj->unk2C = value;
    pObj->unk28 = value;
    pObj->unk24 = value;
}

/**
 * @brief Allocates and fills the entry held by the object
 */
extern "C" void fn_802DF11C(Unk802DD558* pObj) {
    Unk802DF11C_Entry* pEntry = (Unk802DF11C_Entry*)::operator new(0x10);

    pEntry->unk0 = 1;
    pEntry->unk4 = 0;
    pEntry->unk6 = pObj->unk64;
    pEntry->unk8 = 0;
    pEntry->unkC = pObj->unk60;
    pObj->unk40 = pEntry;
}

extern u8 lbl_804BF615;
extern s32 lbl_804BDC0C;
extern RPGrpCamera* lbl_804BF620;
extern "C" s32 fn_802D9830(void* pObj);

/**
 * @brief Updates the stage parts and hides those facing away from the camera
 */
extern "C" void fn_802DF590(RPBoxStage* pObj) {
    RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);
    RPGrpCamera* pCamera = lbl_804BF620;

    pObj->mpModels[1]->mFlags |= 1;

    Mtx mtx;
    PSMTXTrans(mtx, 0.0f, 55.0f, 0.0f);

    bool clipped = RPGrpRenderer::GetCurrentView()->Clip(nw4r::math::VEC3(mtx[0][3], mtx[1][3], mtx[2][3]), 35.0f);
    RPGrpModel* pPart = pObj->mpModels[2];
    if (!clipped) {
        pPart->mFlags |= 1;
    } else {
        pPart->mFlags &= 0xFFFE;
    }

    RPBoxStagePair* pPair;
    pPair = pObj->mpPair[0];
    pPair->mpModels[0]->mFlags |= 1;
    pPair->mpModels[1]->mFlags |= 1;
    pPair = pObj->mpPair[1];
    pPair->mpModels[0]->mFlags |= 1;
    pPair->mpModels[1]->mFlags |= 1;
    pPair = pObj->mpPair[2];
    pPair->mpModels[0]->mFlags |= 1;
    pPair->mpModels[1]->mFlags |= 1;
    pPair = pObj->mpPair[3];
    pPair->mpModels[0]->mFlags |= 1;
    pPair->mpModels[1]->mFlags |= 1;
    pObj->mpModels[3]->mFlags |= 1;
    pObj->mpModels[4]->mFlags |= 1;
    pObj->mpModels[5]->mFlags |= 1;
    pObj->mpModels[6]->mFlags |= 1;

    for (int i = 0; i < 2; i++) {
        if ((fn_802D9830(static_cast<Unk802E0364_Glb*>(lbl_804BF958)->unk9C->unkSlots[(u8)i]) != 0 &&
             static_cast<Unk802E0364_Glb*>(lbl_804BF958)->unkFC == 1) ||
            (i == 0 && static_cast<Unk802E0364_Glb*>(lbl_804BF958)->unkB0->unk1C == 1)) {
            if (pObj->mMode == 0) {
                for (int j = 0; j < 4; j++) {
                    pPair = pObj->mpPair[j];
                    if (nw4r::math::VEC3Dot(&pPair->mAxisZ,
                                            &pCamera->mForward) >= 0.5f) {
                        pPair->mpModels[0]->mFlags &= 0xFFFE;
                        pPair->mpModels[1]->mFlags &= 0xFFFE;
                    }
                }
                for (int j = 3; j <= 6; j++) {
                    nw4r::math::VEC3 dir = pObj->mCorners[j - 3];
                    dir.y = 0.0f;
                    nw4r::math::VEC3Normalize(&dir, &dir);
                    if (nw4r::math::VEC3Dot(&dir, &pCamera->mForward) >=
                        0.5f) {
                        pObj->mpModels[j]->mFlags &= 0xFFFE;
                    }
                }
            }
        }
    }
}

/**
 * @brief Updates the parts' flags and captures the texture when needed
 */
extern "C" void fn_802DF8D8(RPBoxStage* pObj) {
    if (!(pObj->mFlags & 1)) {
        return;
    }

    switch (lbl_804BF615) {
    case 1:
        if (lbl_804BDC0C == 2 && pObj->mMode == 0) {
            RPBoxStagePair* pPair;

            pObj->mpModels[1]->mFlags &= 0xFFFE;
            pObj->mpModels[2]->mFlags &= 0xFFFE;

            pPair = pObj->mpPair[0];
            pPair->mpModels[0]->mFlags |= 1;
            pPair->mpModels[1]->mFlags |= 1;
            pPair = pObj->mpPair[1];
            pPair->mpModels[0]->mFlags |= 1;
            pPair->mpModels[1]->mFlags |= 1;
            pPair = pObj->mpPair[2];
            pPair->mpModels[0]->mFlags |= 1;
            pPair->mpModels[1]->mFlags |= 1;
            pPair = pObj->mpPair[3];
            pPair->mpModels[0]->mFlags |= 1;
            pPair->mpModels[1]->mFlags |= 1;

            pObj->mpModels[3]->mFlags |= 1;
            pObj->mpModels[4]->mFlags |= 1;
            pObj->mpModels[5]->mFlags |= 1;
            pObj->mpModels[6]->mFlags |= 1;
        }

        if (lbl_804BDC0C == 3) {
            pObj->mpCaptureTexture->Capture();
        }
        break;
    case 2:
    case 3:
    case 4:
        if (lbl_804BDC0C == 2 && pObj->mMode == 0) {
            fn_802DF590(pObj);
        }
        break;
    }
}

/**
 * @brief Tests bit 2 of field 0xA8
 */
extern "C" u32 fn_802DFA40(RPBoxStage* pObj) {
    return (pObj->mUnkA8 >> 2) & 1;
}

/**
 * @brief Empty function
 */
extern "C" void fn_802DFA4C() {}

/**
 * @brief Sets the flags and value of the four pairs' parts
 */
extern "C" RPBoxStage* fn_802DFA50(RPBoxStage* pObj, f32 value) {
    if (pObj->mMode != 0) {
        return pObj;
    }

    RPBoxStagePair* pPair = pObj->mpPair[0];
    pPair->mpModels[0]->mpRecord->SetFrame(value);
    pPair->mpModels[1]->mpRecord->SetFrame(value);

    pPair = pObj->mpPair[1];
    pPair->mpModels[0]->mpRecord->SetFrame(value);
    pPair->mpModels[1]->mpRecord->SetFrame(value);

    pPair = pObj->mpPair[2];
    pPair->mpModels[0]->mpRecord->SetFrame(value);
    pPair->mpModels[1]->mpRecord->SetFrame(value);

    pPair = pObj->mpPair[3];
    pPair->mpModels[0]->mpRecord->SetFrame(value);
    pPair->mpModels[1]->mpRecord->SetFrame(value);

    return pObj;
}

/**
 * @brief Sets the flags and id of the four pairs' parts
 */
extern "C" RPBoxStage* fn_802DFB30(RPBoxStage* pObj, u16 id) {
    if (pObj->mMode != 0) {
        return pObj;
    }

    RPBoxStagePair* pPair = pObj->mpPair[0];
    pPair->mpModels[0]->mpRecord->SetIndex(id);
    pPair->mpModels[1]->mpRecord->SetIndex(id);

    pPair = pObj->mpPair[1];
    pPair->mpModels[0]->mpRecord->SetIndex(id);
    pPair->mpModels[1]->mpRecord->SetIndex(id);

    pPair = pObj->mpPair[2];
    pPair->mpModels[0]->mpRecord->SetIndex(id);
    pPair->mpModels[1]->mpRecord->SetIndex(id);

    pPair = pObj->mpPair[3];
    pPair->mpModels[0]->mpRecord->SetIndex(id);
    pPair->mpModels[1]->mpRecord->SetIndex(id);

    return pObj;
}

extern RPBoxBallModelList* lbl_804BF6B8;

/**
 * @brief Appends the stage's models to the global model list
 */
// TODO(fork): 98.61% registers: the loop counter and the model walker take
// each other's registers in both loops
extern "C" void fn_802DFC10(RPBoxStage* pObj) {
    int i;
    int j;
    switch (pObj->mMode) {
    case 0: {
        for (i = 0; i < 7; i++) {
            if (i <= 2) {
                pObj->mpModels[i]->UpdateFrame();
                pObj->mpModels[i]->Calc();
            }

            RPBoxBallModelList* pList = lbl_804BF6B8;
            pList->mpModels[pList->mNum++] = pObj->mpModels[i];
        }

        for (j = 0; j < 4; j++) {
            RPBoxStagePair* pPair = pObj->mpPair[j];
            for (i = 0; i < 2; i++) {
                pPair->mpModels[i]->Calc();
            RPBoxBallModelList* pList = lbl_804BF6B8;
            pList->mpModels[pList->mNum++] = pPair->mpModels[i];
            }
        }
        break;
    }
    case 1: {
        for (i = 7; i < 8; i++) {
            pObj->mpModels[i]->Calc();
            RPBoxBallModelList* pList = lbl_804BF6B8;
            pList->mpModels[pList->mNum++] = pObj->mpModels[i];
        }

        fn_802ECAC8(*(void**)((u8*)lbl_804BF958 + 0xA4));
        break;
    }
    }
}

extern f32 lbl_804BDC30;

/**
 * @brief Applies the cross product and magnitude of the entries' vectors
 */
// TODO(fork): 99.05% registers: the outer counter, the pair walker and the
// inner counter take each other's registers
extern "C" void fn_802DFD4C(RPBoxStage* pObj) {
    int i;
    switch (pObj->mMode) {
    case 0: {
        f32 scaleA = -0.004f;
        f32 threshold = 0.0f;
        f32 scaleB = 5.0f;

        for (i = 0; i < 4; i++) {
            u8* p = (u8*)pObj->mpPair[i];
            nw4r::math::VEC3 sum;
            nw4r::math::VEC3 cross;

            PSVECCrossProduct((Vec*)(p + 0x1C0), (Vec*)(p + 0x1CC),
                              (Vec*)&cross);

            u8* pEntry = p + 0x30;
            nw4r::math::VEC3* pSrc = (nw4r::math::VEC3*)(p + 0x40);
            nw4r::math::VEC3* pDst = pSrc;

            for (int j = 1; j < 8; j++) {
                sum.x = *(f32*)(pEntry + 0x28) + *(f32*)(pEntry + 0x34);
                sum.y = *(f32*)(pEntry + 0x2C) + *(f32*)(pEntry + 0x38);
                sum.z = *(f32*)(pEntry + 0x30) + *(f32*)(pEntry + 0x3C);

                if (PSVECMag((Vec*)&sum) > threshold) {
                    nw4r::math::VEC3Add(pDst, pSrc, &sum);

                    f32 f5 = scaleA * lbl_804BDC30;

                    sum.x = cross.x * f5 + sum.x;
                    sum.y = cross.y * f5 + sum.y;
                    sum.z = cross.z * f5 + sum.z;

                    *(f32*)(pEntry + 0x1C) += sum.x * scaleB;
                    *(f32*)(pEntry + 0x20) += sum.y * scaleB;
                    *(f32*)(pEntry + 0x24) += sum.z * scaleB;
                }

                pEntry += 0x30;
                pSrc = (nw4r::math::VEC3*)((u8*)pSrc + 0x30);
                pDst = (nw4r::math::VEC3*)((u8*)pDst + 0x30);
            }
        }
        break;
    }
    }
}

extern "C" void fn_802DFEDC(RPBoxStage* pObj, void* pArg) {
    fn_801C0FF4(pArg, pObj->mpObject, 1.0f);

    switch (pObj->mMode) {
    case 0:
        break;
    case 1:
        for (int i = 0; i < 5; i++) {
            fn_801C0FF4(pArg, pObj->mpObjects[i], 1.0f);
        }
        break;
    }
}

/**
 * @brief Sets the value of the object's ground and of its five entries
 */
extern "C" void fn_802DFF60(RPBoxStage* pObj, void* pArg) {
    fn_801C01C8(pArg, pObj->mpObject, 1.0f);

    switch (pObj->mMode) {
    case 0:
        break;
    case 1:
        for (int i = 0; i < 5; i++) {
            fn_801C01C8(pArg, pObj->mpObjects[i], 1.0f);
        }
        break;
    }
}

/**
 * @brief Resets the parts and notifies the object at 0x8C
 */
extern "C" void fn_802DEB34(RPBoxStagePair* pPair);

extern "C" void fn_802E02E8(RPBoxStage* pObj) {
    switch (pObj->mMode) {
    case 0:
        for (int i = 0; i < 4; i++) {
            fn_802DEB34(pObj->mpPair[i]);
        }
        break;
    }

    pObj->mpObject->VF_0x10();
}

extern "C" void* fn_802CA8D0(const char* pName);
extern const char* lbl_803C90B8[7];

//! Horizontal direction of a ring corner
struct Unk802E071C_Dir {
    f32 x; // at 0x0
    f32 z; // at 0x4
};
extern const Unk802E071C_Dir lbl_8038FEA0[4];

/**
 * @brief Stage models, seen through fn_802E071C
 */
struct Unk802E071C {
    u8 pad00[0x18];               // at 0x0
    RPGrpModel* mpModels[8];      // at 0x18
    RPBoxStagePair* mpRopes[4];  // at 0x38
    RPGrpHandle mHandle;          // at 0x48
    RPGrpHandle mExtraHandle;     // at 0x4A
    nw4r::math::VEC3 mCorners[4]; // at 0x4C
};

/**
 * @brief Builds the stage models and the ropes
 *
 * @param pObj Stage
 */
// TODO(fork): 94.58% codegen: retail passes a fifth zero argument to
// RegistFromResFile and loads the 0xE and 2 layer values before Construct
extern "C" void fn_802E071C(Unk802E071C* pObj) {
    static const char* sGymNames[] = {"box_gym"};

    RPGrpModelResManager* pResMgr = RPGrpModelResManager::GetCurrent();
    RPGrpHandle handle = pResMgr->CreateData(
        RPGrpModelResManager::Type_ResFile,
        fn_802CA910("G3D/box_ring.brres"), 0);
    pObj->mHandle = handle;

    for (int i = 0; i < 7; i++) {
        pObj->mpModels[i] =
            RPGrpModel::Construct(handle, lbl_803C90B8[i], 3, 0, 0);

        if (i != 0 && i >= 3) {
            int j = i - 3;

            f32 x = 35.0f * lbl_8038FEA0[j].x;
            f32 z = 35.0f * lbl_8038FEA0[j].z;

            pObj->mCorners[j].x = x;
            pObj->mCorners[j].z = z;
            pObj->mCorners[j].y = 8.5f;
        }

        pObj->mpModels[i]->mDrawGroup = 0;
    }

    pObj->mpModels[1]->unk3 = 0xE;
    pObj->mpModels[1]->unk4 = 0xE;
    pObj->mpModels[1]->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_TexSrt,
                                                   2);
    pObj->mpModels[1]->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_TexPat,
                                                   1);
    pObj->mpModels[1]->GetModelAnm()->RegistFromResFile(
        RPGrpModelAnm::Anm_TexSrt, 0, handle, "box_hall");
    pObj->mpModels[1]->GetModelAnm()->RegistFromResFile(
        RPGrpModelAnm::Anm_TexSrt, 1, handle,
        "box_hall2");
    pObj->mpModels[1]->GetModelAnm()->RegistFromResFile(
        RPGrpModelAnm::Anm_TexPat, 0, handle, "box_hall");

    pObj->mpModels[2]->unk3 = 1;
    pObj->mpModels[2]->unk4 = 1;
    pObj->mpModels[2]->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_TexSrt,
                                                   1);
    pObj->mpModels[2]->GetModelAnm()->RegistFromResFile(
        RPGrpModelAnm::Anm_TexSrt, 0, handle,
        "box_light");
    pObj->mpModels[2]->GetModelAnm()->Start(RPGrpModelAnm::Anm_TexSrt, 0,
                                            0.0f);

    for (int i = 0; i < 4; i++) {
        pObj->mpRopes[i] = new RPBoxStagePair(i);
    }

    handle = pResMgr->CreateData(
        RPGrpModelResManager::Type_ResFile,
        fn_802CA8D0("G3D/box_gym.brres"), 0);
    pObj->mExtraHandle = handle;

    for (int i = 7; i < 8; i++) {
        pObj->mpModels[i] = RPGrpModel::Construct(handle, sGymNames[i - 7], 3, 0, 0);
        pObj->mpModels[i]->unk3 = 0xE;
        pObj->mpModels[i]->unk4 = 2;
    }
}

/**
 * @brief Tests the pair's control points against the hit sphere
 *
 * Projects the hit position and the entries onto the pair's local X and Z
 * axes, finds where the polyline crosses the hit's X plane, and grows the
 * hit's box and the two entries' boxes with the intersection point.
 *
 * @param pPair Stage pair
 * @param pHit Hit sphere
 */
// TODO(fork): 97.87% registers: the entry bounds are addressed from
// &mEntries[i] where retail keeps a separate i*0x30 induction, and retail
// re-reads the point in each bounds block where this keeps it live
extern "C" void fn_802DE868(RPBoxStagePair* pPair, Unk803C9080* pHit) {
    nw4r::math::VEC3 point;
    nw4r::math::VEC2 hit;
    nw4r::math::VEC2 prev;
    nw4r::math::VEC2 cur;

    hit.x = nw4r::math::VEC3Dot(&pPair->mAxisX, &pHit->mPos);
    hit.y = nw4r::math::VEC3Dot(&pPair->mAxisZ, &pHit->mPos);
    f32 radius = pHit->unk44;

    for (int i = 0; i < 9; i++) {
        cur.x = nw4r::math::VEC3Dot(&pPair->mAxisX, &pPair->mEntries[i].mPos);
        cur.y = nw4r::math::VEC3Dot(&pPair->mAxisZ, &pPair->mEntries[i].mPos);

        if (i > 0 && prev.x <= hit.x && hit.x < cur.x) {
            f32 t = (prev.y - cur.y) / (prev.x - cur.x);
            f32 zAt = t * (hit.x - cur.x) + cur.y;
            f32 depth = zAt - (hit.y + radius);

            if (depth < 0.0f) {
                nw4r::math::VEC3Scale(&point, &pPair->mAxisZ, depth);

                pHit->unk20 = 1;

                f32 hx = point.x * 0.5f;
                f32 hy = point.y * 0.5f;
                f32 hz = point.z * 0.5f;

                if (hx < pHit->unk24) {
                    pHit->unk24 = hx;
                } else if (hx > pHit->unk30) {
                    pHit->unk30 = hx;
                }
                if (hy < pHit->unk28) {
                    pHit->unk28 = hy;
                } else if (hy > pHit->unk34) {
                    pHit->unk34 = hy;
                }
                if (hz < pHit->unk2C) {
                    pHit->unk2C = hz;
                } else if (hz > pHit->unk38) {
                    pHit->unk38 = hz;
                }

                nw4r::math::VEC3Scale(&point, &point, -0.5f);

                pPair->mEntries[i].Add(point);
                pPair->mEntries[i - 1].Add(point);
            }
        }

        prev.x = cur.x;
        prev.y = cur.y;
    }
}
extern "C" void fn_80302A48(void* pArg, void* pScene, Vec* pPos);

//! Bounds grown by the stage's hit test (the object at 0x4F4 of a player)
struct Unk802DFFE4_Bounds {
    char unk00[0xF0];      // at 0x0
    nw4r::math::VEC3 mMin; // at 0xF0
    nw4r::math::VEC3 mMax; // at 0xFC
    u8 mValid;             // at 0x108

    void Add(const nw4r::math::VEC3& rPos) {
        f32 x = rPos.x;
        f32 z = rPos.z;
        f32 y = rPos.y;

        mValid = 1;

        if (x < mMin.x) {
            mMin.x = x;
        } else if (x > mMax.x) {
            mMax.x = x;
        }

        if (y < mMin.y) {
            mMin.y = y;
        } else if (y > mMax.y) {
            mMax.y = y;
        }

        if (z < mMin.z) {
            mMin.z = z;
        } else if (z > mMax.z) {
            mMax.z = z;
        }
    }
}; // fabricated

//! The boxing scene, seen through fn_802DFFE4
struct Unk802DFFE4_Scene {
    char unk00[0xC4];           // at 0x0
    void* mpUnkC4;              // at 0xC4
    char unkC8[0xE0 - 0xC8];    // at 0xC8
    Unk802DAA84Obj* mpUnkE0;    // at 0xE0
    Unk802DAA84Obj* mpUnkE4;    // at 0xE4
    Unk802DAA84Obj* mpUnkE8[2]; // at 0xE8
    Unk802DAA84Obj* mpUnkF0[2]; // at 0xF0
};

/**
 * @brief Tests the players against the stage and the ropes
 *
 * @param pStage Stage
 * @param pScene Boxing scene
 */
// TODO(fork): 95.41% registers: retail clears unk40 and unk20 before the other
// floats of the element (the shared constructor's store order), and the loop
// counters swap registers
extern "C" void fn_802DFFE4(RPBoxStage* pStage, Unk802DFFE4_Scene* pScene) {
    int i;

    fn_801C01C8(pScene->mpUnkE0->mpUnk270, pStage->mpObject, 1.0f);
    fn_801C0FF4(pScene->mpUnkE4->mpUnk4F4, pStage->mpObject, 1.0f);

    for (i = 0; i < 2; i++) {
        fn_801C01C8(pScene->mpUnkE8[i]->mpUnk154, pStage->mpObject, 1.0f);
    }

    for (i = 0; i < 2; i++) {
        if (fn_801C0FF4(pScene->mpUnkF0[i]->mpUnk17C, pStage->mpObject,
                        1.0f) != 0) {
            pScene->mpUnkF0[i]->vf12(0x1000);
        }
    }

    if (pStage->mMode != 0) {
        return;
    }

    Unk803C9080 hit;
    hit.unk20 = 0;

    Unk802DAA84Mtx* pMtx = pScene->mpUnkE4->mpUnk140;
    hit.mPos.x = pMtx->mPos.x;
    hit.mPos.y = pMtx->mPos.y;
    hit.mPos.z = pMtx->mPos.z;
    hit.SetRadius(3.0f);

    switch (pStage->mMode) {
    case 0:
        for (i = 0; i < 4; i++) {
            fn_802DE868(pStage->mpPair[i], &hit);
        }
        break;
    }

    pMtx = pScene->mpUnkE0->mpUnk140;
    hit.mPos.x = pMtx->mPos.x;
    hit.mPos.y = pMtx->mPos.y;
    hit.mPos.z = pMtx->mPos.z;
    hit.SetRadius(2.0f);

    switch (pStage->mMode) {
    case 0:
        for (i = 0; i < 4; i++) {
            fn_802DE868(pStage->mpPair[i], &hit);
        }
        break;
    }

    if (hit.unk20 == 1) {
        nw4r::math::VEC3 point;
        point.x = hit.unk24 + hit.unk30;
        point.y = hit.unk28 + hit.unk34;
        point.z = hit.unk2C + hit.unk38;

        static_cast<Unk802DFFE4_Bounds*>(pScene->mpUnkE4->mpUnk4F4)
            ->Add(point);
        fn_80302A48(pScene->mpUnkC4, pScene, reinterpret_cast<Vec*>(&point));
    }
}

/**
 * @brief Collision element of the stage (vtable lbl_803C9148)
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
class RPBoxStageHit : public Unk803C9080 {
public:
    RPBoxStageHit(void* pOwner, u8 kind) : mpOwner(pOwner), mKind(kind) {}

    virtual ~RPBoxStageHit() {} // at 0x8
    virtual void unk0C();       // at 0xC
    virtual void unk10();       // at 0x10
    virtual void unk1C();       // at 0x1C

    void* mpOwner; // at 0x60
    u8 mKind;      // at 0x64
};

/**
 * @brief Object initialized by fn_802E0A04
 */
struct Unk802E0A04 {
    u8 pad00[0x10];            // at 0x0
    f32 unk10;                 // at 0x10
    f32 unk14;                 // at 0x14
    u8 pad18[0x74];            // at 0x18
    RPBoxStageHit* unk8C;      // at 0x8C
    RPBoxStageHit* arr90[5];   // at 0x90
    RPGrpCaptureTexture* unkA4; // at 0xA4
};

/**
 * @brief Builds the object's sub-objects and capture texture
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_802E0A04(Unk802E0A04* pObj) {
    pObj->unk8C = new RPBoxStageHit(pObj, 0);
    pObj->unk8C->unk0C();

    for (int i = 0; i < 5; i++) {
        pObj->arr90[i] = new RPBoxStageHit(pObj, 1);
        pObj->arr90[i]->unk0C();
    }

    pObj->unk10 = 0.01f;
    pObj->unk14 = 0.001f;

    pObj->unkA4 =
        new RPGrpCaptureTexture(static_cast<Unk802E0364_Glb*>(lbl_804BF958)->mpScreen, GX_TF_RGB565, 0);

    pObj->unkA4->GetCapTexture()->setWrapS(GX_REPEAT);
    pObj->unkA4->GetCapTexture()->setWrapT(GX_REPEAT);
    pObj->unkA4->SetEfbFlags(6);
    pObj->unkA4->GetCapTexture()->setClearColor(nw4r::ut::Color(0));
}

/**
 * @brief Initializes the object and its fields
 *
 * @param pObj Object to initialize
 * @return The initialized object
 */
extern "C" void* fn_802E0C58(Unk802E0C58* pObj) {
    fn_801C2A20(pObj);

    pObj->vtable = (void*)lbl_803C9100;
    pObj->unkA8 = 0;
    pObj->unkC8 = (void*)lbl_803C9168;
    pObj->unkB0 = 0xFFFFFFFF;
    pObj->unkB8 = 0xFFFFFFFF;
    pObj->unkB4 = 0xFFFFFFFF;
    pObj->unkAC = 0xFFFFFFFF;
    pObj->unkC0 = 0.0f;
    pObj->unkBC = 0.0f;
    pObj->unkC4 = 0;
    pObj->unk18 = 0;
    pObj->unk1C = 0;
    pObj->unk20 = 0;
    pObj->unk24 = 0;
    pObj->unk28 = 0;
    pObj->unk2C = 0;
    pObj->unk30 = 0;
    pObj->unk34 = 0;

    return pObj;
}

/**
 * @brief Sets the object's position to the value held by the global manager
 */
extern "C" void fn_802E0364(Unk802E0C58Obj* pObj) {
    RPBoxStageObject* pObject = pObj->mpObject;
    f32 value = static_cast<Unk802E0364_Glb*>(lbl_804BF958)->unk9C->unkSlots[0]->unk138;
    nw4r::math::VEC3 vec;

    vec.x = 0.0f;
    vec.z = 0.0f;
    vec.y = value;

    pObject->mPos = vec;
}

/**
 * @brief Initializes the geometry and the sub-objects of the boxing stage
 */
// TODO(fork): 83.67% big: copying the tuning records out of lbl_8038FBC8 into
// locals of their own (RPBoxTuningHead, RPBoxTuningVec, see the type above) took
// this body from 81.32 to 83.67 and left three things.
// - The frame is 0x110 against retail's 0x130. Retail keeps two float constants
//   live across the record block in f30 and f31 and saves both; this body keeps
//   none, so 0x10 of the frame is the pairs of a save retail makes and 0x10 is
//   the schedule of the record stores (retail stores 0x2BC and 0x2C0 some ten
//   instructions after it loads them).
// - Retail materialises one base per record (addi rX, r4, 0x168 ... 0x21C) and
//   reads the members at 0x4/0x8 off it, so it holds a pointer to the record
//   rather than indexing the table flat; twenty instructions hang on that.
// - The allocation tail ends in a virtual call through the new object's member at
//   0x144, slot 0xc, and not in the free functions fn_802D6DEC, fn_802D8598,
//   fn_802D4CB8 and fn_80301F0C, so those four objects need their class before
//   the tail can be written as constructors.
extern "C" void fn_802DD558(Unk802DDF2C* pObj) {
    pObj->unk1BC = 0xA;
    pObj->unk1BE = 0xA;
    pObj->unk1C0 = 2.0f;
    pObj->unk1C4 = 2.0f;
    pObj->unk1C8 = 0.5f;
    pObj->unk1CC = 0.1f;
    pObj->unk1D0 = 0.2f;
    pObj->unk1D4 = 0.2f;
    pObj->unk1D8 = 0.7f;
    pObj->unk1DC = 5.0f;
    pObj->unk1E0 = 10.0f;
    pObj->unk1EC = 0.01f;
    pObj->unk1F0 = 0.02f;
    pObj->unk1F4 = 0.005f;
    pObj->unk1F8 = 0x1E;
    pObj->unk1FC = 0.5f;
    pObj->unk200 = 0.1f;
    pObj->unk204 = 5.0f;
    pObj->unk208 = 0.12f;
    pObj->unk20C = 0.15f;
    pObj->unk210 = 0.15f;
    pObj->unk214 = 0.0f;
    pObj->unk218 = 2.0f;
    RPBoxTuningHead head = lbl_8038FBC8.unk148;
    pObj->unk244 = head.unk00;
    pObj->unk248 = head.unk04;
    pObj->unk24C = head.unk08;
    pObj->unk250 = head.unk0C;
    pObj->unk254 = head.unk10;
    pObj->unk258 = head.unk14;
    pObj->unk25C = head.unk18;
    pObj->unk260 = head.unk1C;

    RPBoxTuningVec vec168 = lbl_8038FBC8.unk168[0];
    pObj->unk264 = vec168.x;
    pObj->unk268 = vec168.y;
    pObj->unk26C = vec168.z;

    RPBoxTuningVec vec174 = lbl_8038FBC8.unk168[1];
    pObj->unk220 = vec174.x;
    pObj->unk224 = vec174.y;
    pObj->unk228 = vec174.z;

    pObj->unk234 = 6.0f;
    pObj->unk238 = 1.0f;
    pObj->unk23C = -0.7f;
    pObj->unk240 = 0.1f;
    pObj->unk270 = 0.7f;
    pObj->unk274 = 0.8f;

    RPBoxTuningVec vec180 = lbl_8038FBC8.unk168[2];
    pObj->unk27C = vec180.x;
    pObj->unk280 = vec180.y;
    pObj->unk284 = vec180.z;

    RPBoxTuningVec vec18C = lbl_8038FBC8.unk168[3];
    pObj->unk288 = vec18C.x;
    pObj->unk28C = vec18C.y;
    pObj->unk290 = vec18C.z;

    RPBoxTuningVec vec198 = lbl_8038FBC8.unk168[4];
    pObj->unk294 = vec198.x;
    pObj->unk298 = vec198.y;
    pObj->unk29C = vec198.z;

    RPBoxTuningVec vec1A4 = lbl_8038FBC8.unk168[5];
    pObj->unk2A0 = vec1A4.x;
    pObj->unk2A4 = vec1A4.y;
    pObj->unk2A8 = vec1A4.z;

    RPBoxTuningVec vec1B0 = lbl_8038FBC8.unk168[6];
    pObj->unk2AC = vec1B0.x;
    pObj->unk2B0 = vec1B0.y;
    pObj->unk2B4 = vec1B0.z;

    RPBoxTuningVec vec1BC = lbl_8038FBC8.unk168[7];
    pObj->unk2B8 = vec1BC.x;
    pObj->unk2BC = vec1BC.y;
    pObj->unk2C0 = vec1BC.z;

    RPBoxTuningVec vec2C4 = {0.0f, 0.0f, 0.0f};
    pObj->unk2C4 = vec2C4.x;
    pObj->unk2C8 = vec2C4.y;
    pObj->unk2CC = vec2C4.z;

    pObj->unk2D0 = 0.3f;
    pObj->unk2D4 = -0.1f;

    RPBoxTuningVec vec1C8 = lbl_8038FBC8.unk168[8];
    pObj->unk2D8 = vec1C8.x;
    pObj->unk2DC = vec1C8.y;
    pObj->unk2E0 = vec1C8.z;

    RPBoxTuningVec vec1D4 = lbl_8038FBC8.unk168[9];
    pObj->unk2E4 = vec1D4.x;
    pObj->unk2E8 = vec1D4.y;
    pObj->unk2EC = vec1D4.z;

    RPBoxTuningVec vec1E0 = lbl_8038FBC8.unk168[10];
    pObj->unk2F0 = vec1E0.x;
    pObj->unk2F4 = vec1E0.y;
    pObj->unk2F8 = vec1E0.z;

    pObj->unk2FC = 0.05f;
    pObj->unk300 = 0.05f;
    pObj->unk304 = 0.05f;
    pObj->unk308 = 0.05f;
    pObj->unk30C = 0.0f;
    pObj->unk310 = 0.2f;
    pObj->unk314 = 0.2f;

    RPBoxTuningVec vec1EC = lbl_8038FBC8.unk168[11];
    pObj->unk318 = vec1EC.x;
    pObj->unk31C = vec1EC.y;
    pObj->unk320 = vec1EC.z;

    RPBoxTuningVec vec1F8 = lbl_8038FBC8.unk168[12];
    pObj->unk324 = vec1F8.x;
    pObj->unk328 = vec1F8.y;
    pObj->unk32C = vec1F8.z;
    pObj->unk330 = 2.0f;
    pObj->unk334 = 1.0f;
    pObj->unk338 = 0.5f;

    RPBoxTuningVec vec204 = lbl_8038FBC8.unk168[13];
    pObj->unk33C = vec204.x;
    pObj->unk340 = vec204.y;
    pObj->unk344 = vec204.z;

    pObj->unk348 = 0.015f;
    pObj->unk34C = 0.1f;
    pObj->unk350 = 0.1f;
    pObj->unk354 = 0.01f;
    pObj->unk358 = 0.8f;
    pObj->unk35C = 2.5f;
    pObj->unk360 = 3.0f;

    RPBoxTuningVec vec210 = lbl_8038FBC8.unk168[14];
    pObj->unk384 = vec210.x;
    pObj->unk388 = vec210.y;
    pObj->unk38C = vec210.z;

    RPBoxTuningVec vec21C = lbl_8038FBC8.unk168[15];
    pObj->unk390 = vec21C.x;
    pObj->unk394 = vec21C.y;
    pObj->unk398 = vec21C.z;

    pObj->unk374 = 0x50;
    pObj->unk378 = 1.5f;
    pObj->unk37C = 1.5f;
    pObj->unk39C = 3.0f;
    pObj->unk380 = 1.0f;
    pObj->unk370 = 0.01f;
    pObj->unk364 = 0.5f;
    pObj->unk368 = 1.0f;
    pObj->unk36C = 0.6f;
    pObj->unk3B8 = 0.5f;
    pObj->unk3BC = 2.0f;
    pObj->unk3C0 = 0.1f;
    pObj->unk3A0 = 0.5f;
    pObj->unk3A4 = 1.0f;
    pObj->unk3A8 = 0.6f;
    pObj->unk3AC = 4;
    pObj->unk3B0 = 2.0f;
    pObj->unk3B4 = 8.0f;

    Unk802DD558Alloc* p;

    p = static_cast<Unk802DD558Alloc*>(::operator new(0xBC));
    if (p != NULL) {
        p = static_cast<Unk802DD558Alloc*>(fn_802F6C20(p, pObj));
    }
    pObj->unkB4 = p;

    p = static_cast<Unk802DD558Alloc*>(::operator new(0x278));
    if (p != NULL) {
        p = static_cast<Unk802DD558Alloc*>(fn_80303B9C(p, pObj));
    }
    pObj->unkC4 = p;

    p = static_cast<Unk802DD558Alloc*>(::operator new(0x160));
    pObj->unkCC = fn_80304604(p);

    p = static_cast<Unk802DD558Alloc*>(::operator new(0x34));
    pObj->unkC8 = fn_803048C4(p);

    p = static_cast<Unk802DD558Alloc*>(::operator new(0x50));
    if (p != NULL) {
        p = reinterpret_cast<Unk802DD558Alloc*>(new (p) Unk803C9CD8());
    }
    pObj->unkD0 = p;

    p = static_cast<Unk802DD558Alloc*>(::operator new(0x1C));
    if (p != NULL) {
        p = reinterpret_cast<Unk802DD558Alloc*>(new (p) Unk803C9D1C());
    }
    pObj->unkD4 = p;

    p = static_cast<Unk802DD558Alloc*>(::operator new(0x34));
    if (p != NULL) {
        p = reinterpret_cast<Unk802DD558Alloc*>(new (p) Unk803C9CE8());
    }
    pObj->unkD8 = p;

    pObj->unkDC = new Unk803C9D38;

    p = static_cast<Unk802DD558Alloc*>(::operator new(0x500));
    if (p != NULL) {
        p->unk144 = (void*)lbl_803C8FF0;
        p->unk0 = pObj;
        p->unk20 = (void*)lbl_803C904C;
        p->unk8 = -1;
        p->unk10 = -1;
        p->unkC = -1;
        p->unk4 = -1;
        p->unk18 = 0.0f;
        p->unk14 = 0.0f;
        p->unk1C = 0;
        p->unk40 = (void*)lbl_803C9040;
        p->unk28 = -1;
        p->unk30 = -1;
        p->unk2C = -1;
        p->unk24 = -1;
        p->unk38 = 0.0f;
        p->unk34 = 0.0f;
        p->unk3C = 0;
        p->unkF8 = (void*)lbl_803C90A0;
        p->unk140 = 0;
        p->unk144 = (void*)lbl_803C8EE0;
        p->unk2A0 = (void*)lbl_803C90A0;
        p->unk36C = (void*)lbl_803C90A0;
        p->unk430 = (void*)lbl_803C8F70;
        p->unk418 = -1;
        p->unk420 = -1;
        p->unk41C = -1;
        p->unk414 = -1;
        p->unk428 = 0.0f;
        p->unk424 = 0.0f;
        p->unk42C = 0;
    }
    pObj->unkE4 = p;
    fn_802D6DEC(p);

    p = static_cast<Unk802DD558Alloc*>(::operator new(0x274));
    if (p != NULL) {
        p->unk144 = (void*)lbl_803C8FF0;
        p->unk0 = pObj;
        p->unk20 = (void*)lbl_803C904C;
        p->unk8 = -1;
        p->unk10 = -1;
        p->unkC = -1;
        p->unk4 = -1;
        p->unk18 = 0.0f;
        p->unk14 = 0.0f;
        p->unk1C = 0;
        p->unk40 = (void*)lbl_803C9040;
        p->unk28 = -1;
        p->unk30 = -1;
        p->unk2C = -1;
        p->unk24 = -1;
        p->unk38 = 0.0f;
        p->unk34 = 0.0f;
        p->unk3C = 0;
        p->unkF8 = (void*)lbl_803C90A0;
        p->unk140 = 0;
        p->unk144 = (void*)lbl_803C8F80;
    }
    pObj->unkE0 = p;
    fn_802D8598(p);

    for (int i = 0; i < 2; i++) {
        p = static_cast<Unk802DD558Alloc*>(::operator new(0x68C));
        if (p != NULL) {
            p = static_cast<Unk802DD558Alloc*>(fn_802D4E64(p, pObj, i));
        }
        pObj->unkE8[i] = p;
        fn_802D4CB8(p);
    }

    for (int i = 0; i < 2; i++) {
        p = static_cast<Unk802DD558Alloc*>(::operator new(0x398));
        if (p != NULL) {
            p = static_cast<Unk802DD558Alloc*>(fn_803021B4(p, pObj, i));
        }
        pObj->unkF0[i] = p;
        fn_80301F0C(p);
    }

    p = static_cast<Unk802DD558Alloc*>(::operator new(0x84));
    if (p != NULL) {
        p = reinterpret_cast<Unk802DD558Alloc*>(
            new (p) RPBoxGlove(reinterpret_cast<UnkBoxer*>(pObj)));
    }
    pObj->unkB8 = p;
    fn_802E58DC();

    p = static_cast<Unk802DD558Alloc*>(::operator new(0x68));
    if (p != NULL) {
        p->unk64 = (void*)lbl_803C8E14;
        p->unk0 = pObj;
        p->unk20 = (void*)lbl_803C8E2C;
        p->unk8 = -1;
        p->unk10 = -1;
        p->unkC = -1;
        p->unk4 = -1;
        p->unk18 = 0.0f;
        p->unk14 = 0.0f;
        p->unk1C = 0;
        p->unk40 = (void*)lbl_803C8E20;
        p->unk28 = -1;
        p->unk30 = -1;
        p->unk2C = -1;
        p->unk24 = -1;
        p->unk38 = 0.0f;
        p->unk34 = 0.0f;
        p->unk3C = 0;
    }
    pObj->unkF8 = p;

    p = static_cast<Unk802DD558Alloc*>(::operator new(0x316C));
    if (p != NULL) {
        p = reinterpret_cast<Unk802DD558Alloc*>(
            new (p) UnkBoxTrail(reinterpret_cast<UnkBoxer*>(pObj)));
    }
    pObj->unkBC = p;

    p = static_cast<Unk802DD558Alloc*>(::operator new(0x4CC));
    if (p != NULL) {
        p = reinterpret_cast<Unk802DD558Alloc*>(new (p) Unk802EB22CCam(pObj));
    }
    pObj->unkC0 = p;
}

/**
 * @brief Advances the stage's state machine and the model of the current mode
 */
extern "C" void fn_802DF174(Unk802E0C58Obj* pObj) {
    pObj->mState.Calc(lbl_804BDC30);

    switch (pObj->mState.mState) {
    case 0: {
        f32 zero;
        f32 timer;
        timer = pObj->mState.mTimer;
        zero = 0.0f;
        if (zero == timer) {
            pObj->mUnkA8 |= 4;
            UnkBoxScene* pScene = static_cast<UnkBoxScene*>(lbl_804BF958);
            pScene->mpMgr->mpInfo->mpCamera->RequestState(1);
        }

        if (pObj->mState.mPrevState == ERPBoxState_1 && pObj->mState.mTimer > 1.0f &&
            pObj->mState.mUnk18 == 0) {
            pObj->mpModels[1]->GetModelAnm()->Cancel(
                RPGrpModelAnm::Anm_TexPat, 0);

            RPGrpTexture texture(pObj->mpCaptureTexture);
            pObj->mpModels[1]->ReplaceTexture(
                (const char*)lbl_8038FF40 + 0x199, texture, true);

            pObj->mpModels[1]->GetModelAnm()->Cancel(
                RPGrpModelAnm::Anm_TexSrt, 0);
            pObj->mpModels[1]->GetModelAnm()->Start(
                RPGrpModelAnm::Anm_TexSrt, 1, 0.0f);
            pObj->mpModels[1]->GetModelAnm()->SetUpdateRate(
                RPGrpModelAnm::Anm_TexSrt, 1, 0.0f);
            pObj->mState.mUnk18 = 1;
            return;
        }

        if (pObj->mState.mTimer >= 1200.0f) {
            pObj->mState.mNextState = ERPBoxState_1;
        }
        break;
    }

    case 1: {
        f32 zero;
        f32 timer;
        f32 threshold;
        timer = pObj->mState.mTimer;
        zero = 0.0f;
        threshold = 15.0f;

        if (zero == timer) {
            UnkBoxScene* pScene = static_cast<UnkBoxScene*>(lbl_804BF958);
            pScene->mpMgr->mpInfo->mpCamera->RequestState(2);

            pObj->mUnkD0 = 0.0f;
            pObj->mUnkCC++;
            if (pObj->mUnkCC > 4) {
                pObj->mUnkCC = 0;
            }

            pObj->mpModels[1]->GetModelAnm()->Start(
                RPGrpModelAnm::Anm_TexPat, 0, 1.0f);
            pObj->mpModels[1]->GetModelAnm()->SetUpdateRate(
                RPGrpModelAnm::Anm_TexPat, 0, 0.0f);
            pObj->mpModels[1]->GetModelAnm()->Cancel(
                RPGrpModelAnm::Anm_TexSrt, 1);
            pObj->mpModels[1]->GetModelAnm()->Start(
                RPGrpModelAnm::Anm_TexSrt, 0, 0.0f);
            pObj->mUnkA8 &= ~4;
        }

        s32 active = 0;
        if (threshold < pObj->mState.mTimer &&
            pObj->mState.mTimer < 800.0f + threshold) {
            active = 1;
        }
        if (active != 0) {
            pObj->mUnkD0 += fn_802CACB8(lbl_804BF958);
        }

        pObj->mpModels[1]->GetModelAnm()->SetFrame(
            RPGrpModelAnm::Anm_TexSrt, 0,
            800.0f * (f32)pObj->mUnkCC + pObj->mUnkD0);
        pObj->mpModels[1]->GetModelAnm()->SetUpdateRate(
            RPGrpModelAnm::Anm_TexSrt, 0, 0.0f);

        if (pObj->mState.mTimer >= 1.0f + (2.0f * threshold + 800.0f)) {
            UnkBoxScene* pScene = static_cast<UnkBoxScene*>(lbl_804BF958);
            if (pScene->mpA0->mState == 4) {
                pObj->mState.Reset(ERPBoxState_1);
            } else {
                pObj->mState.mNextState = ERPBoxState_0;
            }
        }
        break;
    }
    }
}

/**
 * @brief Resets the object when it is not running
 */
extern "C" void fn_802E03A0(Unk802E0C58Obj* pObj) {
    switch (pObj->mMode) {
    case 0:
        fn_802DF174(pObj);
        break;
    }
}

extern "C" void fn_801DABE8(void* pObj, void* pArg);
extern "C" void fn_801DAABC(void* pObj, void* pArg);
extern "C" void fn_802328F4(void* pObj, void* pArg);
extern const char* lbl_803C90D8[4];
extern const nw4r::math::VEC3* const lbl_803C90E8[5];
extern const char* lbl_804BE8E0[2];
extern const char* lbl_804BE8E8[2];
extern const char* lbl_804BE8F0[2];

/**
 * @brief Loads the stage scene resources for the current mode
 */
// TODO(fork): 98.94% registers: the mode test is retail's own shape once it is
// written as two BOOLs assumed TRUE and cleared on failure, with the state read
// declared after them and `mode != 0` on the store - that is what produces
// retail's `li 1` pair, the assume-true ladder and the final neg/or/srwi
// normalisation, and it took this body from 95.54 to 98.94. What is left is the
// register map of the four live pointers: retail keeps the light manager in r31,
// the light map in r30 and bloom in r29, this body swaps that order and puts the
// light manager in r29 with the fog manager in r23 against retail's r26, which
// also rotates the case 1 copy's 15 temporaries one register (ours starts at r4,
// retail at r26)
extern "C" void fn_802E03B8(Unk802E0C58Obj* pObj) {
    BOOL mode = TRUE;
    BOOL isMenu = TRUE;
    s32 state = static_cast<Unk802E0364_Glb*>(lbl_804BF958)->unkAC->unk0;
    if (state != 2 && state != 3) isMenu = FALSE;
    if (!isMenu && state != 4) mode = FALSE;
    pObj->mMode = mode != 0;

    RPGrpModelScene* pScene =
        RPGrpModelManager::GetCurrent()->GetModelScene(0);
    RPGrpLightManager* pLightMgr = pScene->mpLightManager;
    RPGrpFogManager* pFogMgr = pScene->mpFogManager;

    RPGrpDrawPathLightMap* pLightMap = RPGrpModelManager::GetCurrent()
                                           ->GetDrawPathManager(0)
                                           ->GetDrawPathLightMap();
    RPGrpDrawPathBloom* pBloom = RPGrpModelManager::GetCurrent()
                                     ->GetDrawPathManager(0)
                                     ->GetDrawPathBloom();

    pLightMgr->LoadScnLight(pObj->mHandles[pObj->mMode],
                            lbl_804BE8E0[pObj->mMode], 0.0f, -1);
    pFogMgr->LoadScnFog(pObj->mHandles[pObj->mMode],
                        lbl_804BE8E0[pObj->mMode], 0.0f);

    if (pObj->mMode == 0) {
        fn_801DABE8(pLightMgr, fn_802CA910(lbl_803C90D8[pObj->mMode]));
    } else {
        s32 index = static_cast<Unk802E0364_Glb*>(lbl_804BF958)->unkAC->unk0 - 1;
        fn_801DABE8(pLightMgr, fn_802CA910(lbl_803C90D8[index]));
    }

    void* pLightName = fn_802CA910(lbl_804BE8E8[pObj->mMode]);
    fn_801DAABC(pLightMap->GetLightTextureManager(), pLightName);
    void* pBloomName = fn_802CA910(lbl_804BE8F0[pObj->mMode]);
    fn_802328F4((u8*)pBloom->GetBloom() + 0x7C, pBloomName);

    RPBoxStageObject* pObject = pObj->mpObject;
    pObject->unk4 = 3;
    pObject->unk44 = RPUtlDohMath::AXIS_YP.x;
    pObject->unk48 = RPUtlDohMath::AXIS_YP.y;
    pObject->unk4C = RPUtlDohMath::AXIS_YP.z;
    if (!(pObject->mFlags & 1)) {
        pObject->mScale.x = pObject->mScale.y = pObject->mScale.z = 1e20f;
    }

    switch (pObj->mMode) {
    case 0:
        pObj->mState.Reset(ERPBoxState_1);
        pObj->mUnkCC = 0;
        pObj->mUnkD0 = 0.0f;
        for (int i = 0; i < 4; i++) {
            fn_802DEDDC((Unk802DEDDC_Obj*)pObj->mpPair[i]);
        }
        break;
    case 1:
        for (int i = 0; i < 5; i++) {
            Vec positions[5] = {
                {-164.0f, 0.0f, 0.0f},
                {0.0f, 0.0f, -110.0f},
                {132.0f, 0.0f, 0.0f},
                {0.0f, 0.0f, 14.0f},
                {0.0f, 32.0f, 0.0f},
            };
            nw4r::math::VEC3 pos;
            pos.x = positions[i].x;
            pos.y = positions[i].y;
            pos.z = positions[i].z;
            pObj->mpObjects[i]->mPos = pos;
            RPBoxStageObject* pObject = pObj->mpObjects[i];
            pObject->unk4 = 3;
            const nw4r::math::VEC3* pAxis = lbl_803C90E8[i];
            pObject->unk44 = pAxis->x;
            pObject->unk48 = pAxis->y;
            pObject->unk4C = pAxis->z;
            if (!(pObject->mFlags & 1)) {
                pObject->mScale.x = pObject->mScale.y = pObject->mScale.z =
                    1e20f;
            }
        }
        break;
    }
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802E0CEC(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802E0D2C(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * TODO(fork): R13 kept: the destructive destructor is written out by hand
 * because `Unk802E0C58Obj::~Unk802E0C58Obj() {}` emits 0x58 bytes against
 * retail's 0x5C - retail guards the base stub's destructor with a second null
 * check that no plain destructor body produces - and spelling it as the class
 * destructor would also move the mangled name onto the thunk that calls it
 * (fn_802DE634 for the sibling dtor fn_802DDED0).
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802E0BFC(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destructor
 */
RPBoxStagePair::~RPBoxStagePair() {}
