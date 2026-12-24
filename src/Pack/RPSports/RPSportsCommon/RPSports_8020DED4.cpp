#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsButtonA.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_8020F96C.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPUtility/RPUtlRandom.h>

#include <revolution/GX.h>
#include <revolution/OS/OSTime.h>

// Extern Functions
extern "C" u16 fn_80209380();
extern "C" u16 fn_80209320();
extern "C" u16 fn_802090F4(u32 arg);
extern "C" u16 fn_802091B0(u32 arg);
extern "C" void fn_802095D0(s32 arg);
extern "C" u32 fn_8020E994(void* pObj);
extern "C" void fn_8021431C(void* pObj);
extern "C" void fn_802143E8();
extern "C" void fn_8020D6E0(void* pObj, u8 arg);
extern "C" void fn_8020D0EC(void* pObj, u8 arg);
extern "C" void fn_8020BC40(void* pObj, u8 arg);
extern "C" u32 fn_8020943C(u16 arg);
extern "C" u8 fn_80209294(s32 year, s32 month);
extern "C" void fn_8020B634(void* pObj, u32 arg);
extern "C" void fn_802096D4(u16 arg1, int arg2, u16* pOut);
extern "C" void* lbl_804BF760;

/**
 * @brief Forwards to the layout draw routine
 */
extern "C" void fn_8020F81C(Unk803C36C8* pObj) {
    pObj->mpUnk94->draw();
}

/**
 * @brief Forwards to a helper with the object's mode
 */
extern "C" void fn_8020F808(Unk803C36C8* pObj) {
    fn_8020D6E0(pObj->mpUnk314, pObj->mUnk74);
}

extern "C" const char lbl_8038AB50[];

/**
 * @brief Starts the system sound effect of the event
 *
 * @param pObj Object
 * @param rPos Position of the event
 */
// Retail materialises rPos as a POD copy into the outgoing argument area and
// never reads it back; the member read below is what keeps that copy, so the
// original use of the position is still unknown.
extern "C" void fn_8020F718(void* pObj, const nw4r::math::VEC2& rPos) {
    (void)pObj;
    nw4r::math::_VEC2 pos = rPos;
    (void)pos.x;
    const char* pName = &lbl_8038AB50[0x3B0];
    RPSndAudioMgr::instance()->startSystemSe(pName);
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
extern "C" void fn_8020F7C0(Unk803C36C8* pObj) {
    fn_8020D0EC(pObj->mpUnk314, pObj->mUnk74);
    fn_8020BC40(pObj->mpUnk314, pObj->mUnk74);
}

/**
 * @brief One 0x10-byte initialised slot
 */
struct Unk8020F120Slot { // fabricated: the real type is not identified
    u32 unk00;    // at 0x0
    u8 unk04;     // at 0x4
    u8 pad05[3];  // at 0x5
    f32 unk08;    // at 0x8
    f32 unk0C;    // at 0xC
};

/**
 * @brief One 0x80-byte row of eight slots
 */
struct Unk8020F120Row { // fabricated: the real type is not identified
    Unk8020F120Row() {}       // ctor
    Unk8020F120Slot slots[8]; // at 0x0
};

/**
 * @brief One 0x288-byte group: a header and five rows
 */
struct Unk8020F120Group { // fabricated: the real type is not identified
    u8 unk00;                  // at 0x0
    u8 pad01[3];               // at 0x1
    u32 unk04;                 // at 0x4
    Unk8020F120Row rows[5];    // at 0x8
};

/**
 * @brief Object initialised by fn_8020F120
 */
struct Unk8020F120Obj { // fabricated: the real type is not identified
    Unk8020F120Obj(s32 value);
    u8 unk00;            // at 0x0
    u8 pad01[3];         // at 0x1
    s32 unk04;           // at 0x4
    s32 unk08;           // at 0x8
    s32 unk0C;           // at 0xC
    nw4r::math::VEC3 unk10; // at 0x10
    nw4r::math::VEC3 unk1C; // at 0x1C
    nw4r::math::VEC3 unk28; // at 0x28
    u8 unk34;            // at 0x34
    u8 pad35[3];         // at 0x35
    s32 unk38;           // at 0x38
    s32 unk3C;           // at 0x3C
    s32 unk40;           // at 0x40
    nw4r::math::VEC3 unk44; // at 0x44
    nw4r::math::VEC3 unk50; // at 0x50
    nw4r::math::VEC3 unk5C; // at 0x5C
    Unk8020F120Group mGroupsA[3]; // at 0x68
    Unk8020F120Group mGroupsB[3]; // at 0x800
    Unk8020F120Group mGroupsC[3]; // at 0xF98
    s32 unk1730;                 // at 0x1730
    s32 unk1734[120];             // at 0x1734
    s32 unk1914;                 // at 0x1914
    u32 unk1918;                 // at 0x1918
    void* unk191C;               // at 0x191C
    nw4r::math::VEC3 unk1920[4];  // at 0x1920
    nw4r::math::VEC2 unk1950[4];  // at 0x1950
    u32 unk1970;                 // at 0x1970
    u32 unk1974;                 // at 0x1974
    void* unk1978;                // at 0x1978
    nw4r::lyt::Pane* mpPane197C;  // at 0x197C
    nw4r::lyt::Pane* mpPane1980;  // at 0x1980
    nw4r::lyt::Pane* mpPane1984;  // at 0x1984
    u16 unk1988;                 // at 0x1988
    s32 unk198C;                 // at 0x198C
    u32 unk1990;                 // at 0x1990
    u32 unk1994;                 // at 0x1994
    u8 pad1998[0xC];             // at 0x1998
    void* unk19A4[3];            // at 0x19A4
    void* unk19B0;               // at 0x19B0
    void* unk19B4;               // at 0x19B4
    u32 unk19B8[10];             // at 0x19B8
    u8 unk19E0;                  // at 0x19E0
    u8 pad19E1[3];               // at 0x19E1
    u32 unk19E4;                 // at 0x19E4
    u8 unk19E8;                  // at 0x19E8
    u8 pad19E9[3];               // at 0x19E9
    u32 unk19EC[3];              // at 0x19EC (the three score tracks)
};

/**
 * @brief Updates the object's state value
 */
extern "C" void fn_8020E3F8(Unk8020F120Obj* pObj) {
    pObj->unk1990 = 0x50;

    if (pObj->unk00 == 1) {
        pObj->unk1990 =
            (u8)fn_8020943C((u16)(pObj->unk0C + (pObj->unk04 + pObj->unk08)));
    }

    fn_8020B634(pObj->unk1978, pObj->unk1990);
}

/**
 * @brief Tests whether any of the three values is non-zero
 */
extern "C" bool fn_8020E918(Unk8020F120Obj* pObj) {
    u16 value[0x40];

    fn_802096D4(pObj->unk1988, 0, value);
    int sum = value[0];

    fn_802096D4(pObj->unk1988, 1, value);
    sum += value[0];

    fn_802096D4(pObj->unk1988, 2, value);
    sum += value[0];

    return sum == 0;
}

extern "C" void fn_8020B368(void* pObj, void* pArg, int mode);

extern "C" s32 fn_802095C8();
extern "C" u16 fn_80209350();
extern "C" u32 fn_8020B904(void* pObj);
extern "C" void fn_8020B54C(void* pObj, s32 arg1, s32 arg2);
extern "C" s32 fn_80209388(u16 arg);
extern "C" void fn_802095E0(s32* pOut, u16 arg);
extern "C" void fn_80208E64(s32 arg0, s32 arg1, s32 arg2, void* pOut,
                            s32 arg4, s32 arg5);
extern "C" void fn_8020B68C(void* pObj, void* pArg);
extern "C" void fn_8020B69C(void* pObj, s32 arg);
extern "C" void fn_8020B340(void* pObj);
extern "C" void fn_8020B524(void* pObj);
extern "C" void fn_8020E800(Unk8020F120Obj* pObj);

/**
 * @brief Updates the object's mode-specific state
 *
 * @param pArg Object
 * @return Whether the object is still active
 */
extern "C" u32 fn_8020E994(void* pArg) {
    Unk8020F120Obj* pObj = (Unk8020F120Obj*)pArg;

    if (pObj->unk198C != 0 && fn_802095C8() == 0) {
        return 0;
    }
    if (pObj->unk198C != 0) {
        pObj->unk1988 = fn_80209350();
    }
    if (pObj->unk198C != 0) {
        u32 value = fn_8020B904(pObj);

        pObj->unk19E4 = value;
        if (pObj->unk19E0 != 0) {
            fn_8020B54C(pObj->unk1978, (s32)value, (s32)pObj->unk1990);
        } else {
            fn_8020B54C(pObj->unk1978, (s32)pObj->unk1990, 0xA);
        }
    }

    pObj->unk19E8 = fn_80209388(pObj->unk1988) != 0;

    s32 values[10];
    fn_802095E0(values, pObj->unk1988);
    pObj->unk19B8[0] = values[0];
    pObj->unk19B8[1] = values[1];
    pObj->unk19B8[2] = values[2];
    pObj->unk19B8[3] = values[3];
    pObj->unk19B8[4] = values[4];
    pObj->unk19B8[5] = values[5];
    pObj->unk19B8[6] = values[6];
    pObj->unk19B8[7] = values[7];
    pObj->unk19B8[8] = values[8];
    pObj->unk19B8[9] = values[9];
    pObj->unk191C = (void*)pObj->unk19B8[4];

    fn_8020B368(pObj->unk1978, (void*)pObj->unk19B8[4], pObj->unk1914);

    u8 buf[0xC4];
    fn_80208E64((s32)pObj->unk19B8[5], (s32)pObj->unk19B8[4] + 1,
                (s32)pObj->unk19B8[3], buf, 0x64, 4);
    fn_8020B68C(pObj->unk1978, buf);
    fn_8020B69C(pObj->unk1978, (s32)pObj->unk19B8[6]);

    fn_8020E800(pObj);

    if (pObj->unk198C == 0) {
        pObj->unk1990 = 0x50;
        if (pObj->unk00 == 1) {
            pObj->unk1990 = (u8)fn_8020943C(
                (u16)(pObj->unk04 + pObj->unk08 + pObj->unk0C));
        }
        fn_8020B634(pObj->unk1978, pObj->unk1990);
    }
    if (pObj->unk198C != 0) {
        fn_8020B340(pObj->unk1978);
        fn_8020B524(pObj->unk1978);
    }
    return 1;
}

/**
 * @brief Advances the mode, flags the active sub-object and forwards
 *
 * @param pObj Object
 */
extern "C" void fn_8020EEA4(Unk8020F120Obj* pObj) {
    int mode = pObj->unk1914;
    mode++;
    mode %= 3;
    pObj->unk1914 = mode;

    pObj->mpPane197C->SetVisible(false);
    pObj->mpPane1980->SetVisible(false);
    pObj->mpPane1984->SetVisible(false);

    switch (pObj->unk1914) {
    case 0:
        pObj->mpPane197C->SetVisible(true);
        break;
    case 1:
        pObj->mpPane1980->SetVisible(true);
        break;
    case 2:
        pObj->mpPane1984->SetVisible(true);
        break;
    }

    if (pObj->unk1978 != NULL) {
        fn_8020B368(pObj->unk1978, pObj->unk191C, pObj->unk1914);
    }
}

/**
 * @brief Stores the sub-objects and flags one of them by mode
 */
extern "C" void fn_8020EF88(Unk8020F120Obj* pObj, nw4r::lyt::Pane* pPane0,
                            nw4r::lyt::Pane* pPane1, nw4r::lyt::Pane* pPane2) {
    pObj->mpPane197C = pPane0;
    pObj->mpPane1980 = pPane1;
    pObj->mpPane1984 = pPane2;

    pObj->mpPane197C->SetVisible(false);
    pObj->mpPane1980->SetVisible(false);
    pObj->mpPane1984->SetVisible(false);

    switch (pObj->unk1914) {
    case 0:
        pObj->mpPane197C->SetVisible(true);
        break;
    case 1:
        pObj->mpPane1980->SetVisible(true);
        break;
    case 2:
        pObj->mpPane1984->SetVisible(true);
        break;
    }
}

extern "C" const f32 lbl_804C22F0;

/**
 * @brief Object operated on by this unit
 */
struct Unk8020E324 {
    u8 pad_00[0x195C]; // offset 0x0, size 0x195C
    f32 field_195C;    // offset 0x195C, size 0x4
    f32 field_1960;    // offset 0x1960, size 0x4
    f32 field_1964;    // offset 0x1964, size 0x4
    f32 field_1968;    // offset 0x1968, size 0x4
};

/**
 * @brief Computes two values from the object's range by mode
 */
// Extern Functions
extern "C" void fn_801CFE90(UnkButtonA* pButton);
extern "C" void fn_801CFEA8(UnkButtonA* pButton);
extern "C" nw4r::math::VEC2 fn_801D01F0(void* pButton);
extern "C" const char* lbl_803C35D8[4];
extern "C" const char* lbl_803C35E8[4];
extern "C" void fn_8020DED4(Unk8020F120Obj* pObj);
extern "C" void fn_801C8A08(void* pCursor, RPSysLytBounding* pBounding);
extern "C" s32 fn_801CDE0C(void* pObj);
extern "C" void fn_80214318(void* pObj);

/**
 * @brief Reads the position of each pane of the two rows into the object
 *
 * @param pObj Object
 * @param pLayout Layout to read the panes from
 */
extern "C" void fn_8020EDBC(Unk8020F120Obj* pObj, RPSysLayout* pLayout)
    __attribute__((never_inline)) {
    nw4r::math::VEC2 pos;

    for (s32 i = 0; i < 4; i++) {
        pos = fn_801D01F0(pLayout->findPane(lbl_803C35D8[i]));
        pObj->unk1920[i].x = pos.x;
        pObj->unk1920[i].y = pos.y;
        pObj->unk1920[i].z = -120.0f;
    }

    for (s32 i = 0; i < 4; i++) {
        pObj->unk1950[i] =
            fn_801D01F0(pLayout->findPane(lbl_803C35E8[i]));
    }
}

/**
 * @brief Calculates the layout, then reads both rows of pane positions
 *
 * @param pObj Object
 * @param pLayout Layout to read the panes from
 */
extern "C" void fn_8020F030(Unk8020F120Obj* pObj, RPSysLayout* pLayout) {
    nw4r::math::VEC2 pos;

    pLayout->calc();

    for (s32 i = 0; i < 4; i++) {
        pos = fn_801D01F0(pLayout->findPane(lbl_803C35D8[i]));
        pObj->unk1920[i].x = pos.x;
        pObj->unk1920[i].y = pos.y;
        pObj->unk1920[i].z = -120.0f;
    }

    for (s32 i = 0; i < 4; i++) {
        pObj->unk1950[i] =
            fn_801D01F0(pLayout->findPane(lbl_803C35E8[i]));
    }
}

/**
 * @brief Draws the layout and its kokeshi icon
 *
 * @param pObj Object
 */
extern "C" void fn_8020F824(Unk803C36C8* pObj) {
    pObj->mpLayout->draw();
    pObj->mCursor.draw();
    fn_801CFE90(pObj->mpButton);

    GXColor color;
    color.r = 0xFF;
    color.g = 0xFF;
    color.b = 0xFF;
    color.a = (u8)pObj->mUnk74;

    RPSysLayout::drawKokeshiIcon(pObj->mpScreen, pObj->mpPane, pObj->mpIcon,
                                 color);

    pObj->mpPane->SetAlpha((u8)pObj->mUnk74);
}

/**
 * @brief Updates the layout state and its sub-objects
 *
 * @param pObj Object
 */
extern "C" void fn_8020F8B0(Unk803C36C8* pObj) {
    pObj->mpLayout->calc();
    pObj->mpUnk94->calc();
    fn_8020EDBC((Unk8020F120Obj*)pObj->mpUnk314, pObj->mpLayout);
    fn_8020DED4((Unk8020F120Obj*)pObj->mpUnk314);

    if (pObj->mpUnk78 != NULL) {
        fn_801C8A08(&pObj->mCursor, pObj->mpUnk78);
    }

    pObj->mCursor.calc();

    fn_801CFEA8(pObj->mpButton);
    pObj->mUnk74 = (u8)fn_801CDE0C(pObj->mpUnk338);
    pObj->mpEffect340->update();
    pObj->mpEffect33C->update();

    fn_80214318(lbl_804BF760);
}

// ---------------------------------------------------------------------------
// fn_8020F120: initialises the controller/wipe state of the big static object
// ---------------------------------------------------------------------------

extern "C" void* fn_801D1648(void* pObj, s32 arg);
extern "C" void* fn_801D18C8(void* pObj, s32 arg);
extern "C" void fn_801D15E8(void* pObj);
extern "C" void fn_801D1868(void* pObj);

extern "C" void fn_8020F120(Unk8020F120Obj* pObj) {
    for (s32 i = 0; i < 3; i++) {
        pObj->mGroupsA[i].unk00 = 0;
        pObj->mGroupsA[i].unk04 = 0;
        for (s32 j = 0; j < 5; j++) {
            for (s32 k = 0; k < 8; k++) {
                pObj->mGroupsA[i].rows[j].slots[k].unk04 = 0;
                pObj->mGroupsA[i].rows[j].slots[k].unk00 = 0;
                pObj->mGroupsA[i].rows[j].slots[k].unk08 = 0.0f;
                pObj->mGroupsA[i].rows[j].slots[k].unk0C = 0.0f;
            }
        }
        pObj->mGroupsB[i].unk00 = 0;
        pObj->mGroupsB[i].unk04 = 0;
        for (s32 j = 0; j < 5; j++) {
            for (s32 k = 0; k < 8; k++) {
                pObj->mGroupsB[i].rows[j].slots[k].unk04 = 0;
                pObj->mGroupsB[i].rows[j].slots[k].unk00 = 0;
                pObj->mGroupsB[i].rows[j].slots[k].unk08 = 0.0f;
                pObj->mGroupsB[i].rows[j].slots[k].unk0C = 0.0f;
            }
        }
        pObj->mGroupsC[i].unk00 = 0;
        pObj->mGroupsC[i].unk04 = 0;
        for (s32 j = 0; j < 5; j++) {
            for (s32 k = 0; k < 8; k++) {
                pObj->mGroupsC[i].rows[j].slots[k].unk04 = 0;
                pObj->mGroupsC[i].rows[j].slots[k].unk00 = 0;
                pObj->mGroupsC[i].rows[j].slots[k].unk08 = 0.0f;
                pObj->mGroupsC[i].rows[j].slots[k].unk0C = 0.0f;
            }
        }
    }

    pObj->unk00 = 0;
    pObj->unk10.x = 0.0f;
    pObj->unk10.y = 0.0f;
    pObj->unk10.z = 0.0f;
    pObj->unk1C.x = 0.0f;
    pObj->unk1C.y = 0.0f;
    pObj->unk1C.z = 0.0f;
    pObj->unk28.x = 0.0f;
    pObj->unk28.y = 0.0f;
    pObj->unk28.z = 0.0f;
    pObj->unk04 = 0;
    pObj->unk08 = 0;
    pObj->unk0C = 0;
    pObj->unk34 = 0;
    pObj->unk44.x = 0.0f;
    pObj->unk44.y = 0.0f;
    pObj->unk44.z = 0.0f;
    pObj->unk50.x = 0.0f;
    pObj->unk50.y = 0.0f;
    pObj->unk50.z = 0.0f;
    pObj->unk5C.x = 0.0f;
    pObj->unk5C.y = 0.0f;
    pObj->unk5C.z = 0.0f;
    pObj->unk38 = 0;
    pObj->unk3C = 0;
    pObj->unk40 = 0;
    pObj->unk1914 = 1;
    pObj->unk1970 = 0;
    pObj->unk1974 = 0;
    pObj->unk1978 = 0;
    pObj->unk191C = 0;
    if (pObj->unk198C != 0) {
        pObj->unk1994 = 0;
    } else {
        pObj->unk1994 = 1;
    }

    for (s32 i = 0; i < 3; i++) {
        void* p = ::operator new(0x1A8);
        if (p != NULL) {
            p = fn_801D1648(p, 0x3C);
        }
        pObj->unk19A4[i] = p;
    }
    void* p = ::operator new(0x1A8);
    if (p != NULL) {
        p = fn_801D1648(p, 0x3C);
    }
    pObj->unk19B0 = p;
    p = ::operator new(0x1A8);
    if (p != NULL) {
        p = fn_801D18C8(p, 0x3C);
    }
    pObj->unk19B4 = p;

    pObj->unk1730 = 0;
    for (s32 i = 0; i < 120; i++) {
        pObj->unk1734[i] = 0;
    }

    pObj->unk19E0 = 0;
    pObj->unk19E4 = 0x50;
    pObj->unk19EC[0] = 0;
    pObj->unk19EC[1] = 0;
    pObj->unk19EC[2] = 0;
}

/**
 * @brief Constructor
 */
Unk8020F120Obj::Unk8020F120Obj(s32 value) : unk198C(value) {
    fn_8020F120(this);
}

// TODO(fork): 99.73% registers: the flag constant and the second sum are one
// callee-saved register apart (retail r28/r29, ours swapped).
/**
 * @brief Reseeds the sound handle and reads its three values
 *
 * @param pObj Object
 * @param arg Sound argument forwarded to the update helper
 */
extern "C" void fn_8020EB6C(Unk8020F120Obj* pObj, s32 arg) {
    u16 valueA[0x40];
    u16 valueB[0x40];
    int sum;

    if (pObj->unk198C == 0) {
        pObj->unk1988 = fn_80209380();
    } else {
        if ((u32)(10.0f * RPUtlRandom::getF32()) == 9) {
            pObj->unk19E0 = 1;
        } else if (pObj->unk19E0 != 1) {
            pObj->unk19E0 = 0;
        }
        pObj->unk1988 = fn_80209320();
    }

    if (pObj->unk198C == 0) {
        fn_802096D4(pObj->unk1988, 0, valueA);
        sum = valueA[0];
        fn_802096D4(pObj->unk1988, 1, valueA);
        sum += valueA[0];
        fn_802096D4(pObj->unk1988, 2, valueA);
        sum += valueA[0];
        if (sum != 0) {
            pObj->unk00 = 1;
            pObj->unk04 = fn_802090F4(1);
            pObj->unk08 = fn_802090F4(0);
            pObj->unk0C = fn_802090F4(2);
        }
    } else {
        u8 flag = 1;
        pObj->unk00 = flag;
        pObj->unk04 = fn_802091B0(1);
        pObj->unk08 = fn_802091B0(0);
        pObj->unk0C = fn_802091B0(2);
        fn_802096D4(pObj->unk1988, 0, valueB);
        sum = valueB[0];
        fn_802096D4(pObj->unk1988, 1, valueB);
        sum += valueB[0];
        fn_802096D4(pObj->unk1988, 2, valueB);
        sum += valueB[0];
        if (sum != 0) {
            pObj->unk34 = flag;
            pObj->unk38 = fn_802090F4(1);
            pObj->unk3C = fn_802090F4(0);
            pObj->unk40 = fn_802090F4(2);
        }
    }

    if (pObj->unk198C != 0) {
        fn_802095D0(arg);
    }

    fn_8020E994(pObj);
}

// TODO(fork): 95.38% registers: the inner-loop condition, the second pass and
// the register map match; only one branch layout (the max test), the loop
// pointer setup order and one tail increment ordering differ.
/**
 * @brief Merges the three animation tracks into the output tracks
 *
 * @param pObj Object holding the input and output track arrays
 */
extern "C" void fn_8020E58C(u8* pObj) {
    s32 total = 0;
    s32 last = 0;
    u8* pSrc;
    u8* pDst;
    s32 limit = *(s32*)(pObj + 0x19EC);
    if (limit != 0) {
        if (limit < 4) {
            limit = 4;
        }
    } else {
        limit = 4;
    }
    pSrc = pObj + 0x68;
    pDst = pObj + 0x800;

    for (s32 i = 0; i < 3; i++) {
        u8* pS0 = pSrc + i * 0x288;
        u8* pD0 = pDst + i * 0x288;
        pD0[0] = 1;
        *(s32*)(pD0 + 0x4) = *(s32*)(pS0 + 0x4);

        s32 count = *(s32*)(pS0 + 0x4);
        for (s32 k = count; k >= 0; k -= 2) {
            s32 idx = k - 1;
            if (idx < 0) {
                idx = 0;
            }
            u8* pS = pS0 + k * 0x10;
            u8* pD = pD0 + k * 0x10;
            u8* q = pS0 + idx * 0x10;
            u8 fS = pS[0xC];
            s32 vS = *(s32*)(pS + 0x8);
            u8 fQ = q[0xC];
            s32 vQ = *(s32*)(q + 0x8);

            if (fS == 1 && fQ == 1) {
                s32 sum = vS + vQ;
                s32 half = sum / 2;
                if (total >= limit) {
                    pD[0xC] = 0;
                    u8* r = pD0 + idx * 0x10;
                    r[0xC] = 1;
                    if (last < half) {
                        if (vS >= vQ) {
                            vQ = vS;
                        }
                    } else if (vS < vQ) {
                        vQ = vS;
                    }
                    *(s32*)(r + 0x8) = vQ;
                }
                total += 2;
                last = *(s32*)(pD0 + idx * 0x10 + 0x8);
            } else if (fS == 1 && fQ == 0) {
                if (total >= limit) {
                    pD[0xC] = 0;
                    *(u8*)(pD0 + idx * 0x10 + 0xC) = 1;
                }
                last = vS;
                *(s32*)(pD0 + idx * 0x10 + 0x8) = vS;
                total += 1;
            } else if (fS == 0 && fQ == 1) {
                pD[0xC] = 0;
                u8* r = pD0 + idx * 0x10;
                last = vQ;
                r[0xC] = 1;
                *(s32*)(r + 0x8) = vQ;
            } else {
                pD[0xC] = 0;
                *(u8*)(pD0 + idx * 0x10 + 0xC) = 0;
            }
        }
    }

    s32 total2 = 0;
    s32 limit2 = limit;
    s32 limit3 = limit + 1;
    s32 i = 0;
    do {
        pDst[0] = 1;
        s32 count = *(s32*)(pSrc + 0x4);
        for (; count >= 0; count--) {
            u8* pS = pSrc + count * 0x10;
            u8* pD = pDst + count * 0x10;
            if (total2 >= limit2) {
                break;
            }
            if (pS[0xC] == 1) {
                pD[0xC] = 1;
                total2++;
                *(s32*)(pD + 0x8) = *(s32*)(pS + 0x8);
                s32 diff = *(s32*)(pSrc + 0x4) - count;
                s32 parity = diff % 2;
                if (total2 == limit2 && parity == 0 && count - 1 >= 0 &&
                    pS[-4] == 1) {
                    limit2 = limit3;
                }
            }
        }
        if (total2 < limit) {
            i++;
            pSrc += 0x288;
            pDst += 0x288;
        }
    } while (i < 3);
}

/**
 * @brief Element of the tiling the range is split over
 */
struct Unk8020E464Elem {
    u8 mUnk00;            // at 0x0
    char unk01[0x4 - 0x1]; // at 0x1
    s32 mUnk04;           // at 0x4
    s32 mUnk08;           // at 0x8
    u8 mUnk0C;            // at 0xC
    char unk0D[0x10 - 0xD]; // at 0xD
};

extern "C" f64 __fabs(f64 x);

/**
 * @brief Computes two values of the range's tiling for a mode
 *
 * @param pObj Object the range comes from
 * @param mode Which pair of the tiling to return
 * @param pOut0 First value out
 * @param pOut1 Second value out
 */
extern "C" void fn_8020E324(Unk8020E324* pObj, int mode, f32* pOut0,
                            f32* pOut1) {
    f32 v[5];
    v[0] = pObj->field_1960;

    f64 distance = __fabs(pObj->field_1968 - v[0]);

    v[1] = v[0] + ((f32)distance) / 3.0f;
    v[2] = ((f32)distance) * lbl_804C22F0 + v[0];
    v[3] = v[0] + (2.0f * ((f32)distance)) / 3.0f;
    v[4] = v[0] + ((f32)distance);

    switch (mode) {
    case 0:
        *pOut0 = v[0];
        *pOut1 = v[1];
        break;
    case 1:
        *pOut0 = v[1];
        *pOut1 = v[3];
        break;
    case 2:
        *pOut0 = v[3];
        *pOut1 = v[4];
        break;
    case 3:
        *pOut0 = v[0];
        *pOut1 = v[2];
        break;
    case 4:
        *pOut0 = v[2];
        *pOut1 = v[4];
        break;
    case 5:
        *pOut0 = v[0];
        *pOut1 = v[4];
        break;
    }
}

/**
 * @brief Splits a range over the tiling's elements
 *
 * @param pObj Object the range comes from
 * @param pElems Element array, its first element holds the count
 * @param mode Mode passed to fn_8020E324
 */
// TODO(fork): 92.14% registers: named double temporaries for the two fabs
// results aligned the FPRs; retail still loads field_1964 twice and keeps the
// loop pointer, index, count and conversion constant one register apart.
extern "C" void fn_8020E464(Unk8020E324* pObj, Unk8020E464Elem* pElems,
                            int mode) {
    if (pElems->mUnk00 == 0) {
        return;
    }

    f32 out0;
    f32 out1;
    fn_8020E324(pObj, mode, &out0, &out1);

    f64 distance = __fabs(out1 - out0);
    f32 span = (f32)distance;
    distance = __fabs(pObj->field_195C - pObj->field_1964);
    f32 drop = (f32)distance;
    nw4r::math::VEC2 range(out0, pObj->field_1964);

    f32 scale = 60.0f;
    for (s32 i = 0; i < pElems->mUnk04; i++) {
        if (pElems[i].mUnk0C == 1) {
            f32* pOut = (f32*)(&pElems[i] + 1);

            f32 v0 = span * ((f32)i / (f32)pElems->mUnk04) + out0;
            f32 v1 = range.y + -drop * (f32)(pElems[i].mUnk08 - 0x14) / scale;
            pOut[0] = v0;
            pOut[1] = v1;
        }
    }
}

extern "C" f32 lbl_804BDDA0;

/**
 * @brief Interpolates a point between the center of the track and one of its edges
 * (fabricated: the paired copies of the center and edge points in the retail
 * code are this helper's by-value arguments)
 *
 * @param edge Edge of the track
 * @param center Center of the track
 * @param rate Fraction of the distance travelled
 * @return Interpolated point
 */
static inline nw4r::math::VEC3 CalcEdgePoint(nw4r::math::VEC3 edge,
                                      nw4r::math::VEC3 center, f32 rate) {
    f32 inner = lbl_804BDDA0;
    f32 outer = 1.0f - inner;

    nw4r::math::VEC3 point;
    point.x = inner * (edge.x - center.x) +
              (rate * (outer * (edge.x - center.x)) + center.x);
    point.y = inner * (edge.y - center.y) +
              (rate * (outer * (edge.y - center.y)) + center.y);
    point.z = -120.0f;
    return point;
}

// TODO(fork): 77.18% registers: the six inline edge-point calls are scheduled
// differently, and the local center copy adds 0x10 to the frame.
/**
 * @brief Computes the six interpolated edge points and advances the timelines
 *
 * @param pObj Object
 */
extern "C" void fn_8020DED4(Unk8020F120Obj* pObj) {
    if (pObj->unk1914 == 0) {
        fn_8020E464((Unk8020E324*)pObj, (Unk8020E464Elem*)&pObj->mGroupsA[0],
                    5);
    } else if (pObj->unk1914 == 1) {
        fn_8020E464((Unk8020E324*)pObj, (Unk8020E464Elem*)&pObj->mGroupsB[0],
                    4);
        fn_8020E464((Unk8020E324*)pObj, (Unk8020E464Elem*)&pObj->mGroupsB[1],
                    3);
    } else {
        fn_8020E464((Unk8020E324*)pObj, (Unk8020E464Elem*)&pObj->mGroupsB[0],
                    2);
        fn_8020E464((Unk8020E324*)pObj, (Unk8020E464Elem*)&pObj->mGroupsB[1],
                    1);
        fn_8020E464((Unk8020E324*)pObj, (Unk8020E464Elem*)&pObj->mGroupsB[2],
                    0);
    }

    nw4r::math::VEC3 center = pObj->unk1920[1];

    f32 rateA = (f32)pObj->unk04 / 1000.0f;
    f32 rateC = (f32)pObj->unk08 / 1000.0f;
    f32 rateD = (f32)pObj->unk0C / 1000.0f;

    pObj->unk10 = CalcEdgePoint(pObj->unk1920[0], center, rateA);
    pObj->unk28 = CalcEdgePoint(pObj->unk1920[3], center, rateD);
    pObj->unk1C = CalcEdgePoint(pObj->unk1920[2], center, rateC);

    f32 rateA2 = (f32)pObj->unk38 / 1000.0f;
    f32 rateD2 = (f32)pObj->unk40 / 1000.0f;
    f32 rateC2 = (f32)pObj->unk3C / 1000.0f;

    pObj->unk44 = CalcEdgePoint(pObj->unk1920[0], center, rateA2);
    pObj->unk5C = CalcEdgePoint(pObj->unk1920[3], center, rateD2);
    pObj->unk50 = CalcEdgePoint(pObj->unk1920[2], center, rateC2);

    fn_801D15E8(pObj->unk19B0);
    fn_801D1868(pObj->unk19B4);
    for (s32 i = 0; i < 3; i++) {
        fn_801D15E8(pObj->unk19A4[i]);
    }
}

/**
 * @brief Builds the three score tracks from the saved calendar dates
 *
 * @param pObj Object
 */
// @bug retail evaluates the month's day before the loop and drops it, running
// the same call again for every date; the source keeps both calls.
extern "C" void fn_8020E800(Unk8020F120Obj* pObj) {
    u16 value[0x40];
    OSCalendarTime time;

    for (s32 i = 0; i < 3; i++) {
        fn_802096D4(pObj->unk1988, (u8)i, value);

        fn_80209294((s32)pObj->unk19B8[5],
                    (pObj->unk19B8[4] + (12 - i)) % 12 + 1);

        Unk8020F120Group* pGroup = &pObj->mGroupsA[i];

        pObj->unk19EC[i] = value[0];
        for (s32 j = 0; j < (s32)value[0]; j++) {
            fn_802095E0((s32*)&time, value[j * 2 + 1]);
            s32 mday = time.mday;

            pGroup->unk00 = 1;
            pGroup->unk04 = (u8)fn_80209294(
                (s32)pObj->unk19B8[5],
                (pObj->unk19B8[4] + (12 - i)) % 12 + 1);

            pGroup->rows[0].slots[mday - 1].unk04 = 1;
            pGroup->rows[0].slots[mday - 1].unk00 =
                (u8)fn_8020943C(value[j * 2 + 2]);
        }
    }

    fn_8020E58C((u8*)pObj);
}
