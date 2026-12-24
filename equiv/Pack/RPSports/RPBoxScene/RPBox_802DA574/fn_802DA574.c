// Behaviour-equivalent tier: one frame of the animation state machine of a boxer scene
// object - a timer, a requested/previous state and a switch over the current state that
// arms, resets or blends six animation tracks. Clean C for one function of
// RPBox_802DA574; not a match, not linked.
#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_80300268(void* pObj, s32 enable);

// Extern Data
extern "C" f32 lbl_804BDC30;
extern "C" f32 lbl_804C4E10;
extern "C" f32 lbl_804C4E14;

/**
 * @brief One animation track driven by the state machine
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
 * @brief Clamps a track's state and arms it with a value
 */
static inline void SetState(Unk802DA574State* pState, s32 value) {
    if (pState->unk5C >= value) {
        pState->unk5C = value;
    }
    pState->unk28 = 1;
    pState->unk48 = lbl_804C4E14;
}

/**
 * @brief Resets a track when it holds the given id
 */
static inline void ResetState(Unk802DA574State* pState, s32 id, f32 value) {
    if (pState->unk5C == id) {
        pState->unk28 = 0;
        pState->unk5C = 8;
        pState->unk48 = value;
    }
}

/**
 * @brief Forces a track to a state and a blend value
 */
static inline void ForceState(Unk802DA574State* pState, f32 value) {
    pState->unk28 = 0;
    pState->unk5C = 8;
    pState->unk48 = value;
}

/**
 * @brief Interpolates from @p from to @p to
 *
 * The order is retail's: @p to is scaled first and the second product is fused
 * into the add.
 */
static inline f32 Lerp(f32 from, f32 to, f32 t) {
    return to * t + from * (lbl_804C4E14 - t);
}

/**
 * @brief Runs the state machine of the scene object
 *
 * @param pObj Scene object
 */
extern "C" void fn_802DA574(Unk802DA574* pObj) {
    f32 step = lbl_804BDC30;
    s32 requested = pObj->unk98;

    pObj->unkA8 = pObj->unkA4;

    if (requested != -1) {
        if (requested != pObj->unk94) {
            pObj->unk9C = pObj->unk94;
            pObj->unk94 = requested;
        }
        pObj->unk98 = -1;
    }

    if (pObj->unk94 != pObj->unk9C) {
        pObj->unkA0 = pObj->unk9C;
        pObj->unkA8 = lbl_804C4E10;
        pObj->unkA4 = lbl_804C4E10;
        pObj->unkAC = 0;
    } else {
        pObj->unkA4 += step;
    }

    f32 timer = pObj->unkA4;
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
    case 4:
        if (timer == lbl_804C4E10) {
            ResetState(pObj->unkE8, 1, pObj->unk1F4);
            ResetState(pObj->unkEC, 1, pObj->unk1F4);
        }
        break;
    case 5: {
        f32 blend = Lerp(pObj->unk1EC, pObj->unk1F0, pObj->unkD8->unk1C);
        Unk802DA574State* tracks[6] = {pObj->unkE0, pObj->unkE4, pObj->unkE8,
                                      pObj->unkEC, pObj->unkF0, pObj->unkF4};

        for (s32 i = 0; i < 6; i++) {
            ForceState(tracks[i], blend);
        }
        fn_80300268(pObj->unkF0, 1);
        fn_80300268(pObj->unkF4, 1);
        pObj->unk98 = 0;
        break;
    }
    case 6: {
        f32 blend = Lerp(pObj->unk1EC, pObj->unk1F0, pObj->unkD8->unk1C);

        ForceState(pObj->unkE8, blend);
        ForceState(pObj->unkEC, blend);
        break;
    }
    case 7: {
        Unk802DA574State* tracks[6] = {pObj->unkE0, pObj->unkE4, pObj->unkE8,
                                      pObj->unkEC, pObj->unkF0, pObj->unkF4};

        for (s32 i = 0; i < 6; i++) {
            tracks[i]->unk28 = 0;
            tracks[i]->unk4C = lbl_804C4E10;
        }
        pObj->unk98 = 0;
        break;
    }
    default:
        break;
    }
}
