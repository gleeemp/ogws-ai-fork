#include <Pack/RPSports/RPSportsCommon.h>

// Extern Functions
extern "C" void fn_8021431C(void* pObj);
extern "C" void fn_802143E8();
extern "C" void fn_8020D6E0(void* pObj, u8 arg);
extern "C" void fn_8020D0EC(void* pObj, u8 arg);
extern "C" void fn_8020BC40(void* pObj, u8 arg);
extern "C" u32 fn_8020943C(u16 arg);
extern "C" void fn_8020B634(void* pObj, u32 arg);
extern "C" void fn_802096D4(u16 arg1, int arg2, u16* pOut);
extern "C" void* lbl_804BF760;

/**
 * @brief Object operated on by this unit
 */
struct Unk8020F818 {
    u8 pad_00[0x94];  // offset 0x0, size 0x94
    RPSysLayout* pLayout; // offset 0x94, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk8020F7C0 {
    u8 pad_00[0x74];   // offset 0x0, size 0x74
    u32 field_74;      // offset 0x74, size 0x4
    u8 pad_78[0x29C];  // offset 0x78, size 0x29C
    void* field_314;   // offset 0x314, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk8020E3F8 {
    u8 field_0;        // offset 0x0, size 0x1
    u8 pad_1[3];       // offset 0x1, size 0x3
    u32 field_4;       // offset 0x4, size 0x4
    u32 field_8;       // offset 0x8, size 0x4
    u32 field_C;       // offset 0xC, size 0x4
    u8 pad_10[0x1968]; // offset 0x10, size 0x1968
    u32 field_1978;    // offset 0x1978, size 0x4
    u8 pad_197C[0x14]; // offset 0x197C, size 0x14
    u32 field_1990;    // offset 0x1990, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk8020E918 {
    u8 pad_00[0x1988]; // offset 0x0, size 0x1988
    u16 field_1988;    // offset 0x1988, size 0x2
};

/**
 * @brief Forwards to the layout draw routine
 */
extern "C" void fn_8020F81C(Unk8020F818* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Forwards to a helper with the object's mode
 */
extern "C" void fn_8020F808(Unk8020F7C0* pObj) {
    fn_8020D6E0(pObj->field_314, pObj->field_74);
}

/**
 * @brief Calls two helpers on the global instance
 */
extern "C" void fn_8020F798() {
    fn_8021431C(lbl_804BF760);
    fn_802143E8();
}

/**
 * @brief Calls two helpers on the object's sub-object
 */
extern "C" void fn_8020F7C0(Unk8020F7C0* pObj) {
    fn_8020D0EC(pObj->field_314, pObj->field_74);
    fn_8020BC40(pObj->field_314, pObj->field_74);
}

/**
 * @brief Updates the object's state value
 */
extern "C" void fn_8020E3F8(Unk8020E3F8* pObj) {
    pObj->field_1990 = 0x50;

    if (pObj->field_0 == 1) {
        pObj->field_1990 =
            (u8)fn_8020943C((u16)(pObj->field_C + (pObj->field_4 + pObj->field_8)));
    }

    fn_8020B634((void*)pObj->field_1978, pObj->field_1990);
}

/**
 * @brief Tests whether any of the three values is non-zero
 */
extern "C" bool fn_8020E918(Unk8020E918* pObj) {
    u16 value[0x40];

    fn_802096D4(pObj->field_1988, 0, value);
    int sum = value[0];

    fn_802096D4(pObj->field_1988, 1, value);
    sum += value[0];

    fn_802096D4(pObj->field_1988, 2, value);
    sum += value[0];

    return sum == 0;
}

/**
 * @brief Object with a flag byte
 */
struct Unk8020EF88Sub {
    u8 pad_00[0xB7]; // offset 0x0, size 0xB7
    u8 field_B7;     // offset 0xB7, size 0x1
};

/**
 * @brief Object operated on by this unit
 */
struct Unk8020EF88 {
    u8 pad_00[0x1914];      // offset 0x0, size 0x1914
    int field_1914;         // offset 0x1914, size 0x4
    u8 pad_1918[0x4];       // offset 0x1918, size 0x4
    void* field_191C;       // offset 0x191C, size 0x4
    u8 pad_1920[0x58];      // offset 0x1920, size 0x58
    void* field_1978;       // offset 0x1978, size 0x4
    Unk8020EF88Sub* field_197C; // offset 0x197C, size 0x4
    Unk8020EF88Sub* field_1980; // offset 0x1980, size 0x4
    Unk8020EF88Sub* field_1984; // offset 0x1984, size 0x4
};

extern "C" void fn_8020B368(void* pObj, void* pArg, int mode);

/**
 * @brief Advances the mode, flags the active sub-object and forwards
 *
 * @param pObj Object
 */
extern "C" void fn_8020EEA4(Unk8020EF88* pObj) {
    int mode = pObj->field_1914;
    mode++;
    mode %= 3;
    pObj->field_1914 = mode;

    pObj->field_197C->field_B7 &= ~1;
    pObj->field_1980->field_B7 &= ~1;
    pObj->field_1984->field_B7 &= ~1;

    switch (pObj->field_1914) {
    case 0:
        pObj->field_197C->field_B7 = (pObj->field_197C->field_B7 & 0xFE) | 1;
        break;
    case 1:
        pObj->field_1980->field_B7 = (pObj->field_1980->field_B7 & 0xFE) | 1;
        break;
    case 2:
        pObj->field_1984->field_B7 = (pObj->field_1984->field_B7 & 0xFE) | 1;
        break;
    }

    if (pObj->field_1978 != 0) {
        fn_8020B368(pObj->field_1978, pObj->field_191C, pObj->field_1914);
    }
}

/**
 * @brief Stores the sub-objects and flags one of them by mode
 */
extern "C" void fn_8020EF88(Unk8020EF88* pObj, Unk8020EF88Sub* pArg0,
                            Unk8020EF88Sub* pArg1, Unk8020EF88Sub* pArg2) {
    pObj->field_197C = pArg0;
    pObj->field_1980 = pArg1;
    pObj->field_1984 = pArg2;

    pObj->field_197C->field_B7 &= ~1;
    pObj->field_1980->field_B7 &= ~1;
    pObj->field_1984->field_B7 &= ~1;

    switch (pObj->field_1914) {
    case 0:
        pObj->field_197C->field_B7 = (pObj->field_197C->field_B7 & 0xFE) | 1;
        break;
    case 1:
        pObj->field_1980->field_B7 = (pObj->field_1980->field_B7 & 0xFE) | 1;
        break;
    case 2:
        pObj->field_1984->field_B7 = (pObj->field_1984->field_B7 & 0xFE) | 1;
        break;
    }
}

extern "C" const f32 lbl_804C22F0;
extern "C" const f32 lbl_804C22F4;
extern "C" const f32 lbl_804C2304;

/**
 * @brief Object operated on by this unit
 */
struct Unk8020E324 {
    u8 pad_00[0x1960]; // offset 0x0, size 0x1960
    f32 field_1960;    // offset 0x1960, size 0x4
    f32 field_1964;    // offset 0x1964, size 0x4
    f32 field_1968;    // offset 0x1968, size 0x4
};

/**
 * @brief Computes two values from the object's range by mode
 */
// Extern Functions
extern "C" void draw__11RPSysLayoutFv(void* pLayout);
extern "C" void fn_801CFE90(s32 arg);
extern "C" void
drawKokeshiIcon__11RPSysLayoutFP11RPGrpScreenPQ34nw4r3lyt4PaneP16RPSysKokeshiIcon8_GXColor(
    void* pScreen, void* pPane, void* pIcon, struct Unk8020F824Color color);

//! Virtual interface of the object at +0xA4
class Unk8020F824Vtbl {
public:
    virtual void v0(); // vtable +0x8
    virtual void v1(); // vtable +0xC
    virtual void v2(); // vtable +0x10
    virtual void v3(); // vtable +0x14
};

//! Four-byte material color
struct Unk8020F824Color {
    u8 r; // offset 0x0, size 0x1
    u8 g; // offset 0x1, size 0x1
    u8 b; // offset 0x2, size 0x1
    u8 a; // offset 0x3, size 0x1
};

/**
 * @brief Draws the layout and its kokeshi icon
 *
 * @param pObj Object
 */
extern "C" void fn_8020F824(u8* pObj) {
    draw__11RPSysLayoutFv(*(void**)(pObj + 0x90));
    ((Unk8020F824Vtbl*)(pObj + 0xA4))->v3();
    fn_801CFE90(*(s32*)(pObj + 0x334));

    Unk8020F824Color color;
    color.r = 0xFF;
    color.g = 0xFF;
    color.b = 0xFF;
    color.a = *(u32*)(pObj + 0x74);

    drawKokeshiIcon__11RPSysLayoutFP11RPGrpScreenPQ34nw4r3lyt4PaneP16RPSysKokeshiIcon8_GXColor(
        *(void**)(pObj + 0x8C), *(void**)(pObj + 0x40), *(void**)(pObj + 0x30C),
        color);

    *(u8*)(*(u8**)(pObj + 0x40) + 0xB4) = *(u32*)(pObj + 0x74);
}

// Extern Functions
extern "C" void calc__11RPSysLayoutFv(void* pLayout);
extern "C" void fn_8020EDBC(u8* pObj, void* pArg);
extern "C" void fn_8020DED4(void* pObj);
extern "C" void fn_801C8A08(void* pObj, u32 arg);
extern "C" void fn_801CFEA8(s32 arg);
extern "C" u8 fn_801CDE0C(void* pObj);
extern "C" void fn_80214318(void* pObj);

//! Virtual interface of the object at +0x340
class Unk8020F8B0Vtbl {
public:
    virtual void v00(); // vtable +0x08
    virtual void v01(); // vtable +0x0C
    virtual void v02(); // vtable +0x10
    virtual void v03(); // vtable +0x14
    virtual void v04(); // vtable +0x18
    virtual void v05(); // vtable +0x1C
    virtual void v06(); // vtable +0x20
    virtual void v07(); // vtable +0x24
    virtual void v08(); // vtable +0x28
    virtual void v09(); // vtable +0x2C
    virtual void v10(); // vtable +0x30
    virtual void v11(); // vtable +0x34
    virtual void v12(); // vtable +0x38
    virtual void v13(); // vtable +0x3C
    virtual void v14(); // vtable +0x40
    virtual void v15(); // vtable +0x44
    virtual void v16(); // vtable +0x48
    virtual void v17(); // vtable +0x4C
    virtual void v18(); // vtable +0x50
    virtual void v19(); // vtable +0x54
    virtual void v20(); // vtable +0x58
    virtual void v21(); // vtable +0x5C
    virtual void v22(); // vtable +0x60
    virtual void v23(); // vtable +0x64
    virtual void v24(); // vtable +0x68
    virtual void v25(); // vtable +0x6C
    virtual void v26(); // vtable +0x70
    virtual void v27(); // vtable +0x74
    virtual void v28(); // vtable +0x78
    virtual void v29(); // vtable +0x7C
    virtual void v30(); // vtable +0x80
    virtual void v31(); // vtable +0x84
    virtual void v32(); // vtable +0x88
};

/**
 * @brief Updates the layout state and its sub-objects
 *
 * @param pObj Object
 */
extern "C" void fn_8020F8B0(u8* pObj) {
    calc__11RPSysLayoutFv(*(void**)(pObj + 0x90));
    calc__11RPSysLayoutFv(*(void**)(pObj + 0x94));
    fn_8020EDBC((u8*)*(void**)(pObj + 0x314), *(void**)(pObj + 0x90));
    fn_8020DED4(*(void**)(pObj + 0x314));

    u32 value = *(u32*)(pObj + 0x78);
    if (value != 0) {
        fn_801C8A08(pObj + 0xA4, value);
    }

    ((Unk8020F824Vtbl*)(pObj + 0xA4))->v2();

    fn_801CFEA8(*(s32*)(pObj + 0x334));
    *(u32*)(pObj + 0x74) = fn_801CDE0C(*(void**)(pObj + 0x338));

    ((Unk8020F8B0Vtbl*)*(u32*)(pObj + 0x340))->v32();
    ((Unk8020F8B0Vtbl*)*(u32*)(pObj + 0x33C))->v32();

    fn_80214318(lbl_804BF760);
}
