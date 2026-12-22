// Behaviour-equivalent tier: the "enter" slot of the boxing scene's debug interface table
// (lbl_803C89C8, slot 0x20) forwards its manager to fn_801C2B64, which runs the interface's
// unk20 slot and enters every model the manager holds.
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlDebugStub2Obj.h>

extern "C" void fn_801C2B64(Unk803C18C8* pObj);

/**
 * @brief Enters the models of the specified manager (the interface table's enter slot)
 *
 * @param pObj Manager object
 */
extern "C" void fn_802CA080(Unk803C18C8* pObj) {
    fn_801C2B64(pObj);
}
