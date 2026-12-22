#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

// Forward declarations
struct UnkElem80242CC4;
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
    u8 pad_00[0x14];                    // offset 0x0, size 0x14
    UnkElem80242CC4* mpElems[11];        // offset 0x14, size 0x2C
    u32 flags;                          // offset 0x40, size 0x4
    s32 field_0x44;                     // offset 0x44, size 0x4
    s32 field_0x48;                     // offset 0x48, size 0x4
    s32 field_0x4C;                     // offset 0x4C, size 0x4

    void clearFlag() {
        flags &= ~1;
    }

    void setFlag() {
        flags |= 1;
    }
};

/**
 * @brief Element processed by fn_80242CC4
 */
struct UnkElem80242CC4 {
    u8 pad_00[0x5];      // offset 0x0, size 0x5
    u8 field_0x5;        // offset 0x5, size 0x1
    u16 field_0x6;       // offset 0x6, size 0x2
    s16 field_0x8;       // offset 0x8, size 0x2
    u8 pad_0A[0x14 - 0xA]; // offset 0xA, size 0xA
    f32 field_0x14;      // offset 0x14, size 0x4
};

// Declarations of functions defined in other units
extern "C" void fn_80240008(UnkObj80242CC4* pObj);
extern "C" void fn_8024002C(UnkObj80242CC4* pObj);
extern "C" void fn_80240074(UnkObj80242CC4* pObj);
extern "C" void fn_80240090(UnkObj80242CC4* pObj);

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

extern "C" void fn_80242E4C(Unk80242CC4* pUnk, int index, u32 value) {
    pUnk->sub.pObj[index]->field_0x48 = value;
}

// TODO(fork): 99.18% registers: the instructions match one for one; only the
// outer-loop counter, the context pointer and the child pointer are coloured
// differently (r26/r27/r28 rotate).
// TODO(fork): 99.98% other: every instruction matches one for one; only the
// first address of the walk pointer is split differently (retail keeps
// &pUnk->sub in the register and loads at +0x8, we fold it into the init).
/**
 * @brief Advances the element tables of both child objects
 *
 * @param pUnk Object
 */
extern "C" void fn_80242CC4(Unk80242CC4* pUnk) {
    UnkObj80242CC4* pObj;
    UnkObj80242CC4** ppObj = &pUnk->sub.pObj[1];
    s32 i;

    for (i = 1; i >= 0; i -= 1) {
        pObj = *ppObj;

        while (pObj->field_0x48 > pObj->field_0x4C) {
            UnkElem80242CC4* pElem = pObj->mpElems[pObj->field_0x48];

            pElem->field_0x14 = (f32)pElem->field_0x8;
            pElem->field_0x5 = 0;
            pElem->field_0x6 = 1;

            pObj->field_0x4C++;
            pObj->flags |= 8;

            if (pObj->field_0x44 == 0) {
                RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x29);
            } else {
                RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x2A);
            }
        }

        ppObj -= 1;
    }
}
