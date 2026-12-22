#ifndef RP_SPORTS_COMMON_UNK_801CECD4_H
#define RP_SPORTS_COMMON_UNK_801CECD4_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysNWC24Manager.h>

//! @addtogroup rp_sports
//! @{

/**
 * @brief WiiConnect24 manager attached to this module's host I/O socket
 * @details 0xC bytes, the base class's size; its vtable at 0x803C1CA0 holds the
 * deleting destructor at slot 0. TODO(fork): placeholder name; the class is not
 * named in the binary.
 */
class Unk801CECD4 : public RPSysNWC24Manager {
public:
    /**
     * @brief Constructor
     *
     * @param pHeap Heap to use for allocations
     */
    explicit Unk801CECD4(EGG::Heap* pHeap);

    /**
     * @brief Destructor
     */
    virtual ~Unk801CECD4(); // at 0x8
};

//! @}

#endif
