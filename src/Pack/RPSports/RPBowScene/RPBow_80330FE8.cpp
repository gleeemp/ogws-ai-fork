#include <Pack/RPSports/RPBowScene/bowling.h>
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
// TODO(fork): 98.84% registers. Everything structural agrees: the frame, the saved set, the three
// inlined GetPinWorldMatrix copies, the rotation matrix through MTX34's twelve-argument constructor,
// both standing-pin counts, the three draws and their order. 12 of the 16 differing instructions are
// the float numbering of the draw block (retail puts the three constants in f9/f10/f11 and the second
// draw's remainder in f8): dropping the named fRnd local from RPUtlRandom::getRandF32 closes them, but
// that form loses seven matched functions in five other units, so the shared inline stays as it is and
// this is the allocator's wall. The other 4 are one half-vector load that the direction subtract
// schedules above the pair store.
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

    nw4r::math::VEC3 pinPos(
        pNpcManager->mpLaneContext->GetPinWorldMatrix(pinIdx).m[0][3],
        pNpcManager->mpLaneContext->GetPinWorldMatrix(pinIdx).m[1][3],
        pNpcManager->mpLaneContext->GetPinWorldMatrix(pinIdx).m[2][3]);

    nw4r::math::VEC3 dir;
    nw4r::math::VEC3Sub(&dir, &pinPos, pPosition);
    dir.y = 0.0f;
    PSVECNormalize((Vec*)&dir, (Vec*)&dir);

    nw4r::math::VEC3 up(0.0f, 1.0f, 0.0f);
    nw4r::math::VEC3 cross;
    PSVECCrossProduct((Vec*)&dir, (Vec*)&up, (Vec*)&cross);

    nw4r::math::MTX34 rotMtx(cross.x, up.x, dir.x, 0.0f,
                             cross.y, up.y, dir.y, 0.0f,
                             cross.z, up.z, dir.z, 0.0f);

    f32 speed = 0.05f;
    if (pPinStatus->GetStandingPinCount() == 10) {
        speed = 0.06f;
    }
    if (pPinStatus->GetStandingPinCount() == 1) {
        speed = 0.08f;
    }

    nw4r::math::VEC3 vel;
    vel.z = 3.0f * RPUtlRandom::getF32() + 5.029318f;
    vel.y = 0.5f * RPUtlRandom::getF32() + 1.130258f;
    vel.x = speed * (2.0f * RPUtlRandom::getF32() - 1.0f);

    VEC3TransformNormal(pVelocity, &rotMtx, &vel);
}

} // namespace Bowling
