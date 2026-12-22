#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/types_pack.h>

#include <nw4r/math.h>

// Extern Functions
extern "C" void fn_801BC2B8(void* pObj, void* pData);
extern "C" void* fn_801C15D4(void* pResMgr, const char* pName, u32 archive);
extern "C" void fn_801C48F4(void* pObj, void* pArg);
extern "C" void fn_80271564(void* pObj, f32 arg);
extern "C" void fn_80274A18(void* pObj);

// Extern Data
extern void* lbl_804BF698;
extern const f32 lbl_804C3724;
extern const f32 lbl_804C37DC;
extern const f32 lbl_804C37E0;
extern const f32 lbl_804C37E4;
extern "C" char lbl_803980A8[];
extern "C" char lbl_8039808C[];
extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);
extern const f32 lbl_804C37D8;
extern const f32 lbl_804C37E8;
extern const f32 lbl_804C3800;
extern const f32 lbl_804C3804;
extern const f32 lbl_804C3808;
extern u8 lbl_803C5FB8[];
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
 * @brief Resets the object's timer fields
 *
 * @param pObj Object to reset
 */
extern "C" void fn_8026EF30(Unk803C6148* pObj) {
    f32 zero = lbl_804C3808;

    pObj->mUnkFC = 0;
    pObj->mUnkF8 = zero;
    fn_80274A18(pObj->mpUnk20C);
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
extern "C" void* fn_8026E080(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destructor
 */
Unk8026E440::~Unk8026E440() {}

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
extern "C" void* fn_8026EC5C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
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
    s32* pNew = static_cast<s32*>(::operator new(0x40));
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
 * @brief Constructor
 */
Unk8026E440::Unk8026E440() {
    mpUnk30 = NULL;
    mpUnk34 = NULL;
    mUnk08.x = mUnk08.y = mUnk08.z = 0.0f;
    mUnk20.x = 1.0f;
    mUnk20.y = 0.0f;
    mUnk20.z = 1.0f;
    mUnk14.x = 0.0f;
    mUnk14.y = 1.0f;
    mUnk14.z = 0.0f;
    mUnk2C = 1.0f;
}

/**
 * @brief One entry of the static table the target search scans
 *
 * TODO(fork): placeholder name and members. Each entry holds a position at
 * 0xC scaled by the factor at 0x18, and an id at 0x1C.
 */
struct Unk804A7818 {
    char unk00[0xC]; // at 0x0
    f32 unk0C;       // at 0xC
    f32 unk10;       // at 0x10
    f32 unk14;       // at 0x14
    f32 unk18;       // at 0x18
    u16 unk1C;       // at 0x1C
    char unk1E[0x2]; // at 0x1E
};

/**
 * @brief Result of the target search
 *
 * TODO(fork): placeholder name and members. The search writes the centre of
 * the bounds at 0x0 and the chosen entry's id at 0xC, and reads an id to
 * exclude at 0x10.
 */
struct Unk8026E62CArg {
    f32 unk00; // at 0x0
    f32 unk04; // at 0x4
    f32 unk08; // at 0x8
    s32 unk0C; // at 0xC
    u32 unk10; // at 0x10
};

static Unk804A7818 lbl_804A7818[0x10];
static s8 lbl_804BF7F8;

extern "C" s32 fn_801BBF8C(void* pObj, Unk804A7818* pEntries, s32 max,
                          s32 arg);
extern "C" void fn_801BF308(Vec* pOut, Vec* pA, Vec* pB);

/**
 * @brief Picks the nearest table entry that is not the excluded id
 *
 * @param pObj Object holding the table owner at 0x4
 * @param pArg Search result
 * @param arg Table search argument
 * @return Whether an entry was found
 */
// TODO(fork): 95.97% scheduling: the y and z multiplies are emitted in the
// other order, which also swaps two float registers
extern "C" s32 fn_8026E62C(Unk8026E8BC* pObj, Unk8026E62CArg* pArg, s32 arg) {
    if (lbl_804BF7F8 == 0) {
        lbl_804BF7F8 = 1;
    }

    s32 count = fn_801BBF8C(pObj->unk4, lbl_804A7818, 0x10, arg);
    if (count > 0x10) {
        count = 0x10;
    } else if (count <= 0) {
        return 0;
    }

    Vec min;
    min.x = 0.0f;
    min.y = 0.0f;
    min.z = 0.0f;
    Vec max;
    max.x = 0.0f;
    max.y = 0.0f;
    max.z = 0.0f;
    Unk804A7818* pEntry = lbl_804A7818;
    f32 nearest = 10000.0f;
    s32 nearestIdx = 0;

    u16 id = (u16)pArg->unk10;
    for (s32 i = 0; i < count; i++, pEntry++) {
        if (id != pEntry->unk1C) {
            Vec pos = {pEntry->unk0C * pEntry->unk18,
                       pEntry->unk10 * pEntry->unk18,
                       pEntry->unk14 * pEntry->unk18};

            if (pos.x < min.x) {
                min.x = pos.x;
            }
            if (pos.x > max.x) {
                max.x = pos.x;
            }
            if (pos.y < min.y) {
                min.y = pos.y;
            }
            if (pos.y > max.y) {
                max.y = pos.y;
            }
            if (pos.z < min.z) {
                min.z = pos.z;
            }
            if (pos.z > max.z) {
                max.z = pos.z;
            }

            if (pEntry->unk18 < nearest) {
                nearest = pEntry->unk18;
                nearestIdx = i;
            }
        }
    }

    Vec center;
    fn_801BF308(&center, &min, &max);
    pArg->unk00 = center.x;
    pArg->unk04 = center.y;
    pArg->unk08 = center.z;
    pArg->unk0C = lbl_804A7818[nearestIdx].unk1C;
    return 1;
}

/**
 * @brief Updates the effect object with the current speed
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F658(Unk803C6148* pObj) {
    f32 speed = pObj->mUnkF0;
    fn_80271564(pObj, speed);
    pObj->mpUnk11C->unk30(pObj->mUnkF0);
    fn_801C48F4(pObj, (u8*)pObj + 0x164);
}

/**
 * @brief Updates the effect object and resets its region when it finished
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F528(Unk803C6148* pObj) {
    pObj->VF_0x8C(pObj->mUnkF0);
    if (pObj->mpUnk11C->mUnk485 != 0) {
        fn_801C48F4(pObj, (u8*)pObj + 0x184);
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
 * @brief Constructor
 *
 * @param id Number of the shot
 * @param rPos Camera position
 * @param rAt Point the camera looks at
 * @param fovy Field of view
 */
Unk8026E440::Unk8026E440(s32 id, const nw4r::math::VEC3& rPos,
                         const nw4r::math::VEC3& rAt, f32 fovy) {
    mUnk04 = id;
    mUnk08.x = rPos.x;
    mUnk08.y = rPos.y;
    mUnk08.z = rPos.z;
    mUnk20.x = rAt.x;
    mUnk20.y = rAt.y;
    mUnk20.z = rAt.z;
    mUnk2C = fovy;
    mUnk14.x = 0.0f;
    mUnk14.y = 1.0f;
    mUnk14.z = 0.0f;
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
        fn_801F8E7C(lbl_804BF730->mpUnk90, pArg->field_0x38);
        if (fn_801F8DB4() == 0) {
            pObj->unk26 = 0;
        } else {
            pObj->unk26 = 1;
        }
    }
}

/**
 * @brief Advances the object's timer and forwards the delta
 *
 * @param pObj Object to advance
 * @param f Scale
 */
extern "C" void fn_8026EB8C(Unk8026E8ECObj* pObj, f32 f) {
    f32 d = pObj->mUnk0C * f;
    s16 n = pObj->mpUnk08->mUnk12;

    if (n >= 0) {
        pObj->mpUnk08->VF_0x5C(0, (u16)n, d);
    }

    pObj->mUnk10 += d;
    if (pObj->mUnk10 > pObj->mUnk14) {
        pObj->mUnk10 = pObj->mUnk14;
    }
}

/**
 * @brief Calls two table entries and stores the results
 *
 * @param pObj Object to update
 * @param arg Shot index passed to the table entries
 * @param arg2 Unused
 * @param f Value stored at 0x10
 */
extern "C" void fn_8026EA24(Unk8026E8ECObj* pObj, s32 arg, f32 arg2, f32 f) {
    (void)arg2;
    pObj->mpUnk08->VF_0x38(0, arg);
    pObj->mUnk10 = f;
    s32 r = pObj->mpUnk08->VF_0x4C(0, arg);
    pObj->mUnk14 = (f32)r;
}

// Data used by the scene update functions below
extern const f32 lbl_804C380C;
extern const f32 lbl_804C3810;
extern const f32 lbl_804C3814;
extern const f32 lbl_804C3824;
extern const f32 lbl_804C3828;
extern const f32 lbl_804C382C;
extern const f32 lbl_804C3830;
extern const f32 lbl_804C3834;
extern const f32 lbl_804BE2F8;
extern const f32 lbl_804BE2FC;
s32 lbl_804BE2F0 = 3;
s32 lbl_804BE2F4 = 10;
f32 lbl_804BE300 = 30.0f;
extern const f32 lbl_804BE304;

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
 * @brief Resets the effect object and updates its state
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026EFE0(Unk803C6148* pObj) {
    Unk8026F100Effect* pTarget = *pObj->mppUnk100;

    pObj->mUnkF8 = lbl_804BE300;
    fn_80278AF4(pObj->mpUnk108, 3);
    fn_8027524C(pObj->mpUnk204);
    pTarget->mUnk58 = 0.4f;
}

/**
 * @brief Resets the effect object's timer
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F38C(Unk803C6148* pObj) {
    Unk8026F100Effect* pTarget = *pObj->mppUnk100;
    Unk8026F128* p128 = pObj->mpUnk128;

    pObj->mUnkF8 = 0.0f;
    pTarget->mUnk58 = 0.75f;
    pObj->mpUnk108->mpUnk270 = p128;
    fn_80278AF4(pObj->mpUnk108, 5);
}

/**
 * @brief Advances the scene timer and dispatches on its state
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026EF48(Unk803C6148* pObj) {
    f32 f = pObj->mUnkF0;

    pObj->VF_0x8C(f);

    pObj->mUnkF8 -= pObj->mUnkF0;
    if (pObj->mUnkF8 < lbl_804C3808) {
        pObj->mUnkF8 = lbl_804C3808;
        if (pObj->mUnk220 >= ((pObj->mUnk21C == 0) ? lbl_804BE2F0 : lbl_804BE2F4)) {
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
extern "C" void fn_8026F03C(Unk803C6148* pObj) {
    f32 f = pObj->mUnkF0;

    pObj->VF_0x8C(f);

    pObj->mUnkF8 -= pObj->mUnkF0;
    if (pObj->mUnkF8 < lbl_804C3808) {
        pObj->mUnkF8 = lbl_804C3808;
        if (fn_80273E2C(pObj->mpUnk104) == 0) {
            fn_801C48F4(pObj, (u8*)pObj + 0x1E4);
        }
    }
}

/**
 * @brief Advances the object's counter and updates its state
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F4A8(Unk803C6148* pObj) {
    pObj->mUnk220 += 1;
    s32 remain;
    if (pObj->mUnk21C == 0) {
        remain = lbl_804BE2F0 - pObj->mUnk220;
    } else {
        remain = lbl_804BE2F4 - pObj->mUnk220;
    }
    fn_80274A58(pObj->mpUnk20C, remain);
    if (fn_80271C58(pObj) != 0) {
        fn_80270A70(pObj->mpUnkEC, pObj->mpUnk120, pObj->mpUnk128, pObj->mpUnk130);
    }
}

/**
 * @brief Advances the object's state machine
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026EE48(Unk803C6148* pObj) {
    f32 f = pObj->mUnkF0;

    pObj->VF_0x8C(f);
    pObj->mUnkF8 += f;
    switch (pObj->mUnkFC) {
    case 0:
        if (pObj->mUnkF8 > lbl_804BE2F8) {
            fn_801F8750(lbl_804BF730->mpUnk70);
            fn_80270FE0(pObj, 5);
            (*pObj->mppUnk100)->mUnk5C = 0;
            pObj->mUnkF8 = lbl_804C3808;
            pObj->mUnkFC++;
        }
        break;
    case 1:
        if (pObj->mUnkF8 > lbl_804BE2FC) {
            fn_80271010(pObj, 1);
            fn_801C48F4(pObj, (u8*)pObj + 0xCC);
        }
        break;
    }
}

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
extern "C" void fn_80271994(void* pObj, void* p2, void* p3, s32 p4);
extern "C" s32 fn_80270F40(void* pObj, void* pArg);
extern "C" void fn_80270F58(void* pObj, s32 arg);
extern "C" void fn_802718EC(void* pObj, void* p2);
extern "C" void fn_80273F24(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_80274A24(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_8027529C(void* pObj, s32 arg);
extern "C" void fn_802710CC(void* pObj, s32 arg);
extern "C" void fn_80271170(void* pObj, s32 arg);

/**
 * @brief Updates the object's animation and dispatches its state
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F2B4(Unk803C6148* pObj) {
    u32 flags;
    Unk8026F128* p128;
    Vec vec;

    p128 = pObj->mpUnk128;
    fn_80254AD0(&vec, p128->mpUnk08);

    flags = pObj->mpUnk118->mUnk188;
    pObj->VF_0x8C(pObj->mUnkF0);

    pObj->mUnkF8 += pObj->mUnkF0;
    if ((flags & 0x3C04) != 0) {
        fn_801C48F4(pObj, (u8*)pObj + 0x1C4);
    } else if (fn_80270F40(pObj, &vec) != 0 || pObj->mUnkF8 > lbl_804C3830) {
        pObj->mUnkF8 = lbl_804C3808;
        fn_801C48F4(pObj, (u8*)pObj + 0x1C4);
    }

    fn_8027192C(pObj, pObj->mpUnk204, p128);
}

/**
 * @brief Starts the object's effect and advances its counter
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F580(Unk803C6148* pObj) {
    Unk8026F130* p130 = pObj->mpUnk130;
    Unk8026F128* p128 = pObj->mpUnk128;

    p128->VF_0x14();
    p130->mpUnk14 = p128;

    if (pObj->mUnk21C == 0) {
        fn_8026C834(p130, pObj->mpUnk120->mUnkF5, 0);
    } else {
        s32 n = pObj->mUnk224;
        s32 v = 0;

        if (n >= 1 && n <= 5) {
            v = 1;
        } else if (n > 5) {
            v = n - 4;
        }
        if (v > 5) {
            v = 5;
        }
        fn_8026C834(p130, pObj->mpUnk120->mUnkF5, v);
    }

    fn_8026884C(pObj->mpUnk118);
    fn_802718EC(pObj, p128);
}

/**
 * @brief Updates the object's collision and state
 *
 * @param pObj Scene object
 */
extern "C" void fn_8026F3BC(Unk803C6148* pObj) {
    Unk8026F128Inner* pInner;
    u32 flags;
    Unk8026F128* p128;
    Vec vec;

    p128 = pObj->mpUnk128;
    pInner = p128->mpUnk08;
    fn_80254AD0(&vec, pInner);

    flags = pObj->mpUnk118->mUnk188;
    pObj->VF_0x8C(pObj->mUnkF0);

    if (pInner->mUnkAC != 0) {
        fn_801C48F4(pObj, (u8*)pObj + 0x1A4);
    } else if ((flags & 0x10000) != 0) {
        fn_80253DBC(p128, 0);
        fn_80253470(p128);
        fn_80270F58(pObj, 0x86);
        fn_80270F58(pObj, 0x41);
        pObj->mUnkF8 = lbl_804C3824;
        fn_801C48F4(pObj, (u8*)pObj + 0x1C4);
    }

    fn_80271994(pObj, pObj->mpUnk208, p128, 0);
}

/**
 * @brief Updates the object's motion and state
 *
 * @param pObj Scene object
 * @param pArg Matrix argument
 * @param arg3 Whether to accumulate the distance
 */
extern "C" void fn_8026ECCC(Unk803C6148* pObj, void* pArg, s32 arg3) {
    Vec vecA;
    Vec vecB;

    fn_8025749C(&vecA, *pObj->mppUnk100);
    fn_801BF1CC(&vecB, pArg, &vecA);
    vecB.y = lbl_804C3808;

    f32 mag = PSVECMag(&vecB);
    f32 speed = fn_80271900(pObj);
    s32 v = (s32)(mag * speed);

    if (v > pObj->mUnk228) {
        pObj->mUnk228 = v;
    }

    s32 iv = (s32)fn_8020634C((f32)v);
    if (arg3 != 0) {
        pObj->mUnk22C += iv;
    }
    fn_8027529C(pObj->mpUnk204, iv);

    f32 scale = lbl_804BE304;
    f32 r = mag * fn_80271900(pObj) / scale;

    if (r > lbl_804C380C) {
        r = lbl_804C380C;
    } else if (r < lbl_804C3808) {
        r = lbl_804C3808;
    }

    f32 bump = lbl_804C3810 * (r * r);
    f32 acc = pObj->mUnk230 + bump;

    pObj->mUnk230 = acc;
    if (acc > lbl_804C3814) {
        acc = lbl_804C3814;
    } else if (acc < lbl_804C3808) {
        acc = lbl_804C3808;
    }
    pObj->mUnk230 = acc;
}

/**
 * @brief Updates the object's action state
 *
 * @param pObj Scene object
 */
// TODO(fork): 98.75% registers: p100 and flags swap r30/r31
extern "C" void fn_8026F0B4(Unk803C6148* pObj) {
    Unk8026F128Inner* pInner = pObj->mpUnk128->mpUnk08;
    Unk8026F100Effect* p100 = *pObj->mppUnk100;
    Vec vec;

    fn_80254AD0(&vec, pInner);

    u32 flags = pObj->mpUnk118->mUnk188;

    if ((flags & 0x404) != 0) {
        if (pInner->mUnkAB != 0) {
            pObj->mUnkF8 = lbl_804C3824;
        } else {
            pObj->mUnkF8 = lbl_804C3828;
        }
        fn_8027524C(pObj->mpUnk204);
    } else if ((flags & 0x1800) != 0) {
        if ((flags & 0x1000) != 0) {
            s32 remain;
            if (pObj->mUnk21C == 0) {
                remain = lbl_804BE2F0 - pObj->mUnk220;
            } else {
                remain = lbl_804BE2F4 - pObj->mUnk220;
            }

            fn_80274A24(pObj->mpUnk20C, 1, remain);
            fn_80273F24(pObj->mpUnk104, 0xC, 0);
            fn_802710CC(pObj, 1);
            fn_80271170(pObj, 0x33);
        } else if ((flags & 0x800) != 0) {
            s32 remain;
            if (pObj->mUnk21C == 0) {
                remain = lbl_804BE2F0 - pObj->mUnk220;
            } else {
                remain = lbl_804BE2F4 - pObj->mUnk220;
            }

            fn_80274A24(pObj->mpUnk20C, 0, remain);
            fn_80273F24(pObj->mpUnk104, 0xB, 0);
            fn_802710CC(pObj, 0);
            fn_80271170(pObj, 0x33);
        }

        Vec vec2;
        p100->mUnk58 = lbl_804C380C;
        pObj->mpUnk108->mUnk20D = 1;
        s32 n = pObj->mUnk224;
        pObj->mUnk224 = n + 1;
        fn_802685A4(&vec2, pObj->mpUnk118);
        fn_8026ECCC(pObj, &vec2, 1);
        pObj->mUnkF8 = lbl_804C3824;
    } else if ((flags & 0x2000) != 0) {
        fn_8026ECCC(pObj, &vec, 0);
        pObj->mUnkF8 = lbl_804C382C;
    }

    if ((flags & 0x800) == 0 && (flags & 0x1000) == 0 && (flags & 0x10000) == 0) {
        fn_80270F58(pObj, 0x86);
        fn_80270F58(pObj, 0x41);
    }
}

/**
 * @brief Applies a shot parameter through the scene interface
 *
 * @param pObj Object to update
 * @param arg Shot index
 * @param value Shot parameter
 */
extern "C" void fn_8026EAC8(Unk8026E8ECObj* pObj, s32 arg, f32 value) {
    pObj->mpUnk08->VF_0x40(0, arg, value);
    pObj->mpUnk08->VF_0x1C(0, 1, 0);
    pObj->mUnk10 = value;
    pObj->mUnk14 = (f32)pObj->mpUnk08->VF_0x4C(0, arg);
}

/**
 * @brief Applies a shot parameter through one of two interface entries
 *
 * @param pObj Object to update
 * @param arg Shot index
 * @param f Unused
 * @param value Shot parameter
 */
extern "C" void fn_8026E8EC(Unk8026E8ECObj* pObj, s32 arg, f32 f, f32 value) {
    Unk8026E8ECParam* pParam = pObj->mpUnk08;

    (void)f;
    if (pParam->mUnk12 < 0) {
        pParam->VF_0x40(0, arg, value);
        pObj->mpUnk08->VF_0x1C(0, 1, 0);
        pObj->mUnk10 = value;
        pObj->mUnk14 = (f32)pObj->mpUnk08->VF_0x4C(0, arg);
    } else {
        pParam->VF_0x38(0, arg);
        pObj->mUnk10 = value;
        pObj->mUnk14 = (f32)pObj->mpUnk08->VF_0x4C(0, arg);
    }
}

/**
 * @brief Copies the bat's pose to the draw objects and updates the swing angle
 *
 * @param pObj Object holding the pose
 * @param f Swing scale
 */
extern "C" void fn_8026E440(Unk8026E440* pObj, f32 f) {
    Unk8026E440Target* pTarget;

    pTarget = pObj->mpUnk30;
    pTarget->mUnkC0.x = pObj->mUnk08.x;
    pTarget->mUnkC0.y = pObj->mUnk08.y;
    pTarget->mUnkC0.z = pObj->mUnk08.z;

    pTarget = pObj->mpUnk30;
    pTarget->mUnkCC.x = pObj->mUnk20.x;
    pTarget->mUnkCC.y = pObj->mUnk20.y;
    pTarget->mUnkCC.z = pObj->mUnk20.z;

    pTarget = pObj->mpUnk30;
    pTarget->mUnkF4.x = pObj->mUnk14.x;
    pTarget->mUnkF4.y = pObj->mUnk14.y;
    pTarget->mUnkF4.z = pObj->mUnk14.z;

    f32 angle = pObj->mUnk2C * f;
    Unk8026E440Angle* pAngle = pObj->mpUnk34;

    if (pAngle->mUnk10 != angle) {
        if (!(lbl_804C37D8 < angle && angle < lbl_804C37DC)) {
            system_halt((char*)lbl_803980A8, 0x187, (char*)lbl_8039808C);
        }

        pAngle->mUnk10 = angle;

        f32 cos, sin;
        nw4r::math::SinCosFIdx(&sin, &cos, angle * lbl_804C37E0 * lbl_804C37E4);
        pAngle->mUnk14 = sin / cos;
    }
}

/**
 * @brief 4x4 matrix with a tag word (0x44 bytes), filled by VF_0x50
 */
struct UnkMtx8026D830 {
    f32 m00; // at 0x0
    f32 m01; // at 0x4
    f32 m02; // at 0x8
    f32 m03; // at 0xC
    f32 m04; // at 0x10
    f32 m05; // at 0x14
    f32 m06; // at 0x18
    f32 m07; // at 0x1C
    f32 m08; // at 0x20
    f32 m09; // at 0x24
    f32 m10; // at 0x28
    f32 m11; // at 0x2C
    f32 m12; // at 0x30
    f32 m13; // at 0x34
    f32 m14; // at 0x38
    f32 m15; // at 0x3C
    u32 mTag; // at 0x40
};

/**
 * @brief Vtable view of Unk8026DB18 (table lbl_803C5FB8)
 *
 * TODO(fork): placeholder name and slots, named by vtable offset; only
 * VF_0x50, VF_0x54, VF_0x5C and VF_0x60 are reached from this unit.
 */
class Unk8026DB18Vt {
public:
    virtual void VF_0x8();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();
    virtual void VF_0x28();
    virtual void VF_0x2C();
    virtual void VF_0x30();
    virtual void VF_0x34();
    virtual void VF_0x38();
    virtual void VF_0x3C();
    virtual void VF_0x40();
    virtual void VF_0x44();
    virtual void VF_0x48();
    virtual void VF_0x4C();
    virtual void VF_0x50(UnkMtx8026D830* pOut, void* pObj, Vec* pVec);
    virtual s32 VF_0x54();
    virtual void VF_0x58();
    virtual void VF_0x5C(Vec* pVec);
    virtual void VF_0x60();
};

/**
 * @brief Object at Unk8026DB18's 0x14
 *
 * TODO(fork): placeholder name; only VF_0x14 is reached from this unit.
 */
class Unk8026DB14 {
public:
    virtual void VF_0x8();
    virtual void VF_0xC();
    virtual void VF_0x10();
    virtual void VF_0x14();
};

/**
 * @brief Object at Unk8026DB18's 0x8
 *
 * TODO(fork): placeholder name; only the word at 0x54 is reached.
 */
struct Unk8026D830Obj8 {
    char unk00[0x54]; // at 0x0
    void* unk54;      // at 0x54
};

/**
 * @brief Object at Unk8026DB18's 0x44
 *
 * TODO(fork): placeholder name; only the word at 0x8 is reached.
 */
struct Unk8026D830Obj44 {
    char unk00[0x8]; // at 0x0
    void* unk8;      // at 0x8
};

extern "C" void fn_8025FF94(Vec* pOut, void* pObj, s32 unk);
extern "C" void fn_80253EB4(void* pObj);
extern "C" void fn_80253BBC(void* pObj);
extern "C" void fn_80253D34(void* pObj, f32* pMtx);
extern "C" void fn_802699BC(void* pObj, u8 mode);
extern "C" void fn_8025A244(void* pObj, f32 f);
extern "C" void fn_8026D358(void* pObj, f32* pWeight);

extern const f32 lbl_804C3730;
extern const f32 lbl_804C3738;
extern const f32 lbl_804BE2B8;
extern const f32 lbl_804BE2BC;

/**
 * @brief Advances the scene's shot state machine and hands the pose matrix on
 *
 * @param pObj Scene object
 * @param f Time step
 */
// TODO(fork): 97.01% layout/types: the switch is laid out as a different
// decision tree (two extra instructions) and VF_0x50 sets its arguments in
// the other order; the vtable calls go through a stand-in class and the two
// pointer arguments are placeholder views.
extern "C" void fn_8026D830(Unk8026DB18* pObj, f32 f) {
    UnkMtx8026D830 mtx;
    UnkMtx8026D830 tmp;
    Unk8026DB18Vt* pVt = (Unk8026DB18Vt*)pObj;
    Unk8026DB14* p14 = (Unk8026DB14*)pObj->unk14;

    mtx.m15 = lbl_804C3730;
    mtx.m02 = lbl_804C3724;
    mtx.m01 = lbl_804C3724;
    mtx.m00 = lbl_804C3724;
    mtx.m05 = lbl_804C3724;
    mtx.m04 = lbl_804C3724;
    mtx.m03 = lbl_804C3724;
    mtx.m08 = lbl_804C3724;
    mtx.m07 = lbl_804C3724;
    mtx.m06 = lbl_804C3724;
    mtx.m11 = lbl_804C3724;
    mtx.m10 = lbl_804C3724;
    mtx.m09 = lbl_804C3724;
    mtx.m14 = lbl_804C3724;
    mtx.m13 = lbl_804C3724;
    mtx.m12 = lbl_804C3724;

    if (pObj->unk38 != 1 || p14 == NULL) {
        return;
    }

    switch (pObj->unk2C) {
    case 1: {
        pVt->VF_0x60();

        Vec dir;
        Vec v;
        fn_8025FF94(&v, (void*)pObj->unk44, 0);
        dir = v;

        if (PSVECMag(&dir) > lbl_804BE2B8 && pVt->VF_0x54() != 0) {
            pObj->unk3C = 1;
            p14->VF_0x14();
            fn_80253EB4(p14);
            fn_80253BBC(p14);
            ((Unk8026D830Obj8*)(void*)pObj->unk8)->unk54 = p14;
            fn_802699BC((void*)pObj->unk8, pObj->unk26);
            fn_8025A244(((Unk8026D830Obj44*)(void*)pObj->unk44)->unk8,
                        lbl_804C3738);
            pObj->unk40 = lbl_804C3724;
            pObj->unk2C += 1;
            return;
        }
        break;
    }
    case 2: {
        if (pObj->unk40 > lbl_804BE2BC) {
            fn_8026D358(pObj, &pObj->unk18);
            pVt->VF_0x5C((Vec*)&pObj->unk18);
            pVt->VF_0x50(&tmp, pObj, (Vec*)&pObj->unk18);
            mtx = tmp;
            fn_80253D34(p14, (f32*)&mtx);
            pObj->unk14 = 0;
            pObj->unk2C = 0;
        }
        pObj->unk40 += f;
        break;
    }
    }
}
