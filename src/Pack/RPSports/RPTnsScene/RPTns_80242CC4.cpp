#include <Pack/RPSports/RPTnsScene.h>

// Forward declarations
struct UnkObj80242CC4;

/**
 * @brief Sub-object held at offset 0x4
 */
struct UnkSub80242CC4 {
    u8 pad_00[0x4];               // offset 0x0, size 0x4
    UnkObj80242CC4* pObj[2];       // offset 0x4, size 0x8
};

/**
 * @brief Object operated on by this unit
 */
struct Unk80242CC4 {
    u8 pad_00[0x4];               // offset 0x0, size 0x4
    UnkSub80242CC4 sub;           // offset 0x4, size 0xC
    u32 field_0x10;               // offset 0x10, size 0x4
};

/**
 * @brief Child object held by Unk80242CC4
 */
struct UnkObj80242CC4 {
    u8 pad_00[0x40]; // offset 0x0, size 0x40
    u32 flags;       // offset 0x40, size 0x4
    u8 pad_44[0x4];  // offset 0x44, size 0x4
    u32 field_0x48;  // offset 0x48, size 0x4

    void clearFlag() {
        flags &= ~1;
    }

    void setFlag() {
        flags |= 1;
    }
};

// Declarations of functions defined in other units
extern "C" void fn_80240008(UnkObj80242CC4* pObj);
extern "C" void fn_8024002C(UnkObj80242CC4* pObj);
extern "C" void fn_80240074(UnkObj80242CC4* pObj);
extern "C" void fn_80240090(UnkObj80242CC4* pObj);

/**
 * @brief Sets a field of one of the child objects
 *
 * @param pUnk Object
 * @param index Child index
 * @param value Value to store
 */
extern "C" void fn_80242E4C(Unk80242CC4* pUnk, int index, u32 value) {
    pUnk->sub.pObj[index]->field_0x48 = value;
}

/**
 * @brief Clears the flag of both child objects
 *
 * @param pUnk Object
 */
extern "C" void fn_80242E60(Unk80242CC4* pUnk) {
    int i = 1;

    do {
        pUnk->sub.pObj[i]->clearFlag();
    } while (--i >= 0);
}

/**
 * @brief Sets the flag of both child objects
 *
 * @param pUnk Object
 */
extern "C" void fn_80242E88(Unk80242CC4* pUnk) {
    int i = 1;

    do {
        pUnk->sub.pObj[i]->setFlag();
    } while (--i >= 0);
}

/**
 * @brief Calls fn_80240008 on both child objects
 *
 * @param pUnk Object
 */
extern "C" void fn_80242EB0(Unk80242CC4* pUnk) {
    for (int i = 1; i >= 0; i--) {
        fn_80240008(pUnk->sub.pObj[i]);
    }
}

/**
 * @brief Calls fn_8024002C on both child objects
 *
 * @param pUnk Object
 */
extern "C" void fn_80242EF8(Unk80242CC4* pUnk) {
    for (int i = 1; i >= 0; i--) {
        fn_8024002C(pUnk->sub.pObj[i]);
    }
}

/**
 * @brief Sets a field and calls fn_80240074 on both child objects
 *
 * @param pUnk Object
 */
extern "C" void fn_80242F40(Unk80242CC4* pUnk) {
    pUnk->field_0x10 = 1;

    for (int i = 1; i >= 0; i--) {
        fn_80240074(pUnk->sub.pObj[i]);
    }
}

/**
 * @brief Calls fn_80240090 on both child objects
 *
 * @param pUnk Object
 */
extern "C" void fn_80242F90(Unk80242CC4* pUnk) {
    for (int i = 1; i >= 0; i--) {
        fn_80240090(pUnk->sub.pObj[i]);
    }
}
