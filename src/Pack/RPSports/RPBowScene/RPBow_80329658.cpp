#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPSports/RPBowScene/RPBowSound.h>
#include <Pack/RPSports/RPSportsCommon.h>
#include <egg/gfxe/eggDrawGX.h>
#include <string.h>

// Declarations of data defined in this unit
extern "C" f32 lbl_804C60D8;

/**
 * @brief Entry of the table of this unit
 */
struct Unk8032A3C0 {
    // total size: 0x1C
    nw4r::math::VEC3 field_0x00; // offset 0x0, size 0xC
    nw4r::math::VEC3 field_0x0C; // offset 0xC, size 0xC
    f32 field_0x18;              // offset 0x18, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk80329658 {
    // total size: 0x2AC
    void* pVtbl;                 // offset 0x0, size 0x4
    nw4r::math::VEC3 field_0x04; // offset 0x4, size 0xC
    u8 pad_10[0x1C - 0x10];      // offset 0x10, size 0xC
    nw4r::math::VEC3 field_0x1C; // offset 0x1C, size 0xC
    u8 pad_28[0x6C - 0x28];      // offset 0x28, size 0x44
    f32 field_0x6C;              // offset 0x6C, size 0x4
    u8 pad_70[0x80 - 0x70];      // offset 0x70, size 0x10
    nw4r::math::VEC3 field_0x80; // offset 0x80, size 0xC
    nw4r::math::VEC3 field_0x8C; // offset 0x8C, size 0xC
    nw4r::math::VEC3 field_0x98; // offset 0x98, size 0xC
    u8 pad_A4[0xFC - 0xA4];      // offset 0xA4, size 0x58
    nw4r::math::VEC3 field_0xFC; // offset 0xFC, size 0xC
    u8 pad_108[0x168 - 0x108];   // offset 0x108, size 0x60
    f32 field_0x168;             // offset 0x168, size 0x4
    f32 field_0x16C;             // offset 0x16C, size 0x4
    Unk8032A3C0 field_0x170[8];  // offset 0x170, size 0xE0
    u8 field_0x250;              // offset 0x250, size 0x1
    u8 pad_251[0x254 - 0x251];   // offset 0x251, size 0x3
    u32 field_0x254;             // offset 0x254, size 0x4
    u32 field_0x258;             // offset 0x258, size 0x4
    u32 field_0x25C;             // offset 0x25C, size 0x4
    u32 field_0x260;             // offset 0x260, size 0x4
    u8 pad_264[0x27C - 0x264];   // offset 0x264, size 0x18
    f32 field_0x27C;             // offset 0x27C, size 0x4
    f32 field_0x280;             // offset 0x280, size 0x4
    f32 field_0x284;             // offset 0x284, size 0x4
    f32 field_0x288;             // offset 0x288, size 0x4
    u8 pad_28C[0x294 - 0x28C];   // offset 0x28C, size 0x8
    f32 field_0x294;             // offset 0x294, size 0x4
    void* pInterface_0x298;      // offset 0x298, size 0x4
    u8 pad_29C[0x2A0 - 0x29C];   // offset 0x29C, size 0x4
    u32 field_0x2A0;             // offset 0x2A0, size 0x4
    int field_0x2A4;             // offset 0x2A4, size 0x4
    u8 field_0x2A8;              // offset 0x2A8, size 0x1
};

/**
 * @brief Draws the debug shapes of a pin
 *
 * @param pObj Pin to draw
 * @param drawPinVecs Draw the eight pin slice vectors
 * @param drawSlices Draw the pin slices
 * @param drawBody Draw the body sphere and the state spheres
 */
// TODO(fork): 90.72% registers: the frame is 0x390 against retail's 0x3a0, so
// every slot above 0x180 sits 0x10 lower and the sites A/B temporaries load in
// another order; the paired-single temporaries of the four draws carry other
// register numbers than retail's.
extern "C" void fn_80329658(Bowling::PinPhysicsBody* pObj, bool drawPinVecs,
                            bool drawSlices, bool drawBody) {
    nw4r::math::MTX34 mtx;
    nw4r::math::MTX34 bodyMtx(
        pObj->basisX.x, pObj->basisY.x, pObj->basisZ.x, pObj->position.x,
        pObj->basisX.y, pObj->basisY.y, pObj->basisZ.y, pObj->position.y,
        pObj->basisX.z, pObj->basisY.z, pObj->basisZ.z, pObj->position.z);
    nw4r::math::MTX34 invMtx;
    nw4r::math::MTX34Inv(&invMtx, &bodyMtx);

    GXColor color;

    if (drawBody) {
        EGG::DrawGX::BeginDrawSphere();

        if (pObj->field_0x264 != 0) {
            color.r = 0xFF;
            color.g = 0xFF;
            color.b = 0x00;
            color.a = 0x60;

            nw4r::math::MTX34Identity(&mtx);
            nw4r::math::VEC3 scale(0.5f, 0.5f, 0.5f);
            nw4r::math::MTX34Scale(&mtx, &scale, &mtx);

            f32 factor = 0.5f + (pObj->field_0x168 - pObj->field_0x16C);
            nw4r::math::VEC3 pos = pObj->position + pObj->basisY * factor +
                                   pObj->basisX * -0.5f;
            nw4r::math::MTX34Trans(&mtx, &pos, &mtx);
            EGG::DrawGX::DrawDLWorld(EGG::DrawGX::DL_SPHERE_8X16, mtx, color);
        }

        if (pObj->field_0x2A8 != 0) {
            color.r = 0x00;
            color.g = 0x00;
            color.b = 0xFF;
            color.a = 0x60;

            nw4r::math::MTX34Identity(&mtx);
            nw4r::math::VEC3 scale(0.5f, 0.5f, 0.5f);
            nw4r::math::MTX34Scale(&mtx, &scale, &mtx);

            f32 factor = 0.5f + (pObj->field_0x168 - pObj->field_0x16C);
            nw4r::math::VEC3 pos = pObj->position + pObj->basisY * factor +
                                   pObj->basisX * 0.5f;
            nw4r::math::MTX34Trans(&mtx, &pos, &mtx);
            EGG::DrawGX::DrawDLWorld(EGG::DrawGX::DL_SPHERE_8X16, mtx, color);
        }
    }

    if (drawPinVecs) {
        EGG::DrawGX::BeginDrawSphere();
        color.r = 0x00;
        color.g = 0x00;
        color.b = 0xFF;
        color.a = 0xA0;

        for (int i = 0; i < 8; i++) {
            nw4r::math::VEC3 pos(pObj->pinVecs[i].vec1.x,
                                 pObj->pinVecs[i].vec1.y,
                                 pObj->pinVecs[i].vec1.z);
            f32 size = pObj->pinVecs[i].field_0x18;
            // TODO(fork): retail reads the second vector and never uses it;
            // the read and its spill are what its instructions show.
            nw4r::math::VEC3 dir(pObj->pinVecs[i].vec2.x,
                                 pObj->pinVecs[i].vec2.y,
                                 pObj->pinVecs[i].vec2.z);

            nw4r::math::MTX34Identity(&mtx);
            nw4r::math::VEC3 scale(size, size, size);
            nw4r::math::MTX34Scale(&mtx, &scale, &mtx);
            nw4r::math::MTX34Trans(&mtx, &pos, &mtx);
            EGG::DrawGX::DrawDLWorld(EGG::DrawGX::DL_SPHERE_8X16, mtx, color);
        }
    }

    if (drawSlices) {
        EGG::DrawGX::BeginDrawSphere();
        for (int j = 0; j < 0xB; j++) {
            color.r = 0xFF;
            color.g = 0xFF;
            color.b = 0x00;
            color.a = 0xFF;

            for (int i = 0; i < 0x10; i++) {
                f32 angle = i * 0.0625f * 3.14159f;
                angle = 2.0f * angle;

                nw4r::math::MTX34Identity(&mtx);
                nw4r::math::VEC3 scale(0.05f, 0.05f, 0.05f);
                nw4r::math::MTX34Scale(&mtx, &scale, &mtx);

                nw4r::math::VEC3 trans(
                    pObj->unkPtr_0x254[j] * cos(angle),
                    pObj->field_0x168 / 10.0f * j - pObj->field_0x16C,
                    pObj->unkPtr_0x254[j] * sin(angle));
                nw4r::math::MTX34Trans(&mtx, &trans, &mtx);
                nw4r::math::MTX34Mult(&mtx, &bodyMtx, &mtx);
                EGG::DrawGX::DrawDLWorld(EGG::DrawGX::DL_SPHERE_4X8, mtx, color);
            }
        }
    }

    if (drawPinVecs || drawSlices) {
        nw4r::math::VEC3 points[2];

        points[0] = pObj->position + (-pObj->basisX) * 1.6f;
        points[1] = pObj->position + pObj->basisX * 1.6f;

        color.r = 0xFF;
        color.g = 0x00;
        color.b = 0x00;
        color.a = 0xFF;
        EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR,
                                   EGG::DrawGX::ZMODE_OPA);
        EGG::DrawGX::DrawLine(points, 2, color, 8);

        points[0] = pObj->position + (-pObj->basisZ) * 1.6f;
        points[1] = pObj->position + pObj->basisZ * 1.6f;

        color.r = 0x00;
        color.g = 0xFF;
        color.b = 0x00;
        color.a = 0xFF;
        EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR,
                                   EGG::DrawGX::ZMODE_OPA);
        EGG::DrawGX::DrawLine(points, 2, color, 8);
    }
}

/**
 * @brief Unused stub
 */
extern "C" void fn_8032A9E4() {}

/**
 * @brief Constructs a pin without a sound object or shadow
 */
Bowling::PinPhysicsBody::PinPhysicsBody() : unkPtr_0x298(NULL), pShadow(NULL) {}

/**
 * @brief Sets the state of this object
 *
 * @param pObj Unknown object
 * @param pVec Vector of the object
 * @param f1 Unknown float
 * @param f2 Unknown float
 * @param f3 Unknown float
 * @param arg1 First argument
 * @param arg2 Second argument
 * @param arg3 Third argument
 * @param arg4 Fourth argument
 */
extern "C" void fn_8032A7E4(Unk80329658* pObj, nw4r::math::VEC3* pVec, f32 f1,
                            f32 f2, f32 f3, u32 arg1, u32 arg2, u32 arg3,
                            u32 arg4) {
    f32 z, y, x;

    x = pVec->x;
    y = pVec->y;
    z = pVec->z;

    pObj->field_0xFC.x = x;
    pObj->field_0xFC.y = y;
    pObj->field_0xFC.z = z;

    pObj->field_0x168 = f1;
    pObj->field_0x16C = f2;
    pObj->field_0x254 = arg3;
    pObj->field_0x258 = arg1;
    pObj->field_0x260 = arg2;
    pObj->field_0x294 = f3;
    pObj->field_0x25C = arg4;
}

/**
 * @brief Creates the sound object and shadow effect of a pin
 *
 * @param pObj Pin to initialize
 */
extern "C" void fn_8032A81C(Bowling::PinPhysicsBody* pObj) {
    pObj->unkPtr_0x298 = new RPBowBallSndObject();
    pObj->pShadow = new RPSysEffect("Bow_pinltail", 0, 0);
}

extern "C" void fn_80328D98(Bowling::PhysicsBody* pBody);

/**
 * @brief Updates the slice vectors and angular velocity of a pin
 *
 * @param pObj Pin to update
 * @param t Interpolation value
 */
extern "C" void fn_8032A0BC(Bowling::PinPhysicsBody* pObj, f32 t) {
    nw4r::math::MTX34 mtx(
        pObj->basisX.x, pObj->basisY.x, pObj->basisZ.x, pObj->position.x,
        pObj->basisX.y, pObj->basisY.y, pObj->basisZ.y, pObj->position.y,
        pObj->basisX.z, pObj->basisY.z, pObj->basisZ.z, pObj->position.z);
    pObj->unkMtx_0x108 = mtx;

    fn_80328D98(pObj);

    f32 f4 = -pObj->field_0x16C + ((f32*)pObj->unkPtr_0x258)[0];
    for (int i = 0; i < 8; i++) {
        nw4r::math::VEC3 oldVec = pObj->pinVecs[i].vec1;

        pObj->pinVecs[i].vec1 = pObj->position + pObj->basisY * f4;

        f32 start = ((f32*)pObj->unkPtr_0x258)[i];
        f32 end = ((f32*)pObj->unkPtr_0x25C)[i];
        pObj->pinVecs[i].field_0x18 = t * (end - start) + start;

        pObj->pinVecs[i].vec2 = pObj->pinVecs[i].vec1 - oldVec;

        f4 += ((f32*)pObj->unkPtr_0x260)[i];
    }

    if (pObj->field_0x2B0 != 0) {
        pObj->field_0x2B0 -= 1;
        pObj->pinVecs[7].field_0x18 = 2.0f;
    }

    f32 limit = pObj->field_0x294 * pObj->field_0x294;

    f32 len = pObj->angularVelXY.x * pObj->angularVelXY.x +
              pObj->angularVelXY.y * pObj->angularVelXY.y;
    if (len > limit) {
        PSVECNormalize((Vec*)&pObj->angularVelXY, (Vec*)&pObj->angularVelXY);
        pObj->angularVelXY *= pObj->field_0x294;
    }

    len = pObj->angularVelYZ.x * pObj->angularVelYZ.x +
          pObj->angularVelYZ.y * pObj->angularVelYZ.y;
    if (len > limit) {
        PSVECNormalize((Vec*)&pObj->angularVelYZ, (Vec*)&pObj->angularVelYZ);
        pObj->angularVelYZ *= pObj->field_0x294;
    }

    len = pObj->angularVelZX.x * pObj->angularVelZX.x +
          pObj->angularVelZX.y * pObj->angularVelZX.y;
    if (len > limit) {
        PSVECNormalize((Vec*)&pObj->angularVelZX, (Vec*)&pObj->angularVelZX);
        pObj->angularVelZX *= pObj->field_0x294;
    }

    if (pObj->unkCounter_0x2AC != 0) {
        pObj->unkCounter_0x2AC++;
    }
}

/**
 * @brief Reads one entry of the table of this unit
 *
 * @param pObj Unknown object
 * @param index Index of the entry
 * @param pOut1 First vector of the entry
 * @param pOut2 Scalar of the entry
 * @param pOut3 Second vector of the entry
 */
extern "C" void fn_8032A3C0(Unk80329658* pObj, int index,
                            nw4r::math::VEC3* pOut1, f32* pOut2,
                            nw4r::math::VEC3* pOut3) {
    Unk8032A3C0* pEntry = &pObj->field_0x170[index];

    pOut1->x = pEntry->field_0x00.x;
    pOut1->y = pEntry->field_0x00.y;
    pOut1->z = pEntry->field_0x00.z;

    pOut3->x = pEntry->field_0x0C.x;
    pOut3->y = pEntry->field_0x0C.y;
    pOut3->z = pEntry->field_0x0C.z;

    *pOut2 = pEntry->field_0x18;
}

// fabricated: the vector reset is written out in a helper so the compiler
// keeps the vector constructor and copy assignment out of line.
static inline void ClearBodyVectors(Bowling::PinPhysicsBody* pObj) {
    pObj->position = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->linearVelocity = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->basisX = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->basisY = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->basisZ = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->angularVelXY = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->angularVelYZ = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->angularVelZX = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->minPositionDelta = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->maxPositionDelta = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->minVelocityDelta = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->maxVelocityDelta = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->minAngularDeltaXY = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->maxAngularDeltaXY = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->minAngularDeltaYZ = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->maxAngularDeltaYZ = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->minAngularDeltaZX = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->maxAngularDeltaZX = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->previousPosition = pObj->position;
}

/**
 * @brief Resets a pin body to its initial state
 *
 * @param pObj Pin body to reset
 */
extern "C" void fn_8032A404(Bowling::PinPhysicsBody* pObj) {
    ClearBodyVectors(pObj);

    memset(pObj->pinVecs, 0, sizeof(pObj->pinVecs));

    f32 y = pObj->field_0xFC.y + pObj->field_0x16C;
    f32 z;
    f32 x;
    x = pObj->field_0xFC.x;
    z = pObj->field_0xFC.z;

    pObj->position.x = x;
    pObj->position.z = z;
    pObj->position.y = y;

    pObj->basisX = nw4r::math::VEC3(1.0f, 0.0f, 0.0f);
    pObj->basisY = nw4r::math::VEC3(0.0f, 1.0f, 0.0f);
    pObj->basisZ = nw4r::math::VEC3(0.0f, 0.0f, 1.0f);

    pObj->unkMtx_0x108 = nw4r::math::MTX34(1.0f, 0.0f, 0.0f, x,
                                          0.0f, 1.0f, 0.0f, y,
                                          0.0f, 0.0f, 1.0f, z);

    pObj->unkFlag_0x250 = 0;
    pObj->field_0x264 = 0;
    pObj->flag_0x268 = 0;
    pObj->flag_0x269 = 0;
    pObj->hitPinBits[0] = 0;
    pObj->hitPinBits[1] = 0;
    pObj->hitPinBits[2] = 0;
    pObj->hitPinBits[3] = 0;
    pObj->flag_0x26A = 0;
    pObj->field_0x27C = 0.0f;
    pObj->field_0x280 = 0.0f;
    pObj->flag_0x290 = 0;
    pObj->mode_0x28C = 0;
    pObj->flag_0x29C = 0;
    pObj->unkCounter_0x2A4 = 0;
    pObj->field_0x2A8 = 0;
    pObj->unkCounter_0x2AC = 0;
    pObj->field_0x2B0 = 0;
}

/**
 * @brief Forwards a call of the object held at offset 0x298
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8032A0A0(Bowling::PinPhysicsBody* pObj) {
    pObj->unkPtr_0x298->set3DPosition(pObj->position);
}

/**
 * @brief Updates the state flags of this object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80329F18(Unk80329658* pObj) {
    if (pObj->field_0x04.y < (-0.2f) &&
        pObj->field_0x04.z < (-193.1f)) {
        pObj->field_0x2A8 = 1;
        return;
    }

    f32 scale = 1.0f;

    if (pObj->field_0x6C < 0.5f) {
        scale = 2.0f;
    }

    f32 limit1;
    f32 limit2;

    if (pObj->field_0x250 != 0) {
        limit1 = 0.7f * (pObj->field_0x27C * scale);
        limit2 = 0.7f * (pObj->field_0x280 * scale);
    } else {
        limit1 = 0.2f * pObj->field_0x284;
        limit2 = lbl_804C60D8 * pObj->field_0x288;
    }

    nw4r::math::VEC3 dist;
    nw4r::math::VEC3Sub(&dist, &pObj->field_0x04, &pObj->field_0x1C);

    if (nw4r::math::VEC3Len(&dist) > limit1) {
        pObj->field_0x2A4 = 0;
        pObj->field_0x2A8 = 0;
        return;
    }

    if (nw4r::math::VEC3Len(&pObj->field_0x80) > limit2 ||
        nw4r::math::VEC3Len(&pObj->field_0x8C) > limit2 ||
        nw4r::math::VEC3Len(&pObj->field_0x98) > limit2) {
        pObj->field_0x2A4 = 0;
        pObj->field_0x2A8 = 0;
        return;
    }

    if (++pObj->field_0x2A4 > 0x14 || pObj->field_0x250 != 0) {
        pObj->field_0x2A8 = 1;
    } else {
        pObj->field_0x2A8 = 0;
    }
}

/**
 * @brief Resets the transform of this physics body
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80329E04(Bowling::PinPhysicsBody* pObj) {
    nw4r::math::VEC3 basisX;
    nw4r::math::VEC3 basisY;
    nw4r::math::VEC3 basisZ;

    basisX.x = 1.0f;
    basisX.y = 0.0f;
    basisX.z = 0.0f;
    pObj->basisX = basisX;

    basisY.x = 0.0f;
    basisY.y = 1.0f;
    basisY.z = 0.0f;
    pObj->basisY = basisY;

    basisZ.x = 0.0f;
    basisZ.y = 0.0f;
    basisZ.z = 1.0f;
    pObj->basisZ = basisZ;

    f32 posY = pObj->field_0xFC.y + pObj->field_0x16C;
    f32 posX = pObj->position.x;
    f32 posZ = pObj->position.z;
    pObj->position.y = posY;

    nw4r::math::MTX34 mtx;
    mtx._00 = basisX.x;
    mtx._01 = basisX.y;
    mtx._02 = basisX.z;
    mtx._03 = posX;
    mtx._10 = basisY.x;
    mtx._11 = basisY.y;
    mtx._12 = basisY.z;
    mtx._13 = posY;
    mtx._20 = basisZ.x;
    mtx._21 = basisZ.y;
    mtx._22 = basisZ.z;
    mtx._23 = posZ;
    pObj->unkMtx_0x108 = mtx;
}
