#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>
#include <Pack/RPUtility/RPUtlRandom.h>

namespace Bowling {

/**
 * @brief Calculates the throw velocity of an NPC
 *
 * @param[out] pVelocity Output velocity
 * @param pNpcManager NPC manager of the lane
 * @param pPosition Position the throw is aimed from
 * @param pPinStatus Status of the pins on the lane
 */
void CalculateNpcThrowVelocity(nw4r::math::VEC3* pVelocity,
                               const RPBowNpcManager* pNpcManager,
                               const nw4r::math::VEC3* pPosition,
                               const PinStatus* pPinStatus) {
    int pinIdx = 0;
    for (int i = 9; i >= 0; i--) {
        if (pPinStatus->pinBits[i / 30] & (1 << (i % 30))) {
            pinIdx = i;
        }
    }

    nw4r::math::MTX34 mtxA;
    nw4r::math::MTX34 mtxB;
    nw4r::math::MTX34 mtxC;

    nw4r::math::MTX34 identA;
    nw4r::math::MTX34 identB;
    nw4r::math::MTX34 identC;

    if (pinIdx >= pNpcManager->mpLaneContext->pinCount) {
        PSMTXIdentity(identA);
        mtxA = identA;
    } else {
        PinPhysicsBody* pPin =
            pNpcManager->mpLaneContext->pPinManager->pPinBodies[pinIdx];

        mtxA.m[0][0] = pPin->basisX.x;
        mtxA.m[0][1] = pPin->basisY.x;
        mtxA.m[0][2] = pPin->basisZ.x;
        mtxA.m[0][3] = pPin->position.x;
        mtxA.m[1][0] = pPin->basisX.y;
        mtxA.m[1][1] = pPin->basisY.y;
        mtxA.m[1][2] = pPin->basisZ.y;
        mtxA.m[1][3] = pPin->position.y;
        mtxA.m[2][0] = pPin->basisX.z;
        mtxA.m[2][1] = pPin->basisY.z;
        mtxA.m[2][2] = pPin->basisZ.z;
        mtxA.m[2][3] = pPin->position.z;
    }

    if (pinIdx >= pNpcManager->mpLaneContext->pinCount) {
        PSMTXIdentity(identB);
        mtxB = identB;
    } else {
        PinPhysicsBody* pPin =
            pNpcManager->mpLaneContext->pPinManager->pPinBodies[pinIdx];

        mtxB.m[0][0] = pPin->basisX.x;
        mtxB.m[0][1] = pPin->basisY.x;
        mtxB.m[0][2] = pPin->basisZ.x;
        mtxB.m[0][3] = pPin->position.x;
        mtxB.m[1][0] = pPin->basisX.y;
        mtxB.m[1][1] = pPin->basisY.y;
        mtxB.m[1][2] = pPin->basisZ.y;
        mtxB.m[1][3] = pPin->position.y;
        mtxB.m[2][0] = pPin->basisX.z;
        mtxB.m[2][1] = pPin->basisY.z;
        mtxB.m[2][2] = pPin->basisZ.z;
        mtxB.m[2][3] = pPin->position.z;
    }

    if (pinIdx >= pNpcManager->mpLaneContext->pinCount) {
        PSMTXIdentity(identC);
        mtxC = identC;
    } else {
        PinPhysicsBody* pPin =
            pNpcManager->mpLaneContext->pPinManager->pPinBodies[pinIdx];

        mtxC.m[0][0] = pPin->basisX.x;
        mtxC.m[0][1] = pPin->basisY.x;
        mtxC.m[0][2] = pPin->basisZ.x;
        mtxC.m[0][3] = pPin->position.x;
        mtxC.m[1][0] = pPin->basisX.y;
        mtxC.m[1][1] = pPin->basisY.y;
        mtxC.m[1][2] = pPin->basisZ.y;
        mtxC.m[1][3] = pPin->position.y;
        mtxC.m[2][0] = pPin->basisX.z;
        mtxC.m[2][1] = pPin->basisY.z;
        mtxC.m[2][2] = pPin->basisZ.z;
        mtxC.m[2][3] = pPin->position.z;
    }

    nw4r::math::VEC3 dir;
    dir.x = mtxA.m[0][3] - pPosition->x;
    dir.y = mtxB.m[1][3] - pPosition->y;
    dir.y = 0.0f;
    dir.z = mtxC.m[2][3] - pPosition->z;
    PSVECNormalize((Vec*)&dir, (Vec*)&dir);

    nw4r::math::VEC3 up(0.0f, 1.0f, 0.0f);
    nw4r::math::VEC3 cross;
    PSVECCrossProduct((Vec*)&dir, (Vec*)&up, (Vec*)&cross);

    nw4r::math::MTX34 rotMtx;
    rotMtx.m[0][0] = cross.x;
    rotMtx.m[0][1] = up.x;
    rotMtx.m[0][2] = dir.x;
    rotMtx.m[0][3] = 0.0f;
    rotMtx.m[1][0] = cross.y;
    rotMtx.m[1][1] = up.y;
    rotMtx.m[1][2] = dir.y;
    rotMtx.m[1][3] = 0.0f;
    rotMtx.m[2][0] = cross.z;
    rotMtx.m[2][1] = up.z;
    rotMtx.m[2][2] = dir.z;
    rotMtx.m[2][3] = 0.0f;

    f32 speed = 0.05f;
    if (pPinStatus->GetStandingPinCount() == 10) {
        speed = 0.06f;
    }
    if (pPinStatus->GetStandingPinCount() == 1) {
        speed = 0.08f;
    }

    f32 rnd1 = RPUtlRandom::getF32();
    f32 rnd2 = RPUtlRandom::getF32();
    f32 rnd3 = RPUtlRandom::getF32();

    nw4r::math::VEC3 vel;
    vel.x = speed * (1.0f - 2.0f * rnd3);
    vel.y = 0.5f * rnd2 + 1.130258f;
    vel.z = 3.0f * rnd1 + 5.029318f;

    VEC3TransformNormal(pVelocity, &rotMtx, &vel);
}

} // namespace Bowling
