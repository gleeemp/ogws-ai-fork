#include <Pack/RPSports/RPBowScene/RPBowSound.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>

#include <math.h>
#include <string.h>

// Forward declarations
struct BowPad;
struct Unk80320EFCState;

// Declarations of functions defined in other units
extern "C" void fn_8031EB18(Unk80320EFCState* pState);
extern "C" void fn_80347A2C(BowPad* pPad);

/**
 * @brief Destroys and optionally frees the specified sound actor
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 *
 * TODO(fork): the nested null tests and the two explicit base destructors are
 * the destructor body the compiler inlined for the original's own `~T()`:
 * retail keeps four null tests (three before the handle set, one before the
 * base) and `pObj->~RPBowSoundActor()` cannot spell them, because it dispatches
 * through the vtable (50.09%) and the single-test form lands at 97.78%.
 */
extern "C" void* fn_80323680(RPBowSoundActor* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                pObj->TRPSndAudioHandles<8>::~TRPSndAudioHandles();
                pObj->RPSndAudioActorBase::~RPSndAudioActorBase();
            }
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Object holding the table fn_80321FB0 interpolates
 */
struct Unk804BF9A8 {
    u8 pad_00[0x4];  // offset 0x0, size 0x4
    f32* pTable;     // offset 0x4, size 0x4
};

// Declarations of data defined in other units
extern "C" Unk804BF9A8* lbl_804BF9A8;
extern "C" const s32 lbl_804C5DC8;

/**
 * @brief State object the unit keeps at field_0x518 of Unk80320EFC
 *
 * fn_8031EB18 (RPBowSwing.cpp) clears the 0xDC-byte block at 0x10 of it and
 * fn_80322114 tests the word at 0x78. TODO(fork): placeholder name; the rest of
 * the object is untouched by this unit, those two functions are the evidence.
 */
struct Unk80320EFCState {
    char unk00[0x78];  // at 0x0
    u32 mUnk78;        // at 0x78
};

/**
 * @brief Block at 0x4E8 of Unk80320EFC, cleared as one piece by the reset
 *
 * TODO(fork): placeholder names; the members are the words fn_803231A4 writes,
 * and nothing in the unit names them yet (R7 open naming).
 */
struct Unk80320EFCBlock {
    // total size: 0x30
    u32 mUnk4E8[2];                // at 0x4E8
    f32 mUnk4F0;                   // at 0x4F0
    u32 mUnk4F4;                   // at 0x4F4
    u8 mUnk4F8;                    // at 0x4F8
    char unk4F9[0x4FE - 0x4F9];    // at 0x4F9
    u8 mUnk4FE;                    // at 0x4FE
    char unk4FF[0x500 - 0x4FF];    // at 0x4FF
    f32 mUnk500;                   // at 0x500
    char unk504[0x50C - 0x504];    // at 0x504
    u8 mUnk50C;                    // at 0x50C
    char unk50D[0x510 - 0x50D];    // at 0x50D
    u32 mUnk510;                   // at 0x510
    u8 mUnk514;                    // at 0x514
    char unk515[0x518 - 0x515];    // at 0x515
};

/**
 * @brief Object operated on by this unit
 */
struct Unk80320EFC {
    // total size: 0x538
    u8 pad_00[0x4B4];              // at 0x0
    f32 field_0x4B4;               // at 0x4B4
    f32 field_0x4B8;               // at 0x4B8
    f32 field_0x4BC;               // at 0x4BC
    f32 field_0x4C0;               // at 0x4C0
    f32 field_0x4C4;               // at 0x4C4
    f32 field_0x4C8;               // at 0x4C8
    f32 field_0x4CC;               // at 0x4CC
    f32 field_0x4D0;               // at 0x4D0
    char unk4D4[0x4E8 - 0x4D4];    // at 0x4D4
    Unk80320EFCBlock mBlock;       // at 0x4E8
    Unk80320EFCState* mpUnk518;    // at 0x518
    u32 field_0x51C;               // at 0x51C
    u32 field_0x520;               // at 0x520
    BowPad* mpPad;                 // at 0x524
    u32 field_0x528;               // at 0x528
    RPBowSoundActor* mpSoundActor; // at 0x52C
    RPBowBallSndObject* mpBallSndObject; // at 0x530
    f32 field_0x534;               // at 0x534
};

/**
 * @brief Object tested against the bounds handled by this unit
 */
struct UnkBBox {
    // total size: 0x10
    f32 field_0x00;         // offset 0x0, size 0x4
    u8 pad_04[0x4];         // offset 0x4, size 0x4
    f32 field_0x08;         // offset 0x8, size 0x4
};

/**
 * @brief Bounds used by the test of this unit
 */
struct UnkBBoxBounds {
    // total size: 0x5C
    u8 pad_00[0x10];        // offset 0x0, size 0x10
    f32 field_0x10;         // offset 0x10, size 0x4
    u8 pad_14[0x38];        // offset 0x14, size 0x38
    f32 field_0x4C;         // offset 0x4C, size 0x4
    f32 field_0x50;         // offset 0x50, size 0x4
    f32 field_0x54;         // offset 0x54, size 0x4
    f32 field_0x58;         // offset 0x58, size 0x4
};

extern "C" void fn_80320EFC() {}

/**
 * @brief Interpolates the table of this object at the given position
 *
 * @param a Row selector
 * @param b Position inside the row
 * @return Interpolated value
 */
extern "C" f32 fn_80321FB0(f32 a, f32 b) {
    f32 t = a - 1.0f;
    s32 idx = (s32)t;

    if (idx >= 14) {
        idx = 14;
    }

    f32 frac = t - (f32)idx;

    if (idx < 0) {
        idx = 0;
        frac = 0.0f;
    }

    s32 n = lbl_804C5DC8;
    f32 values[32];

    if (n > 0) {
        f32* pLoBase = lbl_804BF9A8->pTable;
        f32* pHiBase = lbl_804BF9A8->pTable;

        for (s32 i = 0; i < n; i++) {
            s32 i0 = idx < 6 ? idx : 6;
            s32 i1 = idx + 1 < 6 ? idx + 1 : 6;

            f32 lo = pLoBase[i0 + 0x5ED];
            f32 hi = pHiBase[i1 + 0x5ED];

            if (lo < 0.0f) {
                lo = 0.0f;
            }

            if (hi < 0.0f) {
                hi = 0.0f;
            }

            values[i] = frac * (hi - lo) + lo;
            pLoBase += 16;
            pHiBase += 16;
        }
    }

    s32 j = (s32)b;
    f32 frac2 = b - (f32)j;

    if (j < 0) {
        j = 0;
    }

    if (j >= n - 1) {
        return values[n - 1];
    }

    return frac2 * (values[j + 1] - values[j]) + values[j];
}

extern "C" void fn_8032212C() {}

extern "C" u32 fn_80347B0C(BowPad* pPad);
extern "C" s32 fn_80347A38(BowPad* pPad);
extern "C" s32 fn_803477C0(BowPad* pPad);
extern "C" s32 fn_80347778(BowPad* pPad);
extern "C" s32 fn_80347850(BowPad* pPad);
extern "C" s32 fn_80347960(BowPad* pPad);

/**
 * @brief Updates the rolling sounds and the remote sound flags of the object
 *
 * @param pObj Object to update
 * @param arg Whether the ball's direction bounds are tested
 * @param f1 Sideways bound (a negative value takes the object's own)
 * @param f2 Depth bound (a negative value takes the object's own)
 *
 * TODO(fork): layout/types. The 0x4xx settings block has no named type yet,
 * so most of its fields are still read by offset, and the actor's
 * startSoundWithRemotePlayer slot is unverified.
 */
extern "C" void fn_80322B68(Unk80320EFC* pObj, s32 arg, f32 f1, f32 f2) {
    u8* p = (u8*)pObj;
    f32 f30 = f1;
    f32 f31 = f2;

    pObj->mpSoundActor->field_0x68 = fn_80347B0C(pObj->mpPad);
    pObj->mpBallSndObject->mRemoteFlag = fn_80347B0C(pObj->mpPad);

    if (f30 < 0.0f) {
        f30 = *(f32*)(p + 0x46c);
    }

    if (f31 < 0.0f) {
        f31 = *(f32*)(p + 0x470);
    }

    if (pObj->mBlock.mUnk4F8 != 0) {
        return;
    }

    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();

    if (fn_80347A38(pObj->mpPad)) {
        pObj->mBlock.mUnk4F4 = 1 - pObj->mBlock.mUnk4F4;

        u32 flag = fn_80347B0C(pObj->mpPad);
        if (pMgr->startSound(pMgr->getSystemSeHandle(), (unsigned int)0xB)) {
            pMgr->setRemote(flag);
        }

        flag = fn_80347B0C(pObj->mpPad);
        if (pMgr->startSound(pMgr->getSystemSeHandle(), (unsigned int)0xC)) {
            pMgr->setRemote(flag);
        }
    }

    bool b29 = true;
    bool b30 = true;

    if (arg != 0) {
        f32 s = sin(*(f32*)(p + 0x4ec));
        f32 c = -cos(*(f32*)(p + 0x4ec));
        f32 x = *(f32*)(p + 0x4f0) + (s / -c) * 20.0f;

        if (x < -(f30 - *(f32*)(p + 0x4e0))) {
            b29 = false;
        }

        if (x > f30 - *(f32*)(p + 0x4e0)) {
            b30 = false;
        }
    }

    bool b28 = false;
    bool b27 = false;
    f32 f29;

    if (pObj->mBlock.mUnk4F4 == 0) {
        f29 = pObj->mBlock.mUnk50C ? *(f32*)(p + 0x45c) : *(f32*)(p + 0x454);

        if (fn_803477C0(pObj->mpPad)) {
            if (b29) {
                b28 = true;
                *(f32*)(p + 0x4f0) -= f29;
            } else {
                b27 = true;
            }
        }

        if (fn_80347778(pObj->mpPad)) {
            if (b30) {
                b28 = true;
                *(f32*)(p + 0x4f0) += f29;
            } else {
                b27 = true;
            }
        }
    } else {
        f29 = pObj->mBlock.mUnk50C ? *(f32*)(p + 0x460) : *(f32*)(p + 0x458);

        if (fn_803477C0(pObj->mpPad)) {
            if (b29) {
                b28 = true;
                *(f32*)(p + 0x4ec) -= f29;
            } else {
                b27 = true;
            }
        }

        if (fn_80347778(pObj->mpPad)) {
            if (b30) {
                b28 = true;
                *(f32*)(p + 0x4ec) += f29;
            }
        }
    }

    if (*(f32*)(p + 0x4f0) < pObj->mBlock.mUnk500 - f30) {
        *(f32*)(p + 0x4f0) = pObj->mBlock.mUnk500 - f30;
        b27 = true;
    }

    if (*(f32*)(p + 0x4f0) > pObj->mBlock.mUnk500 + f30) {
        *(f32*)(p + 0x4f0) = pObj->mBlock.mUnk500 + f30;
        b27 = true;
    }

    if (*(f32*)(p + 0x4ec) < -f31) {
        *(f32*)(p + 0x4ec) = -f31;
        b27 = true;
    }

    if (*(f32*)(p + 0x4ec) > f31) {
        *(f32*)(p + 0x4ec) = f31;
        b27 = true;
    }

    u8 old514 = pObj->mBlock.mUnk514;
    pObj->mBlock.mUnk514 = 0;

    if (b27) {
        if (old514 == 0) {
            u32 flag = fn_80347B0C(pObj->mpPad);
            if (pMgr->startSound(pMgr->getSystemSeHandle(), (unsigned int)0x29)) {
                pMgr->setRemote(flag);
            }

            flag = fn_80347B0C(pObj->mpPad);
            if (pMgr->startSound(pMgr->getSystemSeHandle(), (unsigned int)0x2A)) {
                pMgr->setRemote(flag);
            }
        }

        pObj->mBlock.mUnk514 = 1;
    } else if (b28) {
        u32 flag = fn_80347B0C(pObj->mpPad);

        if (pObj->mBlock.mUnk4F4 == 0) {
            pObj->mpSoundActor->startSoundWithRemotePlayer(5, flag);
            flag = fn_80347B0C(pObj->mpPad);
            pObj->mpSoundActor->startSoundWithRemotePlayer(6, flag);
        } else {
            pObj->mpSoundActor->startSoundWithRemotePlayer(7, flag);
            flag = fn_80347B0C(pObj->mpPad);
            pObj->mpSoundActor->startSoundWithRemotePlayer(8, flag);
        }
    }

    bool b27b = false;

    if (pObj->mBlock.mUnk50C) {
        if (fn_80347850(pObj->mpPad) || fn_80347960(pObj->mpPad)) {
            b27b = true;

            if (fn_80347960(pObj->mpPad)) {
                pObj->mBlock.mUnk510 = 0;
            }
        }
    } else if (fn_80347850(pObj->mpPad)) {
        b27b = true;
    }

    if (b27b) {
        u8 s50c = pObj->mBlock.mUnk50C;
        pObj->mBlock.mUnk510 = 0;
        pObj->mBlock.mUnk50C = s50c ? 0 : 1;

        if (s50c) {
            u32 flag = fn_80347B0C(pObj->mpPad);
            if (pMgr->startSound(pMgr->getSystemSeHandle(), (unsigned int)0xD)) {
                pMgr->setRemote(flag);
            }

            flag = fn_80347B0C(pObj->mpPad);
            if (pMgr->startSound(pMgr->getSystemSeHandle(), (unsigned int)0xE)) {
                pMgr->setRemote(flag);
            }
        } else {
            u32 flag = fn_80347B0C(pObj->mpPad);
            if (pMgr->startSound(pMgr->getSystemSeHandle(), (unsigned int)0xF)) {
                pMgr->setRemote(flag);
            }

            flag = fn_80347B0C(pObj->mpPad);
            if (pMgr->startSound(pMgr->getSystemSeHandle(), (unsigned int)0x10)) {
                pMgr->setRemote(flag);
            }
        }
    }

    if (pObj->mBlock.mUnk50C) {
        pObj->mBlock.mUnk510 = 0;
    } else {
        pObj->mBlock.mUnk510++;
    }
}

/**
 * @brief Sets up the bowling object this unit operates on
 *
 * @param pObj Object to set up
 *
 * TODO(fork): 49% layout/types. The 0x4E4-byte settings block at 0x4 has no
 * named type yet, so its stores below are by offset, in retail order; the two
 * sound objects at 0x52C/0x530 are the header's RPBowSoundActor and
 * RPBowBallSndObject, and the rest of the layout is in Unk80320EFC.
 */
extern "C" void fn_80323228(Unk80320EFC* pObj) {
    u8* q = (u8*)pObj + 4;

    memset(q, 0, 0x4E4);

    pObj->mpSoundActor = new RPBowSoundActor();
    pObj->mpBallSndObject = new RPBowBallSndObject();

    *(f32*)(q + 0x460) = 0.1f;
    *(f32*)(q + 0x464) = 3.4f;
    *(f32*)(q + 0x4) = 2.28f;
    *(f32*)(q + 0x0) = 0.14f;
    *(f32*)(q + 0x8) = 0.57f;
    *(f32*)(q + 0x44c) = 2.0f;
    *(f32*)(q + 0x450) = 0.1f;
    *(f32*)(q + 0x454) = 0.0015f;
    *(f32*)(q + 0x458) = 0.05f;
    *(f32*)(q + 0x45c) = 0.0006f;
    *(f32*)(q + 0x468) = 6.0f;
    *(f32*)(q + 0x46c) = 0.14f;
    *(f32*)(q + 0x470) = 0.3f;
    *(f32*)(q + 0x474) = 1.2f;
    *(u8*)(q + 0x494) = 0;
    *(f32*)(q + 0x478) = 0.01f;
    *(nw4r::math::VEC3*)(q + 0x488) = nw4r::math::VEC3(-0.22f, 0.0f, -0.22f);
    *(nw4r::math::VEC3*)(q + 0x47c) = nw4r::math::VEC3(-1.0f, 1.0f, 0.0f);
    *(f32*)(q + 0x498) = 0.22f;
    *(f32*)(q + 0x49c) = 1.8f;
    *(f32*)(q + 0x4a0) = 1.8f;
    *(f32*)(q + 0x4a4) = 0.22f;
    *(u32*)(q + 0x4a8) = 15;
    *(f32*)(q + 0x4ac) = 85.0f;
    *(f32*)(q + 0x460) = 1.0f;
    *(f32*)(q + 0x464) = 3.4f;
    *(f32*)(q + 0x4b0) = -90.0f;
    *(f32*)(q + 0x4b4) = -20.0f;
    *(f32*)(q + 0x4b8) = 0.2f;
    *(f32*)(q + 0x4bc) = 1.0f;
    *(f32*)(q + 0x4c0) = 100.0f;
    *(f32*)(q + 0x4c4) = 180.0f;
    *(f32*)(q + 0x4c8) = 1.0f;
    *(f32*)(q + 0x4cc) = 0.1f;
    *(f32*)(q + 0x4d0) = 0.7f;
    *(u32*)(q + 0x4d4) = 50;
    *(f32*)(q + 0x4d8) = 0.8f;
    *(f32*)(q + 0x4dc) = 0.7f;
    *(f32*)(q + 0x4e0) = 0.15f;

    pObj->field_0x534 = 0.0f;
}

/**
 * @brief Maps an angle to a value between the two ranges of this object
 *
 * @param pObj Unknown object
 * @param angle Angle in radians
 * @return Mapped value
 */
extern "C" f32 fn_80321F0C(Unk80320EFC* pObj, f32 angle) {
    f32 deg = 180.0f * angle / 3.14159f;

    f32 t;

    if (deg < 0.0f) {
        t = (deg - pObj->field_0x4B4) / (pObj->field_0x4B8 - pObj->field_0x4B4);

        if (t < 0.0f) {
            t = 0.0f;
        }

        if (t > 1.0f) {
            t = 1.0f;
        }

        return pObj->field_0x4BC + t * (pObj->field_0x4C0 - pObj->field_0x4BC);
    }

    t = (deg - pObj->field_0x4C4) / (pObj->field_0x4C8 - pObj->field_0x4C4);

    if (t < 0.0f) {
        t = 0.0f;
    }

    if (t > 1.0f) {
        t = 1.0f;
    }

    return pObj->field_0x4CC + t * (pObj->field_0x4D0 - pObj->field_0x4CC);
}

/**
 * @brief Checks the state of the object handled by this unit
 *
 * @param pObj Unknown object
 * @return Whether the state is the expected one
 */
extern "C" u32 fn_80322114(Unk80320EFC* pObj) {
    return pObj->mpUnk518->mUnk78 == 2;
}

/**
 * @brief Stores the objects this unit works from and resets the state
 *
 * @param pObj Unknown object
 * @param pPad Pad whose latch the reset clears
 * @param pState State object the reset clears
 * @param c Third object
 * @param d Fourth object
 * @param e Flag written to the block's 0x4FE
 * @param value Value written to the block's 0x4F0 and 0x500
 */
extern "C" void fn_803231A4(Unk80320EFC* pObj, BowPad* pPad,
                            Unk80320EFCState* pState, u32 c, u32 d, u8 e,
                            f32 value) {
    pObj->mpPad = pPad;
    pObj->mpUnk518 = pState;

    pObj->field_0x51C = c;
    pObj->field_0x520 = d;

    memset(&pObj->mBlock, 0, sizeof(pObj->mBlock));

    pObj->mBlock.mUnk4FE = e;

    fn_8031EB18(pObj->mpUnk518);

    pObj->mBlock.mUnk500 = value;
    pObj->mBlock.mUnk4F0 = value;
    pObj->mBlock.mUnk510 = 1000;

    fn_80347A2C(pObj->mpPad);
}

/**
 * @brief Tests the specified objects against each other
 *
 * @param unused Unused
 * @param pBox Unknown object
 * @param pBounds Unknown object
 * @return Whether the two objects are apart
 */
extern "C" u32 fn_80323734(u32 unused, const UnkBBox* pBox,
                           const UnkBBoxBounds* pBounds) {
    (void)unused;

    if (pBox->field_0x08 < pBounds->field_0x10) {
        return 0;
    }

    if (pBox->field_0x00 > pBounds->field_0x4C && pBox->field_0x00 < pBounds->field_0x50 &&
        pBox->field_0x08 > pBounds->field_0x54 && pBox->field_0x08 < pBounds->field_0x58) {
        return 0;
    }

    return 1;
}
