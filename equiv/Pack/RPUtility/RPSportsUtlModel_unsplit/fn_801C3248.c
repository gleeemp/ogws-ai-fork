// Behaviour-equivalent tier: frees a sports-utility model object by handing it to the full destructor
// (fn_801C30E0) with a non-zero free flag, so the destructor destroys both bases and releases the memory.
#include <Pack/types_pack.h>

extern "C" void fn_801C30E0(void* pObj, s32 freeFlag);

extern "C" void fn_801C30E0(void* pObj) {
    fn_801C30E0((u8*)pObj - 0x8, 1);
}
