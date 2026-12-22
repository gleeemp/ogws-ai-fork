#ifndef RP_UTILITY_KOKESHI_H
#define RP_UTILITY_KOKESHI_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysKokeshi.h>

//! @addtogroup rp_utility
//! @{

/**
 * @brief Mii avatar whose only addition is its own destructor
 *
 * Evidence: RPUtlKokeshi.cpp defines its constructor, which runs RPSysKokeshi's
 * and stores a copy of RPSysKokeshi's vtable (lbl_803C1848, the same slots with
 * only the destructor at 0x8 replaced), and its deleting destructor. It adds no
 * data member: RPBsbCharacterModel.cpp allocates 0xB4 bytes for it, the size of
 * RPSysKokeshi, and passes it around as an RPSysKokeshi.
 *
 * TODO(fork): placeholder name, taken from the vtable label the constructor
 * stores; no string or symbol carries its name.
 */
class Unk803C1848 : public RPSysKokeshi {
public:
    /**
     * @brief Constructor
     *
     * @param pGenInfo Mii generation parameters
     */
    explicit Unk803C1848(const RPSysKokeshiGenInfo* pGenInfo);

    /**
     * @brief Destructor
     */
    virtual ~Unk803C1848(); // at 0x8
};

//! @}

#endif
