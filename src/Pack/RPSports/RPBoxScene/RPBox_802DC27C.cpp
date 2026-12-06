#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_802E5ABC(void* pObj);

/**
 * @brief Object of the functions of this unit
 */
struct Unk802DC27C {
    u8 pad00[0xBC];   // at 0x00
    void* unkBC;      // at 0xBC
};

/**
 * @brief Forwards the object held at offset 0xBC to fn_802E5ABC
 *
 * @param pObj Object to forward
 */
extern "C" void fn_802DC510(Unk802DC27C* pObj) {
    fn_802E5ABC(pObj->unkBC);
}

/**
 * @brief Object with a vtable after a data prefix
 */
struct Unk802DC458Base {
    u8 pad_00[0x144];  // at 0x0
};

/**
 * @brief Object of the boxing scene with a virtual method at 0x28
 */
class Unk802DC458Child : public Unk802DC458Base {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24(f32 value); // at 0x24
    virtual void v28(); // at 0x28
    virtual void v2C(); // at 0x2C
    virtual void v30(); // at 0x30
};

/**
 * @brief Holder of the boxing scene objects
 */
struct Unk802DC458Obj {
    u8 pad_00[0xE0];               // at 0x0
    Unk802DC458Child* field_E0;    // at 0xE0
    Unk802DC458Child* field_E4;    // at 0xE4
    Unk802DC458Child* field_E8[2]; // at 0xE8
    Unk802DC458Child* field_F0[2]; // at 0xF0
};

/**
 * @brief Resets the boxing scene objects
 *
 * @param pObj Holder of the objects
 */
extern "C" void fn_802DC458(Unk802DC458Obj* pObj) {
    for (int i = 0; i < 2; i++) {
        pObj->field_E8[i]->v28();
    }
    for (int i = 0; i < 2; i++) {
        pObj->field_F0[i]->v28();
    }

    pObj->field_E4->v28();
    pObj->field_E0->v28();
}

// Extern Functions
extern "C" int fn_802D98BC(void* pObj, int arg);
extern "C" void fn_80302C38(void* pObj);
extern "C" void fn_803053C8(void* p1, void* p2, void* p3, void* p4, int p5);
extern "C" void PSMTXMultVec(const void* m, const void* src, void* dst);
extern "C" void fn_802DA574(void* pObj);

// Extern Data
extern f32 lbl_8038FBFC[3];
extern const f32 lbl_804C4E10;

/**
 * @brief Object referenced by the scene object at 0xD0
 */
struct Unk802DC27CD0 {
    s32 field_00;   // at 0x00
    u8 pad04[0xC];  // at 0x04
    f32 field_10;   // at 0x10
    u8 pad14[0x38]; // at 0x14
    u8 field_4C;    // at 0x4C
};

/**
 * @brief Scene object driven by this unit
 */
struct Unk802DC27CObj {
    u8 pad00[0xC4];                 // at 0x00
    void* field_C4;                 // at 0xC4
    u8 padC8[0x8];                  // at 0xC8
    Unk802DC27CD0* field_D0;        // at 0xD0
    u8 padD4[0xC];                  // at 0xD4
    Unk802DC458Child* field_E0;     // at 0xE0
    Unk802DC458Child* field_E4;     // at 0xE4
    Unk802DC458Child* field_E8[2];  // at 0xE8
    Unk802DC458Child* field_F0[2];  // at 0xF0
    u8 padF8[0x4];                  // at 0xF8
    void* field_FC;                 // at 0xFC
    u8 pad100[0x2E2];               // at 0x100
    u8 field_3E2;                   // at 0x3E2
};

/**
 * @brief Updates the scene object of this unit
 *
 * @param pObj Scene object
 */
extern "C" void fn_802DC27C(Unk802DC27CObj* pObj) {
    u8 b = fn_802D98BC(pObj, 5);
    pObj->field_D0->field_4C = b;

    if (pObj->field_FC != 0) {
        f32 vec[3];
        PSMTXMultVec((u8*)pObj->field_E0 + 0x108, lbl_8038FBFC, vec);
        fn_803053C8(pObj->field_D0, vec, (u8*)pObj + 0x11C,
                    (u8*)pObj + 0x14C, fn_802D98BC(pObj->field_FC, 0xE));

        int r4 = 0;
        if (pObj->field_D0->field_00 == 3 && pObj->field_D0->field_10 == lbl_804C4E10) {
            r4 = 1;
        }
        pObj->field_3E2 = (pObj->field_3E2 | r4) != 0;
    }

    fn_802DA574(pObj);
    fn_80302C38(pObj->field_C4);

    for (int i = 0; i < 2; i++) {
        pObj->field_E8[i]->v30();
    }
    pObj->field_E4->v30();
    pObj->field_E0->v30();
    for (int i = 0; i < 2; i++) {
        pObj->field_F0[i]->v30();
    }

    for (int i = 0; i < 2; i++) {
        pObj->field_E8[i]->v2C();
    }
    pObj->field_E4->v2C();
    pObj->field_E0->v2C();
    for (int i = 0; i < 2; i++) {
        pObj->field_F0[i]->v2C();
    }
}

// Extern Functions
extern "C" void fn_802CF94C(void* pObj);
extern "C" void fn_802E4BDC(void* pObj);
extern "C" void fn_80306B30(void* pObj, int index, int value);

// Extern Data
extern void* lbl_804BF958;
extern const f32 lbl_804BE8D0;

/**
 * @brief Inner object of lbl_804BF958
 */
struct Unk802DC864MgrInner {
    u8 pad00[0x1C];  // at 0x00
    s32 field_1C;    // at 0x1C
};

/**
 * @brief Object pointed at by lbl_804BF958
 */
struct Unk802DC864Mgr {
    u8 pad00[0xB0];                    // at 0x00
    Unk802DC864MgrInner* field_B0;    // at 0xB0
};

/**
 * @brief Object with a vtable after a data prefix, with extra fields
 */
class Unk802DC864Child : public Unk802DC458Child {
public:
    u8 pad_148[0x390];  // at 0x148
    s32 field_4D8;      // at 0x4D8
};

/**
 * @brief Scene object handled by fn_802DC864
 */
struct Unk802DC864Obj {
    u8 pad00[0xB8];                 // at 0x00
    void* field_B8;                 // at 0xB8
    u8 padBC[0x20];                 // at 0xBC
    void* field_DC;                 // at 0xDC
    Unk802DC864Child* field_E0;     // at 0xE0
    Unk802DC864Child* field_E4;     // at 0xE4
    Unk802DC864Child* field_E8[2];  // at 0xE8
    Unk802DC864Child* field_F0[2];  // at 0xF0
    void* field_F8;                 // at 0xF8
    u8 padFC[0x2CC];                // at 0xFC
    s32 field_3C8;                 // at 0x3C8
    u8 pad3CC[0x16];                // at 0x3CC
    u8 field_3E2;                  // at 0x3E2
};

/**
 * @brief Resets the scene objects of this unit
 *
 * @param pObj Scene object
 */
extern "C" void fn_802DC864(Unk802DC864Obj* pObj) {
    if (((Unk802DC864Mgr*)lbl_804BF958)->field_B0->field_1C == 1) {
        return;
    }

    fn_802CF94C(pObj->field_F8);
    fn_802E4BDC(pObj->field_B8);

    pObj->field_E4->v1C();
    for (int i = 0; i < 2; i++) {
        if (pObj->field_E8[i]->field_4D8 == 2) {
            fn_80306B30(pObj->field_DC, i, pObj->field_3C8++);
        }
        pObj->field_E8[i]->v1C();
    }
    pObj->field_E0->v1C();
    for (int i = 0; i < 2; i++) {
        pObj->field_F0[i]->v1C();
    }

    f32 f = -lbl_804BE8D0;
    for (int i = 0; i < 2; i++) {
        pObj->field_E8[i]->v24(f);
    }
    for (int i = 0; i < 2; i++) {
        pObj->field_F0[i]->v24(f);
    }
    pObj->field_E4->v24(f);
    pObj->field_E0->v24(f);

    pObj->field_3E2 = 0;
}
