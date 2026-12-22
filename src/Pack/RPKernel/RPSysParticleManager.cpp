#include <Pack/RPKernel.h>

/**
 * @brief Constructor
 */
RPSysParticleManager::RPSysParticleManager() : mModifyFlags(0) {
    Reset();
}

/**
 * @brief Destructor
 */
RPSysParticleManager::~RPSysParticleManager() {}

/**
 * @brief Prepares this particle manager for creation
 *
 * @param pParent Parent emitter
 * @param pResource Emitter resource data
 * @return Success
 */
bool RPSysParticleManager::Initialize(nw4r::ef::Emitter* pParent,
                                      nw4r::ef::EmitterResource* pResource) {
    bool success = nw4r::ef::ParticleManager::Initialize(pParent, pResource);

    Reset();
    return success;
}

/**
 * @brief Updates the particles' state and applies any modifiers
 */
void RPSysParticleManager::Calc() {
    nw4r::ef::ParticleManager::Calc();

    if (mModifyFlags == 0) {
        return;
    }

    nw4r::ef::Particle* pPrev = NULL;

    RP_NW4R_LIST_FOREACH (nw4r::ef::Particle, it,
                          GetParticleList()->mActiveList) {
        u32 lifeStatus = it->GetLifeStatus();

        if (it->mTick != 1) {
            continue;
        }

        if (lifeStatus - nw4r::ef::ReferencedObject::NW4R_EF_LS_ACTIVE <= 1) {
            if (mModifyFlags & EFlag_ModifyLife) {
                it->mLife = mModifyLife;
            }

            nw4r::ef::ParticleParameter* pParameter = it->GetParticleParameter();
            if (pParameter == NULL) {
                continue;
            }

            if (mModifyFlags & EFlag_ModifySize) {
                pParameter->mSize = mModifySize;
            }

            if (mModifyFlags & EFlag_ModifyRotate) {
                pParameter->mRotate = mModifyRotate;
            }

            pPrev = it;
        }
    }
}

/**
 * @brief Sets the life of all active particles
 *
 * @param life New life
 */
void RPSysParticleManager::SetParticleLife(u16 life) {
    mModifyFlags |= EFlag_ModifyLife;
    mModifyLife = life;
}

/**
 * @brief Sets the size of all active particles
 *
 * @param rSize New size
 */
// TODO(fork): 50% scheduling: the first mismatch is at +0x4, where the target stores the flag
// word before its float loads and ours hoists the loads above the flag store; the reference
// keeps that order with a scheduling pragma, which the gate refuses.
void RPSysParticleManager::SetParticleSize(const nw4r::math::VEC2& rSize) {
    mModifyFlags |= EFlag_ModifySize;
    f32 y = rSize.y;
    mModifySize.x = rSize.x;
    mModifySize.y = y;
}

/**
 * @brief Sets the rotation of all active particles
 *
 * @param rRotate New rotation
 */
void RPSysParticleManager::SetParticleRotate(const nw4r::math::VEC3& rRotate) {
    mModifyFlags |= EFlag_ModifyRotate;
    mModifyRotate = rRotate;
}

/**
 * @brief Resets all particle modifiers
 */
void RPSysParticleManager::Reset() {
    mModifyFlags = 0;

    mModifyLife = 0;

    mModifySize.x = 1.0f;
    mModifySize.y = 1.0f;

    mModifyRotate.x = 0.0f;
    mModifyRotate.y = 0.0f;
    mModifyRotate.z = 0.0f;
}
