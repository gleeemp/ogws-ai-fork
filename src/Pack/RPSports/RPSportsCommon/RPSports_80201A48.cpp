#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

// Extern Functions
extern "C" void fn_801C48F4(void* pObj, void* pUnk);
extern "C" int fn_801C4900(void* pObj, void* pSub);
extern "C" int fn_801F93FC(void* pObj);
extern "C" int fn_801F9410(void* pObj);
extern "C" void fn_8020D0EC(void* pObj, u8 arg);
extern "C" void fn_8020D6E0(void* pObj, u8 arg);
void fn_801FF958(void* pObj, int arg);
void fn_801FF988(void* pObj);
void fn_801FF9D0(void* pObj, void* pPane, f32 arg2, f32 arg3, int arg4);
void fn_801FFC74(void* pObj);

// Extern Data
extern void* lbl_804BF730;
extern void* lbl_804BF740;
extern f32 lbl_804BDD28;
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
    void* pAnmObj;         // offset 0x174, size 0x4
    u8 pad_178[0x17C - 0x178]; // offset 0x178, size 0x4
    void* field_0x17C;     // offset 0x17C, size 0x4
    void* field_0x180;     // offset 0x180, size 0x4
    void* field_0x184;     // offset 0x184, size 0x4
    u8 pad_188[0x190 - 0x188]; // offset 0x188, size 0x8
    Unk80201A48Sub* pSub;  // offset 0x190, size 0x4
    void* field_0x194;     // offset 0x194, size 0x4
    u8 pad_198[0x19C - 0x198]; // offset 0x198, size 0x4
    nw4r::lyt::Pane* pIcon; // offset 0x19C, size 0x4
    void* field_0x1A0;     // offset 0x1A0, size 0x4
    void* field_0x1A4;     // offset 0x1A4, size 0x4
    void* field_0x1A8;     // offset 0x1A8, size 0x4
    u8 pad_1AC[0x224 - 0x1AC]; // offset 0x1AC, size 0x78
    void* field_0x224[9];  // offset 0x224, size 0x24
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
 * @brief Unused stub
 */
extern "C" void fn_80202BA4() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80204250() {}

/**
 * @brief Passes a sub-object to a helper
 *
 * @param pObj Object
 */
extern "C" void fn_80202C00(void* pObj) {
    fn_801C48F4(pObj, (u8*)pObj + 0x4C);
}

/**
 * @brief Object whose layout is drawn by fn_8020427C
 */
struct Unk8020427C {
    u8 pad_00[0x98];     // offset 0x0, size 0x98
    RPSysLayout* pLayout; // offset 0x98, size 0x4
};

/**
 * @brief Draws this object's layout
 *
 * @param pObj Object
 */
extern "C" void fn_8020427C(Unk8020427C* pObj) {
    pObj->pLayout->draw();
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
 * @brief Resets the animation state
 *
 * @param pObj Object
 */
extern "C" void fn_80201E64(Unk80201A48* pObj) {
    pObj->field_0x248 = 0;
    pObj->field_0x258 = 0.0f;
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
 * @brief Forwards this object to a sound helper
 *
 * @param pObj Object
 */
extern "C" void fn_80204268(Unk80201A48* pObj) {
    fn_8020D6E0(pObj->field_0x318, (u8)pObj->field_0x78);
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
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8020373C(Unk8020373C* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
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
 * @brief Sets up the sub-object's animation and advances the state
 *
 * @param pObj Object
 */
extern "C" void fn_80201D94(Unk80201A48* pObj) {
    Unk80201A48Sub* pSub;

    pObj->pSub->field_0x10 = 1.0f;
    pSub = pObj->pSub;
    pSub->field_0x14 = pSub->field_0x8;
    pSub->field_0x5 = 0;
    pSub->field_0x6 = 1;
    pObj->field_0x25C = 1;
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
 * @brief Binds the animation object to a pane of the layout
 *
 * @param pObj Object
 */
extern "C" void fn_80201C80(Unk80201A48* pObj) {
    int index;
    void* pAnmObj;

    pObj->field_0x258 = 0.0f;

    pAnmObj = *(void**)((u8*)lbl_804BF730 + 0x7C);
    index = fn_801F93FC(lbl_804BF740);

    fn_801FFC74(pAnmObj);
    fn_801FF988(pAnmObj);
    fn_801FF958(pAnmObj, index);
    fn_801FF9D0(pAnmObj, pObj->pLayout->findPane(lbl_80389958 + 0x3C4), 0.0f, 0.0f, 1);
}

// Extern Functions
extern "C" void fn_801C8A08(void* pObj, u32 arg);
extern "C" u32 fn_801CDE0C(void* pObj);
extern "C" void fn_8020DED4(void* pObj);
extern "C" void fn_8020EDBC(void* pObj, void* pLayout);

// Extern Data
extern void* spInstance__13RPSndAudioMgr;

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
    *(u8*)((u8*)pObj->pPane + 0xB4) = (u8)pObj->field_0x78;
}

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

// Extern Functions
extern "C" int fn_801FF9B0(void* pObj);

// Extern Data
extern f32 lbl_804BDD18;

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
        if (fn_801FF9B0(*(void**)((u8*)lbl_804BF730 + 0x7C)) != 0) {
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

// Extern Functions
extern "C" void fn_801C4914(void* pObj);
extern "C" void fn_801F1C2C(void* pObj);

// Extern Data
extern void* lbl_804BF708;

/**
 * @brief Object whose virtual function is called for each element of the array
 */
class Unk80202E20Obj {
public:
    virtual void vfn0(); // at 0x8
    virtual void vfn1(); // at 0xC
    virtual void vfn2(); // at 0x10
    virtual void vfn3(); // at 0x14
    virtual void vfn4(); // at 0x18
};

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

    state = *(s32*)((u8*)lbl_804BF730 + 0x54);
    cursor = *(s32*)((u8*)lbl_804BF708 + 0xC);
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
        Unk80202E20Obj* pEntry = (Unk80202E20Obj*)pObj->field_0x224[i];
        pEntry->vfn4();
    }
}

// Extern Functions
extern "C" void fn_801F18FC(void* pObj, void* pPos, int arg, int x);
extern "C" void* getActiveCursorPos__18RPSysCursorDrawMgrCFv(void* pMgr);

// Extern Data
extern void* spInstance__18RPSysCursorDrawMgr;
extern f32 lbl_804BDD30;
extern f32 lbl_804BDD34;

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

/**
 * @brief Sets up the text boxes of the training result screen
 *
 * @param pObj Object
 */
extern "C" void fn_80202708(Unk80201A48* pObj) {
    pObj->field_0x248 = 0;
    pObj->field_0x258 = 0.0f;

    pObj->pLayout->findTextBox((const char*)lbl_803C31E4[0x14 / 4])
        ->setMessage((RPSysMessage*)(*(void**)((u8*)lbl_804BF730 + 0x60)), 0x7405, 0, 0);
    pObj->pLayout->findTextBox((const char*)lbl_803C31E4[0x18 / 4])
        ->setMessage((RPSysMessage*)(*(void**)((u8*)lbl_804BF730 + 0x60)), 0x7405, 0, 0);

    if (*(u8*)((u8*)fn_801F9390(lbl_804BF740, -1) + 0x28) == 0) {
        void* pMgr = spInstance__13RPSndAudioMgr;
        const char* pName = lbl_80389958 + 0x527;

        if (*(u8*)((u8*)pMgr + 0x970) == 0 || pName[7] != 'B' || pName[8] != 'G' ||
            pName[9] != 'M') {
            ((RPSndAudioMgr*)pMgr)->startSound((nw4r::snd::SoundHandle*)((u8*)pMgr + 0x928),
                                               pName);
        }
    }
}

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
extern f32 lbl_804BDD1C;
extern f32 lbl_804BDD20;

/**
 * @brief Animation object fields used by fn_80201A48
 */
struct Unk80201A48Anm {
    u8 pad_00[0x4];  // offset 0x0, size 0x4
    u8 field_0x4;    // offset 0x4, size 0x1
    u8 field_0x5;    // offset 0x5, size 0x1
    u16 field_0x6;   // offset 0x6, size 0x2
    s16 field_0x8;   // offset 0x8, size 0x2
    u8 pad_A[0x10 - 0xA]; // offset 0xA, size 0x6
    f32 field_0x10;  // offset 0x10, size 0x4
    f32 field_0x14;  // offset 0x14, size 0x4
};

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


// Extern Data
extern f32 lbl_804BDD24;

/**
 * @brief Object returned by fn_801F9390
 */
struct Unk80202538Player {
    u8 pad_00[0x28]; // offset 0x0, size 0x28
    u8 field_0x28;   // offset 0x28, size 0x1
};

/**
 * @brief Advances the state of the training result screen
 *
 * @param pObj Object
 */
extern "C" void fn_80202538(Unk80201A48* pObj) {
    Unk80202538Player* pPlayer = (Unk80202538Player*)fn_801F9390(lbl_804BF740, -1);

    switch (pObj->field_0x248) {
    case 0:
        if (pObj->field_0x258 > lbl_804BDD24) {
            void* pMgr = spInstance__13RPSndAudioMgr;
            const char* pName = lbl_80389958 + 0x506;

            if (*(u8*)((u8*)pMgr + 0x970) == 0 || pName[7] != 'B' || pName[8] != 'G' ||
                pName[9] != 'M') {
                ((RPSndAudioMgr*)pMgr)->startSound(
                    (nw4r::snd::SoundHandle*)((u8*)pMgr + 0x928), pName);
            }

            ((Unk80201A48Anm*)pObj->field_0x17C)->field_0x10 = 1.0f;
            Unk80201A48Anm* pAnm = (Unk80201A48Anm*)pObj->field_0x17C;

            pAnm->field_0x14 = pAnm->field_0x8;
            pAnm->field_0x5 = 0;
            pAnm->field_0x6 = 1;
            pObj->field_0x248++;
        }
        break;
    case 1:
        if (((Unk80201A48Anm*)pObj->field_0x17C)->field_0x5 & 1) {
            RPSysLayout::unbindAnmObjToPane((RPSysLytAnmObj*)pObj->field_0x17C,
                                           (nw4r::lyt::Pane*)pObj->field_0x1A4, true);
            RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)pObj->field_0x180,
                                         (nw4r::lyt::Pane*)pObj->field_0x1A4, true);
            ((Unk80201A48Anm*)pObj->field_0x180)->field_0x4 = 2;
            ((Unk80201A48Anm*)pObj->field_0x180)->field_0x10 = 1.0f;

            Unk80201A48Anm* pAnm = (Unk80201A48Anm*)pObj->field_0x180;

            pAnm->field_0x14 = pAnm->field_0x8;
            pAnm->field_0x5 = 0;
            pAnm->field_0x6 = 1;

            if (pPlayer->field_0x28 != 0) {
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

// Extern Functions
extern "C" u16 fn_801F8010(void* pObj);

// Extern Data
extern void* lbl_804BF740;

/**
 * @brief Selects the animation to play for the current Mii
 *
 * @param pObj Object
 */
extern "C" void fn_8020280C(Unk80201A48* pObj) {
    void* pPlayer = fn_801F9390(lbl_804BF740, -1);
    RPSysAvatar* pAvatar = (RPSysAvatar*)fn_801F84B8(pPlayer);
    RPSysKokeshiGenInfo info = pAvatar->GetGenInfo();

    if (fn_801F8010(pPlayer) <= 1) {
        if (*(u8*)((u8*)pPlayer + 0x28) != 0) {
            fn_801C48F4(pObj, (u8*)pObj + 0x8C);
        } else {
            fn_801C48F4(pObj, (u8*)pObj + 0xAC);
        }
    } else if (*(u8*)((u8*)pPlayer + 0x29) != 0) {
        fn_801C48F4(pObj, (u8*)pObj + 0x6C);
    } else {
        fn_801C48F4(pObj, (u8*)pObj + 0xAC);
    }

    pObj->pLayout->calc();
}
