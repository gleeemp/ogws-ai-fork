// Behaviour-equivalent tier: the field manager's frame entry. It hands the manager to the state
// helper and drops its answer, so the whole body is one call.
#include <Pack/types_pack.h>

extern "C" {
BOOL fn_8029256C(void* pObj);
}

extern "C" void fn_8029126C(void* pObj) {
    fn_8029256C(pObj);
}
