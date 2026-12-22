#ifndef RP_SPORTS_UNK_803C3860_H
#define RP_SPORTS_UNK_803C3860_H
#include <Pack/types_pack.h>

#include <egg/core/eggDisposer.h>

//! @addtogroup rp_sports
//! @{

/**
 * @brief Base class of the sports sound hooks, vtable lbl_803C3860
 * @details The hook objects the sports scenes allocate derive from
 * EGG::Disposer and then store this class's vtable; its deleting destructor is
 * fn_80214DDC in the tennis scene's unit. The slot at 0xC is pure in the
 * binary (the vtable holds 0) and each scene's hook overrides it.
 * TODO(fork): placeholder name, taken from the vtable; the binary does not
 * name the class.
 */
class Unk803C3860 : public EGG::Disposer {
public:
    virtual ~Unk803C3860() {}         // at 0x8
    virtual void vf0C(s32 arg) = 0;   // at 0xC
};

//! @}

#endif
