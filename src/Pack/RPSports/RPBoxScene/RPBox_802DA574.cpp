#include <Pack/types_pack.h>

//! Interpolates between two values
static inline f32 Lerp(f32 a, f32 b, f32 t) {
    return a * (1.0f - t) + b * t;
}

// Extern Functions
extern "C" void fn_80300268(void* pObj, s32 enable);

// Extern Data
extern "C" f32 lbl_804BDC30;

/**
 * @brief Animation state of one of the objects driven by this unit
 */
struct Unk802DA574State {
    u8 pad00[0x28];        // at 0x00
    u32 unk28;             // at 0x28
    u8 pad2C[0x48 - 0x2C];  // at 0x2C
    f32 unk48;             // at 0x48
    f32 unk4C;             // at 0x4C
    u8 pad50[0x5C - 0x50];  // at 0x50
    s32 unk5C;             // at 0x5C
};

/**
 * @brief Input object read by the state machine
 */
struct Unk802DA574Input {
    u8 pad00[0x268];  // at 0x00
    u32 unk268;       // at 0x268
};

/**
 * @brief Interpolation parameter object
 */
struct Unk802DA574Param {
    u8 pad00[0x1C];  // at 0x00
    f32 unk1C;       // at 0x1C
};

/**
 * @brief Object of the functions of this unit
 */
struct Unk802DA574 {
    u8 pad00[0x94];        // at 0x00
    s32 unk94;             // at 0x94
    s32 unk98;             // at 0x98
    s32 unk9C;             // at 0x9C
    s32 unkA0;             // at 0xA0
    f32 unkA4;             // at 0xA4
    f32 unkA8;             // at 0xA8
    s32 unkAC;             // at 0xAC
    u8 padB0[0xC4 - 0xB0];  // at 0xB0
    Unk802DA574Input* unkC4;  // at 0xC4
    u8 padC8[0xD8 - 0xC8];  // at 0xC8
    Unk802DA574Param* unkD8;  // at 0xD8
    u8 padDC[0xE0 - 0xDC];  // at 0xDC
    Unk802DA574State* unkE0;  // at 0xE0
    Unk802DA574State* unkE4;  // at 0xE4
    Unk802DA574State* unkE8;  // at 0xE8
    Unk802DA574State* unkEC;  // at 0xEC
    Unk802DA574State* unkF0;  // at 0xF0
    Unk802DA574State* unkF4;  // at 0xF4
    u8 padF8[0x1EC - 0xF8];  // at 0xF8
    f32 unk1EC;             // at 0x1EC
    f32 unk1F0;             // at 0x1F0
    f32 unk1F4;             // at 0x1F4
};

/**
 * @brief Clamps the state and arms it with a value
 */
static inline void SetState(Unk802DA574State* pState, s32 value) {
    if (pState->unk5C >= value) {
        pState->unk5C = value;
    }
    pState->unk28 = 1;
    pState->unk48 = 1.0f;
}

/**
 * @brief Resets the state when it holds the given id
 */
static inline void ResetState(Unk802DA574State* pState, s32 id, f32 value) {
    if (pState->unk5C == id) {
        pState->unk28 = 0;
        pState->unk5C = 8;
        pState->unk48 = value;
    }
}

/**
 * @brief Runs the state machine of the scene object
 *
 * @param pObj Scene object
 */
// TODO(fork): 99.5% registers: retail re-reads 0x94 for the previous-state store (we reuse the
// switch's load) and keeps that value in r0; every other instruction matches.
extern "C" void fn_802DA574(Unk802DA574* pObj) {
    s32 mode = pObj->unk98;
    f32 step = lbl_804BDC30;

    pObj->unkA8 = pObj->unkA4;

    if (mode != -1) {
        if (mode != pObj->unk94) {
            pObj->unk9C = pObj->unk94;
            pObj->unk94 = mode;
        }
        pObj->unk98 = -1;
    }

    if (pObj->unk94 != pObj->unk9C) {
        pObj->unkA0 = pObj->unk9C;
        pObj->unkA8 = 0.0f;
        pObj->unkA4 = 0.0f;
        pObj->unkAC = 0;
    } else {
        pObj->unkA4 += step;
    }

    f32 cur = pObj->unkA4;
    pObj->unk9C = pObj->unk94;

    switch (pObj->unk94) {
    case 1:
        SetState(pObj->unkE0, 3);
        SetState(pObj->unkE4, 3);
        break;
    case 2:
        if (pObj->unkC4->unk268 & 1) {
            fn_80300268(pObj->unkF0, 0);
            fn_80300268(pObj->unkF4, 0);
        }
        if (pObj->unkC4->unk268 & 2) {
            SetState(pObj->unkE4, 1);
        }
        if (pObj->unkC4->unk268 & 4) {
            SetState(pObj->unkE0, 1);
        }
        if (pObj->unkC4->unk268 & 8) {
            SetState(pObj->unkE8, 1);
            SetState(pObj->unkEC, 1);
        } else {
            ResetState(pObj->unkE8, 1, pObj->unk1F4);
            ResetState(pObj->unkEC, 1, pObj->unk1F4);
        }
        break;
    case 4:
        if (cur != 0.0f) {
            break;
        }
        ResetState(pObj->unkE8, 1, pObj->unk1F4);
        ResetState(pObj->unkEC, 1, pObj->unk1F4);
        break;
    case 3:
        if (!(pObj->unkC4->unk268 & 1)) {
            fn_80300268(pObj->unkF0, 1);
            fn_80300268(pObj->unkF4, 1);
        }
        if (!(pObj->unkC4->unk268 & 2)) {
            ResetState(pObj->unkE4, 1, pObj->unk1F4);
        }
        if (!(pObj->unkC4->unk268 & 4)) {
            ResetState(pObj->unkE0, 1, pObj->unk1F4);
        }
        if (!(pObj->unkC4->unk268 & 8)) {
            ResetState(pObj->unkE8, 1, pObj->unk1F4);
            ResetState(pObj->unkEC, 1, pObj->unk1F4);
        }
        break;
    case 5: {
        f32 t = pObj->unkD8->unk1C;
        f32 f = Lerp(pObj->unk1EC, pObj->unk1F0, t);
        Unk802DA574State* pState;

        pState = pObj->unkE0;
        pState->unk28 = 0;
        pState->unk5C = 8;
        pState->unk48 = f;
        pState = pObj->unkE4;
        pState->unk28 = 0;
        pState->unk5C = 8;
        pState->unk48 = f;
        pState = pObj->unkE8;
        pState->unk28 = 0;
        pState->unk5C = 8;
        pState->unk48 = f;
        pState = pObj->unkEC;
        pState->unk28 = 0;
        pState->unk5C = 8;
        pState->unk48 = f;
        pState = pObj->unkF0;
        pState->unk28 = 0;
        pState->unk5C = 8;
        pState->unk48 = f;
        pState = pObj->unkF4;
        pState->unk28 = 0;
        pState->unk5C = 8;
        pState->unk48 = f;

        fn_80300268(pObj->unkF0, 1);
        fn_80300268(pObj->unkF4, 1);
        pObj->unk98 = 0;
        break;
    }
    case 6: {
        f32 t = pObj->unkD8->unk1C;
        f32 f = Lerp(pObj->unk1EC, pObj->unk1F0, t);
        Unk802DA574State* pState;

        pState = pObj->unkE8;
        pState->unk28 = 0;
        pState->unk5C = 8;
        pState->unk48 = f;
        pState = pObj->unkEC;
        pState->unk28 = 0;
        pState->unk5C = 8;
        pState->unk48 = f;
        break;
    }
    case 7: {
        Unk802DA574State* pState;
        f32 zero = 0.0f;

        pState = pObj->unkE0;
        pState->unk28 = 0;
        pState->unk4C = zero;
        pState = pObj->unkE4;
        pState->unk28 = 0;
        pState->unk4C = zero;
        pState = pObj->unkE8;
        pState->unk28 = 0;
        pState->unk4C = zero;
        pState = pObj->unkEC;
        pState->unk28 = 0;
        pState->unk4C = zero;
        pState = pObj->unkF0;
        pState->unk28 = 0;
        pState->unk4C = zero;
        pState = pObj->unkF4;
        pState->unk28 = 0;
        pState->unk4C = zero;
        pObj->unk98 = 0;
        break;
    }
    default:
        break;
    }
}
