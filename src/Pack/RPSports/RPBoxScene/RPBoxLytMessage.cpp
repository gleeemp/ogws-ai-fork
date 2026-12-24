#include <Pack/RPSports/RPBoxScene/RPBoxLytMessage.h>

#include <Pack/RPSports/RPBoxScene.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802F5A68.h>

// Extern Functions
extern "C" void fn_802F57A0(void* pArg, int id, f32 value, int arg5, int arg6);
extern "C" void fn_802F57CC(void* pArg, int id);
extern "C" int fn_802D98BC(void* pArg, int id);

// Extern Data
extern RPBoxScene* lbl_804BF958;

/**
 * @brief Sub object reached through an entry, as seen by this unit
 */
struct Unk803062C8Sub {
    u8 pad000[0x3E4]; // at 0x0
    s32 m3E4;         // at 0x3E4
};

/**
 * @brief Entry tested by fn_803062C8, as seen by this unit
 */
struct Unk803062C8Entry {
    u8 pad000[0xC];                 // at 0x0
    u16 m00C;                       // at 0xC
    u8 pad00E[0xE8 - 0xE];          // at 0xE
    Unk803062C8Sub* mp0E8[(0x3D4 - 0xE8) / 4]; // at 0xE8
    s32 m3D4;                       // at 0x3D4
};

/**
 * @brief Entry list owner, as seen by this unit
 */
struct Unk803062C8Base {
    u8 pad000[0x414];                  // at 0x0
    Unk803062C8Entry* entries[2];      // at 0x414
};

extern "C" void fn_803062C8(Unk80305E5C* pObj);

typedef void (Unk80305E5C::*BoxStateFunc)(f32);

//! Function of each state
static const BoxStateFunc sStateFuncs[] = {
    &Unk80305E5C::state0, &Unk80305E5C::state1, &Unk80305E5C::state2,
    &Unk80305E5C::state3, &Unk80305E5C::state4, &Unk80305E5C::state5,
    &Unk80305E5C::state6, &Unk80305E5C::state7, &Unk80305E5C::state8,
    &Unk80305E5C::state9,
};

/**
 * @brief Tells whether the shown message is at its end
 */
static inline bool IsDone(const Unk802F5A68Msg* pMsg) {
    return pMsg->mUnk00 == 1.0f;
}

/**
 * @brief Sets or clears the flag of a boxer and gives back which
 */
static inline int SetBoxFlag(u8* pFlag, u8 i, int on) {
    int set;
    if (on != 0) {
        set = 1;
        *pFlag |= 1 << i;
    } else {
        set = 0;
        *pFlag &= ~(1 << i);
    }
    return set;
}

/**
 * @brief Constructor
 */
Unk80305E5C::Unk80305E5C() {
    mState.Clear();
    m4A = 8;
}

extern "C" void fn_803068A0(Unk80305E5C* pObj) {
    pObj->mState.Clear();
    pObj->mState.mNextState = EUnk80305E5CState_0;
    pObj->mState.mState = EUnk80305E5CState_0;
    pObj->m44 = 0;
    pObj->mFlags = RPBoxFlags();
}

extern "C" void fn_8030673C(Unk80305E5C* pObj) {
    pObj->m44 &= ~0x18;
    fn_803062C8(pObj);
    pObj->m24 = 1.0f;
    pObj->mState.Calc(1.0f);
    (pObj->*sStateFuncs[pObj->mState.mState])(pObj->mState.GetTimer());

    const u32& rFlags = pObj->m44;
    if (rFlags & 0x20) {
        pObj->m44 |= 0x40;
    } else {
        pObj->m44 &= ~0x40;
    }

    const u32& rFlags2 = pObj->m44;
    if (rFlags2 & 1) {
        pObj->m44 |= 2;
    } else {
        pObj->m44 &= ~2;
    }

    pObj->m44 &= ~0x2A5;
    if (pObj->mState.mState == EUnk80305E5CState_9 || pObj->mState.mState == EUnk80305E5CState_5) {
        pObj->m44 |= 0x100;
    } else {
        pObj->m44 &= ~0x100;
    }
}

/**
 * @brief Gets one of the two boxers
 */
static inline Unk803062C8Entry* GetEntry(u8 i) {
    return ((Unk803062C8Base*)lbl_804BF958->mp9C)->entries[i];
}

extern "C" void fn_803062C8(Unk80305E5C* pObj) {
    pObj->m00 = 0;
    for (int i = 0; i < 2; i++) {
        Unk803062C8Entry* pEntry = GetEntry(i);
        Unk803062C8Entry* pOther = GetEntry(i == 0 ? 1 : 0);

        if ((pEntry->m00C & 1) == 0) {
            continue;
        }

        SetBoxFlag(&pObj->m28, i, fn_802D98BC(pEntry, 0));
        if (SetBoxFlag(&pObj->m31, i, fn_802D98BC(pEntry, 0x10))) {
            pObj->m40 = 0;
        }
        SetBoxFlag(&pObj->m2B, i, fn_802D98BC(pEntry, 0x14));
        SetBoxFlag(&pObj->m2C, i, fn_802D98BC(pEntry, 0x15));
        SetBoxFlag(&pObj->m30, i, fn_802D98BC(pEntry, 0x18));
        if (SetBoxFlag(&pObj->m32, i, fn_802D98BC(pEntry, 0xD))) {
            pObj->m3B = pOther->mp0E8[pOther->m3D4]->m3E4;
        }
        SetBoxFlag(&pObj->m33, i, fn_802D98BC(pEntry, 0x8));
        SetBoxFlag(&pObj->m34, i, fn_802D98BC(pEntry, 0x7));
        if (fn_802D98BC(pEntry, 0x7) != 0) {
            pObj->m3C = pObj->m3C + 1;
        }
        SetBoxFlag(&pObj->m35, i, fn_802D98BC(pEntry, 0x9));
        SetBoxFlag(&pObj->m29, i, fn_802D98BC(pEntry, 0x2));
        SetBoxFlag(&pObj->m2A, i, fn_802D98BC(pEntry, 0x4));
        SetBoxFlag(&pObj->m37, i, fn_802D98BC(pEntry, 0x1A));
        SetBoxFlag(&pObj->m39, i, fn_802D98BC(pEntry, 0x1E));
        SetBoxFlag(&pObj->m2E, i, fn_802D98BC(pEntry, 0x16));
        SetBoxFlag(&pObj->m2F, i, fn_802D98BC(pEntry, 0x17));
        SetBoxFlag(&pObj->m2D, i, fn_802D98BC(pEntry, 0x19));
        SetBoxFlag(&pObj->m3A, i, fn_802D98BC(pEntry, 0x1B));
    }

    if (pObj->m37 != 0) {
        pObj->m38 = pObj->m37;
    }

    if (pObj->mState.mState == EUnk80305E5CState_0) {
        if ((pObj->m44 & 1) != 0) {
            if (pObj->m31 == 0) {
                pObj->m40 = 0;
            } else {
                pObj->m40 = pObj->m40 + 1;
            }
        } else {
            pObj->m40 = 0;
        }
    } else {
        pObj->m40 = 0;
    }
}

void Unk80305E5C::state0(f32 value) {
    if ((m4A & 0x10) && m2F && (m44 & 1)) {
        mState.mNextState = EUnk80305E5CState_9;
        return;
    }

    if (m2A) {
        mState.mNextState = EUnk80305E5CState_5;
        return;
    }

    if (m2C) {
        mState.mNextState = EUnk80305E5CState_6;
        return;
    }

    if (m2B) {
        mState.mNextState = EUnk80305E5CState_3;
        return;
    }

    if (m2D) {
        mState.mNextState = EUnk80305E5CState_4;
        return;
    }

    if (m37) {
        mState.mNextState = EUnk80305E5CState_7;
        return;
    }

    if (m30) {
        return;
    }

    if (!(value >= 30.0f)) {
        return;
    }

    m44 |= 8;
}

void Unk80305E5C::state1(f32 value) {
    if (0.0f == value) {
        fn_802F57CC(lbl_804BF958->mpA8, 0);
    } else if (value >= 120.0f) {
        mState.mNextState = EUnk80305E5CState_2;
    }

    m44 |= 0x10;
    m24 = value / 120.0f;
}

void Unk80305E5C::state2(f32) {
    if ((m29 & m31) || m29 == 0 ||
        IsDone(lbl_804BF958->mpA8)) {
        fn_802F57A0(lbl_804BF958->mpA8, 0x1E, 1.0f, 0, 0);
        mState.mNextState = EUnk80305E5CState_0;
    }
}

void Unk80305E5C::state3(f32 value) {
    if (0.0f == value) {
        fn_802F57CC(lbl_804BF958->mpA8, 1);
        return;
    }

    bool isOne = 1.0f == lbl_804BF958->mpA8->mUnk00;
    if (isOne) {
        mState.mNextState = EUnk80305E5CState_0;
    }
}

void Unk80305E5C::state4(f32 value) {
    if (0.0f == value) {
        fn_802F57CC(lbl_804BF958->mpA8, 2);
        return;
    }

    bool isOne = 1.0f == lbl_804BF958->mpA8->mUnk00;
    if (isOne) {
        mState.mNextState = EUnk80305E5CState_0;
    }
}

void Unk80305E5C::state5(f32 value) {
    if (0.0f == value) {
        fn_802F57CC(lbl_804BF958->mpA8, 4);
    } else {
        bool isOne = 1.0f == lbl_804BF958->mpA8->mUnk00;
        if (isOne) {
            mState.mNextState = EUnk80305E5CState_0;
        }
    }

    if (m29 & m31) {
        fn_802F57A0(lbl_804BF958->mpA8, 4, 1.0f, 0, 0);
        mState.mNextState = EUnk80305E5CState_0;
    }
}

void Unk80305E5C::state6(f32 value) {
    if (0.0f == value) {
        fn_802F57CC(lbl_804BF958->mpA8, 1);
        return;
    }

    bool isOne = 1.0f == lbl_804BF958->mpA8->mUnk00;
    if (isOne) {
        mState.mNextState = EUnk80305E5CState_0;
    }
}

void Unk80305E5C::state7(f32 value) {
    if (0.0f == value) {
        fn_802F57CC(lbl_804BF958->mpA8, 3);
        return;
    }

    bool isOne = 1.0f == lbl_804BF958->mpA8->mUnk00;
    if (isOne) {
        mState.mNextState = EUnk80305E5CState_0;
    }
}

void Unk80305E5C::state8(f32 value) {
    if (0.0f == value) {
        fn_802F57CC(lbl_804BF958->mpA8, 3);
        return;
    }

    bool isOne = 1.0f == lbl_804BF958->mpA8->mUnk00;
    if (isOne) {
        mState.mNextState = EUnk80305E5CState_0;
    }
}

void Unk80305E5C::state9(f32 value) {
    if (0.0f == value) {
        fn_802F57CC(lbl_804BF958->mpA8, 5);
    } else if (m33 & m35) {
        fn_802F57A0(lbl_804BF958->mpA8, 0x1E, 1.0f, 0, 0);
        mState.mNextState = EUnk80305E5CState_0;
    }
}
