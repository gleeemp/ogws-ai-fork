#include <Pack/RPSports/RPBowScene/bowling.h>

#include <nw4r/math.h>

#include <string.h>

/**
 * @brief Object cleared by fn_80329184
 */
struct Unk80329184 {
    u8 pad_00[0x4];
    nw4r::math::VEC3 field_0x04;  // offset 0x04
    nw4r::math::VEC3 field_0x10;  // offset 0x10
    nw4r::math::VEC3 field_0x1C;  // offset 0x1C
    nw4r::math::VEC3 field_0x28;  // offset 0x28
    nw4r::math::VEC3 field_0x34;  // offset 0x34
    nw4r::math::VEC3 field_0x40;  // offset 0x40
    nw4r::math::VEC3 field_0x4C;  // offset 0x4C
    u8 pad_58[0x4];
    nw4r::math::VEC3 field_0x5C;  // offset 0x5C
    nw4r::math::VEC3 field_0x68;  // offset 0x68
    nw4r::math::VEC3 field_0x74;  // offset 0x74
    nw4r::math::VEC3 field_0x80;  // offset 0x80
    nw4r::math::VEC3 field_0x8C;  // offset 0x8C
    nw4r::math::VEC3 field_0x98;  // offset 0x98
    nw4r::math::VEC3 field_0xA4;  // offset 0xA4
    nw4r::math::VEC3 field_0xB0;  // offset 0xB0
    nw4r::math::VEC3 field_0xBC;  // offset 0xBC
    nw4r::math::VEC3 field_0xC8;  // offset 0xC8
    nw4r::math::VEC3 field_0xD4;  // offset 0xD4
    nw4r::math::VEC3 field_0xE0;  // offset 0xE0
};

/**
 * @brief Clears the vector fields of the object
 *
 * @param pObj Object to clear
 */
extern "C" void fn_80329184(Unk80329184* pObj) {
    pObj->field_0x04 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x10 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x5C = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x68 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x74 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x80 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x8C = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x98 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x28 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x34 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x40 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x4C = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0xA4 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0xB0 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0xBC = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0xC8 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0xD4 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0xE0 = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    pObj->field_0x1C = pObj->field_0x04;
}

/**
 * @brief Axis-aligned bounding box of a bowling scene object
 */
struct RPBowBounds {
    u8 pad_0x00[0x28];             // at 0x0
    nw4r::math::VEC3 mMin_0x28;    // at 0x28
    nw4r::math::VEC3 mMax_0x34;    // at 0x34
    nw4r::math::VEC3 mMin_0x40;    // at 0x40
    nw4r::math::VEC3 mMax_0x4C;    // at 0x4C
};

/**
 * @brief Grows the second bounding box of an object by a point
 *
 * @param pBounds Bounds to grow
 * @param pPoint Point to include
 */
extern "C" void fn_8032889C(RPBowBounds* pBounds,
                            const nw4r::math::VEC3* pPoint) {
    if (pPoint->x < pBounds->mMin_0x40.x) {
        pBounds->mMin_0x40.x = pPoint->x;
    } else if (pPoint->x > pBounds->mMax_0x4C.x) {
        pBounds->mMax_0x4C.x = pPoint->x;
    }

    if (pPoint->y < pBounds->mMin_0x40.y) {
        pBounds->mMin_0x40.y = pPoint->y;
    } else if (pPoint->y > pBounds->mMax_0x4C.y) {
        pBounds->mMax_0x4C.y = pPoint->y;
    }

    if (pPoint->z < pBounds->mMin_0x40.z) {
        pBounds->mMin_0x40.z = pPoint->z;
        return;
    }

    if (pPoint->z > pBounds->mMax_0x4C.z) {
        pBounds->mMax_0x4C.z = pPoint->z;
    }
}

/**
 * @brief Grows the first bounding box of an object by a point
 *
 * @param pBounds Bounds to grow
 * @param pPoint Point to include
 */
extern "C" void fn_80328918(RPBowBounds* pBounds,
                            const nw4r::math::VEC3* pPoint) {
    if (pPoint->x < pBounds->mMin_0x28.x) {
        pBounds->mMin_0x28.x = pPoint->x;
    } else if (pPoint->x > pBounds->mMax_0x34.x) {
        pBounds->mMax_0x34.x = pPoint->x;
    }

    if (pPoint->y < pBounds->mMin_0x28.y) {
        pBounds->mMin_0x28.y = pPoint->y;
    } else if (pPoint->y > pBounds->mMax_0x34.y) {
        pBounds->mMax_0x34.y = pPoint->y;
    }

    if (pPoint->z < pBounds->mMin_0x28.z) {
        pBounds->mMin_0x28.z = pPoint->z;
        return;
    }

    if (pPoint->z > pBounds->mMax_0x34.z) {
        pBounds->mMax_0x34.z = pPoint->z;
    }
}

/**
 * @brief The part of a bowling physics body cleared by fn_80329088
 */
struct Unk80329088Motion {
    nw4r::math::VEC3 position;           // at 0x00
    nw4r::math::VEC3 linearVelocity;     // at 0x0C
    nw4r::math::VEC3 previousPosition;   // at 0x18
    nw4r::math::VEC3 minPositionDelta;   // at 0x24
    nw4r::math::VEC3 maxPositionDelta;   // at 0x30
    nw4r::math::VEC3 minVelocityDelta;   // at 0x3C
    nw4r::math::VEC3 maxVelocityDelta;   // at 0x48
    f32 linearDamping;                   // at 0x54
    nw4r::math::VEC3 basisX;             // at 0x58
    nw4r::math::VEC3 basisY;             // at 0x64
    nw4r::math::VEC3 basisZ;             // at 0x70
    nw4r::math::VEC3 angularVelXY;       // at 0x7C
    nw4r::math::VEC3 angularVelYZ;       // at 0x88
    nw4r::math::VEC3 angularVelZX;       // at 0x94
    nw4r::math::VEC3 minAngularDeltaXY;  // at 0xA0
    nw4r::math::VEC3 maxAngularDeltaXY;  // at 0xAC
    nw4r::math::VEC3 minAngularDeltaYZ;  // at 0xB8
    nw4r::math::VEC3 maxAngularDeltaYZ;  // at 0xC4
    nw4r::math::VEC3 minAngularDeltaZX;  // at 0xD0
    nw4r::math::VEC3 maxAngularDeltaZX;  // at 0xDC
    f32 angularDamping;                  // at 0xE8
    f32 angularResponseScale;            // at 0xEC
    f32 interactionRadius;               // at 0xF0
};

/**
 * @brief A bowling physics body
 */
struct Unk80329088 {
    void* vtable;                 // at 0x00
    Unk80329088Motion motion;     // at 0x04
    u8 flags;                     // at 0xF8
};

/**
 * @brief Resets a bowling physics body
 *
 * @param pBody Body to reset
 * @param interactionRadius Interaction radius
 * @param angularResponseScale Angular response scale
 * @param linearDamping Linear damping
 * @param angularDamping Angular damping
 */
extern "C" void fn_80329088(Unk80329088* pBody, f32 interactionRadius, f32 angularResponseScale,
                            f32 linearDamping, f32 angularDamping) {
    Unk80329088Motion* pMotion = &pBody->motion;

    memset(pMotion, 0, sizeof(Unk80329088Motion));

    pMotion->linearDamping = linearDamping;
    pMotion->angularDamping = angularDamping;
    pMotion->interactionRadius = interactionRadius;
    pMotion->angularResponseScale = angularResponseScale;

    pMotion->basisX = nw4r::math::VEC3(1.0f, 0.0f, 0.0f);
    pMotion->basisY = nw4r::math::VEC3(0.0f, 1.0f, 0.0f);
    pMotion->basisZ = nw4r::math::VEC3(0.0f, 0.0f, 1.0f);

    pBody->flags = 0;
}
