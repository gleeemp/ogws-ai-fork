#include <Pack/RPSports/RPBoxScene.h>

// Extern Functions
extern "C" void fn_802D0C84(void* pObj, int arg);
extern "C" void fn_80300268(void* pObj, s32 enable);
extern "C" void fn_802DFFE4(void* pObj, void* pArg);

// Extern Data
extern "C" f32 lbl_804BDC30;
extern "C" f32 lbl_804C4E10;
extern "C" f32 lbl_804C4E14;
extern "C" f32 lbl_804C4E18;
extern "C" f32 lbl_804C4E40;
extern "C" f32 lbl_804C4EA0;
extern "C" f32 lbl_8038FC08[21];
extern "C" f32 lbl_8038FC5C[21];

/**
 * @brief Scene object handled by this unit
 */
struct Unk802DAA84 {
    u8 pad_00[0x14];         // at 0x0
    s32 field_0x14;           // at 0x14
    u8 pad_18[0x50 - 0x18];   // at 0x18
    s32 field_0x50;           // at 0x50
    s32 field_0x54;           // at 0x54
    s32 field_0x58;           // at 0x58
    s32 field_0x5C;           // at 0x5C
    f32 field_0x60;           // at 0x60
    f32 field_0x64;           // at 0x64
    s32 field_0x68;           // at 0x68
    u8 pad_6C[0x70 - 0x6C];    // at 0x6C
    s32 field_0x70;           // at 0x70
    s32 field_0x74;           // at 0x74
    s32 field_0x78;           // at 0x78
    s32 field_0x7C;           // at 0x7C
    s32 field_0x80;           // at 0x80
    f32 field_0x84;           // at 0x84
    f32 field_0x88;           // at 0x88
    s32 field_0x8C;           // at 0x8C
    u8 pad_90[0x94 - 0x90];    // at 0x90
    s32 field_0x94;           // at 0x94
    s32 field_0x98;           // at 0x98
    u8 pad_9C[0xC4 - 0x9C];    // at 0x9C
    void* field_0xC4;         // at 0xC4
    u8 pad_C8[0xD4 - 0xC8];    // at 0xC8
    void* field_0xD4;         // at 0xD4
    void* field_0xD8;         // at 0xD8
    void* field_0xDC;         // at 0xDC
    u8* field_0xE0;          // at 0xE0
    u8* field_0xE4;          // at 0xE4
    u8* field_0xE8;          // at 0xE8
    u8* field_0xEC;          // at 0xEC
    u8* field_0xF0;          // at 0xF0
    u8* field_0xF4;          // at 0xF4
    void* field_0xF8;        // at 0xF8
    f32 field_0xFC;          // at 0xFC
    void* field_0x100;       // at 0x100
    void* field_0x104;       // at 0x104
    u8 pad_108[0x1FC - 0x108]; // at 0x108
    f32 field_0x1FC;         // at 0x1FC
    f32 field_0x200;         // at 0x200
    f32 field_0x204;         // at 0x204
    u8 pad_208[0x3D4 - 0x208]; // at 0x208
    s32 field_0x3D4;         // at 0x3D4
    u8 pad_3D8[0x3E0 - 0x3D8]; // at 0x3D8
    u16 field_0x3E0;         // at 0x3E0
    u8 pad_3E2[0x3E8 - 0x3E2]; // at 0x3E2
    f32 field_0x3E8;         // at 0x3E8
    f32 field_0x3EC;         // at 0x3EC
    f32 field_0x3F0;         // at 0x3F0
    f32 field_0x3F4;         // at 0x3F4
    f32 field_0x3F8;         // at 0x3F8
    f32 field_0x3FC;         // at 0x3FC
    f32 field_0x400;         // at 0x400
    f32 field_0x404;         // at 0x404
    f32 field_0x408;         // at 0x408
    f32 field_0x40C;         // at 0x40C
    f32 field_0x410;         // at 0x410
    f32 field_0x414;         // at 0x414
    f32 field_0x418;         // at 0x418
    f32 field_0x41C;         // at 0x41C
    f32 field_0x420;         // at 0x420
    f32 field_0x424;         // at 0x424
    f32 field_0x428;         // at 0x428
    f32 field_0x42C;         // at 0x42C
    f32 field_0x430;         // at 0x430
    f32 field_0x434;         // at 0x434
    f32 field_0x438;         // at 0x438
};

/**
 * @brief Wraps an angle into the [-pi, pi] range
 *
 * @param value Angle in radians
 * @return Wrapped angle
 */
static inline f32 WrapAngle(f32 value) {
    while (value > lbl_804C4E14) {
        value -= lbl_804C4E18;
    }
    while (value < lbl_804C4E40) {
        value += lbl_804C4E18;
    }
    return value;
}

/**
 * @brief Interpolates between two angles along the shortest arc
 *
 * @param target Target angle
 * @param current Current angle
 * @param t Interpolation factor
 * @return Interpolated angle
 */
static inline f32 InterpAngle(f32 target, f32 current, f32 t) {
    return WrapAngle(t * WrapAngle(target - current) + current);
}

/**
 * @brief Interpolates a three-float vector
 *
 * @param pDst Destination vector
 * @param pSrc Source vector
 * @param t Interpolation factor
 */
static inline void InterpVec(f32* pDst, const f32* pSrc, f32 t) {
    if (t == 0.0f) {
        return;
    }
    if (t == 1.0f) {
        pDst[0] = pSrc[0];
        pDst[1] = pSrc[1];
        pDst[2] = pSrc[2];
    } else {
        pDst[0] += t * (pSrc[0] - pDst[0]);
        pDst[1] += t * (pSrc[1] - pDst[1]);
        pDst[2] += t * (pSrc[2] - pDst[2]);
    }
}

/**
 * @brief Interpolates the pose of the scene object
 *
 * @param pObj Scene object
 */
extern "C" void fn_802DAA84(Unk802DAA84* pObj) {
    const f32* pSrc = lbl_8038FC08;
    if (pObj->field_0x50 == 0xA && pObj->field_0x14 == 2) {
        pSrc = lbl_8038FC5C;
    }

    f32 t = lbl_804C4EA0;

    InterpVec(&pObj->field_0x3E8, &pSrc[0], t);

    InterpVec(&pObj->field_0x3F4, &pSrc[3], t);

    InterpVec(&pObj->field_0x400, &pSrc[6], t);

    InterpVec(&pObj->field_0x40C, &pSrc[9], t);

    pObj->field_0x418 = InterpAngle(pSrc[12], pObj->field_0x418, t);
    pObj->field_0x41C = InterpAngle(pSrc[13], pObj->field_0x41C, t);
    pObj->field_0x420 = InterpAngle(pSrc[14], pObj->field_0x420, t);
    pObj->field_0x424 = InterpAngle(pSrc[15], pObj->field_0x424, t);
    pObj->field_0x428 = InterpAngle(pSrc[16], pObj->field_0x428, t);
    pObj->field_0x42C = InterpAngle(pSrc[17], pObj->field_0x42C, t);
    pObj->field_0x430 = InterpAngle(pSrc[18], pObj->field_0x430, t);
    pObj->field_0x434 = InterpAngle(pSrc[19], pObj->field_0x434, t);
    pObj->field_0x438 = InterpAngle(pSrc[20], pObj->field_0x438, t);
}

/**
 * @brief Animation object driven by the state machine
 */
struct Unk802DB098Anim {
    u8 pad00[0x04];        // at 0x00
    s32 unk04;             // at 0x04
    s32 unk08;             // at 0x08
    s32 unk0C;             // at 0x0C
    s32 unk10;             // at 0x10
    f32 unk14;             // at 0x14
    f32 unk18;             // at 0x18
    s32 unk1C;             // at 0x1C
    u8 pad20[0x24 - 0x20];  // at 0x20
    s32 unk24;             // at 0x24
    u8 pad28[0x44 - 0x28];  // at 0x28
    s32 unk44;             // at 0x44
};

/**
 * @brief Input object of the state machine
 */
struct Unk802DB098Input {
    s32 unk00;             // at 0x00
    u8 pad04[0x14 - 0x04];  // at 0x04
    f32 unk14;             // at 0x14
    u8 pad18[0x1C - 0x18];  // at 0x18
    f32 unk1C;             // at 0x1C
};

/**
 * @brief Object with the fields written by the state machine
 */
struct Unk802DB098Data {
    u8 pad00[0x174];       // at 0x00
    s32 unk174;            // at 0x174
    u8 pad178[0x25C - 0x178]; // at 0x178
    f32 unk25C;            // at 0x25C
    u8 pad260[0x264 - 0x260]; // at 0x260
    f32 unk264;            // at 0x264
    u8 pad268[0x26C - 0x268]; // at 0x268
    f32 unk26C;            // at 0x26C
};

/**
 * @brief Object with a float field read by the state machine
 */
struct Unk802DB098Float {
    u8 pad00[0x68];  // at 0x00
    f32 unk68;       // at 0x68
};

/**
 * @brief Object with a byte field read by the state machine
 */
struct Unk802DB098Byte {
    u8 pad00[0x340];  // at 0x00
    u8 unk340;        // at 0x340
};

/**
 * @brief Animation entry with a flag word at 0x44
 */
struct Unk802DB098Flag {
    u8 pad00[0x44];  // at 0x00
    u32 unk44;       // at 0x44
};

/**
 * @brief Sub-object reached through the pointer array at 0xE8
 */
struct Unk802DB098Sub {
    u8 pad00[0x2F4];  // at 0x00
    s32 unk2F4;       // at 0x2F4
};

extern "C" s32 fn_802D98BC(Unk802DAA84* pObj, s32 id);
extern "C" void fn_80305BE8(void* pObj, s32 a, f32 b);
extern "C" void fn_80306BD4(void* pObj);
extern "C" void fn_80305A50(void* pObj);
extern "C" void fn_802DD00C();
extern "C" void fn_80305900(void* pObj, f32 value);
extern "C" void* lbl_804BF958;

/**
 * @brief Resets an animation to the given id
 */
static inline void ResetAnim(Unk802DB098Anim* pAnim, s32 id) {
    pAnim->unk44 = pAnim->unk04;
    pAnim->unk10 = -1;
    pAnim->unk0C = -1;
    pAnim->unk18 = 0.0f;
    pAnim->unk14 = 0.0f;
    pAnim->unk1C = 0;
    pAnim->unk08 = id;
    pAnim->unk04 = id;
}

/**
 * @brief Runs the animation state machine of the scene object
 *
 * @param pObj Scene object
 */
extern "C" void fn_802DB098(Unk802DAA84* pObj) {
    f32 step = lbl_804BDC30;
    s32 flag = 1;
    s32 mode = pObj->field_0x78;

    pObj->field_0x88 = pObj->field_0x84;

    if (mode != -1) {
        if (mode != pObj->field_0x74) {
            pObj->field_0x7C = pObj->field_0x74;
            pObj->field_0x74 = mode;
        }
        pObj->field_0x78 = -1;
    }

    if (pObj->field_0x74 != pObj->field_0x7C) {
        pObj->field_0x80 = pObj->field_0x7C;
        pObj->field_0x88 = 0.0f;
        pObj->field_0x84 = 0.0f;
        pObj->field_0x8C = 0;
    } else {
        pObj->field_0x84 += step;
    }

    f32 timer = pObj->field_0x84;
    pObj->field_0x7C = pObj->field_0x74;

    if (timer == 0.0f) {
        Unk802DB098Flag* pFlag;

        pFlag = (Unk802DB098Flag*)pObj->field_0xE0;
        pFlag->unk44 &= ~0x10;
        pFlag = (Unk802DB098Flag*)pObj->field_0xE4;
        pFlag->unk44 &= ~0x10;
        pFlag = (Unk802DB098Flag*)pObj->field_0xE8;
        pFlag->unk44 &= ~0x10;
        pFlag = (Unk802DB098Flag*)pObj->field_0xEC;
        pFlag->unk44 &= ~0x10;
        pFlag = (Unk802DB098Flag*)pObj->field_0xE0;
        pFlag->unk44 &= ~0x40;
        pFlag = (Unk802DB098Flag*)pObj->field_0xE4;
        pFlag->unk44 &= ~0x40;
        pFlag = (Unk802DB098Flag*)pObj->field_0xE8;
        pFlag->unk44 &= ~0x40;
        pFlag = (Unk802DB098Flag*)pObj->field_0xEC;
        pFlag->unk44 &= ~0x40;
    }

    if (pObj->field_0x74 == 1 || pObj->field_0x74 == 6) {
        if (fn_802D98BC(pObj, 0x10)) {
            s32 idx = pObj->field_0x3D4;
            Unk802DB098Sub* pSub = *(Unk802DB098Sub**)((u8*)pObj + 0xE8 + idx * 4);

            if (pSub->unk2F4 != 5) {
                ResetAnim((Unk802DB098Anim*)pObj->field_0xF8, 8);
            }
        }
    }

    switch (pObj->field_0x74) {
    case 1:
    case 6:
        if (pObj->field_0x80 == 2 || pObj->field_0x80 == 4 || pObj->field_0x80 == 5) {
            flag = 0;
        }
        if (fn_802D98BC(pObj, 0x1C)) {
            fn_80305BE8(pObj->field_0xD4, 7, lbl_804C4E40);
        } else if (fn_802D98BC(pObj, 0x1D)) {
            fn_80305BE8(pObj->field_0xD4, 8, lbl_804C4E40);
        }
        break;
    case 2: {
        flag = 0;
        if (timer == 0.0f) {
            ResetAnim((Unk802DB098Anim*)pObj->field_0xF8, 0x0C);
            fn_80306BD4(pObj->field_0xDC);
        }
        Unk802DB098Input* pInput = (Unk802DB098Input*)pObj->field_0xD8;
        if (pInput->unk00 == 1) {
            pObj->field_0x78 = 4;
            break;
        }
        f32 blend = pObj->field_0x1FC * (1.0f - pInput->unk1C) + pObj->field_0x200 * pInput->unk1C;
        f32 limit = pObj->field_0x204 * blend;
        if (timer <= (f32)pObj->field_0x3E0 * blend) {
            if (pObj->field_0x94 == 1 || pObj->field_0x94 == 6) {
                pObj->field_0x98 = 5;
            }
        }
        if (timer <= (f32)pObj->field_0x3E0 * limit) {
            if (pObj->field_0x94 == 1) {
                pObj->field_0x98 = 6;
            }
        }
        if (timer <= (f32)pObj->field_0x3E0) {
            if (pObj->field_0x80 == 0xA) {
                pObj->field_0x78 = 0xA;
                break;
            }
            pObj->field_0x98 = 5;
            pObj->field_0x78 = 1;
            break;
        }
        break;
    }
    case 4: {
        if (timer == 0.0f) {
            ResetAnim((Unk802DB098Anim*)pObj->field_0xF8, 0x0C);
            Unk802DB098Input* pInput = (Unk802DB098Input*)pObj->field_0xD8;
            Unk802DB098Data* pData = (Unk802DB098Data*)pObj->field_0xC4;
            pData->unk264 = pInput->unk14;
            pData->unk174 = 1;
            pObj->field_0x98 = 2;
            pObj->field_0x70 = 4;
        }
        if (((Unk802DB098Input*)pObj->field_0xD8)->unk00 == 2) {
            pObj->field_0x78 = 5;
        }
        flag = 0;
        break;
    }
    case 5: {
        if (timer == 0.0f) {
            Unk802DB098Data* pData = (Unk802DB098Data*)pObj->field_0xC4;
            pObj->field_0x98 = 3;
            pData->unk26C = 1.0f;
            pData->unk174 = 3;
        }
        if (fn_802D98BC(pObj, 0x0C)) {
            Unk802DB098Data* pData = (Unk802DB098Data*)pObj->field_0xC4;
            pObj->field_0x98 = 5;
            fn_80300268(pObj->field_0xF0, 1);
            fn_80300268(pObj->field_0xF4, 1);
            pObj->field_0x78 = 1;
            fn_80305A50(pObj->field_0xD8);
            pData->unk25C = 1.0f;
            pData->unk174 = 0;
        }
        flag = 0;
        break;
    }
    case 9:
        if (timer != 0.0f) {
            break;
        }
        ResetAnim((Unk802DB098Anim*)pObj->field_0xF8, 5);
        break;
    case 10:
        break;
    case 11:
        if (timer != 0.0f && ((Unk802DB098Byte*)pObj->field_0x104)->unk340 == 0) {
            break;
        }
        ResetAnim((Unk802DB098Anim*)pObj->field_0xF8, 6);
        break;
    case 12:
        if (timer != 0.0f && ((Unk802DB098Float*)pObj->field_0x100)->unk68 == 0.0f) {
            break;
        }
        ResetAnim((Unk802DB098Anim*)pObj->field_0xF8, 7);
        break;
    case 13:
        if (timer != 0.0f) {
            break;
        }
        ResetAnim((Unk802DB098Anim*)pObj->field_0xF8, 9);
        break;
    case 14:
        if (timer != 0.0f) {
            break;
        }
        ResetAnim((Unk802DB098Anim*)pObj->field_0xF8, 0x0B);
        break;
    default:
        break;
    }

    if (timer == 0.0f && flag) {
        pObj->field_0x98 = 7;
    }
}

/**
 * @brief Chain objects reached through lbl_804BF958
 */
struct Unk802DB700ChainA {
    u8 pad00[0x9C];  // at 0x00
    void* unk9C;     // at 0x9C
};
struct Unk802DB700ChainB {
    u8 pad00[0x434];  // at 0x00
    void* unk434;     // at 0x434
};
struct Unk802DB700ChainC {
    u8 pad00[0x1C8];  // at 0x00
    u32 unk1C8;       // at 0x1C8
};
struct Unk802DB700ChainD {
    u8 pad00[0xAC];  // at 0x00
    void* unkAC;     // at 0xAC
};
struct Unk802DB700ChainE {
    u8 pad00[0xD0];  // at 0x00
    f32 unkD0;       // at 0xD0
};

/**
 * @brief Runs the second animation state machine of the scene object
 *
 * @param pObj Scene object
 */
extern "C" void fn_802DB700(Unk802DAA84* pObj) {
    f32 step = lbl_804BDC30;
    s32 mode = pObj->field_0x54;

    pObj->field_0x64 = pObj->field_0x60;

    if (mode != -1) {
        if (mode != pObj->field_0x50) {
            pObj->field_0x58 = pObj->field_0x50;
            pObj->field_0x50 = mode;
        }
        pObj->field_0x54 = -1;
    }

    s32 state = pObj->field_0x50;
    if (state != pObj->field_0x58) {
        pObj->field_0x5C = pObj->field_0x58;
        pObj->field_0x64 = 0.0f;
        pObj->field_0x60 = 0.0f;
        pObj->field_0x68 = 0;
    } else {
        pObj->field_0x60 += step;
    }

    f32 timer = pObj->field_0x60;
    pObj->field_0x58 = pObj->field_0x50;

    Unk802DB098Anim* pAnim;

    switch (state) {
    case 1:
        if (timer == 0.0f) {
            pObj->field_0x80 = -1;
            pObj->field_0x7C = -1;
            pObj->field_0x88 = 0.0f;
            pObj->field_0x84 = 0.0f;
            pObj->field_0x8C = 0;
            pObj->field_0x78 = 0x0E;
            pObj->field_0x74 = 0x0E;
            return;
        }
        pAnim = (Unk802DB098Anim*)pObj->field_0xF8;
        if (pAnim->unk24 == 2) {
            pObj->field_0x80 = -1;
            pObj->field_0x7C = -1;
            pObj->field_0x88 = 0.0f;
            pObj->field_0x84 = 0.0f;
            pObj->field_0x8C = 0;
            pObj->field_0x78 = 6;
            pObj->field_0x74 = 6;
            pObj->field_0x70 = 3;
        }
        return;
    case 2:
        if (timer == 0.0f) {
            pObj->field_0x80 = -1;
            pObj->field_0x7C = -1;
            pObj->field_0x88 = 0.0f;
            pObj->field_0x84 = 0.0f;
            pObj->field_0x8C = 0;
            pObj->field_0x78 = 6;
            pObj->field_0x74 = 6;
            pObj->field_0x70 = 2;
            fn_802DD00C();
            return;
        }
        {
            Unk802DB700ChainA* pA = (Unk802DB700ChainA*)lbl_804BF958;
            Unk802DB700ChainB* pB = (Unk802DB700ChainB*)pA->unk9C;
            Unk802DB700ChainC* pC = (Unk802DB700ChainC*)pB->unk434;
            u32 flags = pC->unk1C8;
            if (flags & 4) {
                ResetAnim((Unk802DB098Anim*)pObj->field_0xF8, 0x0A);
                return;
            }
            if (flags & 2) {
                ResetAnim((Unk802DB098Anim*)pObj->field_0xF8, 0x0C);
                return;
            }
            return;
        }
    case 3:
        if (timer != 0.0f) {
            return;
        }
        pObj->field_0x70 = 1;
        ResetAnim((Unk802DB098Anim*)pObj->field_0xF8, 0x0C);
        pObj->field_0x78 = 1;
        return;
    case 4:
    case 5:
        if (timer == 0.0f) {
            if (state == 4) {
                ResetAnim((Unk802DB098Anim*)pObj->field_0xF8, 0x0C);
                pObj->field_0x78 = 1;
                pObj->field_0x70 = 0;
            } else {
                if (pObj->field_0x74 == 4) {
                    pObj->field_0x70 = 2;
                } else {
                    pObj->field_0x70 = 1;
                }
            }
        }
        {
            Unk802DB700ChainD* pD = (Unk802DB700ChainD*)lbl_804BF958;
            Unk802DB700ChainE* pE = (Unk802DB700ChainE*)pD->unkAC;
            fn_80305900(pObj->field_0xD8, pE->unkD0);
            return;
        }
    case 6:
        if (timer != 0.0f) {
            return;
        }
        pObj->field_0x70 = 1;
        return;
    case 7:
        if (timer != 0.0f) {
            return;
        }
        pObj->field_0x70 = 2;
        pObj->field_0x80 = -1;
        pObj->field_0x7C = -1;
        pObj->field_0x88 = 0.0f;
        pObj->field_0x84 = 0.0f;
        pObj->field_0x8C = 0;
        pObj->field_0x78 = 9;
        pObj->field_0x74 = 9;
        ResetAnim((Unk802DB098Anim*)pObj->field_0xF8, 0x0C);
        return;
    case 8:
    case 9:
        if (timer == 0.0f) {
            if (pObj->field_0x5C == 7) {
                ResetAnim((Unk802DB098Anim*)pObj->field_0xF8, 0x0D);
            } else {
                pObj->field_0x80 = -1;
                pObj->field_0x7C = -1;
                pObj->field_0x88 = 0.0f;
                pObj->field_0x84 = 0.0f;
                pObj->field_0x8C = 0;
                pObj->field_0x78 = 0x0E;
                pObj->field_0x74 = 0x0E;
            }
            pObj->field_0x70 = 3;
            return;
        }
        pAnim = (Unk802DB098Anim*)pObj->field_0xF8;
        if (pAnim->unk24 == 2) {
            pObj->field_0x78 = 6;
            ResetAnim(pAnim, 0x0D);
        }
        return;
    case 10:
        if (timer != 0.0f) {
            return;
        }
        pObj->field_0x70 = 5;
        pObj->field_0x78 = 0x0A;
        ResetAnim((Unk802DB098Anim*)pObj->field_0xF8, 0x0C);
        return;
    case 11:
    case 12: {
        if (timer != 0.0f) {
            return;
        }
        s32 id = 0x0C;
        pObj->field_0x70 = 2;
        if (state == 0x0B) {
            id = 0x0B;
        }
        pObj->field_0x80 = -1;
        pObj->field_0x7C = -1;
        pObj->field_0x88 = 0.0f;
        pObj->field_0x84 = 0.0f;
        pObj->field_0x8C = 0;
        pObj->field_0x78 = id;
        pObj->field_0x74 = id;
        return;
    }
    case 13:
        if (timer != 0.0f) {
            return;
        }
        pObj->field_0x70 = 1;
        return;
    case 14:
        if (timer != 0.0f) {
            return;
        }
        pObj->field_0x70 = 2;
        pObj->field_0x80 = -1;
        pObj->field_0x7C = -1;
        pObj->field_0x88 = 0.0f;
        pObj->field_0x84 = 0.0f;
        pObj->field_0x8C = 0;
        pObj->field_0x78 = 0x0D;
        pObj->field_0x74 = 0x0D;
        return;
    default:
        return;
    }
}

/**
 * @brief Computes the scale of the object from both of its models
 *
 * @param pObj Scene object
 */
extern "C" f32 fn_802DBC14(Unk802DAA84* pObj) {
    f32 scaleF4 = *(f32*)(pObj->field_0xF4 + 0x190);
    f32 scaleF0 = *(f32*)(pObj->field_0xF0 + 0x190);

    return scaleF0 * scaleF4;
}

extern "C" int fn_801C01C8(void* pObj, void* pArg, f32 value);
extern "C" void fn_801C0F28(void* pObjA, void* pObjB, f32 value);
extern "C" void fn_801C0FF4(void* pArg, void* pData, f32 value);
extern "C" f32 lbl_804C4E1C;
extern "C" f32 lbl_804C4EA4;

/**
 * @brief Updates the effects and models of the scene object
 *
 * @param pObj Scene object
 */
extern "C" void fn_802DBC2C(Unk802DAA84* pObj) {
    u8* pE0 = pObj->field_0xE0;
    f32 scale = *(f32*)(pE0 + 0x148);
    u8* pEffect = *(u8**)(pE0 + 0x270);

    *(s32*)(pEffect + 0x4) = 1;
    *(f32*)(pEffect + 0x44) = scale;

    if ((*(u8*)(pEffect + 0x0) & 1) == 0) {
        *(f32*)(pEffect + 0x1C) = scale;
        *(f32*)(pEffect + 0x18) = scale;
        *(f32*)(pEffect + 0x14) = scale;
    }

    u8* pEffect2 = *(u8**)(pE0 + 0x270);

    *(s32*)(pEffect2 + 0x60) = 0;
    *(u16*)(*(u8**)(pEffect2 + 0x40) + 0x8) = 0;

    pE0 = pObj->field_0xE0;
    u8* pEffect3 = *(u8**)(pE0 + 0x270);

    fn_802D0C84(pObj->field_0xEC, 1);
    fn_802D0C84(pObj->field_0xE8, 1);

    if (*(s32*)(*(u8**)((u8*)pObj + 0xD0) + 0x0) == 4) {
        if (fn_801C01C8(pEffect3, *(void**)(*(u8**)((u8*)pObj + 0xD0) + 0x20),
                       lbl_804C4E10) != 1) {
            *(s32*)(*(u8**)((u8*)pObj + 0xD0) + 0x4) = 3;
        }
    }

    if (lbl_804C4E10 == *(f32*)((u8*)pObj + 0x3CC)) {
        fn_801C01C8(*(void**)(pObj->field_0xEC + 0x154),
                    *(void**)(pObj->field_0xE8 + 0x154), lbl_804C4E1C);
    }

    fn_801C0F28(*(void**)(pObj->field_0xF4 + 0x17C),
                *(void**)(pObj->field_0xF0 + 0x17C), lbl_804C4E1C);

    for (s32 i = 0; i < 2; i++) {
        u8* pE8 = *(u8**)((u8*)pObj + i * 4 + 0xE8);
        void* pModel = *(void**)(pE8 + 0x154);

        fn_801C0FF4(*(void**)(pObj->field_0xE4 + 0x4F4), pModel,
                    lbl_804C4E10);
        fn_801C01C8(pEffect3, pModel, lbl_804C4E10);

        for (s32 j = 0; j < 2; j++) {
            fn_801C0FF4(
                *(void**)(*(u8**)((u8*)pObj + j * 4 + 0xF0) + 0x17C), pModel,
                lbl_804C4E10);
        }
    }

    for (s32 i = 0; i < 2; i++) {
        fn_801C0F28(*(void**)(pObj->field_0xE4 + 0x4F4),
                    *(void**)(*(u8**)((u8*)pObj + i * 4 + 0xF0) + 0x17C),
                    lbl_804C4E10);
        fn_801C0FF4(*(void**)(*(u8**)((u8*)pObj + i * 4 + 0xF0) + 0x17C),
                    pEffect3, lbl_804C4E14);
    }

    pE0 = pObj->field_0xE0;
    f32 scale2 = lbl_804C4EA4 * *(f32*)(pE0 + 0x148);
    u8* pEffect4 = *(u8**)(pE0 + 0x270);

    *(s32*)(pEffect4 + 0x4) = 1;
    *(f32*)(pEffect4 + 0x44) = scale2;

    if ((*(u8*)(pEffect4 + 0x0) & 1) == 0) {
        *(f32*)(pEffect4 + 0x1C) = scale2;
        *(f32*)(pEffect4 + 0x18) = scale2;
        *(f32*)(pEffect4 + 0x14) = scale2;
    }

    u8* pEffect5 = *(u8**)(pE0 + 0x270);

    *(s32*)(pEffect5 + 0x60) = 1;
    f32 value = lbl_804C4E10;
    *(u16*)(*(u8**)(pEffect5 + 0x40) + 0x8) = 1;

    fn_801C0FF4(*(void**)(pObj->field_0xE4 + 0x4F4),
                *(u8**)(pObj->field_0xE0 + 0x270), value);
}

/**
 * @brief Object reached through the pointer tables of this unit
 */
class Unk802DBEE8Obj {
public:
    u8 pad_00[0x144];           // at 0x0
    virtual s32 V0();          // at 0x8
    virtual void V1();         // at 0xC
    virtual void V2();         // at 0x10
    virtual void V3();         // at 0x14
    virtual void V4();         // at 0x18
    virtual void V5();         // at 0x1C
    virtual void V6();         // at 0x20
    virtual void V7();         // at 0x24
    virtual void V8();         // at 0x28
    virtual void V9();         // at 0x2C
    virtual void V10();        // at 0x30
    virtual void V11();        // at 0x34
    virtual void V12(s32 arg); // at 0x38
    virtual s32 V13();         // at 0x3C
    virtual void V14();        // at 0x40
    virtual void V15();        // at 0x44
    virtual void V16();        // at 0x48
    virtual void V17();        // at 0x4C
    virtual void V18(Unk802DBEE8Obj* pOther); // at 0x50
};

/**
 * @brief Updates the effect pairs of the scene object
 *
 * @param pX Object holding the effect table
 * @param pY Scene object
 * @param flag Whether the paired effects are checked
 */
extern "C" void fn_802DBEE8(u8* pX, u8* pY, s32 flag) {
    u8* pE0 = *(u8**)(pY + 0xE0);
    s32 i = 0;

    do {
        Unk802DBEE8Obj* pObj = *(Unk802DBEE8Obj**)(pX + i * 4 + 0xE8);

        if (pObj->V13() != 0) {
            fn_802D0C84(pObj, 0);

            s32 kind = 2;
            if (*(s32*)((u8*)pObj + 0x148) == 0) {
                kind = 1;
            }

            u8* p154 = *(u8**)((u8*)pObj + 0x154);

            if (flag != 0) {
                for (s32 j = 0; j < 2; j++) {
                    Unk802DBEE8Obj* pOther =
                        *(Unk802DBEE8Obj**)(pY + j * 4 + 0xE8);

                    if (pOther->V13() == 0) {
                        continue;
                    }

                    fn_802D0C84(pOther, 0);

                    if (fn_801C01C8(p154,
                                    *(void**)((u8*)pOther + 0x154),
                                    lbl_804C4E1C) != 1) {
                        continue;
                    }

                    pObj->V18(pOther);
                    pOther->V18(pObj);
                }
            }

            if (*(s32*)(*(u8**)(pY + 0xD0) + 0x0) == 3 &&
                *(s32*)((u8*)pObj + 0x3E0) == 0) {
                if (fn_801C01C8(
                        p154, *(void**)(*(u8**)(pY + 0xD0) + 0x20),
                        lbl_804C4E10) == 1) {
                    (*(Unk802DBEE8Obj**)(pX + i * 4 + 0xE8))->V12(8);
                }
            }

            s32 e0 = *(s32*)((u8*)pObj + 0x3E0);
            u8* pEffect = *(u8**)(pE0 + 0x270);

            if (e0 == 0) {
                f32 f = *(f32*)(pE0 + 0x14C);

                *(s32*)(pEffect + 0x4) = 1;
                *(f32*)(pEffect + 0x44) = f;

                if ((*(u8*)(pEffect + 0x0) & 1) == 0) {
                    *(f32*)(pEffect + 0x1C) = f;
                    *(f32*)(pEffect + 0x18) = f;
                    *(f32*)(pEffect + 0x14) = f;
                }

                u8* pEffect2 = *(u8**)(pE0 + 0x270);

                *(s32*)(pEffect2 + 0x60) = 2;
                *(u16*)(*(u8**)(pEffect2 + 0x40) + 0x8) = 2;

                if (fn_801C01C8(p154, pEffect, lbl_804C4E14) == 1) {
                    (*(Unk802DBEE8Obj**)(pX + i * 4 + 0xE8))->V12(4);
                    ((Unk802DBEE8Obj*)pE0)->V12(kind);
                }
            }

            f32 f2 = *(f32*)(pE0 + 0x148);
            u8* pEffect3 = *(u8**)(pE0 + 0x270);

            *(s32*)(pEffect3 + 0x4) = 1;
            *(f32*)(pEffect3 + 0x44) = f2;

            if ((*(u8*)(pEffect3 + 0x0) & 1) == 0) {
                *(f32*)(pEffect3 + 0x1C) = f2;
                *(f32*)(pEffect3 + 0x18) = f2;
                *(f32*)(pEffect3 + 0x14) = f2;
            }

            u8* pEffect4 = *(u8**)(pE0 + 0x270);

            *(s32*)(pEffect4 + 0x60) = 0;
            *(u16*)(*(u8**)(pEffect4 + 0x40) + 0x8) = 0;

            fn_801C01C8(pEffect, p154, lbl_804C4E10);

            if (*(s32*)((u8*)pObj + 0x3E0) == 0) {
                for (s32 k = 0; k < 2; k++) {
                    void* pArg = *(void**)(*(u8**)(pY + 0xE4) + k * 4 + 0x4F8);

                    if (fn_801C01C8(p154, pArg, lbl_804C4E14) == 1) {
                        (*(Unk802DBEE8Obj**)(pX + i * 4 + 0xE8))->V12(0x10);
                        (*(Unk802DBEE8Obj**)(pY + 0xE4))->V12(kind);
                    }
                }
            }

            fn_801C0FF4(*(void**)(*(u8**)(pY + 0xE4) + 0x4F4), p154,
                        lbl_804C4E10);
        }

        i++;
    } while (i < 2);
}

/**
 * @brief Prepares the scene object for the next view
 *
 * @param pObj Scene object
 * @param pArg Second preparation parameter
 */
extern "C" void fn_802DBE4C(Unk802DAA84* pObj, void* pArg) {
    fn_802D0C84(pObj->field_0xEC, 1);
    fn_802D0C84(pObj->field_0xE8, 1);

    u8* pE0 = pObj->field_0xE0;
    f32 scale = *(f32*)(pE0 + 0x148);
    u8* pEffect = *(u8**)(pE0 + 0x270);

    *(s32*)(pEffect + 0x4) = 1;
    *(f32*)(pEffect + 0x44) = scale;

    if ((*(u8*)(pEffect + 0x0) & 1) == 0) {
        *(f32*)(pEffect + 0x1C) = scale;
        *(f32*)(pEffect + 0x18) = scale;
        *(f32*)(pEffect + 0x14) = scale;
    }

    u8* pEffect2 = *(u8**)(pE0 + 0x270);

    *(s32*)(pEffect2 + 0x60) = 0;
    *(u16*)(*(u8**)(pEffect2 + 0x40) + 0x8) = 0;

    fn_802DFFE4(pArg, pObj);
}

/**
 * @brief Calls the per-frame update of every object of the scene object
 *
 * @param pObj Scene object
 */
/**
 * @brief Model whose vtable pointer sits at 0x144
 */
struct Unk802DC1C4Base {
    u8 pad_00[0x144]; // at 0x0
};
struct Unk802DC1C4Model : Unk802DC1C4Base {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
};

extern "C" void fn_802DC1C4(Unk802DAA84* pObj) {
    for (s32 i = 0; i < 2; i++) {
        ((Unk802DC1C4Model*)((u8**)pObj)[0xE8 / 4 + i])->V11();
    }

    for (s32 i = 0; i < 2; i++) {
        ((Unk802DC1C4Model*)((u8**)pObj)[0xF0 / 4 + i])->V11();
    }

    ((Unk802DC1C4Model*)pObj->field_0xE0)->V11();
    ((Unk802DC1C4Model*)pObj->field_0xE4)->V11();
}
