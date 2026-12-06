#include <cmath>
#include <Pack/RPSports/RPBowScene/bowling.h>

namespace Bowling {

/**
 * @brief Object whose fields are read by fn_8033B7F8
 */
struct Unk8033B7A {
    u8 pad_00[0x14];  // offset 0x0, size 0x14
    f32 field_0x14;   // offset 0x14, size 0x4
    u8 pad_18[0x78];  // offset 0x18, size 0x78
    f32 field_0x90;   // offset 0x90, size 0x4
};

/**
 * @brief Object whose field is read by fn_8033B7F8
 */
struct Unk8033B7B {
    u8 pad_00[0x14];  // offset 0x0, size 0x14
    f32 field_0x14;   // offset 0x14, size 0x4
};

/**
 * @brief Tests a pin body against its lane and thresholds
 *
 * @param pLane Lane context
 * @param pBody Pin physics body
 * @param pA Threshold object
 * @param pB Threshold object
 * @return Whether the body is out of bounds
 */
extern "C" BOOL fn_8033B7F8(LaneContext* pLane, PinPhysicsBody* pBody,
                           Unk8033B7A* pA, Unk8033B7B* pB) {
    nw4r::math::VEC3 delta = pBody->position - pBody->field_0xFC;
    delta.y = 0.0f;

    if (pB->field_0x14 < 0.5f ||
        std::fabs(pBody->position.x - pLane->laneXOffset) >
            0.5f * pA->field_0x14) {
        return TRUE;
    }

    return pBody->position.y - (pA->field_0x90 + pBody->field_0xFC.y) < -0.5f;
}


/**
 * @brief Object reached through LaneContext::unkPtr_0x18
 */
class Unk8033B690Obj {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual nw4r::math::VEC3* v11();
};

extern "C" void fn_8032A3C0(void* pObj, int index, nw4r::math::VEC3* pOut1,
                            f32* pOut2, nw4r::math::VEC3* pOut3);
extern "C" void fn_803281C4(void* pObj, nw4r::math::VEC3* pA,
                            nw4r::math::VEC3* pB, int arg1, int arg2,
                            f32 fArg);

/**
 * @brief Pushes nearby pins away from the ball
 *
 * @param pLane Lane context
 * @param pA Pin entry array object
 * @param pB Pin physics body
 */
extern "C" void fn_8033B690(LaneContext* pLane, void* pA, PinPhysicsBody* pB) {
    for (int i = 0; i < 8; i++) {
        nw4r::math::VEC3 pos;
        f32 s;
        nw4r::math::VEC3 dir;
        fn_8032A3C0(pA, i, &pos, &s, &dir);

        Unk8033B690Obj* pObj = (Unk8033B690Obj*)pLane->unkPtr_0x18;
        nw4r::math::VEC3 diff = pos - *pObj->v11();

        f32 mag = PSVECMag(diff);
        f32 limit = s + gBowlingPhysicsData.field_110;
        if (mag < limit) {
            nw4r::math::VEC3 n = diff * (1.0f / mag);
            nw4r::math::VEC3 p2 = pos - n * s;
            nw4r::math::VEC3 v = n * (limit - mag) * pB->field_0xFC.z;
            fn_803281C4(pA, &p2, &v, 1, 1, -1.0f);
        }
    }
}


/**
 * @brief Object whose fields are read by fn_8033E970
 */
struct Unk8033E970C {
    u8 pad_00[0x70];  // offset 0x0, size 0x70
    f32 field_0x70;   // offset 0x70, size 0x4
    u8 pad_74[0x1C];  // offset 0x74, size 0x1C
    f32 field_0x90;   // offset 0x90, size 0x4
};

extern "C" void fn_8032889C(PinPhysicsBody* pBody, nw4r::math::VEC3* pVec);
extern "C" void fn_80328918(PinPhysicsBody* pBody, nw4r::math::VEC3* pVec);

// sdata2 constants of this unit
extern "C" const f32 lbl_804C6390 = 1.0f;
extern "C" const f32 lbl_804C6394 = -1.0f;
extern "C" const f32 lbl_804C6398 = 0.0f;
extern "C" const f32 lbl_804C639C = 0.5f;
extern "C" const f32 lbl_804C63A0 = -0.5f;
extern "C" const f32 lbl_804C63A4 = -150.0f;
extern "C" const f32 lbl_804C63A8 = 0.01f;
extern "C" const f32 lbl_804C63AC = -4.25f;
extern "C" const f32 lbl_804C63B0 = 4.25f;
extern "C" const f32 lbl_804C63B4 = 0.05f;
extern "C" const f32 lbl_804C63B8 = 2.0f;
extern "C" const f32 lbl_804C63BC = 30.0f;
extern "C" const f32 lbl_804C63C0 = 35.0f;
extern "C" const f32 lbl_804C63C4 = 2.4f;
extern "C" const f32 lbl_804C63C8 = 34.0f;
extern "C" const f32 lbl_804C63CC = 3.0f;
extern "C" const f32 lbl_804C63D0 = 1.7f;
extern "C" const f32 lbl_804C63D4 = 0.98f;
extern "C" const f32 lbl_804C63D8 = -0.03f;
extern "C" const f32 lbl_804C63DC = 0.95f;
extern "C" const f32 lbl_804C63E0 = 0.1f;
extern "C" const f32 lbl_804C63E4 = 0.8f;
extern "C" const f32 lbl_804C63E8 = 0.7f;
extern "C" const f32 lbl_804C63EC = 10.0f;
extern "C" const f32 lbl_804C63F0 = 100000000.0f;
extern "C" const f32 lbl_804C63F4 = 1000.0f;
extern "C" const double lbl_804C63F8 = 4503601774854144.0;
extern "C" const f32 lbl_804C6400 = -5.0f;
extern "C" const f32 lbl_804C6404 = 5.0f;
extern "C" const f32 lbl_804C6408 = 25.0f;
extern "C" const f32 lbl_804C640C = 2.5f;
extern "C" const f32 lbl_804C6410 = 0.3f;
extern "C" const f32 lbl_804C6414 = -0.6f;
extern "C" const f32 lbl_804C6418 = -0.004f;
extern "C" const f32 lbl_804C641C = 8.0f;
extern "C" const f32 lbl_804C6420 = -0.05f;
extern "C" const f32 lbl_804C6424 = 0.999999f;
extern "C" const f32 lbl_804C6428 = 0.9f;
extern "C" const f32 lbl_804C642C = 1.3f;
extern "C" const f32 lbl_804C6430 = 0.494f;
extern "C" const f32 lbl_804C6434 = -195.0f;
extern "C" const double lbl_804C6438 = 4503599627370496.0;

/**
 * @brief Updates a pin body from the lane state
 *
 * @param pLane Lane context
 * @param pBody Pin physics body
 * @param pC Object with the fall height
 */
extern "C" void fn_8033E970(LaneContext* pLane, PinPhysicsBody* pBody,
                           Unk8033E970C* pC) {
    f32 f1;

    if ((pLane->flag_0x2078 && pLane->field_0x2028 == 0) ||
        pBody->unkFlag_0x250) {
        f1 = lbl_804C6418;
    } else if ((pLane->pinStatus.pinBits[0] & 0x3FF) == 0x240) {
        f1 = lbl_804C6418;
    } else {
        f1 = pC->field_0x70;
    }

    switch (pBody->mode_0x28C) {
    case 0: {
        nw4r::math::VEC3 v = nw4r::math::VEC3(lbl_804C6398, f1, lbl_804C6398);
        fn_8032889C(pBody, &v);
        break;
    }
    case 1: {
        nw4r::math::VEC3 v = nw4r::math::VEC3(lbl_804C6398, lbl_804C63B4, lbl_804C6398);
        fn_80328918(pBody, &v);

        if (pBody->position.y > lbl_804C641C) {
            pBody->position.x = pBody->field_0xFC.x;
            pBody->position.y = lbl_804C641C;
            pBody->position.z = pBody->field_0xFC.z;
            pBody->basisX = nw4r::math::VEC3(lbl_804C6390, lbl_804C6398, lbl_804C6398);
            pBody->basisY = nw4r::math::VEC3(lbl_804C6398, lbl_804C6390, lbl_804C6398);
            pBody->basisZ = nw4r::math::VEC3(lbl_804C6398, lbl_804C6398, lbl_804C6390);
        }
        break;
    }
    case 3: {
        f32 d = pC->field_0x90 - pBody->position.y;
        if (d < -lbl_804C63B4) {
            d = -lbl_804C63B4;
        }
        nw4r::math::VEC3 v = nw4r::math::VEC3(lbl_804C6398, d, lbl_804C6398);
        fn_80328918(pBody, &v);
        break;
    }
    }
}

} // namespace Bowling
