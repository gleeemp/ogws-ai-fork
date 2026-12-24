#include <Pack/RPUtility/RPUtlBaseSequence.h>

/**
 * @brief Constructor
 */
RPUtlBaseSequence::RPUtlBaseSequence() {
    mStart.set(this, &RPUtlBaseSequence::enterStart,
               &RPUtlBaseSequence::calcStart);
    mpState = &mStart;
    mpNextState = NULL;
}

/**
 * @brief Updates the sequence
 */
void RPUtlBaseSequence::update() {
    RPUtlSequenceStateBase* pNext = mpNextState;

    if (pNext != NULL) {
        mpState = pNext;
        mpNextState = NULL;
        pNext->enter();
    }

    mpState->calc();
}

/**
 * @brief Goes back to the start state
 */
extern "C" BOOL fn_801C4914(RPUtlBaseSequence* pObj) {
    pObj->mpState = &pObj->mStart;
    pObj->mpNextState = NULL;

    return TRUE;
}

/**
 * @brief Tests whether the sequence is in the specified state
 */
extern "C" BOOL fn_801C4900(RPUtlBaseSequence* pObj,
                            RPUtlSequenceStateBase* pState) {
    return pObj->mpState == pState;
}
