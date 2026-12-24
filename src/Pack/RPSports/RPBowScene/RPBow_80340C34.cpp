#include <Pack/RPAudio.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPSports/RPBowScene/RPBowSound.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/RPBow_Entry.h>
#include <revolution/MTX/mtx.h>
#include <revolution/MTX/vec.h>
#include <cmath>
#include <string.h>

// Declarations of functions defined in other units
extern "C" void fn_803154C4(void* pObj, int freeFlag);
extern "C" void fn_80315520(void* pObj, int freeFlag);
extern "C" void fn_803256C4(void* pObj, void* pBuf);
extern "C" void fn_80327558(void* pObj);
extern "C" void fn_80327858(void* pObj, int arg1, int arg2, void* pArg,
                            float fArg);
extern "C" void fn_80340304(void* pUnk);
extern "C" void fn_80340C48(void* pObj) __attribute__((never_inline));
extern "C" void fn_80340FEC(void* pObj) __attribute__((never_inline));
extern "C" void fn_80341504(void* pEntry);
extern "C" s32 fn_80347AC4(void* pObj);
extern "C" u32 fn_80347B0C(void* pObj);
extern "C" void fn_8032A7E4(u8* pPin, nw4r::math::VEC3* pPos, f32 a, f32 b, f32 c,
                            f32* d, f32* e, f32* f, f32* h);
extern "C" void fn_8032A404(void* pObj);
extern "C" void fn_8032A0BC(Bowling::PinPhysicsBody* pPin, f32 value);
extern "C" void fn_80328C00(Bowling::PhysicsBody* pBody);
extern "C" void fn_80315F14(void* pSound, int mode, f32 volume);
extern "C" void fn_80315A88(void* pSound, u32 id, int mode, f32 volume);
extern "C" void fn_80315C58(void* pSound, u32 id, int variant, f32 volume);
extern "C" void fn_80315998(void* pSound, u32 id, int count, f32 volume);
extern "C" void fn_80323D0C(void* unused, f32 z, Bowling::BowlingPhysicsData* pData,
                            f32* pLeft, f32* pRight);
extern "C" u32 fn_80323734(Bowling::LaneContext* pUnused,
                           const EGG::Vector3f* pPos,
                           const Bowling::BowlingPhysicsData* pData);
extern "C" void fn_80354810(void* pObj, const UnkA20* pContacts, s32 count);
extern "C" void fn_801C5240(Bowling::BallBody* pBall, s32 count, UnkA20* pContacts,
                            EGG::Vector3f* pOut, void* pOutElems, s32 flag);
extern "C" BOOL fn_803349E0(void* pOut, const nw4r::math::VEC3* pPos,
                            const nw4r::math::VEC3* pBox,
                            const nw4r::math::VEC3* pNormal,
                            const nw4r::math::VEC3* pEdge0,
                            const nw4r::math::VEC3* pEdge1,
                            const nw4r::math::VEC3* pEdge2, f32 radius, f32 d);
extern "C" void fn_803281C4(Bowling::PhysicsBody* pBody,
                            const nw4r::math::VEC3& rPos,
                            const nw4r::math::VEC3& rImpulse, int arg1, int arg2,
                            f32 arg3);
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 elemSize, u32 count);
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize,
                              u32 count);
// TODO(fork): R13 kept for the lane's socket destructor. Retail passes freeFlag 0, and
// `pLane->~IRPSysHostIOSocket()` passes -1 (measured: 99.97%); only a generated destructor emits
// the 0. Generating this one needs the two array element types as classes with destructors, whose
// addresses fn_803152F4 in RPBow_80313028 passes to __destroy_arr, and a destructor's address has
// no C++ spelling.
extern "C" void __dt__18IRPSysHostIOSocketFv(IRPSysHostIOSocket* pSocket,
                                             int freeFlag);

namespace Bowling {

// Declarations of functions defined in other units
void fn_80325154(LaneContext* pLane);
void ResetPinSetterState(LaneContext* pLane, u8 arg);
int fn_80324B10(LaneContext* pLane);

/**
 * @brief Header of the lane resource file fn_80341390 keeps
 *
 * The two words are added to the file's own address, so they are offsets inside the file.
 */
struct Unk80341390Res {
    char unk00[0x28];  // at 0x00
    u32 unk28;         // at 0x28, offset from the file base of the block at pUnk_0xC
    u32 unk2C;         // at 0x2C, offset from the file base of the block at pUnk_0x10
    u32 entryCount;    // at 0x30, number of 0x150-byte entries
};

/**
 * @brief Entry of the two arrays built by fn_80341390
 */
struct Unk80341504 {
    // total size: 0x524
    u8 pad_00[0x524];  // offset 0x0, size 0x524
};

/**
 * @brief Object built by fn_80341390
 */
struct Unk80341390 {
    // total size: 0x18
    Unk80341504* pArr_0x0;  // offset 0x0, size 0x4
    Unk80341504* pArr_0x4;  // offset 0x4, size 0x4
    Unk80341390Res* pRes;   // offset 0x8, size 0x4
    u8* pUnk_0xC;           // offset 0xC, size 0x4
    u8* pUnk_0x10;          // offset 0x10, size 0x4
    bool flag_0x14;         // offset 0x14, size 0x1
};

/**
 * @brief Returns the size of the lane resource file, up to the end of its last entry
 *
 * @param pMgr Object that keeps the file
 */
extern "C" u32 fn_80340C34(Unk80341390* pMgr) {
    return pMgr->pRes->entryCount * 0x150 + 0x44;
}

/**
 * @brief The body data of one record, whose vptr a copy leaves untouched
 */
// fabricated: mirrors Bowling::PhysicsBody's layout with its word block opaque
struct Unk80340C48Body {
    virtual void VF();     // at 0x00
    u32 dataB[0xF4 / 4];  // at 0x04
    u8 field_0x51C;       // at 0xF8
};

/**
 * @brief One record copied by fn_80340C48 / fn_80340FEC
 */
struct Unk80340C48Record {
    u8 field_0x00;        // at 0x00
    u32 dataA[0x420 / 4]; // at 0x04
    Unk80340C48Body body; // at 0x424
    f32 field_0x520;      // at 0x520
};

/**
 * @brief The two record arrays of the lane configuration
 */
struct Unk80340C48 {
    Unk80340C48Record* pActive;  // at 0x0
    Unk80340C48Record* pSource;  // at 0x4
};

/**
 * @brief Copies the lane's first configuration into its active one
 *
 * @param pObj Lane configuration
 */
extern "C" void fn_80340C48(void* pObj) __attribute__((never_inline)) {
    Unk80340C48* pCfg = (Unk80340C48*)pObj;

    for (s32 i = 0; i < 48; i++) {
        pCfg->pActive[i] = pCfg->pSource[i];
    }
}

/**
 * @brief The two record arrays of the second lane configuration
 */
struct Unk80340FEC {
    Unk80340C48Record* pSource;  // at 0x0
    Unk80340C48Record* pActive;  // at 0x4
};

/**
 * @brief Copies the lane's second configuration into its active one
 *
 * @param pObj Lane configuration
 */
extern "C" void fn_80340FEC(void* pObj) __attribute__((never_inline)) {
    Unk80340FEC* pCfg = (Unk80340FEC*)pObj;

    for (int i = 0; i < 48; i++) {
        pCfg->pActive[i] = pCfg->pSource[i];
    }
}

/**
 * @brief Builds the two entry arrays of the manager
 *
 * @param pMgr Manager to build
 * @param pRes Resource the manager works with
 */
extern "C" void fn_80341390(Unk80341390* pMgr, Unk80341390Res* pRes) {
    pMgr->pRes = pRes;
    pMgr->pUnk_0xC = (u8*)(pRes->unk28 + (u32)pRes);
    pMgr->pUnk_0x10 = (u8*)(pRes->unk2C + (u32)pRes);
    pMgr->flag_0x14 = false;

    pMgr->pArr_0x0 = (Unk80341504*)__construct_new_array(
        new u8[0xF6D0], (void*)fn_80341504, NULL, 0x524, 0x30);

    for (int i = 0; i < 0x30; i++) {
        pMgr->pArr_0x0[i].pad_00[0] = 0;
    }

    pMgr->pArr_0x4 = (Unk80341504*)__construct_new_array(
        new u8[0xF6D0], (void*)fn_80341504, NULL, 0x524, 0x30);
}

/**
 * @brief Sets up the lane and its context
 *
 * @param pLane Lane context
 */
extern "C" void fn_803415A4(LaneContext* pLane) {
    fn_80325154(pLane);
    fn_80340304(pLane->unkPtr_0x20C8);
}

/**
 * @brief Field view of PhysicsBody used to copy its motion block
 *
 * The motion block runs from offset 0x4 through offset 0xF4; the byte at
 * 0xF8 (PhysicsBody::flags) is not part of the copy.
 * // fabricated: the compiler expands this field list to word copies
 */
struct PhysicsBodyFields {
    virtual void VF_0x08() {}  // at 0x0
    virtual void VF_0x0C() {}  // at 0x4
    virtual void VF_0x10() {}  // at 0x8
    virtual void VF_0x14() {}  // at 0xC
    nw4r::math::VEC3 position;          // at 0x4
    nw4r::math::VEC3 linearVelocity;    // at 0x10
    nw4r::math::VEC3 previousPosition;  // at 0x1C
    nw4r::math::VEC3 minPositionDelta;  // at 0x28
    nw4r::math::VEC3 maxPositionDelta;  // at 0x34
    nw4r::math::VEC3 minVelocityDelta;  // at 0x40
    nw4r::math::VEC3 maxVelocityDelta;  // at 0x4C
    f32 linearDamping;                  // at 0x58
    nw4r::math::VEC3 basisX;            // at 0x5C
    nw4r::math::VEC3 basisY;            // at 0x68
    nw4r::math::VEC3 basisZ;            // at 0x74
    nw4r::math::VEC3 angularVelXY;      // at 0x80
    nw4r::math::VEC3 angularVelYZ;      // at 0x8C
    nw4r::math::VEC3 angularVelZX;      // at 0x98
    nw4r::math::VEC3 minAngularDeltaXY; // at 0xA4
    nw4r::math::VEC3 maxAngularDeltaXY; // at 0xB0
    nw4r::math::VEC3 minAngularDeltaYZ; // at 0xBC
    nw4r::math::VEC3 maxAngularDeltaYZ; // at 0xC8
    nw4r::math::VEC3 minAngularDeltaZX; // at 0xD4
    nw4r::math::VEC3 maxAngularDeltaZX; // at 0xE0
    f32 angularDamping;                 // at 0xEC
    f32 angularResponseScale;           // at 0xF0
    f32 interactionRadius;              // at 0xF4
};

/**
 * @brief Builds a pin body's transform from the lane's physics data
 *
 * @param pOut Transform of the pin, written for the renderer
 * @param pLane Lane the pin belongs to
 * @param pBody Pin body the lane keeps
 */
// TODO(fork): 99.14% registers: the twelve transform loads are read into
// locals, which is what makes retail's twelve stores to pOut a single run of
// stfs after the loads. What is left is the front, where retail gives basisY.x
// f0 and basisX.x f1 inside the matrix constructor and the damping values that
// follow it f1..f3, while ours swaps those two and pushes the rest one register
// down.
extern "C" void fn_803415D8(nw4r::math::MTX34* pOut, LaneContext* pLane,
                            PhysicsBody* pBody) {
    BowlingPhysicsData* pData = &gBowlingPhysicsData;
    PinPhysicsBody body;
    nw4r::math::VEC3 vec(0.0f, 0.0f, 0.0f);

    fn_8032A7E4((u8*)&body, &vec, pData->field_8C, pData->field_90,
                pData->field_94, &pData->field_184, &pData->field_1C4,
                &pData->field_158, &pData->field_1A4);
    fn_8032A404(&body);

    body.unkMtx_0x108 = nw4r::math::MTX34(
        pBody->basisX.x, pBody->basisY.x, pBody->basisZ.x, pBody->position.x,
        pBody->basisX.y, pBody->basisY.y, pBody->basisZ.y, pBody->position.y,
        pBody->basisX.z, pBody->basisY.z, pBody->basisZ.z, pBody->position.z);
    body.field_0x264 = 1;

    body.linearDamping = pData->field_74;
    body.angularDamping = pData->field_78;
    body.interactionRadius = pData->field_7C;
    body.angularResponseScale = pData->field_80;

    *(PhysicsBodyFields*)&body = *(const PhysicsBodyFields*)pBody;

    if (pBody->position.z > -210.0f && pBody->position.y > -10.0f) {
        for (int i = 0; i < 4; i++) {
            fn_8032A0BC(&body, 1.0f);

            nw4r::math::MTX34 mtx(
                body.basisX.x, body.basisY.x, body.basisZ.x, body.position.x,
                body.basisX.y, body.basisY.y, body.basisZ.y, body.position.y,
                body.basisX.z, body.basisY.z, body.basisZ.z, body.position.z);
            nw4r::math::MTX34 mtxPrev = body.unkMtx_0x108;
            nw4r::math::MTX34 mtxInv;
            PSMTXInverse(mtx, mtxInv);

            pLane->VF_0x34(&body, pData);
            pLane->VF_0x24(&body, pData, NULL, &mtx, &mtxPrev, &mtxInv,
                           false);
            fn_80328C00(&body);
        }
    }

    *(PhysicsBodyFields*)pBody = *(const PhysicsBodyFields*)&body;

    f32 m00 = pBody->basisX.x;
    f32 m01 = pBody->basisY.x;
    f32 m02 = pBody->basisZ.x;
    f32 m03 = pBody->position.x;
    f32 m10 = pBody->basisX.y;
    f32 m11 = pBody->basisY.y;
    f32 m12 = pBody->basisZ.y;
    f32 m13 = pBody->position.y;
    f32 m20 = pBody->basisX.z;
    f32 m21 = pBody->basisY.z;
    f32 m22 = pBody->basisZ.z;
    f32 m23 = pBody->position.z;

    pOut->m[0][0] = m00;
    pOut->m[0][1] = m01;
    pOut->m[0][2] = m02;
    pOut->m[0][3] = m03;
    pOut->m[1][0] = m10;
    pOut->m[1][1] = m11;
    pOut->m[1][2] = m12;
    pOut->m[1][3] = m13;
    pOut->m[2][0] = m20;
    pOut->m[2][1] = m21;
    pOut->m[2][2] = m22;
    pOut->m[2][3] = m23;
}

/**
 * @brief Unused
 */
extern "C" void fn_80341CD4() {}

extern "C" s32 fn_80329354(LaneBvhData* pBvh, LaneContact* pContacts, s32 max,
                           const nw4r::math::VEC3* pPos, s32 flag, f32 radius,
                           s32 mode);

bool CheckBallLaneIntersection(float* pBallXPos, float radius);

/**
 * @brief Contact point produced by fn_803349E0 for an obstacle triangle
 */
struct ObstacleContactPoint {
    nw4r::math::VEC3 pointA;  // at 0x0
    nw4r::math::VEC3 pointB;  // at 0xC
    f32 distance;             // at 0x18
    u16 index;                // at 0x1C
};

/**
 * @brief Sweeps the ball against the lane obstacles and the lane effects
 *
 * @param pLane Lane context
 * @param pData Lane physics parameters
 * @param pThrow Throw state of the ball
 * @param arg Unknown flag passed to the lane sweep
 */
// TODO(fork): 94.38% registers: the triangle and element arrays are addressed
// straight from the obstacle; what is left is register allocation and the two
// stack slots this body spills where retail spills one.
extern "C" void fn_80341CD8(LaneContext* pLane, BowlingPhysicsData* pData,
                            ThrowContext* pThrow, bool arg) {
    pLane->pLaneBvhData->pObj1->pEntry->field_0x10 = pData->field_3C;

    LaneContact contacts[0x40];
    s32 count = fn_80329354(pLane->pLaneBvhData, contacts, 0x40,
                            pLane->pBall->GetPosition(), arg,
                            pLane->pBall->motion.field_0x0C, 1);

    ((RPBowObstacleManager*)pLane->unkPtr_0x20C8)
        ->UpdateObstacleCollisionBounds();

    for (int i = 0; i < 0x30; i++) {
        ObstacleInstance& rObstacle =
            ((RPBowObstacleManager*)pLane->unkPtr_0x20C8)->obstacles[i];
        if (rObstacle.active == 0) {
            continue;
        }
        ((RPBowObstacleManager*)pLane->unkPtr_0x20C8)
            ->obstacles[i]
            .body.linearDamping = pLane->field_0x2088;
        ((RPBowObstacleManager*)pLane->unkPtr_0x20C8)
            ->obstacles[i]
            .body.angularDamping = pLane->field_0x208C;
        ((RPBowObstacleManager*)pLane->unkPtr_0x20C8)
            ->obstacles[i]
            .body.interactionRadius = pLane->field_0x2090;
        ((RPBowObstacleManager*)pLane->unkPtr_0x20C8)
            ->obstacles[i]
            .body.angularResponseScale = pLane->field_0x2094;
        ((RPBowObstacleManager*)pLane->unkPtr_0x20C8)->obstacles[i].body.VF_0x08();
    }

    s32 baseCount = count;
    f32 radii[0x30];
    for (int i = 0; i < 0x30; i++) {
        ObstacleInstance& rObstacle =
            ((RPBowObstacleManager*)pLane->unkPtr_0x20C8)->obstacles[i];
        if (rObstacle.active == 0) {
            continue;
        }

        f32 maxDepth = 0.0f;
        nw4r::math::VEC3 hitPos;
        for (int j = 0; j < 12; j++) {
            ObstacleContactPoint hit;
            if (fn_803349E0(&hit, pLane->pBall->GetPosition(), &rObstacle.triangles[j].vec0,
                            &rObstacle.triangles[j].cross0,
                            &rObstacle.triangles[j].cross1,
                            &rObstacle.triangles[j].cross2,
                            &rObstacle.triangles[j].cross3,
                            pLane->pBall->motion.field_0x0C,
                            rObstacle.triangles[j].edgeBias) == 0) {
                continue;
            }

            f32 negDot = -nw4r::math::VEC3Dot(&rObstacle.triangles[j].cross0,
                                              pLane->pBall->GetVelocity());
            f32 absDot = std::fabs(negDot);
            if (maxDepth < absDot) {
                maxDepth = absDot;
                hitPos = nw4r::math::VEC3(pLane->throwContext.ballMtx.m[0][3],
                                          pLane->throwContext.ballMtx.m[1][3],
                                          pLane->throwContext.ballMtx.m[2][3]) +
                         (-rObstacle.triangles[j].cross0) *
                             (gBowlingPhysicsData.field_110 - hit.distance);
            }

            if (negDot > 0.0f) {
                nw4r::math::VEC3 pos =
                    nw4r::math::VEC3(pLane->throwContext.ballMtx.m[0][3],
                                     pLane->throwContext.ballMtx.m[1][3],
                                     pLane->throwContext.ballMtx.m[2][3]) +
                    rObstacle.triangles[j].cross0 * hit.distance;
                pos.y = 0.0f;

                f32 factor = (pLane->field_0x20A4 - pLane->field_0x20A0) *
                                 ((rObstacle.baseScale - pLane->field_0x2098) /
                                  (pLane->field_0x209C - pLane->field_0x2098)) +
                             pLane->field_0x20A0;
                if (rObstacle.baseScale < pLane->field_0x2098) {
                    factor = pLane->field_0x20A0;
                }
                if (rObstacle.baseScale > pLane->field_0x209C) {
                    factor = pLane->field_0x20A4;
                }

                nw4r::math::VEC3 impulse =
                    (-rObstacle.triangles[j].cross0) * negDot * factor;
                impulse.y = 0.0f;

                fn_803281C4(&rObstacle.body, pos, impulse, 1, 1, -1.0f);
            }

            f32 contactRadius =
                (pLane->field_0x20AC - pLane->field_0x20A8) *
                    ((rObstacle.baseScale - pLane->field_0x20B0) /
                     (pLane->field_0x20B4 - pLane->field_0x20B0)) +
                pLane->field_0x20A8;
            if (rObstacle.baseScale < pLane->field_0x20B0) {
                contactRadius = pLane->field_0x20A8;
            }
            if (rObstacle.baseScale > pLane->field_0x20B4) {
                contactRadius = pLane->field_0x20AC;
            }
            radii[count - baseCount] = contactRadius;
            if (count < 0x40) {
                contacts[count].normal = hit.pointB;
                contacts[count].depth = hit.distance;
                contacts[count].type = 9;
                contacts[count].point = hit.pointA;
                count++;
            }
        }

        if (pLane->obstacleHitFlags[i] == 0 && maxDepth > 0.0f) {
            f32 volume = maxDepth / pData->field_23C;
            fn_80315A88(pLane->pBallSound, 0x27, pLane->flag_0x2078, volume);
            f32 t = (volume - pLane->field_0x20B8) /
                    (pLane->field_0x20C0 - pLane->field_0x20B8);
            if (t < 0.0f) {
                t = 0.0f;
            }
            if (t > 1.0f) {
                t = 1.0f;
            }
            f32 scale = (pLane->field_0x20C4 - pLane->field_0x20BC) * t +
                        pLane->field_0x20BC;
            RPSysEffect effect("Bow_wall_hit", 0, 0);
            effect.create();
            effect.setPos(hitPos);
            effect.setScale(nw4r::math::VEC3(scale, scale, scale));
            effect.update();
            pLane->obstacleHitFlags[i] = 1;
        }
    }

    for (int i = 0; i < 0x30; i++) {
        ObstacleInstance& rObstacle =
            ((RPBowObstacleManager*)pLane->unkPtr_0x20C8)->obstacles[i];
        if (rObstacle.active != 0) {
            fn_80328C00(&rObstacle.body);
        }
    }

    UnkA20 elems[0x41];
    bool isGutter = false;
    bool isFoulLine = false;

    f32 left;
    f32 right;
    if (pThrow->flag_0xB4) {
        fn_80323D0C(pLane, -150.0f, pData, &left, &right);
    } else {
        fn_80323D0C(pLane, pLane->pBall->GetVelocity()->z, pData, &left,
                    &right);
    }

    for (s32 i = 0; i < count; i++) {
        const LaneContact& rContact = contacts[i];
        static_cast<BallHook&>(elems[i]) = pThrow->hook;
        elems[i].field_0x0C.x = rContact.normal.x;
        elems[i].field_0x0C.y = rContact.normal.y;
        elems[i].field_0x0C.z = rContact.normal.z;
        elems[i].field_0x18 = rContact.depth;
        elems[i].field_0x04 = left;
        elems[i].field_0x08 = right;

        if (pLane->flag_0x20D0) {
            elems[i].field_0x1C = 0.001f;
        }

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
                fn_80315F14(pLane->pBallSound, pLane->flag_0x2078, volume);
                pThrow->flag_0xA9 = 1;
            }
        }

        if (pLane->pBall->GetPosition()->x - pLane->laneXOffset < -4.25f ||
            pLane->pBall->GetPosition()->x - pLane->laneXOffset > 4.25f) {
            elems[i].asFloat_0x00 = 0.0f;
        }

        if (rContact.type == 9) {
            elems[i].asFloat_0x00 = radii[i - baseCount];
            elems[i].field_0x04 = pLane->field_0x2080;
            elems[i].field_0x08 = pLane->field_0x2080;
            elems[i].field_0x1C = pLane->field_0x2084;
            pLane->flag_0x20D0 = true;
        }

        if (pLane->pBall->GetPosition()->z < pData->field_10) {
            elems[i].field_0x04 = 0.05f;
            elems[i].field_0x08 = 0.05f;
            if (rContact.type == 3) {
                elems[i].asFloat_0x00 = pData->field_120;
                pThrow->flag_0x100 = 1;
            } else {
                elems[i].asFloat_0x00 = 0.0f;
            }
            elems[i].field_0x1C = 2.0f;
        }
    }

    if (pThrow->flag_0xB4) {
        EGG::Vector3f vel = *pLane->pBall->GetVelocity();
        vel.x *= 0.98f;
        vel.z *= 0.98f;
        pLane->pBall->SetVelocity(vel);
    }

    if (pLane->setterAnm.animOffsetZ > 0.0f) {
        pLane->pBall->SetPosition(*pLane->pBall->GetPosition() +
                                  EGG::Vector3f(0.0f, 0.0f, -0.03f));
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
            !pThrow->flag_0xB4 && pLane->pBall->GetVelocity()->z < 0.0f &&
            pThrow->field_0xBC == 0) {
            f32 speed = PSVECMag((const Vec*)pLane->pBall->GetVelocity());
            if (speed != 0.0f && speed < pData->field_124) {
                nw4r::math::VEC3 dir;
                PSVECNormalize((const Vec*)pLane->pBall->GetVelocity(),
                               (Vec*)&dir);
                pLane->pBall->SetVelocity(EGG::Vector3f(dir * pData->field_124));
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
                        fn_80315A88(pLane->pBallSound, 2, pLane->flag_0x2078,
                                    volume);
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
                    fn_80315C58(pLane->pBallSound, 0x13, pLane->flag_0x2078,
                                volume);
                } else {
                    fn_80315C58(pLane->pBallSound, 0x11, pLane->flag_0x2078,
                                volume);
                }
            }
        }
    }
}

/**
 * @brief Passes the global bowling physics data to another function
 *
 * @param pLane Lane context
 */
extern "C" void fn_80342D00(LaneContext* pLane) {
    fn_803256C4(pLane, &gBowlingPhysicsData);
}

/**
 * @brief Resets the lane's shot state and clears its scratch buffer
 *
 * @param pLane Lane context
 */
extern "C" void fn_80342D0C(LaneContext* pLane) {
    fn_80327558(pLane);

    pLane->flag_0x20D0 = false;
    memset(&pLane->obstacleHitFlags[0], 0, 0x30);
}

/**
 * @brief Copies the lane's first configuration into its active one
 *
 * @param pLane Lane context
 */
extern "C" void fn_80342D50(LaneContext* pLane) {
    fn_80340C48(pLane->unkPtr_0x20C8);
}

/**
 * @brief Copies the lane's second configuration into its active one
 *
 * @param pLane Lane context
 */
extern "C" void fn_80342D58(LaneContext* pLane) {
    fn_80340FEC(pLane->unkPtr_0x20C8);
}

/**
 * @brief Initializes the lane's ball physics parameters
 *
 * @param pLane Lane context
 * @param pArg Unknown argument
 */
extern "C" void fn_80342D60(LaneContext* pLane, void* pArg) {
    fn_80327858(pLane, 2, 10, pArg, 0.0f);

    pLane->field_0x2080 = 0.05f;
    pLane->field_0x2084 = 1.0f;
    pLane->field_0x2088 = 0.9f;
    pLane->field_0x208C = 0.9f;
    pLane->field_0x2090 = 8.0f;
    pLane->field_0x2094 = 0.5f;
    pLane->field_0x20B0 = 1.0f;
    pLane->field_0x20A8 = 0.05f;
    pLane->field_0x20B4 = 5.0f;
    pLane->field_0x20AC = 0.1f;
    pLane->field_0x2098 = 1.0f;
    pLane->field_0x20A0 = 0.8f;
    pLane->field_0x209C = 5.0f;
    pLane->field_0x20A4 = 0.2f;
    pLane->field_0x20B8 = 0.2f;
    pLane->field_0x20BC = 0.5f;
    pLane->field_0x20C0 = 0.6f;
    pLane->field_0x20C4 = 1.0f;
}

/**
 * @brief Destroys and optionally frees the specified lane
 *
 * @param pLane Lane to destroy
 * @param freeFlag Whether the lane should be freed
 * @return Destroyed lane
 */
extern "C" LaneContext* fn_80342E0C(LaneContext* pLane, int freeFlag) {
    if (pLane != NULL) {
        // The destructor this wraps tests the pointer it receives a second time
        if (pLane != NULL) {
            __destroy_arr(pLane->unkDB8, (void*)fn_803154C4, 0x108, 0xF);
            __destroy_arr(pLane->unk20, (void*)fn_80315520, 0xE8, 0xF);
            __dt__18IRPSysHostIOSocketFv(pLane, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pLane);
        }
    }

    return pLane;
}

} // namespace Bowling
/**
 * @brief Construction view of one obstacle record's triangle state
 *
 * The seven vectors of a triangle state are one array here; mwcc's array
 * construction of ObstacleRecordInit::triangles is what leaves the unroll
 * guard in the constructor's bytes.
 */
// fabricated: a layout mirror of Bowling::CollisionTriangleState
struct TriangleStateInit {
    nw4r::math::VEC3 vectors[7]; // at 0x0, vec0..2 then cross0..3
    f32 edgeBias;               // at 0x54
};

/**
 * @brief Construction view of one 0x524-byte obstacle record
 */
// fabricated: a layout mirror of Bowling::ObstacleInstance
struct ObstacleRecordInit {
    u8 active;                        // at 0x0
    u8 pad_01[3];                    // at 0x1
    TriangleStateInit triangles[12]; // at 0x4
    Bowling::PhysicsBody body;       // at 0x424
    f32 baseScale;                  // at 0x520
    ObstacleRecordInit();
};

ObstacleRecordInit::ObstacleRecordInit() {}

// TODO(fork): 95% registers: the array-construction guard matches; placement
// new adds the two-instruction null check retail's constructor does not have.
extern "C" void fn_80341504(void* pEntry) {
    new (pEntry) ObstacleRecordInit();
}
