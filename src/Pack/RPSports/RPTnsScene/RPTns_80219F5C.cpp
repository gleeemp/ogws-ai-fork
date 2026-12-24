#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8021A5E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022C4A4.h>

#include <egg/core.h>
#include <nw4r/math.h>

// Data left in the retail binary, not yet reproduced from source

// Extern Functions
extern "C" void fn_802232F0(RPTnsSndEntry* pEntry, f32 value);
extern "C" void fn_8021C0F0(RPTnsSndObject* pObj, RPTnsSndEntry* pArg);

// Extern Data
extern "C" Unk803C38C8* lbl_804BF770;

extern "C" void fn_8021C9D4(RPTnsSndObject* pObj, s32 arg);
extern "C" s32 fn_80221F20(RPTnsSndSub* pSub, s32 arg0, s32 arg1, s32 arg2,
                           s32 arg3, s32 arg4);
extern "C" RPTnsSndEntry* fn_8021BD48(RPTnsSndObject* pObj);
extern "C" void fn_802233D8(RPTnsSndEntry* pEntry, s32 arg,
                            nw4r::math::VEC3* pVec, s32 arg2);
extern "C" void fn_8021D26C(RPTnsSndObject* pObj, nw4r::math::VEC3* pOut,
                            nw4r::math::VEC3* pIn);
extern "C" nw4r::math::VEC3* fn_8021CB54(RPTnsSndObject* pObj);

// Extern Functions
extern "C" f64 asin(f64 x);
extern "C" void fn_8024BF58(Unk8024C010* pObj, s32 controller, u32 value);
extern "C" void fn_8022E534(Unk8022E534* pObj, s32 index);
extern "C" BOOL fn_8021C4BC(RPTnsSndObject* pObj, f32 value);

/**
 * @brief Object at lbl_804BF768, as far as this unit reads it
 *
 * TODO(fork): the scene object at lbl_804BF768 is declared in no header yet;
 * only the pointer at 0x2C is recovered here.
 */
class Unk804BF768Head {
public:
    char unk0[0x2C];        // at 0x0
    RPTnsSndSub* mpUnk2C;  // at 0x2C
};

// Extern Data
extern "C" Unk804BF768Head* lbl_804BF768;

// The two constants the neighbouring unit RPTns_802178E0.cpp keeps in its own
// pool; both files read them there.
extern "C" const f32 lbl_804C24A0; // 1.0f
extern "C" const f32 lbl_804C24A4; // 0.0f

/**
 * @brief nw4r::math::FSqrt against the shared 0.0f
 *
 * @details Retail reads the 0.0f of this clamp from lbl_804C24A4, not from a
 * literal of its own pool, so the header's inline (which holds 0.0f) is
 * written out here with the shared constant.
 *
 * @param x Value
 */
static inline f32 Sqrt(f32 x) {
    return x <= lbl_804C24A4 ? lbl_804C24A4 : x * nw4r::math::FrSqrt(x);
}

/**
 * @brief Resets the state of this object and its timer
 *
 * @param pObj Object
 */
extern "C" void fn_8021A5C8(Unk803C3CA8* pObj) {
    pObj->mpTarget = NULL;
    pObj->mUnk14 = 0;
    pObj->mUnk08 = lbl_804C24A4;
    pObj->mUnk1C = lbl_804C24A4;
}

/**
 * @brief Updates the aim's length, angle and hold state
 *
 * @param pObj Object
 */
extern "C" void fn_8021A3BC(Unk803C3CA8* pObj) {
    if (lbl_804BF768->mpUnk2C->mUnk14 == 1) {
        return;
    }

    RPTnsSndObject* pSound = pObj->mpUnk04;
    s32 state;

    if (pSound->mUnkBC == 0) {
        state = 2;
    } else if (pSound->mUnkBC == 1) {
        if (pSound->mpUnk38->mUnk14 != 0) {
            state = 1;
        } else {
            state = 0;
        }
    } else {
        state = pSound->mUnk80;
    }

    fn_8024BF58(pObj->mpUnk0C, pSound->mpUnk38->mUnk8, state);
    fn_8022E534((Unk8022E534*)pObj->mpUnk10, pObj->mpUnk04->mpUnk38->mUnk8);

    pObj->mUnk08 = Sqrt(pObj->mpUnk0C->mUnk4434);
    if (pObj->mUnk08 > lbl_804C24A0) {
        pObj->mUnk08 = lbl_804C24A0;
    } else if (pObj->mUnk08 < lbl_804C24A4) {
        pObj->mUnk08 = lbl_804C24A4;
    }

    Sqrt(pObj->mpUnk0C->mUnk4434);
    pObj->mpUnk04->mpUnk14->mUnk54 =
        (f32)asin((f64)-pObj->mpUnk0C->mUnk4438);

    if (pObj->mUnk14 > lbl_804C24A4) {
        pObj->mUnk14--;
    }

    if (pObj->mpUnk04->mUnkBC == 1) {
        BOOL flag = FALSE;

        if (EGG::CoreControllerMgr::instance()
                ->getNthController(pObj->mpUnk04->mpUnk38->mUnk8)
                ->downTrigger(EGG::cCORE_BUTTON_A)) {
            flag = TRUE;
        }

        if (((Unk8022E534*)pObj->mpUnk10)->mUnk42C != 0) {
            f32 f = ((Unk8022E534*)pObj->mpUnk10)->mUnk430;

            flag = TRUE;
            if (f > lbl_804C24A0) {
                f = lbl_804C24A0;
            }
            if (f < lbl_804C24A4) {
                f = lbl_804C24A4;
            }
        }

        if (flag && fn_8021C4BC(pObj->mpUnk04, lbl_804C24A0)) {
            pObj->mUnk14 = 0x14;
        }
    }
}

/**
 * @brief Unused stub
 */
extern "C" void fn_8021A3B8() {}

/**
 * @brief Resets the state of this object
 *
 * @param pObj Object
 */
extern "C" void fn_8021A3A4(Unk803C3CA8* pObj) {
    pObj->mpTarget = NULL;
    pObj->mUnk1C = lbl_804C24A4;
}

/**
 * @brief Switches the object's state from the target distance
 *
 * @param pObj Object
 * @param state Requested state
 */
extern "C" void fn_8021A110(Unk803C3CA8* pObj, s32 state) {
    if (pObj->mpUnk04->mUnkBC == 1) {
        if (pObj->mpUnk04->mpEntryC8 != NULL && pObj->mUnk14 == 0 &&
            pObj->mpUnk04->mpUnk14->mUnk8 == 3) {
            fn_8021C9D4(pObj->mpUnk04, 2);
        }
        return;
    }
    if (state == pObj->mpUnk04->mpUnk14->mUnk8) {
        return;
    }
    if (lbl_804BF770->mUnk10 != 0) {
        if (state == 0) {
            if (fn_80221F20(pObj->mpUnk04->mpUnk14, 0, 0, 0, 0, 0) != 0) {
                fn_8021C9D4(pObj->mpUnk04, 0);
                return;
            }
            if (fn_80221F20(pObj->mpUnk04->mpUnk14, 1, 0, 0, 0, 0) != 0) {
                fn_8021C9D4(pObj->mpUnk04, 1);
                return;
            }
            RPTnsSndEntry* pTarget = fn_8021BD48(pObj->mpUnk04);
            if (pTarget == NULL) {
                fn_8021C9D4(pObj->mpUnk04, 0);
                return;
            }
            nw4r::math::VEC3 vec;
            fn_802233D8(pTarget, 5, &vec, 0);
            fn_8021D26C(pObj->mpUnk04, &vec, &vec);
            if (vec.x - fn_8021CB54(pObj->mpUnk04)->x >= lbl_804C24A4) {
                fn_8021C9D4(pObj->mpUnk04, 0);
                return;
            }
            fn_8021C9D4(pObj->mpUnk04, 1);
        } else {
            if (fn_80221F20(pObj->mpUnk04->mpUnk14, 1, 0, 0, 0, 0) != 0) {
                fn_8021C9D4(pObj->mpUnk04, 1);
                return;
            }
            if (fn_80221F20(pObj->mpUnk04->mpUnk14, 0, 0, 0, 0, 0) != 0) {
                fn_8021C9D4(pObj->mpUnk04, 0);
                return;
            }
            RPTnsSndEntry* pTarget = fn_8021BD48(pObj->mpUnk04);
            if (pTarget == NULL) {
                fn_8021C9D4(pObj->mpUnk04, 1);
                return;
            }
            nw4r::math::VEC3 vec;
            fn_802233D8(pTarget, 5, &vec, 0);
            fn_8021D26C(pObj->mpUnk04, &vec, &vec);
            if (vec.x - fn_8021CB54(pObj->mpUnk04)->x >= lbl_804C24A4) {
                fn_8021C9D4(pObj->mpUnk04, 0);
                return;
            }
            fn_8021C9D4(pObj->mpUnk04, 1);
        }
    } else {
        if (state == 0) {
            fn_8021C9D4(pObj->mpUnk04, 0);
        } else {
            fn_8021C9D4(pObj->mpUnk04, 1);
        }
    }
}

/**
 * @brief Follows the target's launch speed and passes the result on
 *
 * @param pObj Object
 */
extern "C" void fn_80219F5C(Unk803C3CA8* pObj) {
    RPTnsSndEntry* pTarget = pObj->mpTarget;
    if (pTarget == NULL) {
        return;
    }

    RPTnsSndObject* pSound = pObj->mpUnk04;

    // The pad is still held: keep the aim on the target
    if (lbl_804BF770->mUnk10 != 0) {
        if (pTarget->mpSound == pObj->mpUnk04) {
            fn_802232F0(pTarget, lbl_804C24A4);
            fn_8021C0F0(pObj->mpUnk04, pTarget);
        }
        pObj->mUnk1C = lbl_804C24A4;
        return;
    }

    pObj->mpTarget = NULL;

    f32 f3 = pObj->mpUnk0C->mUnk4430;
    f32 fValue;

    if (f3 > lbl_804C24A4 && f3 < 1.7f &&
        pObj->mpUnk0C->mUnk4420 / f3 > 3.0f) {
        f32 fT = (1.7f - f3) / 0.5f;
        if (fT > lbl_804C24A0) {
            fT = lbl_804C24A0;
        }
        fValue = -fT * pSound->mUnkA4;
        if (pTarget->mpSound == pObj->mpUnk04) {
            fn_802232F0(pTarget, fValue);
            fn_8021C0F0(pObj->mpUnk04, pTarget);
        }
        pObj->mUnk1C = fValue;
    } else if (f3 > 3.14f) {
        f32 fT = (f3 - 3.14f) / 1.8599999f;
        if (fT > lbl_804C24A0) {
            fT = lbl_804C24A0;
        }
        fValue = fT * pSound->mUnkA0;
        if (pTarget->mpSound == pObj->mpUnk04) {
            fn_802232F0(pTarget, fValue);
            fn_8021C0F0(pObj->mpUnk04, pTarget);
        }
        pObj->mUnk1C = fValue;
    } else {
        if (pTarget->mpSound == pObj->mpUnk04) {
            fn_802232F0(pTarget, lbl_804C24A4);
            fn_8021C0F0(pObj->mpUnk04, pTarget);
        }
        pObj->mUnk1C = lbl_804C24A4;
    }
}
