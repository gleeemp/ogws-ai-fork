#ifndef RP_SPORTS_COMMON_KOKESHI_HEAD_H
#define RP_SPORTS_COMMON_KOKESHI_HEAD_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/IRPSysHostIOSocket.h>
#include <Pack/RPKernel/RPSysKokeshi.h>

//! @addtogroup rp_sports
//! @{

/**
 * @brief Head model of a Mii avatar, with its own host I/O socket
 *
 * Evidence: the unit's constructor calls RPSysKokeshi's constructor and then
 * IRPSysHostIOSocket's with the name "Kokeshi Head", and stores two vtables, at
 * 0x0 and at 0xB4, so the class derives from both: RPSysKokeshi ends at 0xB4,
 * where the socket's vtable pointer sits. Its deleting destructor tears down the
 * socket first and then RPSysKokeshi, the order of the two declared bases.
 * RPSysMenuKokeshiMgr.cpp allocates 0xF8 bytes for it, which leaves its own
 * members from 0xB8 on: the flag word, the joint offset and the joint matrix.
 *
 * TODO(fork): placeholder name, taken from the vtable label the constructor
 * stores; the only name the binary gives the object is the socket's string.
 */
class Unk803C20A0 : public RPSysKokeshi, public IRPSysHostIOSocket {
public:
    /**
     * @brief Constructor
     *
     * @param pGenInfo Mii generation parameters
     */
    explicit Unk803C20A0(const RPSysKokeshiGenInfo* pGenInfo);

    /**
     * @brief Destructor
     */
    virtual ~Unk803C20A0(); // at 0x8

public:
    //! Whether the two models are entered for the next draw
    u32 mFlags; // at 0xB8
    //! Offset the two models are scaled by
    EGG::Vector3f mOffset; // at 0xBC
    //! Joint matrix the face model is placed with
    EGG::Matrix34f mMtx; // at 0xC8
};

//! @}

#endif
