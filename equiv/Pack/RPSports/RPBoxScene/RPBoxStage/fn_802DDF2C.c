#include <Pack/types_pack.h>

// Extern Functions
extern "C" void* __ct__11Unk803C18A0Fv(void* pObj);

// Extern Data
extern u32 lbl_803C8DD0[];
extern u32 lbl_803C9058[];
extern u32 lbl_803C9064[];
extern u32 lbl_803C9070[];
extern const f32 lbl_804C4E10;

/**
 * @brief Sub-object of the boxing stage (0x1C bytes)
 *
 * fabricated: the class has no symbol; every field is one the constructor
 * writes. The constructor fills three of them, at 0x28, 0x50 and 0x78.
 */
struct Unk802DDF2C_Part {
    u32 mVtbl;  // at 0x00
    s32 mUnk04; // at 0x04
    s32 mUnk08; // at 0x08
    s32 mUnk0C; // at 0x0C
    f32 mUnk10; // at 0x10
    f32 mUnk14; // at 0x14
};

/**
 * @brief Boxing stage constructed by fn_802DDF2C
 *
 * fabricated: the class has no symbol; only the fields this constructor
 * writes are named. The byte at 0x18 is the running flag, set from `mode`
 * after the rest of the object is filled, and the four zero words after the
 * last part are cleared beside it, from the same zero.
 *
 * The untyped gaps keep their size from the retail object: the three parts sit
 * at 0x28, 0x50 and 0x78, each 0x1C bytes long.
 */
struct Unk802DDF2C {
    u32 mVtbl;              // at 0x00
    u8 mUnk04[0x18 - 0x04]; // at 0x04
    u8 mRunning;            // at 0x18
    u8 mUnk19[0x28 - 0x19]; // at 0x19
    Unk802DDF2C_Part mPart1; // at 0x28
    u8 mUnk44[0x50 - 0x44];  // at 0x44
    Unk802DDF2C_Part mPart2; // at 0x50
    u8 mUnk6C[0x78 - 0x6C];  // at 0x6C
    Unk802DDF2C_Part mPart3; // at 0x78
    u32 mUnk94;              // at 0x94
    u32 mUnk98;              // at 0x98
    u32 mUnk9C;              // at 0x9C
    u32 mUnkA0;              // at 0xA0
};

/**
 * @brief Constructs a boxing stage: the debug stub base and its three parts
 *
 * @param pObj Object to construct
 * @param mode Mode; a non-zero mode marks the object as running
 * @return The constructed object
 */
extern "C" Unk802DDF2C* fn_802DDF2C(Unk802DDF2C* pObj, s32 mode) {
    const f32 zero = lbl_804C4E10;
    Unk802DDF2C_Part* pPart = &pObj->mPart1;

    __ct__11Unk803C18A0Fv(pObj);

    pObj->mVtbl = (u32)lbl_803C8DD0;
    pObj->mRunning = 0;

    pPart->mVtbl = (u32)lbl_803C9070;
    pPart->mUnk04 = -1;
    pPart->mUnk08 = -1;
    pPart->mUnk0C = -1;
    pPart->mUnk10 = zero;
    pPart->mUnk14 = zero;

    pPart = &pObj->mPart2;
    pPart->mVtbl = (u32)lbl_803C9064;
    pPart->mUnk04 = -1;
    pPart->mUnk08 = -1;
    pPart->mUnk0C = -1;
    pPart->mUnk10 = zero;
    pPart->mUnk14 = zero;

    pPart = &pObj->mPart3;
    pPart->mVtbl = (u32)lbl_803C9058;
    pPart->mUnk04 = -1;
    pPart->mUnk08 = -1;
    pPart->mUnk0C = -1;
    pPart->mUnk10 = zero;
    pPart->mUnk14 = zero;

    {
        u16 flags = mode == 0;

        pObj->mRunning = flags;
        pObj->mUnk94 = flags;
        pObj->mUnk98 = flags;
        pObj->mUnk9C = flags;
        pObj->mUnkA0 = flags;
    }

    return pObj;
}
