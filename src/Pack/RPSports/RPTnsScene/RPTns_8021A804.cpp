#include <Pack/RPSports/RPTnsScene/RPTnsRandom.h>
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8021A5E4.h>

#include <nw4r/math.h>

// Extern Functions
extern "C" void fn_8021AFCC(void* pObj, s32 arg);
extern "C" void fn_8021C9D4(void* pObj, s32 arg);
extern "C" void fn_80219CD8(void* pObj);
extern "C" BOOL fn_8021C4BC(void* pObj, f32 value);

// Extern Data
extern "C" void* lbl_803C3D08[];
extern "C" u8 lbl_803C3CD8[];
extern "C" f32 lbl_804A4770[3];
extern "C" void fn_80219840(Unk803C3D08* pObj, RPTnsSndEntry* pEntry,
                            nw4r::math::_VEC3* pDir, f32 value, f32 power);
extern "C" void fn_80219968(Unk803C3D08* pObj, nw4r::math::_VEC3* pOut, s32 arg,
                            nw4r::math::_VEC3* pPos, f32 angle, f32 rate);
extern "C" void fn_802232F0(void* pOther, f32 value);
extern "C" void fn_80219AFC(Unk803C3C78* pObj, RPTnsSndEntry* pEntry);
extern "C" s32 fn_8021CAD4(void* pObj);
extern "C" void fn_8021AB58(Unk803C3D08* pObj);

typedef void (Unk803C3D08::*Unk803C3D08Pmf)();


extern "C" void fn_8021B118(Unk803C3D08* pObj) {
    if (--pObj->mUnk10 == 0) {
        fn_8021AFCC(pObj, 0);
    }
}

extern "C" void fn_8021B134(Unk803C3D08* pObj) {
    if (--pObj->mUnk10 == 0) {
        fn_8021C9D4(pObj->mpUnk04, 2);
    }
}

extern "C" void* fn_8021B98C(Unk803C3D08* pObj) {
    fn_80219CD8(pObj);
    *(void**)pObj = lbl_803C3D08;
    return pObj;
}

Unk803C3D08::~Unk803C3D08() {}

extern "C" void fn_8021BA24(RPTnsSndObject* pObj) {
    for (s32 i = 5; i >= 0; i--) {
        pObj->mppEffects[i * 2]->forceKill();
        pObj->mppEffects[i * 2 + 1]->forceKill();
    }
}

extern "C" void fn_8021BA8C(RPTnsSndObject* pObj, s32 arg) {
    s32 index;
    if (arg == 0) {
        index = 5;
    } else {
        RPTnsSndSub* pData = pObj->mpUnk38;
        if (pData->mUnk8 >= 0) {
            index = pData->mUnk04;
        } else {
            index = 4;
        }
    }
    pObj->mppEffects[index * 2]->create();
    pObj->mppEffects[index * 2 + 1]->create();
}

extern "C" void fn_8021B880(Unk803C3D08* pObj) {
    Unk803C3D08Pmf* pPmf =
        (Unk803C3D08Pmf*)(lbl_803C3CD8 + pObj->mUnk0C * 0xC);
    (pObj->**pPmf)();
}

extern "C" void fn_8021B154(Unk803C3D08* pObj) {
    RPTnsSndObject* pOther = pObj->mpUnk04;
    if (pOther->mFlagsC0 & 1) {
        if (--pObj->mUnk10 <= 0) {
            if (fn_8021C4BC(pOther, 1.0f)) {
                fn_8021AFCC(pObj, 2);
            }
        }
    }
}

extern "C" void fn_8021B360(Unk803C3D08* pObj) {
    s32 one = 1;

    pObj->mUnk14 = one;
    if (fn_8021CAD4(pObj->mpUnk04) != 0) {
        fn_8021AB58(pObj);
    } else {
        pObj->mUnk14 = one;
    }
    pObj->mUnk18.x = lbl_804A4770[0];
    pObj->mUnk18.y = lbl_804A4770[1];
    pObj->mUnk18.z = lbl_804A4770[2];
    pObj->mUnk30.x = lbl_804A4770[0];
    pObj->mUnk30.y = lbl_804A4770[1];
    pObj->mUnk30.z = lbl_804A4770[2];
    pObj->mUnk48.x = lbl_804A4770[0];
    pObj->mUnk48.y = lbl_804A4770[1];
    pObj->mUnk48.z = lbl_804A4770[2];
    pObj->mUnk3C.x = lbl_804A4770[0];
    pObj->mUnk3C.y = lbl_804A4770[1];
    pObj->mUnk3C.z = lbl_804A4770[2];
    pObj->mUnk54.x = lbl_804A4770[0];
    pObj->mUnk54.y = lbl_804A4770[1];
    pObj->mUnk54.z = lbl_804A4770[2];
    pObj->mUnk6C = -1;
}

/**
 * @brief Object the function below initialises
 *
 * TODO(fork): placeholder name; the table values come from lbl_804A4770.
 */
struct Unk8021B8B8Obj {
    char unk0[0xC];                 // at 0x0
    u32 mUnkC;                      // at 0xC
    u32 mUnk10;                     // at 0x10
    u32 mUnk14;                     // at 0x14
    nw4r::math::VEC3 mUnk18;        // at 0x18
    nw4r::math::VEC3 mUnk24;        // at 0x24 (z at 0x2C is -1.0f)
    nw4r::math::VEC3 mUnk30;        // at 0x30
    nw4r::math::VEC3 mUnk3C;        // at 0x3C
    nw4r::math::VEC3 mUnk48;        // at 0x48
    nw4r::math::VEC3 mUnk54;        // at 0x54
    nw4r::math::VEC3 mUnk60;        // at 0x60
    s32 mUnk6C;                     // at 0x6C
    u32 mUnk70;                     // at 0x70
    s32 mUnk74;                     // at 0x74
};

extern "C" void fn_8021B8B8(Unk8021B8B8Obj* pObj) {
    pObj->mUnkC = 0;
    pObj->mUnk10 = 0;
    pObj->mUnk14 = 0;
    pObj->mUnk18.x = lbl_804A4770[0];
    pObj->mUnk18.y = lbl_804A4770[1];
    pObj->mUnk18.z = lbl_804A4770[2];
    pObj->mUnk24.x = lbl_804A4770[0];
    pObj->mUnk24.y = lbl_804A4770[1];
    pObj->mUnk24.z = -1.0f;
    pObj->mUnk30.x = lbl_804A4770[0];
    pObj->mUnk30.y = lbl_804A4770[1];
    pObj->mUnk30.z = lbl_804A4770[2];
    pObj->mUnk3C.x = lbl_804A4770[0];
    pObj->mUnk3C.y = lbl_804A4770[1];
    pObj->mUnk3C.z = lbl_804A4770[2];
    pObj->mUnk48.x = lbl_804A4770[0];
    pObj->mUnk48.y = lbl_804A4770[1];
    pObj->mUnk48.z = lbl_804A4770[2];
    pObj->mUnk54.x = lbl_804A4770[0];
    pObj->mUnk54.y = lbl_804A4770[1];
    pObj->mUnk54.z = lbl_804A4770[2];
    pObj->mUnk60.x = lbl_804A4770[0];
    pObj->mUnk60.y = lbl_804A4770[1];
    pObj->mUnk60.z = lbl_804A4770[2];
    pObj->mUnk6C = -1;
    pObj->mUnk70 = 0;
    pObj->mUnk74 = -1;
}

/**
 * @brief Blends the aim target and curves the ball at random
 *
 * @param pObj Object
 * @param pEntry Ball
 */
extern "C" void fn_8021B440(Unk803C3D08* pObj, RPTnsSndEntry* pEntry) {
    pObj->mUnk08 = RPTnsRandom::getF32();

    if (0.0f == pObj->mUnk60.z) {
        f32 rate = pObj->mpUnk04->mpUnk14->mUnk14f;
        f32 angle = pObj->mpUnk04->mpUnk14->mUnk0C;
        fn_80219968(pObj, &pObj->mUnk60, pObj->mpUnk04->mpUnk14->mUnk8,
                    &pEntry->mVec08, angle, rate);
    }

    if (RPTnsRandom::getF32() >= 0.85f) {
        fn_80219840(pObj, pEntry, &pObj->mUnk60, pObj->mUnk08,
                    0.5f * RPTnsRandom::getF32() + 0.5f);
    } else {
        fn_80219840(pObj, pEntry, &pObj->mUnk60, pObj->mUnk08,
                    0.5f * RPTnsRandom::getF32());
    }

    RPTnsSndObject* pPlayer = pObj->mpUnk04;
    if (RPTnsRandom::getF32() <= 0.3f) {
        f32 curve;

        if (RPTnsRandom::getF32() >= 0.5f) {
            curve = pPlayer->mUnkA0 * RPTnsRandom::getF32();
        } else {
            curve = -pPlayer->mUnkA4 * RPTnsRandom::getF32();
        }

        fn_802232F0(pEntry, curve);
    } else {
        fn_802232F0(pEntry, 0.0f);
    }
}

/**
 * @brief Draws the next value from the random generator into the object
 *
 * @param pObj Object
 * @param pEntry Ball
 */
extern "C" void fn_8021B7E0(Unk803C3D08* pObj, RPTnsSndEntry* pEntry) {
    pObj->mUnk08 = RPTnsRandom::getF32();

    fn_80219AFC(pObj, pEntry);
    fn_8021AFCC(pObj, 0);
}

extern "C" void* fn_8021CA94(void* pObj);
extern "C" void* fn_8021CA74(void* pObj);
extern "C" s32 fn_8021CAD4(void* pObj);
extern "C" void* fn_8021CB54(void* pObj);
extern "C" s32 fn_801BE1A8(nw4r::math::_VEC3* pOut,
                           const nw4r::math::_VEC3* pIn);

/**
 * @brief Chooses at random where the player aims
 *
 * @param pObj Object
 */
extern "C" void fn_8021A804(Unk803C3D08* pObj) {
    nw4r::math::VEC3 target(0.0f, 0.0f, -125.0f);

    void* pOther = fn_8021CA94(pObj->mpUnk04);
    if (fn_8021CAD4(pOther) != 0) {
        pOther = fn_8021CA74(pObj->mpUnk04);
    }

    if (RPTnsRandom::getF32() >= 0.5f) {
        target.x = 53.825f * RPTnsRandom::getSignedF32();
    } else {
        if (((nw4r::math::VEC3*)fn_8021CB54(pOther))->x >= 12.5f) {
            target.x = 28.825f * RPTnsRandom::getF32() + 25.0f;
        } else if (((nw4r::math::VEC3*)fn_8021CB54(pOther))->x <= -12.5f) {
            target.x = -25.0f - 28.825f * RPTnsRandom::getF32();
        } else {
            target.x = 28.825f * RPTnsRandom::getF32() + 25.0f;
            if (RPTnsRandom::getS32() & 1) {
                target.x = -target.x;
            }
        }
    }

    pObj->mUnk18 = target;
    pObj->mUnk24.x = pObj->mUnk18.x - pObj->mUnk3C.x;
    pObj->mUnk24.y = 0.0f;
    pObj->mUnk24.z = pObj->mUnk18.z - pObj->mUnk3C.z;

    if (fn_801BE1A8(&pObj->mUnk24, &pObj->mUnk24) == 0) {
        pObj->mUnk24.x = pObj->mUnk24.y = 0.0f;
        pObj->mUnk24.z = -1.0f;
    }
}

extern "C" s32 fn_8021C480(void* pObj);
extern "C" RPTnsSndEntry* fn_8021BD48(RPTnsSndObject* pObj);
extern "C" void fn_8021D26C(RPTnsSndObject* pObj, nw4r::math::VEC3* pOut,
                            nw4r::math::VEC3* pIn);
extern "C" void fn_802233D8(RPTnsSndEntry* pEntry, s32 arg,
                            nw4r::math::VEC3* pVec, s32 arg2);
extern "C" void fn_8021A6B0(Unk803C3D08* pObj);
extern "C" RPTnsSndMgr* lbl_804BF768;

/**
 * @brief Updates the tennis target vector from the object's axes
 *
 * @param pObj Object
 * @return State, or -1 when it cannot continue
 */
extern "C" s32 fn_8021AD38(Unk803C3D08* pObj) {
    if ((s32)lbl_804BF768->mpInfoHolder->mpInfo->mUnk04 != 2) {
        return -1;
    }
    if (fn_8021C480(pObj->mpUnk04) == 0) {
        return -1;
    }
    RPTnsSndEntry* pEntry = fn_8021BD48(pObj->mpUnk04);
    if (pEntry == NULL) {
        return -1;
    }
    if (fn_8021CAD4(pObj->mpUnk04) != 0 && pEntry->mUnk1C4 == 2) {
        return -1;
    }
    if (pObj->mUnk14 == 0) {
        return -1;
    }

    pObj->mUnk30 = pObj->mUnk48;
    pObj->mUnk3C = pObj->mUnk54;

    fn_8021A804(pObj);
    fn_8021A6B0(pObj);

    f32 f0 = pObj->mUnk24.x * pObj->mUnk30.x + pObj->mUnk24.y * pObj->mUnk30.y +
             pObj->mUnk24.z * pObj->mUnk30.z;
    f32 f1 = pObj->mUnk24.x * pObj->mUnk48.x + pObj->mUnk24.y * pObj->mUnk48.y +
             pObj->mUnk24.z * pObj->mUnk48.z;

    if (0.0f != f0) {
        if (0.0f == f1 || f0 > f1) {
            if (f0 > 0.99f) {
                pObj->mUnk60 = pObj->mUnk24;
            } else {
                if (fn_8021CAD4(pObj->mpUnk04) != 0) {
                    return -1;
                }
                pObj->mUnk60 = pObj->mUnk30;
            }
            return pObj->mUnk6C;
        }
        return -1;
    }

    pObj->mUnk60.x = lbl_804A4770[0];
    pObj->mUnk60.y = lbl_804A4770[1];
    pObj->mUnk60.z = lbl_804A4770[2];

    nw4r::math::VEC3 vec1;
    fn_8021D26C(pObj->mpUnk04, &vec1, &pEntry->mVec08);
    if (vec1.z - ((nw4r::math::VEC3*)fn_8021CB54(pObj->mpUnk04))->z >=
        0.0f) {
        return -1;
    }

    nw4r::math::VEC3 vec2;
    fn_802233D8(pEntry, 5, &vec2, 0);
    fn_8021D26C(pObj->mpUnk04, &vec2, &vec2);
    if (vec2.z - ((nw4r::math::VEC3*)fn_8021CB54(pObj->mpUnk04))->z <
        0.0f) {
        return -1;
    }
    return !(vec2.x - ((nw4r::math::VEC3*)fn_8021CB54(pObj->mpUnk04))->x >=
             0.0f);
}


/**
 * @brief Updates the shot's aim from the player position
 */
extern "C" void fn_8021B1BC(Unk803C3D08* pObj) {
    if (pObj->mpUnk04->mUnkBC == 1) {
        fn_8021AFCC(pObj, 1);
        return;
    }

    if (pObj->mUnk14 == 0) {
        RPTnsSndEntry* p = fn_8021BD48(pObj->mpUnk04);

        if (p != NULL) {
            if (*(s32*)((u8*)p + 0x1CC) != 0) {
                nw4r::math::VEC3 vec;

                fn_8021D26C(pObj->mpUnk04, &vec, &p->mVec08);
                if (vec.z < 40.0f) {
                    pObj->mUnk14 = 1;
                }
            }
        }
    }

    if (pObj->mUnk74 < 0) {
        s32 id = fn_8021AD38(pObj);

        pObj->mUnk74 = id;
        if (id >= 0) {
            if (PSVECMag((const Vec*)((u8*)fn_8021BD48(pObj->mpUnk04) + 0x1B8)) >
                1.1f) {
                pObj->mUnk70 = 10.0f * pObj->mpUnk04->mUnkB8 *
                               RPTnsRandom::getF32();
                pObj->mUnk60.z = 0.0f;
            } else {
                pObj->mUnk70 = 0;
            }
        }
    }

    if (pObj->mUnk74 >= 0) {
        if (--pObj->mUnk70 < 0) {
            pObj->mUnk70 = 0;
            fn_8021C9D4(pObj->mpUnk04, pObj->mUnk74);
            fn_8021AFCC(pObj, 3);
        }
    }
}


// Declarations of functions defined in other units
extern "C" void fn_802190E0(void* pObj, f32 arg, nw4r::math::VEC3* pOut1,
                            f32* pOut2);
extern "C" u32 fn_8021CAB4(u8* pObj);

/**
 * @brief Chooses the aim target's move state from the distance to the sound position
 *
 * @param pObj Object
 */
// TODO(fork): 96.08% registers: the structure and the LCG's statement order follow
// retail; left are the register homes (retail keeps pObj in r31 and pEntry in r30,
// here reversed), the mid-function float registers, and a 12-byte stack vector retail
// keeps in memory (two stfs, no source shape reproduced it), which leaves our frame
// 0x10 short of retail's 0x50.
extern "C" void fn_8021AB58(Unk803C3D08* pObj) {
    RPTnsSndEntry* pEntry = fn_8021BD48(pObj->mpUnk04);
    if (pEntry == NULL) {
        pObj->mUnk14 = 0;
        return;
    }

    nw4r::math::VEC3 vec1;
    nw4r::math::VEC3 delta;
    f32 w;
    fn_802190E0(pEntry->mpUnk1E0, 1.0f, &vec1, &w);

    RPTnsSndObject* pOther = (RPTnsSndObject*)fn_8021CAB4((u8*)pObj->mpUnk04);

    delta.x = vec1.x - pOther->mVecs[0].x;
    delta.z = vec1.z - pOther->mVecs[0].z;
    f32 dist = nw4r::math::FSqrt(delta.x * delta.x + delta.z * delta.z);

    f32 ratio = dist / 80.0f;
    if (ratio > 1.0f) {
        ratio = 1.0f;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }

    f32 scale = 0.425f * ratio + 0.075f;
    scale *= pObj->mpUnk04->mUnkA8;
    delta.z = pEntry->mVec08.z - pObj->mpUnk04->mVecs[0].z;

    f32 frame = (nw4r::math::FAbs(delta.z) - 40.0f) / 80.0f;
    if (frame > 1.0f) {
        frame = 1.0f;
    } else if (frame < 0.0f) {
        frame = 0.0f;
    }

    scale *= 0.8f * frame + 0.2f;
    f32 rnd = RPTnsRandom::getF32();

    if (rnd >= scale) {
        pObj->mUnk14 = 0;
    } else {
        pObj->mUnk14 = 1;
    }
}

/**
 * @brief Moves the aim target's state machine into state @p arg
 *
 * @param pArg Object
 * @param arg State to move to
 */
// TODO(fork): 98.73% registers: 29 of 83 instructions differ in colouring only (the LCG's
// product takes r5 and seed2 r7 where retail keeps the product in r6 and seed2 in r5).
// Declaration order, statement order, `^=` against a plain assignment, and hoisting both
// seeds to function scope all compile to these same bytes (an earlier attempt).
extern "C" void fn_8021AFCC(void* pArg, s32 arg) {
    Unk803C3D08* pObj = (Unk803C3D08*)pArg;

    switch (arg) {
    case 0:
        pObj->mUnk74 = -1;
        break;
    case 1: {
        RPTnsRandom::step();
        pObj->mUnk10 = 0x78;
        break;
    }
    case 2: {
        f32 f2 = pObj->mpUnk04->mUnk84;
        f32 f3;

        if (f2 > 1.0f) {
            f3 = 0.4f * (f2 - 1.0f) + 0.1f;
        } else {
            f3 = (0.1f * (f2 - 0.2f)) / 0.8f;
        }

        f32 r = RPTnsRandom::getF32();

        if (r < f3) {
            pObj->mUnk10 = 0x24;
        } else {
            pObj->mUnk10 = 0x32;
        }
        break;
    }
    case 3:
        pObj->mUnk10 = 0x14;
        break;
    }
    pObj->mUnk0C = arg;
}
