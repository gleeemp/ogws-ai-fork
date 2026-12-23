#include <Pack/RPUtility/RPUtlVec3.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPKernel.h>
#include <string.h>
#include <types.h>
#include <Pack/RPSports/RPBsbScene/RPBsbVsGame.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>

/**
 * @brief Pane object returned by the layout helpers
 */
struct Unk802831B8Pane {
    u8 pad_00[0x4]; // at 0x0
    struct Unk802831B8PaneInner* mpInner; // at 0x4
};

/**
 * @brief Inner object of the pane above
 */
struct Unk802831B8PaneInner {
    u8 pad_00[0x5]; // at 0x0
    u8 mUnk5;       // at 0x5
    u16 mUnk6;      // at 0x6
    s16 mUnk8;      // at 0x8
    u8 pad_0A[0x6]; // at 0xA
    f32 mUnk10;     // at 0x10
    f32 mUnk14;     // at 0x14
};

// Declarations of data defined in this unit

// Declarations of data defined in other units
extern char lbl_8038D808[];
extern const f32 lbl_804C3D28;
extern const f32 lbl_804C3D2C;
extern const f32 lbl_804C3D60;
extern const f64 lbl_804C3D68;
const char* lbl_804BE628 = "baseball.arc";
const char* lbl_804BE62C = "bblAreaHit_00.brlyt";
const char* lbl_804BE630 = "bblAreaHit_00_hit3_00.brlan";
const char* lbl_804BE634 = "bblAreaHit_00_hit2_00.brlan";
const char* lbl_804BE638 = "bblAreaHit_00_hit1_00.brlan";
const char* lbl_804BE63C = "bblAreaHit_00_offBall_00.brlan";

// Declarations of functions defined in other units
extern "C" void fn_801BEB18(void* pObj);
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801C177C(void* pObj);
extern "C" void fn_801C1784(void* pObj);
extern "C" void fn_801C178C(void* pObj);
extern "C" void fn_801C1794(void* pObj, void* pArg1, void* pArg2);
extern "C" u32 fn_801C1838(void* pObj0, void* pObj1, int value0, int value1,
                           int value2, int value3);
extern "C" void fn_801C18B0(void* pObj, int arg);
extern "C" void fn_801C41F0(void* pPane);
extern "C" void fn_801C42A4(void* pPane0, void* pPane1);
extern "C" void fn_801C43D0(void* pObj, int id, void* pPane);
extern "C" void fn_801C43E4(void* pObj, int id, const char* pName, int value);
extern "C" void fn_801C446C(void* pObj, int value, int count);
extern "C" void* fn_801C4528(void* pObj, int id);
extern "C" void* fn_801C4538(void* pObj, int id);
extern "C" void fn_801C45A0(void* pObj);
extern "C" void fn_801C45D4(void* pObj, const char* pName0, const char* pName1);
extern "C" void fn_80272D30(void* pObj, int arg);
extern "C" void fn_80272D70(Unk803C6FF0* pObj);

extern "C" u8 lbl_803C6FF0[];
extern "C" u8 lbl_803C70B4[];

typedef void (Unk803C6FF0::*Unk803C6FF0Pmf)();
extern "C" Unk803C6FF0Pmf __ptmf_null;

// fabricated: bundles the two member function pointers an action block gets
struct Unk80283210Pair {
    Unk803C6FF0Pmf mpUpdate;
    Unk803C6FF0Pmf mpCallback;
};
extern "C" Unk80283210Pair lbl_803C6F60[6];

/**
 * @brief Scene driven by this unit
 */
class Unk802831B8Scene {
public:
    virtual void mUnk08(); // at 0x8
    virtual void mUnk0C(); // at 0xC
    virtual void mUnk10(); // at 0x10
    virtual void mUnk14(); // at 0x14
    virtual void mUnk18(); // at 0x18
    virtual void mUnk1C(); // at 0x1C
    virtual void mUnk20(); // at 0x20
    virtual void mUnk24(); // at 0x24
    virtual void mUnk28(); // at 0x28

    u8 pad_04[0x14];       // at 0x4
    RPSysLayout* mpLayout; // at 0x18
    u8 pad_1C[0x1C];       // at 0x1C
    u8 mUnk38;             // at 0x38
};

/**
 * @brief Object whose stored member function is called by the functions below
 */
class Unk80283914Obj {
public:
    void vfn_0x0();
};

/**
 * @brief Object whose member function stored at offset 0x8 is called
 */
struct Unk80283914 {
    u32 unk0;                         // at 0x0
    Unk80283914Obj* mpObj;            // at 0x4
    void (Unk80283914Obj::*mpFunc)(); // at 0x8
};

/**
 * @brief Object whose member function stored at offset 0x14 is called
 */
struct Unk80283944 {
    u32 unk0;                         // at 0x0
    Unk80283914Obj* mpObj;            // at 0x4
    u32 unk8[3];                      // at 0x8
    void (Unk80283914Obj::*mpFunc)(); // at 0x14
};

/**
 * @brief Object holding the model animation
 */
struct Unk8028370CInner {
    u8 pad_00[0x2C];     // at 0x0
    RPGrpModelAnm* pAnm; // at 0x2C
};

/**
 * @brief Scene with the object above at 0x4
 */
struct Unk8028370CScene {
    u8 pad_00[0x4];              // at 0x0
    Unk8028370CInner* pInner;   // at 0x4
};

/**
 * @brief Object of this unit that extends the layout wrapper
 *
 * TODO(fork): placeholder name, taken from the destructor's address.
 */
class Unk80283D38 : public Unk803C19A8 {
public:
    virtual ~Unk80283D38(); // at 0x8
};

/**
 * @brief Destructor
 */
Unk80283D38::~Unk80283D38() {}

/**
 * @brief Hides some panes of this scene
 */
extern "C" void fn_80283D2C(Unk802831B8Scene* pObj) {
    fn_801C446C(pObj, 0x28, 0xA);
}

/**
 * @brief Sets up the panes of this scene
 *
 * @param pObj Scene to set up
 */
extern "C" void fn_80283C7C(Unk802831B8Scene* pObj) {
    fn_801C45D4(pObj, lbl_804BE628, lbl_804BE62C);

    for (int i = 0; i < 10; i++) {
        fn_801C43E4(pObj, i, lbl_804BE630, -1);
        fn_801C43E4(pObj, i + 0xA, lbl_804BE634, -1);
        fn_801C43E4(pObj, i + 0x14, lbl_804BE638, -1);
        fn_801C43E4(pObj, i + 0x1E, lbl_804BE63C, -1);
    }

    pObj->mUnk28();
}

/**
 * @brief Prepares the animation of the ten panes of this scene
 *
 * @param pObj Scene to set up
 */
extern "C" void fn_80283AEC(Unk802831B8Scene* pObj) {
    pObj->mpLayout->unbindAllAnmObj();

    for (int i = 0; i < 10; i++) {
        Unk802831B8PaneInner* pInner;

        pInner = ((Unk802831B8Pane*)fn_801C4538(pObj, i))->mpInner;
        pInner->mUnk14 = pInner->mUnk8;
        pInner->mUnk5 = 0;

        pInner = ((Unk802831B8Pane*)fn_801C4538(pObj, i + 0xA))->mpInner;
        pInner->mUnk14 = pInner->mUnk8;
        pInner->mUnk5 = 0;

        pInner = ((Unk802831B8Pane*)fn_801C4538(pObj, i + 0x14))->mpInner;
        pInner->mUnk14 = pInner->mUnk8;
        pInner->mUnk5 = 0;

        pInner = ((Unk802831B8Pane*)fn_801C4538(pObj, i + 0x1E))->mpInner;
        pInner->mUnk14 = pInner->mUnk8;
        pInner->mUnk5 = 0;

        Unk802831B8Pane* pPane = (Unk802831B8Pane*)fn_801C4538(pObj, i + 0x1E);
        fn_801C42A4(pPane, fn_801C4528(pObj, i));

        pPane->mpInner->mUnk10 = lbl_804C3D60;

        pInner = pPane->mpInner;
        pInner->mUnk14 = pInner->mUnk8;
        pInner->mUnk5 = 0;
        pInner->mUnk6 = 1;
    }

    fn_801C45A0(pObj);
}

/**
 * @brief Resets the animation of this scene
 */
extern "C" void fn_80283AE8(Unk802831B8Scene* pObj) {
    fn_801C45A0(pObj);
}

/**
 * @brief Steps the fade of this scene
 */
extern "C" void fn_80283AE4(Unk802831B8Scene* pObj) {
    fn_801BFD20(pObj);
}

/**
 * @brief Starts the dynamic animation in of the layout of this scene
 */
extern "C" void fn_80283AD8(Unk802831B8Scene* pObj) {
    pObj->mpLayout->startDynAnmIn(0);
}

/**
 * @brief Starts the dynamic animation out of the layout of this scene
 */
extern "C" void fn_80283ACC(Unk802831B8Scene* pObj) {
    pObj->mpLayout->startDynAnmOut(0);
}

/**
 * @brief Shows the pane with the given id
 *
 * @param pObj Scene to operate on
 * @param id Pane id
 */
extern "C" void fn_80283AA4(Unk802831B8Scene* pObj, int id) {
    fn_801C41F0(fn_801C4538(pObj, id + 0x1E));
}

/**
 * @brief Binds the pane of the given kind to its animation
 *
 * @param pObj Scene to operate on
 * @param id Pane id
 * @param kind Pane kind
 */
extern "C" void fn_802839F4(Unk802831B8Scene* pObj, int id, int kind) {
    if (kind != 0) {
        Unk802831B8Pane* pPane;

        switch (kind) {
        case 1: {
            pPane = (Unk802831B8Pane*)fn_801C4538(pObj, id + 0x14);
            break;
        }
        case 2: {
            pPane = (Unk802831B8Pane*)fn_801C4538(pObj, id + 0xA);
            break;
        }
        case 3: {
            pPane = (Unk802831B8Pane*)fn_801C4538(pObj, id);
            break;
        }
        }

        fn_801C42A4(pPane, fn_801C4528(pObj, id));
        fn_801C41F0(pPane);
    }
}

/**
 * @brief Finds the ten panes of this scene by name
 *
 * @param pObj Scene to set up
 */
extern "C" void fn_80283974(Unk802831B8Scene* pObj) {
    char name[0x3C];

    for (int i = 0; i < 10; i++) {
        sprintf(name, lbl_8038D808 + 0x22A, i);
        fn_801C43D0(pObj, i, pObj->mpLayout->findPane(name));
    }
}

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80283944(Unk80283944* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80283914(Unk80283914* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

/**
 * @brief Destroys this scene
 *
 * @param pObj Scene to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_802838BC(Unk802831B8Scene* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_801C18B0(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Sets up the three-screen panes of this scene
 */
extern "C" void fn_802838AC(void* pObj0, void* pObj1, int value) {
    fn_801C1838(pObj0, pObj1, value, 0, 0, 0);
}

/**
 * @brief Sets up the shape animations of this scene
 *
 * @param pObj Scene to set up
 * @param pArg1 First argument of the layout helper
 * @param pArg2 Second argument of the layout helper
 */
extern "C" void fn_802837DC(Unk802831B8Scene* pObj, void* pArg1, void* pArg2) {
    u32 idx = fn_801C1838((void*)pObj, pArg1, (int)pArg2, 0, 1, 0x7000);

    RPGrpModelAnm* pAnm = ((Unk8028370CScene*)pObj)->pInner->pAnm;
    pAnm->CreateBuffer(RPGrpModelAnm::Anm_Shp, 1);

    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Shp, 0, idx, (const char*)pArg2, 0);
    pAnm->Start(RPGrpModelAnm::Anm_Shp, 0, lbl_804C3D28);
    pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Shp, 0, lbl_804C3D28);
}

/**
 * @brief Sets up the texture-srt animations of this scene
 *
 * @param pObj Scene to set up
 * @param pArg1 First argument of the layout helper
 * @param pArg2 Second argument of the layout helper
 */
extern "C" void fn_8028370C(Unk802831B8Scene* pObj, void* pArg1, void* pArg2) {
    u32 idx = fn_801C1838((void*)pObj, pArg1, (int)pArg2, 0, 0, 0);

    RPGrpModelAnm* pAnm = ((Unk8028370CScene*)pObj)->pInner->pAnm;
    pAnm->CreateBuffer(RPGrpModelAnm::Anm_TexSrt, 1);

    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_TexSrt, 0, idx, (const char*)pArg2, 0);
    pAnm->Start(RPGrpModelAnm::Anm_TexSrt, 0, lbl_804C3D28);
    pAnm->SetUpdateRate(RPGrpModelAnm::Anm_TexSrt, 0, lbl_804C3D2C);
}

/**
 * @brief Toggles the flag at 0x38 and updates the object at +8
 */
extern "C" void fn_802836FC(Unk802831B8Scene* pObj) {
    pObj->mUnk38 = 0;

    fn_801BEB18(&pObj->pad_04[4]);
}

/**
 * @brief Registers the global object of this unit and sets up the scene
 *
 * @param pObj Scene to set up
 */
extern "C" void fn_80283678(Unk802831B8Scene* pObj) {
    static RPUtlVec3 sVec87C4(lbl_804C3D2C, lbl_804C3D2C, lbl_804C3D2C);

    fn_801C1794(pObj, (f32*)&sVec87C4, &pObj->pad_04[4]);
    fn_801C1784(pObj);
}

/**
 * @brief Steps the blinking of this scene
 */
extern "C" void fn_80283638(Unk802831B8Scene* pObj) {
    fn_801C178C(pObj);

    if (pObj->mUnk38 != 0) {
        fn_801C177C(pObj);
    }
}

/**
 * @brief Destroys this scene
 *
 * @param pObj Scene to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_802835F8(Unk802831B8Scene* pObj, int freeFlag) {
    if ((pObj != NULL) && (freeFlag > 0)) {
        ::operator delete(pObj);
    }

    return pObj;
}

/**
 * @brief Constructs the range board game object
 *
 * @param pObj Object to construct
 * @return Constructed object
 */
// TODO(fork): 63.21% registers: retail keeps the action table base in a
// callee-saved register loaded before the base constructor call and computes
// each member function pointer address with addi; ours folds the table into one
// base register with displacements.
extern "C" Unk803C6FF0* fn_80283210(Unk803C6FF0* pObj) {
    fn_80272D70(pObj);
    *(void**)((u8*)pObj + 0x28) = lbl_803C6FF0;

    pObj->mActions[0].mpVTable = lbl_803C70B4;
    pObj->mActions[0].mpOwner = NULL;
    pObj->mActions[0].mpCallback = __ptmf_null;
    pObj->mActions[0].mpUpdate = __ptmf_null;

    pObj->mActions[1].mpVTable = lbl_803C70B4;
    pObj->mActions[1].mpOwner = NULL;
    pObj->mActions[1].mpCallback = __ptmf_null;
    pObj->mActions[1].mpUpdate = __ptmf_null;

    pObj->mActions[2].mpVTable = lbl_803C70B4;
    pObj->mActions[2].mpOwner = NULL;
    pObj->mActions[2].mpCallback = __ptmf_null;
    pObj->mActions[2].mpUpdate = __ptmf_null;

    pObj->mActions[3].mpVTable = lbl_803C70B4;
    pObj->mActions[3].mpOwner = NULL;
    pObj->mActions[3].mpCallback = __ptmf_null;
    pObj->mActions[3].mpUpdate = __ptmf_null;

    pObj->mActions[4].mpVTable = lbl_803C70B4;
    pObj->mActions[4].mpOwner = NULL;
    pObj->mActions[4].mpCallback = __ptmf_null;
    pObj->mActions[4].mpUpdate = __ptmf_null;

    pObj->mActions[5].mpVTable = lbl_803C70B4;
    pObj->mActions[5].mpOwner = NULL;
    pObj->mActions[5].mpCallback = __ptmf_null;
    pObj->mActions[5].mpUpdate = __ptmf_null;

    pObj->mpUnk204 = NULL;
    pObj->mpUnk208 = NULL;
    pObj->mpUnk20C = NULL;
    pObj->mpUnk210 = NULL;
    pObj->mUnk254 = 0;
    pObj->mUnk258 = -1;
    pObj->mUnk25C = 0;
    pObj->mUnk270 = 0;
    pObj->mUnk274 = 0;
    pObj->mUnk278 = 0.0f;
    pObj->mpPanels[0] = NULL;
    pObj->mpPanels[1] = NULL;
    pObj->mpPanels[2] = NULL;
    pObj->mpPanels[3] = NULL;
    pObj->mpPanels[4] = NULL;

    {
        Unk80283210Pair pair = lbl_803C6F60[0];
        pObj->mActions[0].mpOwner = pObj;
        pObj->mActions[0].mpCallback = pair.mpCallback;
        pObj->mActions[0].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80283210Pair pair = lbl_803C6F60[1];
        pObj->mActions[1].mpOwner = pObj;
        pObj->mActions[1].mpCallback = pair.mpCallback;
        pObj->mActions[1].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80283210Pair pair = lbl_803C6F60[2];
        pObj->mActions[2].mpOwner = pObj;
        pObj->mActions[2].mpCallback = pair.mpCallback;
        pObj->mActions[2].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80283210Pair pair = lbl_803C6F60[3];
        pObj->mActions[3].mpOwner = pObj;
        pObj->mActions[3].mpCallback = pair.mpCallback;
        pObj->mActions[3].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80283210Pair pair = lbl_803C6F60[4];
        pObj->mActions[4].mpOwner = pObj;
        pObj->mActions[4].mpCallback = pair.mpCallback;
        pObj->mActions[4].mpUpdate = pair.mpUpdate;
    }
    {
        Unk80283210Pair pair = lbl_803C6F60[5];
        pObj->mActions[5].mpOwner = pObj;
        pObj->mActions[5].mpCallback = pair.mpCallback;
        pObj->mActions[5].mpUpdate = pair.mpUpdate;
    }

    return pObj;
}

/**
 * @brief Destroys this scene
 *
 * @param pObj Scene to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_802831B8(Unk802831B8Scene* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_80272D30(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
