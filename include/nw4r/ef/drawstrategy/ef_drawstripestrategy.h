#ifndef NW4R_EF_DRAW_STRIPE_STRATEGY_H
#define NW4R_EF_DRAW_STRIPE_STRATEGY_H
#include <nw4r/types_nw4r.h>

#include <nw4r/ef/drawstrategy/ef_drawstrategyimpl.h>

namespace nw4r {
namespace ef {

class DrawStripeStrategy : public DrawStrategyImpl {
public:
    struct Trigonometric {
        f32 mSin; // at 0x0
        f32 mCos; // at 0x4
    };

    struct AheadContextStripe : public AheadContext {
        math::VEC3 mEmitterAxisX;      // at 0xBC
        math::VEC3 mScreenAxisZ;       // at 0xC8
        Trigonometric* mTrigonometric; // at 0xD4
    };

public:
    DrawStripeStrategy();

    virtual void Draw(const DrawInfo& rInfo,
                      ParticleManager* pManager); // at 0xC

    virtual CalcAheadFunc
    GetCalcAheadFunc(ParticleManager* pManager); // at 0x18

    int GetStripeTexmapType(const EmitterDrawSetting& rSetting) const;
    math::VEC3 GetInitialPrevAxis(const EmitterDrawSetting& rSetting,
                                  const AheadContextStripe& rContext);

    void DrawStripe(AheadContextStripe* pContext, int i,
                    const math::VEC3& rAxisX, const math::VEC3& rAxisY);
    void DrawStripeTube(AheadContextStripe* pContext, int i);
    void DrawStripeTube_ConnectNone(AheadContextStripe* pContext, int i);
    void DrawStripeTube_ConnectRing(AheadContextStripe* pContext, int i);
    void DrawStripeTube_ConnectEmitter(AheadContextStripe* pContext, int i);

    static void CalcAhead_Particle_Stripe(math::VEC3* pAxisY,
                                          AheadContextStripe* pContext,
                                          Particle* pParticle);
    static void CalcAhead_ParticleBoth_Stripe(math::VEC3* pAxisY,
                                              AheadContextStripe* pContext,
                                              Particle* pParticle);
    static void CalcAhead_ParticleBoth_Ring(math::VEC3* pAxisY,
                                            AheadContextStripe* pContext,
                                            Particle* pParticle);
    static void CalcAhead_ParticleBoth_Origin(math::VEC3* pAxisY,
                                              AheadContextStripe* pContext,
                                              Particle* pParticle);
};

} // namespace ef
} // namespace nw4r

#endif
