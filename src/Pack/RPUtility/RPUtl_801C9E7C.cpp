#include <Pack/RPUtility.h>

#include <Pack/RPKernel.h>

#include <string.h>

nw4r::math::VEC2 lbl_804BF6D8;
nw4r::math::VEC2 lbl_804BF6E0;
nw4r::math::VEC3 lbl_804A4890;

/**
 * @brief Initializes the global vector defaults
 */
extern "C" void fn_801CB4C0() {
    lbl_804BF6D8.x = 1000.0f;
    lbl_804BF6D8.y = 1000.0f;
    lbl_804BF6E0.x = 1.0f;
    lbl_804BF6E0.y = 1.0f;
    lbl_804A4890.x = 100.0f;
    lbl_804A4890.y = 100.0f;
    lbl_804A4890.z = 0.0f;
}

/**
 * @brief Object operated on by this unit
 */
struct Unk801C9E7C {
    u8 pad00[0x8]; // at 0x0
    u32 unk8;      // at 0x8
};

/**
 * @brief Stores the specified flag in the object
 *
 * @param pObj Unknown object
 * @param flag Value to store
 */
extern "C" void fn_801CB0B8(Unk801C9E7C* pObj, u32 flag) {
    if (flag == 1) {
        pObj->unk8 = 1;
    } else {
        pObj->unk8 = 0;
    }
}

extern "C" void fn_801C4074(void* pObj);
extern char lbl_803C1B68[];

//! Layout-animation object with four float pairs
struct Unk801CB3B8 {
    void* mpVTable;    // at 0x0
    u8 pad04[0x84];    // at 0x4
    f32 m88;           // at 0x88
    f32 m8C;           // at 0x8C
    u8 pad90[0x80];    // at 0x90
    f32 m110;          // at 0x110
    f32 m114;          // at 0x114
    u8 pad118[0x80];   // at 0x118
    f32 m198;          // at 0x198
    f32 m19C;          // at 0x19C
    u8 pad1A0[0x84];   // at 0x1A0
    f32 m224;          // at 0x224
    f32 m228;          // at 0x228
};

/**
 * @brief Constructs the layout-animation object
 *
 * @param pObj Object to construct
 */
extern "C" Unk801CB3B8* fn_801CB3B8(Unk801CB3B8* pObj) {
    fn_801C4074(pObj);
    pObj->mpVTable = lbl_803C1B68;
    pObj->m88 = 0.0f;
    pObj->m8C = 0.0f;
    pObj->m110 = 0.0f;
    pObj->m114 = 0.0f;
    pObj->m198 = 0.0f;
    pObj->m19C = 0.0f;
    pObj->m224 = 0.0f;
    pObj->m228 = 0.0f;
    return pObj;
}

//! Object with layout pointers used by the update helpers
struct Unk801CB0D8 {
    u8 pad00[0x4];     // at 0x0
    void* m4;          // at 0x4
    s32 m8;            // at 0x8
    s32 mC;            // at 0xC
    s32 m10;           // at 0x10
    s32 m14;           // at 0x14
    s32 m18;           // at 0x18
    s32 m1C;           // at 0x1C
    u8 m20;            // at 0x20
    char mName0[0x87]; // at 0x21
    u8 mA8;            // at 0xA8
    char mName1[0x87]; // at 0xA9
    u8 m130;           // at 0x130
    char mName2[0x87]; // at 0x131
    void* m1B8[1];     // at 0x1B8
    u8 pad1BC[0x68];   // at 0x1BC
    f32 m224;          // at 0x224
    f32 m228;          // at 0x228
    f32 m22C;          // at 0x22C
    f32 m230;          // at 0x230
    f32 m234;          // at 0x234
    f32 m238;          // at 0x238
    f32 m23C;          // at 0x23C
    u8 m240;           // at 0x240
    u8 m241;           // at 0x241
    u8 pad242[0x2];    // at 0x242
    s32 m244;          // at 0x244
    s32 m248;          // at 0x248
    RPSysLayout* m24C; // at 0x24C
};

extern char lbl_80383948[];

//! Name entry: a flag byte followed by a 100-byte text buffer
struct Name101 {
    u8 flag;       // at 0x0
    char text[100]; // at 0x1
};

//! Animation state snapped back into the object when a fade ends
struct AnimState {
    f32 m00; // at 0x0
    f32 m04; // at 0x4
    f32 m08; // at 0x8
    f32 m0C; // at 0xC
    f32 m10; // at 0x10
    f32 m14; // at 0x14
    f32 m18; // at 0x18
    u8 m1C;  // at 0x1C
    u8 m1D;  // at 0x1D
};

//! Pane-like object animated by the layout state machine
struct Unk801CA18CPane {
    u8 pad00[0x2C]; // at 0x0
    f32 m2C;        // at 0x2C
    f32 m30;        // at 0x30
    f32 m34;        // at 0x34
    u8 pad38[0xC];  // at 0x38
    f32 m44;        // at 0x44
    f32 m48;        // at 0x48
    f32 m4C;        // at 0x4C
    f32 m50;        // at 0x50
    u8 pad54[0x60]; // at 0x54
    u8 mB4;         // at 0xB4
};


/**
 * @brief Computes the fade alpha for the current layout state
 *
 * @param pObj Unknown object
 */
extern "C" s32 fn_801C9E7C(Unk801CB0D8* pObj) {
    s32 alpha = 0xFF;

    switch (pObj->m18) {
    case 1:
        if (pObj->m1C > 0) {
            alpha = (s32)(255.0f * ((f32)(pObj->m1C - 1) / (f32)pObj->m1C));
            pObj->m1C = pObj->m1C - 1;
        }
        break;
    case 2:
        if (pObj->m1C > 0) {
            alpha = (s32)(255.0f * ((f32)(pObj->m1C - 1) / (f32)pObj->m1C));
            pObj->m1C = pObj->m1C - 1;
        } else {
            pObj->m18 = 1;
            pObj->m14 = 1;
            pObj->m20 = 0;
            strcpy(pObj->mName0, lbl_80383948);
            pObj->mA8 = 0;
            strcpy(pObj->mName1, lbl_80383948);
        }
        break;
    case 3:
        if (pObj->m1C < 0) {
            alpha = (s32)(255.0f * ((f32)(pObj->m1C + 1) / (f32)(pObj->m1C - 1)));
            pObj->m1C = pObj->m1C + 1;
        } else {
            pObj->m18 = 1;
            pObj->m1C = 0;

            Name101 tmp = *(Name101*)((u8*)pObj + 0x130);
            pObj->mA8 = tmp.flag;
            strcpy(pObj->mName1, tmp.text);

            *(AnimState*)((u8*)pObj + 0x110) =
                *(AnimState*)((u8*)pObj + 0x198);
        }
        break;
    }

    return alpha;
}

/** 
 * @brief Advances the layout animation state
 *
 * @param pObj Unknown object
 * @param value Window index
 */
extern "C" void fn_801CA18C(Unk801CB0D8* pObj, s32 value) {
    f32 cur[3];
    f32 limit[2];
    f32 zero[2] = { 0.0f, 0.0f };

    s32 frame = pObj->m244 + 1;
    pObj->m244 = frame;

    if (frame < 0 || frame > pObj->m248) {
        frame = 0;
        pObj->m244 = 0;
    }

    s32 half = pObj->m248 / 2;
    if (frame > half) {
        frame -= pObj->m248;
    }

    f32 frameF = (f32)frame;
    f32 halfF = (f32)half;

    Unk801CA18CPane* pPane = (Unk801CA18CPane*)pObj->m1B8[value];

    if (pObj->m14 == 1) {
        pPane->mB4 = (u8)fn_801C9E7C(pObj);
    }

    pObj->m23C = -30.0f;

    cur[0] = pObj->m234;
    cur[1] = pObj->m238;
    cur[2] = pObj->m23C;
    limit[0] = pPane->m44;
    limit[1] = pPane->m48;

    if (pObj->m240 == 0) {
        cur[0] = pObj->m234 + (-(pObj->m224 * 0.5f * pObj->m22C) / limit[0]);
    } else if (pObj->m240 == 1) {
        zero[0] = pObj->m234;
    } else {
        cur[0] = pObj->m234 + ((pObj->m224 * 0.5f * pObj->m22C) / limit[0]);
    }

    if (pObj->m241 == 0) {
        cur[1] = pObj->m238 + (-(pObj->m228 * 0.5f * pObj->m230) / limit[1]);
    } else if (pObj->m241 == 1) {
        zero[1] = pObj->m238;
    } else {
        cur[1] = pObj->m238 + ((pObj->m228 * 0.5f * pObj->m230) / limit[1]);
    }

    pPane->m2C = cur[0];
    pPane->m30 = cur[1];
    pPane->m34 = cur[2];

    pPane->m4C = (pObj->m224 * pObj->m22C) / limit[0];
    pPane->m50 = (pObj->m228 * pObj->m230) / limit[1];
}

//! Animation frame values read from the animation data
struct AnimValues {
    f32 m00; // at 0x0
    f32 m04; // at 0x4
    f32 m08; // at 0x8
    f32 m0C; // at 0xC
    f32 m10; // at 0x10
    f32 m14; // at 0x14
    f32 m18; // at 0x18
    f32 m1C; // at 0x1C
    f32 m20; // at 0x20
    f32 m24; // at 0x24
    f32 m28; // at 0x28
    f32 m2C; // at 0x2C
};

//! Animation data applied to the layout state
struct Unk801CA3DCData {
    u8 pad00[0x4C];     // at 0x0
    f32 m4C;            // at 0x4C
    f32 m50;            // at 0x50
    u8 pad54[0x30];     // at 0x54
    AnimValues mValues; // at 0x84
    u8 padB4[0x2];      // at 0xB4
    u8 mB6;             // at 0xB6
    char mName[0x100];  // at 0xB8
};

//! Layout animation state object
struct Unk801CA3DC {
    u8 pad00[0x8];     // at 0x0
    s32 m8;            // at 0x8
    s32 mC;            // at 0xC
    s32 m10;           // at 0x10
    s32 m14;           // at 0x14
    s32 m18;           // at 0x18
    s32 m1C;           // at 0x1C
    Name101 mName0;    // at 0x20
    u8 pad85[0x3];     // at 0x85
    AnimState mState0; // at 0x88
    Name101 mName1;    // at 0xA8
    u8 pad10D[0x3];    // at 0x10D
    AnimState mState1; // at 0x110
    Name101 mName2;    // at 0x130
    AnimState mState2; // at 0x198
    void* m1B8[1];     // at 0x1B8
    Name101 mName3;    // at 0x1BC
    AnimState mState3; // at 0x224
    s32 m244;          // at 0x244
    s32 m248;          // at 0x248
    RPSysLayout* m24C; // at 0x24C
};

/**
 * @brief Copies the animation frame values of the data into a state
 *
 * @param rState Destination state
 * @param pData Animation data
 */
static inline void SetState(AnimState& rState, Unk801CA3DCData* pData) {
    AnimValues values = pData->mValues;

    rState.m00 = pData->m4C;
    rState.m04 = pData->m50;
    rState.m10 = values.m0C;
    rState.m14 = values.m1C;
    rState.m08 = values.m00;
    rState.m0C = values.m14;
    rState.m1C = pData->mB6 % 3;
    rState.m1D = pData->mB6 / 3;
}

// TODO(fork): 30.76% big: control flow and field mapping are in place, the
// 0x880-byte frame (retail) and the per-branch two-step copies still differ.
/**
 * @brief Applies one animation frame of the data to the layout state
 *
 * @param pObj Layout state object
 * @param pData Animation data
 */
extern "C" void fn_801CA3DC(Unk801CA3DC* pObj, Unk801CA3DCData* pData) {
    if (pObj->m1B8[0] == NULL) {
        return;
    }

    if (pObj->m8 != 1 && pObj->m18 != 2) {
        return;
    }

    if (pObj->m14 != 1) {
        pObj->mName3.flag = 1;
        strcpy(pObj->mName3.text, pData->mName);
        SetState(pObj->mState3, pData);
        return;
    }

    {
        Name101 name1 = pObj->mName1;
        Name101 nameTmp = name1;
        AnimState state1 = pObj->mState1;

        if (nameTmp.flag != 0 && pObj->m18 == 2) {
            pObj->mName2.flag = 1;
            strcpy(pObj->mName2.text, pData->mName);
            SetState(pObj->mState2, pData);
            pObj->mName3 = pObj->mName1;
            pObj->mState3 = state1;
            return;
        }
    }

    {
        Name101 nameTmp = pObj->mName1;
        AnimState stateTmp = pObj->mState1;

        if (nameTmp.flag != 0 &&
            strcmp(pData->mName, pObj->mName1.text) == 0) {
            pObj->m1C = 0;

            Name101 name = pObj->mName1;
            AnimState state = pObj->mState1;

            pObj->mName0 = name;
            pObj->mState0 = state;
            pObj->mName1.flag = 1;
            strcpy(pObj->mName1.text, pData->mName);
            SetState(pObj->mState1, pData);

            pObj->mName3 = pObj->mName1;
            pObj->mState3 = pObj->mState0;
        }
    }

    if (pObj->m18 == 1) {
        pObj->mName1.flag = 1;
        strcpy(pObj->mName1.text, pData->mName);
        SetState(pObj->mState1, pData);

        if (pObj->m1C > 0) {
            Name101 name = pObj->mName0;
            if (name.flag != 0) {
                pObj->mName3 = pObj->mName0;
                pObj->mState3 = pObj->mState0;
                return;
            }
        }

        pObj->mName3 = pObj->mName1;
        pObj->mState3 = pObj->mState1;
        return;
    }

    {
        Name101 name = pObj->mName1;
        AnimState state = pObj->mState1;

        if (name.flag != 0 && pObj->m18 == 3) {
            pObj->mName3.flag = 1;
            strcpy(pObj->mName3.text, pData->mName);
            SetState(pObj->mState3, pData);

            pObj->mName1.flag = 1;
            strcpy(pObj->mName1.text, pData->mName);
            SetState(pObj->mState1, pData);

            pObj->mName2.flag = 1;
            strcpy(pObj->mName2.text, pData->mName);
            SetState(pObj->mState2, pData);
            return;
        }
    }

    pObj->mName3.flag = 1;
    strcpy(pObj->mName3.text, pData->mName);
    SetState(pObj->mState3, pData);
}

/**
 * @brief Draws the layout when the scene is in a drawable state
 *
 * @param pObj Unknown object
 */
static u32 IsHidden(Unk801CB0D8* pObj) {
    for (int i = 0; i < 1; i++) {
        if (pObj->m1B8[i] == 0) {
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_801CB0D8(Unk801CB0D8* pObj) {
    if (IsHidden(pObj)) {
        return;
    }
    if (pObj->m8 == 1 || pObj->m18 == 2) {
        pObj->m24C->draw();
    }
}

/**
 * @brief Advances the layout state machine and recalculates the layout
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801CB11C(Unk801CB0D8* pObj) {
    if (IsHidden(pObj)) {
        return;
    }

    if (pObj->m14 == 1) {
        if (pObj->mC == 1 && pObj->m8 == 0) {
            pObj->m18 = 2;
            pObj->m1C = 0;
        } else if (pObj->m8 == 1 && pObj->mC == 0) {
            pObj->m18 = 3;
            pObj->m1C = 0;
        }
    }

    if (pObj->m8 == 1 || (u32)(pObj->m18 - 2) <= 1) {
        fn_801CA18C(pObj, pObj->m10);
    }

    pObj->m24C->calc();
    pObj->mC = pObj->m8;
}

//! Layout pane wrapper (only the flags byte is used here)
struct RPUtlLytPane {
    u8 pad[0xB7];
    u8 mFlags; // at 0xB7
};

extern "C" void fn_801C4034(void* pAccessor, const char* pName,
                           void* pResource);
extern char lbl_80383948[];

/**
 * @brief Creates the layout and binds the window and pane
 *
 * @param pObj Unknown object
 * @param pAccessor Layout resource accessor
 */
extern "C" void fn_801CB418(Unk801CB0D8* pObj, void* pAccessor) {
    fn_801C4034(pAccessor, lbl_80383948 + 0x6, pObj->m4);
    pObj->m24C = RPSysLayout::create(
        NULL, reinterpret_cast<RPSysLytResAccessor*>(pObj->m4),
        lbl_80383948 + 0x18);
    pObj->m1B8[0] = pObj->m24C->findWindow(lbl_80383948 + 0x2F);

    if (!IsHidden(pObj)) {
        RPUtlLytPane* pPane =
            reinterpret_cast<RPUtlLytPane*>(pObj->m24C->findPane(
                lbl_80383948 + 0x3B));
        pPane->mFlags = (pPane->mFlags & 0xFB) | 4;
    }
}

/**
 * @brief Resets the layout animation object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801CB1F8(Unk801CB0D8* pObj) {
    if (IsHidden(pObj)) {
        return;
    }

    pObj->m8 = 0;

    if (!IsHidden(pObj)) {
        pObj->m10 = 0;

        RPUtlLytPane* pPane =
            reinterpret_cast<RPUtlLytPane*>(pObj->m1B8[0]);
        pPane->mFlags &= 0xFE;

        pPane = reinterpret_cast<RPUtlLytPane*>(pObj->m1B8[pObj->m10]);
        pPane->mFlags = (pPane->mFlags & 0xFE) | 1;
    }

    pObj->m224 = lbl_804BF6D8.x;
    pObj->m228 = lbl_804BF6D8.y;
    pObj->m22C = lbl_804BF6E0.x;
    pObj->m230 = lbl_804BF6E0.y;
    pObj->m234 = lbl_804A4890.x;
    pObj->m238 = lbl_804A4890.y;
    pObj->m23C = lbl_804A4890.z;
    pObj->m244 = 0;
    pObj->m248 = 0x23;
    pObj->mC = 0;
    pObj->m14 = 1;
    pObj->m20 = 0;
    strcpy(pObj->mName0, lbl_80383948);
    pObj->mA8 = 0;
    strcpy(pObj->mName1, lbl_80383948);

    nw4r::ut::Color color;
    color.Set(0xFF, 0xFF, 0xFF, 0xFF);

    pObj->m18 = 1;
    pObj->m1C = 0;

    reinterpret_cast<nw4r::lyt::Window*>(pObj->m1B8[0])->SetVtxColor(
        0, color);

    pObj->mA8 = 0;
    strcpy(pObj->mName1, lbl_80383948);
    pObj->m20 = 0;
    strcpy(pObj->mName0, lbl_80383948);
    pObj->m130 = 0;
    strcpy(pObj->mName2, lbl_80383948);
}
