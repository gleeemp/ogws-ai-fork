#include <Pack/types_pack.h>

#include <new>

#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802178E0.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80225530.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022B7D4.h>

// Extern Functions
extern "C" void fn_80218F9C(Unk803C3998* pObj);
extern "C" void* fn_801BE444(void* pObj);

// Extern Data
extern "C" f32 lbl_804C26FC;

/**
 * @brief One of the four ramps the scene advances, at 0xD4 of Unk803C4230
 *
 * TODO(fork): placeholder name; this constructor gives each of the four
 * entries the same three values (zero value, zero limit, a zero rate), which
 * no other member of the scene object receives.
 */
struct UnkTnsGaitStep {
    UnkTnsGaitStep();

    f32 mValue; // at 0x0
    f32 mLimit; // at 0x4
    f32 mRate;  // at 0x8
    s32 mMode;  // at 0xC
};

/**
 * @brief Gives the step its resting values
 */
UnkTnsGaitStep::UnkTnsGaitStep() {
    mRate = lbl_804C26FC;
    mMode = 0;
    mValue = lbl_804C26FC;
    mLimit = lbl_804C26FC;
}

/**
 * @brief Scene object with the kokeshi and the four ramps, vtable lbl_803C4230
 *
 * The header's Unk803C4230 stops at 0xC8; this constructor also fills the four
 * 0x24-byte entries from 0xD4 up to 0x164.
 */
class TnsSceneFull : public Unk803C4230 {
public:
    Unk803C4230Node* mpUnk4C;       // at 0x4C
    Unk803C4230Node* mpUnk50;       // at 0x50
    Unk803C4230Node* mpUnk54;       // at 0x54
    char unk58[0xAC - 0x58];        // at 0x58
    Unk803C4230Owner* mpUnkAC;      // at 0xAC
    s32 mUnkB0;                     // at 0xB0
    f32 mUnkB4;                     // at 0xB4
    s32 mUnkB8;                     // at 0xB8
    s32 mUnkBC;                     // at 0xBC
    u16 mJointIndex0;               // at 0xC0
    u16 mJointIndex1;               // at 0xC2
    char unkC4[0xD4 - 0xC4];        // at 0xC4
    UnkTnsGaitStep mGaitSteps[4];   // at 0xD4
};

/**
 * @brief Builds the trial: the kokeshi, the three model nodes and its state
 *
 * @param pObj Object
 * @param pGenInfo Mii generation parameters
 * @param pOwner Owner handed in by the caller
 * @return The object
 */
extern "C" Unk803C4230* fn_80227778(Unk803C4230* pObj,
                                    const RPSysKokeshiGenInfo* pGenInfo,
                                    Unk803C4230Owner* pOwner) {
    TnsSceneFull* pScene = static_cast<TnsSceneFull*>(pObj);

    fn_80218F9C(pObj);

    pObj->mpKokeshi = NULL;
    if (pGenInfo != NULL) {
        pObj->mpKokeshi = new RPSysKokeshi(pGenInfo);
    }

    pObj->mpUnk4C = new Unk803C4230Node();
    pObj->mpUnk50 = new Unk803C4230Node();
    pObj->mpUnk54 = new Unk803C4230Node();

    fn_801BE444(pObj->mpUnk4C);
    fn_801BE444(pObj->mpUnk50);
    fn_801BE444(pObj->mpUnk54);

    for (int i = 0; i < 4; i++) {
        new (&pScene->mGaitSteps[i]) UnkTnsGaitStep();
    }

    pScene->mUnkBC = 0;
    pScene->mpUnkAC = pOwner;
    pScene->mUnkB0 = 0;

    pScene->mJointIndex0 = 0;
    pScene->mJointIndex1 = 0;
    pScene->mUnkB4 = lbl_804C26FC;
    pScene->mUnkB8 = 0;

    return pObj;
}
