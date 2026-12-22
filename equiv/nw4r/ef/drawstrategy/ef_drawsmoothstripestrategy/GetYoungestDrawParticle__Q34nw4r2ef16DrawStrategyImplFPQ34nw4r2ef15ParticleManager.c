// Behaviour-equivalent tier: DrawStrategyImpl::GetYoungestDrawParticle, the out-of-line
// copy of the inline in ef_drawstrategyimpl.h. That inline is protected, so the walk is
// written here against the public members it uses: the activity list's tail, then the
// previous entry (Elder) while the particle it finds is not active.
#include <nw4r/ef/drawstrategy/ef_drawstrategyimpl.h>

using namespace nw4r;

namespace {

ef::Particle* ElderOf(ef::ParticleManager* pManager, ef::Particle* pParticle) {
    return static_cast<ef::Particle*>(
        NW4R_UT_LIST_GET_LINK(pManager->mActivityList.mActiveList, pParticle)
            ->prevObject);
}

} // namespace

extern "C" ef::Particle*
GetYoungestDrawParticle__Q34nw4r2ef16DrawStrategyImplFPQ34nw4r2ef15ParticleManager(
    ef::ParticleManager* pManager) {
    ef::Particle* pIt =
        static_cast<ef::Particle*>(pManager->mActivityList.mActiveList.tailObject);

    while (pIt != NULL &&
           pIt->GetLifeStatus() != ef::ReferencedObject::NW4R_EF_LS_ACTIVE) {
        pIt = ElderOf(pManager, pIt);
    }

    return pIt;
}
