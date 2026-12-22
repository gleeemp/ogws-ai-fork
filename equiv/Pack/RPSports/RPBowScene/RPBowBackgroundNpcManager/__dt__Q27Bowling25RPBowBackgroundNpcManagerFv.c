// Behaviour-equivalent tier: destroys the background NPC manager. Destroys the idle-state socket member, then the
// IRPSysHostIOSocket base and the RP_DEBUG_STUB_1 base, and frees the object when the caller asks for it (freeFlag > 0).
// A null object is returned unchanged.
#include <Pack/RPSports/RPBowScene/bowling.h>

extern "C" void __dt__18IRPSysHostIOSocketFv(IRPSysHostIOSocket* pSocket, s32 freeFlag);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, s32 freeFlag);
extern "C" void __dl__FPv(void* pMem);

extern "C" void* __dt__Q27Bowling25RPBowBackgroundNpcManagerFv(Bowling::RPBowBackgroundNpcManager* pObj, s32 freeFlag) {
    if (pObj == 0) {
        return pObj;
    }

    if (&pObj->mIdleState != 0) {
        __dt__18IRPSysHostIOSocketFv(&pObj->mIdleState, 0);
    }

    __dt__18IRPSysHostIOSocketFv(pObj, 0);
    __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);

    if (freeFlag > 0) {
        __dl__FPv(pObj);
    }

    return pObj;
}
