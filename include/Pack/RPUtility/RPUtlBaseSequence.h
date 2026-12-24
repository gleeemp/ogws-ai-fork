#ifndef RP_UTILITY_BASE_SEQUENCE_H
#define RP_UTILITY_BASE_SEQUENCE_H
#include <Pack/types_pack.h>

//! @addtogroup rp_utility
//! @{

/**
 * @brief State of a sequence (interface)
 */
class RPUtlSequenceStateBase {
public:
    virtual ~RPUtlSequenceStateBase() {} // at 0x8
    //! Runs once when the sequence changes to this state
    virtual void enter() = 0; // at 0xC
    //! Runs every time the sequence is updated in this state
    virtual void calc() = 0; // at 0x10
};

/**
 * @brief State of a sequence that calls two member functions of its owner
 */
template <typename T> class RPUtlSequenceState : public RPUtlSequenceStateBase {
public:
    typedef void (T::*Func)();

    RPUtlSequenceState() : mpOwner(NULL), mpEnter(NULL), mpCalc(NULL) {}

    virtual ~RPUtlSequenceState() {} // at 0x8

    virtual void enter() { // at 0xC
        (mpOwner->*mpEnter)();
    }

    virtual void calc() { // at 0x10
        (mpOwner->*mpCalc)();
    }

    void set(T* pOwner, Func pEnter, Func pCalc) {
        mpOwner = pOwner;
        mpEnter = pEnter;
        mpCalc = pCalc;
    }

private:
    T* mpOwner;   // at 0x4
    Func mpEnter; // at 0x8
    Func mpCalc;  // at 0x14
};

/**
 * @brief Sequence that runs one state at a time, starting in its own
 */
class RPUtlBaseSequence {
public:
    // The virtual table follows the members, at 0x28
    RPUtlSequenceStateBase* mpState;              // at 0x0
    RPUtlSequenceStateBase* mpNextState;          // at 0x4
    RPUtlSequenceState<RPUtlBaseSequence> mStart; // at 0x8

public:
    RPUtlBaseSequence();

    virtual ~RPUtlBaseSequence() {} // at 0x8
    //! Changes to the next state if one is set, then runs the current one
    virtual void update(); // at 0xC
    //! Enters the start state
    virtual void enterStart() {} // at 0x10
    //! Runs the start state
    virtual void calcStart() {} // at 0x14
};

//! @}

#endif
