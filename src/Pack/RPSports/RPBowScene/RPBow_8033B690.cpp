#include <cmath>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPSports/RPBowScene/RPBow_Entry.h>
#include <Pack/RPKernel.h>
#include <Pack/RPKernel.h>
#include <Pack/RPUtility.h>
#include <Pack/RPSports/RPBowScene/RPBowSound.h>

namespace Bowling {

/**
 * @brief Triangle of the pin deck walls
 */
struct BowBox {
    nw4r::math::VEC3 vertices[3];
    nw4r::math::VEC3 normal;
    nw4r::math::VEC3 edgeNormals[3];
    f32 d;
};

/**
 * @brief Contact of a sphere with a BowBox
 */
struct LaneContactPoint {
    nw4r::math::VEC3 point;   // offset 0x0
    nw4r::math::VEC3 normal;  // offset 0xC
    f32 depth;                // offset 0x18
};

// Functions defined in other units
extern "C" void fn_80324BA0(LaneContext* pLane);
extern "C" void fn_8031630C(TRPSndObject<RP_MAX_CONTROLLERS, RP_MAX_CONTROLLERS>* pSound, int mode,
                            f32 volume);
extern "C" void fn_8032725C(LaneContext* pLane, const nw4r::math::VEC3* pPos);
extern "C" EGG::Vector3f fn_801C4B7C(BallBody* pBall,
                                     const EGG::Vector3f& rPos);
extern "C" void fn_801C4C38(BallBody* pBall, EGG::Vector3f* pOutVel,
                            EGG::Vector3f* pOutSpin,
                            const EGG::Vector3f* pPos,
                            const EGG::Vector3f* pImpulse, f32 arg6, f32 arg7,
                            f32 arg8);
extern "C" void fn_803548A8(void* pObj, const nw4r::math::VEC3* pPos,
                            const nw4r::math::VEC3* pVel,
                            const nw4r::math::VEC3* pSpin);
extern "C" void fn_8031617C(TRPSndObject<RP_MAX_CONTROLLERS, RP_MAX_CONTROLLERS>* pSound, int mode,
                            f32 volume, f32 pitch);
extern "C" f32 lbl_804BF9C0;
bool CheckBallLaneIntersection(float* pBallXPos, float radius);
extern "C" void fn_80315A88(TRPSndObject<RP_MAX_CONTROLLERS, RP_MAX_CONTROLLERS>* pSound, u32 id,
                            int mode, f32 value);
extern "C" void fn_80315C58(TRPSndObject<RP_MAX_CONTROLLERS, RP_MAX_CONTROLLERS>* pSound, u32 id,
                            int variant, f32 value);
extern "C" void fn_80315998(TRPSndObject<RP_MAX_CONTROLLERS, RP_MAX_CONTROLLERS>* pSound, u32 id,
                            int count, f32 value);
extern "C" void fn_80315F14(TRPSndObject<RP_MAX_CONTROLLERS, RP_MAX_CONTROLLERS>* pSound, int mode,
                            f32 volume);
extern "C" void fn_80323D0C(void* unused, f32 z, BowlingPhysicsData* pData,
                            f32* pLeft, f32* pRight);
extern "C" u32 fn_80323734(LaneContext* pUnused, const EGG::Vector3f* pPos,
                           const BowlingPhysicsData* pData);
extern "C" void fn_80354810(void* pObj, const UnkA20* pContacts, s32 count);
extern "C" void fn_801C5240(BallBody* pBall, s32 count, UnkA20* pContacts,
                            EGG::Vector3f* pOut, void* pOutElems, s32 flag);
extern "C" s32 fn_80329354(LaneBvhData* pBvh, LaneContact* pContacts, s32 max,
                           const nw4r::math::VEC3* pPos, s32 flag, f32 radius,
                           s32 mode);
extern "C" BOOL fn_803349E0(LaneContactPoint* pOut,
                            const nw4r::math::VEC3* pPos,
                            const BowBox* pBox,
                            const nw4r::math::VEC3* pNormal,
                            const nw4r::math::VEC3* pEdge0,
                            const nw4r::math::VEC3* pEdge1,
                            const nw4r::math::VEC3* pEdge2, f32 radius, f32 d);
extern "C" BowBox lbl_804AA0B8[4];
extern "C" f32 lbl_804BF9C4;
extern "C" void fn_80316070(TRPSndObject<RP_MAX_CONTROLLERS, RP_MAX_CONTROLLERS>* pSound, int mode,
                            f32 volume);
extern "C" void fn_8032A3C0(PinPhysicsBody* pPin, int index,
                            nw4r::math::VEC3* pPos, f32* pRadius,
                            nw4r::math::VEC3* pVel);
extern "C" void fn_803281C4(PinPhysicsBody* pPin, const nw4r::math::VEC3& rPos,
                            const nw4r::math::VEC3& rImpulse, int arg1,
                            int arg2, f32 arg3);
extern "C" void fn_8032889C(PinPhysicsBody* pPin, const nw4r::math::VEC3& rDelta);
extern "C" void fn_80328918(PinPhysicsBody* pPin, const nw4r::math::VEC3& rDelta);
} // namespace Bowling


namespace Bowling {
/**
 * @brief Computes one end of a slice edge of a pin in the pin's own space
 *
 * @param pPin Pin
 * @param rFront Direction from the pin axis towards the ball
 * @param i Slice boundary
 * @return Point on the pin surface
 */
inline nw4r::math::VEC3 GetSliceEdge(const PinPhysicsBody* pPin,
                                     const nw4r::math::VEC3& rFront, int i) {
    nw4r::math::VEC3 point =
        nw4r::math::VEC3(
            0.0f, pPin->field_0x168 / 10.0f * i - pPin->field_0x16C, 0.0f) +
        rFront * pPin->unkPtr_0x254[i];
    return nw4r::math::VEC3(point.x, point.y, point.z);
}
} // namespace Bowling

namespace Bowling {
/**
 * @brief Tests whether two points lie on both sides of a line as seen along an
 * axis
 */
inline bool IsStraddling(const nw4r::math::VEC3& p0,
                         const nw4r::math::VEC3& p1,
                         const nw4r::math::VEC3& q0,
                         const nw4r::math::VEC3& q1,
                         const nw4r::math::VEC3& rAxis) {
    nw4r::math::VEC3 toP0 = p0 - q0;
    nw4r::math::VEC3 toP1 = p1 - q0;
    nw4r::math::VEC3 dirQ = q1 - q0;
    nw4r::math::VEC3 cross0;
    nw4r::math::VEC3 cross1;
    nw4r::math::VEC3Cross(&cross0, &toP0, &dirQ);
    nw4r::math::VEC3Cross(&cross1, &toP1, &dirQ);

    return nw4r::math::VEC3Dot(&cross0, &rAxis) *
               nw4r::math::VEC3Dot(&cross1, &rAxis) <=
           0.0f;
}
} // namespace Bowling

namespace Bowling {
/**
 * @brief Tests whether two segments cross as seen along an axis
 */
inline bool IsSegmentCrossing(nw4r::math::VEC3 p0, nw4r::math::VEC3 p1,
                              nw4r::math::VEC3 q0, nw4r::math::VEC3 q1,
                              const nw4r::math::VEC3& rAxis) {
    return IsStraddling(p0, p1, q0, q1, rAxis) &&
           IsStraddling(q0, q1, p0, p1, rAxis);
}
} // namespace Bowling

namespace Bowling {
/**
 * @brief Grows a box of accumulated corrections to hold another one
 */
inline void UpdateRange(nw4r::math::VEC3& rMin, nw4r::math::VEC3& rMax,
                        const nw4r::math::VEC3& rValue) {
    if (rMin.x > rValue.x) {
        rMin.x = rValue.x;
    }
    if (rMin.y > rValue.y) {
        rMin.y = rValue.y;
    }
    if (rMin.z > rValue.z) {
        rMin.z = rValue.z;
    }
    if (rMax.x < rValue.x) {
        rMax.x = rValue.x;
    }
    if (rMax.y < rValue.y) {
        rMax.y = rValue.y;
    }
    if (rMax.z < rValue.z) {
        rMax.z = rValue.z;
    }
}
} // namespace Bowling

namespace Bowling {
/**
 * @brief Collides the slices of a pin with the lane and the pin deck walls
 *
 * @param pLane Lane context
 * @param pPin Pin
 * @param pData Physics parameters
 * @param pThrow Current throw
 * @param pMtx Pin pose
 * @param pPrevMtx Previous pin pose
 * @param pInvMtx Inverse of the pin pose
 * @param isFirstPass Whether this is the first pass over the pins
 */
// TODO(fork): 98.1% registers: the length-squared tests are VEC3Dot(v, v) and
// field_0x2028 is signed, both read off retail; what is left is the contacts walk,
// where retail keeps the pointer in r24 and the index in r23 and we have them the
// other way, a 4 to 12 byte shift on the scratch locals, and f24/f25 in the sweep.
extern "C" void fn_8033F0DC(LaneContext* pLane, PinPhysicsBody* pPin,
                            BowlingPhysicsData* pData, ThrowContext* pThrow,
                            nw4r::math::MTX34* pMtx,
                            nw4r::math::MTX34* pPrevMtx,
                            nw4r::math::MTX34* pInvMtx, bool isFirstPass) {
    bool isSweep = false;
    if (pLane->flag_0x2078 && pLane->field_0x2028 != 2) {
        isSweep = true;
    }

    if (pPin->mode_0x28C == 0) {
        if (pPin->field_0x264 == 0) {
            bool isUpright = false;
            nw4r::math::VEC3 moved = pPin->field_0xFC - pPin->position;
            if (nw4r::math::VEC3Dot(&moved, &moved) <
                lbl_804BF9C4 * lbl_804BF9C4) {
                if (pMtx->_11 > 0.9f) {
                    isUpright = true;
                }
            }

            for (int i = 0; i < 8; i++) {
                nw4r::math::VEC3 pos;
                f32 radius;
                nw4r::math::VEC3 vel;
                fn_8032A3C0(pPin, i, &pos, &radius, &vel);

                if (!isUpright) {
                    f32 bias = i == 0 ? 1.0f : 1.3f;
                    if (pos.z < pData->field_10 + radius - bias) {
                        pPin->field_0x264 = 1;
                        pPin->unkCounter_0x2AC = 1;
                    }
                    if (std::fabs(pos.x - pLane->laneXOffset) >
                        0.5f * pData->field_14) {
                        pPin->field_0x264 = 1;
                        pPin->unkCounter_0x2AC = 1;
                    }
                }
            }
        }

        for (int i = 0; i < 8; i++) {
            nw4r::math::VEC3 pos;
            f32 radius;
            nw4r::math::VEC3 vel;
            fn_8032A3C0(pPin, i, &pos, &radius, &vel);
            if (i == 7) {
                radius = 0.494f;
            }

            pLane->pLaneBvhData->pObj1->pEntry->field_0x10 = pData->field_38;

            LaneContact contacts[0x40];
            s32 count = fn_80329354(pLane->pLaneBvhData, contacts, 0x40, &pos,
                                    isFirstPass, radius, 0);

            if (!pLane->flag_0x2078 || pLane->field_0x2028 == 2) {
                LaneContact* pContact = &contacts[count];
                for (int j = 0; j < 4; j++) {
                    BowBox* pBox = &lbl_804AA0B8[j];
                    LaneContactPoint hit;
                    if (fn_803349E0(&hit, &pos, pBox, &pBox->normal,
                                    &pBox->edgeNormals[0],
                                    &pBox->edgeNormals[1],
                                    &pBox->edgeNormals[2], radius, pBox->d) &&
                        count < 0x40) {
                        count++;
                        pContact->normal = hit.normal;
                        pContact->depth = hit.depth;
                        pContact->point = hit.point;
                        pContact->type = 6;
                        pContact++;
                    }
                }
            }

            for (int k = 0; k < count; k++) {
                const LaneContact& rContact = contacts[k];
                nw4r::math::VEC3 normal = rContact.normal;
                f32 overlap = rContact.depth;

                nw4r::math::VEC3 point = pos + -normal * radius;
                nw4r::math::VEC3 local;
                nw4r::math::VEC3 prev;
                nw4r::math::VEC3Transform(&local, pInvMtx, &point);
                nw4r::math::VEC3Transform(&prev, pPrevMtx, &local);
                vel = point - prev;

                f32 speed = -nw4r::math::VEC3Dot(&vel, &normal);

                if (pPin->field_0x264 != 0 || rContact.type != 0) {
                    pPin->field_0x264 = 1;

                    nw4r::math::VEC3 impulse =
                        normal *
                        (overlap * pData->field_60 + speed * pData->field_64);

                    if (pPin->unkPtr_0x298 != NULL && !pPin->flag_0x26A &&
                        pData->field_246 &&
                        (rContact.type != 0 || !pPin->IsRecentlyHit())) {
                        f32 volume = (speed - pData->field_22C) /
                                     (pData->field_230 - pData->field_22C);
                        if (volume > 0.0f) {
                            if (volume > 1.0f) {
                                volume = 1.0f;
                            }
                            if (!isFirstPass) {
                                volume = 0.5f * RPUtlRandom::getF32() + 0.3f;
                            }
                            fn_80316070(pPin->unkPtr_0x298, pLane->flag_0x2078,
                                        volume);
                            pPin->flag_0x26A = 1;
                        }
                    }

                    if (rContact.type == 2) {
                        if (speed > 0.0f) {
                            impulse += normal * speed * pData->field_E8;
                        }
                    } else if (rContact.type == 3) {
                        if (speed > 0.0f) {
                            impulse += normal * speed * pData->field_EC;
                        }
                    } else if (rContact.type == 6) {
                        if (speed > 0.0f) {
                            if (pThrow != NULL) {
                                impulse +=
                                    normal * speed * pThrow->field_0xF4;
                            } else {
                                impulse += normal * speed * pData->field_140;
                            }
                        }
                        pPin->flag_0x29C = 1;
                    } else if (rContact.type <= 1) {
                        if (speed > 0.0f) {
                            impulse += normal * speed * pData->field_DC;
                        }
                    } else if (rContact.type == 5) {
                        if (speed > 0.0f) {
                            impulse += normal * speed * pData->field_F0;
                        }
                    }

                    if (rContact.type == 0) {
                        fn_803281C4(pPin, point, impulse, 1, 1,
                                    pData->field_FC * pData->sliceFriction[i]);
                    } else if (rContact.type == 2) {
                        fn_803281C4(pPin, point, impulse, 1, 1,
                                    pData->field_100);
                    } else if (rContact.type == 6) {
                        fn_803281C4(pPin, point, impulse, 1, 1,
                                    pData->field_E4);
                    } else {
                        fn_803281C4(pPin, point, impulse, 1, 1, -1.0f);
                    }

                    if (rContact.type == 5 &&
                        pLane->setterAnm.animOffsetZ > 0.0f) {
                        fn_80328918(pPin,
                                    nw4r::math::VEC3(0.0f, 0.0f, -0.03f));
                    }

                    if (rContact.type == 5 && speed > 0.0f &&
                        point.z < -195.0f) {
                        nw4r::math::VEC3 slide = vel;
                        slide.y = 0.0f;
                        if (slide.x * slide.x + slide.z * slide.z != 0.0f) {
                            nw4r::math::VEC3 friction = -slide;
                            nw4r::math::VEC3Normalize(&friction, &friction);
                            friction *= pData->field_D0;

                            if (nw4r::math::VEC3Len(&friction) >
                                nw4r::math::VEC3Len(&slide)) {
                                fn_803281C4(pPin, point, -slide, 1, 1, -1.0f);
                            } else {
                                fn_803281C4(pPin, point, friction, 1, 1,
                                            -1.0f);
                            }
                        }
                        pPin->flag_0x290 = 1;
                    }

                    if (rContact.type != 5 && speed > 0.0f) {
                        nw4r::math::VEC3 slide = vel;
                        slide -= normal * nw4r::math::VEC3Dot(&slide, &normal);
                        if (nw4r::math::VEC3LenSq(&slide) != 0.0f) {
                            nw4r::math::VEC3 friction = -slide;
                            nw4r::math::VEC3Normalize(&friction, &friction);
                            friction *= pData->field_D4 * speed;

                            if (nw4r::math::VEC3Len(&friction) >
                                nw4r::math::VEC3Len(&slide)) {
                                fn_803281C4(pPin, point, -slide, 1, 1,
                                            pData->field_D8);
                            } else {
                                fn_803281C4(pPin, point, friction, 1, 1,
                                            pData->field_D8);
                            }
                        }
                    }
                }
            }
        }

        if (isSweep) {
            for (int i = 0; i < 8; i++) {
                nw4r::math::VEC3 pos;
                f32 radius;
                f32 halfWidth = pData->field_48;
                nw4r::math::VEC3 vel;
                fn_8032A3C0(pPin, i, &pos, &radius, &vel);

                f32 x = pos.x - pLane->laneXOffset;
                if (x < -halfWidth + radius) {
                    fn_80328918(pPin, nw4r::math::VEC3(
                                          -halfWidth + radius - x, 0.0f,
                                          0.0f));
                }
                if (x > halfWidth - radius) {
                    fn_80328918(pPin, nw4r::math::VEC3(
                                          -(x - (halfWidth - radius)),
                                          0.0f, 0.0f));
                }
            }
        }
    }
}
} // namespace Bowling

namespace Bowling {
/**
 * @brief Collides the slices of a pin with the lane floor
 *
 * @param pLane Lane context
 * @param pPin Pin
 * @param pData Physics parameters
 * @param pThrow Current throw
 * @param pMtx Pin pose
 * @param pPrevMtx Previous pin pose
 * @param pInvMtx Inverse of the pin pose
 */
// TODO(fork): 98.27% registers: the speed dot belongs above the fn_80328918
// impulse and the slide length tests are VEC3Dot(v, v), both read off retail;
// what is left is one block, where retail reloads unkPtr_0x254 for the mirrored
// slice point and we keep it in a register, with the three negated components
// stored in retail's order.
extern "C" void fn_8033EB2C(LaneContext* pLane, PinPhysicsBody* pPin,
                            BowlingPhysicsData* pData, ThrowContext* pThrow,
                            nw4r::math::MTX34* pMtx,
                            nw4r::math::MTX34* pPrevMtx,
                            nw4r::math::MTX34* pInvMtx) {
    if (pPin->field_0x264 == 0 && pPin->mode_0x28C != 1) {
        nw4r::math::VEC3 normal(0.0f, 1.0f, 0.0f);
        nw4r::math::VEC3 origin(0.0f, 0.0f, 0.0f);
        nw4r::math::VEC3 up;
        nw4r::math::VEC3TransformNormal(&up, pInvMtx, &normal);

        nw4r::math::VEC3 fwd;
        nw4r::math::VEC3 side;
        nw4r::math::VEC3 axis(0.0f, 1.0f, 0.0f);
        if (nw4r::math::VEC3Dot(&axis, &up) >= 0.999999f) {
            side = nw4r::math::VEC3(1.0f, 0.0f, 0.0f);
        } else {
            nw4r::math::VEC3Cross(&side, &axis, &up);
            nw4r::math::VEC3Normalize(&side, &side);
        }

        nw4r::math::VEC3Cross(&fwd, &axis, &side);
        nw4r::math::VEC3Normalize(&fwd, &fwd);

        for (int i = 0; i < 11; i++) {
            if (pThrow->throwState != 2 && i != 0) {
                break;
            }

            for (int j = 0; j < 2; j++) {
                if (j != 0 && i != 0) {
                    continue;
                }

                f32 centerY = pPin->field_0x168 / 10.0f * (f32)i - pPin->field_0x16C;
                nw4r::math::VEC3 center(0.0f, centerY, 0.0f);
                f32 dist = pPin->unkPtr_0x254[i];
                nw4r::math::VEC3 point = center + fwd * dist;
                if (j != 0) {
                    point = center + -fwd * pPin->unkPtr_0x254[i];
                }

                nw4r::math::VEC3 world;
                nw4r::math::VEC3 prev;
                nw4r::math::VEC3Transform(&world, pMtx, &point);
                nw4r::math::VEC3Transform(&prev, pPrevMtx, &point);

                f32 x = world.x - pLane->laneXOffset;
                if (x > 0.5f * pData->field_14 || x < 0.5f * -pData->field_14) {
                    continue;
                }

                nw4r::math::VEC3 rel = world - origin;
                f32 depth = -nw4r::math::VEC3Dot(&rel, &normal);
                if (depth > 0.0f) {
                    nw4r::math::VEC3 move = world - prev;
                    f32 speed = -nw4r::math::VEC3Dot(&move, &normal);
                    fn_80328918(pPin, normal * depth * pData->field_154);

                    if (speed < 0.0f) {
                        continue;
                    }
                    if (speed < depth) {
                        speed = depth;
                    }

                    fn_803281C4(pPin, world,
                                normal * (pData->field_98 +
                                          speed * pData->field_9C),
                                1, 1, pData->field_F8);

                    if (!pPin->flag_0x26A && pData->field_246 && i != 0) {
                        f32 volume = (speed - pData->field_22C) /
                                     (pData->field_230 - pData->field_22C);
                        if (volume > 0.0f) {
                            if (volume > 1.0f) {
                                volume = 1.0f;
                            }
                            fn_80316070(pPin->unkPtr_0x298, pLane->flag_0x2078,
                                        volume);
                            pPin->flag_0x26A = 1;
                        }
                    }

                    nw4r::math::VEC3 slide = move;
                    slide.y = 0.0f;
                    if (slide.x * slide.x + slide.z * slide.z != 0.0f) {
                        nw4r::math::VEC3 friction = -slide;
                        nw4r::math::VEC3Normalize(&friction, &friction);
                        friction *= pData->field_A0 * speed;

                        if (nw4r::math::VEC3Dot(&friction, &friction) >
                            nw4r::math::VEC3Dot(&slide, &slide)) {
                            fn_803281C4(pPin, world, -slide, 1, 1, pData->field_A4);
                        } else {
                            fn_803281C4(pPin, world, friction, 1, 1,
                                        pData->field_A4);
                        }
                    }
                }
            }
        }
    }
}
} // namespace Bowling

namespace Bowling {
/**
 * @brief Applies gravity and the pin setter's motion to a pin
 *
 * @param pLane Lane context
 * @param pPin Pin
 * @param pData Physics parameters
 */
extern "C" void fn_8033E970(LaneContext* pLane, PinPhysicsBody* pPin,
                            BowlingPhysicsData* pData) {
    f32 gravity;

    if ((pLane->flag_0x2078 && pLane->field_0x2028 == 0) || pPin->unkFlag_0x250) {
        gravity = -0.004f;
    } else if ((pLane->pinStatus.pinBits[0] & 0x3FF) == 0x240) {
        gravity = -0.004f;
    } else {
        gravity = pData->field_70;
    }

    switch (pPin->mode_0x28C) {
    case 0: {
        nw4r::math::VEC3 v(0.0f, gravity, 0.0f);
        fn_8032889C(pPin, v);
        break;
    }
    case 1: {
        nw4r::math::VEC3 v(0.0f, 0.05f, 0.0f);
        fn_80328918(pPin, v);

        if (pPin->position.y > 8.0f) {
            pPin->SetPosition(nw4r::math::VEC3(pPin->field_0xFC.x, 8.0f,
                                               pPin->field_0xFC.z));
            pPin->ResetBasis();
        }
        break;
    }
    case 3: {
        f32 d = pData->field_90 - pPin->position.y;
        if (d < -0.05f) {
            d = -0.05f;
        }
        fn_80328918(pPin, nw4r::math::VEC3(0.0f, d, 0.0f));
        break;
    }
    }
}
} // namespace Bowling

namespace Bowling {
/**
 * @brief Pushes a pin's collision spheres out of the way of the pin setter
 *
 * @param pLane Lane context
 * @param pPin Pin
 * @param pMtx Pin pose
 */
// TODO(fork): 98.1% registers: the negation is scheduled before the add in both
// loops (retail negates the sum) and loop 2 keeps its impulse in f6, not f0.
extern "C" void fn_8033E69C(LaneContext* pLane, PinPhysicsBody* pPin,
                            nw4r::math::MTX34* pMtx) {
    if (pLane->setterAnm.animOffsetZ > 0.0f) {
        f32 limit = pLane->setterAnm.animRotationY - pLane->setterAnm.animOffsetZ;

        if (pPin->mode_0x28C == 0) {
            for (int i = 0; i < 8; i++) {
                nw4r::math::VEC3 pos;
                f32 radius;
                nw4r::math::VEC3 vel;
                fn_8032A3C0(pPin, i, &pos, &radius, &vel);

                f32 front = pos.z + radius;
                if (front > limit) {
                    f32 over = front - limit;
                    fn_803281C4(pPin,
                                pos + nw4r::math::VEC3(0.0f, 0.0f, radius),
                                nw4r::math::VEC3(
                                    0.0f, 0.0f, -(0.3f * vel.z) - 0.1f * over), 1, 1,
                                -1.0f);

                    if (pMtx->_11 > 0.98f && RPUtlRandom::getU32() % 500 == 0) {
                        fn_803281C4(
                            pPin,
                            pPin->position + nw4r::math::VEC3(0.0f, 1.0f, 0.0f),
                            nw4r::math::VEC3(0.0f, 0.0f, -0.6f), 1, 1, -1.0f);
                    }
                }
            }
        }
    }

    for (int i = 0; i < 8; i++) {
        nw4r::math::VEC3 pos;
        f32 radius;
        nw4r::math::VEC3 vel;
        fn_8032A3C0(pPin, i, &pos, &radius, &vel);

        f32 front = pos.z + radius;
        if (front > pLane->setterAnm.animRotationY) {
            f32 over = front - pLane->setterAnm.animRotationY;
            f32 z = -(0.3f * vel.z);
            z -= 0.1f * over;
            fn_803281C4(pPin, pos + nw4r::math::VEC3(0.0f, 0.0f, radius),
                        nw4r::math::VEC3(0.0f, 0.0f, z), 1, 1, -1.0f);
        }
    }
}
} // namespace Bowling

namespace Bowling {
/**
 * @brief Collides the pins with each other
 *
 * @param pLane Lane context
 * @param pData Physics parameters
 */
// TODO(fork): 69.5% registers: every call in retail's body is here in the
// same order (sqrt, four PSMTXMultVec, two fn_803281C4, fn_8031617C), so the
// shape is right; retail keeps eighteen FPRs (f14 to f31) and eighteen GPRs
// live, needs 39 more instructions of copies and spills than we do, and puts
// the two near tables at 0x14 and 0x2c against our 0x144 and 0x150. The extra
// liveness is a source difference in the inner block, not settled yet.
extern "C" void fn_8033DB38(LaneContext* pLane, BowlingPhysicsData* pData) {
    for (int i = 0; i < pLane->pinCount - 1; i++) {
        if (!pLane->pPinManager->pPinBodies[i]->isActive) {
            continue;
        }

        for (int j = i + 1; j < pLane->pinCount; j++) {
            if (!pLane->pPinManager->pPinBodies[j]->isActive) {
                continue;
            }

            PinPhysicsBody* pA = pLane->pPinManager->pPinBodies[i];
            PinPhysicsBody* pB = pLane->pPinManager->pPinBodies[j];

            f32 dx = pA->position.x - pB->position.x;
            if (dx < -5.0f || dx > 5.0f) {
                continue;
            }
            f32 dz = pA->position.z - pB->position.z;
            if (dz < -5.0f || dz > 5.0f) {
                continue;
            }
            if (dx * dx + dz * dz > 25.0f) {
                continue;
            }

            const PinSubVecs* pVecsA = pA->pinVecs;
            const PinSubVecs* pVecsB = pB->pinVecs;

            bool isNearA[8];
            bool isNearB[8];
            for (int k = 0; k < 8; k++) {
                nw4r::math::VEC3 dist;

                f32 reachA = 2.5f + pVecsA[k].field_0x18;
                dist = pVecsA[k].vec1 -
                       pLane->pPinManager->pPinBodies[j]->position;
                if (nw4r::math::VEC3LenSq(&dist) < reachA * reachA) {
                    isNearA[k] = true;
                } else {
                    isNearA[k] = false;
                }

                f32 reachB = 2.5f + pVecsB[k].field_0x18;
                dist = pVecsB[k].vec1 -
                       pLane->pPinManager->pPinBodies[i]->position;
                if (nw4r::math::VEC3LenSq(&dist) < reachB * reachB) {
                    isNearB[k] = true;
                } else {
                    isNearB[k] = false;
                }
            }

            for (int k = 0; k < 8; k++) {
                if (!isNearA[k]) {
                    continue;
                }

                nw4r::math::VEC3 centerA = pVecsA[k].vec1;
                nw4r::math::VEC3 velA = pVecsA[k].vec2;
                f32 radiusA = pVecsA[k].field_0x18;

                for (int m = 0; m < 8; m++) {
                    if (!isNearB[m]) {
                        continue;
                    }

                    nw4r::math::VEC3 centerB = pVecsB[m].vec1;
                    nw4r::math::VEC3 delta = centerA - centerB;
                    nw4r::math::VEC3 velB = pVecsB[m].vec2;
                    f32 radiusB = pVecsB[m].field_0x18;

                    f32 reach = radiusA + radiusB;
                    f32 distSq = nw4r::math::VEC3LenSq(&delta);
                    if (distSq < reach * reach) {
                        f32 dist = std::sqrt(distSq);
                        nw4r::math::VEC3 normal = delta * (1.0f / dist);
                        f32 overlap = 0.5f * (radiusA + radiusB - dist);

                        PinPhysicsBody* pPinA =
                            pLane->pPinManager->pPinBodies[i];
                        PinPhysicsBody* pPinB =
                            pLane->pPinManager->pPinBodies[j];
                        nw4r::math::MTX34 mtxA = pPinA->unkMtx_0x138;
                        nw4r::math::MTX34 mtxB = pPinB->unkMtx_0x138;

                        nw4r::math::MTX34 basisA(
                            pPinA->basisX.x, pPinA->basisY.x, pPinA->basisZ.x,
                            pPinA->position.x, pPinA->basisX.y,
                            pPinA->basisY.y, pPinA->basisZ.y,
                            pPinA->position.y, pPinA->basisX.z,
                            pPinA->basisY.z, pPinA->basisZ.z,
                            pPinA->position.z);
                        nw4r::math::MTX34 basisB(
                            pPinB->basisX.x, pPinB->basisY.x, pPinB->basisZ.x,
                            pPinB->position.x, pPinB->basisX.y,
                            pPinB->basisY.y, pPinB->basisZ.y,
                            pPinB->position.y, pPinB->basisX.z,
                            pPinB->basisY.z, pPinB->basisZ.z,
                            pPinB->position.z);

                        nw4r::math::VEC3 localA = centerA - normal * radiusA;
                        nw4r::math::VEC3 localB = centerB + normal * radiusB;

                        nw4r::math::VEC3 worldA;
                        nw4r::math::VEC3 worldB;
                        nw4r::math::VEC3Transform(&worldA, &mtxA, &localA);
                        nw4r::math::VEC3Transform(&worldB, &mtxB, &localB);

                        nw4r::math::VEC3 prevA;
                        nw4r::math::VEC3 prevB;
                        nw4r::math::VEC3Transform(
                            &prevA,
                            &pLane->pPinManager->pPinBodies[i]->unkMtx_0x108,
                            &worldA);
                        nw4r::math::VEC3Transform(
                            &prevB,
                            &pLane->pPinManager->pPinBodies[j]->unkMtx_0x108,
                            &worldB);

                        velA = localA - prevA;
                        velB = localB - prevB;
                        nw4r::math::VEC3 relative = velB - velA;

                        f32 speedA =
                            std::fabs(nw4r::math::VEC3Dot(&velA, &normal));
                        f32 speedB =
                            std::fabs(nw4r::math::VEC3Dot(&velB, &normal));
                        f32 closing =
                            0.5f * nw4r::math::VEC3Dot(&relative, &normal);
                        if (speedA < lbl_804BF9C0) {
                            speedA = lbl_804BF9C0;
                        }
                        if (speedB < lbl_804BF9C0) {
                            speedB = lbl_804BF9C0;
                        }

                        f32 total = speedA + speedB;
                        f32 shareA = speedB / total;
                        f32 shareB = speedA / total;

                        f32 strength = overlap * pData->field_68 +
                                       closing * pData->field_6C;
                        nw4r::math::VEC3 push = normal * strength;
                        nw4r::math::VEC3 pull = -normal * strength;
                        nw4r::math::VEC3 impulseA = push * shareA;
                        nw4r::math::VEC3 impulseB = pull * shareB;

                        if (closing > 0.0f) {
                            impulseA += normal * pData->field_C0 * closing;
                            impulseB += -normal * pData->field_C0 * closing;
                        }

                        fn_803281C4(pLane->pPinManager->pPinBodies[i],
                                    centerA - normal * radiusA, impulseA, 1, 1,
                                    pData->field_C4);
                        fn_803281C4(pLane->pPinManager->pPinBodies[j],
                                    centerB + normal * radiusB, impulseB, 1, 1,
                                    pData->field_C4);

                        if (!(pLane->pPinManager->pPinBodies[i]
                                  ->hitPinBits[j / 30] &
                              (1 << (j % 30))) &&
                            pData->field_245) {
                            f32 volume =
                                (closing - pData->field_224) /
                                (pData->field_228 - pData->field_224);
                            if (volume > 0.0f) {
                                if (volume > 1.0f) {
                                    volume = 1.0f;
                                }
                                fn_8031617C(pLane->pPinManager->pPinBodies[i]
                                                ->unkPtr_0x298,
                                            pLane->flag_0x2078, volume, volume);
                                pLane->pPinManager->pPinBodies[i]
                                    ->hitPinBits[j / 30] |= 1 << (j % 30);
                                pLane->pPinManager->pPinBodies[j]
                                    ->hitPinBits[i / 30] |= 1 << (i % 30);
                            }
                        }
                    }
                }
            }
        }
    }
}
} // namespace Bowling

namespace Bowling {
/**
 * @brief Collides the ball with one pin
 *
 * @param pLane Lane context
 * @param pPin Pin
 * @param pData Physics parameters
 * @param pThrow Current throw
 * @param pMtx Pin pose
 * @param pPrevMtx Previous pin pose
 * @param pInvMtx Inverse of the pin pose
 * @param ratio Fraction of the ball velocity applied to the pin
 */
// TODO(fork): 88.7% registers: retail copies the slice points and midpoint through
// floats and keeps a 64 byte larger frame; register and stack slot choice differ.
extern "C" void fn_8033C3B0(LaneContext* pLane, PinPhysicsBody* pPin,
                            BowlingPhysicsData* pData, ThrowContext* pThrow,
                            nw4r::math::MTX34* pMtx,
                            nw4r::math::MTX34* pPrevMtx,
                            nw4r::math::MTX34* pInvMtx, f32 ratio) {
    const nw4r::math::MTX34& rBallMtx = pLane->throwContext.ballMtx;

    nw4r::math::VEC3 diff =
        pPin->position -
        nw4r::math::VEC3(rBallMtx._03, rBallMtx._13, rBallMtx._23);
    f32 reach =
        pData->field_8C - pData->field_90 + gBowlingPhysicsData.field_110;
    if (nw4r::math::VEC3LenSq(&diff) > reach * reach) {
        return;
    }

    nw4r::math::VEC3 axis =
        pPin->position -
        nw4r::math::VEC3(rBallMtx._03, rBallMtx._13, rBallMtx._23);

    nw4r::math::VEC3 minVel(0.0f, 0.0f, 0.0f);
    nw4r::math::VEC3 maxVel(0.0f, 0.0f, 0.0f);
    nw4r::math::VEC3 minPos(0.0f, 0.0f, 0.0f);
    nw4r::math::VEC3 maxPos(0.0f, 0.0f, 0.0f);
    nw4r::math::VEC3 minSpin(0.0f, 0.0f, 0.0f);
    nw4r::math::VEC3 maxSpin(0.0f, 0.0f, 0.0f);

    nw4r::math::VEC3Normalize(&axis, &axis);
    nw4r::math::VEC3 localAxis;
    nw4r::math::VEC3TransformNormal(&localAxis, pInvMtx, &axis);

    nw4r::math::VEC3 up(0.0f, 1.0f, 0.0f);
    nw4r::math::VEC3 side;
    nw4r::math::VEC3Cross(&side, &up, &localAxis);
    nw4r::math::VEC3Normalize(&side, &side);
    nw4r::math::VEC3 front;
    nw4r::math::VEC3Cross(&front, &up, &side);
    nw4r::math::VEC3Normalize(&front, &front);

    bool isHit = false;

    for (int i = 0; i < 10; i++) {
        nw4r::math::VEC3 p0 = GetSliceEdge(pPin, front, i);
        nw4r::math::VEC3 p1 = GetSliceEdge(pPin, front, i + 1);

        nw4r::math::VEC3 edge = p1 - p0;
        nw4r::math::VEC3Normalize(&edge, &edge);
        nw4r::math::VEC3 normal;
        nw4r::math::VEC3Cross(&normal, &edge, &side);
        nw4r::math::VEC3 mid = (p0 + p1) * 0.5f;
        nw4r::math::VEC3 normalEnd = mid + normal;
        nw4r::math::VEC3 tangent;
        nw4r::math::VEC3Cross(&tangent, &edge, &normal);

        nw4r::math::VEC3 worldMid(mid.x, mid.y, mid.z);
        nw4r::math::VEC3 tangentEnd = worldMid + tangent;

        nw4r::math::VEC3Transform(&worldMid, pMtx, &worldMid);
        nw4r::math::VEC3Transform(&tangentEnd, pMtx, &tangentEnd);
        nw4r::math::VEC3Transform(&p0, pMtx, &p0);
        nw4r::math::VEC3Transform(&p1, pMtx, &p1);
        nw4r::math::VEC3Transform(&mid, pMtx, &mid);
        nw4r::math::VEC3Transform(&normalEnd, pMtx, &normalEnd);

        normal = normalEnd - mid;
        tangent = tangentEnd - worldMid;

        f32 ballRadius = gBowlingPhysicsData.field_110;
        nw4r::math::VEC3 toBall =
            nw4r::math::VEC3(rBallMtx._03, rBallMtx._13, rBallMtx._23) - p0;
        f32 dist = nw4r::math::VEC3Dot(&toBall, &normal);

        if (dist < ballRadius && dist > 0.0f &&
            IsSegmentCrossing(
                p0, p1,
                nw4r::math::VEC3(rBallMtx._03, rBallMtx._13, rBallMtx._23),
                nw4r::math::VEC3(rBallMtx._03, rBallMtx._13, rBallMtx._23) -
                    normal * ballRadius,
                tangent)) {
            if (pThrow->throwState != 2) {
                fn_80324BA0(pLane);
            }
            pThrow->flag_0xF9 = 1;

            nw4r::math::VEC3 contact =
                nw4r::math::VEC3(rBallMtx._03, rBallMtx._13, rBallMtx._23) -
                normal * dist;
            nw4r::math::VEC3 surface =
                contact + -normal * (gBowlingPhysicsData.field_110 - dist);

            fn_80328918(pPin, -normal * (gBowlingPhysicsData.field_110 - dist) *
                                  pData->field_154 * 0.5f);
            isHit = true;

            UpdateRange(minPos, maxPos,
                        normal * (gBowlingPhysicsData.field_110 - dist) *
                            pData->field_154 * 0.5f);

            nw4r::math::VEC3 localContact;
            nw4r::math::VEC3 prevContact;
            nw4r::math::VEC3Transform(&localContact, pInvMtx, &contact);
            nw4r::math::VEC3Transform(&prevContact, pPrevMtx, &localContact);

            nw4r::math::VEC3 pointVel = fn_801C4B7C(
                pLane->pBall,
                EGG::Vector3f(contact.x, contact.y, contact.z));

            nw4r::math::VEC3 throwVel = pThrow->velocity;
            nw4r::math::VEC3 relVel = throwVel - (contact - prevContact);
            f32 speed = -nw4r::math::VEC3Dot(&relVel, &normal);

            f32 scale = pLane->pBall->GetPosition()->z < pData->field_10
                            ? pData->field_B0
                            : pData->field_A8;
            f32 ballScale = pLane->pBall->GetPosition()->z < pData->field_10
                                ? pData->field_B4
                                : pData->field_AC;

            normal = -normal;

            f32 force = speed * scale;
            if (force < 0.0f) {
                force = 0.0f;
            }

            nw4r::math::VEC3 impulse = normal * force;
            fn_803281C4(pPin, contact, impulse, 1, 1, pThrow->field_0xF0);

            if (speed > 0.0f) {
                nw4r::math::VEC3 ballImpulse = normal * (speed * ballScale);
                EGG::Vector3f deltaVel;
                EGG::Vector3f deltaSpin;
                EGG::Vector3f point(contact.x, contact.y, contact.z);
                EGG::Vector3f push(ballImpulse.x, ballImpulse.y,
                                   ballImpulse.z);
                fn_801C4C38(pLane->pBall, &deltaVel, &deltaSpin, &point, &push,
                            1.0f, pData->field_84, 0.0f);
                UpdateRange(minVel, maxVel, deltaVel);
                UpdateRange(minSpin, maxSpin, deltaSpin);
            }
            pThrow->flag_0xA0 = 1;

            nw4r::math::VEC3 carried = pointVel * ratio;
            if (nw4r::math::VEC3Dot(&carried, &normal) + force > 0.0f) {
                fn_803281C4(pPin, contact, carried, 1, 1, -1.0f);
            }

            if (!pPin->flag_0x269 && pData->field_244) {
                f32 volume = (speed - pData->field_21C) /
                             (pData->field_220 - pData->field_21C);
                if (volume > 0.0f) {
                    if (volume > 1.0f) {
                        volume = 1.0f;
                    }
                    fn_8031630C(pLane->pBallSound,
                                pLane->flag_0x2078, volume);
                    pPin->flag_0x269 = 1;
                }

                if (speed > pData->field_268 && pLane->flag_0x2071) {
                    EGG::Vector3f ballPos(rBallMtx._03, rBallMtx._13,
                                          rBallMtx._23);
                    if (ballPos.z > pData->field_10) {
                        fn_8032725C(pLane, &contact);
                    }
                }
            }
        }
    }

    if (!isHit) {
        f32 minDist = 100000000.0f;
        nw4r::math::VEC3 bestSurface;
        nw4r::math::VEC3 bestContact;
        nw4r::math::VEC3 bestSlice;
        nw4r::math::VEC3 bestNormal;

        for (int i = 0; i < 11; i++) {
            nw4r::math::VEC3 slice = GetSliceEdge(pPin, front, i);
            nw4r::math::VEC3Transform(&slice, pMtx, &slice);

            nw4r::math::VEC3 toSlice =
                slice -
                nw4r::math::VEC3(rBallMtx._03, rBallMtx._13, rBallMtx._23);
            f32 len = nw4r::math::VEC3Len(&toSlice);
            if (len < gBowlingPhysicsData.field_110 && len < minDist) {
                toSlice *= 1.0f / len;
                bestSlice = slice;
                minDist = len;
                bestNormal = toSlice;
                bestContact =
                    nw4r::math::VEC3(rBallMtx._03, rBallMtx._13,
                                     rBallMtx._23) +
                    toSlice * len;
                bestSurface =
                    bestContact +
                    toSlice * (gBowlingPhysicsData.field_110 - len);
            }
        }

        if (minDist < 1000.0f) {
            fn_80328918(pPin, (bestSurface - bestContact) * pData->field_154 *
                                  0.5f);
            UpdateRange(minPos, maxPos,
                        -(bestSurface - bestContact) * pData->field_154 * 0.5f);

            if (pThrow->throwState != 2) {
                fn_80324BA0(pLane);
            }
            pThrow->flag_0xF9 = 1;

            nw4r::math::VEC3 localContact;
            nw4r::math::VEC3 prevContact;
            nw4r::math::VEC3Transform(&localContact, pInvMtx, &bestSlice);
            nw4r::math::VEC3Transform(&prevContact, pPrevMtx, &localContact);

            nw4r::math::VEC3 pointVel = fn_801C4B7C(
                pLane->pBall,
                EGG::Vector3f(bestSlice.x, bestSlice.y, bestSlice.z));

            nw4r::math::VEC3 throwVel = pThrow->velocity;
            nw4r::math::VEC3 relVel = throwVel - (bestSlice - prevContact);
            f32 speed = nw4r::math::VEC3Dot(&relVel, &bestNormal);

            f32 scale = pLane->pBall->GetPosition()->z < pData->field_10
                            ? pData->field_B0
                            : pData->field_A8;
            f32 ballScale = pLane->pBall->GetPosition()->z < pData->field_10
                                ? pData->field_B4
                                : pData->field_AC;

            f32 force = speed * scale;
            if (force < 0.0f) {
                force = 0.0f;
            }

            nw4r::math::VEC3 impulse = bestNormal * force;
            fn_803281C4(pPin, bestSlice, impulse, 1, 1, pThrow->field_0xF0);

            if (speed > 0.0f) {
                nw4r::math::VEC3 ballImpulse =
                    -bestNormal * (speed * ballScale);
                EGG::Vector3f deltaVel;
                EGG::Vector3f deltaSpin;
                EGG::Vector3f point(bestSlice.x, bestSlice.y, bestSlice.z);
                EGG::Vector3f push(ballImpulse.x, ballImpulse.y,
                                   ballImpulse.z);
                fn_801C4C38(pLane->pBall, &deltaVel, &deltaSpin, &point, &push,
                            1.0f, pData->field_84, 0.0f);
                UpdateRange(minVel, maxVel, deltaVel);
                UpdateRange(minSpin, maxSpin, deltaSpin);
            }
            pThrow->flag_0xA0 = 1;

            nw4r::math::VEC3 carried = pointVel * ratio;
            if (nw4r::math::VEC3Dot(&carried, &bestNormal) + force > 0.0f) {
                fn_803281C4(pPin, bestSlice, carried, 1, 1, -1.0f);
            }

            if (!pPin->flag_0x269 && pData->field_244) {
                f32 volume = (speed - pData->field_21C) /
                             (pData->field_220 - pData->field_21C);
                if (volume > 0.0f) {
                    if (volume > 1.0f) {
                        volume = 1.0f;
                    }
                    fn_8031630C(pLane->pBallSound,
                                pLane->flag_0x2078, volume);
                    pPin->flag_0x269 = 1;
                }

                if (speed > pData->field_268 && pLane->flag_0x2071) {
                    EGG::Vector3f ballPos(rBallMtx._03, rBallMtx._13,
                                          rBallMtx._23);
                    if (ballPos.z > pData->field_10) {
                        fn_8032725C(pLane, &bestSlice);
                    }
                }
            }
        }
    }

    pLane->pBall->SetPosition(*pLane->pBall->GetPosition() +
                              EGG::Vector3f(minPos.x, minPos.y, minPos.z) +
                              EGG::Vector3f(maxPos.x, maxPos.y, maxPos.z));
    pLane->pBall->SetVelocity(*pLane->pBall->GetVelocity() +
                              EGG::Vector3f(minVel.x, minVel.y, minVel.z) +
                              EGG::Vector3f(maxVel.x, maxVel.y, maxVel.z));
    pLane->pBall->spin = pLane->pBall->spin +
                         EGG::Vector3f(minSpin.x, minSpin.y, minSpin.z) +
                         EGG::Vector3f(maxSpin.x, maxSpin.y, maxSpin.z);

    nw4r::math::VEC3 pos = minPos + maxPos;
    nw4r::math::VEC3 vel = minVel + maxVel;
    nw4r::math::VEC3 spin = minSpin + maxSpin;
    fn_803548A8(pLane->pRecorder, &pos, &vel, &spin);
}
} // namespace Bowling

namespace Bowling {
/**
 * @brief Collides the ball with the lane and applies the contacts to it
 *
 * @param pLane Lane context
 * @param pData Physics parameters
 * @param pThrow Current throw
 * @param isFirstPass Whether this is the first pass of the frame
 */
// TODO(fork): 97.7% registers: the frame and every array offset now match; what
// is left is the pair the element and contact bases sit in (retail keeps the
// elements in r24 and the contacts in r23, ours the other way round) and the
// stack slots of the vectors built inside the two `if (pThrow->flag_0xB4)`
// blocks, which retail leaves 12 bytes lower.
extern "C" void fn_8033B88C(LaneContext* pLane, BowlingPhysicsData* pData,
                            ThrowContext* pThrow, bool isFirstPass) {
    pLane->pLaneBvhData->pObj1->pEntry->field_0x10 = pData->field_3C;

    BallBody* pBall = pLane->pBall;
    LaneContact contacts[0x40];
    s32 count = fn_80329354(
        pLane->pLaneBvhData, contacts, 0x40,
        pBall->GetPosition(), isFirstPass,
        pBall->motion.field_0x0C, !pLane->flag_0x2078);

    UnkA20 elems[0x41];
    bool isGutter = false;
    bool isFoulLine = false;

    f32 left;
    f32 right;
    if (pThrow->flag_0xB4) {
        fn_80323D0C(pLane, -150.0f, pData, &left, &right);
    } else {
        fn_80323D0C(pLane, pLane->pBall->GetPosition()->z, pData, &left,
                    &right);
    }

    for (s32 i = 0; i < count; i++) {
        const LaneContact& rContact = contacts[i];
        UnkA20& rElem = elems[i];
        static_cast<BallHook&>(rElem) = pThrow->hook;
        rElem.field_0x0C.x = rContact.normal.x;
        rElem.field_0x0C.y = rContact.normal.y;
        rElem.field_0x0C.z = rContact.normal.z;
        rElem.field_0x18 = rContact.depth;
        rElem.field_0x04 = left;
        rElem.field_0x08 = right;

        if (rContact.type == 1) {
            isGutter = true;
        }
        if (rContact.type == 0 && rContact.point.y < 0.01f) {
            isFoulLine = true;
        }

        if (!pThrow->flag_0xA9 && rContact.type == 3) {
            f32 volume =
                (-pLane->pBall->GetVelocity()->z - pData->field_234) /
                (pData->field_238 - pData->field_234);
            if (volume > 0.0f) {
                if (volume > 1.0f) {
                    volume = 1.0f;
                }
                fn_80315F14(pLane->pBallSound,
                            pLane->flag_0x2078, volume);
                pThrow->flag_0xA9 = 1;
            }
        }

        if (pLane->pBall->GetPosition()->x - pLane->laneXOffset < -4.25f ||
            pLane->pBall->GetPosition()->x - pLane->laneXOffset > 4.25f) {
            rElem.asFloat_0x00 = 0.0f;
        }

        if (pLane->pBall->GetPosition()->z < pData->field_10) {
            rElem.field_0x04 = 0.05f;
            rElem.field_0x08 = 0.05f;
            if (rContact.type == 3) {
                rElem.asFloat_0x00 = pData->field_120;
                pThrow->flag_0x100 = 1;
            } else {
                rElem.asFloat_0x00 = 0.0f;
            }
            rElem.field_0x1C = 2.0f;
        }
    }

    if (pThrow->flag_0xB4) {
        f32 limit = 30.0f;
        if (pLane->throwContext.direction.z < 2.4f) {
            limit = 35.0f;
        }
        if (pLane->throwContext.direction.z < 3.0f) {
            limit = 34.0f;
        }

        bool isSlow = pLane->throwContext.direction.z > 1.7f;
        nw4r::math::VEC3 trans;
        if (!isSlow) {
            trans.x = pLane->throwContext.ballMtx._03;
            trans.y = pLane->throwContext.ballMtx._13;
            trans.z = pLane->throwContext.ballMtx._23;
        }
        if (isSlow || trans.z > limit) {
            nw4r::math::VEC3 vel = *pLane->pBall->GetVelocity();
            vel.x *= 0.98f;
            vel.z *= 0.98f;
            pLane->pBall->SetVelocity(EGG::Vector3f(vel));
        }
    }

    if (pLane->setterAnm.animOffsetZ > 0.0f) {
        nw4r::math::VEC3 offset(0.0f, 0.0f, -0.03f);
        pLane->pBall->SetPosition(*pLane->pBall->GetPosition() +
                                  EGG::Vector3f(offset));
    }

    if (pThrow->flag_0x100) {
        f32 posZ = pLane->pBall->GetPosition()->z;
        f32 depth =
            -pData->field_5C + pLane->pBall->motion.field_0x0C - -posZ;
        if (depth > 0.0f) {
            static_cast<BallHook&>(elems[count]) = pThrow->hook;
            elems[count].field_0x0C = EGG::Vector3f(0.0f, 0.0f, -1.0f);
            elems[count].field_0x18 = depth;
            elems[count].field_0x04 = 0.0f;
            elems[count].field_0x08 = 0.0f;
            elems[count].asFloat_0x00 = 0.0f;
            count++;
        }
    }

    if (count != 0) {
        if (pLane->pBall->GetPosition()->z < pData->field_10) {
            pLane->pBall->spin = pLane->pBall->spin * 0.95f;
        }

        fn_80354810(pLane->pRecorder, elems, count);

        EGG::Vector3f delta[3];
        fn_801C5240(pLane->pBall, count, elems, delta, NULL, 1);

        f32 velY = pLane->pBall->GetVelocity()->y;
        pLane->pBall->SetPosition(*pLane->pBall->GetPosition() + delta[0]);
        pLane->pBall->SetVelocity(*pLane->pBall->GetVelocity() + delta[1]);
        pLane->pBall->spin = pLane->pBall->spin + delta[2];

        if (fn_80323734(pLane, pLane->pBall->GetPosition(), pData) &&
            !pThrow->flag_0xB4 && pLane->pBall->GetVelocity()->z < 0.0f) {
            f32 speed = PSVECMag((const Vec*)pLane->pBall->GetVelocity());
            if (speed == 0.0f) {
                nw4r::math::VEC3 vel(0.0f, 0.0f, -pData->field_124);
                pLane->pBall->SetVelocity(EGG::Vector3f(vel));
            } else if (speed < pData->field_124) {
                nw4r::math::VEC3 dir;
                nw4r::math::VEC3Normalize(&dir, pLane->pBall->GetVelocity());
                pLane->pBall->SetVelocity(
                    EGG::Vector3f(dir * pData->field_124));
            }
        }

        if (pLane->pBall->GetPosition()->z > pData->field_10) {
            f32 volume = (-velY - pData->field_214) /
                         (pData->field_218 - pData->field_214);
            if (volume > 0.0f) {
                if (pLane->pBall->GetPosition()->y >
                    0.1f + pLane->pBall->motion.field_0x0C) {
                    if (!pThrow->flag_0xAB) {
                        fn_80315A88(pLane->pBallSound, 0x28,
                                    pLane->flag_0x2078, volume);
                        pThrow->flag_0xAB = 1;
                    }
                } else {
                    bool isPlay = true;
                    if (isGutter) {
                        if (pThrow->flag_0xFA) {
                            isPlay = false;
                        }
                        pThrow->flag_0xFA = 1;
                    }
                    if (isPlay) {
                        if (!pLane->flag_0x2078) {
                            fn_80315998(pLane->pBallSound, 1,
                                        pThrow->field_0xCC / 4, volume);
                        }
                        fn_80315A88(pLane->pBallSound, 2,
                                    pLane->flag_0x2078, volume);
                    }

                    if (pLane->flag_0x2071 && volume > 0.1f) {
                        const EGG::Vector3f* pPos = pLane->pBall->GetPosition();
                        if ((CheckBallLaneIntersection(
                                 const_cast<f32*>(&pPos->x),
                                 0.5f * pData->field_14 +
                                     0.8f * pLane->pBall->motion.field_0x0C) ||
                             pLane->pBall->GetPosition()->z > 0.0f) &&
                            isFoulLine) {
                            RPSysEffect effect("Bow_lane01", 0, 0);
                            effect.create();
                            f32 z = pLane->pBall->GetPosition()->z;
                            f32 y = pLane->pBall->GetPosition()->y -
                                    pLane->pBall->motion.field_0x0C;
                            effect.setPos(nw4r::math::VEC3(
                                pLane->pBall->GetPosition()->x, y, z));
                            effect.update();
                        }
                    }
                }
            } else {
                volume = PSVECMag((const Vec*)pLane->pBall->GetVelocity()) /
                         pData->field_23C;
                if (pLane->pBall->GetPosition()->y < 0.7f) {
                    if (!pThrow->isGutterBall) {
                        fn_80315A88(pLane->pBallSound, 0x22,
                                    pLane->flag_0x2078, volume);
                        pThrow->isGutterBall = 1;
                    }
                    fn_80315C58(pLane->pBallSound, 0x13,
                                pLane->flag_0x2078, volume);
                } else {
                    fn_80315C58(pLane->pBallSound, 0x11,
                                pLane->flag_0x2078, volume);
                }
            }
        }
    }
}
} // namespace Bowling

namespace Bowling {
/**
 * @brief Tests whether a pin has left the lane or fallen over
 *
 * @param pLane Lane context
 * @param pPin Pin
 * @param pData Physics parameters
 * @param rMtx Pin pose
 * @return Whether the pin is down
 */
extern "C" BOOL fn_8033B7F8(LaneContext* pLane, PinPhysicsBody* pPin,
                            BowlingPhysicsData* pData,
                            const nw4r::math::MTX34& rMtx) {
    nw4r::math::VEC3 delta = pPin->position - pPin->field_0xFC;
    delta.y = 0.0f;

    if (rMtx._11 < 0.5f || std::fabs(pPin->position.x - pLane->laneXOffset) >
                          0.5f * pData->field_14) {
        return TRUE;
    }

    return pPin->position.y - (pData->field_90 + pPin->field_0xFC.y) < -0.5f;
}
} // namespace Bowling

namespace Bowling {
/**
 * @brief Pushes a pin's collision spheres away from the ball
 *
 * @param pLane Lane context
 * @param pPin Pin
 * @param pData Physics parameters
 */
// TODO(fork): 97.9% registers: retail loads the ball radius before the pin radius.
extern "C" void fn_8033B690(LaneContext* pLane, PinPhysicsBody* pPin,
                            BowlingPhysicsData* pData) {
    for (int i = 0; i < 8; i++) {
        nw4r::math::VEC3 pos;
        f32 radius;
        nw4r::math::VEC3 vel;
        fn_8032A3C0(pPin, i, &pos, &radius, &vel);

        nw4r::math::VEC3 diff = pos - *pLane->pBall->GetPosition();

        f32 mag = PSVECMag(diff);
        f32 limit = radius + gBowlingPhysicsData.field_110;
        if (mag < limit) {
            nw4r::math::VEC3 n = diff * (1.0f / mag);
            fn_803281C4(pPin, pos - n * radius,
                        n * (limit - mag) * pData->field_104, 1, 1, -1.0f);
        }
    }
}
} // namespace Bowling
