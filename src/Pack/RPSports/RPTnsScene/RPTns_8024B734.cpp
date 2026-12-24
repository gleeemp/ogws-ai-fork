#include <Pack/RPSports/RPTnsScene/RPTnsRandom.h>
#include <Pack/RPSports/RPTnsScene.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8021A5E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024B734.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023E50C.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysKokeshiLocation.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/RPKernel/RPSysKokeshiOverloadInfo.h>
#include <Pack/RPKernel/RPSysMiddleDB.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024846C.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80225530.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <egg/core.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <nw4r/lyt/lyt_pane.h>

extern "C" void fn_8024B8DC(Unk8024C010* pObj, nw4r::math::_VEC3* pAccel);
extern "C" void fn_8021A110(void* pObj, s32 index);
extern "C" void fn_8024BD18(Unk8024C010* pObj);
extern "C" void fn_80219F5C(void* pObj);
extern "C" void fn_8021A3A4(Unk803C3CA8* pObj);
extern "C" int fn_801BE0FC(nw4r::math::VEC2* pOut,
                           const nw4r::math::VEC2* pIn);
extern void* lbl_803C4F10[];
extern const f32 lbl_804C31E0;
extern "C" f32 lbl_804A4770[];

/**
 * @brief Alternates the object between its two states on the timers of each phase
 *
 * @param pObj Object to update
 */
extern "C" void fn_8024B734(Unk8024C010* pObj, nw4r::math::_VEC3* pAccel) {
    (void)pAccel; // unused

    fn_8024B8DC(pObj, pAccel);

    f32 phaseA = 1.725f;
    f32 phaseB = phaseA;

    if (pObj->mUnk446C == 0) {
        phaseB = phaseA * lbl_804C31E0;
    } else if (pObj->mUnk446C == 1) {
        phaseA = phaseA * lbl_804C31E0;
    }

    switch (pObj->mUnk443C) {
    case 2:
        if (pObj->mUnk4458 >= phaseA) {
            pObj->mUnk443C = 0;

            if (pObj->mUnk4470 == 0) {
                fn_8021A110(pObj->mpUnk4, 0);
            }

            pObj->mUnk445C = 0.0f;
        }

        if (pObj->mUnk445C >= phaseB) {
            pObj->mUnk443C = 1;

            if (pObj->mUnk4470 == 0) {
                fn_8021A110(pObj->mpUnk4, 1);
            }

            pObj->mUnk4458 = 0.0f;
        }
        break;

    case 0:
        if (pObj->mUnk445C >= phaseB && pObj->mUnk445C >= 0.5f * pObj->mUnk4458) {
            pObj->mUnk443C = 1;

            if (pObj->mUnk4470 == 0) {
                fn_8021A110(pObj->mpUnk4, 1);
            }

            pObj->mUnk4458 = 0.0f;
        }
        break;

    case 1:
        if (pObj->mUnk4458 >= phaseA && pObj->mUnk4458 >= 0.5f * pObj->mUnk445C) {
            pObj->mUnk443C = 0;

            if (pObj->mUnk4470 == 0) {
                fn_8021A110(pObj->mpUnk4, 0);
            }

            pObj->mUnk445C = 0.0f;
        }
        break;
    }
}

/**
 * @brief Feeds one acceleration sample into the aim filter of the object
 *
 * @param pObj Object to update
 * @param pAccel Acceleration sample
 */
// TODO(fork): 97.79% scheduling: the prologue stores of the callee-saved registers
// and the load of the first sample are ordered differently; the rest matches.
extern "C" void fn_8024B8DC(Unk8024C010* pObj, nw4r::math::_VEC3* pAccel) {
    f32 z;
    f32 y;
    f32 x;
    x = pAccel->x;
    y = pAccel->y;
    z = pAccel->z;
    f32* pDest = pObj->mpUnk440C;
    pDest[0] = x;
    pDest[1] = y;
    pDest[2] = z;
    f32* pEntry = pObj->mpUnk440C;

    nw4r::math::VEC2 in;
    nw4r::math::VEC2 out;
    in.x = x;
    in.y = y;

    bool hit;
    f32 angle;
    if (fn_801BE0FC(&out, &in) == 0) {
        hit = false;
    } else {
        if (out.y > 1.0f) {
            out.y = 1.0f;
        } else if (out.y < -1.0f) {
            out.y = -1.0f;
        }
        angle = (f32)asin((f64)out.y);
        if (out.x <= 0.0f) {
            if (out.y >= 0.0f) {
                angle = 3.1415927f - angle;
            } else {
                angle = -3.1415927f - angle;
            }
        }
        hit = true;
    }

    if (hit) {
        pObj->mpUnk440C[3] = angle;
    } else {
        pObj->mpUnk440C[3] = 0.0f;
    }

    f32* pCur = pObj->mpUnk440C;
    if (pCur != pObj->mUnk40C) {
        f32 deltaAngle = pCur[3] - pCur[-1];
        if (deltaAngle > 3.1415927f) {
            deltaAngle -= 6.2831855f;
        } else if (deltaAngle < -3.1415927f) {
            deltaAngle += 6.2831855f;
        }

        f32 lenSqCur = pEntry[0] * pEntry[0] + pEntry[1] * pEntry[1];
        f32 lenCur = lenSqCur <= 0.0f
                         ? 0.0f
                         : lenSqCur * nw4r::math::FrSqrt(lenSqCur);

        f32 lenSqPrev =
            pCur[-4] * pCur[-4] + pCur[-3] * pCur[-3];
        f32 lenPrev = lenSqPrev <= 0.0f
                          ? 0.0f
                          : lenSqPrev * nw4r::math::FrSqrt(lenSqPrev);

        f32 sinAngle = nw4r::math::SinFIdx(40.743664f * deltaAngle);
        f32 cross = lenCur * lenPrev;
        f32 area = cross * sinAngle * 0.5f;

        if (area >= 0.0f) {
            pObj->mUnk4458 += area;
        } else {
            pObj->mUnk445C -= area;
        }

        pObj->mUnk4420 += nw4r::math::FAbs(area);
        pObj->mUnk4424 += deltaAngle;
        if (pObj->mUnk4424 < pObj->mUnk4428) {
            pObj->mUnk4428 = pObj->mUnk4424;
        } else if (pObj->mUnk4424 > pObj->mUnk442C) {
            pObj->mUnk442C = pObj->mUnk4424;
        }

        f32 minValue = pObj->mUnk4428;
        f32 maxValue = pObj->mUnk442C;
        pObj->mUnk4430 = maxValue - minValue;

        f32 diffX = pEntry[0] - pCur[-4];
        f32 diffY = pEntry[1] - pCur[-3];
        f32 dist = nw4r::math::FSqrt(diffX * diffX + diffY * diffY);

        s32 i = 5;
        do {
            if (dist > pObj->mUnk4440[i]) {
                for (s32 j = 0; j < i; j++) {
                    pObj->mUnk4440[j] = pObj->mUnk4440[j + 1];
                }
                pObj->mUnk4440[i] = dist;
                break;
            }
        } while (--i >= 0);

        f32 value;
        f32 sum = 0.0f;
        i = 5;
        do {
            value = pObj->mUnk4440[i];
            sum += value <= 0.0f ? 0.0f : value * nw4r::math::FrSqrt(value);
        } while (--i >= 0);
        pObj->mUnk4434 = sum / 6.0f;
    }

    pObj->mpUnk440C += 4;
    if (pObj->mpUnk440C > &pObj->mUnk40C[0xFFC]) {
        pObj->mpUnk440C = &pObj->mUnk40C[0xFFC];
    }
}

/**
 * @brief Destructor
 */
Unk8024C010::~Unk8024C010() {}

/**
 * @brief Builds the field object of an actor and returns it
 *
 * @param pObj Memory for the object
 * @param pOwner The actor the object belongs to
 */
// TODO(fork): 97.33% other: only the two null-check instructions of the placement-new
// base construction differ; the (u32) address compare is what stops MWCC from
// unrolling the 256-iteration ring loop (the plain pointer >= form unrolls 8x).
extern "C" Unk8024C010* fn_8024C010(Unk8024C010* pObj, void* pOwner) {
    new ((RP_DEBUG_STUB_2*)pObj) RP_DEBUG_STUB_2;
    *(void**)pObj = lbl_803C4F10;

    pObj->mpUnk4 = (Unk803C3CA8*)pOwner;
    pObj->mUnk4428 = 0.0f;
    pObj->mUnk442C = 0.0f;

    f32* pValue = &pObj->mValues[0xFF];
    do {
        *pValue-- = 0.0f;
    } while (pValue >= pObj->mValues);

    pObj->mpCursor = pObj->mValues;

    f32* pGroup = &pObj->mUnk40C[0xFFC];
    do {
        pGroup[0] = lbl_804A4770[0];
        pGroup[1] = lbl_804A4770[1];
        pGroup[2] = lbl_804A4770[2];
        pGroup[3] = 0.0f;
        pGroup -= 4;
    } while ((u32)pGroup >= (u32)pObj->mUnk40C);

    pObj->mpUnk440C = pObj->mUnk40C;
    pObj->mUnk4410 = 0;
    pObj->mUnk4414 = 0;
    pObj->mUnk4418 = 0.0f;
    pObj->mUnk441C = 0.0f;
    pObj->mUnk4420 = 0.0f;
    pObj->mUnk4424 = 0.0f;
    pObj->mUnk4428 = 0.0f;
    pObj->mUnk442C = 0.0f;
    pObj->mUnk4430 = 0.0f;
    pObj->mUnk4434 = 0.0f;
    pObj->mUnk4438 = 0.0f;
    pObj->mUnk443C = 2;

    s32 i = 5;
    do {
        pObj->mUnk4440[i] = 0.0f;
    } while (--i >= 0);

    pObj->mUnk4458 = 0.0f;
    pObj->mUnk445C = 0.0f;
    pObj->mUnk4460 = 1;
    pObj->mUnk4464 = 1;
    pObj->mUnk446C = 0;
    pObj->mUnk4468 = 0;
    pObj->mUnk4470 = 0;

    return pObj;
}

/**
 * @brief Resets the state of the object and averages the window of samples it follows
 *
 * @param pObj Object to reset
 */
extern "C" void fn_8024BD18(Unk8024C010* pObj) {
    f32* pEnd;
    f32* p;
    s32 i;

    pObj->mpUnk440C = pObj->mUnk40C;
    pObj->mUnk441C = 0.0f;
    pObj->mUnk4420 = 0.0f;
    pObj->mUnk4458 = 0.0f;
    pObj->mUnk445C = 0.0f;
    pObj->mUnk4460 = 1;
    pObj->mUnk4464 = 1;
    pObj->mUnk4424 = 0.0f;
    pObj->mUnk4428 = 0.0f;
    pObj->mUnk442C = 0.0f;
    pObj->mUnk4430 = 0.0f;
    pObj->mUnk4434 = 0.0f;
    pObj->mUnk443C = 2;
    pObj->mUnk4470 = 0;

    i = 5;
    do {
        pObj->mUnk4440[i] = 0.0f;
    } while (--i >= 0);

    pEnd = pObj->mpCursor;
    pEnd -= 10;

    if (pEnd < pObj->mValues) {
        pEnd += 0x100;
    }

    p = pEnd - 30;

    if (p < pObj->mValues) {
        p += 0x100;
    }

    pObj->mUnk4418 = 0.0f;

    while (p != pEnd) {
        f32 sum = pObj->mUnk4418;
        pObj->mUnk4418 = sum + *p++;

        if (p == pObj->mValues + 0x100) {
            p = pObj->mValues;
        }
    }

    pObj->mUnk4418 /= 30.0f;
    pObj->mUnk446C = pObj->mUnk4468;

    fn_8021A3A4(pObj->mpUnk4);
}

/**
 * @brief Feeds one acceleration sample of a controller into the object
 *
 * @param pObj Object to update
 * @param pAccel Acceleration sample of the controller
 */
extern "C" void fn_8024BE00(Unk8024C010* pObj, nw4r::math::_VEC3* pAccel) {
    f32 mag = PSVECMag((const Vec*)pAccel);
    bool hit;

    if (mag > 0.0f) {
        pObj->mUnk4438 = pAccel->z / mag;
    } else {
        pObj->mUnk4438 = 0.0f;
    }

    if (pObj->mUnk4438 > 1.0f) {
        pObj->mUnk4438 = 1.0f;
    } else if (pObj->mUnk4438 < -1.0f) {
        pObj->mUnk4438 = -1.0f;
    }

    *pObj->mpCursor = pObj->mUnk4438;

    if (++pObj->mpCursor > &pObj->mValues[0xFF]) {
        pObj->mpCursor = pObj->mValues;
    }

    hit = pAccel->z > 1.075f;

    if (pObj->mUnk4410 != 0) {
        if (hit) {
            pObj->mUnk4414 = 0;
            fn_8024B734(pObj, pAccel);
        } else if (++pObj->mUnk4414 > 10) {
            pObj->mUnk4410 = 0;
            pObj->mUnk4470 = 0;
            fn_80219F5C(pObj->mpUnk4);
        } else {
            fn_8024B734(pObj, pAccel);
        }
    } else if (hit) {
        pObj->mUnk4410 = 1;
        pObj->mUnk4414 = 0;
        fn_8024BD18(pObj);
        fn_8024B734(pObj, pAccel);
    }
}

/**
 * @brief Feeds the recent acceleration samples of a controller to the object
 *
 * @param pObj Object to update
 * @param controller Controller index
 * @param value Value stored in the object
 */
extern "C" void fn_8024BF58(Unk8024C010* pObj, int controller, u32 value) {
    if (--pObj->mUnk4470 < 0) {
        pObj->mUnk4470 = 0;
    }

    pObj->mUnk4468 = value;

    s32 readLength = EGG::CoreControllerMgr::instance()
                         ->getNthController(controller)
                         ->getReadLength();

    while (--readLength >= 0) {
        nw4r::math::_VEC3 accel = EGG::CoreControllerMgr::instance()
                                      ->getNthController(controller)
                                      ->getCoreStatus(readLength)
                                      ->getAccel();
        fn_8024BE00(pObj, &accel);
    }
}
