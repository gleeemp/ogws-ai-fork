#include <nw4r/ef.h>

namespace nw4r {
namespace ef {

extern "C" void GXEnd() {}

DrawStripeStrategy::DrawStripeStrategy() {}

int DrawStripeStrategy::GetStripeTexmapType(
    const EmitterDrawSetting& rSetting) const {
    return rSetting.typeOption2 & 0xC0;
}

math::VEC3
DrawStripeStrategy::GetInitialPrevAxis(
    const EmitterDrawSetting& rSetting,
    const AheadContextStripe& rContext) {
    math::VEC3 axis;

    switch (rSetting.typeOption2 & 0x38) {
    case 0x08: {
        math::VEC3TransformNormal(&axis, &rContext.mCommon.mEmitterMtx,
                                  &mXUnitVec);
        math::VEC3TransformNormal(&axis,
                                  &rContext.mCommon.mParticleManagerMtxInv,
                                  &axis);
        break;
    }

    case 0:
    default: {
        axis = rContext.mCommon.mEmitterAxisY;
        return axis;
    }

    case 0x10: {
        math::VEC3TransformNormal(&axis, &rContext.mCommon.mEmitterMtx,
                                  &mZUnitVec);
        math::VEC3TransformNormal(&axis,
                                  &rContext.mCommon.mParticleManagerMtxInv,
                                  &axis);
        break;
    }

    case 0x18: {
        math::VEC3 vec(1.0f, 1.0f, 1.0f);
        math::VEC3TransformNormal(&axis, &rContext.mCommon.mEmitterMtx, &vec);
        math::VEC3TransformNormal(&axis,
                                  &rContext.mCommon.mParticleManagerMtxInv,
                                  &axis);
        break;
    }
    }

    if (!Normalize(&axis)) {
        axis = rContext.mCommon.mEmitterAxisY;
    }

    return axis;
}

int DrawStrategyImpl::GetNumDrawParticle(ParticleManager* pManager) {
    return pManager->mActivityList.mNumActive;
}

DrawStrategyImpl::CalcAheadFunc
DrawStripeStrategy::GetCalcAheadFunc(ParticleManager* pManager) {

    const EmitterDrawSetting& rSetting =
        *pManager->mResource->GetEmitterDrawSetting();

    switch (rSetting.typeDir) {
    case 0: { // AHEAD_BB_SPEED
        return CalcAhead_Speed;
    }

    case 1: { // AHEAD_BB_EMITTER_CENTER
        return CalcAhead_EmitterCenter;
    }

    case 2: { // AHEAD_BB_EMITTER_DESIGN
        return CalcAhead_EmitterDesign;
    }

    case 3: { // AHEAD_BB_PARTICLE
        return reinterpret_cast<CalcAheadFunc>(CalcAhead_Particle_Stripe);
    }

    case EmitterDrawSetting::AHEAD_CMN_NODESIGN: {
        return CalcAhead_NoDesign;
    }

    case 6: { // AHEAD_BB_PARTICLE_BOTH
        switch (rSetting.typeOption2 & 7) {
        case 1: {
            return reinterpret_cast<CalcAheadFunc>(CalcAhead_ParticleBoth_Ring);
        }

        case 2: {
            return reinterpret_cast<CalcAheadFunc>(CalcAhead_ParticleBoth_Origin);
        }

        default: {
            return reinterpret_cast<CalcAheadFunc>(CalcAhead_ParticleBoth_Stripe);
        }
        }
    }

    default: {
        return CalcAhead_Speed;
    }
    }
}

void DrawStripeStrategy::CalcAhead_Particle_Stripe(
    math::VEC3* pAxisY, AheadContextStripe* pContext, Particle* pParticle) {

    Particle* pYounger = GetYoungerDrawParticle(
        pContext->mCommon.mParticleManager, pParticle);

    if (pYounger != NULL) {
        math::VEC3Sub(pAxisY, &pParticle->mParameter.mPosition,
                      &pYounger->mParameter.mPosition);
    } else {
        math::VEC3Sub(pAxisY, &pParticle->mParameter.mPosition,
                      &pContext->mCommon.mEmitterCenter);
    }

    if (!Normalize(pAxisY)) {
        *pAxisY = pContext->mCommon.mEmitterAxisY;
    }
}

void DrawStripeStrategy::CalcAhead_ParticleBoth_Stripe(
    math::VEC3* pAxisY, AheadContextStripe* pContext, Particle* pParticle) {

    Particle* pElder =
        GetElderDrawParticle(pContext->mCommon.mParticleManager, pParticle);

    Particle* pYounger = GetYoungerDrawParticle(
        pContext->mCommon.mParticleManager, pParticle);

    math::VEC3 elderPos(0.0f, 0.0f, 0.0f);

    if (pElder != NULL) {
        math::VEC3Sub(&elderPos, &pElder->mParameter.mPosition,
                      &pParticle->mParameter.mPosition);

        if (!Normalize(&elderPos)) {
            elderPos = math::VEC3(0.0f, 0.0f, 0.0f);
        }
    }

    math::VEC3 youngerPos(0.0f, 0.0f, 0.0f);

    if (pYounger != NULL) {
        math::VEC3Sub(&youngerPos, &pYounger->mParameter.mPosition,
                      &pParticle->mParameter.mPosition);

        if (!Normalize(&youngerPos)) {
            youngerPos = math::VEC3(0.0f, 0.0f, 0.0f);
        }
    }

    math::VEC3Sub(pAxisY, &elderPos, &youngerPos);

    if (!Normalize(pAxisY)) {
        *pAxisY = pContext->mCommon.mEmitterAxisY;
    }
}

void DrawStripeStrategy::CalcAhead_ParticleBoth_Ring(
    math::VEC3* pAxisY, AheadContextStripe* pContext, Particle* pParticle) {

    Particle* pElder = GetElderDrawParticle(pContext->mCommon.mParticleManager,
                                           pParticle);
    if (pElder == NULL) {
        pElder = GetYoungestDrawParticle(pContext->mCommon.mParticleManager);
    }

    Particle* pYounger = GetYoungerDrawParticle(
        pContext->mCommon.mParticleManager, pParticle);
    if (pYounger == NULL) {
        pYounger = GetOldestDrawParticle(pContext->mCommon.mParticleManager);
    }

    math::VEC3 elderPos;
    math::VEC3Sub(&elderPos, &pElder->mParameter.mPosition,
                  &pParticle->mParameter.mPosition);
    if (!Normalize(&elderPos)) {
        elderPos = math::VEC3(0.0f, 0.0f, 0.0f);
    }

    math::VEC3 youngerPos;
    math::VEC3Sub(&youngerPos, &pYounger->mParameter.mPosition,
                  &pParticle->mParameter.mPosition);
    if (!Normalize(&youngerPos)) {
        youngerPos = math::VEC3(0.0f, 0.0f, 0.0f);
    }

    math::VEC3Sub(pAxisY, &elderPos, &youngerPos);
    if (!Normalize(pAxisY)) {
        *pAxisY = pContext->mCommon.mEmitterAxisY;
    }
}

void DrawStripeStrategy::CalcAhead_ParticleBoth_Origin(
    math::VEC3* pAxisY, AheadContextStripe* pContext, Particle* pParticle) {

    Particle* pElder = GetElderDrawParticle(pContext->mCommon.mParticleManager,
                                           pParticle);
    Particle* pYounger = GetYoungerDrawParticle(
        pContext->mCommon.mParticleManager, pParticle);

    math::VEC3 elderPos(0.0f, 0.0f, 0.0f);
    if (pElder != NULL) {
        math::VEC3Sub(&elderPos, &pElder->mParameter.mPosition,
                      &pParticle->mParameter.mPosition);
        Normalize(&elderPos);
    }

    math::VEC3 youngerPos;
    if (pYounger != NULL) {
        math::VEC3Sub(&youngerPos, &pYounger->mParameter.mPosition,
                      &pParticle->mParameter.mPosition);
    } else {
        math::VEC3Sub(&youngerPos, &pContext->mCommon.mEmitterCenter,
                      &pParticle->mParameter.mPosition);
    }
    Normalize(&youngerPos);

    math::VEC3Sub(pAxisY, &elderPos, &youngerPos);
    if (!Normalize(pAxisY)) {
        *pAxisY = pContext->mCommon.mEmitterAxisY;
    }
}

// TODO(fork): 99.57% registers: every instruction matches; retail keeps the
// count in r25 and the loop pointer in r24, we get the opposite pair.
void DrawStripeStrategy::DrawStripeTube(AheadContextStripe* pContext, int i) {
    const EmitterDrawSetting& rSetting =
        *pContext->mCommon.mParticleManager->mResource->GetEmitterDrawSetting();

    int count = rSetting.typeOption0;
    if (count < 3) {
        return;
    }

    Trigonometric* pTrig =
        (Trigonometric*)__alloca((count + 1) * sizeof(Trigonometric));
    Trigonometric* trig = pTrig;
    if (trig == NULL) {
        return;
    }

    f32 step = 360.0f / count;
    trig[0].mCos = 1.0f;
    trig[0].mSin = 0.0f;

    for (int j = 1; j < count; j++) {
        math::SinCosFIdx(&trig[j].mSin, &trig[j].mCos,
                         0.7111111f * (step * j));
    }

    trig[count].mCos = 1.0f;
    trig[count].mSin = 0.0f;

    pContext->mTrigonometric = trig;

    switch (rSetting.typeOption2 & 7) {
    case 0:
    default: {
        GXSetCullMode(GX_CULL_FRONT);
        DrawStripeTube_ConnectNone(pContext, i);
        GXSetCullMode(GX_CULL_BACK);
        DrawStripeTube_ConnectNone(pContext, i);
        break;
    }

    case 1: {
        GXSetCullMode(GX_CULL_FRONT);
        DrawStripeTube_ConnectRing(pContext, i);
        GXSetCullMode(GX_CULL_BACK);
        DrawStripeTube_ConnectRing(pContext, i);
        break;
    }

    case 2: {
        GXSetCullMode(GX_CULL_FRONT);
        DrawStripeTube_ConnectEmitter(pContext, i);
        GXSetCullMode(GX_CULL_BACK);
        DrawStripeTube_ConnectEmitter(pContext, i);
        break;
    }
    }
}

} // namespace ef
} // namespace nw4r
