#include <Pack/RPSports/RPBoxScene.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802DAA84.h>

// Extern Functions
extern "C" void fn_802D0C84(void* pObj, int arg);
extern "C" void fn_80300268(void* pObj, s32 enable);
extern "C" void fn_802DFFE4(void* pObj, void* pArg);

// Extern Data
extern "C" f32 lbl_804BDC30;
extern "C" f32 lbl_8038FC08[21];
extern "C" f32 lbl_8038FC5C[21];

/**
 * @brief Control block the scene keeps at 0xD0
 *
 * TODO(fork): placeholder name; only the words at 0x0, 0x4 and 0x20 are
 * reached, by fn_802DBC2C.
 */
struct Unk802DAA84Ctl {
    s32 mUnk0;            // at 0x0
    s32 mUnk4;            // at 0x4
    u8 unk8[0x20 - 0x8];  // at 0x8
    void* mpUnk20;        // at 0x20
};

/**
 * @brief Scene object handled by this unit
 */
struct Unk802DAA84 {
    u8 unk00[0x14];         // at 0x0
    s32 mUnk14;           // at 0x14
    u8 unk18[0x50 - 0x18];   // at 0x18
    s32 mUnk50;           // at 0x50
    s32 mUnk54;           // at 0x54
    s32 mUnk58;           // at 0x58
    s32 mUnk5C;           // at 0x5C
    f32 mUnk60;           // at 0x60
    f32 mUnk64;           // at 0x64
    s32 mUnk68;           // at 0x68
    u8 unk6C[0x70 - 0x6C];    // at 0x6C
    s32 mUnk70;           // at 0x70
    s32 mUnk74;           // at 0x74
    s32 mUnk78;           // at 0x78
    s32 mUnk7C;           // at 0x7C
    s32 mUnk80;           // at 0x80
    f32 mUnk84;           // at 0x84
    f32 mUnk88;           // at 0x88
    s32 mUnk8C;           // at 0x8C
    u8 unk90[0x94 - 0x90];    // at 0x90
    s32 mUnk94;           // at 0x94
    s32 mUnk98;           // at 0x98
    u8 unk9C[0xC4 - 0x9C];    // at 0x9C
    void* mpUnkC4;         // at 0xC4
    u8 unkC8[0xD0 - 0xC8];    // at 0xC8
    Unk802DAA84Ctl* mpUnkD0; // at 0xD0
    void* mpUnkD4;         // at 0xD4
    void* mpUnkD8;         // at 0xD8
    void* mpUnkDC;         // at 0xDC
    //! Per-player objects: one per player, then the two pairs they draw with
    Unk802DAA84Obj* mpUnkE0;      // at 0xE0
    Unk802DAA84Obj* mpUnkE4;      // at 0xE4
    Unk802DAA84Obj* mpUnkE8[2];   // at 0xE8
    Unk802DAA84Obj* mpUnkF0[2];   // at 0xF0
    void* mpUnkF8;        // at 0xF8
    f32 mUnkFC;          // at 0xFC
    void* mpUnk100;       // at 0x100
    void* mpUnk104;       // at 0x104
    u8 unk108[0x1FC - 0x108]; // at 0x108
    f32 mUnk1FC;         // at 0x1FC
    f32 mUnk200;         // at 0x200
    f32 mUnk204;         // at 0x204
    u8 unk208[0x3CC - 0x208]; // at 0x208
    f32 mUnk3CC;         // at 0x3CC
    u8 unk3D0[0x3D4 - 0x3D0]; // at 0x3D0
    s32 mUnk3D4;         // at 0x3D4
    u8 unk3D8[0x3E0 - 0x3D8]; // at 0x3D8
    u16 mUnk3E0;         // at 0x3E0
    u8 unk3E2[0x3E8 - 0x3E2]; // at 0x3E2
    f32 mUnk3E8;         // at 0x3E8
    f32 mUnk3EC;         // at 0x3EC
    f32 mUnk3F0;         // at 0x3F0
    f32 mUnk3F4;         // at 0x3F4
    f32 mUnk3F8;         // at 0x3F8
    f32 mUnk3FC;         // at 0x3FC
    f32 mUnk400;         // at 0x400
    f32 mUnk404;         // at 0x404
    f32 mUnk408;         // at 0x408
    f32 mUnk40C;         // at 0x40C
    f32 mUnk410;         // at 0x410
    f32 mUnk414;         // at 0x414
    f32 mUnk418;         // at 0x418
    f32 mUnk41C;         // at 0x41C
    f32 mUnk420;         // at 0x420
    f32 mUnk424;         // at 0x424
    f32 mUnk428;         // at 0x428
    f32 mUnk42C;         // at 0x42C
    f32 mUnk430;         // at 0x430
    f32 mUnk434;         // at 0x434
    f32 mUnk438;         // at 0x438
};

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

extern "C" s32 fn_802D98BC(Unk802DAA84* pObj, s32 id);
extern "C" void fn_80305BE8(void* pObj, s32 a, f32 b);
extern "C" void fn_80306BD4(void* pObj);
extern "C" void fn_80305A50(void* pObj);
extern "C" void fn_802DD00C(Unk802DAA84* pObj);
extern "C" void fn_80305900(void* pObj, f32 value);
extern "C" void* lbl_804BF958;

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

extern "C" int fn_801C01C8(void* pObj, void* pArg, f32 value);
extern "C" void fn_801C0F28(void* pObjA, void* pObjB, f32 value);
extern "C" void fn_801C0FF4(void* pArg, void* pData, f32 value);

/**
 * @brief Wraps an angle into the [-pi, pi] range
 *
 * @param value Angle in radians
 * @return Wrapped angle
 */
static inline f32 WrapAngle(f32 value) {
    while (value > 1.0f) {
        value -= 2.0f;
    }
    while (value < -1.0f) {
        value += 2.0f;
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
 * @brief Calls the per-frame update of every object of the scene object
 *
 * @param pObj Scene object
 */
extern "C" void fn_802DC1C4(Unk802DAA84* pObj) {
    for (s32 i = 0; i < 2; i++) {
        pObj->mpUnkE8[i]->vf11();
    }

    for (s32 i = 0; i < 2; i++) {
        pObj->mpUnkF0[i]->vf11();
    }

    pObj->mpUnkE0->vf11();
    pObj->mpUnkE4->vf11();
}

/**
 * @brief Updates the effect pairs of the scene object
 *
 * @param pX Object holding the effect table
 * @param pY Scene object
 * @param flag Whether the paired effects are checked
 */
extern "C" void fn_802DBEE8(u8* pX, u8* pY, s32 flag) {
    s32 i;
    Unk802DAA84Obj* pE0 = *(Unk802DAA84Obj**)(pY + 0xE0);


    for (i = 0; i < 2; i++) {
        Unk802DAA84Obj* pObj = *(Unk802DAA84Obj**)(pX + i * 4 + 0xE8);

        if (pObj->vf13() != 0) {
            fn_802D0C84(pObj, 0);

            s32 kind = 2;
            // TODO(fork): fixed offset kept: mUnk148 is an f32 here, and
            // comparing it makes MWCC use fcmpr where retail tests the word
            if (*(s32*)((u8*)pObj + 0x148) == 0) {
                kind = 1;
            }

            u8* p154 = *(u8**)((u8*)pObj + 0x154);

            if (flag != 0) {
                for (s32 j = 0; j < 2; j++) {
                    Unk802DAA84Obj* pOther =
                        *(Unk802DAA84Obj**)(pY + j * 4 + 0xE8);

                    if (pOther->vf13() == 0) {
                        continue;
                    }

                    fn_802D0C84(pOther, 0);

                    if (fn_801C01C8(p154,
                                    *(void**)((u8*)pOther + 0x154),
                                    0.5f) != 1) {
                        continue;
                    }

                    pObj->vf18(pOther);
                    pOther->vf18(pObj);
                }
            }

            if (*(s32*)(*(u8**)(pY + 0xD0) + 0x0) == 3 &&
                *(s32*)((u8*)pObj + 0x3E0) == 0) {
                if (fn_801C01C8(
                        p154, *(void**)(*(u8**)(pY + 0xD0) + 0x20),
                        0.0f) == 1) {
                    (*(Unk802DAA84Obj**)(pX + i * 4 + 0xE8))->vf12(8);
                }
            }

            s32 e0 = *(s32*)((u8*)pObj + 0x3E0);
            Unk802DAA84Effect* pEffect = pE0->mpUnk270;

            if (e0 == 0) {
                f32 f = pE0->mUnk14C;

                pEffect->mUnk4 = 1;
                pEffect->mUnk44 = f;

                if ((pEffect->mUnk0 & 1) == 0) {
                    pEffect->mUnk1C = f;
                    pEffect->mUnk18 = f;
                    pEffect->mUnk14 = f;
                }

                Unk802DAA84Effect* pEffect2 = pE0->mpUnk270;

                pEffect2->mUnk60 = 2;
                pEffect2->mpUnk40->mUnk8 = 2;

                if (fn_801C01C8(p154, pEffect, 1.0f) == 1) {
                    (*(Unk802DAA84Obj**)(pX + i * 4 + 0xE8))->vf12(4);
                    pE0->vf12(kind);
                }
            }

            f32 f2 = pE0->mUnk148;
            Unk802DAA84Effect* pEffect3 = pE0->mpUnk270;

            pEffect3->mUnk4 = 1;
            pEffect3->mUnk44 = f2;

            if ((pEffect3->mUnk0 & 1) == 0) {
                pEffect3->mUnk1C = f2;
                pEffect3->mUnk18 = f2;
                pEffect3->mUnk14 = f2;
            }

            Unk802DAA84Effect* pEffect4 = pE0->mpUnk270;

            pEffect4->mUnk60 = 0;
            pEffect4->mpUnk40->mUnk8 = 0;

            fn_801C01C8(pEffect, p154, 0.0f);

            if (*(s32*)((u8*)pObj + 0x3E0) == 0) {
                for (s32 k = 0; k < 2; k++) {
                    void* pArg = *(void**)(*(u8**)(pY + 0xE4) + k * 4 + 0x4F8);

                    if (fn_801C01C8(p154, pArg, 1.0f) == 1) {
                        (*(Unk802DAA84Obj**)(pX + i * 4 + 0xE8))->vf12(0x10);
                        (*(Unk802DAA84Obj**)(pY + 0xE4))->vf12(kind);
                    }
                }
            }

            fn_801C0FF4(*(void**)(*(u8**)(pY + 0xE4) + 0x4F4), p154,
                        0.0f);
        }


    }
}

/**
 * @brief Prepares the scene object for the next view
 *
 * @param pObj Scene object
 * @param pArg Second preparation parameter
 */
extern "C" void fn_802DBE4C(Unk802DAA84* pObj, void* pArg) {
    fn_802D0C84(pObj->mpUnkE8[1], 1);
    fn_802D0C84(pObj->mpUnkE8[0], 1);

    Unk802DAA84Obj* pE0 = pObj->mpUnkE0;
    f32 scale = pE0->mUnk148;
    Unk802DAA84Effect* pEffect = pE0->mpUnk270;

    pEffect->mUnk4 = 1;
    pEffect->mUnk44 = scale;

    if ((pEffect->mUnk0 & 1) == 0) {
        pEffect->mUnk1C = scale;
        pEffect->mUnk18 = scale;
        pEffect->mUnk14 = scale;
    }

    Unk802DAA84Effect* pEffect2 = pE0->mpUnk270;

    pEffect2->mUnk60 = 0;
    pEffect2->mpUnk40->mUnk8 = 0;

    fn_802DFFE4(pArg, pObj);
}

/**
 * @brief Updates the effects and models of the scene object
 *
 * @param pObj Scene object
 */
extern "C" void fn_802DBC2C(Unk802DAA84* pObj) {
    Unk802DAA84Obj* pE0 = pObj->mpUnkE0;
    f32 scale = pE0->mUnk148;
    Unk802DAA84Effect* pEffect = pE0->mpUnk270;

    pEffect->mUnk4 = 1;
    pEffect->mUnk44 = scale;

    if ((pEffect->mUnk0 & 1) == 0) {
        pEffect->mUnk1C = scale;
        pEffect->mUnk18 = scale;
        pEffect->mUnk14 = scale;
    }

    Unk802DAA84Effect* pEffect2 = pE0->mpUnk270;

    pEffect2->mUnk60 = 0;
    pEffect2->mpUnk40->mUnk8 = 0;

    pE0 = pObj->mpUnkE0;
    Unk802DAA84Effect* pEffect3 = pE0->mpUnk270;

    fn_802D0C84(pObj->mpUnkE8[1], 1);
    fn_802D0C84(pObj->mpUnkE8[0], 1);

    if (pObj->mpUnkD0->mUnk0 == 4) {
        if (fn_801C01C8(pEffect3, pObj->mpUnkD0->mpUnk20,
                       0.0f) != 1) {
            pObj->mpUnkD0->mUnk4 = 3;
        }
    }

    if (0.0f == pObj->mUnk3CC) {
        fn_801C01C8(pObj->mpUnkE8[1]->mpUnk154, pObj->mpUnkE8[0]->mpUnk154,
                    0.5f);
    }

    fn_801C0F28(pObj->mpUnkF0[1]->mpUnk17C, pObj->mpUnkF0[0]->mpUnk17C,
                0.5f);

    for (s32 i = 0; i < 2; i++) {
        Unk802DAA84Obj* pE8 = pObj->mpUnkE8[i];
        void* pModel = pE8->mpUnk154;

        fn_801C0FF4(pObj->mpUnkE4->mpUnk4F4, pModel, 0.0f);
        fn_801C01C8(pEffect3, pModel, 0.0f);

        for (s32 j = 0; j < 2; j++) {
            fn_801C0FF4(pObj->mpUnkF0[j]->mpUnk17C, pModel, 0.0f);
        }
    }

    for (s32 i = 0; i < 2; i++) {
        fn_801C0F28(pObj->mpUnkE4->mpUnk4F4, pObj->mpUnkF0[i]->mpUnk17C,
                    0.0f);
        fn_801C0FF4(pObj->mpUnkF0[i]->mpUnk17C, pEffect3, 1.0f);
    }

    pE0 = pObj->mpUnkE0;
    f32 scale2 = 0.6f * pE0->mUnk148;
    Unk802DAA84Effect* pEffect4 = pE0->mpUnk270;

    pEffect4->mUnk4 = 1;
    pEffect4->mUnk44 = scale2;

    if ((pEffect4->mUnk0 & 1) == 0) {
        pEffect4->mUnk1C = scale2;
        pEffect4->mUnk18 = scale2;
        pEffect4->mUnk14 = scale2;
    }

    Unk802DAA84Effect* pEffect5 = pE0->mpUnk270;

    pEffect5->mUnk60 = 1;
    f32 value = 0.0f;
    pEffect5->mpUnk40->mUnk8 = 1;

    fn_801C0FF4(pObj->mpUnkE4->mpUnk4F4, pObj->mpUnkE0->mpUnk270, value);
}

/**
 * @brief Computes the scale of the object from both of its models
 *
 * @param pObj Scene object
 */
extern "C" f32 fn_802DBC14(Unk802DAA84* pObj) {
    f32 scaleF4 = pObj->mpUnkF0[1]->mUnk190;
    f32 scaleF0 = pObj->mpUnkF0[0]->mUnk190;

    return scaleF0 * scaleF4;
}

/**
 * @brief Runs the second animation state machine of the scene object
 *
 * @param pObj Scene object
 */
extern "C" void fn_802DB700(Unk802DAA84* pObj) {
    f32 step = lbl_804BDC30;
    s32 mode = pObj->mUnk54;

    pObj->mUnk64 = pObj->mUnk60;

    if (mode != -1) {
        if (mode != pObj->mUnk50) {
            pObj->mUnk58 = pObj->mUnk50;
            pObj->mUnk50 = mode;
        }
        pObj->mUnk54 = -1;
    }

    s32 state = pObj->mUnk50;
    if (state != pObj->mUnk58) {
        pObj->mUnk5C = pObj->mUnk58;
        pObj->mUnk64 = 0.0f;
        pObj->mUnk60 = 0.0f;
        pObj->mUnk68 = 0;
    } else {
        pObj->mUnk60 += step;
    }

    f32 timer = pObj->mUnk60;
    pObj->mUnk58 = pObj->mUnk50;

    Unk802DB098Anim* pAnim;

    switch (state) {
    case 1:
        if (timer == 0.0f) {
            pObj->mUnk80 = -1;
            pObj->mUnk7C = -1;
            pObj->mUnk88 = 0.0f;
            pObj->mUnk84 = 0.0f;
            pObj->mUnk8C = 0;
            pObj->mUnk78 = 0x0E;
            pObj->mUnk74 = 0x0E;
            return;
        }
        pAnim = (Unk802DB098Anim*)pObj->mpUnkF8;
        if (pAnim->unk24 == 2) {
            pObj->mUnk80 = -1;
            pObj->mUnk7C = -1;
            pObj->mUnk88 = 0.0f;
            pObj->mUnk84 = 0.0f;
            pObj->mUnk8C = 0;
            pObj->mUnk78 = 6;
            pObj->mUnk74 = 6;
            pObj->mUnk70 = 3;
        }
        return;
    case 2:
        if (timer == 0.0f) {
            pObj->mUnk80 = -1;
            pObj->mUnk7C = -1;
            pObj->mUnk88 = 0.0f;
            pObj->mUnk84 = 0.0f;
            pObj->mUnk8C = 0;
            pObj->mUnk78 = 6;
            pObj->mUnk74 = 6;
            pObj->mUnk70 = 2;
            fn_802DD00C(pObj);
            return;
        }
        {
            Unk802DB700ChainA* pA = (Unk802DB700ChainA*)lbl_804BF958;
            Unk802DB700ChainB* pB = (Unk802DB700ChainB*)pA->unk9C;
            Unk802DB700ChainC* pC = (Unk802DB700ChainC*)pB->unk434;
            u32 flags = pC->unk1C8;
            if (flags & 4) {
                ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 0x0A);
                return;
            }
            if (flags & 2) {
                ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 0x0C);
                return;
            }
            return;
        }
    case 3:
        if (timer != 0.0f) {
            return;
        }
        pObj->mUnk70 = 1;
        ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 0x0C);
        pObj->mUnk78 = 1;
        return;
    case 4:
    case 5:
        if (timer == 0.0f) {
            if (state == 4) {
                ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 0x0C);
                pObj->mUnk78 = 1;
                pObj->mUnk70 = 0;
            } else {
                if (pObj->mUnk74 == 4) {
                    pObj->mUnk70 = 2;
                } else {
                    pObj->mUnk70 = 1;
                }
            }
        }
        {
            Unk802DB700ChainD* pD = (Unk802DB700ChainD*)lbl_804BF958;
            Unk802DB700ChainE* pE = (Unk802DB700ChainE*)pD->unkAC;
            fn_80305900(pObj->mpUnkD8, pE->unkD0);
            return;
        }
    case 6:
        if (timer != 0.0f) {
            return;
        }
        pObj->mUnk70 = 1;
        return;
    case 7:
        if (timer != 0.0f) {
            return;
        }
        pObj->mUnk70 = 2;
        pObj->mUnk80 = -1;
        pObj->mUnk7C = -1;
        pObj->mUnk88 = 0.0f;
        pObj->mUnk84 = 0.0f;
        pObj->mUnk8C = 0;
        pObj->mUnk78 = 9;
        pObj->mUnk74 = 9;
        ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 0x0C);
        return;
    case 8:
    case 9:
        if (timer == 0.0f) {
            if (pObj->mUnk5C == 7) {
                ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 0x0D);
            } else {
                pObj->mUnk80 = -1;
                pObj->mUnk7C = -1;
                pObj->mUnk88 = 0.0f;
                pObj->mUnk84 = 0.0f;
                pObj->mUnk8C = 0;
                pObj->mUnk78 = 0x0E;
                pObj->mUnk74 = 0x0E;
            }
            pObj->mUnk70 = 3;
            return;
        }
        pAnim = (Unk802DB098Anim*)pObj->mpUnkF8;
        if (pAnim->unk24 == 2) {
            pObj->mUnk78 = 6;
            ResetAnim(pAnim, 0x0D);
        }
        return;
    case 10:
        if (timer != 0.0f) {
            return;
        }
        pObj->mUnk70 = 5;
        pObj->mUnk78 = 0x0A;
        ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 0x0C);
        return;
    case 11:
    case 12: {
        if (timer != 0.0f) {
            return;
        }
        s32 id = 0x0C;
        pObj->mUnk70 = 2;
        if (state == 0x0B) {
            id = 0x0B;
        }
        pObj->mUnk80 = -1;
        pObj->mUnk7C = -1;
        pObj->mUnk88 = 0.0f;
        pObj->mUnk84 = 0.0f;
        pObj->mUnk8C = 0;
        pObj->mUnk78 = id;
        pObj->mUnk74 = id;
        return;
    }
    case 13:
        if (timer != 0.0f) {
            return;
        }
        pObj->mUnk70 = 1;
        return;
    case 14:
        if (timer != 0.0f) {
            return;
        }
        pObj->mUnk70 = 2;
        pObj->mUnk80 = -1;
        pObj->mUnk7C = -1;
        pObj->mUnk88 = 0.0f;
        pObj->mUnk84 = 0.0f;
        pObj->mUnk8C = 0;
        pObj->mUnk78 = 0x0D;
        pObj->mUnk74 = 0x0D;
        return;
    default:
        return;
    }
}

/**
 * @brief Runs the animation state machine of the scene object
 *
 * @param pObj Scene object
 */
// TODO(fork): 98.30% registers: the 0x74/0x7C loads, the blend's float
// registers and case 12's 0.0f register still differ; the blend's instruction
// order needs the two-statement `blend +=` form, which scores one lower.
extern "C" void fn_802DB098(Unk802DAA84* pObj) {
    f32 step = lbl_804BDC30;
    s32 flag = 1;
    s32 mode = pObj->mUnk78;

    pObj->mUnk88 = pObj->mUnk84;

    if (mode != -1) {
        if (mode != pObj->mUnk74) {
            pObj->mUnk7C = pObj->mUnk74;
            pObj->mUnk74 = mode;
        }
        pObj->mUnk78 = -1;
    }

    if (pObj->mUnk74 != pObj->mUnk7C) {
        pObj->mUnk80 = pObj->mUnk7C;
        pObj->mUnk88 = 0.0f;
        pObj->mUnk84 = 0.0f;
        pObj->mUnk8C = 0;
    } else {
        pObj->mUnk84 += step;
    }

    f32 timer = pObj->mUnk84;
    pObj->mUnk7C = pObj->mUnk74;

    if (timer == 0.0f) {
        pObj->mpUnkE0->mUnk44 &= ~0x10;
        pObj->mpUnkE4->mUnk44 &= ~0x10;
        pObj->mpUnkE8[0]->mUnk44 &= ~0x10;
        pObj->mpUnkE8[1]->mUnk44 &= ~0x10;
        pObj->mpUnkE0->mUnk44 &= ~0x40;
        pObj->mpUnkE4->mUnk44 &= ~0x40;
        pObj->mpUnkE8[0]->mUnk44 &= ~0x40;
        pObj->mpUnkE8[1]->mUnk44 &= ~0x40;
    }

    if (pObj->mUnk74 == 1 || pObj->mUnk74 == 6) {
        if (fn_802D98BC(pObj, 0x10)) {
            s32 idx = pObj->mUnk3D4;
            Unk802DAA84Obj* pSub = pObj->mpUnkE8[idx];

            if (pSub->mUnk2F4 != 5) {
                ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 8);
            }
        }
    }

    switch (pObj->mUnk74) {
    case 1:
    case 6:
        if (pObj->mUnk80 == 2 || pObj->mUnk80 == 4 || pObj->mUnk80 == 5) {
            flag = 0;
        }
        if (fn_802D98BC(pObj, 0x1C)) {
            fn_80305BE8(pObj->mpUnkD4, 7, -1.0f);
        } else if (fn_802D98BC(pObj, 0x1D)) {
            fn_80305BE8(pObj->mpUnkD4, 8, -1.0f);
        }
        break;
    case 2: {
        flag = 0;
        if (timer == 0.0f) {
            ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 0x0C);
            fn_80306BD4(pObj->mpUnkDC);
        }
        Unk802DB098Input* pInput = (Unk802DB098Input*)pObj->mpUnkD8;
        if (pInput->unk00 == 1) {
            pObj->mUnk78 = 4;
            break;
        }
        f32 blend = pObj->mUnk1FC * (1.0f - pInput->unk1C) + pObj->mUnk200 * pInput->unk1C;
        f32 limit = pObj->mUnk204 * blend;
        if (timer >= (f32)pObj->mUnk3E0 * blend) {
            if (pObj->mUnk94 == 1 || pObj->mUnk94 == 6) {
                pObj->mUnk98 = 5;
            }
        }
        if (timer >= (f32)pObj->mUnk3E0 * limit) {
            if (pObj->mUnk94 == 1) {
                pObj->mUnk98 = 6;
            }
        }
        if (timer >= (f32)pObj->mUnk3E0) {
            if (pObj->mUnk80 == 0xA) {
                pObj->mUnk78 = 0xA;
                break;
            }
            pObj->mUnk98 = 5;
            pObj->mUnk78 = 1;
            break;
        }
        break;
    }
    case 4: {
        if (timer == 0.0f) {
            ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 0x0C);
            Unk802DB098Input* pInput = (Unk802DB098Input*)pObj->mpUnkD8;
            Unk802DB098Data* pData = (Unk802DB098Data*)pObj->mpUnkC4;
            pData->unk264 = pInput->unk14;
            pData->unk174 = 1;
            pObj->mUnk98 = 2;
            pObj->mUnk70 = 4;
        }
        if (((Unk802DB098Input*)pObj->mpUnkD8)->unk00 == 2) {
            pObj->mUnk78 = 5;
        }
        flag = 0;
        break;
    }
    case 5: {
        if (timer == 0.0f) {
            Unk802DB098Data* pData = (Unk802DB098Data*)pObj->mpUnkC4;
            pObj->mUnk98 = 3;
            pData->unk26C = 1.0f;
            pData->unk174 = 3;
        }
        if (fn_802D98BC(pObj, 0x0C)) {
            pObj->mUnk98 = 5;
            fn_80300268(pObj->mpUnkF0[0], 1);
            fn_80300268(pObj->mpUnkF0[1], 1);
            pObj->mUnk78 = 1;
            fn_80305A50(pObj->mpUnkD8);
            Unk802DB098Data* pData = (Unk802DB098Data*)pObj->mpUnkC4;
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
        ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 5);
        break;
    case 10:
        break;
    case 11:
        if (timer != 0.0f && ((Unk802DB098Byte*)pObj->mpUnk104)->unk340 == 0) {
            break;
        }
        ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 6);
        break;
    case 12: {
        if (timer != 0.0f) {
            bool isZero = ((Unk802DB098Float*)pObj->mpUnk100)->unk68 == 0.0f;
            if (!isZero) {
                break;
            }
        }
        ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 7);
        break;
    }
    case 13:
        if (timer != 0.0f) {
            break;
        }
        ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 9);
        break;
    case 14:
        if (timer != 0.0f) {
            break;
        }
        ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 0x0B);
        break;
    default:
        break;
    }

    if (timer == 0.0f && flag) {
        pObj->mUnk98 = 7;
    }
}

/**
 * @brief Interpolates the pose of the scene object
 *
 * @param pObj Scene object
 */
extern "C" void fn_802DAA84(Unk802DAA84* pObj) {
    const f32* pSrc = lbl_8038FC08;
    if (pObj->mUnk50 == 0xA && pObj->mUnk14 == 2) {
        pSrc = lbl_8038FC5C;
    }

    f32 t = 0.1f;

    InterpVec(&pObj->mUnk3E8, &pSrc[0], t);

    InterpVec(&pObj->mUnk3F4, &pSrc[3], t);

    InterpVec(&pObj->mUnk400, &pSrc[6], t);

    InterpVec(&pObj->mUnk40C, &pSrc[9], t);

    pObj->mUnk418 = InterpAngle(pSrc[12], pObj->mUnk418, t);
    pObj->mUnk41C = InterpAngle(pSrc[13], pObj->mUnk41C, t);
    pObj->mUnk420 = InterpAngle(pSrc[14], pObj->mUnk420, t);
    pObj->mUnk424 = InterpAngle(pSrc[15], pObj->mUnk424, t);
    pObj->mUnk428 = InterpAngle(pSrc[16], pObj->mUnk428, t);
    pObj->mUnk42C = InterpAngle(pSrc[17], pObj->mUnk42C, t);
    pObj->mUnk430 = InterpAngle(pSrc[18], pObj->mUnk430, t);
    pObj->mUnk434 = InterpAngle(pSrc[19], pObj->mUnk434, t);
    pObj->mUnk438 = InterpAngle(pSrc[20], pObj->mUnk438, t);
}
