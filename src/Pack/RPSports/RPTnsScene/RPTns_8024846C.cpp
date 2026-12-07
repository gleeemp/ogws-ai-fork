#include <types.h>

/**
 * @brief Object operated on by this unit
 */
struct Unk8024846C {
    u32 field_0x00;  // offset 0x0, size 0x4
    u32 field_0x04;  // offset 0x4, size 0x4
    u32 field_0x08;  // offset 0x8, size 0x4
    u32 field_0x0C;  // offset 0xC, size 0x4
    u32 field_0x10;  // offset 0x10, size 0x4
    u32 field_0x14;  // offset 0x14, size 0x4
    union {
        f32 f;  // offset 0x18, size 0x4
        u32 u;  // offset 0x18, size 0x4
        s32 s;  // offset 0x18, size 0x4
    } field_0x18;
    union {
        f32 f;  // offset 0x1C, size 0x4
        s32 s;  // offset 0x1C, size 0x4
    } field_0x1C;
    union {
        f32 f;  // offset 0x20, size 0x4
        u32 u;  // offset 0x20, size 0x4
    } field_0x20;
    f32 field_0x24;  // offset 0x24, size 0x4
    u32 field_0x28;  // offset 0x28, size 0x4
    u32 field_0x2C;  // offset 0x2C, size 0x4
    u32 field_0x30;  // offset 0x30, size 0x4
    u32 field_0x34;  // offset 0x34, size 0x4
    u8 pad_38[0xC];  // offset 0x38, size 0xC
    u32 field_0x44;  // offset 0x44, size 0x4
    u32 field_0x48;  // offset 0x48, size 0x4
    u32 field_0x4C;  // offset 0x4C, size 0x4
    u32 field_0x50;  // offset 0x50, size 0x4
    u32 field_0x54;  // offset 0x54, size 0x4
    u32 field_0x58;  // offset 0x58, size 0x4
};

/**
 * @brief Global object at lbl_804BF730
 */
struct Unk804BF730 {
    u8 pad_00[0x68];  // offset 0x0, size 0x68
    s32 field_0x68;   // offset 0x68, size 0x4
    u8 pad_6C[0x24];  // offset 0x6C, size 0x24
    s32 field_0x90;   // offset 0x90, size 0x4
};

// Declarations of data defined in other units
extern "C" f32 lbl_804C30A8;

extern "C" {

/**
 * @brief Returns a mask from the value at offset 0x8
 */
s32 fn_80248BB8(Unk8024846C* pObj) {
    u32 value = pObj->field_0x08;
    return (value >> 31) == 0 ? (1 << value) : 0;
}

/**
 * @brief Adds to the value at offset 0x18
 */
void fn_80248BD4(Unk8024846C* pObj, f32 value) {
    pObj->field_0x18.f += value;
}

/**
 * @brief Resets the value at offset 0x34 and scales 0x18
 */


/**
 * @brief Sets the flags at 0x30 and 0x34
 */
void fn_80248CD0(Unk8024846C* pObj) {
    pObj->field_0x30 = 1;
    pObj->field_0x34 = 1;
}

/**
 * @brief Returns the value at offset 0x10
 */
u32 fn_80248CE0(Unk8024846C* pObj) {
    return pObj->field_0x10;
}

/**
 * @brief Converts a float to an integer
 */
s32 fn_80248CE8(f32 value) {
    return (s32)value;
}




/**
 * @brief Child object held in the pointer array
 */
struct UnkChild8024846C {
    u32 field_0x00;   // offset 0x0, size 0x4
    u8 pad_04[0x4C];  // offset 0x4, size 0x4C
    s32 field_0x50;   // offset 0x50, size 0x4
    s32 field_0x54;   // offset 0x54, size 0x4
    u32 field_0x58;   // offset 0x58, size 0x4
    u8* field_0x5C;   // offset 0x5C, size 0x4
};

/**
 * @brief Global object at lbl_804A6398
 */
struct Unk804A6398 {
    f32 field_0x0;  // offset 0x0, size 0x4
    f32 field_0x4;  // offset 0x4, size 0x4
    f32 field_0x8;  // offset 0x8, size 0x4
};

// Declarations of functions defined in other units
extern "C" void fn_801BE340(void* pObj);
extern "C" void fn_8024002C(s32 value);
extern "C" void fn_80240074(s32 value);
extern "C" void fn_80240090(s32 value);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int freeFlag);

// Declarations of data defined in other units
extern "C" Unk804A6398 lbl_804A6398;
extern "C" f32 lbl_804C30D8;
extern "C" f32 lbl_804C30E4;

/**
 * @brief Releases an object
 */
void* fn_8024922C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Dispatches on the flag at 0x4C
 */
void fn_80249284(Unk8024846C* pObj) {
    if (pObj->field_0x4C != 0) {
        fn_801BE340((void*)pObj->field_0x48);
    } else {
        fn_801BE340(pObj);
    }
}

/**
 * @brief Resets the three global floats
 */
void fn_802499D8(void) {
    lbl_804A6398.field_0x0 = lbl_804C30D8;
    lbl_804A6398.field_0x4 = lbl_804C30E4;
    lbl_804A6398.field_0x8 = lbl_804C30D8;
}

/**
 * @brief Clears the low bit of four child flags
 */
void fn_802499F8(Unk8024846C* pObj) {
    UnkChild8024846C** ppEntry = (UnkChild8024846C**)((u8*)pObj + 0xC);
    s32 i = 3;

    pObj->field_0x18.u = 0;
    do {
        ppEntry[2]->field_0x58 &= ~1;
        ppEntry--;
    } while (--i >= 0);
}


/**
 * @brief Releases four children
 */
void fn_80249CD4(Unk8024846C* pObj) {
    UnkChild8024846C** ppEntry = (UnkChild8024846C**)((u8*)pObj + 0xC);
    s32 i = 3;

    pObj->field_0x18.u = 0;
    do {
        fn_80240074((s32)ppEntry[2]);
        i--;
        ppEntry--;
    } while (i >= 0);
}

/**
 * @brief Releases four children
 */
void fn_80249D24(Unk8024846C* pObj) {
    UnkChild8024846C** ppEntry = (UnkChild8024846C**)((u8*)pObj + 0xC);
    s32 i = 3;

    do {
        fn_80240090((s32)ppEntry[2]);
        i--;
        ppEntry--;
    } while (i >= 0);
}

extern "C" void fn_802400A4(void* pObj);
extern "C" u32 lbl_803C4E58[];
extern "C" u32 lbl_803C4E7C[];

/**
 * @brief Constructor: four children of 0x60 bytes, stored back to front
 */
// TODO(fork): 92.75% registers: mwcc strength-reduces the descending index into a
// moving pointer; retail keeps both i and i*4 induction variables.
void* fn_80249D6C(Unk8024846C* pObj) {
    fn_802400A4(pObj);
    pObj->field_0x00 = (u32)lbl_803C4E58;

    s32 i = 3;
    do {
        UnkChild8024846C* pChild = (UnkChild8024846C*)::operator new(0x60);
        if (pChild != NULL) {
            fn_802400A4(pChild);
            pChild->field_0x00 = (u32)lbl_803C4E7C;
            pChild->field_0x58 = 0;
        }
        ((UnkChild8024846C**)&pObj->field_0x08)[i] = pChild;
        pChild->field_0x5C = (u8*)pObj;
    } while (--i >= 0);

    pObj->field_0x1C.s = 1;
    return pObj;
}

/**
 * @brief Counts down the value at 0x18 and releases four children
 */
void fn_80249C74(Unk8024846C* pObj) {
    s32 count = --pObj->field_0x18.s;
    if (count < 0) {
        pObj->field_0x18.s = 0;
    }

    UnkChild8024846C** ppEntry = (UnkChild8024846C**)((u8*)pObj + 0xC);
    s32 i = 3;
    do {
        fn_8024002C((s32)ppEntry[2]);
        i--;
        ppEntry--;
    } while (i >= 0);
}

/**
 * @brief Destroys and optionally frees an object
 */
void* fn_8024997C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys and optionally frees an object
 */
void* fn_8024A514(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys and optionally frees an object
 */
void* fn_8024A570(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}


// Declarations of functions defined in other units
extern "C" void fn_801F8F5C(s32 value, void* pObj);
extern "C" s32 fn_801F8D9C();
extern "C" void fn_80248D00(Unk8024846C* pObj, s32 arg);
extern "C" void* fn_801BE444(void* pObj);

// Declarations of data defined in other units
extern "C" Unk804BF730* lbl_804BF730;
extern "C" u32 lbl_803C4E48[];

/**
 * @brief Updates the global with a new value
 */
void fn_80249024(s32 arg0, void* arg1) {
    Unk804BF730* pObj = lbl_804BF730;
    fn_801F8F5C(pObj->field_0x90, arg1);
    fn_80248D00((Unk8024846C*)arg0, fn_801F8D9C());
}


/**
 * @brief Constructor
 */
void* fn_80249908(Unk8024846C* pObj) {
    fn_801BE444(pObj);
    pObj->field_0x00 = (u32)lbl_803C4E48;

    void* p1 = ::operator new(0x44);
    if (p1 != NULL) {
        p1 = fn_801BE444(p1);
    }
    pObj->field_0x44 = (u32)p1;

    void* p2 = ::operator new(0x44);
    if (p2 != NULL) {
        p2 = fn_801BE444(p2);
    }
    pObj->field_0x48 = (u32)p2;
    pObj->field_0x4C = 0;
    return pObj;
}

// Declarations of functions defined in other units
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __ct__15RP_DEBUG_STUB_2Fv(void* pObj);

// Declarations of data defined in other units
extern "C" u32 lbl_803C4E38[];
extern "C" u8 lbl_804BDE00;
extern "C" f32 lbl_804C30B4;

/**
 * @brief Constructor
 */


// Declarations of functions defined in other units
extern "C" void unbindAllAnmObj__11RPSysLayoutFv(void* pLayout);
extern "C" void bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
    void* pLayout, void* pAnmObj, bool param2);
extern "C" f32 getFrameMax__14RPSysLytAnmObjFv(void* pAnmObj);
extern "C" void play__14RPSysLytAnmObjFs(void* pAnmObj, s16 frame);

// Declarations of data defined in other units
extern "C" f32 lbl_804C3118;

/**
 * @brief Plays the animation at its last frame
 */
void fn_8024A304(Unk8024846C* pObj) {
    pObj->field_0x50 = 0;
    pObj->field_0x54 = 0;
    pObj->field_0x58 = 4;
    unbindAllAnmObj__11RPSysLayoutFv((void*)pObj->field_0x08);
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        (void*)pObj->field_0x18.u, (void*)pObj->field_0x20.u, true);

    void* pAnmObj = (void*)pObj->field_0x18.u;
    play__14RPSysLytAnmObjFs(pAnmObj,
                            (s16)(getFrameMax__14RPSysLytAnmObjFv(pAnmObj) - lbl_804C3118));
}


/**
 * @brief Constructor
 */
void* fn_802491A8(Unk8024846C* pObj) {
    __ct__15RP_DEBUG_STUB_2Fv(pObj);
    f32 value = lbl_804C30B4;
    pObj->field_0x00 = (u32)lbl_803C4E38;
    pObj->field_0x04 = 0;
    pObj->field_0x0C = (u32)&lbl_804BDE00;
    pObj->field_0x10 = (u32)&lbl_804BDE00 + 8;
    pObj->field_0x14 = 0;
    pObj->field_0x18.f = value;
    pObj->field_0x1C.f = value;
    pObj->field_0x20.f = value;
    pObj->field_0x24 = value;
    pObj->field_0x30 = 0;
    pObj->field_0x34 = 0;
    pObj->field_0x08 = -1;
    pObj->field_0x28 = 0;
    pObj->field_0x2C = 0;
    return pObj;
}


} // extern "C"
