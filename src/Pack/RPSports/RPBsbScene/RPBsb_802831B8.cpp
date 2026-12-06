#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPKernel.h>
#include <string.h>
#include <types.h>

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
extern "C" s8 lbl_804BF83C;

// Declarations of data defined in other units
extern "C" f32 lbl_804A87C4[3];
extern char lbl_804A87B8[];
extern char lbl_8038D808[];
extern const f32 lbl_804C3D28;
extern const f32 lbl_804C3D2C;
extern const f32 lbl_804C3D60;
extern const f64 lbl_804C3D68;
extern const char* lbl_804BE628;
extern const char* lbl_804BE62C;
extern const char* lbl_804BE630;
extern const char* lbl_804BE634;
extern const char* lbl_804BE638;
extern const char* lbl_804BE63C;

// Declarations of functions defined in other units
extern "C" void __dl__FPv(void* pMem);
extern "C" void __register_global_object(void* pObject, void* pDestructor,
                                        void* pTable);
extern "C" void fn_801BEA7C(void* pObject);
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
extern "C" void fn_801C4654(void* pObj, int freeFlag);
extern "C" void fn_80272D30(void* pObj, int arg);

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
 * @brief Steps the fade of this scene
 */
extern "C" void fn_80283AE4(Unk802831B8Scene* pObj) {
    fn_801BFD20(pObj);
}

/**
 * @brief Resets the animation of this scene
 */
extern "C" void fn_80283AE8(Unk802831B8Scene* pObj) {
    fn_801C45A0(pObj);
}

/**
 * @brief Hides some panes of this scene
 */
extern "C" void fn_80283D2C(Unk802831B8Scene* pObj) {
    fn_801C446C(pObj, 0x28, 0xA);
}

/**
 * @brief Starts the dynamic animation out of the layout of this scene
 */
extern "C" void fn_80283ACC(Unk802831B8Scene* pObj) {
    pObj->mpLayout->startDynAnmOut(0);
}

/**
 * @brief Starts the dynamic animation in of the layout of this scene
 */
extern "C" void fn_80283AD8(Unk802831B8Scene* pObj) {
    pObj->mpLayout->startDynAnmIn(0);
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
 * @brief Sets up the three-screen panes of this scene
 */
extern "C" void fn_802838AC(void* pObj0, void* pObj1, int value) {
    fn_801C1838(pObj0, pObj1, value, 0, 0, 0);
}

/**
 * @brief Toggles the flag at 0x38 and updates the object at +8
 */
extern "C" void fn_802836FC(Unk802831B8Scene* pObj) {
    pObj->mUnk38 = 0;

    fn_801BEB18(&pObj->pad_04[4]);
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
extern "C" void* fn_802838BC(Unk802831B8Scene* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_801C18B0(pObj, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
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
extern "C" void* fn_802835F8(Unk802831B8Scene* pObj, int freeFlag) {
    if ((pObj != NULL) && (freeFlag > 0)) {
        __dl__FPv(pObj);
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
extern "C" void* fn_80283D38(Unk802831B8Scene* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_801C4654(pObj, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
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
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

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
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80283914(Unk80283914* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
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
 * @brief Registers the global object of this unit and sets up the scene
 *
 * @param pObj Scene to set up
 */
extern "C" void fn_80283678(Unk802831B8Scene* pObj) {
    if (!lbl_804BF83C) {
        lbl_804A87C4[0] = lbl_804C3D2C;
        lbl_804A87C4[1] = lbl_804C3D2C;
        lbl_804A87C4[2] = lbl_804C3D2C;

        __register_global_object(lbl_804A87C4, (void*)fn_801BEA7C,
                                 lbl_804A87B8);
        lbl_804BF83C = 1;
    }

    fn_801C1794(pObj, lbl_804A87C4, &pObj->pad_04[4]);
    fn_801C1784(pObj);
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
 * @brief Interface of the animation object, reachable at 0x68
 */
struct Unk8028370CAnmVtbl {
    u8 pad_00[0x10]; // at 0x0
    void (*mpFn4)(void* pAnm, int anm, int idx, u16 handle, void* pName,
                  int id);                             // at 0x10
    u8 pad_14[0x2C];                                   // at 0x14
    void (*mpFn16)(void* pAnm, int anm, int idx, f32 frame); // at 0x40
    u8 pad_44[0x18];                                   // at 0x44
    void (*mpFn23)(void* pAnm, int anm, int idx, f32 rate);  // at 0x5C
};

/**
 * @brief Layout of the animation object with the interface at 0x68
 */
struct Unk8028370CAnmLayout {
    u8 pad_00[0x68];              // at 0x0
    Unk8028370CAnmVtbl* mpVtbl;   // at 0x68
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

    ((Unk8028370CAnmLayout*)pAnm)->mpVtbl->mpFn4(pAnm, RPGrpModelAnm::Anm_TexSrt,
                                                 0, idx, pArg2, 0);
    ((Unk8028370CAnmLayout*)pAnm)->mpVtbl->mpFn16(
        pAnm, RPGrpModelAnm::Anm_TexSrt, 0, lbl_804C3D28);
    ((Unk8028370CAnmLayout*)pAnm)->mpVtbl->mpFn23(
        pAnm, RPGrpModelAnm::Anm_TexSrt, 0, lbl_804C3D2C);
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

    ((Unk8028370CAnmLayout*)pAnm)->mpVtbl->mpFn4(pAnm, RPGrpModelAnm::Anm_Shp,
                                                 0, idx, pArg2, 0);
    ((Unk8028370CAnmLayout*)pAnm)->mpVtbl->mpFn16(
        pAnm, RPGrpModelAnm::Anm_Shp, 0, lbl_804C3D28);
    ((Unk8028370CAnmLayout*)pAnm)->mpVtbl->mpFn23(
        pAnm, RPGrpModelAnm::Anm_Shp, 0, lbl_804C3D28);
}
