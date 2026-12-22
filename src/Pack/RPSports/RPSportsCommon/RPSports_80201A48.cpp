#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPSports/RPSportsCommon/RPSports_80201A48.h>

#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

// Extern Functions
extern "C" void fn_801C48F4(void* pObj, void* pUnk);
extern "C" int fn_801C4900(void* pObj, void* pSub);
extern "C" int fn_801F93FC(void* pObj);
extern "C" int fn_801F9410(void* pObj);
extern "C" void fn_8020D0EC(void* pObj, u8 arg);
extern "C" void fn_8020D6E0(void* pObj, u8 arg);
extern "C" void fn_801FF958(void* pObj, int arg);
extern "C" void fn_801FF988(void* pObj);
extern "C" void fn_801FF9D0(void* pObj, void* pPane, f32 arg2, f32 arg3, int arg4);
extern "C" void fn_801FFC74(void* pObj);

// Extern Data
extern Unk80201A48Mgr* lbl_804BF730;
extern void* lbl_804BF740;
f32 lbl_804BF758;
s32 lbl_804BF75C;
f32 lbl_804BDD18 = 60.0f;
f32 lbl_804BDD1C = 15.0f;
f32 lbl_804BDD20 = 3.0f;
f32 lbl_804BDD24 = 20.0f;
f32 lbl_804BDD28 = 20.0f;
f32 lbl_804BDD2C = 80.0f;
f32 lbl_804BDD30 = -3.0f;
f32 lbl_804BDD34 = 3.0f;
extern char lbl_80389958[];
extern char lbl_80389EE0[];

/**
 * @brief Sub-object used by the animation functions
 */
struct Unk80201A48Sub {
    u8 pad_00[0x5];     // offset 0x0, size 0x5
    u8 field_0x5;       // offset 0x5, size 0x1
    u16 field_0x6;      // offset 0x6, size 0x2
    s16 field_0x8;      // offset 0x8, size 0x2
    u8 pad_A[0x10 - 0xA]; // offset 0xA, size 0x6
    f32 field_0x10;     // offset 0x10, size 0x4
    f32 field_0x14;     // offset 0x14, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk80201A48 {
    u8 pad_00[0x28];       // offset 0x0, size 0x28
    void* field_0x28;      // offset 0x28, size 0x4
    u8 pad_2C[0x3C - 0x2C]; // offset 0x2C, size 0x10
    s32 field_0x3C;        // offset 0x3C, size 0x4
    u8 pad_40[0x78 - 0x40]; // offset 0x40, size 0x38
    u32 field_0x78;        // offset 0x78, size 0x4
    u8 pad_7C[0x170 - 0x7C]; // offset 0x7C, size 0xF4
    RPSysLayout* pLayout;  // offset 0x170, size 0x4
    RPSysLytAnmObj* pAnmObj; // offset 0x174, size 0x4
    RPSysLytAnmObj* pAnmObj178; // offset 0x178, size 0x4
    RPSysLytAnmObj* pAnmObj17C; // offset 0x17C, size 0x4
    RPSysLytAnmObj* pAnmObj180; // offset 0x180, size 0x4
    void* field_0x184;     // offset 0x184, size 0x4
    u8 pad_188[0x190 - 0x188]; // offset 0x188, size 0x8
    RPSysLytAnmObj* pSub;  // offset 0x190, size 0x4
    nw4r::lyt::Pane* pPane194; // offset 0x194, size 0x4
    nw4r::lyt::Pane* pPane198; // offset 0x198, size 0x4
    nw4r::lyt::Pane* pIcon; // offset 0x19C, size 0x4
    nw4r::lyt::Pane* pPane1A0; // offset 0x1A0, size 0x4
    nw4r::lyt::Pane* pPane1A4; // offset 0x1A4, size 0x4
    void* field_0x1A8;     // offset 0x1A8, size 0x4
    u8 pad_1AC[0x1B4 - 0x1AC]; // offset 0x1AC, size 0x8
    nw4r::lyt::Pane* pPane1B4; // offset 0x1B4, size 0x4
    nw4r::lyt::Pane* pPane1B8; // offset 0x1B8, size 0x4
    nw4r::lyt::Pane* pPane1BC; // offset 0x1BC, size 0x4
    u8 pad_1C0[0x224 - 0x1C0]; // offset 0x1C0, size 0x64
    RPSysEffect* mEffects[9]; // offset 0x224, size 0x24
    u32 field_0x248;       // offset 0x248, size 0x4
    s32 field_0x24C;       // offset 0x24C, size 0x4
    s32 field_0x250;       // offset 0x250, size 0x4
    s32 field_0x254;       // offset 0x254, size 0x4
    f32 field_0x258;       // offset 0x258, size 0x4
    u8 field_0x25C;        // offset 0x25C, size 0x1
    u8 field_0x25D;        // offset 0x25D, size 0x1
    u8 pad_25E[0x318 - 0x25E]; // offset 0x25E, size 0xBA
    void* field_0x318;     // offset 0x318, size 0x4
};

/**
 * @brief Object whose layout is drawn by fn_8020427C
 */
struct Unk8020427C {
    u8 pad_00[0x98];     // offset 0x0, size 0x98
    RPSysLayout* pLayout; // offset 0x98, size 0x4
};

/**
 * @brief Object whose stored member function is called by the functions below
 */
class Unk8020373CObj {
public:
    void vfn_0x0();
};

/**
 * @brief Object whose member function stored at offset 0x14 is called
 */
struct Unk8020373C {
    u32 unk0;                          // at 0x0
    Unk8020373CObj* mpObj;             // at 0x4
    u32 unk8[3];                       // at 0x8
    void (Unk8020373CObj::*mpFunc)();   // at 0x14
};

/**
 * @brief Object whose member function stored at offset 0x8 is called
 */
struct Unk8020376C {
    u32 unk0;                          // at 0x0
    Unk8020373CObj* mpObj;             // at 0x4
    void (Unk8020373CObj::*mpFunc)();   // at 0x8
};

/**
 * @brief One entry of the table initialised by fn_8020379C
 */
struct Unk8020379CEntry {
    s32 field_0x0; // at 0x0
    s32 field_0x4; // at 0x4
    s32 field_0x8; // at 0x8
    s32 field_0xC; // at 0xC
    s32 field_0x10; // at 0x10
    s32 field_0x14; // at 0x14
    s32 field_0x18; // at 0x18
};

extern Unk8020379CEntry lbl_804A4AA0[];

/**
 * @brief Object targeted by the member functions stored in the sub-objects
 * below (the shape Unk8020373C uses for the same kind of callback)
 */
class Unk802030CCObj {
public:
    virtual void vfn_0x0();
};

/**
 * @brief One of the nine sub-objects constructed by fn_802030CC
 */
struct Unk802030CCSub {
    void** mpVTable;                             // at 0x0
    Unk802030CCObj* mpObj;                       // at 0x4
    void (Unk802030CCObj::*mpFunc1)();           // at 0x8
    void (Unk802030CCObj::*mpFunc2)();           // at 0x14
};

/**
 * @brief View of Unk80201A48 around the parts fn_802030CC constructs
 */
struct Unk802030CCView {
    u8 pad_00[0x28];                             // at 0x0
    void** mpVTable28;                           // at 0x28
    void** mpVTable2C;                           // at 0x2C
    u8 pad_30[0x4C - 0x30];                      // at 0x30
    Unk802030CCSub mSubs[9];                     // at 0x4C
    s32 mUnk16C;                                 // at 0x16C
};

/**
 * @brief Prototype table at lbl_803C3198 read by fn_802030CC: the nine
 * effect names and the eighteen member functions assigned to the
 * sub-objects, two per sub-object
 */
struct Unk802030CCProto {
    const char* mpAnmNames[8];                   // at 0x0
    const char* mpPaneNames[11];                 // at 0x20
    u8 pad_4C[0xB0 - 0x4C];                      // at 0x4C
    const char* mpNames[9];                      // at 0xB0
    void (Unk802030CCObj::*mpFuncs[18])();       // at 0xD4
};

extern Unk802030CCProto lbl_803C3198;
extern char lbl_803C3344[];
extern char lbl_803C33B0[];

extern "C" void fn_801C4994(void* pObj);
extern "C" void* fn_801F1CF0(void* pObj);

// Extern Data
extern f32 lbl_804C21B4;
extern f32 lbl_804C21B8;
extern f32 lbl_804C21BC;

// Extern Functions
extern "C" void fn_801C8A08(void* pObj, u32 arg);
extern "C" u32 fn_801CDE0C(void* pObj);
extern "C" void fn_8020DED4(void* pObj);
extern "C" void fn_8020EDBC(void* pObj, void* pLayout);

/**
 * @brief Two-word value passed to fn_802041D0
 */
struct Unk802041D0Arg {
    u32 field_0x0; // at 0x0
    u32 field_0x4; // at 0x4
};

/**
 * @brief Object with a virtual table whose slots are called by this unit
 */
class Unk80204284Obj {
public:
    virtual void vfn0(); // at 0x8
    virtual void vfn1(); // at 0xC
    virtual void vfn2(); // at 0x10
    virtual void vfn3(); // at 0x14
};

/**
 * @brief Object operated on by fn_80204284 and fn_8020431C
 */
struct Unk8020431C {
    u8 pad_00[0x30];           // offset 0x0, size 0x30
    nw4r::lyt::Pane* pPane;     // offset 0x30, size 0x4
    u8 pad_34[0x78 - 0x34];     // offset 0x34, size 0x44
    u32 field_0x78;            // offset 0x78, size 0x4
    void* field_0x7C;          // offset 0x7C, size 0x4
    u8 pad_80[0x90 - 0x80];     // offset 0x80, size 0x10
    RPGrpScreen* pScreen;      // offset 0x90, size 0x4
    RPSysLayout* pLayout;      // offset 0x94, size 0x4
    RPSysLayout* pLayout98;    // offset 0x98, size 0x4
    u8 pad_9C[0xA8 - 0x9C];     // offset 0x9C, size 0xC
    Unk80204284Obj obj;        // offset 0xA8
    u8 pad_AC[0x310 - 0xAC];    // offset 0xAC, size 0x264
    RPSysKokeshiIcon* pIcon;    // offset 0x310, size 0x4
    u8 pad_314[0x318 - 0x314];  // offset 0x314, size 0x4
    void* field_0x318;        // offset 0x318, size 0x4
    u8 pad_31C[0x338 - 0x31C]; // offset 0x31C, size 0x1
    Unk80204284Obj* pObj338;   // offset 0x338, size 0x4
    void* field_0x33C;        // offset 0x33C, size 0x4
};

// Extern Functions
extern "C" int fn_801FF9B0(void* pObj);

// Extern Functions
extern "C" void fn_801C4914(void* pObj);
extern "C" void fn_801F1C2C(void* pObj);

// Extern Data
extern Unk80201A48Mode* lbl_804BF708;

// Extern Functions
extern "C" void fn_801F18FC(void* pObj, void* pPos, int arg, int x);
extern "C" void* getActiveCursorPos__18RPSysCursorDrawMgrCFv(void* pMgr);

// Extern Data
extern void* spInstance__18RPSysCursorDrawMgr;

/**
 * @brief 3D vector
 */
struct Unk80202D34Vec {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

/**
 * @brief Object with the position fields used by fn_80202D34
 */
struct Unk80202D34Pos {
    u8 pad_00[0x90]; // offset 0x0, size 0x90
    f32 field_0x90;  // offset 0x90, size 0x4
    u8 pad_94[0xA0 - 0x94]; // offset 0x94, size 0xC
    f32 field_0xA0;  // offset 0xA0, size 0x4
    u8 pad_A4[0xB0 - 0xA4]; // offset 0xA4, size 0xC
    f32 field_0xB0;  // offset 0xB0, size 0x4
};

// Extern Functions
extern "C" void* fn_801F9390(void* pObj, int arg);

// Extern Data
extern void* lbl_803C31E4[];

// Extern Functions
extern "C" void fn_801AF40C();
extern "C" void fn_801F18E8(void* pObj);
extern "C" u8* fn_801F84B8(void* pObj);

// Extern Data
extern RPGrpScreen* spCurrentScreen__13RPGrpRenderer;
extern u8 lbl_804C21B0;
extern u8 lbl_804C21B1;
extern u8 lbl_804C21B2;

/**
 * @brief Object with a visibility flag used by fn_80202C08
 */
struct Unk80202C08Obj {
    u8 pad_00[0xB5]; // offset 0x0, size 0xB5
    u8 field_0xB5;   // offset 0xB5, size 0x1
    u8 pad_B6;       // offset 0xB6, size 0x1
    u8 field_0xB7;   // offset 0xB7, size 0x1
};

// Extern Data

// Extern Functions
extern "C" u8 fn_801F7FE4();

// Extern Data
extern s32 lbl_80389928[];

/**
 * @brief Table of message and color IDs
 */
struct Unk802023B0Table {
    s32 values[12]; // at 0x0
};

// Extern Functions
extern "C" u16 fn_801F8010(void* pObj);

// Extern Data
extern void* lbl_804BF740;

// Extern Functions
extern "C" void fn_80201240(Unk80201A48* pObj);

extern "C" void fn_802013D0(Unk80201A48* pObj);

struct Unk80202F04Node {
    u8 pad_00[0x10];           // at 0x0
    Unk80202F04Node* field_0x10; // at 0x10
    Unk80202F04Node* field_0x14; // at 0x14
};

struct Unk80202F04NodeInfo {
    s32 field_0x00;                 // at 0x0
    RPSysLayout* pLayout;           // at 0x4
    RPSysLytResAccessor* pAccessor; // at 0x8
    const char* pPaneName;          // at 0xC
    const char* pBoundingName;      // at 0x10
    const char* pAnmNameA;          // at 0x14
    const char* pAnmNameB;          // at 0x18
    const char* pAnmNameC;          // at 0x1C
};

struct Unk80202F04View {
    u8 pad_00[0x2C];                // at 0x0
    u8 mListStart;                  // at 0x2C
    u8 pad_2D[0x16C - 0x2D];        // at 0x2D
    RPSysMessage* pMessage;         // at 0x16C
    RPSysLayout* pLayout;           // at 0x170
    RPSysLytAnmObj* pAnmObjs[8];    // at 0x174
    nw4r::lyt::Pane* pPanes[11];    // at 0x194
};

extern const char* lbl_803C31B8[11];
extern "C" void* fn_801F17D4(void* pMem, void* pInfo);
extern "C" void fn_801F1CB0(void* pList, void* pNode);
extern "C" void fn_801F1CDC(void* pList, void* pArg);

/**
 * @brief Updates the training result screen
 *
 * @param pObj Object
 */
extern "C" void fn_8020431C(Unk8020431C* pObj) {
    pObj->pObj338->vfn2();
    pObj->pLayout->calc();
    fn_8020EDBC(pObj->field_0x318, pObj->pLayout);
    fn_8020DED4(pObj->field_0x318);

    if (pObj->field_0x7C != NULL) {
        fn_801C8A08(&pObj->obj, (u32)pObj->field_0x7C);
    }

    pObj->obj.vfn2();
    pObj->field_0x78 = (u8)fn_801CDE0C(pObj->field_0x33C);
    pObj->pLayout98->calc();
}

/**
 * @brief Draws the training result screen
 *
 * @param pObj Object
 */
extern "C" void fn_80204284(Unk8020431C* pObj) {
    GXColor color;

    pObj->pObj338->vfn3();
    pObj->pLayout->draw();
    pObj->obj.vfn3();

    color.r = 0xFF;
    color.g = 0xFF;
    color.b = 0xFF;
    color.a = (u8)pObj->field_0x78;

    RPSysLayout::drawKokeshiIcon(pObj->pScreen, pObj->pPane, pObj->pIcon, color);
    pObj->pPane->SetAlpha((u8)pObj->field_0x78);
}

/**
 * @brief Draws this object's layout
 *
 * @param pObj Object
 */
extern "C" void fn_8020427C(Unk8020427C* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Forwards this object to a sound helper
 *
 * @param pObj Object
 */
extern "C" void fn_80204268(Unk80201A48* pObj) {
    fn_8020D6E0(pObj->field_0x318, (u8)pObj->field_0x78);
}

/**
 * @brief Forwards this object to a sound helper
 *
 * @param pObj Object
 */
extern "C" void fn_80204254(Unk80201A48* pObj) {
    fn_8020D0EC(pObj->field_0x318, (u8)pObj->field_0x78);
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80204250() {}

/**
 * @brief Starts the system sound named by the argument unless fanfare playback is disabled
 */
// TODO(fork): 62.50% scheduling: the original calls the base class's virtual at 0xBC, not startSound; the two-word copy is kept on the stack
extern "C" void fn_802041D0(void*, Unk802041D0Arg* pArg) {
    Unk802041D0Arg local = *pArg;
    const char* pName = lbl_80389EE0 + 0x1E9;

    RPSndAudioMgr::instance()->startSystemSe(pName);
}

/**
 * @brief Initialises the table at lbl_804A4AA0
 */
extern "C" void fn_8020379C(void) {
    lbl_804A4AA0[0].field_0x0 = 0;
    lbl_804A4AA0[0].field_0x4 = 0;
    lbl_804A4AA0[0].field_0x8 = 1;
    lbl_804A4AA0[0].field_0xC = 0;
    lbl_804A4AA0[0].field_0x10 = -1;
    lbl_804A4AA0[0].field_0x14 = 0x740E;
    lbl_804A4AA0[0].field_0x18 = 0;
    lbl_804A4AA0[1].field_0x0 = 0;
    lbl_804A4AA0[1].field_0x4 = 0;
    lbl_804A4AA0[1].field_0x8 = 1;
    lbl_804A4AA0[1].field_0xC = 1;
    lbl_804A4AA0[1].field_0x10 = -1;
    lbl_804A4AA0[1].field_0x14 = 0x740F;
    lbl_804A4AA0[1].field_0x18 = 0;
    lbl_804A4AA0[2].field_0x0 = 0;
    lbl_804A4AA0[2].field_0x4 = 0;
    lbl_804A4AA0[2].field_0x8 = 1;
    lbl_804A4AA0[2].field_0xC = 2;
    lbl_804A4AA0[2].field_0x10 = -1;
    lbl_804A4AA0[2].field_0x14 = 0x7410;
    lbl_804A4AA0[2].field_0x18 = 0;
    lbl_804A4AA0[3].field_0x0 = 0;
    lbl_804A4AA0[3].field_0x4 = 0;
    lbl_804A4AA0[3].field_0x8 = 0;
    lbl_804A4AA0[3].field_0xC = 0;
    lbl_804A4AA0[3].field_0x10 = -1;
    lbl_804A4AA0[3].field_0x14 = 0x7418;
    lbl_804A4AA0[3].field_0x18 = 0;
    lbl_804A4AA0[4].field_0x0 = 0;
    lbl_804A4AA0[4].field_0x4 = 0;
    lbl_804A4AA0[4].field_0x8 = 0;
    lbl_804A4AA0[4].field_0xC = 1;
    lbl_804A4AA0[4].field_0x10 = -1;
    lbl_804A4AA0[4].field_0x14 = 0x7419;
    lbl_804A4AA0[4].field_0x18 = 0;
    lbl_804A4AA0[5].field_0x0 = 0;
    lbl_804A4AA0[5].field_0x4 = 0;
    lbl_804A4AA0[5].field_0x8 = 0;
    lbl_804A4AA0[5].field_0xC = 2;
    lbl_804A4AA0[5].field_0x10 = -1;
    lbl_804A4AA0[5].field_0x14 = 0x741A;
    lbl_804A4AA0[5].field_0x18 = 0;
    lbl_804A4AA0[6].field_0x0 = 0;
    lbl_804A4AA0[6].field_0x4 = 0;
    lbl_804A4AA0[6].field_0x8 = 4;
    lbl_804A4AA0[6].field_0xC = 0;
    lbl_804A4AA0[6].field_0x10 = -1;
    lbl_804A4AA0[6].field_0x14 = 0x7436;
    lbl_804A4AA0[6].field_0x18 = 0;
    lbl_804A4AA0[7].field_0x0 = 0;
    lbl_804A4AA0[7].field_0x4 = 0;
    lbl_804A4AA0[7].field_0x8 = 4;
    lbl_804A4AA0[7].field_0xC = 1;
    lbl_804A4AA0[7].field_0x10 = -1;
    lbl_804A4AA0[7].field_0x14 = 0x7438;
    lbl_804A4AA0[7].field_0x18 = 0;
    lbl_804A4AA0[8].field_0x0 = 0;
    lbl_804A4AA0[8].field_0x4 = 0;
    lbl_804A4AA0[8].field_0x8 = 4;
    lbl_804A4AA0[8].field_0xC = 2;
    lbl_804A4AA0[8].field_0x10 = -1;
    lbl_804A4AA0[8].field_0x14 = 0x7437;
    lbl_804A4AA0[8].field_0x18 = 0;
    lbl_804A4AA0[9].field_0x0 = 0;
    lbl_804A4AA0[9].field_0x4 = 0;
    lbl_804A4AA0[9].field_0x8 = 2;
    lbl_804A4AA0[9].field_0xC = 0;
    lbl_804A4AA0[9].field_0x10 = -1;
    lbl_804A4AA0[9].field_0x14 = 0x7422;
    lbl_804A4AA0[9].field_0x18 = 0;
    lbl_804A4AA0[10].field_0x0 = 0;
    lbl_804A4AA0[10].field_0x4 = 0;
    lbl_804A4AA0[10].field_0x8 = 2;
    lbl_804A4AA0[10].field_0xC = 1;
    lbl_804A4AA0[10].field_0x10 = -1;
    lbl_804A4AA0[10].field_0x14 = 0x7423;
    lbl_804A4AA0[10].field_0x18 = 0;
    lbl_804A4AA0[11].field_0x0 = 0;
    lbl_804A4AA0[11].field_0x4 = 0;
    lbl_804A4AA0[11].field_0x8 = 2;
    lbl_804A4AA0[11].field_0xC = 2;
    lbl_804A4AA0[11].field_0x10 = -1;
    lbl_804A4AA0[11].field_0x14 = 0x7424;
    lbl_804A4AA0[11].field_0x18 = 0;
    lbl_804A4AA0[12].field_0x0 = 0;
    lbl_804A4AA0[12].field_0x4 = 0;
    lbl_804A4AA0[12].field_0x8 = 3;
    lbl_804A4AA0[12].field_0xC = 0;
    lbl_804A4AA0[12].field_0x10 = -1;
    lbl_804A4AA0[12].field_0x14 = 0x742E;
    lbl_804A4AA0[12].field_0x18 = 0;
    lbl_804A4AA0[13].field_0x0 = 0;
    lbl_804A4AA0[13].field_0x4 = 0;
    lbl_804A4AA0[13].field_0x8 = 3;
    lbl_804A4AA0[13].field_0xC = 1;
    lbl_804A4AA0[13].field_0x10 = -1;
    lbl_804A4AA0[13].field_0x14 = 0x742D;
    lbl_804A4AA0[13].field_0x18 = 0;
    lbl_804A4AA0[14].field_0x0 = 0;
    lbl_804A4AA0[14].field_0x4 = 0;
    lbl_804A4AA0[14].field_0x8 = 3;
    lbl_804A4AA0[14].field_0xC = 2;
    lbl_804A4AA0[14].field_0x10 = -1;
    lbl_804A4AA0[14].field_0x14 = 0x742C;
    lbl_804A4AA0[14].field_0x18 = 0;
    lbl_804A4AA0[15].field_0x0 = 2;
    lbl_804A4AA0[15].field_0x4 = 1;
    lbl_804A4AA0[15].field_0x8 = 5;
    lbl_804A4AA0[15].field_0xC = 3;
    lbl_804A4AA0[15].field_0x10 = -1;
    lbl_804A4AA0[15].field_0x14 = 0x7404;
    lbl_804A4AA0[15].field_0x18 = 0;
    lbl_804A4AA0[16].field_0x0 = 2;
    lbl_804A4AA0[16].field_0x4 = 2;
    lbl_804A4AA0[16].field_0x8 = 5;
    lbl_804A4AA0[16].field_0xC = 3;
    lbl_804A4AA0[16].field_0x10 = -1;
    lbl_804A4AA0[16].field_0x14 = 0x7404;
    lbl_804A4AA0[16].field_0x18 = 0;
    lbl_804A4AA0[17].field_0x0 = 1;
    lbl_804A4AA0[17].field_0x4 = 3;
    lbl_804A4AA0[17].field_0x8 = 5;
    lbl_804A4AA0[17].field_0xC = 3;
    lbl_804A4AA0[17].field_0x10 = -1;
    lbl_804A4AA0[17].field_0x14 = 0x7406;
    lbl_804A4AA0[17].field_0x18 = 0;
    lbl_804A4AA0[18].field_0x0 = 1;
    lbl_804A4AA0[18].field_0x4 = 4;
    lbl_804A4AA0[18].field_0x8 = 5;
    lbl_804A4AA0[18].field_0xC = 3;
    lbl_804A4AA0[18].field_0x10 = -1;
    lbl_804A4AA0[18].field_0x14 = 0x7407;
    lbl_804A4AA0[18].field_0x18 = 0;
    lbl_804A4AA0[19].field_0x0 = 0;
    lbl_804A4AA0[19].field_0x4 = 7;
    lbl_804A4AA0[19].field_0x8 = 1;
    lbl_804A4AA0[19].field_0xC = 0;
    lbl_804A4AA0[19].field_0x10 = -1;
    lbl_804A4AA0[19].field_0x14 = 0x740E;
    lbl_804A4AA0[19].field_0x18 = 1;
    lbl_804A4AA0[20].field_0x0 = 0;
    lbl_804A4AA0[20].field_0x4 = 7;
    lbl_804A4AA0[20].field_0x8 = 1;
    lbl_804A4AA0[20].field_0xC = 1;
    lbl_804A4AA0[20].field_0x10 = -1;
    lbl_804A4AA0[20].field_0x14 = 0x740F;
    lbl_804A4AA0[20].field_0x18 = 1;
    lbl_804A4AA0[21].field_0x0 = 0;
    lbl_804A4AA0[21].field_0x4 = 7;
    lbl_804A4AA0[21].field_0x8 = 1;
    lbl_804A4AA0[21].field_0xC = 2;
    lbl_804A4AA0[21].field_0x10 = -1;
    lbl_804A4AA0[21].field_0x14 = 0x7410;
    lbl_804A4AA0[21].field_0x18 = 1;
    lbl_804A4AA0[22].field_0x0 = 0;
    lbl_804A4AA0[22].field_0x4 = 7;
    lbl_804A4AA0[22].field_0x8 = 0;
    lbl_804A4AA0[22].field_0xC = 1;
    lbl_804A4AA0[22].field_0x10 = -1;
    lbl_804A4AA0[22].field_0x14 = 0x7419;
    lbl_804A4AA0[22].field_0x18 = 1;
    lbl_804A4AA0[23].field_0x0 = 0;
    lbl_804A4AA0[23].field_0x4 = 7;
    lbl_804A4AA0[23].field_0x8 = 0;
    lbl_804A4AA0[23].field_0xC = 2;
    lbl_804A4AA0[23].field_0x10 = -1;
    lbl_804A4AA0[23].field_0x14 = 0x741A;
    lbl_804A4AA0[23].field_0x18 = 1;
    lbl_804A4AA0[24].field_0x0 = 0;
    lbl_804A4AA0[24].field_0x4 = 7;
    lbl_804A4AA0[24].field_0x8 = 2;
    lbl_804A4AA0[24].field_0xC = 0;
    lbl_804A4AA0[24].field_0x10 = -1;
    lbl_804A4AA0[24].field_0x14 = 0x7422;
    lbl_804A4AA0[24].field_0x18 = 1;
    lbl_804A4AA0[25].field_0x0 = 0;
    lbl_804A4AA0[25].field_0x4 = 7;
    lbl_804A4AA0[25].field_0x8 = 2;
    lbl_804A4AA0[25].field_0xC = 1;
    lbl_804A4AA0[25].field_0x10 = -1;
    lbl_804A4AA0[25].field_0x14 = 0x7423;
    lbl_804A4AA0[25].field_0x18 = 1;
    lbl_804A4AA0[26].field_0x0 = 0;
    lbl_804A4AA0[26].field_0x4 = 7;
    lbl_804A4AA0[26].field_0x8 = 2;
    lbl_804A4AA0[26].field_0xC = 2;
    lbl_804A4AA0[26].field_0x10 = -1;
    lbl_804A4AA0[26].field_0x14 = 0x7424;
    lbl_804A4AA0[26].field_0x18 = 1;
    lbl_804A4AA0[27].field_0x0 = 0;
    lbl_804A4AA0[27].field_0x4 = 7;
    lbl_804A4AA0[27].field_0x8 = 4;
    lbl_804A4AA0[27].field_0xC = 0;
    lbl_804A4AA0[27].field_0x10 = -1;
    lbl_804A4AA0[27].field_0x14 = 0x7436;
    lbl_804A4AA0[27].field_0x18 = 1;
    lbl_804A4AA0[28].field_0x0 = 0;
    lbl_804A4AA0[28].field_0x4 = 7;
    lbl_804A4AA0[28].field_0x8 = 4;
    lbl_804A4AA0[28].field_0xC = 1;
    lbl_804A4AA0[28].field_0x10 = -1;
    lbl_804A4AA0[28].field_0x14 = 0x7438;
    lbl_804A4AA0[28].field_0x18 = 1;
    lbl_804A4AA0[29].field_0x0 = 0;
    lbl_804A4AA0[29].field_0x4 = 7;
    lbl_804A4AA0[29].field_0x8 = 4;
    lbl_804A4AA0[29].field_0xC = 2;
    lbl_804A4AA0[29].field_0x10 = -1;
    lbl_804A4AA0[29].field_0x14 = 0x7437;
    lbl_804A4AA0[29].field_0x18 = 1;
    lbl_804A4AA0[30].field_0x0 = 0;
    lbl_804A4AA0[30].field_0x4 = 7;
    lbl_804A4AA0[30].field_0x8 = 3;
    lbl_804A4AA0[30].field_0xC = 0;
    lbl_804A4AA0[30].field_0x10 = -1;
    lbl_804A4AA0[30].field_0x14 = 0x742E;
    lbl_804A4AA0[30].field_0x18 = 1;
    lbl_804A4AA0[31].field_0x0 = 3;
    lbl_804A4AA0[31].field_0x4 = 8;
    lbl_804A4AA0[31].field_0x8 = 5;
    lbl_804A4AA0[31].field_0xC = 3;
    lbl_804A4AA0[31].field_0x10 = 0;
    lbl_804A4AA0[31].field_0x14 = 0;
    lbl_804A4AA0[31].field_0x18 = 0;
    lbl_804A4AA0[32].field_0x0 = 4;
    lbl_804A4AA0[32].field_0x4 = 9;
    lbl_804A4AA0[32].field_0x8 = 1;
    lbl_804A4AA0[32].field_0xC = 0;
    lbl_804A4AA0[32].field_0x10 = 1;
    lbl_804A4AA0[32].field_0x14 = 0x740E;
    lbl_804A4AA0[32].field_0x18 = 2;
    lbl_804A4AA0[33].field_0x0 = 4;
    lbl_804A4AA0[33].field_0x4 = 9;
    lbl_804A4AA0[33].field_0x8 = 1;
    lbl_804A4AA0[33].field_0xC = 0;
    lbl_804A4AA0[33].field_0x10 = 2;
    lbl_804A4AA0[33].field_0x14 = 0x740E;
    lbl_804A4AA0[33].field_0x18 = 3;
    lbl_804A4AA0[34].field_0x0 = 4;
    lbl_804A4AA0[34].field_0x4 = 9;
    lbl_804A4AA0[34].field_0x8 = 1;
    lbl_804A4AA0[34].field_0xC = 1;
    lbl_804A4AA0[34].field_0x10 = 1;
    lbl_804A4AA0[34].field_0x14 = 0x740F;
    lbl_804A4AA0[34].field_0x18 = 2;
    lbl_804A4AA0[35].field_0x0 = 4;
    lbl_804A4AA0[35].field_0x4 = 9;
    lbl_804A4AA0[35].field_0x8 = 1;
    lbl_804A4AA0[35].field_0xC = 1;
    lbl_804A4AA0[35].field_0x10 = 2;
    lbl_804A4AA0[35].field_0x14 = 0x740F;
    lbl_804A4AA0[35].field_0x18 = 3;
    lbl_804A4AA0[36].field_0x0 = 4;
    lbl_804A4AA0[36].field_0x4 = 9;
    lbl_804A4AA0[36].field_0x8 = 1;
    lbl_804A4AA0[36].field_0xC = 2;
    lbl_804A4AA0[36].field_0x10 = 1;
    lbl_804A4AA0[36].field_0x14 = 0x7410;
    lbl_804A4AA0[36].field_0x18 = 2;
    lbl_804A4AA0[37].field_0x0 = 4;
    lbl_804A4AA0[37].field_0x4 = 9;
    lbl_804A4AA0[37].field_0x8 = 1;
    lbl_804A4AA0[37].field_0xC = 2;
    lbl_804A4AA0[37].field_0x10 = 2;
    lbl_804A4AA0[37].field_0x14 = 0x7410;
    lbl_804A4AA0[37].field_0x18 = 3;
    lbl_804A4AA0[38].field_0x0 = 4;
    lbl_804A4AA0[38].field_0x4 = 9;
    lbl_804A4AA0[38].field_0x8 = 0;
    lbl_804A4AA0[38].field_0xC = 1;
    lbl_804A4AA0[38].field_0x10 = 1;
    lbl_804A4AA0[38].field_0x14 = 0x7419;
    lbl_804A4AA0[38].field_0x18 = 2;
    lbl_804A4AA0[39].field_0x0 = 4;
    lbl_804A4AA0[39].field_0x4 = 9;
    lbl_804A4AA0[39].field_0x8 = 0;
    lbl_804A4AA0[39].field_0xC = 1;
    lbl_804A4AA0[39].field_0x10 = 2;
    lbl_804A4AA0[39].field_0x14 = 0x7419;
    lbl_804A4AA0[39].field_0x18 = 3;
    lbl_804A4AA0[40].field_0x0 = 4;
    lbl_804A4AA0[40].field_0x4 = 9;
    lbl_804A4AA0[40].field_0x8 = 0;
    lbl_804A4AA0[40].field_0xC = 2;
    lbl_804A4AA0[40].field_0x10 = 1;
    lbl_804A4AA0[40].field_0x14 = 0x741A;
    lbl_804A4AA0[40].field_0x18 = 2;
    lbl_804A4AA0[41].field_0x0 = 4;
    lbl_804A4AA0[41].field_0x4 = 9;
    lbl_804A4AA0[41].field_0x8 = 0;
    lbl_804A4AA0[41].field_0xC = 2;
    lbl_804A4AA0[41].field_0x10 = 2;
    lbl_804A4AA0[41].field_0x14 = 0x741A;
    lbl_804A4AA0[41].field_0x18 = 3;
    lbl_804A4AA0[42].field_0x0 = 4;
    lbl_804A4AA0[42].field_0x4 = 9;
    lbl_804A4AA0[42].field_0x8 = 2;
    lbl_804A4AA0[42].field_0xC = 0;
    lbl_804A4AA0[42].field_0x10 = 1;
    lbl_804A4AA0[42].field_0x14 = 0x7422;
    lbl_804A4AA0[42].field_0x18 = 2;
    lbl_804A4AA0[43].field_0x0 = 4;
    lbl_804A4AA0[43].field_0x4 = 9;
    lbl_804A4AA0[43].field_0x8 = 2;
    lbl_804A4AA0[43].field_0xC = 0;
    lbl_804A4AA0[43].field_0x10 = 2;
    lbl_804A4AA0[43].field_0x14 = 0x7422;
    lbl_804A4AA0[43].field_0x18 = 3;
    lbl_804A4AA0[44].field_0x0 = 4;
    lbl_804A4AA0[44].field_0x4 = 9;
    lbl_804A4AA0[44].field_0x8 = 2;
    lbl_804A4AA0[44].field_0xC = 1;
    lbl_804A4AA0[44].field_0x10 = 1;
    lbl_804A4AA0[44].field_0x14 = 0x7423;
    lbl_804A4AA0[44].field_0x18 = 2;
    lbl_804A4AA0[45].field_0x0 = 4;
    lbl_804A4AA0[45].field_0x4 = 9;
    lbl_804A4AA0[45].field_0x8 = 2;
    lbl_804A4AA0[45].field_0xC = 1;
    lbl_804A4AA0[45].field_0x10 = 2;
    lbl_804A4AA0[45].field_0x14 = 0x7423;
    lbl_804A4AA0[45].field_0x18 = 3;
    lbl_804A4AA0[46].field_0x0 = 4;
    lbl_804A4AA0[46].field_0x4 = 9;
    lbl_804A4AA0[46].field_0x8 = 2;
    lbl_804A4AA0[46].field_0xC = 2;
    lbl_804A4AA0[46].field_0x10 = 1;
    lbl_804A4AA0[46].field_0x14 = 0x7424;
    lbl_804A4AA0[46].field_0x18 = 2;
    lbl_804A4AA0[47].field_0x0 = 4;
    lbl_804A4AA0[47].field_0x4 = 9;
    lbl_804A4AA0[47].field_0x8 = 2;
    lbl_804A4AA0[47].field_0xC = 2;
    lbl_804A4AA0[47].field_0x10 = 2;
    lbl_804A4AA0[47].field_0x14 = 0x7424;
    lbl_804A4AA0[47].field_0x18 = 3;
    lbl_804A4AA0[48].field_0x0 = 4;
    lbl_804A4AA0[48].field_0x4 = 9;
    lbl_804A4AA0[48].field_0x8 = 4;
    lbl_804A4AA0[48].field_0xC = 0;
    lbl_804A4AA0[48].field_0x10 = 1;
    lbl_804A4AA0[48].field_0x14 = 0x7436;
    lbl_804A4AA0[48].field_0x18 = 2;
    lbl_804A4AA0[49].field_0x0 = 4;
    lbl_804A4AA0[49].field_0x4 = 9;
    lbl_804A4AA0[49].field_0x8 = 4;
    lbl_804A4AA0[49].field_0xC = 0;
    lbl_804A4AA0[49].field_0x10 = 2;
    lbl_804A4AA0[49].field_0x14 = 0x7436;
    lbl_804A4AA0[49].field_0x18 = 3;
    lbl_804A4AA0[50].field_0x0 = 4;
    lbl_804A4AA0[50].field_0x4 = 9;
    lbl_804A4AA0[50].field_0x8 = 4;
    lbl_804A4AA0[50].field_0xC = 1;
    lbl_804A4AA0[50].field_0x10 = 1;
    lbl_804A4AA0[50].field_0x14 = 0x7438;
    lbl_804A4AA0[50].field_0x18 = 2;
    lbl_804A4AA0[51].field_0x0 = 4;
    lbl_804A4AA0[51].field_0x4 = 9;
    lbl_804A4AA0[51].field_0x8 = 4;
    lbl_804A4AA0[51].field_0xC = 1;
    lbl_804A4AA0[51].field_0x10 = 2;
    lbl_804A4AA0[51].field_0x14 = 0x7438;
    lbl_804A4AA0[51].field_0x18 = 3;
    lbl_804A4AA0[52].field_0x0 = 4;
    lbl_804A4AA0[52].field_0x4 = 9;
    lbl_804A4AA0[52].field_0x8 = 4;
    lbl_804A4AA0[52].field_0xC = 2;
    lbl_804A4AA0[52].field_0x10 = 1;
    lbl_804A4AA0[52].field_0x14 = 0x7437;
    lbl_804A4AA0[52].field_0x18 = 2;
    lbl_804A4AA0[53].field_0x0 = 4;
    lbl_804A4AA0[53].field_0x4 = 9;
    lbl_804A4AA0[53].field_0x8 = 4;
    lbl_804A4AA0[53].field_0xC = 2;
    lbl_804A4AA0[53].field_0x10 = 2;
    lbl_804A4AA0[53].field_0x14 = 0x7437;
    lbl_804A4AA0[53].field_0x18 = 3;
    lbl_804A4AA0[54].field_0x0 = 4;
    lbl_804A4AA0[54].field_0x4 = 9;
    lbl_804A4AA0[54].field_0x8 = 3;
    lbl_804A4AA0[54].field_0xC = 0;
    lbl_804A4AA0[54].field_0x10 = 1;
    lbl_804A4AA0[54].field_0x14 = 0x742E;
    lbl_804A4AA0[54].field_0x18 = 2;
    lbl_804A4AA0[55].field_0x0 = 4;
    lbl_804A4AA0[55].field_0x4 = 9;
    lbl_804A4AA0[55].field_0x8 = 3;
    lbl_804A4AA0[55].field_0xC = 0;
    lbl_804A4AA0[55].field_0x10 = 2;
    lbl_804A4AA0[55].field_0x14 = 0x742E;
    lbl_804A4AA0[55].field_0x18 = 3;
    lbl_804A4AA0[56].field_0x0 = 0;
    lbl_804A4AA0[56].field_0x4 = 0xA;
    lbl_804A4AA0[56].field_0x8 = 0;
    lbl_804A4AA0[56].field_0xC = 0;
    lbl_804A4AA0[56].field_0x10 = -1;
    lbl_804A4AA0[56].field_0x14 = 0x7418;
    lbl_804A4AA0[56].field_0x18 = 1;
    lbl_804A4AA0[57].field_0x0 = 3;
    lbl_804A4AA0[57].field_0x4 = 0xB;
    lbl_804A4AA0[57].field_0x8 = 0;
    lbl_804A4AA0[57].field_0xC = 0;
    lbl_804A4AA0[57].field_0x10 = 0;
    lbl_804A4AA0[57].field_0x14 = 0;
    lbl_804A4AA0[57].field_0x18 = 0;
    lbl_804A4AA0[58].field_0x0 = 4;
    lbl_804A4AA0[58].field_0x4 = 0xC;
    lbl_804A4AA0[58].field_0x8 = 0;
    lbl_804A4AA0[58].field_0xC = 0;
    lbl_804A4AA0[58].field_0x10 = 1;
    lbl_804A4AA0[58].field_0x14 = 0x7418;
    lbl_804A4AA0[58].field_0x18 = 2;
    lbl_804A4AA0[59].field_0x0 = 4;
    lbl_804A4AA0[59].field_0x4 = 0xC;
    lbl_804A4AA0[59].field_0x8 = 0;
    lbl_804A4AA0[59].field_0xC = 0;
    lbl_804A4AA0[59].field_0x10 = 2;
    lbl_804A4AA0[59].field_0x14 = 0x7418;
    lbl_804A4AA0[59].field_0x18 = 3;
    lbl_804A4AA0[60].field_0x0 = 0;
    lbl_804A4AA0[60].field_0x4 = 0xD;
    lbl_804A4AA0[60].field_0x8 = 0;
    lbl_804A4AA0[60].field_0xC = 0;
    lbl_804A4AA0[60].field_0x10 = -1;
    lbl_804A4AA0[60].field_0x14 = 0x7418;
    lbl_804A4AA0[60].field_0x18 = 4;
    lbl_804A4AA0[61].field_0x0 = 3;
    lbl_804A4AA0[61].field_0x4 = 0xE;
    lbl_804A4AA0[61].field_0x8 = 0;
    lbl_804A4AA0[61].field_0xC = 0;
    lbl_804A4AA0[61].field_0x10 = 1;
    lbl_804A4AA0[61].field_0x14 = 0;
    lbl_804A4AA0[61].field_0x18 = 0;
    lbl_804A4AA0[62].field_0x0 = 4;
    lbl_804A4AA0[62].field_0x4 = 0xF;
    lbl_804A4AA0[62].field_0x8 = 0;
    lbl_804A4AA0[62].field_0xC = 0;
    lbl_804A4AA0[62].field_0x10 = 1;
    lbl_804A4AA0[62].field_0x14 = 0x7418;
    lbl_804A4AA0[62].field_0x18 = 5;
    lbl_804A4AA0[63].field_0x0 = 4;
    lbl_804A4AA0[63].field_0x4 = 0xF;
    lbl_804A4AA0[63].field_0x8 = 0;
    lbl_804A4AA0[63].field_0xC = 0;
    lbl_804A4AA0[63].field_0x10 = 2;
    lbl_804A4AA0[63].field_0x14 = 0x7418;
    lbl_804A4AA0[63].field_0x18 = 6;
    lbl_804A4AA0[64].field_0x0 = 0;
    lbl_804A4AA0[64].field_0x4 = 0x10;
    lbl_804A4AA0[64].field_0x8 = 3;
    lbl_804A4AA0[64].field_0xC = 1;
    lbl_804A4AA0[64].field_0x10 = -1;
    lbl_804A4AA0[64].field_0x14 = 0x742D;
    lbl_804A4AA0[64].field_0x18 = 4;
    lbl_804A4AA0[65].field_0x0 = 0;
    lbl_804A4AA0[65].field_0x4 = 0x10;
    lbl_804A4AA0[65].field_0x8 = 3;
    lbl_804A4AA0[65].field_0xC = 2;
    lbl_804A4AA0[65].field_0x10 = -1;
    lbl_804A4AA0[65].field_0x14 = 0x742C;
    lbl_804A4AA0[65].field_0x18 = 4;
    lbl_804A4AA0[66].field_0x0 = 0;
    lbl_804A4AA0[66].field_0x4 = 0x13;
    lbl_804A4AA0[66].field_0x8 = 3;
    lbl_804A4AA0[66].field_0xC = 1;
    lbl_804A4AA0[66].field_0x10 = -1;
    lbl_804A4AA0[66].field_0x14 = 0x742D;
    lbl_804A4AA0[66].field_0x18 = 7;
    lbl_804A4AA0[67].field_0x0 = 0;
    lbl_804A4AA0[67].field_0x4 = 0x13;
    lbl_804A4AA0[67].field_0x8 = 3;
    lbl_804A4AA0[67].field_0xC = 2;
    lbl_804A4AA0[67].field_0x10 = -1;
    lbl_804A4AA0[67].field_0x14 = 0x742C;
    lbl_804A4AA0[67].field_0x18 = 7;
    lbl_804A4AA0[68].field_0x0 = 3;
    lbl_804A4AA0[68].field_0x4 = 0x11;
    lbl_804A4AA0[68].field_0x8 = 5;
    lbl_804A4AA0[68].field_0xC = 3;
    lbl_804A4AA0[68].field_0x10 = 1;
    lbl_804A4AA0[68].field_0x14 = 0;
    lbl_804A4AA0[68].field_0x18 = 0;
    lbl_804A4AA0[69].field_0x0 = 4;
    lbl_804A4AA0[69].field_0x4 = 0x12;
    lbl_804A4AA0[69].field_0x8 = 3;
    lbl_804A4AA0[69].field_0xC = 1;
    lbl_804A4AA0[69].field_0x10 = 1;
    lbl_804A4AA0[69].field_0x14 = 0x742D;
    lbl_804A4AA0[69].field_0x18 = 5;
    lbl_804A4AA0[70].field_0x0 = 4;
    lbl_804A4AA0[70].field_0x4 = 0x12;
    lbl_804A4AA0[70].field_0x8 = 3;
    lbl_804A4AA0[70].field_0xC = 1;
    lbl_804A4AA0[70].field_0x10 = 2;
    lbl_804A4AA0[70].field_0x14 = 0x742D;
    lbl_804A4AA0[70].field_0x18 = 6;
    lbl_804A4AA0[71].field_0x0 = 4;
    lbl_804A4AA0[71].field_0x4 = 0x12;
    lbl_804A4AA0[71].field_0x8 = 3;
    lbl_804A4AA0[71].field_0xC = 2;
    lbl_804A4AA0[71].field_0x10 = 1;
    lbl_804A4AA0[71].field_0x14 = 0x742C;
    lbl_804A4AA0[71].field_0x18 = 5;
    lbl_804A4AA0[72].field_0x0 = 4;
    lbl_804A4AA0[72].field_0x4 = 0x12;
    lbl_804A4AA0[72].field_0x8 = 3;
    lbl_804A4AA0[72].field_0xC = 2;
    lbl_804A4AA0[72].field_0x10 = 2;
    lbl_804A4AA0[72].field_0x14 = 0x742C;
    lbl_804A4AA0[72].field_0x18 = 6;
    lbl_804A4AA0[73].field_0x0 = 3;
    lbl_804A4AA0[73].field_0x4 = 0x14;
    lbl_804A4AA0[73].field_0x8 = 5;
    lbl_804A4AA0[73].field_0xC = 3;
    lbl_804A4AA0[73].field_0x10 = 2;
    lbl_804A4AA0[73].field_0x14 = 0;
    lbl_804A4AA0[73].field_0x18 = 0;
    lbl_804A4AA0[74].field_0x0 = 4;
    lbl_804A4AA0[74].field_0x4 = 0x15;
    lbl_804A4AA0[74].field_0x8 = 3;
    lbl_804A4AA0[74].field_0xC = 1;
    lbl_804A4AA0[74].field_0x10 = 1;
    lbl_804A4AA0[74].field_0x14 = 0x742D;
    lbl_804A4AA0[74].field_0x18 = 8;
    lbl_804A4AA0[75].field_0x0 = 4;
    lbl_804A4AA0[75].field_0x4 = 0x15;
    lbl_804A4AA0[75].field_0x8 = 3;
    lbl_804A4AA0[75].field_0xC = 1;
    lbl_804A4AA0[75].field_0x10 = 2;
    lbl_804A4AA0[75].field_0x14 = 0x742D;
    lbl_804A4AA0[75].field_0x18 = 9;
    lbl_804A4AA0[76].field_0x0 = 4;
    lbl_804A4AA0[76].field_0x4 = 0x15;
    lbl_804A4AA0[76].field_0x8 = 3;
    lbl_804A4AA0[76].field_0xC = 2;
    lbl_804A4AA0[76].field_0x10 = 1;
    lbl_804A4AA0[76].field_0x14 = 0x742C;
    lbl_804A4AA0[76].field_0x18 = 8;
    lbl_804A4AA0[77].field_0x0 = 4;
    lbl_804A4AA0[77].field_0x4 = 0x15;
    lbl_804A4AA0[77].field_0x8 = 3;
    lbl_804A4AA0[77].field_0xC = 2;
    lbl_804A4AA0[77].field_0x10 = 2;
    lbl_804A4AA0[77].field_0x14 = 0x742C;
    lbl_804A4AA0[77].field_0x18 = 9;
    lbl_804A4AA0[78].field_0x0 = 0;
    lbl_804A4AA0[78].field_0x4 = 0x16;
    lbl_804A4AA0[78].field_0x8 = 3;
    lbl_804A4AA0[78].field_0xC = 1;
    lbl_804A4AA0[78].field_0x10 = -1;
    lbl_804A4AA0[78].field_0x14 = 0x742D;
    lbl_804A4AA0[78].field_0x18 = 1;
    lbl_804A4AA0[79].field_0x0 = 0;
    lbl_804A4AA0[79].field_0x4 = 0x16;
    lbl_804A4AA0[79].field_0x8 = 3;
    lbl_804A4AA0[79].field_0xC = 2;
    lbl_804A4AA0[79].field_0x10 = -1;
    lbl_804A4AA0[79].field_0x14 = 0x742C;
    lbl_804A4AA0[79].field_0x18 = 1;
    lbl_804A4AA0[80].field_0x0 = 3;
    lbl_804A4AA0[80].field_0x4 = 0x17;
    lbl_804A4AA0[80].field_0x8 = 5;
    lbl_804A4AA0[80].field_0xC = 3;
    lbl_804A4AA0[80].field_0x10 = 0;
    lbl_804A4AA0[80].field_0x14 = 0;
    lbl_804A4AA0[80].field_0x18 = 0;
    lbl_804A4AA0[81].field_0x0 = 4;
    lbl_804A4AA0[81].field_0x4 = 0x18;
    lbl_804A4AA0[81].field_0x8 = 3;
    lbl_804A4AA0[81].field_0xC = 1;
    lbl_804A4AA0[81].field_0x10 = 1;
    lbl_804A4AA0[81].field_0x14 = 0x742D;
    lbl_804A4AA0[81].field_0x18 = 2;
    lbl_804A4AA0[82].field_0x0 = 4;
    lbl_804A4AA0[82].field_0x4 = 0x18;
    lbl_804A4AA0[82].field_0x8 = 3;
    lbl_804A4AA0[82].field_0xC = 1;
    lbl_804A4AA0[82].field_0x10 = 2;
    lbl_804A4AA0[82].field_0x14 = 0x742D;
    lbl_804A4AA0[82].field_0x18 = 3;
    lbl_804A4AA0[83].field_0x0 = 4;
    lbl_804A4AA0[83].field_0x4 = 0x18;
    lbl_804A4AA0[83].field_0x8 = 3;
    lbl_804A4AA0[83].field_0xC = 2;
    lbl_804A4AA0[83].field_0x10 = 1;
    lbl_804A4AA0[83].field_0x14 = 0x742C;
    lbl_804A4AA0[83].field_0x18 = 2;
    lbl_804A4AA0[84].field_0x0 = 4;
    lbl_804A4AA0[84].field_0x4 = 0x18;
    lbl_804A4AA0[84].field_0x8 = 3;
    lbl_804A4AA0[84].field_0xC = 2;
    lbl_804A4AA0[84].field_0x10 = 2;
    lbl_804A4AA0[84].field_0x14 = 0x742C;
    lbl_804A4AA0[84].field_0x18 = 3;
    lbl_804A4AA0[85].field_0x0 = -1;
    lbl_804A4AA0[85].field_0x4 = -1;
    lbl_804A4AA0[85].field_0x8 = 5;
    lbl_804A4AA0[85].field_0xC = 3;
    lbl_804A4AA0[85].field_0x10 = -1;
    lbl_804A4AA0[85].field_0x14 = 0;
    lbl_804A4AA0[85].field_0x18 = 0;
}

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8020376C(Unk8020376C* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8020373C(Unk8020373C* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_802036FC(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_802036BC(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

// TODO(fork): 59.17% scheduling: the prototype-table loads are hoisted and
// spilled by the retail compiler; the assignments here interleave them.
/**
 * @brief Constructs the object: builds the base at offset 0 and the list at
 * offset 0x2C, sets up the nine sub-objects from the prototype table and
 * creates the nine effects
 *
 * @param pThis Object
 * @return Object
 */
extern "C" void* fn_802030CC(Unk80201A48* pThis) {
    Unk802030CCView* pView = (Unk802030CCView*)pThis;

    fn_801C4994(pThis);
    fn_801F1CF0((u8*)pThis + 0x2C);
    pView->mpVTable28 = (void**)lbl_803C3344;
    pView->mpVTable2C = (void**)(lbl_803C3344 + 0x18);

    pView->mSubs[0].mpVTable = (void**)lbl_803C33B0;
    pView->mSubs[0].mpObj = NULL;
    pView->mSubs[0].mpFunc1 = NULL;
    pView->mSubs[0].mpFunc2 = NULL;
    pView->mSubs[1].mpVTable = (void**)lbl_803C33B0;
    pView->mSubs[1].mpObj = NULL;
    pView->mSubs[1].mpFunc1 = NULL;
    pView->mSubs[1].mpFunc2 = NULL;
    pView->mSubs[2].mpVTable = (void**)lbl_803C33B0;
    pView->mSubs[2].mpObj = NULL;
    pView->mSubs[2].mpFunc1 = NULL;
    pView->mSubs[2].mpFunc2 = NULL;
    pView->mSubs[3].mpVTable = (void**)lbl_803C33B0;
    pView->mSubs[3].mpObj = NULL;
    pView->mSubs[3].mpFunc1 = NULL;
    pView->mSubs[3].mpFunc2 = NULL;
    pView->mSubs[4].mpVTable = (void**)lbl_803C33B0;
    pView->mSubs[4].mpObj = NULL;
    pView->mSubs[4].mpFunc1 = NULL;
    pView->mSubs[4].mpFunc2 = NULL;
    pView->mSubs[5].mpVTable = (void**)lbl_803C33B0;
    pView->mSubs[5].mpObj = NULL;
    pView->mSubs[5].mpFunc1 = NULL;
    pView->mSubs[5].mpFunc2 = NULL;
    pView->mSubs[6].mpVTable = (void**)lbl_803C33B0;
    pView->mSubs[6].mpObj = NULL;
    pView->mSubs[6].mpFunc1 = NULL;
    pView->mSubs[6].mpFunc2 = NULL;
    pView->mSubs[7].mpVTable = (void**)lbl_803C33B0;
    pView->mSubs[7].mpObj = NULL;
    pView->mSubs[7].mpFunc1 = NULL;
    pView->mSubs[7].mpFunc2 = NULL;
    pView->mSubs[8].mpVTable = (void**)lbl_803C33B0;
    pView->mSubs[8].mpObj = NULL;
    pView->mSubs[8].mpFunc1 = NULL;
    pView->mSubs[8].mpFunc2 = NULL;
    pView->mUnk16C = 0;
    pThis->pLayout = NULL;
    pThis->field_0x248 = 0;
    pThis->field_0x24C = 0;
    pThis->field_0x250 = -1;
    pThis->field_0x254 = 0;
    pThis->field_0x25C = 0;
    pThis->field_0x25D = 0;

    pView->mSubs[0].mpObj = (Unk802030CCObj*)pThis;
    pView->mSubs[0].mpFunc1 = lbl_803C3198.mpFuncs[1];
    pView->mSubs[0].mpFunc2 = lbl_803C3198.mpFuncs[0];
    pView->mSubs[1].mpObj = (Unk802030CCObj*)pThis;
    pView->mSubs[1].mpFunc1 = lbl_803C3198.mpFuncs[3];
    pView->mSubs[1].mpFunc2 = lbl_803C3198.mpFuncs[2];
    pView->mSubs[2].mpObj = (Unk802030CCObj*)pThis;
    pView->mSubs[2].mpFunc1 = lbl_803C3198.mpFuncs[5];
    pView->mSubs[2].mpFunc2 = lbl_803C3198.mpFuncs[4];
    pView->mSubs[3].mpObj = (Unk802030CCObj*)pThis;
    pView->mSubs[3].mpFunc1 = lbl_803C3198.mpFuncs[7];
    pView->mSubs[3].mpFunc2 = lbl_803C3198.mpFuncs[6];
    pView->mSubs[4].mpObj = (Unk802030CCObj*)pThis;
    pView->mSubs[4].mpFunc1 = lbl_803C3198.mpFuncs[9];
    pView->mSubs[4].mpFunc2 = lbl_803C3198.mpFuncs[8];
    pView->mSubs[5].mpObj = (Unk802030CCObj*)pThis;
    pView->mSubs[5].mpFunc1 = lbl_803C3198.mpFuncs[11];
    pView->mSubs[5].mpFunc2 = lbl_803C3198.mpFuncs[10];
    pView->mSubs[6].mpObj = (Unk802030CCObj*)pThis;
    pView->mSubs[6].mpFunc1 = lbl_803C3198.mpFuncs[13];
    pView->mSubs[6].mpFunc2 = lbl_803C3198.mpFuncs[12];
    pView->mSubs[7].mpObj = (Unk802030CCObj*)pThis;
    pView->mSubs[7].mpFunc1 = lbl_803C3198.mpFuncs[15];
    pView->mSubs[7].mpFunc2 = lbl_803C3198.mpFuncs[14];
    pView->mSubs[8].mpObj = (Unk802030CCObj*)pThis;
    pView->mSubs[8].mpFunc1 = lbl_803C3198.mpFuncs[17];
    pView->mSubs[8].mpFunc2 = lbl_803C3198.mpFuncs[16];

    s32 count = 0;
    while (lbl_804A4AA0[count].field_0x0 >= 0) {
        count++;
    }
    lbl_804BF75C = count;

    for (s32 i = 0; i < 9; i++) {
        RPSysEffect* pEffect;
        pThis->mEffects[i] = NULL;
        pEffect = (RPSysEffect*)::operator new(0x80);
        if (pEffect != NULL) {
            pEffect = new (pEffect) RPSysEffect(lbl_803C3198.mpNames[i], 0, 0);
        }
        pThis->mEffects[i] = pEffect;
    }

    return pThis;
}

/**
 * @brief Builds the training result layout, panes and list nodes
 *
 * @param pObj Object
 * @param pArchive Archive holding the layout resources
 * @param pMessage Message holder
 */
// TODO(fork): 99.78% registers: the first list node lands in r28 where retail uses r29.
extern "C" void fn_80202F04(Unk80202F04View* pObj, EGG::Archive* pArchive,
                            RPSysMessage* pMessage) {
    pObj->pMessage = pMessage;

    Unk80202F04Node* pNodeA;

    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, lbl_80389958 + 0x541, NULL);
    pAccessor->mountArchive(pFile, NULL);

    pObj->pLayout =
        RPSysLayout::create(NULL, pAccessor, lbl_80389958 + 0x554);
    for (s32 i = 0; i < 8; i++) {
        pObj->pAnmObjs[i] = pObj->pLayout->createAnmObj(
            NULL, pAccessor, lbl_803C3198.mpAnmNames[i]);
    }
    for (s32 i = 0; i < 11; i++) {
        pObj->pPanes[i] = pObj->pLayout->findPane(lbl_803C31B8[i]);
    }

    Unk80202F04NodeInfo info;
    info.pLayout = NULL;
    info.pAccessor = NULL;
    info.pPaneName = NULL;
    info.pBoundingName = NULL;
    info.pAnmNameA = NULL;
    info.pAnmNameB = NULL;
    info.pAnmNameC = NULL;
    info.field_0x00 = 0;
    info.pLayout = pObj->pLayout;
    info.pAccessor = pAccessor;
    info.pPaneName = lbl_80389958 + 0x16A;
    info.pBoundingName = lbl_80389958 + 0x56C;
    info.pAnmNameA = lbl_80389958 + 0xB1;
    info.pAnmNameC = lbl_80389958 + 0xD9;

    pNodeA = (Unk80202F04Node*)::operator new(0x44);
    if (pNodeA != NULL) {
        pNodeA = (Unk80202F04Node*)fn_801F17D4(pNodeA, &info);
    }

    info.field_0x00 = 1;
    info.pPaneName = lbl_80389958 + 0x176;
    info.pBoundingName = lbl_80389958 + 0x578;

    Unk80202F04Node* pNodeB = (Unk80202F04Node*)::operator new(0x44);
    if (pNodeB != NULL) {
        pNodeB = (Unk80202F04Node*)fn_801F17D4(pNodeB, &info);
    }

    pNodeA->field_0x10 = pNodeB;
    pNodeB->field_0x14 = pNodeA;
    fn_801F1CB0(&pObj->mListStart, pNodeB);
    fn_801F1CB0(&pObj->mListStart, pNodeA);
    fn_801F1CDC(&pObj->mListStart, pArchive);
}

/**
 * @brief Resets this object's animation state
 *
 * @param pObj Object
 */
extern "C" void fn_80202E20(Unk80201A48* pObj) {
    s32 cursor;
    s32 state;
    int i;

    fn_801F1C2C((u8*)pObj + 0x2C);
    pObj->pLayout->unbindAllAnmObj();

    pObj->field_0x248 = 0;
    pObj->field_0x258 = 0.0f;
    pObj->field_0x25C = 0;
    pObj->field_0x25D = 0;
    pObj->field_0x250 = -1;
    fn_801C4914(pObj);

    state = lbl_804BF730->mMode;
    cursor = lbl_804BF708->mCursor;
    pObj->field_0x24C = 0;

    switch (state) {
    case 0:
        if (cursor == 0) {
            pObj->field_0x24C = 1;
        }
        break;
    case 3:
        if ((u32)(cursor - 1) <= 1) {
            pObj->field_0x24C = 2;
        }
        break;
    }

    for (i = 0; i < 9; i++) {
        pObj->mEffects[i]->forceKill();
    }
}

/**
 * @brief Sets the position of the entries and forwards the cursor position
 *
 * @param pObj Object
 */
// TODO(fork): 86.24% registers: the object at 0x28 is called through its vtable slot 0xC (class unknown); the cursor is read as two words, the header says Vector2f
extern "C" void fn_80202D34(Unk80201A48* pObj) {
    (*(void (**)(void*))((u8*)pObj->field_0x28 + 0xC))(pObj);

    Unk80202D34Pos* pPos = (Unk80202D34Pos*)pObj->pPane1A0;
    nw4r::math::VEC3 pos;
    pos.y = pPos->field_0xA0 + 3.0f;
    pos.x = pPos->field_0x90 + -3.0f;
    pos.z = pPos->field_0xB0;

    for (int i = 0; i < 9; i++) {
        pObj->mEffects[i]->setPos(pos);
        pObj->mEffects[i]->update();
    }

    if (pObj->field_0x25C != 0) {
        const s32* pCursor = (const s32*)&RPSysCursorDrawMgr::instance()->getActiveCursorPos();
        s32 cursor[2];

        cursor[0] = pCursor[0];
        cursor[1] = pCursor[1];
        fn_801F18FC(pObj->pad_2C, cursor, 1, cursor[0]);
    }
}

/**
 * @brief Draws the training result screen
 *
 * @param pObj Object
 */
// TODO(fork): 94.57% registers: the draw calls and the flag writes are in the right order; the register allocation of pObj and pPlayer differs
extern "C" void fn_80202C08(Unk80201A48* pObj) {
    if (pObj->field_0x25D != 0) {
        ((Unk80202C08Obj*)pObj->pPane194)->field_0xB7 |= 1;
        ((Unk80202C08Obj*)pObj->pPane1A4)->field_0xB7 &= ~1;
        pObj->pLayout->draw();
        void* pPlayer = fn_801F9390(lbl_804BF740, -1);

        RPGrpScreen* pScreen = spCurrentScreen__13RPGrpRenderer;
        GXColor color = { 0xFF, 0xFF, 0xFF, ((Unk80202C08Obj*)pObj->pPane194)->field_0xB5 };

        RPSysLayout::drawKokeshiIcon(pScreen, pObj->pIcon,
                                    (RPSysKokeshiIcon*)fn_801F84B8(pPlayer), color);
        fn_801AF40C();
        ((Unk80202C08Obj*)pObj->pPane194)->field_0xB7 &= ~1;
        ((Unk80202C08Obj*)pObj->pPane1A4)->field_0xB7 |= 1;
        RPSysLayout::drawInit();
        pObj->pLayout->draw();
        ((Unk80202C08Obj*)pObj->pPane194)->field_0xB7 |= 1;
        ((Unk80202C08Obj*)pObj->pPane1A4)->field_0xB7 |= 1;

        if (pObj->field_0x25C != 0) {
            fn_801F18E8((u8*)pObj + 0x2C);
        }
    }
}

/**
 * @brief Passes a sub-object to a helper
 *
 * @param pObj Object
 */
extern "C" void fn_80202C00(void* pObj) {
    fn_801C48F4(pObj, (u8*)pObj + 0x4C);
}

/**
 * @brief Tests whether either of two sub-objects is active
 *
 * @param pObj Object
 * @return Whether a sub-object is active
 */
extern "C" int fn_80202BA8(Unk80201A48* pObj) {
    if (fn_801C4900(pObj, (u8*)pObj + 0x12C) != 0 || fn_801C4900(pObj, (u8*)pObj + 0x14C) != 0) {
        return 1;
    }

    return 0;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80202BA4() {}

/**
 * @brief Resets the training result animations and applies the player color
 *
 * @param pObj Object
 */
extern "C" void fn_802029C4(Unk80201A48* pObj) {
    RPSysFrameCtrl* pFrameCtrl;
    s32 index;

    pObj->pLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pObj->pAnmObj, pObj->pPane194, true);

    pObj->pAnmObj->mFrameCtrl.mUpdateRate = 1.0f;
    pFrameCtrl = &pObj->pAnmObj->mFrameCtrl;
    pFrameCtrl->mFrame = pFrameCtrl->mStartFrame;
    pFrameCtrl->mFlags = 0;
    pFrameCtrl->mIsEnabled = 1;

    pObj->pPane1A0->SetVisible(false);

    RPSysLayout::bindAnmObjToPane(pObj->pSub, pObj->pPane198, true);
    pFrameCtrl = &pObj->pSub->mFrameCtrl;
    pFrameCtrl->mFrame = pFrameCtrl->mStartFrame;
    pFrameCtrl->mFlags = 0;
    pObj->pSub->mFrameCtrl.mIsEnabled = 0;
    pObj->pSub->mFrameCtrl.mFrame = 0.0f;

    RPSysLayout::bindAnmObjToPane(pObj->pAnmObj17C, pObj->pPane1A4, true);
    pFrameCtrl = &pObj->pAnmObj17C->mFrameCtrl;
    pFrameCtrl->mFrame = pFrameCtrl->mStartFrame;
    pFrameCtrl->mFlags = 0;
    pObj->pAnmObj17C->mFrameCtrl.mIsEnabled = 0;
    pObj->pAnmObj17C->mFrameCtrl.mFrame = 0.0f;

    pObj->pPane1B4->SetVisible(pObj->field_0x24C == 0);
    pObj->pPane1B8->SetVisible(pObj->field_0x24C == 1);
    pObj->pPane1BC->SetVisible(pObj->field_0x24C == 2);

    fn_802013D0(pObj);

    index = fn_801F93FC(lbl_804BF740);
    pObj->pLayout->findWindow(lbl_80389958 + 0x3BA)
        ->applyPlayerColor(index, 1);
    pObj->field_0x25D = 1;
    pObj->field_0x250 = -1;
}

/**
 * @brief Selects the animation to play for the current Mii
 *
 * @param pObj Object
 */
extern "C" void fn_8020280C(Unk80201A48* pObj) {
    Unk80201A48Entry* pPlayer = (Unk80201A48Entry*)fn_801F9390(lbl_804BF740, -1);
    RPSysAvatar* pAvatar = (RPSysAvatar*)fn_801F84B8(pPlayer);
    RPSysKokeshiGenInfo info = pAvatar->GetGenInfo();

    if (fn_801F8010(pPlayer) <= 1) {
        if (pPlayer->mUnk28 != 0) {
            fn_801C48F4(pObj, (u8*)pObj + 0x8C);
        } else {
            fn_801C48F4(pObj, (u8*)pObj + 0xAC);
        }
    } else if (pPlayer->mUnk29 != 0) {
        fn_801C48F4(pObj, (u8*)pObj + 0x6C);
    } else {
        fn_801C48F4(pObj, (u8*)pObj + 0xAC);
    }

    pObj->pLayout->calc();
}

/**
 * @brief Sets up the text boxes of the training result screen
 *
 * @param pObj Object
 */
extern "C" void fn_80202708(Unk80201A48* pObj) {
    pObj->field_0x248 = 0;
    pObj->field_0x258 = 0.0f;

    pObj->pLayout->findTextBox((const char*)lbl_803C31E4[0x14 / 4])
        ->setMessage(lbl_804BF730->mpMessage, 0x7405, 0, 0);
    pObj->pLayout->findTextBox((const char*)lbl_803C31E4[0x18 / 4])
        ->setMessage(lbl_804BF730->mpMessage, 0x7405, 0, 0);

    if (((Unk80201A48Entry*)fn_801F9390(lbl_804BF740, -1))->mUnk28 == 0) {
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        const char* pName = lbl_80389958 + 0x527;

        pMgr->startSystemSe(pName);
    }
}

// Extern Data

/**
 * @brief Advances the state of the training result screen
 *
 * @param pObj Object
 */
extern "C" void fn_80202538(Unk80201A48* pObj) {
    Unk80201A48Entry* pPlayer = (Unk80201A48Entry*)fn_801F9390(lbl_804BF740, -1);

    switch (pObj->field_0x248) {
    case 0:
        if (pObj->field_0x258 > lbl_804BDD24) {
            RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
            const char* pName = lbl_80389958 + 0x506;

            pMgr->startSystemSe(pName);

            pObj->pAnmObj17C->mFrameCtrl.mUpdateRate = 1.0f;
            RPSysFrameCtrl* pFrameCtrl = &pObj->pAnmObj17C->mFrameCtrl;

            pFrameCtrl->mFrame = pFrameCtrl->mStartFrame;
            pFrameCtrl->mFlags = 0;
            pFrameCtrl->mIsEnabled = 1;
            pObj->field_0x248++;
        }
        break;
    case 1:
        if (pObj->pAnmObj17C->mFrameCtrl.mFlags & 1) {
            RPSysLayout::unbindAnmObjToPane(pObj->pAnmObj17C,
                                           pObj->pPane1A4, true);
            RPSysLayout::bindAnmObjToPane(pObj->pAnmObj180,
                                         pObj->pPane1A4, true);
            pObj->pAnmObj180->mFrameCtrl.mPlayMode = 2;
            pObj->pAnmObj180->mFrameCtrl.mUpdateRate = 1.0f;

            RPSysFrameCtrl* pFrameCtrl = &pObj->pAnmObj180->mFrameCtrl;

            pFrameCtrl->mFrame = pFrameCtrl->mStartFrame;
            pFrameCtrl->mFlags = 0;
            pFrameCtrl->mIsEnabled = 1;

            if (pPlayer->mUnk28 != 0) {
                fn_801C48F4(pObj, (u8*)pObj + 0x8C);
            } else {
                fn_801C48F4(pObj, (u8*)pObj + 0xAC);
            }
        }
        break;
    }

    pObj->field_0x258 += 1.0f;
    pObj->pLayout->calc();
}

/**
 * @brief Sets up the messages and colors of the training result screen
 *
 * @param pObj Object
 */
// TODO(fork): 91.80% registers: index*12 is recomputed after calls instead of kept in a register
extern "C" void fn_802023B0(Unk80201A48* pObj) {
    pObj->field_0x258 = 0.0f;
    pObj->field_0x248 = 0;
    RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)pObj->field_0x184,
                                 (nw4r::lyt::Pane*)pObj->field_0x1A8, true);
    fn_801F9390(lbl_804BF740, -1);

    int count = fn_801F7FE4() - 1;

    if (count < 0) {
        count = 0;
    } else if (count > 3) {
        count = 3;
    }

    pObj->field_0x254 = count;
    ((RPSysLytAnmObj*)pObj->field_0x184)->play((s16)count);
    ((RPSysLytAnmObj*)pObj->field_0x184)->mFrameCtrl.mUpdateRate = 0.0f;

    Unk802023B0Table table = *(Unk802023B0Table*)lbl_80389928;
    RPSysMessage* pMessage = lbl_804BF730->mpMessage;
    s32 idx = pObj->field_0x254 * 3;
    s32 id0 = table.values[idx];
    s32 id1 = table.values[idx + 1];
    RPSysLytTextBox* pTextBox = pObj->pLayout->findTextBox(lbl_80389958 + 0x4EE);

    pTextBox->setMessage(pMessage, id0, id1, 0);
    pObj->pLayout->changeFontColor(pTextBox, table.values[idx + 2]);
    pTextBox = pObj->pLayout->findTextBox(lbl_80389958 + 0x4FA);
    pTextBox->setMessage(pMessage, id0, id1, 0);
}

// Extern Data

// TODO(fork): 99.14% scheduling: only the case 0 position stores differ
// (retail slots +0xC/+0x20/+0x1C in y/x/z order, ours scalarized differently);
// the position local is never read in the retail code either.
/**
 * @brief Advances the training result screen
 *
 * @param pObj Object
 */
extern "C" void fn_80201E78(Unk80201A48* pObj) {
    switch (pObj->field_0x248) {
    case 0:
        if (pObj->field_0x258 > lbl_804BF758) {
            nw4r::math::VEC3 pos;
            pos.x = pObj->pPane1A0->GetGlobalMtx()._03 + lbl_804BDD30;
            pos.y = pObj->pPane1A0->GetGlobalMtx()._13 + lbl_804BDD34;
            pos.z = pObj->pPane1A0->GetGlobalMtx()._23;

            switch (pObj->field_0x254) {
            case 0: {
                const char* pName = lbl_80389958 + 0x416;
                RPSndAudioMgr::instance()->startSystemSe(pName);
                pName = lbl_80389958 + 0x430;
                RPSndAudioMgr::instance()->startSystemSe(pName);
                break;
            }
            case 1: {
                const char* pName = lbl_80389958 + 0x44C;
                RPSndAudioMgr::instance()->startSystemSe(pName);
                pName = lbl_80389958 + 0x466;
                RPSndAudioMgr::instance()->startSystemSe(pName);
                break;
            }
            case 2: {
                const char* pName = lbl_80389958 + 0x482;
                RPSndAudioMgr::instance()->startSystemSe(pName);
                pName = lbl_80389958 + 0x49A;
                RPSndAudioMgr::instance()->startSystemSe(pName);
                break;
            }
            case 3: {
                const char* pName = lbl_80389958 + 0x4B4;
                RPSndAudioMgr::instance()->startSystemSe(pName);
                pName = lbl_80389958 + 0x4D0;
                RPSndAudioMgr::instance()->startSystemSe(pName);
                break;
            }
            }

            pObj->pPane1A0->SetVisible(true);
            RPSysLayout::bindAnmObjToPane(pObj->pAnmObj178, pObj->pPane1A0, true);

            pObj->pAnmObj178->mFrameCtrl.mUpdateRate = 1.0f;
            RPSysFrameCtrl* pFrameCtrl = &pObj->pAnmObj178->mFrameCtrl;

            pFrameCtrl->mFrame = pFrameCtrl->mStartFrame;
            pFrameCtrl->mFlags = 0;
            pFrameCtrl->mIsEnabled = 1;

            pObj->field_0x258 = 0.0f;
            pObj->field_0x248++;
        }
        break;
    case 1:
        fn_80201240(pObj);
        pObj->field_0x248++;
        break;
    case 2:
        if (pObj->field_0x258 > lbl_804BDD2C) {
            switch (pObj->field_0x254) {
            case 0:
                pObj->mEffects[7]->create();
                pObj->mEffects[8]->create();
                break;
            case 1:
                pObj->mEffects[5]->create();
                pObj->mEffects[6]->create();
                break;
            case 2:
                pObj->mEffects[3]->create();
                pObj->mEffects[4]->create();
                break;
            case 3:
                pObj->mEffects[0]->create();
                pObj->mEffects[1]->create();
                pObj->mEffects[2]->create();
                break;
            }
            pObj->field_0x248++;
        }
        break;
    case 3:
        if (pObj->pAnmObj178->mFrameCtrl.mFlags & 1) {
            fn_801C48F4(pObj, (u8*)pObj + 0xAC);
        }
        break;
    }

    pObj->field_0x258 += 1.0f;
    pObj->pLayout->calc();
}

/**
 * @brief Resets the animation state
 *
 * @param pObj Object
 */
extern "C" void fn_80201E64(Unk80201A48* pObj) {
    pObj->field_0x248 = 0;
    pObj->field_0x258 = 0.0f;
}

/**
 * @brief Advances the animation timer and calculates the layout
 *
 * @param pObj Object
 */
extern "C" void fn_80201DE8(Unk80201A48* pObj) {
    void* pMgr = lbl_804BF740;

    if (pObj->field_0x258 > lbl_804BDD28) {
        if (fn_801F9410(pMgr) <= 1) {
            fn_801C48F4(pObj, (u8*)pObj + 0xCC);
        } else {
            fn_801C48F4(pObj, (u8*)pObj + 0xEC);
        }
    }

    pObj->field_0x258 += 1.0f;
    pObj->pLayout->calc();
}

/**
 * @brief Sets up the sub-object's animation and advances the state
 *
 * @param pObj Object
 */
extern "C" void fn_80201D94(Unk80201A48* pObj) {
    RPSysLytAnmObj* pSub;

    pObj->pSub->mFrameCtrl.mUpdateRate = 1.0f;
    pSub = pObj->pSub;
    pSub->mFrameCtrl.mFrame = pSub->mFrameCtrl.mStartFrame;
    pSub->mFrameCtrl.mFlags = 0;
    pSub->mFrameCtrl.mIsEnabled = 1;
    pObj->field_0x25C = 1;
}

/**
 * @brief Updates the animation state and calculates the layout
 *
 * @param pObj Object
 */
extern "C" void fn_80201D1C(Unk80201A48* pObj) {
    switch (pObj->field_0x3C) {
    case 0:
        pObj->field_0x250 = 0;
        break;
    case 1:
        pObj->field_0x250 = 1;
        break;
    }

    if (pObj->field_0x250 != -1) {
        fn_801C48F4(pObj, (u8*)pObj + 0x14C);
    }

    pObj->pLayout->calc();
}

/**
 * @brief Binds the animation object to a pane of the layout
 *
 * @param pObj Object
 */
extern "C" void fn_80201C80(Unk80201A48* pObj) {
    int index;
    void* pAnmObj;

    pObj->field_0x258 = 0.0f;

    pAnmObj = lbl_804BF730->mpAnmObj7C;
    index = fn_801F93FC(lbl_804BF740);

    fn_801FFC74(pAnmObj);
    fn_801FF988(pAnmObj);
    fn_801FF958(pAnmObj, index);
    fn_801FF9D0(pAnmObj, pObj->pLayout->findPane(lbl_80389958 + 0x3C4), 0.0f, 0.0f, 1);
}

// Extern Data

/**
 * @brief Updates the animation state used while playing an animation
 *
 * @param pObj Object
 */
extern "C" void fn_80201BA8(Unk80201A48* pObj) {
    void* pMgr = lbl_804BF740;
    int index = fn_801F93FC(pMgr);
    int count = fn_801F9410(pMgr);

    if (pObj->field_0x258 > lbl_804BDD18) {
        if (fn_801FF9B0(lbl_804BF730->mpAnmObj7C) != 0) {
            pObj->field_0x250 = 2;

            if (count == 1) {
                fn_801C48F4(pObj, (u8*)pObj + 0x14C);
            } else if (index == count - 1) {
                fn_801C48F4(pObj, (u8*)pObj + 0x10C);
            } else {
                fn_801C48F4(pObj, (u8*)pObj + 0x14C);
            }
        }
    } else {
        pObj->field_0x258 += 1.0f;
    }

    pObj->pLayout->calc();
}

/**
 * @brief Resets the animation state
 *
 * @param pObj Object
 */
extern "C" void fn_80201B94(Unk80201A48* pObj) {
    pObj->field_0x248 = 0;
    pObj->field_0x258 = 0.0f;
}

/**
 * @brief Advances the state of the training result screen
 *
 * @param pObj Object
 */
// TODO(fork): 99.52% registers: the effect-loop index and base pointer get swapped registers
extern "C" void fn_80201A48(Unk80201A48* pObj) {
    switch (pObj->field_0x248) {
    case 0:
        if (pObj->field_0x258 > lbl_804BDD1C) {
            RPSysLytAnmObj* pAnm;

            pObj->pAnmObj->mFrameCtrl.mUpdateRate = -1.0f;
            pAnm = pObj->pAnmObj;
            pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
            pObj->field_0x258 = 0.0f;
            pObj->field_0x248++;
        }
        break;
    case 1:
        if (pObj->field_0x258 > lbl_804BDD20) {
            for (int i = 0; i < 9; i++) {
                pObj->mEffects[i]->forceKill();
            }

            pObj->pPane1A0->SetVisible(false);
            pObj->field_0x248++;
        }
        break;
    case 2:
        if (pObj->pAnmObj->mFrameCtrl.mFlags & 1) {
            fn_801C48F4(pObj, (u8*)pObj + 0x12C);
        }
        break;
    }

    pObj->field_0x258 += 1.0f;
    pObj->pLayout->calc();
}
