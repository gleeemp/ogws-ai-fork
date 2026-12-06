#include <Pack/types_pack.h>

// Extern Functions
extern "C" void __dl__FPv(void* pBlock);
extern "C" s32* __nw__FUl(u32 size);
extern "C" void fn_801BC2B8(void* pObj, void* pData);
extern "C" void* fn_801C15D4(void* pResMgr, const char* pName, u32 archive);
extern "C" void fn_801C48F4(void* pObj, void* pArg);
extern "C" void fn_80271564(void* pObj, f32 arg);
extern "C" void fn_80274A18(void* pObj);

// Extern Data
extern void* lbl_804BF698;
extern void* lbl_804BF730;
extern const f32 lbl_804C3724;
extern const f32 lbl_804C37DC;
extern const f32 lbl_804C37E0;
extern const f32 lbl_804C37E4;
extern "C" char lbl_803980A8[];
extern "C" char lbl_8039808C[];
extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);
extern "C" void SinCosFIdx__Q24nw4r4mathFPfPff(f32* pSin, f32* pCos, f32 idx);
extern const f32 lbl_804C37D8;
extern const f32 lbl_804C37E8;
extern const f32 lbl_804C3800;
extern const f32 lbl_804C3804;
extern const f32 lbl_804C3808;
extern u8 lbl_803C5FB8[];
extern u8 lbl_803C6080[];
extern u8 lbl_803C6090[];
extern u8 lbl_803C60A8[];

/**
 * @brief Object with the fields set by the scene initialization functions
 */
struct Unk8026D800 {
    char pad0[0x18];  // at 0x0
    f32 unk18;        // at 0x18
    s32 unk1C;        // at 0x1C
    s32 unk20;        // at 0x20
    char pad24[0x8];  // at 0x24
    s32 unk2C;        // at 0x2C
    s32 unk30;        // at 0x30
    char pad34[0x4];  // at 0x34
    s32 unk38;        // at 0x38
    u8 unk3C;         // at 0x3C
    u8 unk3D;         // at 0x3D
    char pad3E[0x2];  // at 0x3E
    f32 unk40;        // at 0x40
};

/**
 * @brief Initializes the object's state fields
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_8026D800(Unk8026D800* pObj) {
    f32 zero = lbl_804C3724;

    pObj->unk1C = 0;
    pObj->unk18 = zero;
    pObj->unk20 = 1;
    pObj->unk40 = zero;
    pObj->unk2C = 1;
    pObj->unk3C = 0;
    pObj->unk3D = 0;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_8026D82C() {}

/**
 * @brief Sets the object's state index
 *
 * @param pObj Object to update
 * @param state New state index
 */
extern "C" void fn_8026DFA0(Unk8026D800* pObj, s32 state) {
    pObj->unk38 = state;
    pObj->unk2C = 0;
}

/**
 * @brief Initializes the object's state fields
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_8026E020(Unk8026D800* pObj) {
    f32 zero = lbl_804C3724;

    pObj->unk1C = 0;
    pObj->unk18 = zero;
    pObj->unk20 = 1;
    pObj->unk40 = zero;
    pObj->unk2C = 1;
    pObj->unk3C = 0;
    pObj->unk3D = 0;
}

/**
 * @brief Initializes the object's state fields
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_8026E04C(Unk8026D800* pObj) {
    f32 zero = lbl_804C3724;

    pObj->unk1C = 0;
    pObj->unk18 = zero;
    pObj->unk20 = 1;
    pObj->unk40 = zero;
    pObj->unk2C = 0;
    pObj->unk30 = 0;
    pObj->unk38 = 0;
    pObj->unk3C = 0;
    pObj->unk3D = 0;
}

/**
 * @brief Object holding two floats compared by fn_8026E8D4
 */
struct Unk8026E8D4 {
    char pad0[0x10]; // at 0x0
    f32 unk10;       // at 0x10
    f32 unk14;       // at 0x14
};

/**
 * @brief Tests whether the object's two floats are equal
 *
 * @param pObj Object to test
 * @return Whether the floats are equal
 */
extern "C" s32 fn_8026E8D4(Unk8026E8D4* pObj) {
    return pObj->unk10 == pObj->unk14;
}

/**
 * @brief Returns zero
 */
extern "C" s32 fn_8026E0C0() {
    return 0;
}

/**
 * @brief Returns the float constant
 */
extern "C" f32 fn_8026E0C8() {
    return lbl_804C3724;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_8026E0D0() {}

/**
 * @brief Returns one
 */
extern "C" s32 fn_8026E0D4() {
    return 1;
}

/**
 * @brief Object holding a pointer and the field read from it
 */
struct Unk8026EC4CArg {
    char pad0[0x2C];  // at 0x0
    s32 unk2C;        // at 0x2C
};

/**
 * @brief Object storing a pointer and its field
 */
struct Unk8026EC4C {
    void* unk0;  // at 0x0
    void* unk4;  // at 0x4
    s32 unk8;    // at 0x8
};

/**
 * @brief Stores the pointer and its field 0x2C
 *
 * @param pObj Object to update
 * @param pOther Object to read
 */
extern "C" void fn_8026EC4C(Unk8026EC4C* pObj, Unk8026EC4CArg* pOther) {
    pObj->unk4 = pOther;
    pObj->unk8 = pOther->unk2C;
}

/**
 * @brief Object whose first word points at a table
 */
struct Unk8026E8BC {
    void** unk0;  // at 0x0
    void* unk4;   // at 0x4
};

/**
 * @brief Sets the object's table and clears its field at 0x4
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_8026E8BC(Unk8026E8BC* pObj) {
    pObj->unk4 = NULL;
    pObj->unk0 = (void**)lbl_803C6090;
}

/**
 * @brief Object whose state fields are reset by fn_8026EF30
 */
struct Unk8026EF30 {
    char pad0[0xF8];  // at 0x0
    f32 unkF8;        // at 0xF8
    s32 unkFC;        // at 0xFC
    char pad100[0x10C];
    void* unk20C;     // at 0x20C
};

/**
 * @brief Resets the object's timer fields
 *
 * @param pObj Object to reset
 */
extern "C" void fn_8026EF30(Unk8026EF30* pObj) {
    f32 zero = lbl_804C3808;

    pObj->unkFC = 0;
    pObj->unkF8 = zero;
    fn_80274A18(pObj->unk20C);
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_8026DAD8(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            __dl__FPv(pObj);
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
extern "C" void* fn_8026E080(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            __dl__FPv(pObj);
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
extern "C" void* fn_8026E544(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            __dl__FPv(pObj);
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
extern "C" void* fn_8026E87C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            __dl__FPv(pObj);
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
extern "C" void* fn_8026EC5C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Updates the object's member of the global object
 *
 * @param pObj Object to update
 * @param pName Resource name
 */
extern "C" void fn_8026E7F8(Unk8026E8BC* pObj, const char* pName) {
    fn_801BC2B8(pObj->unk4, fn_801C15D4(lbl_804BF698, pName, 2));
}

/**
 * @brief Allocates and clears the object's member
 *
 * @param pObj Object to update
 */
extern "C" void fn_8026E838(Unk8026E8BC* pObj) {
    s32* pNew = __nw__FUl(0x40);
    if (pNew != NULL) {
        *pNew = 0;
    }
    pObj->unk4 = pNew;
}

/**
 * @brief Object initialized by fn_8026EC9C
 */
struct Unk8026EC9C {
    void** unk0;  // at 0x0
    void* unk4;   // at 0x4
    s32 unk8;     // at 0x8
    f32 unkC;     // at 0xC
    f32 unk10;    // at 0x10
    f32 unk14;    // at 0x14
};

/**
 * @brief Initializes the object's fields
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_8026EC9C(Unk8026EC9C* pObj) {
    pObj->unk4 = NULL;
    pObj->unk0 = (void**)lbl_803C60A8;
    pObj->unk8 = 0;
    pObj->unkC = lbl_804C3800;
    pObj->unk10 = lbl_804C3804;
    pObj->unk14 = lbl_804C3804;
}

/**
 * @brief Object initialized by fn_8026E5E0
 */
struct Unk8026E5E0 {
    void** unk0;     // at 0x0
    char pad4[0x4];  // at 0x4
    f32 unk8;        // at 0x8
    f32 unkC;        // at 0xC
    f32 unk10;       // at 0x10
    f32 unk14;       // at 0x14
    f32 unk18;       // at 0x18
    f32 unk1C;       // at 0x1C
    f32 unk20;       // at 0x20
    f32 unk24;       // at 0x24
    f32 unk28;       // at 0x28
    f32 unk2C;       // at 0x2C
    s32 unk30;       // at 0x30
    s32 unk34;       // at 0x34
};

/**
 * @brief Initializes the object's fields
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_8026E5E0(Unk8026E5E0* pObj) {
    pObj->unk30 = 0;
    pObj->unk0 = (void**)lbl_803C6080;
    pObj->unk34 = 0;
    pObj->unk10 = lbl_804C37D8;
    pObj->unkC = lbl_804C37D8;
    pObj->unk8 = lbl_804C37D8;
    pObj->unk20 = lbl_804C37E8;
    pObj->unk24 = lbl_804C37D8;
    pObj->unk28 = lbl_804C37E8;
    pObj->unk14 = lbl_804C37D8;
    pObj->unk18 = lbl_804C37E8;
    pObj->unk1C = lbl_804C37D8;
    pObj->unk2C = lbl_804C37E8;
}

/**
 * @brief Object with a virtual table after a 0x28-byte base
 */
struct RPSportsPad28 {
    u8 mPad[0x28]; // at 0x0
};

/**
 * @brief Dummy object used to read virtual function tables like the original
 */
struct RPSportsVObj28 {
    RPSportsPad28 mBase;

    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10(f32 arg);
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33(f32 arg);
};

/**
 * @brief Updates the effect object with the current speed
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F658(u8* pObj) {
    f32 speed = *(f32*)(pObj + 0xF0);
    fn_80271564(pObj, speed);
    ((RPSportsVObj28*)*(void**)(pObj + 0x11C))->v10(*(f32*)(pObj + 0xF0));
    fn_801C48F4(pObj, pObj + 0x164);
}

/**
 * @brief Updates the effect object and resets its region when it finished
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F528(u8* pObj) {
    ((RPSportsVObj28*)pObj)->v33(*(f32*)(pObj + 0xF0));
    if (*(u8*)(*(u32*)(pObj + 0x11C) + 0x485) != 0) {
        fn_801C48F4(pObj, pObj + 0x184);
    }
}

/**
 * @brief Polymorphic part of the object at 0x4, its vtable pointer sits at 0x44
 */
struct Unk8026EC18VtBase {
    char pad0[0x44]; // at 0x0
};

struct Unk8026EC18Vt : public Unk8026EC18VtBase {
    virtual s32 v00();
    virtual s32 v01();
    virtual s32 v02();
    virtual s32 v03();
    virtual s32 v04();
    virtual s32 v05();
    virtual s32 v06();
    virtual s32 v07();
    virtual s32 v08();
    virtual s32 v09();
    virtual s32 v10();
    virtual s32 v11();
    virtual s32 v12();
    virtual s32 v13();
    virtual s32 v14();
    virtual s32 v15();
    virtual s32 v16();
    virtual s32 v17();
    virtual s32 v18();
    virtual s32 v19();
    virtual s32 v20();
};

/**
 * @brief Wrapper holding the object at offset 0x4
 */
struct Unk8026EC18 {
    char pad0[0x4];         // at 0x0
    Unk8026EC18Vt* unk4;    // at 0x4
};

/**
 * @brief Calls the function at offset 0x58 of the table
 *
 * @param pObj Wrapper object
 * @return Function result, truncated to 16 bits
 */
extern "C" u16 fn_8026EC18(Unk8026EC18* pObj) {
    return pObj->unk4->v20();
}

/**
 * @brief Object constructed by fn_8026E584
 */
struct Unk8026E584 {
    void** unk0; // at 0x0
    void* unk4;  // at 0x4
    f32 unk8;    // at 0x8
    f32 unkC;    // at 0xC
    f32 unk10;   // at 0x10
    f32 unk14;   // at 0x14
    f32 unk18;   // at 0x18
    f32 unk1C;   // at 0x1C
    f32 unk20;   // at 0x20
    f32 unk24;   // at 0x24
    f32 unk28;   // at 0x28
    f32 unk2C;   // at 0x2C
};

/**
 * @brief Constructs the object from two vectors and a scalar
 *
 * @param pObj Object to construct
 * @param pArg Object stored at 0x4
 * @param pVec0 First vector
 * @param pVec1 Second vector
 * @param scale Scalar stored at 0x2C
 */
extern "C" void fn_8026E584(Unk8026E584* pObj, void* pArg, const f32* pVec0,
                            const f32* pVec1, f32 scale) {
    pObj->unk0 = (void**)lbl_803C6080;
    pObj->unk4 = pArg;
    pObj->unk8 = pVec0[0];
    pObj->unkC = pVec0[1];
    pObj->unk10 = pVec0[2];
    pObj->unk20 = pVec1[0];
    pObj->unk24 = pVec1[1];
    pObj->unk28 = pVec1[2];
    pObj->unk2C = scale;
    pObj->unk14 = lbl_804C37D8;
    pObj->unk18 = lbl_804C37E8;
    pObj->unk1C = lbl_804C37D8;
}

/**
 * @brief Object constructed by fn_8026DB18
 */
struct Unk8026DB18 {
    void** unk0;   // at 0x0
    s32 unk4;      // at 0x4
    s32 unk8;      // at 0x8
    s32 unkC;      // at 0xC
    s32 unk10;     // at 0x10
    s32 unk14;     // at 0x14
    f32 unk18;     // at 0x18
    s32 unk1C;     // at 0x1C
    s32 unk20;     // at 0x20
    u8 unk24;      // at 0x24
    u8 unk25;      // at 0x25
    u8 unk26;      // at 0x26
    u8 pad27;      // at 0x27
    f32 unk28;     // at 0x28
    s32 unk2C;     // at 0x2C
    s32 unk30;     // at 0x30
    s32 unk34;     // at 0x34
    s32 unk38;     // at 0x38
    u8 unk3C;      // at 0x3C
    u8 unk3D;      // at 0x3D
    u8 pad3E[0x2]; // at 0x3E
    f32 unk40;     // at 0x40
    void* unk44;   // at 0x44
    s32 unk48;     // at 0x48
    u8 unk4C;      // at 0x4C
};

/**
 * @brief Constructs the object and stores the argument
 *
 * @param pObj Object to construct
 * @param pArg Argument stored at 0x44
 */
extern "C" void fn_8026DB18(Unk8026DB18* pObj, void* pArg) {
    f32 zero = lbl_804C3724;

    pObj->unk4 = 0;
    pObj->unk8 = 0;
    pObj->unkC = 0;
    pObj->unk10 = 0;
    pObj->unk14 = 0;
    pObj->unk18 = zero;
    pObj->unk1C = 0;
    pObj->unk20 = 1;
    pObj->unk24 = 0;
    pObj->unk25 = 0;
    pObj->unk26 = 0;
    pObj->unk28 = zero;
    pObj->unk2C = 0;
    pObj->unk30 = 0;
    pObj->unk34 = 0;
    pObj->unk38 = 0;
    pObj->unk3C = 0;
    pObj->unk3D = 0;
    pObj->unk40 = zero;
    pObj->unk0 = (void**)lbl_803C5FB8;
    pObj->unk44 = pArg;
    pObj->unk48 = 0;
    pObj->unk4C = 0;
}

/**
 * @brief Object read by fn_8026DFB0
 */
struct Unk8026DFB0Arg {
    u8 pad_00[0x34]; // at 0x0
    s32 field_0x34;  // at 0x34
    s32 field_0x38;  // at 0x38
    u8 pad_3C[0xF5 - 0x3C];
    u8 field_0xF5; // at 0xF5
};

/**
 * @brief Object written by fn_8026DFB0
 */
struct Unk8026DFB0 {
    u8 pad_00[0x8]; // at 0x0
    void* unk8;     // at 0x8
    u8 pad_0C[0x19];
    u8 unk25; // at 0x25
    u8 unk26; // at 0x26
};

extern "C" void* fn_801F8E7C(void* pObj, s32 arg);
extern "C" s32 fn_801F8DB4();

/**
 * @brief Copies the argument's state into the object
 *
 * @param pObj Object to update
 * @param pArg Object to read
 */
extern "C" void fn_8026DFB0(Unk8026DFB0* pObj, Unk8026DFB0Arg* pArg) {
    pObj->unk8 = pArg;
    pObj->unk25 = pArg->field_0xF5;
    if (pArg->field_0x34 == 1) {
        fn_801F8E7C(*(void**)((u8*)lbl_804BF730 + 0x90), pArg->field_0x38);
        if (fn_801F8DB4() == 0) {
            pObj->unk26 = 0;
        } else {
            pObj->unk26 = 1;
        }
    }
}

/**
 * @brief Object advanced by fn_8026EB8C
 */
/**
 * @brief Polymorphic target at offset 0x8, its vtable pointer sits at 0x68
 */
struct Unk8026EB8CVtBase {
    u8 pad_00[0x68]; // at 0x0
};

struct Unk8026EB8CVt : public Unk8026EB8CVtBase {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21(int arg, u16 n, f32 f);
};

struct Unk8026EB8C {
    u8 pad_00[0x8];      // at 0x0
    Unk8026EB8CVt* unk8; // at 0x8
    f32 unkC;            // at 0xC
    f32 unk10;           // at 0x10
    f32 unk14;           // at 0x14
};

/**
 * @brief Advances the object's timer and forwards the delta
 *
 * @param pObj Object to advance
 * @param f Scale
 */
extern "C" void fn_8026EB8C(Unk8026EB8C* pObj, f32 f) {
    f32 d = pObj->unkC * f;
    s16 n = *(s16*)((u8*)pObj->unk8 + 0x12);

    if (n >= 0) {
        pObj->unk8->v21(0, (u16)n, d);
    }

    pObj->unk10 += d;
    if (pObj->unk10 > pObj->unk14) {
        pObj->unk10 = pObj->unk14;
    }
}

/**
 * @brief Object updated by fn_8026EA24
 */
struct Unk8026EA24VtBase {
    u8 pad_00[0x68]; // at 0x0
};

struct Unk8026EA24Vt : public Unk8026EA24VtBase {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12(s32 arg, void* pArg);
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual u32 v17(s32 arg, void* pArg);
};

struct Unk8026EA24 {
    u8 pad_00[0x8]; // at 0x0
    u8* unk8;       // at 0x8
    u8 pad_0C[0x4]; // at 0xC
    f32 unk10;      // at 0x10
    f32 unk14;      // at 0x14
};

/**
 * @brief Calls two table entries and stores the results
 *
 * @param pObj Object to update
 * @param pArg Argument passed to the table entries
 * @param f Value stored at 0x10
 */
extern "C" void fn_8026EA24(Unk8026EA24* pObj, void* pArg, f32 arg2, f32 f) {
    (void)arg2;
    ((Unk8026EA24Vt*)pObj->unk8)->v12(0, pArg);
    pObj->unk10 = f;
    u32 r = ((Unk8026EA24Vt*)pObj->unk8)->v17(0, pArg);
    pObj->unk14 = (f32)r;
}

// Data used by the scene update functions below
extern const f32 lbl_804C380C;
extern const f32 lbl_804C3810;
extern const f32 lbl_804C3814;
extern "C" const f32 lbl_804C3820 = 0.4f;
extern const f32 lbl_804C3824;
extern const f32 lbl_804C3828;
extern const f32 lbl_804C382C;
extern const f32 lbl_804C3830;
extern const f32 lbl_804C3834;
extern const f32 lbl_804BE2F8;
extern const f32 lbl_804BE2FC;
extern "C" const f32 lbl_804BE300 = 30.0f;
extern const f32 lbl_804BE304;
extern s32 lbl_804BE2F0;
extern s32 lbl_804BE2F4;

// Functions called by the scene update functions below
extern "C" void fn_801F8750(void* pObj);
extern "C" void fn_80270FE0(void* pObj, s32 arg);
extern "C" void fn_80271010(void* pObj, s32 arg);
extern "C" s32 fn_80271C58(void* pObj);
extern "C" void fn_80270A70(void* p1, void* p2, void* p3, void* p4);
extern "C" s32 fn_80273E2C(void* pObj);
extern "C" void fn_80274A58(void* pObj, s32 arg);
extern "C" void fn_80278AF4(void* pObj, s32 arg);
extern "C" void fn_8027524C(void* pObj);

/**
 * @brief Inner object used by the scene update functions
 */
struct Unk8026F108 {
    u8 pad_00[0x20D]; // at 0x0
    u8 unk20D;       // at 0x20D
    u8 pad_20E[0x62];
    s32 unk270;      // at 0x270
};

/**
 * @brief Sub-objects used by the scene update functions
 */
struct Unk8026F118 {
    u8 pad_00[0x188]; // at 0x0
    s32 unk188;      // at 0x188
};

struct Unk8026F120 {
    u8 pad_00[0xF5]; // at 0x0
    u8 unkF5;        // at 0xF5
};

class Unk8026F128 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();

    u32 pad_04; // at 0x4
    void* unk8; // at 0x8
};

struct Unk8026F130 {
    u8 pad_00[0x14]; // at 0x0
    void* unk14;     // at 0x14
};

/**
 * @brief Table of functions called through offset 0x28
 */

/**
 * @brief Table of functions called through offset 0x28
 */
typedef void (*Unk8026F28Fn)(void*, f32);

struct Unk8026F28 {
    u8 pad_00[0x8C];           // at 0x0
    void (*unk8C)(void*, f32); // at 0x8C
};


/**
 * @brief Object updated by the scene update functions
 */
/**
 * @brief Polymorphic part of the scene object, its vtable pointer sits at 0x28
 */
struct Unk8026F000VtBase {
    u8 pad_00[0x28]; // at 0x0
};

struct Unk8026F000Vt : public Unk8026F000VtBase {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33(f32 f);
};

/**
 * @brief One-argument form of the same table
 */
struct Unk8026F000VtArgBase {
    u8 pad_00[0x28]; // at 0x0
};

struct Unk8026F000VtArg : public Unk8026F000VtArgBase {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33(void* pArg, f32 f);
};

struct Unk8026F000 {
    u8 pad_00[0x28];     // at 0x0
    void** unk28;        // at 0x28
    u8 pad_2C[0xC0];
    void* unkEC;         // at 0xEC
    f32 unkF0;           // at 0xF0
    u8 pad_F4[0x4];
    f32 unkF8;           // at 0xF8
    s32 unkFC;           // at 0xFC
    void** unk100;       // at 0x100
    void* unk104;        // at 0x104
    Unk8026F108* unk108; // at 0x108
    u8 pad_10C[0xC];
    void* unk118;        // at 0x118
    u8 pad_11C[0x4];
    void* unk120;        // at 0x120
    u8 pad_124[0x4];
    void* unk128;        // at 0x128
    u8 pad_12C[0x4];
    void* unk130;        // at 0x130
    u8 pad_134[0xD0];
    void* unk204;        // at 0x204
    s32 unk208;          // at 0x208
    void* unk20C;        // at 0x20C
    u8 pad_210[0xC];
    s32 unk21C;          // at 0x21C
    s32 unk220;          // at 0x220
    s32 unk224;          // at 0x224
    s32 unk228;          // at 0x228
    s32 unk22C;          // at 0x22C
    f32 unk230;          // at 0x230
};

/**
 * @brief Resets the effect object and updates its state
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026EFE0(Unk8026F000* pObj) {
    void** pEffect = pObj->unk100;
    void* pTarget = *pEffect;

    pObj->unkF8 = lbl_804BE300;
    fn_80278AF4(pObj->unk108, 3);
    fn_8027524C(pObj->unk204);
    *(f32*)((u8*)pTarget + 0x58) = lbl_804C3820;
}

/**
 * @brief Resets the effect object's timer
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F38C(Unk8026F000* pObj) {
    void** pEffect = pObj->unk100;
    void* pTarget = *pEffect;

    pObj->unkF8 = lbl_804C3808;
    *(f32*)((u8*)pTarget + 0x58) = lbl_804C3834;
    pObj->unk108->unk270 = (s32)pObj->unk128;
    fn_80278AF4(pObj->unk108, 5);
}

/**
 * @brief Advances the scene timer and dispatches on its state
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026EF48(Unk8026F000* pObj) {
    f32 f = pObj->unkF0;

    ((Unk8026F000Vt*)pObj)->v33(f);

    pObj->unkF8 -= pObj->unkF0;
    if (pObj->unkF8 < lbl_804C3808) {
        pObj->unkF8 = lbl_804C3808;
        if (pObj->unk220 >= ((pObj->unk21C == 0) ? lbl_804BE2F0 : lbl_804BE2F4)) {
            fn_801C48F4(pObj, (u8*)pObj + 0xAC);
        } else {
            fn_801C48F4(pObj, (u8*)pObj + 0x164);
        }
    }
}

/**
 * @brief Advances the scene timer and recycles the effect
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F03C(Unk8026F000* pObj) {
    f32 f = pObj->unkF0;

    ((Unk8026F000Vt*)pObj)->v33(f);

    pObj->unkF8 -= pObj->unkF0;
    if (pObj->unkF8 < lbl_804C3808) {
        pObj->unkF8 = lbl_804C3808;
        if (fn_80273E2C(pObj->unk104) == 0) {
            fn_801C48F4(pObj, (u8*)pObj + 0x1E4);
        }
    }
}

/**
 * @brief Advances the object's counter and updates its state
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F4A8(Unk8026F000* pObj) {
    pObj->unk220 += 1;
    s32 limit = (pObj->unk21C == 0) ? lbl_804BE2F0 : lbl_804BE2F4;

    fn_80274A58(pObj->unk20C, limit - pObj->unk220);
    if (fn_80271C58(pObj) != 0) {
        fn_80270A70(pObj->unkEC, pObj->unk120, pObj->unk128, pObj->unk130);
    }
}

/**
 * @brief Advances the object's state machine
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026EE48(Unk8026F000* pObj) {
    f32 f = pObj->unkF0;

    ((Unk8026F000Vt*)pObj)->v33(f);
    pObj->unkF8 += f;
    switch (pObj->unkFC) {
    case 0:
        if (pObj->unkF8 > lbl_804BE2F8) {
            fn_801F8750(*(void**)((u8*)lbl_804BF730 + 0x70));
            fn_80270FE0(pObj, 5);
            *(u8*)((u8*)*(void**)pObj->unk100 + 0x5C) = 0;
            pObj->unkF8 = lbl_804C3808;
            pObj->unkFC++;
        }
        break;
    case 1:
        if (pObj->unkF8 > lbl_804BE2FC) {
            fn_80271010(pObj, 1);
            fn_801C48F4(pObj, (u8*)pObj + 0xCC);
        }
        break;
    }
}

/**
 * @brief Two-float and three-float temporaries
 */
struct FVec2 {
    f32 x; // at 0x0
    f32 y; // at 0x4
};

struct FVec3 {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

// Functions called by the scene update functions below
extern "C" void fn_801BF1CC(void* pOut, void* pIn, void* pMtx);
extern "C" f32 fn_8020634C(f32 x);
extern "C" void fn_80253470(void* pObj);
extern "C" void fn_80253DBC(void* pObj, s32 arg);
extern "C" void fn_80254AD0(void* pOut, void* pIn);
extern "C" void fn_8025749C(void* pOut, void* pIn);
extern "C" void fn_802685A4(void* pOut, void* pIn);
extern "C" void fn_8026884C(void* pObj);
extern "C" void fn_8026C834(void* pObj, u8 arg, s32 count);
extern "C" f32 fn_80271900(void* pObj);
extern "C" void fn_8027192C(void* pObj, void* p2, void* p3);
extern "C" void fn_80271994(void* pObj, s32 p2, void* p3, s32 p4);
extern "C" s32 fn_80270F40(void* pObj, void* pArg);
extern "C" void fn_80270F58(void* pObj, s32 arg);
extern "C" void fn_802718EC(void* pObj, void* p2);
extern "C" void fn_80273F24(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_80274A24(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_8027529C(void* pObj, s32 arg);
extern "C" void fn_802710CC(void* pObj, s32 arg);
extern "C" void fn_80271170(void* pObj, s32 arg);
extern "C" f32 PSVECMag(const void* pVec);

/**
 * @brief Updates the object's animation and dispatches its state
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F2B4(Unk8026F000* pObj) {
    s32 flags;
    Unk8026F128* p128;
    FVec3 vec;

    p128 = (Unk8026F128*)pObj->unk128;
    fn_80254AD0(&vec, p128->unk8);

    flags = ((Unk8026F118*)pObj->unk118)->unk188;
    void* p118 = pObj->unk118;
    ((Unk8026F000VtArg*)pObj)->v33(p118, pObj->unkF0);

    pObj->unkF8 += pObj->unkF0;
    if ((flags & 0x3C04) != 0) {
        fn_801C48F4(pObj, (u8*)pObj + 0x1C4);
    } else if (fn_80270F40(pObj, &vec) != 0 || pObj->unkF8 > lbl_804C3830) {
        pObj->unkF8 = lbl_804C3808;
        fn_801C48F4(pObj, (u8*)pObj + 0x1C4);
    }

    fn_8027192C(pObj, pObj->unk204, p128);
}

/**
 * @brief Starts the object's effect and advances its counter
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F580(Unk8026F000* pObj) {
    Unk8026F130* p130 = (Unk8026F130*)pObj->unk130;
    Unk8026F128* p128 = (Unk8026F128*)pObj->unk128;

    p128->v3();
    p130->unk14 = p128;

    if (pObj->unk21C == 0) {
        fn_8026C834(p130, ((Unk8026F120*)pObj->unk120)->unkF5, 0);
    } else {
        s32 n = pObj->unk224;
        s32 v = 0;

        if (n >= 1 && n <= 5) {
            v = 1;
        } else if (n > 5) {
            v = n - 4;
        }
        if (v > 5) {
            v = 5;
        }
        fn_8026C834(p130, ((Unk8026F120*)pObj->unk120)->unkF5, v);
    }

    fn_8026884C(pObj->unk118);
    fn_802718EC(pObj, p128);
}

/**
 * @brief Updates the object's collision and state
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F3BC(Unk8026F000* pObj) {
    void* pInner;
    s32 flags;
    Unk8026F128* p128;
    FVec3 vec;

    p128 = (Unk8026F128*)pObj->unk128;
    pInner = p128->unk8;
    fn_80254AD0(&vec, pInner);

    flags = ((Unk8026F118*)pObj->unk118)->unk188;
    void* p118 = pObj->unk118;
    ((Unk8026F000VtArg*)pObj)->v33(p118, pObj->unkF0);

    if (*(u8*)((u8*)pInner + 0xAC) != 0) {
        fn_801C48F4(pObj, (u8*)pObj + 0x1A4);
    } else if ((flags & 0x10000) != 0) {
        fn_80253DBC(p128, 0);
        fn_80253470(p128);
        fn_80270F58(pObj, 0x86);
        fn_80270F58(pObj, 0x41);
        pObj->unkF8 = lbl_804C3824;
        fn_801C48F4(pObj, (u8*)pObj + 0x1C4);
    }

    fn_80271994(pObj, pObj->unk208, p128, 0);
}

/**
 * @brief Updates the object's motion and state
 *
 * @param pObj Scene object
 * @param pArg Matrix argument
 * @param arg3 Whether to accumulate the distance
 */
extern "C" void fn_8026ECCC(Unk8026F000* pObj, void* pArg, s32 arg3) {
    FVec3 vecA;
    FVec3 vecB;

    fn_8025749C(&vecA, *(void**)pObj->unk100);
    fn_801BF1CC(&vecB, pArg, &vecA);
    vecB.y = lbl_804C3808;

    f32 mag = PSVECMag(&vecB);
    f32 speed = fn_80271900(pObj);
    s32 v = (s32)(mag * speed);

    if (v > pObj->unk228) {
        pObj->unk228 = v;
    }

    s32 iv = (s32)fn_8020634C((f32)v);
    if (arg3 != 0) {
        pObj->unk22C += iv;
    }
    fn_8027529C(pObj->unk204, iv);

    f32 scale = lbl_804BE304;
    f32 r = mag * fn_80271900(pObj) / scale;

    if (r > lbl_804C380C) {
        r = lbl_804C380C;
    } else if (r < lbl_804C3808) {
        r = lbl_804C3808;
    }

    f32 bump = lbl_804C3810 * (r * r);
    f32 acc = pObj->unk230 + bump;

    pObj->unk230 = acc;
    if (acc > lbl_804C3814) {
        acc = lbl_804C3814;
    } else if (acc < lbl_804C3808) {
        acc = lbl_804C3808;
    }
    pObj->unk230 = acc;
}

/**
 * @brief Updates the object's action state
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F0B4(Unk8026F000* pObj) {
    Unk8026F128* p128 = (Unk8026F128*)pObj->unk128;
    void* p100 = *(void**)pObj->unk100;
    FVec3 vec;

    fn_80254AD0(&vec, p128->unk8);

    s32 flags = ((Unk8026F118*)pObj->unk118)->unk188;

    if ((flags & 0x404) != 0) {
        if (*(u8*)((u8*)p128->unk8 + 0xAB) != 0) {
            pObj->unkF8 = lbl_804C3824;
        } else {
            pObj->unkF8 = lbl_804C3828;
        }
        fn_8027524C(pObj->unk204);
    } else if ((flags & 0x1800) != 0) {
        if ((flags & 0x1000) != 0) {
            s32 n = pObj->unk220;
            s32 limit = (pObj->unk21C == 0) ? lbl_804BE2F0 : lbl_804BE2F4;

            fn_80274A24(pObj->unk20C, 1, limit - n);
            fn_80273F24(pObj->unk104, 0xC, 0);
            fn_802710CC(pObj, 1);
            fn_80271170(pObj, 0x33);
        } else if ((flags & 0x800) != 0) {
            s32 n = pObj->unk220;
            s32 limit = (pObj->unk21C == 0) ? lbl_804BE2F0 : lbl_804BE2F4;

            fn_80274A24(pObj->unk20C, 0, limit - n);
            fn_80273F24(pObj->unk104, 0xB, 0);
            fn_802710CC(pObj, 0);
            fn_80271170(pObj, 0x33);
        }

        FVec2 vec2;
        *(f32*)((u8*)p100 + 0x58) = lbl_804C380C;
        pObj->unk108->unk20D = 1;
        s32 n = pObj->unk224;
        pObj->unk224 = n + 1;
        fn_802685A4(&vec2, pObj->unk118);
        fn_8026ECCC(pObj, &vec2, 1);
        pObj->unkF8 = lbl_804C3824;
    } else if ((flags & 0x2000) != 0) {
        fn_8026ECCC(pObj, &vec, 0);
        pObj->unkF8 = lbl_804C382C;
    }

    if ((flags & 0x800) == 0 && (flags & 0x1000) == 0 && (flags & 0x10000) == 0) {
        fn_80270F58(pObj, 0x86);
        fn_80270F58(pObj, 0x41);
    }
}

/**
 * @brief Polymorphic target at offset 0x8, its vtable pointer sits at 0x68
 */
struct Unk8026EAC8VtBase {
    u8 pad_00[0x68]; // at 0x0
};

struct Unk8026EAC8Vt : public Unk8026EAC8VtBase {
    virtual void v00();                   // at 0x8
    virtual void v01();                   // at 0xC
    virtual void v02();                   // at 0x10
    virtual void v03();                   // at 0x14
    virtual void v04();                   // at 0x18
    virtual void v05(s32 arg, s32 n, s32 m); // at 0x1C
    virtual void v06();                   // at 0x20
    virtual void v07();                   // at 0x24
    virtual void v08();                   // at 0x28
    virtual void v09();                   // at 0x2C
    virtual void v10();                   // at 0x30
    virtual void v11();                   // at 0x34
    virtual void v12();                   // at 0x38
    virtual void v13();                   // at 0x3C
    virtual void v14(s32 arg, s32 n);     // at 0x40
    virtual void v15();                   // at 0x44
    virtual void v16();                   // at 0x48
    virtual s32 v17(s32 arg, s32 n);      // at 0x4C
};

struct Unk8026EAC8 {
    u8 pad_00[0x8];         // at 0x0
    Unk8026EAC8Vt* unk8;    // at 0x8
    u8 pad_0C[0x4];         // at 0xC
    f32 unk10;              // at 0x10
    f32 unk14;              // at 0x14
};

/**
 * @brief Applies a shot parameter through the scene interface
 *
 * @param pObj Object to update
 * @param arg Shot index
 * @param value Shot parameter
 */
extern "C" void fn_8026EAC8(Unk8026EAC8* pObj, s32 arg, f32 value) {
    pObj->unk8->v14(0, arg);
    pObj->unk8->v05(0, 1, 0);
    pObj->unk10 = value;
    pObj->unk14 = (f32)pObj->unk8->v17(0, arg);
}

/**
 * @brief Polymorphic target at offset 0x8, its vtable pointer sits at 0x68
 */
struct Unk8026E8ECVtBase {
    u8 pad_00[0x68]; // at 0x0
};

struct Unk8026E8ECVt : public Unk8026E8ECVtBase {
    virtual void v00();                    // at 0x8
    virtual void v01();                    // at 0xC
    virtual void v02();                    // at 0x10
    virtual void v03();                    // at 0x14
    virtual void v04();                    // at 0x18
    virtual void v05(s32 arg, s32 n, s32 m); // at 0x1C
    virtual void v06();                    // at 0x20
    virtual void v07();                    // at 0x24
    virtual void v08();                    // at 0x28
    virtual void v09();                    // at 0x2C
    virtual void v10();                    // at 0x30
    virtual void v11();                    // at 0x34
    virtual void v12(s32 arg, s32 n);      // at 0x38
    virtual void v13();                    // at 0x3C
    virtual void v14(s32 arg, s32 n, f32 f); // at 0x40
    virtual void v15();                    // at 0x44
    virtual void v16();                    // at 0x48
    virtual s32 v17(s32 arg, s32 n);       // at 0x4C
};

struct Unk8026E8EC {
    u8 pad_00[0x8];           // at 0x0
    Unk8026E8ECVt* unk8;      // at 0x8
    u8 pad_0C[0x4];           // at 0xC
    f32 unk10;                // at 0x10
    f32 unk14;                // at 0x14
};

/**
 * @brief Applies a shot parameter through one of two interface entries
 *
 * @param pObj Object to update
 * @param arg Shot index
 * @param f Unused
 * @param value Shot parameter
 */
extern "C" void fn_8026E8EC(Unk8026E8EC* pObj, s32 arg, f32 f, f32 value) {
    Unk8026E8ECVt* pInner = pObj->unk8;

    (void)f;
    if (*(s16*)((u8*)pInner + 0x12) < 0) {
        pInner->v14(0, arg, value);
        pObj->unk8->v05(0, 1, 0);
        pObj->unk10 = value;
        pObj->unk14 = (f32)pObj->unk8->v17(0, arg);
    } else {
        pInner->v12(0, arg);
        pObj->unk10 = value;
        pObj->unk14 = (f32)pObj->unk8->v17(0, arg);
    }
}

/**
 * @brief Object whose sub-objects receive the bat's pose
 */
struct Unk8026E440 {
    u8 pad_00[0x8];   // at 0x0
    f32 unk8;         // at 0x8
    f32 unkC;         // at 0xC
    f32 unk10;        // at 0x10
    f32 unk14;        // at 0x14
    f32 unk18;        // at 0x18
    f32 unk1C;        // at 0x1C
    f32 unk20;        // at 0x20
    f32 unk24;        // at 0x24
    f32 unk28;        // at 0x28
    f32 unk2C;        // at 0x2C
    void* unk30;      // at 0x30
    void* unk34;      // at 0x34
};

/**
 * @brief Copies the bat's pose to the draw objects and updates the swing angle
 *
 * @param pObj Object holding the pose
 * @param f Swing scale
 */
extern "C" void fn_8026E440(Unk8026E440* pObj, f32 f) {
    u8* pSub;

    pSub = (u8*)pObj->unk30;
    *(f32*)(pSub + 0xC0) = pObj->unk8;
    *(f32*)(pSub + 0xC4) = pObj->unkC;
    *(f32*)(pSub + 0xC8) = pObj->unk10;

    pSub = (u8*)pObj->unk30;
    *(f32*)(pSub + 0xCC) = pObj->unk20;
    *(f32*)(pSub + 0xD0) = pObj->unk24;
    *(f32*)(pSub + 0xD4) = pObj->unk28;

    pSub = (u8*)pObj->unk30;
    *(f32*)(pSub + 0xF4) = pObj->unk14;
    *(f32*)(pSub + 0xF8) = pObj->unk18;
    *(f32*)(pSub + 0xFC) = pObj->unk1C;

    f32 angle = pObj->unk2C * f;
    u8* pAngle = (u8*)pObj->unk34;

    if (*(f32*)(pAngle + 0x10) != angle) {
        if (!(lbl_804C37D8 < angle && angle < lbl_804C37DC)) {
            system_halt((char*)lbl_803980A8, 0x187, (char*)lbl_8039808C);
        }

        *(f32*)(pAngle + 0x10) = angle;

        f32 cos, sin;
        SinCosFIdx__Q24nw4r4mathFPfPff(&sin, &cos, angle * lbl_804C37E0 * lbl_804C37E4);
        *(f32*)(pAngle + 0x14) = sin / cos;
    }
}
