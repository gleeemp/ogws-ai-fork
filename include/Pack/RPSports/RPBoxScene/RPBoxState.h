#ifndef RP_SPORTS_BOX_SCENE_BOX_STATE_H
#define RP_SPORTS_BOX_SCENE_BOX_STATE_H
#include <Pack/RPUtility/RPUtlState.h>

/**
 * @brief States of the boxing objects
 *
 * TODO(fork): placeholder. Retail has one enum for each object; the values mean
 * something else in each of them.
 */
enum ERPBoxState {
    ERPBoxState_None = -1,
    ERPBoxState_0 = 0,
    ERPBoxState_1,
    ERPBoxState_2,
    ERPBoxState_3,
    ERPBoxState_4,
    ERPBoxState_5,
    ERPBoxState_6,
    ERPBoxState_7,
    ERPBoxState_8,
    ERPBoxState_9,
    ERPBoxState_10,
    ERPBoxState_11,
    ERPBoxState_12,
    ERPBoxState_13,
    ERPBoxState_14,
    ERPBoxState_15,

    ERPBoxState_ForceS32 = 0x7FFFFFFF
};

/**
 * @brief State whose vtable is still stored by hand
 *
 * TODO(fork): placeholder name; the owners' constructors are written as free
 * functions.
 */
struct RPBoxStateRaw : public RPUtlStateBase<ERPBoxState> {
    void* mpUnkVtbl; // at 0x1C
};

/**
 * @brief State with its own vtable (0x20 bytes, vtable at 0x1C)
 *
 * TODO(fork): the parameter only tells the uses apart (fabricated): in retail
 * they are RPUtlState of different enums.
 */
template <int N> class RPBoxState : public RPUtlStateBase<ERPBoxState> {
public:
    RPBoxState() {
        Clear();
    }

    virtual ~RPBoxState() {} // at 0x8
};

#endif
